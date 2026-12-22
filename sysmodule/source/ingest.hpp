#pragma once

#include <string>
#include <vector>

#include "config.hpp"
#include "http.hpp"
#include "play_journal.hpp"
#include "utilities.hpp"

/// POSTs /ingest/v1/heartbeat. `playing` is NULL when the console is awake but
/// nobody is in a game, which the server reads as "device on, live status
/// empty". `startedAtSec` is the corrected epoch second the current session
/// started, and `account` names whose session it is — both ignored when
/// `playing` is NULL.
///
/// On success `watermarkOut` receives the server's `sessionsWatermark` (empty
/// string when the server reports null). A 2xx whose answer could not be read
/// is a failure too, with the code "answer"; the caller just retries on the next
/// cycle.
///
/// `profileId` is the uid of the profile `account` names, empty when no
/// profile could be told.
HttpResult ingestHeartbeat(const IngestConfig& cfg, const AppInfo* playing, u64 startedAtSec,
                           const std::string& account, const std::string& profileId, std::string* watermarkOut);

/// GETs /ingest/v1/sync: the server's `sessionsWatermark`, and the real time
/// from the answer's `Date`, without saying anything about the console.
HttpResult ingestSync(const IngestConfig& cfg, std::string* watermarkOut);

/// Every profile the console has, sent with every heartbeat from then on: the
/// uids as `profiles`, so the site can tell a removed profile from one whose
/// name could not be read, and the names it could read as `profileNames`, so
/// the site lists each profile before it has played. Nothing is sent before
/// the first call.
void ingestSetProfiles(const std::vector<RegisteredUser>& profiles);

/// The console's own name from System Settings ("Console Nickname"), sent as
/// `deviceName` with every heartbeat so the site calls the device by it. Set
/// once at start-up, so a rename reaches the site after the module restarts;
/// nothing is sent while it is empty.
void ingestSetDeviceName(const char* name);

/// What the console runs, sent as `system` with every heartbeat so support can
/// read a report against it: the system version ("21.2.0"), the custom
/// firmware under it ("AMS 1.10.1") and whether it boots from emuMMC. Set once
/// at start-up; an empty string or a negative `emummc` leaves that field out.
void ingestSetSystem(const char* firmware, const char* cfw, int emummc);

/// The pack the SD card was set up with ("Kefir 938", "4IFIR", "UltraNX"),
/// sent in `system` beside the rest; empty for plain Atmosphère.
void ingestSetPack(const char* pack);

/// Who the console is, in `system` too: its model ("Switch OLED") and its
/// system language as the console writes it ("en-GB"). Set once at start-up;
/// an empty string leaves that field out.
void ingestSetConsole(const char* model, const char* language);

/// The overlay menu on the card ("Ultrahand", "Tesla", "none"), whether its
/// own switch for notifications is on (negative where the overlay cannot show
/// any, which leaves the field out) and whether the module's is (`toasts`).
/// Set before every heartbeat: a person turns either at any time.
void ingestSetOverlay(const char* overlay, int overlayNotifications, bool toasts);

/// The console's anonymous identifier (`readConsoleId` in common/), sent as
/// `consoleId` with every heartbeat so the server can recognise this console
/// when it is linked again. Set once at start-up; nothing is sent while empty.
void ingestSetConsoleId(const char* consoleId);

/// The newest release the server last named in a heartbeat answer, read from
/// the project's GitHub releases on its side ("" until one says so).
const char* ingestLatestVersion();

/// Whether the journal still holds sessions the server has not been sent:
/// 1 while a backfill runs out of time with more to go, 0 once a scan finds
/// nothing owed, -1 before either. Sent as `journal` with every heartbeat once
/// known, with `through` — the watermark reached — while behind, so the site
/// can say the history is still arriving and how far it has come.
void ingestSetJournal(int behind, const std::string& through);

/// How the module does, sent as `diagnostics` with every heartbeat from the
/// first call on: what support would otherwise ask the person for a report to
/// learn.
struct IngestDiagnostics {
    unsigned uptimeSec = 0;   ///< since the module started
    unsigned heapLow = 0;     ///< the least memory it has had free, in bytes
    int entries = 0;          ///< the play journal's length; 0 before it was read
    unsigned failures = 0;    ///< requests that failed
    const char* error = "";   ///< code of what keeps the history from going up now
    unsigned skipped = 0;     ///< sessions the server would not take, left out
};
void ingestSetDiagnostics(const IngestDiagnostics& diagnostics);

/// One session the server newly stored, as it named and timed it.
struct IngestStoredSession {
    std::string titleName;  ///< server's name, or the bare title id
    int seconds = 0;        ///< the server's own duration
    int totalSeconds = 0;   ///< the person's lifetime in the game; 0 when the server did not say
    bool recent = false;    ///< ended within the last two days — worth a toast
    u64 ended = 0;          ///< the server's end of the session, unix seconds; 0 when unknown
};

/// What one play-sessions POST achieved, for the toast after a backfill.
struct IngestBatchResult {
    int accepted = 0;      ///< rows the server newly took
    int duplicates = 0;    ///< rows it had already
    int recent = 0;        ///< of those, how many ended within the last two days
    int totalSeconds = 0;  ///< summed over every accepted row
    /// How old a stored session may be and still get a toast. The first run
    /// drains the console's whole journal — years of launches, a few every
    /// minute — and a toast for each of those is noise, not news.
    static const int RECENT_SEC = 2 * 24 * 3600;
    /// The first few accepted rows, capped at `MAX_KEPT` so a long backfill
    /// does not grow the heap by the size of its own answer.
    static const size_t MAX_KEPT = 3;
    std::vector<IngestStoredSession> kept;
    /// The `MAX_KEPT` accepted rows that ended last, newest first, for the
    /// installer's list of what went up lately (RECENT_FILE).
    std::vector<IngestStoredSession> latest;
};

/// Sends complete raw PDM journal slices. The server owns account selection,
/// focus-time calculation, filtering and deduplication. `sessions` is consumed:
/// it is emptied and its memory freed once the body has gone out, before the
/// answer arrives.
/// Fails with the code "answer" when the server took the batch and its answer
/// could not be read. `resultOut`, when non-NULL, is filled from the answer,
/// and left empty when the batch failed.
HttpResult ingestPlaySessions(const IngestConfig& cfg, std::vector<PlayJournalSession>* sessions,
                              std::string* watermarkOut, IngestBatchResult* resultOut = NULL);
