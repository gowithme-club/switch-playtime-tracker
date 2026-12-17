#include "title_names.hpp"

#include <stdio.h>
#include <string.h>

#include "logging.hpp"

// ns would hand out the same nacp, but only inside the whole 144 KB
// NsApplicationControlData: asked for the nacp alone, sizeof(NacpStruct), it
// answers 0x5010. A heap that holds 144 KB is one the browser applet cannot
// open beside (see INNER_HEAP_SIZE). So the name is read where ns reads it
// from: ncm says which content holds the title's control data and where it
// is, fs mounts that content, and control.nacp is read one language entry at a
// time into the caller's stack. ncm is opened around each lookup and closed
// again, like acc and pdm:qry (openUserServices).

// A NacpLanguageEntry name is a fixed 0x200-byte field, not a string. An unset
// entry holds whatever bytes were there, and the read succeeds all the same —
// some titles carry binary where a name should be.
//
// A name has to end inside its own field, carry no control bytes, and be valid
// UTF-8 — real names include ™, ® and Cyrillic ("Fortnite на Nintendo
// Switch"), so this cannot just demand ASCII.
bool isPlausibleTitleName(const char* field, size_t fieldSize) {
    const size_t length = strnlen(field, fieldSize);
    if (length == 0 || length == fieldSize) return false;

    const unsigned char* bytes = (const unsigned char*)field;
    for (size_t i = 0; i < length;) {
        const unsigned char lead = bytes[i];
        size_t continuations;

        if (lead < 0x20) return false;
        else if (lead < 0x80) continuations = 0;
        else if ((lead & 0xE0) == 0xC0) continuations = 1;
        else if ((lead & 0xF0) == 0xE0) continuations = 2;
        else if ((lead & 0xF8) == 0xF0) continuations = 3;
        else return false;  // stray continuation byte, or a form UTF-8 does not have

        if (i + continuations >= length) return false;  // sequence runs off the end
        for (size_t k = 1; k <= continuations; k++) {
            if ((bytes[i + k] & 0xC0) != 0x80) return false;
        }
        i += continuations + 1;
    }

    return true;
}

// Where the latest version of `metaId` keeps its control content, on whichever
// storage has it. Each database is opened and closed around its own lookup. A
// storage that is not there (no game card inserted) fails to open, which is
// not an error.
static bool findControlPath(u64 metaId, char* path, size_t pathSize) {
    static const NcmStorageId storages[] = {NcmStorageId_SdCard, NcmStorageId_BuiltInUser, NcmStorageId_GameCard};

    for (NcmStorageId storage : storages) {
        NcmContentMetaDatabase db;
        if (R_FAILED(ncmOpenContentMetaDatabase(&db, storage))) continue;

        NcmContentMetaKey key = {};
        NcmContentId contentId = {};
        Result rc = ncmContentMetaDatabaseGetLatestContentMetaKey(&db, &key, metaId);
        if (R_SUCCEEDED(rc)) rc = ncmContentMetaDatabaseGetContentIdByType(&db, &contentId, &key, NcmContentType_Control);
        ncmContentMetaDatabaseClose(&db);
        if (R_FAILED(rc)) continue;

        NcmContentStorage contentStorage;
        rc = ncmOpenContentStorage(&contentStorage, storage);
        if (R_SUCCEEDED(rc)) {
            rc = ncmContentStorageGetPath(&contentStorage, path, pathSize, &contentId);
            ncmContentStorageClose(&contentStorage);
        }
        if (R_SUCCEEDED(rc)) return true;
    }

    return false;
}

// The first usable language entry of control.nacp. Entry 0 is American
// English and 1 British, so the first usable entry is English whenever the
// title has an English name at all.
static bool readNacpName(u64 titleId, const char* path, char* out, size_t outSize) {
    FsFileSystem fs;
    Result rc = fsOpenFileSystemWithId(&fs, titleId, FsFileSystemType_ContentControl, path, FsContentAttributes_All);
    if (R_FAILED(rc)) {
        writeToLog("[Name] %016llX: its control content would not mount (0x%08X).", (unsigned long long)titleId, rc);
        return false;
    }

    FsFile file;
    char nacpPath[FS_MAX_PATH] = "/control.nacp";
    rc = fsFsOpenFile(&fs, nacpPath, FsOpenMode_Read, &file);
    if (R_FAILED(rc)) {
        writeToLog("[Name] %016llX: its control content has no control.nacp (0x%08X).", (unsigned long long)titleId,
                   rc);
        fsFsClose(&fs);
        return false;
    }

    bool named = false;
    NacpLanguageEntry entry;
    for (int i = 0; i < 16 && !named; i++) {
        u64 got = 0;
        rc = fsFileRead(&file, (s64)i * (s64)sizeof(entry), &entry, sizeof(entry), FsReadOption_None, &got);
        if (R_FAILED(rc) || got != sizeof(entry)) break;
        if (!isPlausibleTitleName(entry.name, sizeof(entry.name))) continue;
        snprintf(out, outSize, "%s", entry.name);
        named = true;
    }

    fsFileClose(&file);
    fsFsClose(&fs);
    return named;
}

// An update carries its own control content, with the newest name, so it is
// asked first.
static bool lookUpTitleName(u64 titleId, char* out, size_t outSize) {
    char path[FS_MAX_PATH] = {};
    const u64 patchId = (titleId & ~0xFFFULL) | 0x800ULL;
    if (!findControlPath(patchId, path, sizeof(path)) && !findControlPath(titleId, path, sizeof(path))) return false;
    return readNacpName(titleId, path, out, outSize);
}

// Each title is read once while the table holds it. A journal scan meets the same handful of
// titles over and over, and the running title is asked for on every pass of the
// loop. Fixed storage rather than the heap: a name cache that grows through a
// journal scan would leave holes the requests after it cannot use. A title that has no name
// is remembered too, at no cost in names.
//
// When either table is full it is emptied and filled again. A name is wanted
// only until it is copied into the session it goes up with, and a batch names
// at most eight sessions, so nothing in use is lost; a journal that meets more
// titles than the table holds, as a console's first upload of its whole
// history does, names every one of them. What it costs is the running title
// read once more after a wipe, never the card read every ten seconds.
static const size_t NAME_SLOTS = 64;
static const size_t NAME_ARENA_SIZE = 3072;
// An emptied arena takes any name a nacp entry can hold.
static_assert(NAME_ARENA_SIZE >= sizeof(NacpLanguageEntry::name), "one name must fit an empty arena");

struct NameSlot {
    u64 titleId;
    u16 offset;
    u16 length;  // 0: the title has no name to be had
};

static NameSlot g_nameSlots[NAME_SLOTS];
static size_t g_nameSlotsUsed = 0;
static char g_nameArena[NAME_ARENA_SIZE];
static size_t g_nameArenaUsed = 0;
static bool g_ncmUnavailable = false;

static void remember(u64 titleId, const char* name) {
    const size_t length = name != NULL ? strlen(name) : 0;
    if (g_nameSlotsUsed >= NAME_SLOTS || g_nameArenaUsed + length > NAME_ARENA_SIZE) {
        g_nameSlotsUsed = 0;
        g_nameArenaUsed = 0;
        writeToLog("[Name] The name table was full and starts again.");
    }

    NameSlot& slot = g_nameSlots[g_nameSlotsUsed++];
    slot.titleId = titleId;
    slot.offset = (u16)g_nameArenaUsed;
    slot.length = (u16)length;
    if (length > 0) memcpy(g_nameArena + g_nameArenaUsed, name, length);
    g_nameArenaUsed += length;
}

bool getTitleName(u64 titleId, char* out, size_t outSize) {
    if (out == NULL || outSize == 0 || titleId == 0) return false;
    out[0] = '\0';

    for (size_t i = 0; i < g_nameSlotsUsed; i++) {
        const NameSlot& slot = g_nameSlots[i];
        if (slot.titleId != titleId) continue;
        if (slot.length == 0) return false;
        snprintf(out, outSize, "%.*s", (int)slot.length, g_nameArena + slot.offset);
        return true;
    }

    if (g_ncmUnavailable) return false;

    // sm is open only while ncm is fetched from it, as everywhere after boot.
    Result rc = smInitialize();
    if (R_SUCCEEDED(rc)) {
        rc = ncmInitialize();
        smExit();
    }
    if (R_FAILED(rc)) {
        g_ncmUnavailable = true;
        writeToLog("[Name] ncm is unavailable (0x%08X); titles are reported by id alone.", rc);
        return false;
    }

    char name[sizeof(NacpLanguageEntry::name)] = {};
    const bool named = lookUpTitleName(titleId, name, sizeof(name));
    ncmExit();

    remember(titleId, named ? name : NULL);
    if (!named) {
        writeToLog("[Name] %016llX has no name on this console.", (unsigned long long)titleId);
        return false;
    }

    writeToLog("[Name] %016llX calls itself \"%s\".", (unsigned long long)titleId, name);
    snprintf(out, outSize, "%s", name);
    return true;
}
