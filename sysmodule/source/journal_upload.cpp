#include "journal_upload.hpp"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <switch.h>
#include <sys/stat.h>

#include <algorithm>
#include <vector>

#include "backfill.hpp"
#include "history_owed.hpp"
#include "logging.hpp"
#include "play_journal.hpp"
#include "recent_sessions.hpp"
#include "shared_files.hpp"
#include "utilities.hpp"

// How long one pass may spend draining the journal while it is behind. Each
// batch is a full pdm scan plus a POST, two or three seconds on a journal of
// 36 000 entries, so a console linked for the first time with years of history
// used to take hours at three batches a minute. With no game running the pass
// takes the minute up to the next heartbeat, less the batch that may begin in
// its last second and the ten seconds the loop then waits, so that heartbeat
// is not late; it ends early when a game starts: the loop is also what notices
// the game. While a game runs the pass stays short, as a scan competes with it
// for the system core. A console that is caught up spends one scan and stops.
#define JOURNAL_DRAIN_SEC (HEARTBEAT_SECONDS - 15)
#define JOURNAL_DRAIN_PLAYING_SEC 3

// What the upload waits before it offers again a session that did not go: once,
// twice and four times this (Backfill::waits). A round is not free: each one
// scans the journal, posts, and cuts up the heap the next request needs.
#define OFFER_PAUSE_SEC 60
// Before it begins again where nothing went. Short enough that a server set
// right takes effect the same evening without touching the console.
#define STUCK_PAUSE_SEC 600

// As many sessions per POST as last went through, up to this, within the events
// two of the longest would bring (MAX_BATCH_EVENTS in play_journal.cpp). A batch
// that does not go is halved: a scan that has cut the heap into pieces can
// leave a big batch too little room, where a small one fits. The size grows
// back after a few that went: a server restarting mid-upload fails batches too.
#define LARGEST_BATCH 8
#define CALM_BATCHES 4

// Readings of the journal in a row that may fail before it is said: acc and pdm
// have busy moments.
#define UNREAD_SAID 3

// All of the upload's own time is the system tick's: a person moves the clock.
static u64 nowMs() { return armTicksToNs(armGetSystemTick()) / 1000000ULL; }

// Positions are moments, unix seconds: the next offer is of what ended after.
static Backfill g_backfill(LARGEST_BATCH, CALM_BATCHES);
static HistoryOwed g_owed(HISTORY_OWED_FILE);
static s64 g_mark = -1;  // the server's watermark as last read; -1 before the first
static u64 g_pausedUntilMs = 0;
static unsigned g_unread = 0;
static char g_error[12] = "";
static std::string g_url, g_token;

const char* journalUploadError() { return g_error; }

unsigned journalUploadLeftOut() { return g_backfill.leftOut(); }

// --- What the installer reads and writes ------------------------------------

// How far the journal upload has come, for the installer's screen
// (shared_files.hpp), through a temporary file so it never reads half of one.
// The games and sessions it counts are this upload's: from the first batch
// after the module last caught up.
static unsigned g_historySessions = 0;
static unsigned g_historySeconds = 0;
static bool g_historyRepeated = false;
static std::vector<u64> g_historyGames;

// The play time counts only while all of it is new: a history sent again would
// show that of the few sessions the server missed.
static void countHistory(const std::vector<u64>& sentTitles, const IngestBatchResult& stored) {
    g_historyRepeated = g_historyRepeated || stored.duplicates > 0;
    g_historySeconds = g_historyRepeated ? 0 : g_historySeconds + (unsigned)std::max(stored.totalSeconds, 0);
    for (u64 titleId : sentTitles) {
        g_historySessions++;
        if (std::find(g_historyGames.begin(), g_historyGames.end(), titleId) == g_historyGames.end())
            g_historyGames.push_back(titleId);
    }
}

static void writeHistoryProgress(bool behind, const std::string& through) {
    s32 position = 0, total = 0;
    playJournalProgress(&position, &total);
    if (!behind) position = total;
    FILE* file = fopen(HISTORY_FILE ".tmp", "w");
    if (file == NULL) return;
    fprintf(file, "{\"behind\":%s,\"through\":\"%.31s\",\"error\":\"%s\",\"position\":%d,\"total\":%d,"
                  "\"sessions\":%u,\"games\":%u,\"seconds\":%u}\n",
            behind ? "true" : "false", through.c_str(), g_error, (int)position, (int)total, g_historySessions,
            (unsigned)g_historyGames.size(), g_historySeconds);
    fclose(file);
    remove(HISTORY_FILE);
    rename(HISTORY_FILE ".tmp", HISTORY_FILE);
    if (!behind) {
        g_historySessions = 0;
        g_historySeconds = 0;
        g_historyRepeated = false;
        g_historyGames.clear();
        g_historyGames.shrink_to_fit();
    }
}

// What the installer says of itself (INSTALLER_OPEN_FILE). Its counter moves
// every second, so one that has stood still for this long is an installer that
// was closed or put aside, whatever the file still says.
static const u64 INSTALLER_SILENT_MS = 10 * 1000;

struct InstallerState {
    bool open = false;
    bool uploading = false;  ///< sending the history itself
};

static InstallerState installerState() {
    static char s_lastSeen[32] = "";
    static u64 s_changedMs = 0;
    InstallerState state;
    struct stat info;
    if (stat(INSTALLER_OPEN_FILE, &info) != 0 && errno == ENOENT) return state;
    char line[32] = "";
    FILE* file = fopen(INSTALLER_OPEN_FILE, "r");
    const bool read = file != NULL && fgets(line, sizeof(line), file) != NULL;
    if (file != NULL) fclose(file);
    // Caught while the installer was writing it, the file is there but does
    // not open (nor answer stat), or is empty: what it said last still stands.
    if (read && strcmp(line, s_lastSeen) != 0) {
        snprintf(s_lastSeen, sizeof(s_lastSeen), "%s", line);
        s_changedMs = nowMs();
    }
    if (s_lastSeen[0] == '\0') return state;
    state.open = nowMs() - s_changedMs < INSTALLER_SILENT_MS;
    state.uploading = state.open && strstr(s_lastSeen, INSTALLER_UPLOADING) != NULL;
    return state;
}

bool installerIsOpen() { return installerState().open; }

bool installerSendsHistory() { return installerState().uploading; }

// Tells the installer the history is its to send (HISTORY_HANDOFF_FILE): the
// server has had this module's heartbeat, and no batch is on its way.
static void handHistoryOver() {
    FILE* file = fopen(HISTORY_HANDOFF_FILE, "w");
    if (file == NULL) return;
    fputs("1\n", file);
    fclose(file);
}

// Whether an application runs now: the drain stops for a game that starts.
static bool applicationRunning() {
    u64 pid = 0;
    return R_SUCCEEDED(pmdmntGetApplicationProcessId(&pid)) && pid != 0;
}

// --- The upload ---------------------------------------------------------------

static void setError(const char* code) { snprintf(g_error, sizeof(g_error), "%s", code); }

// What the next heartbeat tells the server and the installer reads.
static void tell(bool behind, const std::string& watermark) {
    ingestSetJournal(behind ? 1 : 0, watermark);
    writeHistoryProgress(behind, watermark);
}

static void pauseFor(unsigned seconds) { g_pausedUntilMs = nowMs() + seconds * 1000ULL; }

// The pause after Backfill::Next::Wait; with the link alone at fault the next
// heartbeat is soon enough.
static void pauseForOffer() {
    if (g_backfill.waits() > 0) pauseFor(OFFER_PAUSE_SEC << (g_backfill.waits() - 1));
}

static void beginAnew() {
    g_mark = -1;
    g_pausedUntilMs = 0;
    g_unread = 0;
    setError("");
}

bool journalUploadLinkedAs(const IngestConfig& cfg) {
    if (cfg.baseUrl == g_url && cfg.token == g_token) return false;
    g_url = cfg.baseUrl;
    g_token = cfg.token;
    beginAnew();
    ingestSetJournal(-1, "");
    return true;
}

// The journal gave nothing to go by. A new console, or one whose services are
// busy, answers the next time; one that keeps failing says so.
static void noteUnread(JournalScan scan, const std::string& watermark) {
    g_unread++;
    const unsigned pause = OFFER_PAUSE_SEC << std::min(g_unread - 1, 4u);
    pauseFor(std::min(pause, (unsigned)STUCK_PAUSE_SEC));
    if (g_unread < UNREAD_SAID) return;
    setError(scan == JournalScan::Unclear ? "clocks" : "journal");
    tell(true, watermark);
}

// A batch of `count` that begins with `titleId` and ended by `ended` did not go.
// Returns whether the pass goes on.
static bool noteFailure(const HttpResult& sent, size_t count, u64 titleId, s64 ended, const std::string& watermark) {
    const unsigned leftOut = g_backfill.leftOut();
    const s64 position = g_backfill.position();
    const Backfill::Next next =
        g_backfill.failed(Backfill::faultOf(sent.connected, sent.status), count, ended);
    setError(sent.code);
    tell(true, watermark);

    char when[32];
    formatIso8601((u64)ended, when, sizeof(when));
    if (count > 1 && next == Backfill::Next::Offer) {
        writeToLog("[Journal] A batch of %u session(s) did not go (%s); retrying %u at a time.", (unsigned)count,
                   sent.code, (unsigned)g_backfill.size());
    } else if (g_backfill.leftOut() > leftOut) {
        writeToLog("[Journal] Left out %016llX, ended %s: the server takes others and not this one (%s).",
                   (unsigned long long)titleId, when, sent.code);
    } else if (next != Backfill::Next::Stuck && !g_backfill.probing() && g_backfill.position() != position) {
        writeToLog("[Journal] %016llX, ended %s, did not go (%s); going on with what came after it.",
                   (unsigned long long)titleId, when, sent.code);
    }

    if (next == Backfill::Next::Offer) return true;
    if (next == Backfill::Next::Stuck) {
        writeToLog("[Journal] Nothing goes (%s); pausing the upload for %d minutes. Heartbeats continue.", sent.code,
                   STUCK_PAUSE_SEC / 60);
        pauseFor(STUCK_PAUSE_SEC);
    } else {
        pauseForOffer();
    }
    return false;
}

static void addResult(IngestBatchResult* sum, const IngestBatchResult& batch) {
    sum->accepted += batch.accepted;
    sum->recent += batch.recent;
    sum->totalSeconds += batch.totalSeconds;
    for (const IngestStoredSession& row : batch.kept) {
        if (sum->kept.size() >= IngestBatchResult::MAX_KEPT) break;
        sum->kept.push_back(row);
    }
}

JournalPass passJournalUpload(const IngestConfig& cfg, std::string* watermark, bool playing) {
    JournalPass pass;
    if (installerState().uploading) {
        writeTrace("journal: left to the installer");
        beginAnew();
        ingestSetJournal(1, *watermark);
        handHistoryOver();
        pass.handedOver = true;
        return pass;
    }

    // Somewhere else than this upload brought it: the server reads the journal
    // anew, or has it from the installer.
    const s64 mark = (s64)parseIso8601(watermark->c_str());
    if (mark != g_mark) {
        // What was said of the journal was about another mark.
        if (mark < g_mark) ingestSetJournal(-1, "");
        g_mark = mark;
        g_pausedUntilMs = 0;
        g_backfill.restart(g_owed.beginning(mark));
    }
    if (nowMs() < g_pausedUntilMs) {
        writeTrace("journal: upload paused");
        return pass;
    }

    const bool brief = playing && !installerState().open;
    const u64 untilMs = nowMs() + (brief ? JOURNAL_DRAIN_PLAYING_SEC : JOURNAL_DRAIN_SEC) * 1000ULL;
    const bool appAtStart = brief || applicationRunning();
    while (nowMs() < untilMs) {
        const InstallerState installer = installerState();
        if (installer.uploading) break;
        if (!appAtStart && !installer.open && applicationRunning()) {
            writeToLog("[Journal] A game started; the upload goes on after the next heartbeat.");
            break;
        }

        g_owed.update(g_backfill.firstAside(), g_backfill.position(), g_mark);
        std::vector<PlayJournalSession> batch;
        writeTrace("journal: collectPendingPlaySessions (full pdm scan)");
        const JournalScan scan = collectPendingPlaySessions(cfg, g_backfill.position(), g_backfill.size(), &batch);
        if (batch.empty() && scan != JournalScan::Read) {
            noteUnread(scan, *watermark);
            break;
        }
        g_unread = 0;
        if (batch.empty()) {
            const Backfill::Next next = g_backfill.ended();
            if (next == Backfill::Next::Offer) continue;
            if (next == Backfill::Next::Done) {
                // Even if the last of it, sent before by the installer, ends a
                // second short of the server's mark.
                g_owed.update(-1, g_mark, g_mark);
                setError("");
                tell(false, *watermark);
            } else if (next == Backfill::Next::Wait) {
                pauseForOffer();
            } else {
                // The newest sessions do not go, and nothing after them shows
                // whether that is theirs or the server's trouble.
                pauseFor(STUCK_PAUSE_SEC);
            }
            break;
        }

        // The scan that just ran is the heaviest thing this module does to its
        // heap, and the POST after it has to find room in what it leaves.
        // Measure here.
        logHeapUsage("after the journal scan");
        writeTrace("journal: POST /ingest/v1/switch/play-sessions");
        const size_t count = batch.size();
        // Only the titles: a copy of the batch would double what the heap holds
        // right where the POST needs room.
        std::vector<u64> titles;
        titles.reserve(count);
        s64 ended = 0;
        for (const PlayJournalSession& session : batch) {
            titles.push_back(session.titleId);
            ended = std::max(ended, session.endedAt);
        }
        IngestBatchResult result;
        const HttpResult sent = ingestPlaySessions(cfg, &batch, watermark, &result);
        if (!sent) {
            if (noteFailure(sent, count, titles.front(), ended, *watermark)) continue;
            break;
        }

        addResult(&pass.stored, result);
        if (!g_backfill.probing()) countHistory(titles, result);
        writeRecentSessions(result.latest);
        setError("");
        const s64 before = g_mark;
        g_mark = (s64)parseIso8601(watermark->c_str());
        if (g_mark < before) {
            writeToLog("[Journal] The server reads the journal anew.");
            g_backfill.restart(g_owed.beginning(g_mark));
        } else {
            // As far as the server has settled the batch; or, when it took it
            // and still owes the same, past it: the next start offers it again.
            g_backfill.went(count, g_mark > g_backfill.position() ? std::min(g_mark, ended) : ended);
        }
        // The last of it says nothing until the next scan finds no more: a
        // game just played is no history on its way.
        if (!playJournalReadToEnd()) tell(true, *watermark);
    }
    return pass;
}
