#include "settings_file.hpp"

#include <json-c/json.h>
#include <stdio.h>
#include <sys/stat.h>

namespace app {

namespace {

const char* const kConfigDir = "sdmc:/config/gowithme.club";
const char* const kConfigPath = "sdmc:/config/gowithme.club/config.json";

json_object* readConfig() {
    struct stat info;
    if (stat(kConfigPath, &info) != 0) return NULL;
    json_object* root = json_object_from_file(kConfigPath);
    if (root != NULL && json_object_is_type(root, json_type_object)) return root;
    // A file that is not a JSON object is the module's to complain about; the
    // installer starts from an empty one rather than give up.
    if (root != NULL) json_object_put(root);
    return NULL;
}

std::string stringField(json_object* root, const char* key) {
    json_object* value = NULL;
    if (root != NULL && json_object_object_get_ex(root, key, &value) && json_object_is_type(value, json_type_string)) {
        return json_object_get_string(value);
    }
    return "";
}

}  // namespace

Settings readSettings() {
    Settings settings;
    json_object* root = readConfig();
    settings.token = stringField(root, "token");
    std::string url = stringField(root, "ingestUrl");
    while (!url.empty() && url.back() == '/') url.pop_back();
    if (url.rfind("http://", 0) == 0) settings.ingestUrl = url;
    json_object* toasts = NULL;
    if (root != NULL && json_object_object_get_ex(root, "ultrahandNotify", &toasts) &&
        json_object_is_type(toasts, json_type_boolean)) {
        settings.toasts = json_object_get_boolean(toasts);
    }
    if (root != NULL) json_object_put(root);
    return settings;
}

namespace {

// `root` into config.json through a temporary file; takes `root`.
bool writeConfig(json_object* root) {
    mkdir("sdmc:/config", 0777);
    mkdir(kConfigDir, 0777);
    const std::string staged = std::string(kConfigPath) + ".new";
    bool ok = json_object_to_file_ext(staged.c_str(), root, JSON_C_TO_STRING_PRETTY | JSON_C_TO_STRING_NOSLASHESCAPE) == 0;
    json_object_put(root);
    if (!ok) return false;
    remove(kConfigPath);
    return rename(staged.c_str(), kConfigPath) == 0;
}

}  // namespace

bool writeToken(const std::string& token) {
    json_object* root = readConfig();
    if (root == NULL) root = json_object_new_object();
    if (token.empty()) {
        json_object_object_del(root, "token");
    } else {
        json_object_object_add(root, "token", json_object_new_string(token.c_str()));
    }
    return writeConfig(root);
}

std::string configWithoutToken() {
    json_object* root = readConfig();
    if (root == NULL) return "";
    const bool had = json_object_object_get_ex(root, "token", NULL);
    json_object_object_del(root, "token");
    if (had) json_object_object_add(root, "token", json_object_new_string("<hidden>"));
    const std::string text = json_object_to_json_string_ext(root, JSON_C_TO_STRING_PRETTY | JSON_C_TO_STRING_NOSLASHESCAPE);
    json_object_put(root);
    return text;
}

bool writeToasts(bool on) {
    json_object* root = readConfig();
    if (root == NULL) root = json_object_new_object();
    json_object_object_add(root, "ultrahandNotify", json_object_new_boolean(on));
    return writeConfig(root);
}

}  // namespace app
