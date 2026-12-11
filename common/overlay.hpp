#pragma once

// The overlay menu on the card, as its own files tell it. No libnx here: the
// module and the installer both read these, and so can a workstation.

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

/// nx-ovlloader, the sysmodule every overlay menu is loaded by: Tesla,
/// Ultrahand and Ultrahand's fork Uberhand alike.
#define OVERLAY_LOADER_FILE "sdmc:/atmosphere/contents/420000000007E51A/exefs.nsp"
/// Ultrahand's folder, which Uberhand keeps its files in too.
#define ULTRAHAND_DIR "sdmc:/config/ultrahand"
#define ULTRAHAND_CONFIG_FILE ULTRAHAND_DIR "/config.ini"
/// Made by Ultrahand itself from 2.1 and by nothing else, so its presence is
/// an overlay that shows notifications. Never created by us.
#define ULTRAHAND_NOTIFY_DIR ULTRAHAND_DIR "/notifications"

inline bool overlayPathIsFolder(const char* path) {
    struct stat found;
    return stat(path, &found) == 0 && S_ISDIR(found.st_mode);
}

inline bool overlayPathIsFile(const char* path) {
    struct stat found;
    return stat(path, &found) == 0 && S_ISREG(found.st_mode);
}

/// What an overlay's config at `path` gives `key`, copied into `out`; false,
/// with `out` empty, when the file or the key is not there.
inline bool readOverlaySetting(const char* path, const char* key, char* out, size_t outSize) {
    if (outSize > 0) out[0] = '\0';
    FILE* file = fopen(path, "r");
    if (file == NULL) return false;
    const size_t length = strlen(key);
    char line[128];
    bool found = false;
    while (fgets(line, sizeof(line), file) != NULL) {
        if (strncmp(line, key, length) != 0 || line[length] != '=') continue;
        char* value = line + length + 1;
        size_t end = strlen(value);
        while (end > 0 && (value[end - 1] == '\n' || value[end - 1] == '\r' || value[end - 1] == ' ')) end--;
        value[end] = '\0';
        snprintf(out, outSize, "%s", value);
        found = true;
        break;
    }
    fclose(file);
    return found;
}

/// Whether Ultrahand's own switch for notifications is on: it shows them
/// unless its settings say otherwise.
inline bool ultrahandNotificationsOn() {
    char value[8];
    return !(readOverlaySetting(ULTRAHAND_CONFIG_FILE, "notifications", value, sizeof(value)) &&
             strcmp(value, "false") == 0);
}
