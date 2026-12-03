#include "module_files.hpp"

#include <dirent.h>
#include <errno.h>
#include <json-c/json.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <vector>

namespace app {

namespace {

const char* const kModuleDir = "sdmc:/atmosphere/contents/4200000000505341";
const char* const kModuleNsp = "sdmc:/atmosphere/contents/4200000000505341/exefs.nsp";
const char* const kModuleToolbox = "sdmc:/atmosphere/contents/4200000000505341/toolbox.json";
const char* const kModuleFlags = "sdmc:/atmosphere/contents/4200000000505341/flags";
const char* const kBootFlag = "sdmc:/atmosphere/contents/4200000000505341/flags/boot2.flag";
const char* const kBundledNsp = "romfs:/module/exefs.nsp";
const char* const kBundledToolbox = "romfs:/module/toolbox.json";

std::string failure(const char* what, int error) {
    char text[128];
    snprintf(text, sizeof(text), "%s: %s (%d)", what, strerror(error), error);
    return text;
}

long fileSize(const char* path) {
    struct stat info;
    return stat(path, &info) == 0 ? (long)info.st_size : -1;
}

bool moduleRunning() {
    u64 pid = 0;
    return R_SUCCEEDED(pmdmntGetProcessId(&pid, kModuleProgramId)) && pid != 0;
}

// Waits up to `ms` for the module to reach `running`.
bool waitForModule(bool running, int ms) {
    for (int waited = 0; waited <= ms; waited += 50) {
        if (moduleRunning() == running) return true;
        svcSleepThread(50'000'000ULL);
    }
    return false;
}

std::string readVersion(const char* toolboxPath) {
    json_object* root = json_object_from_file(toolboxPath);
    if (root == NULL) return "";
    json_object* field = NULL;
    std::string version;
    if (json_object_object_get_ex(root, "version", &field) && json_object_is_type(field, json_type_string)) {
        version = json_object_get_string(field);
    }
    json_object_put(root);
    return version;
}

// Copies `from` to `to` and checks the length that landed; errno on failure.
int copyFile(const char* from, const char* to) {
    FILE* in = fopen(from, "rb");
    if (in == NULL) return errno ? errno : EIO;
    FILE* out = fopen(to, "wb");
    if (out == NULL) {
        int error = errno ? errno : EIO;
        fclose(in);
        return error;
    }
    std::vector<char> buffer(256 * 1024);
    int error = 0;
    size_t total = 0;
    while (true) {
        size_t read = fread(buffer.data(), 1, buffer.size(), in);
        if (read == 0) break;
        if (fwrite(buffer.data(), 1, read, out) != read) {
            error = errno ? errno : EIO;
            break;
        }
        total += read;
    }
    if (ferror(in) && error == 0) error = EIO;
    fclose(in);
    if (fclose(out) != 0 && error == 0) error = errno ? errno : EIO;
    if (error == 0 && fileSize(to) != (long)total) error = EIO;
    if (error != 0) remove(to);
    return error;
}

// Horizon's rename does not replace, so the old file goes first.
int replaceFile(const char* staged, const char* target) {
    remove(target);
    return rename(staged, target) == 0 ? 0 : (errno ? errno : EIO);
}

void touch(const char* path) {
    FILE* file = fopen(path, "ab");
    if (file != NULL) fclose(file);
}

void removeTree(const std::string& path) {
    DIR* dir = opendir(path.c_str());
    if (dir == NULL) {
        remove(path.c_str());
        return;
    }
    std::vector<std::string> children;
    while (struct dirent* entry = readdir(dir)) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
        children.push_back(path + "/" + entry->d_name);
    }
    closedir(dir);
    for (const std::string& child : children) removeTree(child);
    rmdir(path.c_str());
}

int parsePart(const std::string& value, size_t* index) {
    int number = 0;
    bool any = false;
    while (*index < value.size() && value[*index] >= '0' && value[*index] <= '9') {
        number = number * 10 + (value[*index] - '0');
        (*index)++;
        any = true;
    }
    if (*index < value.size() && value[*index] == '.') (*index)++;
    return any ? number : -1;
}

ModuleState stateNow() {
    ModuleState state;
    state.version = readVersion(kModuleToolbox);
    if (fileSize(kModuleNsp) < 0) state.version.clear();
    state.running = moduleRunning();
    return state;
}

}  // namespace

int compareVersions(const std::string& a, const std::string& b) {
    size_t i = 0, j = 0;
    for (int part = 0; part < 3; part++) {
        int x = parsePart(a, &i), y = parsePart(b, &j);
        if (x != y) return x < y ? -1 : 1;
    }
    return 0;
}

ModuleState inspectModule() { return stateNow(); }

ModuleState installModule(const std::string& bundledVersion) {
    ModuleState before = stateNow();
    const int order = compareVersions(before.version, bundledVersion);
    const bool replace =
        before.version.empty() || order < 0 || (order == 0 && fileSize(kModuleNsp) != fileSize(kBundledNsp));

    mkdir("sdmc:/atmosphere", 0777);
    mkdir("sdmc:/atmosphere/contents", 0777);
    mkdir(kModuleDir, 0777);
    mkdir(kModuleFlags, 0777);

    if (replace) {
        const std::string stagedNsp = std::string(kModuleNsp) + ".new";
        const std::string stagedToolbox = std::string(kModuleToolbox) + ".new";
        if (int error = copyFile(kBundledNsp, stagedNsp.c_str())) {
            ModuleState state = stateNow();
            state.error = failure("exefs.nsp", error);
            return state;
        }
        if (int error = copyFile(kBundledToolbox, stagedToolbox.c_str())) {
            remove(stagedNsp.c_str());
            ModuleState state = stateNow();
            state.error = failure("toolbox.json", error);
            return state;
        }
        // The new files are whole: only now is the running module stopped.
        if (before.running) {
            pmshellTerminateProgram(kModuleProgramId);
            waitForModule(false, 3000);
        }
        int error = replaceFile(stagedNsp.c_str(), kModuleNsp);
        if (error == 0) error = replaceFile(stagedToolbox.c_str(), kModuleToolbox);
        if (error != 0) {
            ModuleState state = stateNow();
            state.error = failure("rename", error);
            return state;
        }
    }
    // On at boot; the Sysmodules overlay switches the module off by removing it.
    touch(kBootFlag);

    if (!moduleRunning()) {
        NcmProgramLocation location = {};
        location.program_id = kModuleProgramId;
        location.storageID = NcmStorageId_None;
        u64 pid = 0;
        Result rc = pmshellLaunchProgram(0, &location, &pid);
        if (R_FAILED(rc) && !waitForModule(true, 0)) {
            ModuleState state = stateNow();
            char text[64];
            snprintf(text, sizeof(text), "launch: 0x%x", rc);
            state.error = text;
            return state;
        }
        waitForModule(true, 2000);
    }
    return stateNow();
}

ModuleState removeModule() {
    if (moduleRunning()) {
        pmshellTerminateProgram(kModuleProgramId);
        waitForModule(false, 3000);
    }
    removeTree(kModuleDir);
    return stateNow();
}

}  // namespace app
