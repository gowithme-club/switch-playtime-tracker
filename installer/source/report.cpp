#include "report.hpp"

#include <json-c/json.h>
#include <stdio.h>

#include "shared_files.hpp"
#include "version.hpp"

namespace app {

namespace {

// The newest of a file, at most this much: both logs then fit the server's
// limit for one report with room to spare.
const long kMaxFileBytes = 4 * 1024 * 1024;

struct ReportFile {
    const char* name;
    const char* path;
};

const ReportFile kFiles[] = {
    {"log.txt", LOG_FILE},
    {"log.prev.txt", LOG_PREVIOUS_FILE},
    {"installer-log.txt", INSTALLER_LOG_FILE},
    {"history.json", HISTORY_FILE},
    {"history-owed.txt", HISTORY_OWED_FILE},
    {"profile.json", PROFILE_FILE},
    {"recent.json", RECENT_FILE},
    {"link.json", LINK_FILE},
    {"takeovers.txt", "sdmc:/config/gowithme.club/takeovers.txt"},
    {"owners.txt", "sdmc:/config/gowithme.club/owners.txt"},
};

// The end of the file at `path`, from the start of a line when it was cut;
// false when there is no such file or it is empty.
bool readTail(const char* path, std::string* text) {
    FILE* file = fopen(path, "rb");
    if (file == NULL) return false;
    fseek(file, 0, SEEK_END);
    const long size = ftell(file);
    const long from = size > kMaxFileBytes ? size - kMaxFileBytes : 0;
    fseek(file, from, SEEK_SET);
    text->resize(size > from ? (size_t)(size - from) : 0);
    const size_t got = text->empty() ? 0 : fread(&(*text)[0], 1, text->size(), file);
    fclose(file);
    text->resize(got);
    if (from > 0) {
        const size_t line = text->find('\n');
        if (line != std::string::npos) text->erase(0, line + 1);
    }
    return !text->empty();
}

// `text` as a JSON string, appended to `out`.
void appendJsonString(std::string* out, const std::string& text) {
    out->push_back('"');
    for (const char c : text) {
        const unsigned char byte = (unsigned char)c;
        if (c == '"' || c == '\\') {
            out->push_back('\\');
            out->push_back(c);
        } else if (c == '\n') {
            out->append("\\n");
        } else if (byte < 0x20) {
            char escape[8];
            snprintf(escape, sizeof(escape), "\\u%04x", byte);
            out->append(escape);
        } else {
            out->push_back(c);
        }
    }
    out->push_back('"');
}

void appendFile(std::string* body, bool* first, const char* name, const std::string& text) {
    if (!*first) body->push_back(',');
    *first = false;
    body->append("{\"name\":\"");
    body->append(name);
    body->append("\",\"text\":");
    appendJsonString(body, text);
    body->push_back('}');
}

}  // namespace

ReportAnswer sendReport(const Settings& settings, const std::string& factsJson, const std::string& deviceName,
                        const std::string& consoleId) {
    // Written straight into one string: a tree of the logs would hold them
    // twice more. The console names itself as in a pairing request: one that
    // is not linked has no key for the server to know it by.
    std::string body = "{\"clientVersion\":\"" INSTALLER_VERSION "\",\"platform\":\"switch\",";
    if (!deviceName.empty()) {
        body.append("\"device\":");
        appendJsonString(&body, deviceName);
        body.push_back(',');
    }
    if (!consoleId.empty()) {
        body.append("\"consoleId\":");
        appendJsonString(&body, consoleId);
        body.push_back(',');
    }
    body.append("\"files\":[");
    bool first = true;
    std::string text;
    for (const ReportFile& file : kFiles) {
        if (readTail(file.path, &text)) appendFile(&body, &first, file.name, text);
    }
    text = configWithoutToken();
    if (!text.empty()) appendFile(&body, &first, "config.json", text);
    body.append("],\"facts\":");
    body.append(factsJson.empty() ? "{}" : factsJson);
    body.push_back('}');

    ReportAnswer report;
    report.answer = postText(settings.ingestUrl + "/ingest/v1/report", body, settings.token, 90);
    if (report.answer.status != 200) return report;
    json_object* root = json_tokener_parse(report.answer.body.c_str());
    json_object* code = NULL;
    if (root != NULL && json_object_object_get_ex(root, "code", &code) && json_object_is_type(code, json_type_string)) {
        report.code = json_object_get_string(code);
    }
    if (root != NULL) json_object_put(root);
    return report;
}

}  // namespace app
