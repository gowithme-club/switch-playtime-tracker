#include "recent_sessions.hpp"

#include <json-c/json.h>
#include <stdio.h>

#include <string>

#include "shared_files.hpp"

// The sessions the server stored last (RECENT_FILE), merged with what the file
// already holds, so a module restarted or a batch of old history keeps the
// newest three. Read and written only when a batch stored something.
void writeRecentSessions(const std::vector<IngestStoredSession>& latest) {
    if (latest.empty()) return;
    struct Row {
        std::string name;
        int seconds;
        u64 ended;
    };
    std::vector<Row> rows;
    json_object* old = json_object_from_file(RECENT_FILE);
    json_object* list = NULL;
    if (old != NULL && json_object_object_get_ex(old, "sessions", &list) && json_object_is_type(list, json_type_array)) {
        for (size_t i = 0; i < json_object_array_length(list) && i < IngestBatchResult::MAX_KEPT; i++) {
            json_object* row = json_object_array_get_idx(list, i);
            json_object *name = NULL, *seconds = NULL, *ended = NULL;
            if (!json_object_object_get_ex(row, "name", &name) || !json_object_object_get_ex(row, "seconds", &seconds) ||
                !json_object_object_get_ex(row, "ended", &ended))
                continue;
            rows.push_back({json_object_get_string(name), json_object_get_int(seconds),
                            (u64)json_object_get_int64(ended)});
        }
    }
    if (old != NULL) json_object_put(old);
    bool changed = false;
    for (const IngestStoredSession& session : latest) {
        bool known = false;
        for (const Row& row : rows) known = known || (row.ended == session.ended && row.name == session.titleName);
        if (known) continue;
        size_t at = 0;
        while (at < rows.size() && rows[at].ended >= session.ended) at++;
        if (at >= IngestBatchResult::MAX_KEPT) continue;
        rows.insert(rows.begin() + at, {session.titleName, session.seconds, session.ended});
        if (rows.size() > IngestBatchResult::MAX_KEPT) rows.pop_back();
        changed = true;
    }
    if (!changed) return;
    json_object* root = json_object_new_object();
    json_object* out = json_object_new_array();
    for (const Row& row : rows) {
        json_object* item = json_object_new_object();
        json_object_object_add(item, "name", json_object_new_string(row.name.c_str()));
        json_object_object_add(item, "seconds", json_object_new_int(row.seconds));
        json_object_object_add(item, "ended", json_object_new_int64((int64_t)row.ended));
        json_object_array_add(out, item);
    }
    json_object_object_add(root, "sessions", out);
    if (json_object_to_file(RECENT_FILE ".tmp", root) == 0) {
        remove(RECENT_FILE);
        rename(RECENT_FILE ".tmp", RECENT_FILE);
    }
    json_object_put(root);
}
