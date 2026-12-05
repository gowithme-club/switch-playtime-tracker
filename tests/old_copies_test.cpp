// The installer's cleanup of its other copies, run on a folder laid out like
// the card's `switch` folder: what goes, what stays, and that nothing goes
// when the open copy cannot be told apart.
//
//   make test

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <string>
#include <vector>

#include "old_copies.hpp"

using namespace app;

static int failures = 0;
static int checks = 0;

#define CHECK(cond, ...)                           \
    do {                                           \
        checks++;                                  \
        if (!(cond)) {                             \
            fprintf(stderr, "FAIL: " __VA_ARGS__); \
            fputc('\n', stderr);                   \
            failures++;                            \
        }                                          \
    } while (0)

static std::string root;

static void touch(const std::string& relative) {
    FILE* file = fopen((root + "/" + relative).c_str(), "wb");
    if (file != NULL) fclose(file);
}

static bool exists(const std::string& relative) {
    struct stat info;
    return stat((root + "/" + relative).c_str(), &info) == 0;
}

static void removeTree(const std::string& path) {
    if (DIR* dir = opendir(path.c_str())) {
        std::vector<std::string> children;
        while (struct dirent* entry = readdir(dir)) {
            if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
                children.push_back(path + "/" + entry->d_name);
            }
        }
        closedir(dir);
        for (const std::string& child : children) removeTree(child);
        rmdir(path.c_str());
    } else {
        remove(path.c_str());
    }
}

static const char* const kGone[] = {
    "gowithme.club.nro",
    "gowithme.club_v1.2.0.nro",
    "gowithme.club_v1.3.1 (1).nro",
    "sub/gowithme.club.nro",
    "sub/Gowithme.Club_v1.3.0.NRO",
};

static const char* const kKept[] = {
    "gowithme.club_v1.3.1.nro",          // the open one
    "gowithme.club_v1.4.0.nro",          // newer
    "gowithme.club_vx.nro",              // not a version
    "gowithme.club.nro.bak",
    "gowithme.club (1).nro",
    "._gowithme.club.nro",               // a Mac's resource fork
    "other.nro",
    "sub/other.nro",
    "sub/deeper/gowithme.club.nro",      // the menu does not look this deep
    "gowithme.club_v1.0.0.nro",          // a folder
};

static void layOut() {
    removeTree(root);
    mkdir(root.c_str(), 0755);
    mkdir((root + "/sub").c_str(), 0755);
    mkdir((root + "/sub/deeper").c_str(), 0755);
    mkdir((root + "/gowithme.club_v1.0.0.nro").c_str(), 0755);
    for (const char* name : kGone) touch(name);
    for (const char* name : kKept) {
        if (strcmp(name, "gowithme.club_v1.0.0.nro") != 0) touch(name);
    }
}

static int countLeft() {
    int left = 0;
    for (const char* name : kGone) left += exists(name);
    for (const char* name : kKept) left += exists(name);
    return left;
}

static void checkNames() {
    std::string version = "x";
    CHECK(installerCopyVersion("gowithme.club.nro", &version) && version.empty(), "unversioned name");
    CHECK(installerCopyVersion("gowithme.club_v1.3.1.nro", &version) && version == "1.3.1", "versioned name");
    CHECK(installerCopyVersion("GOWITHME.CLUB_V2.0.0.NRO", &version) && version == "2.0.0", "case ignored");
    CHECK(!installerCopyVersion("gowithme.club_v.nro", &version), "no version");
    CHECK(!installerCopyVersion("gowithme.club_1.3.1.nro", &version), "no v");
    CHECK(!installerCopyVersion("gowithme.club.nro.part", &version), "another extension");
    CHECK(!installerCopyVersion("my.gowithme.club.nro", &version), "another name");
    CHECK(!installerCopyVersion(".nro", &version), "too short");
    CHECK(samePath("sdmc:/switch/gowithme.club_v1.3.1.nro", "/switch//Gowithme.club_v1.3.1.nro"), "same path");
    CHECK(samePath("\"sdmc:/switch/a.nro\"", "sdmc:/switch/a.nro"), "quotes");
    CHECK(!samePath("sdmc:/switch/a.nro", "sdmc:/switch/sub/a.nro"), "different folders");
}

static void checkRemoval() {
    const std::string self = root + "/gowithme.club_v1.3.1.nro";
    const int total = (int)(sizeof(kGone) / sizeof(kGone[0]) + sizeof(kKept) / sizeof(kKept[0]));
    const int gone = (int)(sizeof(kGone) / sizeof(kGone[0]));

    // The forms the open copy's path can take.
    for (const std::string& form : {self, "sdmc:" + self, "\"sdmc:" + self + "\"", root + "//GOWITHME.CLUB_V1.3.1.NRO"}) {
        layOut();
        const int removed = removeOldCopies(root, form.c_str(), "1.3.1");
        CHECK(removed == gone, "opened as %s: %d removed, want %d", form.c_str(), removed, gone);
        for (const char* name : kGone) CHECK(!exists(name), "%s is still there (opened as %s)", name, form.c_str());
        for (const char* name : kKept) CHECK(exists(name), "%s was removed (opened as %s)", name, form.c_str());
    }

    // The open copy cannot be told apart: nothing goes.
    const std::string unknown[] = {"", "gowithme.club_v1.3.1.nro", root + "/missing.nro", root + "/sub",
                                   "/nowhere/gowithme.club_v1.3.1.nro"};
    for (const std::string& form : unknown) {
        layOut();
        const int removed = removeOldCopies(root, form.c_str(), "1.3.1");
        CHECK(removed == 0 && countLeft() == total, "opened as \"%s\": %d removed", form.c_str(), removed);
    }
    layOut();
    CHECK(removeOldCopies(root, NULL, "1.3.1") == 0 && countLeft() == total, "no path at all");

    // Opened from outside the folder: every copy there is another one.
    layOut();
    const std::string outside = root + "-outside.nro";
    FILE* file = fopen(outside.c_str(), "wb");
    if (file != NULL) fclose(file);
    const int removed = removeOldCopies(root, outside.c_str(), "1.3.1");
    CHECK(removed == gone + 1 && !exists("gowithme.club_v1.3.1.nro") && exists("gowithme.club_v1.4.0.nro"),
          "opened from outside: %d removed", removed);
    remove(outside.c_str());

    // An older copy opened keeps the newer ones.
    layOut();
    CHECK(removeOldCopies(root, (root + "/gowithme.club_v1.2.0.nro").c_str(), "1.2.0") == 2 &&
              exists("gowithme.club_v1.3.1.nro") && exists("sub/Gowithme.Club_v1.3.0.NRO"),
          "an older copy opened");
    removeTree(root);
}

int main() {
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) == NULL) return 1;
    char folder[] = "build/test/copies-XXXXXX";
    if (mkdtemp(folder) == NULL) return 1;
    root = std::string(cwd) + "/" + folder;
    checkNames();
    checkRemoval();
    if (failures > 0) {
        fprintf(stderr, "%d of %d failed\n", failures, checks);
        return 1;
    }
    printf("old copies: %d checks: OK\n", checks);
    return 0;
}
