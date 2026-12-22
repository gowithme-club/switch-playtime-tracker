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

// How often one read of the journal is tried, and how far apart: pdm has busy
// moments.
#define READ_ATTEMPTS 3
#define READ_RETRY_NS 100000000ULL

// How many reads back from the end the newest entries are looked for, when the
// very newest cannot be read.
#define NEWEST_MAX_READS 32

// A steady timestamp lower than the one before it by more than this marks a
// restart of the steady clock; within one run it never goes down at all.
#define STEADY_RESTART_SLACK_SEC 60

// Titles whose launches the journal cannot attribute, or cannot date, and the
// entries it cannot read, already written to the log once, so the same line is
// not put on the SD card on every heartbeat for the rest of the console's uptime.
static std::vector<u64> g_ownerlessReported;
static std::vector<u64> g_undatedReported;
static std::vector<u64> g_unreadReported;
static const size_t REPORT_LIMIT = 32;

// True the first time it is asked about a title or an entry. Past the limit it
// stops remembering and starts saying true again — a full list means something
// is very wrong, and the log is how it would be found.
static bool firstReport(std::vector<u64>* reported, u64 what) {
    for (u64 known : *reported) {
        if (known == what) return false;
    }
    if (reported->size() < REPORT_LIMIT) reported->push_back(what);
    return true;
}

// Set while the whole journal is read in one pass (collectWholeJournal): the
// slices are all kept, and whoever sends them cuts the batches.
static JournalReader* g_wholeJournal = NULL;
static JournalLeftOut g_leftOut;

const JournalLeftOut& playJournalLeftOut() { return g_leftOut; }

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

// Reads `wanted` entries from `from` on. Where the read beside this one failed
// too (`besideUnread`), one try is enough: damage runs on for hundreds of entries.
static bool readEntries(s32 from, PdmPlayEvent* buffer, s32 wanted, bool besideUnread, s32* count) {
    Result rc = 0;
    for (int attempt = 0; attempt < (besideUnread ? 1 : READ_ATTEMPTS); attempt++) {
        if (attempt > 0) svcSleepThread(READ_RETRY_NS);
        *count = 0;
        memset(buffer, 0, sizeof(PdmPlayEvent) * wanted);
        rc = pdmqryQueryPlayEvent(from, buffer, wanted, count);
        if (R_SUCCEEDED(rc)) return true;
    }
    *count = 0;
    if (!besideUnread && firstReport(&g_unreadReported, (u64)from)) {
        writeToLog("[Journal] Could not read %d entries from %d on (0x%08X).", wanted, from, rc);
    }
    return false;
}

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

        // The scan's own windows: entries it can read are not given up for
        // those beside them. What it cannot read ends the launch there, too.
        const s32 from = (position - 1) / PDM_READ_WINDOW * PDM_READ_WINDOW;
        s32 count = 0;
        if (!readEntries(from, buffer, position - from, false, &count) || count <= 0) return start;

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

// Finds it. On a console whose clock never restarted this reads the whole
// journal, so whoever reads the whole journal is told how far it is. `searched`
// is how many entries it read. False when it was stopped.
static bool findSteadyRunStart(s32 total, PdmPlayEvent* buffer, s32* searched) {
    s64 later = 0;
    bool haveLater = false;
    bool unread = false;
    // The run holds everything from here on. What cannot be read before it may
    // be of either run, and counts as older: placed by its network time.
    s32 runStart = total;
    g_steadyRunStart = -1;

    for (s32 position = total; position > 0;) {
        *searched = total - position;
        if (g_wholeJournal != NULL && !g_wholeJournal->reached(*searched, 2 * total)) return false;
        const s32 from = position > PDM_READ_WINDOW ? position - PDM_READ_WINDOW : 0;
        s32 count = 0;
        unread = !readEntries(from, buffer, position - from, unread, &count);

        for (s32 i = count - 1; i >= 0; i--) {
            const s64 steady = (s64)buffer[i].timestamp_steady;
            if (steady == 0) continue;
            if (haveLater && steady > later + STEADY_RESTART_SLACK_SEC) {
                g_steadyRunStart = runStart;
                writeToLog("[Journal] The steady clock last restarted at entry %d of %d; older entries are placed "
                           "by their network time.", g_steadyRunStart, total);
                return true;
            }
            later = steady;
            haveLater = true;
            runStart = from + i;
        }

        position = from;
    }

    *searched = total;
    g_steadyRunStart = unread ? runStart : 0;
    return true;
}

static bool inCurrentSteadyRun(s32 entryIndex) {
    return g_steadyRunStart >= 0 && entryIndex >= g_steadyRunStart;
}

// The newest entries of the current steady run measure the journal's steady
// time against the steady clock (measureJournalSteadyClock) before any entry is
// placed: the first, from the newest, that can. Unclear when none can and one of
// them sits far from the steady clock: the user clock was moved after the last
// entry, and placing by a gap nobody has measured would put sessions months
// away. The next game writes an entry that measures it.
static JournalScan measureNewestEntry(s32 total, PdmPlayEvent* buffer) {
    s32 from = total;
    s32 count = 0;
    bool unread = false;
    for (int reads = 0; count == 0 && from > 0 && reads < NEWEST_MAX_READS; reads++) {
        const s32 end = from;
        from = end > PDM_READ_WINDOW ? end - PDM_READ_WINDOW : 0;
        unread = !readEntries(from, buffer, end - from, unread, &count);
    }
    if (count == 0) return JournalScan::Unreadable;

    bool unclear = false;
    for (s32 i = count - 1; i >= 0 && inCurrentSteadyRun(from + i); i--) {
        const PdmPlayEvent& entry = buffer[i];
        const SkewReading reading =
            measureJournalSteadyClock(entry.timestamp_user, entry.timestamp_network, (s64)entry.timestamp_steady);
        if (reading == SkewReading::Known) return JournalScan::Read;
        unclear = unclear || reading == SkewReading::Unclear;
    }
    int64_t skew = 0;
    return !unclear || journalSteadySkew(&skew) ? JournalScan::Read : JournalScan::Unclear;
}

// What placing an entry needs: where the current steady run begins, looked for
// once, and how the journal's steady time sits against the clock's, measured
// every time. `searched` entries were read for it.
static JournalScan prepareClocks(s32 total, PdmPlayEvent* buffer, s32* searched) {
    *searched = 0;
    int64_t skewBefore = 0, skew = 0;
    const bool measuredBefore = journalSteadySkew(&skewBefore);
    JournalScan measured = JournalScan::Read;
    if (g_steadyRunStart >= 0) {
        measured = measureNewestEntry(total, buffer);
        journalSteadySkew(&skew);
    }
    // Another gap: the steady clock may have restarted before the module
    // started, with no entry to show it until now.
    if (g_steadyRunStart < 0 || (measuredBefore && skew != skewBefore)) {
        if (!findSteadyRunStart(total, buffer, searched)) return JournalScan::Stopped;
        measured = measureNewestEntry(total, buffer);
        // pdm has stopped answering, so the search may have ended early.
        if (measured == JournalScan::Unreadable) g_steadyRunStart = -1;
    }
    if (measured == JournalScan::Unclear) {
        static bool waitAnnounced = false;
        if (!waitAnnounced) {
            waitAnnounced = true;
            writeToLog("[Journal] The newest entries do not show how the clocks relate; the scan waits for a new one.");
        }
    }
    return measured;
}

// When the entry at `at` was written, by it or the first after it that can be
// read and placed in time, up to `end`; 0 when none can. `at` moves to that
// entry. Each try looks twice as far on: damage runs on for hundreds of entries.
static s64 timeFrom(s32* at, s32 end, s64 steadyNow) {
    s32 step = PDM_PROBE_WINDOW;
    for (s32 from = *at; from < end; from += step, step *= 2) {
        PdmPlayEvent probe[PDM_PROBE_WINDOW] = {};
        s32 count = 0;
        if (R_FAILED(pdmqryQueryPlayEvent(from, probe, PDM_PROBE_WINDOW, &count))) continue;

        // Real time, not the user clock: a clock moved since makes the user
        // timestamps jump, and a bisection over them lands anywhere.
        for (s32 i = 0; i < count && from + i < end; i++) {
            if (probe[i].timestamp_user == 0) continue;
            const s64 timestamp =
                journalRealTime(probe[i].timestamp_user, probe[i].timestamp_network, (s64)probe[i].timestamp_steady,
                                steadyNow, inCurrentSteadyRun(from + i));
            if (timestamp == 0) continue;
            *at = from + i;
            return timestamp;
        }
    }
    return 0;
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
// hundreds of sequential reads. Too early a start is always safe, only slower,
// so a stretch that cannot answer counts as newer than the watermark, unless
// what comes after it is not.
static s32 findScanStart(s32 total, s64 after, s64 steadyNow) {
    // Nothing on the server yet: the oldest sessions are the ones owed, and the
    // scan stops on its own after maxSessions of them. Starting at zero is both
    // correct and cheap here.
    if (after == 0) return 0;
    if (total <= PDM_READ_WINDOW) return 0;

    const s64 target = after - SCAN_START_LOOKBACK_SEC;
    s32 low = 0;
    s32 high = total;  // Lowest index known to be newer than the target.

    while (low < high) {
        const s32 middle = low + (high - low) / 2;
        s32 at = middle;
        const s64 timestamp = timeFrom(&at, high, steadyNow);
        if (timestamp == 0 || timestamp > target) {
            high = middle;
        } else {
            low = at + 1;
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
    /// The logins of the launch so far, their account and its profile alone.
    std::vector<PlayJournalEvent> carriedAccounts;
    PlayJournalSession value;
};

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
        for (PlayJournalEvent login : session->carriedAccounts) {
            login.clockTimestamp = event.clockTimestamp;
            login.steadyTimestamp = event.steadyTimestamp;
            session->value.events.push_back(login);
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

static void finishSession(const IngestConfig& cfg, PendingSession* session, s64 after, s64 steadyNow,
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
                                             (s64)session->lastBoundarySteady, steadyNow,
                                             inCurrentSteadyRun(session->lastBoundaryEntry));
    // No clock of its own gives a date it could have been played on.
    if (correctedEnd == 0) {
        g_leftOut.undated++;
        if (firstReport(&g_undatedReported, session->value.titleId)) {
            writeToLog("[Journal] Dropping %016llX: its clocks give no possible date (user %llu, network %llu, "
                       "steady %lld).", (unsigned long long)session->value.titleId,
                       (unsigned long long)session->lastBoundaryTimestamp,
                       (unsigned long long)session->lastBoundaryNetwork, (long long)session->lastBoundarySteady);
        }
        *session = PendingSession{};
        return;
    }
    if (correctedEnd <= after) {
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
    session->value.endedAt = correctedEnd;
    session->value.clockOffsetSeconds = correctedEnd - (s64)session->lastBoundaryTimestamp;
    // Said when it changes: years of play may have been written under the same.
    static s64 offsetSaid = 0;
    if (llabs(session->value.clockOffsetSeconds - g_timeOffset) > 60 &&
        llabs(session->value.clockOffsetSeconds - offsetSaid) > 60) {
        offsetSaid = session->value.clockOffsetSeconds;
        writeToLog("[Journal] From %016llX on, written under another user clock: its offset is %llds, today's %llds.",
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

            if (firstReport(&g_ownerlessReported, session->value.titleId)) {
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
            if (firstReport(&g_ownerlessReported, session->value.titleId)) {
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
        g_leftOut.ownerless++;
        // Said once per title, not once per scan. A dropped session never
        // advances the watermark, so every later scan finds it again and would
        // report it again — forever, at one line per heartbeat.
        if (firstReport(&g_ownerlessReported, session->value.titleId)) {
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
static void splitSession(const IngestConfig& cfg, PendingSession* session, s64 after, s64 steadyNow,
                         std::vector<PlayJournalSession>* out, bool* batchFull) {
    const u64 titleId = session->value.titleId;

    // A whole budget of events without one focus loss is not something a real
    // journal holds; there is nowhere to cut, so the launch is dropped, aloud.
    if (session->lastBoundaryEnd == 0) {
        if (firstReport(&g_ownerlessReported, titleId)) {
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
        for (const PlayJournalEvent& login : rest.carriedAccounts) carried = carried || login.account == event.account;
        if (!carried) rest.carriedAccounts.push_back(event);
    }

    std::vector<PlayJournalEvent>& events = session->value.events;
    std::vector<PlayJournalEvent> tail(std::make_move_iterator(events.begin() + session->lastBoundaryEnd),
                                       std::make_move_iterator(events.end()));
    events.resize(session->lastBoundaryEnd);

    const size_t sentBefore = out->size();
    finishSession(cfg, session, after, steadyNow, out, batchFull);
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
static bool g_scanToEnd = false;

void playJournalProgress(s32* position, s32* total) {
    *position = g_scanPosition;
    *total = g_scanTotal;
}

bool playJournalReadToEnd() { return g_scanToEnd; }

JournalScan collectPendingPlaySessions(const IngestConfig& cfg, s64 after, size_t maxSessions,
                                       std::vector<PlayJournalSession>* out) {
    out->clear();
    g_leftOut = JournalLeftOut{};
    g_scanToEnd = false;

    if (!openUserServices()) {
        writeToLog("[Journal] Could not open acc/pdm services.");
        return JournalScan::Unreadable;
    }

    s32 total = 0;
    s32 start = 0;
    s32 end = 0;
    Result rc = pdmqryGetAvailablePlayEventRange(&total, &start, &end);
    if (R_FAILED(rc) || total <= 0) {
        closeUserServices();
        if (R_SUCCEEDED(rc)) return JournalScan::Read;
        writeToLog("[Journal] pdmqryGetAvailablePlayEventRange failed (0x%08X).", rc);
        return JournalScan::Unreadable;
    }

    const s64 steadyNow = getSteadyNowSec();
    bool batchFull = false;
    PendingSession current;
    PdmPlayEvent events[PDM_READ_WINDOW] = {};
    s32 searched = 0;
    const JournalScan clocks = prepareClocks(total, events, &searched);
    if (clocks != JournalScan::Read) {
        closeUserServices();
        return clocks;
    }

    // QueryPlayEvent uses a zero-based offset into the available event stream.
    // The range's start/end values are not valid offsets on all firmwares.
    writeTrace("      pdm: findScanStart (bisection)");
    s32 offset = findScanStart(total, after, steadyNow);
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

    // The search above is part of the same wait, for whoever watches it.
    const s32 work = searched + total - g_scanPosition;
    JournalScan scan = JournalScan::Read;
    // Where the entries that cannot be read begin, while the scan is in them.
    // They are passed over and the launches in them left out, which must not
    // cost the person everything played since.
    s32 unreadFrom = -1;
    bool cutShort = false;  // `out` ends with the launch they cut, up to its last focus loss
    while ((unreadFrom >= 0 || (out->size() < maxSessions && !batchFull)) && offset < total) {
        if (g_wholeJournal != NULL && !g_wholeJournal->reached(searched + offset - g_scanPosition, work)) {
            scan = JournalScan::Stopped;
            break;
        }
        // The same windows wherever a scan starts: what cannot be read cuts a
        // launch at the same place every time, so its rows keep their keys.
        const s32 wanted = PDM_READ_WINDOW - offset % PDM_READ_WINDOW;
        s32 count = 0;
        if (!readEntries(offset, events, wanted, unreadFrom >= 0, &count)) {
            if (unreadFrom < 0) {
                unreadFrom = offset;
                const size_t before = out->size();
                finishSession(cfg, &current, after, steadyNow, out, &batchFull);
                cutShort = out->size() > before;
            }
            offset += wanted;
            continue;
        }
        if (unreadFrom >= 0) {
            // Read by now, they are no damage: pdm was busy. The next scan reads
            // on from there.
            if (readEntries(unreadFrom, events, PDM_READ_WINDOW - unreadFrom % PDM_READ_WINDOW, true, &count)) break;
            g_leftOut.unread += offset - unreadFrom;
            static s32 said = -1;
            if (said != unreadFrom) {
                said = unreadFrom;
                writeToLog("[Journal] Left out what was played in entries %d to %d: they cannot be read.", unreadFrom,
                           offset - 1);
            }
            unreadFrom = -1;
            continue;
        }
        if (count <= 0) break;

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
                    finishSession(cfg, &current, after, steadyNow, out, &batchFull);
                    if (out->size() >= maxSessions || batchFull) break;
                    startSession(&current, titleId, entryIndex, raw);
                    continue;
                }

                if (!current.active || (titleId & ~0xFFFULL) != (current.value.titleId & ~0xFFFULL)) continue;
                appendEvent(&current, {type, raw.timestamp_user, raw.timestamp_steady, std::string(), std::string()},
                            raw.timestamp_network, entryIndex);

                if (type == PlayJournalEventType::Exit) {
                    finishSession(cfg, &current, after, steadyNow, out, &batchFull);
                    if (batchFull) break;
                } else if (current.value.events.size() >= MAX_EVENTS_PER_SESSION) {
                    splitSession(cfg, &current, after, steadyNow, out, &batchFull);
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
                    splitSession(cfg, &current, after, steadyNow, out, &batchFull);
                }
            }
        }

        offset += count;
    }
    g_scanToEnd = offset >= total && unreadFrom < 0 && out->size() < maxSessions && !batchFull;
    if (unreadFrom >= 0 && scan == JournalScan::Read) {
        scan = JournalScan::Unreadable;
        // The rest of that launch may read the next time: it goes up whole then.
        if (cutShort) out->pop_back();
    }

    closeUserServices();

    // Named only now, with acc and pdm:qry closed, and only the sessions that
    // go: the scan itself meets every launch since `after`.
    for (PlayJournalSession& session : *out) {
        if (g_wholeJournal != NULL && !g_wholeJournal->reached(work, work)) scan = JournalScan::Stopped;
        if (scan == JournalScan::Stopped) break;
        char name[513] = {};
        if (getTitleName(session.titleId, name, sizeof(name))) session.consoleTitle = name;
    }
    if (scan == JournalScan::Stopped) {
        out->clear();
        return scan;
    }

    if (!out->empty()) {
        char since[32] = "the beginning";
        if (after != 0) formatIso8601((u64)after, since, sizeof(since));
        writeToLog("[Journal] Prepared %u closed session(s) newer than %s.", (unsigned)out->size(), since);
    }
    return scan;
}

JournalScan collectWholeJournal(const IngestConfig& cfg, s64 after, JournalReader* reader,
                                std::vector<PlayJournalSession>* out) {
    g_wholeJournal = reader;
    const JournalScan scan = collectPendingPlaySessions(cfg, after, SIZE_MAX, out);
    g_wholeJournal = NULL;
    return scan;
}
