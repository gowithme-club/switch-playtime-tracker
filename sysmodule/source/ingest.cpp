#include "ingest.hpp"

#include <json-c/json.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include <string>
#include <vector>

#include "http.hpp"
#include "json_rows.hpp"
#include "logging.hpp"
#include "shared_files.hpp"

// The server took the request, and what it said back could not be read.
static HttpResult unreadAnswer(HttpResult result) {
    result.ok = false;
    snprintf(result.code, sizeof(result.code), "answer");
    return result;
}

// The watermark an answer carries: a string, or null for a console with
// nothing stored yet (a fresh link, or a server reading the journal again),
// which starts the upload from the journal's first entry. Only an answer that
// was read, and says so, moves it: an empty one sends the upload back to that
// first entry, so an answer that could not be read, or that has no
// `sessionsWatermark` at all, leaves it as it was.
static void readWatermark(json_object* parsed, std::string* watermarkOut) {
    json_object* watermark = NULL;
    if (watermarkOut == NULL || !json_object_object_get_ex(parsed, "sessionsWatermark", &watermark)) return;
    if (json_object_is_type(watermark, json_type_string)) {
        watermarkOut->assign(json_object_get_string(watermark));
    } else {
        watermarkOut->clear();
    }
}

// Parses an answer, then lets the text go: the tree is all that is read from
// then on.
static json_object* parseAnswer(std::string* response) {
    json_object* parsed = json_tokener_parse(response->c_str());
    std::string().swap(*response);
    return parsed;
}

// Copies a string field out of a json object, bounded: a toast has room for
// forty characters, and nothing else reads these names.
static void readBoundedString(json_object* obj, const char* key, std::string* out) {
    out->clear();
    json_object* value = NULL;
    if (json_object_object_get_ex(obj, key, &value) && json_object_is_type(value, json_type_string)) {
        const char* text = json_object_get_string(value);
        if (text != NULL) out->assign(text, strnlen(text, 120));
    }
}

// A fixed buffer rather than a std::string: the module's heap is reserved for
// good out of the memory games' applets draw on, so it is kept small, and the
// system caps the name at 0x80 bytes.
static char g_deviceName[0x81];

void ingestSetDeviceName(const char* name) {
    if (name == NULL) name = "";
    strncpy(g_deviceName, name, sizeof(g_deviceName) - 1);
    g_deviceName[sizeof(g_deviceName) - 1] = '\0';
}

static char g_firmware[0x19];
static char g_cfw[24];
static int g_emummc = -1;
static char g_pack[24];

void ingestSetSystem(const char* firmware, const char* cfw, int emummc) {
    snprintf(g_firmware, sizeof(g_firmware), "%s", firmware ? firmware : "");
    snprintf(g_cfw, sizeof(g_cfw), "%s", cfw ? cfw : "");
    g_emummc = emummc;
}

void ingestSetPack(const char* pack) { snprintf(g_pack, sizeof(g_pack), "%s", pack ? pack : ""); }

static char g_model[24];
static char g_language[12];
static char g_overlay[12];
static int g_overlayNotifications = -1;
static int g_toasts = -1;

void ingestSetConsole(const char* model, const char* language) {
    snprintf(g_model, sizeof(g_model), "%s", model ? model : "");
    snprintf(g_language, sizeof(g_language), "%s", language ? language : "");
}

void ingestSetOverlay(const char* overlay, int overlayNotifications, bool toasts) {
    snprintf(g_overlay, sizeof(g_overlay), "%s", overlay ? overlay : "");
    g_overlayNotifications = overlayNotifications;
    g_toasts = toasts;
}

static char g_consoleId[33];
static std::vector<RegisteredUser> g_profiles;
static bool g_profilesKnown = false;
static char g_latestVersion[16];
static int g_journalBehind = -1;
static char g_journalThrough[32];

void ingestSetJournal(int behind, const std::string& through) {
    g_journalBehind = behind;
    snprintf(g_journalThrough, sizeof(g_journalThrough), "%s", behind == 1 ? through.c_str() : "");
}

static IngestDiagnostics g_diagnostics;
static bool g_diagnosticsKnown = false;

void ingestSetDiagnostics(const IngestDiagnostics& diagnostics) {
    g_diagnostics = diagnostics;
    g_diagnosticsKnown = true;
}

static json_object* diagnosticsJson() {
    json_object* out = json_object_new_object();
    json_object_object_add(out, "uptime", json_object_new_int64(g_diagnostics.uptimeSec));
    json_object_object_add(out, "heapLow", json_object_new_int64(g_diagnostics.heapLow));
    if (g_diagnostics.entries > 0) json_object_object_add(out, "entries", json_object_new_int(g_diagnostics.entries));
    json_object_object_add(out, "failures", json_object_new_int64(g_diagnostics.failures));
    if (g_diagnostics.error[0] != '\0') {
        json_object_object_add(out, "error", json_object_new_string(g_diagnostics.error));
    }
    json_object_object_add(out, "skipped", json_object_new_int64(g_diagnostics.skipped));
    return out;
}

const char* ingestLatestVersion() { return g_latestVersion; }

static char g_profileUrl[160];
static int g_recordedSeconds = -1;
static int g_recordedGames = -1;

// The owner's page on the site (`profileUrl`) and what this console has
// recorded (`recorded`), handed to the installer in PROFILE_FILE to name the
// owner, show their page as a QR code and their hours and games. Written when
// any of it changes or when the installer has removed the file (it does on
// linking again); one stat a heartbeat otherwise.
static void keepProfile(json_object* parsed) {
    char url[sizeof(g_profileUrl)] = "";
    json_object* value = NULL;
    if (json_object_object_get_ex(parsed, "profileUrl", &value) && json_object_is_type(value, json_type_string)) {
        const char* text = json_object_get_string(value);
        // The server percent-escapes the name, so nothing here needs JSON escaping.
        if (strncmp(text, "http", 4) == 0 && strlen(text) < sizeof(url) && strpbrk(text, "\"\\") == NULL) {
            snprintf(url, sizeof(url), "%s", text);
        }
    }
    // -1 for a server that sends no `recorded`.
    int seconds = -1, games = -1;
    json_object* recorded = NULL;
    if (json_object_object_get_ex(parsed, "recorded", &recorded) && json_object_is_type(recorded, json_type_object)) {
        json_object* field = NULL;
        if (json_object_object_get_ex(recorded, "seconds", &field) && json_object_is_type(field, json_type_int)) {
            seconds = json_object_get_int(field);
        }
        if (json_object_object_get_ex(recorded, "games", &field) && json_object_is_type(field, json_type_int)) {
            games = json_object_get_int(field);
        }
        if (seconds < 0 || games < 0) seconds = games = -1;
    }
    struct stat info;
    const bool written = stat(PROFILE_FILE, &info) == 0;
    const bool wanted = url[0] != '\0' || seconds >= 0;
    // The installer shows whole hours: a card is not written to for less.
    const bool sameHours = (seconds < 0) == (g_recordedSeconds < 0) && seconds / 3600 == g_recordedSeconds / 3600;
    if (strcmp(url, g_profileUrl) == 0 && sameHours && games == g_recordedGames && written == wanted) {
        return;
    }
    snprintf(g_profileUrl, sizeof(g_profileUrl), "%s", url);
    g_recordedSeconds = seconds;
    g_recordedGames = games;
    if (!wanted) {
        remove(PROFILE_FILE);
        return;
    }
    FILE* file = fopen(PROFILE_FILE ".tmp", "w");
    if (file == NULL) return;
    if (seconds >= 0) {
        fprintf(file, "{\"url\":\"%s\",\"seconds\":%d,\"games\":%d}\n", url, seconds, games);
    } else {
        fprintf(file, "{\"url\":\"%s\"}\n", url);
    }
    fclose(file);
    remove(PROFILE_FILE);
    rename(PROFILE_FILE ".tmp", PROFILE_FILE);
}

// What the answer carries beyond the watermark: the newest release the server
// knows of (`latestVersion`, "1.2.0"), kept until a heartbeat says otherwise
// and ignored unless shaped like a version, the owner's page and what the
// console has recorded.
static void readAnswer(json_object* parsed) {
    json_object* latest = NULL;
    if (json_object_object_get_ex(parsed, "latestVersion", &latest) && json_object_is_type(latest, json_type_string)) {
        unsigned major, minor, micro;
        const char* text = json_object_get_string(latest);
        if (sscanf(text, "%u.%u.%u", &major, &minor, &micro) == 3) {
            snprintf(g_latestVersion, sizeof(g_latestVersion), "%u.%u.%u", major, minor, micro);
        }
    }
    keepProfile(parsed);
}

void ingestSetConsoleId(const char* consoleId) {
    snprintf(g_consoleId, sizeof(g_consoleId), "%s", consoleId ? consoleId : "");
}

void ingestSetProfiles(const std::vector<RegisteredUser>& profiles) {
    g_profiles = profiles;
    g_profilesKnown = true;
}

HttpResult ingestHeartbeat(const IngestConfig& cfg, const AppInfo* playing, u64 startedAtSec,
                           const std::string& account, const std::string& profileId, std::string* watermarkOut) {
    char sentAt[32];
    formatIso8601(getCorrectedNowSec(), sentAt, sizeof(sentAt));

    json_object* root = json_object_new_object();
    json_object_object_add(root, "sentAt", json_object_new_string(sentAt));
    if (g_deviceName[0] != '\0') {
        json_object_object_add(root, "deviceName", json_object_new_string(g_deviceName));
    }
    if (g_consoleId[0] != '\0') {
        json_object_object_add(root, "consoleId", json_object_new_string(g_consoleId));
    }
    if (g_journalBehind >= 0) {
        json_object* journal = json_object_new_object();
        json_object_object_add(journal, "behind", json_object_new_boolean(g_journalBehind));
        if (g_journalThrough[0] != '\0') {
            json_object_object_add(journal, "through", json_object_new_string(g_journalThrough));
        }
        json_object_object_add(root, "journal", journal);
    }
    if (g_diagnosticsKnown) json_object_object_add(root, "diagnostics", diagnosticsJson());
    if (g_firmware[0] != '\0' || g_cfw[0] != '\0' || g_emummc >= 0 || g_pack[0] != '\0' || g_model[0] != '\0' ||
        g_language[0] != '\0' || g_overlay[0] != '\0') {
        json_object* system = json_object_new_object();
        if (g_firmware[0] != '\0') json_object_object_add(system, "firmware", json_object_new_string(g_firmware));
        if (g_cfw[0] != '\0') json_object_object_add(system, "cfw", json_object_new_string(g_cfw));
        if (g_emummc >= 0) json_object_object_add(system, "emummc", json_object_new_boolean(g_emummc));
        if (g_pack[0] != '\0') json_object_object_add(system, "pack", json_object_new_string(g_pack));
        if (g_model[0] != '\0') json_object_object_add(system, "model", json_object_new_string(g_model));
        if (g_language[0] != '\0') json_object_object_add(system, "language", json_object_new_string(g_language));
        if (g_overlay[0] != '\0') json_object_object_add(system, "overlay", json_object_new_string(g_overlay));
        if (g_overlayNotifications >= 0) {
            json_object_object_add(system, "overlayNotifications", json_object_new_boolean(g_overlayNotifications));
        }
        if (g_toasts >= 0) json_object_object_add(system, "toasts", json_object_new_boolean(g_toasts));
        json_object_object_add(root, "system", system);
    }

    // Every profile the console has, by uid: one that is not here any more is
    // a removed profile to the site. Left out until the list has been read, so
    // an unread list is never taken for an empty console.
    // Their names go beside them, keyed by uid, leaving out a name that could
    // not be read: the site names a profile from here before it has played.
    if (g_profilesKnown) {
        json_object* profiles = json_object_new_array();
        json_object* names = json_object_new_object();
        for (const RegisteredUser& user : g_profiles) {
            json_object_array_add(profiles, json_object_new_string(user.id.c_str()));
            if (!user.name.empty()) {
                json_object_object_add(names, user.id.c_str(), json_object_new_string(user.name.c_str()));
            }
        }
        json_object_object_add(root, "profiles", profiles);
        json_object_object_add(root, "profileNames", names);
    }

    json_object* current = json_object_new_array();

    if (playing != NULL) {
        char titleId[17];
        snprintf(titleId, sizeof(titleId), "%016llX", (unsigned long long)playing->tid);

        char startedAt[32];
        formatIso8601(startedAtSec, startedAt, sizeof(startedAt));

        json_object* entry = json_object_new_object();
        // Whose session this is. The console is shared, so this is the profile
        // that launched the game, not a per-console constant.
        json_object_object_add(entry, "account", json_object_new_string(account.c_str()));
        // The profile's uid: what the server knows it by. The name above is
        // what the site calls it, and may change or fail to be read.
        if (!profileId.empty()) {
            json_object_object_add(entry, "profileId", json_object_new_string(profileId.c_str()));
        }
        json_object_object_add(entry, "platform", json_object_new_string("switch"));
        json_object_object_add(entry, "titleId", json_object_new_string(titleId));
        // The name the title gives itself on this console. Whatever a person
        // installed can call itself anything, so it goes as a hint for whoever
        // identifies the game, never as `titleName`, which the server takes as
        // the game's name.
        if (playing->title_name[0] != '\0') {
            json_object_object_add(entry, "consoleTitle", json_object_new_string(playing->title_name));
        }
        json_object_object_add(entry, "startedAt", json_object_new_string(startedAt));
        json_object_array_add(current, entry);
    }

    json_object_object_add(root, "current", current);

    const char* body = json_object_to_json_string(root);
    std::string response;
    const HttpResult sent = httpPost(cfg.baseUrl, "/ingest/v1/heartbeat", cfg.token, body, &response);
    json_object_put(root);

    if (!sent) return sent;

    // The response is the only back-channel the server has: it carries the
    // sessions watermark that will drive the play-record upload, the newest
    // release and the owner's page. One that cannot be read (a captive
    // portal's page, or no heap left for it) counts as no answer, so the
    // upload never starts from a watermark nobody read.
    json_object* parsed = parseAnswer(&response);
    if (parsed == NULL) {
        writeToLog("[Http] The heartbeat's answer could not be read.");
        return unreadAnswer(sent);
    }
    readWatermark(parsed, watermarkOut);
    readAnswer(parsed);
    json_object_put(parsed);

    return sent;
}

// Appends `text` as a JSON string literal. Names are UTF-8 and pass through;
// only quotes, backslashes and control bytes need escaping.
template <typename Sink>
static void appendJsonString(Sink* out, const std::string& text) {
    out->push_back('"');
    for (const char c : text) {
        const unsigned char byte = (unsigned char)c;
        if (c == '"' || c == '\\') {
            out->push_back('\\');
            out->push_back(c);
        } else if (byte < 0x20) {
            char escaped[8];
            snprintf(escaped, sizeof(escaped), "\\u%04X", byte);
            out->append(escaped);
        } else {
            out->push_back(c);
        }
    }
    out->push_back('"');
}

HttpResult ingestSync(const IngestConfig& cfg, std::string* watermarkOut) {
    std::string response;
    const HttpResult got = httpGet(cfg.baseUrl, "/ingest/v1/sync", cfg.token, &response);
    if (!got) return got;
    json_object* parsed = parseAnswer(&response);
    if (parsed == NULL) return unreadAnswer(got);
    readWatermark(parsed, watermarkOut);
    json_object_put(parsed);
    return got;
}

// The body is written as it goes out, a kilobyte at a time, and is never held
// whole. Held whole, a slice of a long game is ten kilobytes, and a request
// built around it twice that, each in one piece; after a scan of a big journal
// the heap may have no such piece, and then the same batch fails on every
// retry while every slice behind it waits. The length goes first, in the
// Content-Length, so the body is written twice: into a counter, then into the
// socket.
struct LengthCounter {
    size_t length = 0;
    LengthCounter& append(const char* text) {
        length += strlen(text);
        return *this;
    }
    void push_back(char) { length++; }
};

struct BodyStream {
    HttpBodyWriter* out;
    BodyStream& append(const char* text) {
        out->write(text, strlen(text));
        return *this;
    }
    void push_back(char c) { out->write(&c, 1); }
};

template <typename Sink>
static void writePlaySessionsBody(const std::vector<PlayJournalSession>& sessions, Sink* body) {
    char number[32];
    // Every slice of a batch shares one offset (finishSession), and it is the
    // slices' own rather than the console's current one.
    snprintf(number, sizeof(number), "%lld",
             (long long)(sessions.empty() ? g_timeOffset : sessions.front().clockOffsetSeconds));
    body->append("{\"clockOffsetSeconds\":").append(number).append(",\"playSessions\":[");

    for (size_t i = 0; i < sessions.size(); i++) {
        const PlayJournalSession& session = sessions[i];
        if (i > 0) body->push_back(',');
        char titleId[17];
        snprintf(titleId, sizeof(titleId), "%016llX", (unsigned long long)session.titleId);
        // `title` stays the id: the server names titles itself, and the name
        // the console has is only a hint (consoleTitle).
        body->append("{\"titleId\":\"").append(titleId).append("\",\"title\":\"").append(titleId).append("\"");
        if (!session.consoleTitle.empty()) {
            body->append(",\"consoleTitle\":");
            appendJsonString(body, session.consoleTitle);
        }
        if (!session.accountHint.empty()) {
            body->append(",\"accountHint\":");
            appendJsonString(body, session.accountHint);
        }
        if (!session.accountHintProfileId.empty()) {
            body->append(",\"accountHintProfileId\":");
            appendJsonString(body, session.accountHintProfileId);
        }
        body->append(",\"events\":[");
        for (size_t j = 0; j < session.events.size(); j++) {
            const PlayJournalEvent& event = session.events[j];
            if (j > 0) body->push_back(',');
            body->append("{\"type\":\"").append(playJournalEventTypeName(event.type)).append("\"");
            snprintf(number, sizeof(number), "%llu", (unsigned long long)event.clockTimestamp);
            body->append(",\"clockTimestamp\":").append(number);
            snprintf(number, sizeof(number), "%llu", (unsigned long long)event.steadyTimestamp);
            body->append(",\"steadyTimestamp\":").append(number);
            if (!event.account.empty()) {
                body->append(",\"account\":");
                appendJsonString(body, event.account);
            }
            if (!event.profileId.empty()) {
                body->append(",\"profileId\":");
                appendJsonString(body, event.profileId);
            }
            body->push_back('}');
        }
        body->append("]}");
    }
    body->append("]}");
}

static void producePlaySessionsBody(void* context, HttpBodyWriter* out) {
    std::vector<PlayJournalSession>* sessions = static_cast<std::vector<PlayJournalSession>*>(context);
    BodyStream stream = {out};
    writePlaySessionsBody(*sessions, &stream);
    // Sent: the sessions go back to the heap before the answer arrives.
    std::vector<PlayJournalSession>().swap(*sessions);
}

// One row the batch stored, named and timed by the server: what the toasts
// and the installer's list of recent sessions say about it.
static void takeStoredRow(json_object* row, u64 nowSec, IngestBatchResult* result) {
    json_object* seconds = NULL;
    const int rowSeconds = json_object_object_get_ex(row, "seconds", &seconds) ? json_object_get_int(seconds) : 0;
    result->totalSeconds += rowSeconds;
    std::string endedAt;
    readBoundedString(row, "endedAt", &endedAt);
    const u64 ended = parseIso8601(endedAt.c_str());
    const bool recent = ended != 0 && ended + IngestBatchResult::RECENT_SEC >= nowSec;
    if (recent) result->recent++;
    // Only the first few are kept — see MAX_KEPT.
    const bool keep = result->kept.size() < IngestBatchResult::MAX_KEPT;
    std::vector<IngestStoredSession>& latest = result->latest;
    const bool late =
        ended != 0 && (latest.size() < IngestBatchResult::MAX_KEPT || ended > latest.back().ended);
    if (!keep && !late) return;
    IngestStoredSession entry;
    entry.seconds = rowSeconds;
    entry.recent = recent;
    entry.ended = ended;
    json_object* total = NULL;
    if (json_object_object_get_ex(row, "totalSeconds", &total) && json_object_is_type(total, json_type_int)) {
        entry.totalSeconds = json_object_get_int(total);
    }
    readBoundedString(row, "titleName", &entry.titleName);
    if (entry.titleName.empty()) readBoundedString(row, "titleId", &entry.titleName);
    if (late) {
        size_t at = 0;
        while (at < latest.size() && latest[at].ended >= ended) at++;
        latest.insert(latest.begin() + at, entry);
        if (latest.size() > IngestBatchResult::MAX_KEPT) latest.pop_back();
    }
    if (keep) result->kept.push_back(entry);
}

// The play-sessions answer, read as it arrives. Its `sessions` lists every
// row the batch stored, and a json-c tree costs about 1.4 KB a row: the forty
// rows one slice of a long game can store are more than the heap has left
// after a scan, and one batch can store over a hundred. So each row is parsed
// on its own and let go, and the rest of the answer once, with that array
// empty.
class PlaySessionsAnswer : public HttpBodyReader, private JsonRowSplitter::Output {
public:
    explicit PlaySessionsAnswer(IngestBatchResult* result)
        : splitter_("sessions", this),
          result_(result),
          nowSec_(getCorrectedNowSec()),
          restTokener_(json_tokener_new()),
          rowTokener_(json_tokener_new()) {}

    ~PlaySessionsAnswer() {
        if (answer_ != NULL) json_object_put(answer_);
        if (row_ != NULL) json_object_put(row_);
        if (restTokener_ != NULL) json_tokener_free(restTokener_);
        if (rowTokener_ != NULL) json_tokener_free(rowTokener_);
    }

    bool take(const char* data, size_t length) override {
        if (restTokener_ == NULL || rowTokener_ == NULL) return false;
        splitter_.feed(data, length);
        return !unreadable_;
    }

    /// The answer less its rows; NULL when it could not be read.
    json_object* answer() const { return answer_; }
    int unreadRows() const { return unreadRows_; }

private:
    void rest(const char* data, size_t length) override {
        if (answer_ != NULL || unreadable_) return;
        answer_ = json_tokener_parse_ex(restTokener_, data, (int)length);
        if (answer_ == NULL && json_tokener_get_error(restTokener_) != json_tokener_continue) unreadable_ = true;
    }

    void row(const char* data, size_t length) override {
        if (row_ != NULL || rowFailed_) return;
        row_ = json_tokener_parse_ex(rowTokener_, data, (int)length);
        if (row_ == NULL && json_tokener_get_error(rowTokener_) != json_tokener_continue) rowFailed_ = true;
    }

    void rowEnd() override {
        if (row_ != NULL) {
            takeStoredRow(row_, nowSec_, result_);
            json_object_put(row_);
            row_ = NULL;
        } else {
            unreadRows_++;
        }
        rowFailed_ = false;
        json_tokener_reset(rowTokener_);
    }

    JsonRowSplitter splitter_;
    IngestBatchResult* result_;
    u64 nowSec_;
    json_tokener* restTokener_;
    json_tokener* rowTokener_;
    json_object* answer_ = NULL;
    json_object* row_ = NULL;
    bool unreadable_ = false;
    bool rowFailed_ = false;
    int unreadRows_ = 0;
};

HttpResult ingestPlaySessions(const IngestConfig& cfg, std::vector<PlayJournalSession>* sessions,
                              std::string* watermarkOut, IngestBatchResult* resultOut) {
    if (resultOut != NULL) *resultOut = IngestBatchResult();

    LengthCounter counter;
    writePlaySessionsBody(*sessions, &counter);

    IngestBatchResult result;
    PlaySessionsAnswer answer(&result);
    const HttpResult sent = httpPost(cfg.baseUrl, "/ingest/v1/switch/play-sessions", cfg.token, counter.length,
                                     producePlaySessionsBody, sessions, &answer);
    std::vector<PlayJournalSession>().swap(*sessions);
    if (!sent) return sent;

    json_object* parsed = answer.answer();
    if (parsed == NULL) {
        // Stored, perhaps, but unread: the batch goes again, the server counts
        // it as duplicates, and the watermark stays where it was.
        writeToLog("[Journal] The server's answer could not be read; the batch goes again.");
        return unreadAnswer(sent);
    }
    if (answer.unreadRows() > 0) {
        writeToLog("[Journal] %d stored row(s) of the answer could not be read.", answer.unreadRows());
    }
    readWatermark(parsed, watermarkOut);

    json_object* accepted = NULL;
    json_object* duplicates = NULL;
    json_object* rejected = NULL;
    const int acceptedCount =
        json_object_object_get_ex(parsed, "accepted", &accepted) ? json_object_get_int(accepted) : 0;
    const int duplicateCount =
        json_object_object_get_ex(parsed, "duplicates", &duplicates) ? json_object_get_int(duplicates) : 0;
    const int rejectedCount =
        json_object_object_get_ex(parsed, "rejected", &rejected) && json_object_is_type(rejected, json_type_array)
            ? (int)json_object_array_length(rejected)
            : 0;
    writeToLog("[Journal] Server accepted=%d duplicate=%d rejected=%d.", acceptedCount, duplicateCount,
               rejectedCount);

    // The rejected array says why, and throwing it away left the module
    // resending the same two sessions every cycle with no way to know what
    // was wrong with them. One entry is enough to act on; the rest of a
    // batch fails for the same reason in practice.
    if (rejectedCount > 0) {
        json_object* first = json_object_array_get_idx(rejected, 0);
        if (first != NULL) {
            const char* text = json_object_to_json_string_ext(first, JSON_C_TO_STRING_PLAIN);
            if (text != NULL) writeToLog("[Journal] First rejection: %.200s", text);
        }
    }

    result.accepted = acceptedCount;
    result.duplicates = duplicateCount;
    if (resultOut != NULL) *resultOut = result;
    return sent;
}
