#include "launch_owner.hpp"

#include <stdio.h>
#include <string.h>

#include "card_lines.hpp"
#include "paths.hpp"

// Kept on the card and read through whenever the journal asks (card_lines.hpp).
// At a few dozen bytes a line this is years of daily play between two
// connections.
static const size_t MAX_OWNERS = 1024;

// The journal and the loop read the same user clock, each rounding to its own
// second.
static const uint64_t OWNER_SLACK_SEC = 2;

static char g_path[128] = CONFIG_DIR "/owners.txt";
static bool isCanonicalUid(const char* uid) {
    if (uid == NULL || strlen(uid) != 32) return false;
    for (size_t i = 0; i < 32; i++) {
        const char c = uid[i];
        if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F'))) return false;
    }
    return true;
}

static bool parseLine(const char* line, uint64_t* titleId, uint64_t* seenRaw, char uid[33]) {
    unsigned long long id = 0, seen = 0;
    char read[33] = {};
    if (sscanf(line, "%llx %llu %32s", &id, &seen, read) != 3 || id == 0 || seen == 0 || !isCanonicalUid(read)) {
        return false;
    }
    *titleId = (uint64_t)id;
    *seenRaw = (uint64_t)seen;
    memcpy(uid, read, 33);
    return true;
}

void setLaunchOwnersPath(const char* path) {
    snprintf(g_path, sizeof(g_path), "%s", path);
}

void rememberLaunchOwner(uint64_t titleId, uint64_t seenRaw, const char* uid) {
    if (titleId == 0 || seenRaw == 0 || !isCanonicalUid(uid)) return;

    char line[96];
    snprintf(line, sizeof(line), "%016llX %llu %s", (unsigned long long)titleId, (unsigned long long)seenRaw, uid);
    appendCardLine(g_path, line, MAX_OWNERS);
}

bool findLaunchOwner(uint64_t titleId, uint64_t launchRaw, uint64_t endRaw, char uid[33]) {
    FILE* file = fopen(g_path, "r");
    if (file == NULL) return false;

    const uint64_t base = titleId & ~0xFFFULL;
    bool found = false;
    char line[96];

    while (fgets(line, sizeof(line), file) != NULL) {
        uint64_t ownerTitle = 0, seenRaw = 0;
        char ownerUid[33] = {};
        if (!parseLine(line, &ownerTitle, &seenRaw, ownerUid) || (ownerTitle & ~0xFFFULL) != base) continue;

        // The loop found the game running after it started and before it was
        // last seen. An earlier session of the same game had ended by then, a
        // later one had not begun.
        if (launchRaw > seenRaw + OWNER_SLACK_SEC || endRaw + OWNER_SLACK_SEC < seenRaw) continue;

        // The last match wins: a module restarted in the middle of a game sees
        // the same launch twice, and the later look is the one the live status
        // went by.
        memcpy(uid, ownerUid, 33);
        found = true;
    }
    fclose(file);
    return found;
}
