#include "old_copies.hpp"

#include <dirent.h>
#include <stdio.h>
#include <strings.h>
#include <sys/stat.h>

#include <vector>

#include "versions.hpp"

namespace app {

namespace {

const char kName[] = "gowithme.club";
const char kExtension[] = ".nro";
const char kPart[] = ".part";

bool endsWith(const std::string& text, const char* suffix, size_t length) {
    return text.size() >= length && strcasecmp(text.c_str() + text.size() - length, suffix) == 0;
}

std::string normalized(const std::string& path) {
    std::string out;
    size_t start = !path.empty() && path[0] == '"' ? 1 : 0;
    if (strncasecmp(path.c_str() + start, "sdmc:", 5) == 0) start += 5;
    for (size_t i = start; i < path.size(); i++) {
        char c = path[i];
        if (c == '"') continue;
        if (c == '/' && !out.empty() && out.back() == '/') continue;
        out += (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c;
    }
    return out;
}

bool isFile(const std::string& path) {
    struct stat info;
    return stat(path.c_str(), &info) == 0 && S_ISREG(info.st_mode);
}

bool isFolder(const std::string& path) {
    struct stat info;
    return stat(path.c_str(), &info) == 0 && S_ISDIR(info.st_mode);
}

// The entries of a folder, without "." and "..", and without the hidden ones
// (the "._" files a Mac leaves), which the homebrew menu skips too.
std::vector<std::string> entries(const std::string& folder) {
    std::vector<std::string> names;
    DIR* dir = opendir(folder.c_str());
    if (dir == NULL) return names;
    while (struct dirent* entry = readdir(dir)) {
        if (entry->d_name[0] != '.') names.push_back(entry->d_name);
    }
    closedir(dir);
    return names;
}

}  // namespace

bool installerCopyVersion(const std::string& name, std::string* version) {
    const size_t nameLength = sizeof(kName) - 1, extensionLength = sizeof(kExtension) - 1;
    if (name.size() < nameLength + extensionLength || strncasecmp(name.c_str(), kName, nameLength) != 0 ||
        !endsWith(name, kExtension, extensionLength)) {
        return false;
    }
    const std::string middle = name.substr(nameLength, name.size() - nameLength - extensionLength);
    if (middle.empty()) {
        version->clear();
        return true;
    }
    if (middle.size() < 3 || (middle[0] != '_') || (middle[1] != 'v' && middle[1] != 'V') || middle[2] < '0' ||
        middle[2] > '9') {
        return false;
    }
    *version = middle.substr(2);
    return true;
}

std::string installerFileName(const std::string& version) { return std::string(kName) + "_v" + version + kExtension; }

std::string cardFolder(const char* path) {
    if (path == NULL) return "";
    std::string bare;
    for (const char* c = path; *c != '\0'; c++) {
        if (*c != '"') bare += *c;
    }
    if (strncasecmp(bare.c_str(), "sdmc:", 5) == 0) bare.erase(0, 5);
    const size_t slash = bare.rfind('/');
    if (bare.empty() || bare[0] != '/' || slash == std::string::npos || slash + 1 == bare.size()) return "";
    return "sdmc:" + bare.substr(0, slash == 0 ? 1 : slash);
}

bool samePath(const std::string& a, const std::string& b) { return normalized(a) == normalized(b); }

int removeOldCopies(const std::string& root, const char* self, const std::string& ownVersion) {
    if (self == NULL) return 0;
    // Inside `root` the open copy has to be found among the copies by its
    // path; anywhere else, being a file is enough. A path in any other form
    // stops everything.
    const std::string me = normalized(self), base = normalized(root) + "/";
    if (me.empty() || me[0] != '/') return 0;
    const bool inside = me.compare(0, base.size(), base) == 0;
    std::vector<std::string> copies;
    bool selfSeen = !inside && isFile(self);
    auto consider = [&](const std::string& folder, const std::string& name) {
        std::string version;
        // What a download of a newer copy left when it was cut off
        // (self_update.hpp): the next one starts over.
        const size_t partLength = sizeof(kPart) - 1;
        if (endsWith(name, kPart, partLength) &&
            installerCopyVersion(name.substr(0, name.size() - partLength), &version)) {
            if (isFile(folder + "/" + name)) copies.push_back(folder + "/" + name);
            return;
        }
        if (!installerCopyVersion(name, &version)) return;
        const std::string path = folder + "/" + name;
        if (!isFile(path)) return;
        if (samePath(path, self)) {
            selfSeen = true;
            return;
        }
        if (compareVersions(version, ownVersion) <= 0) copies.push_back(path);
    };
    for (const std::string& name : entries(root)) {
        const std::string path = root + "/" + name;
        if (isFolder(path)) {
            for (const std::string& inner : entries(path)) consider(path, inner);
        } else {
            consider(root, name);
        }
    }
    if (!selfSeen) return 0;
    int removed = 0;
    for (const std::string& path : copies) removed += remove(path.c_str()) == 0;
    return removed;
}

}  // namespace app
