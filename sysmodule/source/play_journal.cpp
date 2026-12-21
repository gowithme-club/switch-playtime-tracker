#include "play_journal.hpp"

#include <stdio.h>
#include <string.h>

#include <iterator>
#include <vector>

#include "logging.hpp"
#include "launch_owner.hpp"
#include "takeover.hpp"
#include "title_names.hpp"
#include "utilities.hpp"

#define PDM_READ_WINDOW 32

// The most events one slice carries, for the heap's sake (see the notes on the
// memory budget). A launch that runs past it — a game kept suspended for days,
// put to sleep and woken dozens of times — goes out in parts cut at a focus
// loss (splitSession), never not at all. Up to 1.0.1 such a launch was dropped
// without a word: the person's longest stretches of play were the ones missing.
#define MAX_EVENTS_PER_SESSION 128
// What one batch may hold: as many events as two of the longest sessions, the
// load the heap was measured with. A batch is many short sessions or a couple
// of long ones, never more than that.
#define MAX_BATCH_EVENTS (2 * MAX_EVENTS_PER_SESSION)

// How far before the server's watermark the scan starts, in seconds and then in
// entries. Both are slack, for the same reason: a session is opened by a launch
// entry that comes before the exit the watermark is compared against, so
// starting exactly at the watermark would meet closing entries with no session
// open and drop them. Fourteen days covers most games left running — or asleep,
// which logs no exit at all; a launch older than that is found by walking back
// to it (backUpToOpenLaunch). The extra entries cover the user clock being
// moved backwards, which is the one thing that can put the journal briefly out
// of order.
#define SCAN_START_LOOKBACK_SEC (14 * 24 * 60 * 60)
#define SCAN_START_MARGIN_ENTRIES 64
#define PDM_PROBE_WINDOW 4

// How far back, in reads of PDM_READ_WINDOW entries, the scan looks for the
// launch still open where it starts: thousands of entries, weeks of a game
// kept suspended. Past it the scan starts where the bisection put it, and says so.
#define BACKTRACK_MAX_READS 256

// A steady timestamp lower than the one before it by more than this marks a
// restart of the steady clock; within one run it never goes down at all.
#define STEADY_RESTART_SLACK_SEC 60

// Titles whose launches the journal cannot attribute, already written to the
// log once, so the same line is not put on the SD card on every heartbeat for
// the rest of the console's uptime.
static std::vector<u64> g_unattributedTitlesReported;
static const size_t UNATTRIBUTED_TITLES_REPORT_LIMIT = 32;

// True the first time it is asked about a title. Past the limit it stops
// remembering and starts saying true again — a full list means something is
// very wrong, and the log is how it would be found.
static bool firstReportForTitle(u64 titleId) {
    for (u64 reported : g_unattributedTitlesReported) {
        if (reported == titleId) return false;
    }

    if (g_unattributedTitlesReported.size() < UNATTRIBUTED_TITLES_REPORT_LIMIT) {
        g_unattributedTitlesReported.push_back(titleId);
    }
    return true;
}

static s64 daysFromCivil(s64 year, unsigned month, unsigned day) {
    year -= month <= 2;
    const s64 era = (year >= 0 ? year : year - 399) / 400;
    const unsigned yoe = (unsigned)(year - era * 400);
    const unsigned doy = (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + (s64)doe - 719468;
}

static s64 parseServerWatermark(const std::string& value) {
    if (value.empty()) return 0;

    int year = 0;
    int month = 0;
    int day = 0;
    int hour = 0;
    int minute = 0;
    int second = 0;
    if (sscanf(value.c_str(), "%d-%d-%dT%d:%d:%d", &year, &month, &day, &hour, &minute, &second) != 6) return 0;
    if (month < 1 || month > 12 || day < 1 || day > 31 || hour < 0 || hour > 23 || minute < 0 || minute > 59 ||
        second < 0 || second > 60) {
        return 0;
    }

    return daysFromCivil(year, (unsigned)month, (unsigned)day) * 86400 + hour * 3600 + minute * 60 + second;
}

const char* playJournalEventTypeName(PlayJournalEventType type) {
    switch (type) {
        case PlayJournalEventType::Launch:
            return "launch";
        case PlayJournalEventType::Exit:
            return "exit";
        case PlayJournalEventType::InFocus:
            return "inFocus";
        case PlayJournalEventType::OutOfFocus:
            return "outOfFocus";
        case PlayJournalEventType::AccountLogin:
            return "accountLogin";
        case PlayJournalEventType::AccountLogout:
            return "accountLogout";
    }
    return "unknown";
}

static u64 playEventProgramId(const PdmPlayEvent& event) {
    return ((u64)event.event_data.applet.program_id[0] << 32) | (u64)event.event_data.applet.program_id[1];
}

static bool appletEventType(u8 raw, PlayJournalEventType* out) {
    switch (raw) {
        case PdmAppletEventType_Launch:
            *out = PlayJournalEventType::Launch;
            return true;
        case PdmAppletEventType_Exit:
        case PdmAppletEventType_Exit5:
        case PdmAppletEventType_Exit6:
            *out = PlayJournalEventType::Exit;
            return true;
        case PdmAppletEventType_InFocus:
            *out = PlayJournalEventType::InFocus;
            return true;
        case PdmAppletEventType_OutOfFocus:
        case PdmAppletEventType_OutOfFocus4:
            *out = PlayJournalEventType::OutOfFocus;
            return true;
        default:
            return false;
    }
}

// Where to begin reading, given what the server already has.
//
// The journal holds every launch the console has ever seen and only grows, and
// the sessions worth sending are always at its end. Walking to them from entry
// zero is what made a scan take thirteen seconds on a console with a few
// thousand entries: the cost is not the parsing but one IPC round trip to pdm —
// and through it to the internal storage — per thirty-two entries.
//
// The journal is chronological and QueryPlayEvent takes an arbitrary offset, so
// the tail can be found by bisection instead: about a dozen probes rather than
// hundreds of sequential reads. Returning 0 is always safe — it is the old
// behaviour — so every probe that cannot answer falls back to it.
static bool applicationEventType(const PdmPlayEvent& raw, PlayJournalEventType* out) {
    if (raw.play_event_type != PdmPlayEventType_Applet) return false;
    if (raw.event_data.applet.applet_id != AppletId_application ||
        raw.event_data.applet.log_policy != PdmPlayLogPolicy_All) {
        return false;
    }
    return appletEventType(raw.event_data.applet.event_type, out);
}

// The scan reads a launch only from its launch entry: whatever comes before the
// first launch it meets is skipped. Started in the middle of a launch older than
// the lookback, it would lose that launch's every remaining part, so it starts
// at the launch still open there, if there is one. Usually a read or two.
static s32 backUpToOpenLaunch(s32 start, PdmPlayEvent* buffer) {
    s32 position = start;

    for (int reads = 0; position > 0; reads++) {
        if (reads == BACKTRACK_MAX_READS) {
            writeToLog("[Journal] No launch within %d entries before entry %d; the scan starts there.",
                       BACKTRACK_MAX_READS * PDM_READ_WINDOW, start);
            return start;
        }

        const s32 from = position > PDM_READ_WINDOW ? position - PDM_READ_WINDOW : 0;
        s32 count = 0;
        memset(buffer, 0, sizeof(PdmPlayEvent) * PDM_READ_WINDOW);
        if (R_FAILED(pdmqryQueryPlayEvent(from, buffer, position - from, &count)) || count <= 0) return start;

        for (s32 i = count - 1; i >= 0; i--) {
            PlayJournalEventType type;
            if (!applicationEventType(buffer[i], &type)) continue;
            if (type == PlayJournalEventType::Exit) return start;
            if (type == PlayJournalEventType::Launch) return from + i;
        }

        position = from;
    }

    return 0;
}

// The first entry written since the steady clock last restarted. Within one run
// of the steady clock its timestamps never go down (35,680 entries checked), so
// the newest drop is where the current run began. Found once per start of the
// module, reading back from the end: the clock restarts only with the console.
static s32 g_steadyRunStart = -1;

static s32 findSteadyRunStart(s32 total, PdmPlayEvent* buffer) {
    u64 later = 0;
    bool haveLater = false;

    for (s32 position = total; position > 0;) {
        const s32 from = position > PDM_READ_WINDOW ? position - PDM_READ_WINDOW : 0;
        s32 count = 0;
        memset(buffer, 0, sizeof(PdmPlayEvent) * PDM_READ_WINDOW);
        if (R_FAILED(pdmqryQueryPlayEvent(from, buffer, position - from, &count)) || count <= 0) return -1;

        for (s32 i = count - 1; i >= 0; i--) {
            const u64 steady = buffer[i].timestamp_steady;
            if (haveLater && steady > later + STEADY_RESTART_SLACK_SEC) return from + i + 1;
            later = steady;
            haveLater = true;
        }

        position = from;
    }

    return 0;
}

static bool inCurrentSteadyRun(s32 entryIndex) {
    return g_steadyRunStart >= 0 && entryIndex >= g_steadyRunStart;
}

// The newest entries of the current steady run measure the journal's steady
// time against the steady clock (measureJournalSteadyClock) before any entry is
// placed: the first, from the newest, that can. False when none can and one of
// them sits far from the steady clock: the user clock was moved after the last
// entry, and placing by a gap nobody has measured would put sessions months
// away. The next game writes an entry that measures it.
static bool measureNewestEntry(s32 total, PdmPlayEvent* buffer) {
    const s32 from = total > PDM_READ_WINDOW ? total - PDM_READ_WINDOW : 0;
    s32 count = 0;
    memset(buffer, 0, sizeof(PdmPlayEvent) * PDM_READ_WINDOW);
    if (R_FAILED(pdmqryQueryPlayEvent(from, buffer, total - from, &count)) || count <= 0) return false;

    bool unclear = false;
    for (s32 i = count - 1; i >= 0 && inCurrentSteadyRun(from + i); i--) {
        const PdmPlayEvent& entry = buffer[i];
        const SkewReading reading =
            measureJournalSteadyClock(entry.timestamp_user, entry.timestamp_network, entry.timestamp_steady);
        if (reading == SkewReading::Known) return true;
        unclear = unclear || reading == SkewReading::Unclear;
    }
    int64_t skew = 0;
    return !unclear || journalSteadySkew(&skew);
}

static s32 findScanStart(s32 total, s64 watermarkEpoch, u64 steadyNow) {
    // Nothing on the server yet: the oldest sessions are the ones owed, and the
    // scan stops on its own after maxSessions of them. Starting at zero is both
    // correct and cheap here.
    if (watermarkEpoch == 0) return 0;
    if (total <= PDM_READ_WINDOW) return 0;

    const s64 target = watermarkEpoch - SCAN_START_LOOKBACK_SEC;
    s32 low = 0;
    s32 high = total;  // Lowest index known to be newer than the target.

    while (low < high) {
        const s32 middle = low + (high - low) / 2;

        PdmPlayEvent probe[PDM_PROBE_WINDOW] = {};
        s32 count = 0;
        if (R_FAILED(pdmqryQueryPlayEvent(middle, probe, PDM_PROBE_WINDOW, &count)) || count <= 0) return 0;

        // Not every entry carries a user timestamp. Take the first that does:
        // timestamps do not decrease, so an answer read slightly past `middle`
        // can only move the result earlier, which is the safe direction.
        s64 timestamp = 0;
        for (s32 i = 0; i < count && timestamp == 0; i++) {
            if (probe[i].timestamp_user == 0) continue;
            timestamp = journalRealTime(probe[i].timestamp_user, probe[i].timestamp_network,
                                        probe[i].timestamp_steady, steadyNow, inCurrentSteadyRun(middle + i));
        }
        if (timestamp == 0) return 0;

        // Real time, not the user clock: a clock moved since makes the user
        // timestamps jump, and a bisection over them lands anywhere.
        if (timestamp > target) {
            high = middle;
        } else {
            low = middle + 1;
        }
    }

    return low > SCAN_START_MARGIN_ENTRIES ? low - SCAN_START_MARGIN_ENTRIES : 0;
}

struct PendingSession {
    bool active = false;
    bool hasAccountLogin = false;
    s32 launchIndex = -1;
    u64 launchTimestamp = 0;
    u64 lastBoundaryTimestamp = 0;
    u64 lastBoundaryNetwork = 0;
    u64 lastBoundarySteady = 0;
    s32 lastBoundaryEntry = -1;
    /// How many events end at the last boundary: where splitSession cuts.
    size_t lastBoundaryEnd = 0;
    /// A later part of a split launch: its first event still has to be preceded
    /// by a launch and by the profiles the launch named (splitSession).
    bool needsLaunch = false;
    bool isContinuation = false;
    std::vector<std::string> carriedAccounts;
    PlayJournalSession value;
};

// Set while the whole journal is read in one pass (collectWholeJournal): the
// slices are all kept, and whoever sends them cuts the batches.
static JournalReader* g_wholeJournal = NULL;

static bool hasFocus(const PlayJournalSession& session) {
    for (const PlayJournalEvent& event : session.events) {
        if (event.type == PlayJournalEventType::InFocus) return true;
    }
    return false;
}

static void startSession(PendingSession* session, u64 titleId, s32 entryIndex, const PdmPlayEvent& raw) {
    *session = PendingSession{};
    session->active = true;
    session->launchIndex = entryIndex;
    session->launchTimestamp = raw.timestamp_user;
    session->value.titleId = titleId;

    session->value.events.push_back(
        {PlayJournalEventType::Launch, raw.timestamp_user, raw.timestamp_steady, std::string()});
}

static void appendEvent(PendingSession* session, const PlayJournalEvent& event, u64 network, s32 entryIndex) {
    // A later part opens on the first moment it has, so its first row starts
    // where play resumed rather than where the previous part was cut.
    if (session->needsLaunch) {
        session->needsLaunch = false;
        session->value.events.push_back(
            {PlayJournalEventType::Launch, event.clockTimestamp, event.steadyTimestamp, std::string()});
        for (const std::string& account : session->carriedAccounts) {
            session->value.events.push_back(
                {PlayJournalEventType::AccountLogin, event.clockTimestamp, event.steadyTimestamp, account});
        }
        session->carriedAccounts.clear();
    }

    session->value.events.push_back(event);
    if (event.type == PlayJournalEventType::OutOfFocus || event.type == PlayJournalEventType::Exit) {
        session->lastBoundaryTimestamp = event.clockTimestamp;
        session->lastBoundaryNetwork = network;
        session->lastBoundarySteady = event.steadyTimestamp;
        session->lastBoundaryEntry = entryIndex;
        session->lastBoundaryEnd = session->value.events.size();
    }
    if (event.type == PlayJournalEventType::AccountLogin && !event.account.empty()) {
        session->hasAccountLogin = true;
    }
}

static void finishSession(const IngestConfig& cfg, PendingSession* session, s64 watermark, u64 steadyNow,
                          std::vector<PlayJournalSession>* out, bool* batchFull) {
    if (!session->active || session->lastBoundaryTimestamp == 0) {
        *session = PendingSession{};
        return;
    }

    // The last part of a split launch can hold nothing but its close: the game
    // sat in HOME after the cut and was closed. With no focus in it the server
    // would store it as one row from launch to exit, so it is not sent.
    if (session->isContinuation && !hasFocus(session->value)) {
        *session = PendingSession{};
        return;
    }

    // Placed by its own real time, not by the user clock and today's offset:
    // the user clock may have been moved since this entry was written (a reset
    // clock set right, a game's time travel), and the offset of now put such a
    // slice decades away, where the server refused it and every later slice
    // queued behind it (2026-11-26).
    const s64 correctedEnd = journalRealTime(session->lastBoundaryTimestamp, session->lastBoundaryNetwork,
                                             session->lastBoundarySteady, steadyNow,
                                             inCurrentSteadyRun(session->lastBoundaryEntry));
    if (correctedEnd <= watermark) {
        *session = PendingSession{};
        return;
    }

    // The homebrew menu, loaded in this game's place: the journal cannot tell
    // it from the game, the loop could while it ran. Decided before anything
    // that could end the batch, so a launch left out never holds up the rest.
    if (isTakeoverLaunch(session->value.titleId, session->launchTimestamp, session->lastBoundaryTimestamp)) {
        *session = PendingSession{};
        return;
    }
    session->value.clockOffsetSeconds = correctedEnd - (s64)session->lastBoundaryTimestamp;
    if (llabs(session->value.clockOffsetSeconds - g_timeOffset) > 60) {
        writeToLog("[Journal] %016llX was written under another user clock: its offset is %llds, today's %llds.",
                   (unsigned long long)session->value.titleId, (long long)session->value.clockOffsetSeconds,
                   (long long)g_timeOffset);
    }

    // One offset goes with a batch, so a slice written under another clock
    // waits for the next one.
    if (g_wholeJournal == NULL && !out->empty() &&
        out->front().clockOffsetSeconds != session->value.clockOffsetSeconds) {
        *batchFull = true;
        *session = PendingSession{};
        return;
    }

    // A slice that would take the batch past its events waits for the next one.
    if (g_wholeJournal == NULL && !out->empty()) {
        size_t events = session->value.events.size();
        for (const PlayJournalSession& queued : *out) events += queued.events.size();
        if (events > MAX_BATCH_EVENTS) {
            *batchFull = true;
            *session = PendingSession{};
            return;
        }
    }

    if (!session->hasAccountLogin) {
        UserInfo user = {};
        if (getUserForPlayLaunch(session->value.titleId, session->launchIndex, session->launchTimestamp, &user)) {
            session->value.accountHint = resolveServerAccount(cfg, &user);
            session->value.accountHintProfileId = user.uid_string;
        }
    }

    // Nothing in the journal names an account for this launch. That is what a
    // homebrew port or a custom-id forwarder looks like from here: it never asks
    // for a profile, so it never opens one, so pdm has no account event to
    // record and no per-user statistics to fall back on either.
    //
    // The loop saw this launch and settled on an owner while the game ran, and
    // live status went up under that profile. The closed session follows it:
    // one launch filed under two answers is worse than either.
    if (!session->hasAccountLogin && session->value.accountHint.empty()) {
        char seenUid[33] = {};
        AccountUid uid = {};
        UserInfo user = {};
        if (findLaunchOwner(session->value.titleId, session->launchTimestamp, session->lastBoundaryTimestamp,
                            seenUid) &&
            getConfiguredDefaultUser(seenUid, &uid) && getUserInfo(&uid, &user)) {
            session->value.accountHint = resolveServerAccount(cfg, &user);
            session->value.accountHintProfileId = user.uid_string;

            if (firstReportForTitle(session->value.titleId)) {
                writeToLog("[Journal] %016llX names no account — filing its sessions under %s, as live status did.",
                           (unsigned long long)session->value.titleId, session->value.accountHint.c_str());
            }
        }
    }

    // Otherwise the console's standing answer is used, when it has one: its only
    // profile, or the profile the owner named in defaultUid. That is not
    // guessing at whoever is at hand — it is a fact about the console in the
    // first case and the owner's own instruction in the second.
    if (!session->hasAccountLogin && session->value.accountHint.empty()) {
        AccountUid uid = {};
        UserInfo user = {};
        if ((getOnlyRegisteredUser(&uid) || getConfiguredDefaultUser(cfg.defaultUid.c_str(), &uid)) &&
            getUserInfo(&uid, &user)) {
            session->value.accountHint = resolveServerAccount(cfg, &user);
            session->value.accountHintProfileId = user.uid_string;

            // Said once per title. Unlike a drop these sessions do reach the
            // server and do advance the watermark, so a repeat means the server
            // refused them and the line is worth seeing again.
            if (firstReportForTitle(session->value.titleId)) {
                writeToLog("[Journal] %016llX names no account — filing its sessions under %s.",
                           (unsigned long long)session->value.titleId, session->value.accountHint.c_str());
            }
        }
    }

    // Still nobody. Sending it anyway is what stalled the whole backfill: the
    // server answers "session has no account", the watermark does not move, and
    // the next round offers the same session again.
    //
    // Dropping it is the documented trade in this module — the loop never saw
    // this launch, and a session filed under whoever happens to be at hand now,
    // long after it, is worse than a session that never arrives —
    // but a silent drop would be a hole in the record nobody could see, so each
    // one says which title and when.
    if (!session->hasAccountLogin && session->value.accountHint.empty()) {
        // Said once per title, not once per scan. A dropped session never
        // advances the watermark, so every later scan finds it again and would
        // report it again — forever, at one line per heartbeat.
        if (firstReportForTitle(session->value.titleId)) {
            writeToLog("[Journal] Dropping %016llX: the journal names no account for this launch, "
                       "and no defaultUid is set.",
                       (unsigned long long)session->value.titleId);
        }

        *session = PendingSession{};
        return;
    }

    out->push_back(session->value);
    *session = PendingSession{};
}

// Sends what a launch holds up to its last focus loss as a slice of its own and
// carries on with the rest as a later part: one that opens with a launch at its
// first event and names the same profiles, so the server reads it like any
// other slice. The cut falls where it does on every scan — the same events, the
// same limit — so a part already sent is recognised by the watermark and
// skipped, and its rows keep their keys.
static void splitSession(const IngestConfig& cfg, PendingSession* session, s64 watermark, u64 steadyNow,
                         std::vector<PlayJournalSession>* out, bool* batchFull) {
    const u64 titleId = session->value.titleId;

    // A whole budget of events without one focus loss is not something a real
    // journal holds; there is nowhere to cut, so the launch is dropped, aloud.
    if (session->lastBoundaryEnd == 0) {
        if (firstReportForTitle(titleId)) {
            writeToLog("[Journal] Dropping %016llX: %d events without a focus loss to cut at.",
                       (unsigned long long)titleId, MAX_EVENTS_PER_SESSION);
        }
        *session = PendingSession{};
        return;
    }

    PendingSession rest;
    rest.active = true;
    rest.isContinuation = true;
    rest.needsLaunch = true;
    rest.hasAccountLogin = session->hasAccountLogin;
    rest.launchIndex = session->launchIndex;
    rest.launchTimestamp = session->launchTimestamp;
    rest.value.titleId = titleId;
    for (const PlayJournalEvent& event : session->value.events) {
        if (event.type != PlayJournalEventType::AccountLogin || event.account.empty()) continue;
        bool carried = false;
        for (const std::string& account : rest.carriedAccounts) carried = carried || account == event.account;
        if (!carried) rest.carriedAccounts.push_back(event.account);
    }

    std::vector<PlayJournalEvent>& events = session->value.events;
    std::vector<PlayJournalEvent> tail(std::make_move_iterator(events.begin() + session->lastBoundaryEnd),
                                       std::make_move_iterator(events.end()));
    events.resize(session->lastBoundaryEnd);

    const size_t sentBefore = out->size();
    finishSession(cfg, session, watermark, steadyNow, out, batchFull);
    if (out->size() > sentBefore) {
        writeToLog("[Journal] %016llX ran past %d events; sending it in parts.", (unsigned long long)titleId,
                   MAX_EVENTS_PER_SESSION);
    }

    // Nothing in the tail is a boundary — it is what came after the last one —
    // so the network timestamp and entry it would carry are never read.
    *session = std::move(rest);
    for (const PlayJournalEvent& event : tail) appendEvent(session, event, 0, -1);
}

// Where the last scan started in the journal, and how long the journal is: the
// entries before the start are settled, so the pair is how far an upload has
// come (playJournalProgress).
static s32 g_scanPosition = 0;
static s32 g_scanTotal = 0;

void playJournalProgress(s32* position, s32* total) {
    *position = g_scanPosition;
    *total = g_scanTotal;
}

bool collectPendingPlaySessions(const IngestConfig& cfg, const std::string& watermark, size_t maxSessions,
                                std::vector<PlayJournalSession>* out) {
    if (out == NULL || maxSessions == 0) return false;
    out->clear();

    if (!openUserServices()) {
        writeToLog("[Journal] Could not open acc/pdm services.");
        return false;
    }

    s32 total = 0;
    s32 start = 0;
    s32 end = 0;
    Result rc = pdmqryGetAvailablePlayEventRange(&total, &start, &end);
    if (R_FAILED(rc) || total <= 0) {
        closeUserServices();
        return R_SUCCEEDED(rc);
    }

    const s64 watermarkEpoch = parseServerWatermark(watermark);
    const u64 steadyNow = getSteadyNowSec();
    bool batchFull = false;
    PendingSession current;
    PdmPlayEvent events[PDM_READ_WINDOW] = {};
    // QueryPlayEvent uses a zero-based offset into the available event stream.
    // The range's start/end values are not valid offsets on all firmwares.
    bool placeable = g_steadyRunStart >= 0;
    int64_t skewBefore = 0;
    if (placeable) {
        const bool measuredBefore = journalSteadySkew(&skewBefore);
        placeable = measureNewestEntry(total, events);
        // Another gap: the steady clock may have restarted before the module
        // started, with no entry to show it until now.
        int64_t skew = 0;
        journalSteadySkew(&skew);
        if (measuredBefore && skew != skewBefore) g_steadyRunStart = -1;
    }
    if (g_steadyRunStart < 0) {
        g_steadyRunStart = findSteadyRunStart(total, events);
        if (g_steadyRunStart > 0) {
            writeToLog("[Journal] The steady clock last restarted at entry %d of %d; older entries are placed "
                       "by their network time.", g_steadyRunStart, total);
        } else if (g_steadyRunStart < 0) {
            writeToLog("[Journal] Could not find where the steady clock last restarted; the scan waits.");
            closeUserServices();
            return false;
        }
        placeable = measureNewestEntry(total, events);
    }
    if (!placeable) {
        static bool waitAnnounced = false;
        if (!waitAnnounced) {
            waitAnnounced = true;
            writeToLog("[Journal] The newest entries do not show how the clocks relate; the scan waits for a new one.");
        }
        closeUserServices();
        return false;
    }

    writeTrace("      pdm: findScanStart (bisection)");
    s32 offset = findScanStart(total, watermarkEpoch, steadyNow);
    if (offset > 0) offset = backUpToOpenLaunch(offset, events);
    g_scanPosition = offset;
    g_scanTotal = total;

    // Said once: the journal's size is the number that explains how long a scan
    // takes, and it was guesswork until it appeared here.
    static bool sizeAnnounced = false;
    if (!sizeAnnounced) {
        sizeAnnounced = true;
        writeToLog("[Journal] The play journal holds %d entries; this scan starts at %d.", total, offset);
    }

    bool stopped = false;
    while (out->size() < maxSessions && !batchFull && offset < total) {
        if (g_wholeJournal != NULL && !g_wholeJournal->reached(offset - g_scanPosition, total - g_scanPosition)) {
            stopped = true;
            break;
        }
        s32 count = 0;
        memset(events, 0, sizeof(events));
        rc = pdmqryQueryPlayEvent(offset, events, PDM_READ_WINDOW, &count);
        if (R_FAILED(rc) || count <= 0) break;

        for (s32 i = 0; i < count && out->size() < maxSessions && !batchFull; i++) {
            const s32 entryIndex = offset + i;
            const PdmPlayEvent& raw = events[i];

            if (raw.play_event_type == PdmPlayEventType_Applet) {
                PlayJournalEventType type;
                if (!applicationEventType(raw, &type)) continue;
                const u64 titleId = playEventProgramId(raw);

                if (type == PlayJournalEventType::Launch) {
                    // A new launch closes a crash-truncated predecessor at its
                    // last focus loss, exactly as NX Activity Log does.
                    finishSession(cfg, &current, watermarkEpoch, steadyNow, out, &batchFull);
                    if (out->size() >= maxSessions || batchFull) break;
                    startSession(&current, titleId, entryIndex, raw);
                    continue;
                }

                if (!current.active || (titleId & ~0xFFFULL) != (current.value.titleId & ~0xFFFULL)) continue;
                appendEvent(&current, {type, raw.timestamp_user, raw.timestamp_steady, std::string(), std::string()},
                            raw.timestamp_network, entryIndex);

                if (type == PlayJournalEventType::Exit) {
                    finishSession(cfg, &current, watermarkEpoch, steadyNow, out, &batchFull);
                    if (batchFull) break;
                } else if (current.value.events.size() >= MAX_EVENTS_PER_SESSION) {
                    splitSession(cfg, &current, watermarkEpoch, steadyNow, out, &batchFull);
                }
            } else if (raw.play_event_type == PdmPlayEventType_Account && current.active &&
                       (raw.event_data.account.type == 0 || raw.event_data.account.type == 1)) {
                UserInfo user = {};
                std::string account;
                std::string profileId;
                if (getUserForPlayEventIndex(entryIndex, &user)) {
                    account = resolveServerAccount(cfg, &user);
                    profileId = user.uid_string;
                }

                const PlayJournalEventType type = raw.event_data.account.type == 0
                                                      ? PlayJournalEventType::AccountLogin
                                                      : PlayJournalEventType::AccountLogout;
                appendEvent(&current, {type, raw.timestamp_user, raw.timestamp_steady, account, profileId},
                            raw.timestamp_network, entryIndex);
                if (current.value.events.size() >= MAX_EVENTS_PER_SESSION) {
                    splitSession(cfg, &current, watermarkEpoch, steadyNow, out, &batchFull);
                }
            }
        }

        offset += count;
        if (count < PDM_READ_WINDOW) break;
    }

    closeUserServices();

    if (stopped) {
        out->clear();
        return false;
    }
    if (R_FAILED(rc)) {
        writeToLog("[Journal] pdmqryQueryPlayEvent failed at %d (0x%08X).", offset, rc);
        out->clear();
        return false;
    }

    // Named only now, with acc and pdm:qry closed, and only the sessions that
    // go: the scan itself meets every launch since the watermark.
    for (PlayJournalSession& session : *out) {
        if (g_wholeJournal != NULL && !g_wholeJournal->reached(total - g_scanPosition, total - g_scanPosition)) {
            out->clear();
            return false;
        }
        char name[513] = {};
        if (getTitleName(session.titleId, name, sizeof(name))) session.consoleTitle = name;
    }

    if (!out->empty()) {
        writeToLog("[Journal] Prepared %u closed session(s) newer than %s.", (unsigned)out->size(),
                   watermark.empty() ? "the beginning" : watermark.c_str());
    }
    return true;
}

bool collectWholeJournal(const IngestConfig& cfg, const std::string& watermark, JournalReader* reader,
                         std::vector<PlayJournalSession>* out) {
    g_wholeJournal = reader;
    const bool read = collectPendingPlaySessions(cfg, watermark, SIZE_MAX, out);
    g_wholeJournal = NULL;
    return read;
}
