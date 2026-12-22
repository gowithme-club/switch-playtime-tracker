#pragma once

#include <switch.h>

#include <string>
#include <vector>

#include "config.hpp"

enum class PlayJournalEventType {
    Launch,
    Exit,
    InFocus,
    OutOfFocus,
    AccountLogin,
    AccountLogout,
};

struct PlayJournalEvent {
    PlayJournalEventType type;
    u64 clockTimestamp;
    u64 steadyTimestamp;
    std::string account;
    /// The uid of the profile `account` names, as 32 hex digits. The server
    /// knows a profile by it: a name changes, and two profiles can share one.
    std::string profileId;
};

struct PlayJournalSession {
    u64 titleId;
    /// The name the title gives itself on this console (getTitleName), empty
    /// when it has none. A hint for the server, never the title's identity.
    std::string consoleTitle;
    std::string accountHint;
    std::string accountHintProfileId;
    std::vector<PlayJournalEvent> events;
    /// What turns this slice's user-clock timestamps into real time. Its own,
    /// not the console's current offset: an entry written before the user
    /// clock was moved needs the offset of its own time (journalRealTime).
    s64 clockOffsetSeconds = 0;
    /// When it ended, unix seconds of real time: what the server's watermark
    /// becomes once it has the slice.
    s64 endedAt = 0;
};

/// How a reading of the journal ended.
enum class JournalScan {
    Read,        ///< `out` holds what is owed; empty when nothing is
    Unreadable,  ///< the journal did not read to its end: `out` holds what was read before
    Unclear,     ///< the newest entries do not show how the clocks relate, the next one will
    Stopped,     ///< the reader stopped it
};

/// Reads complete launch-to-close slices from Horizon's PDM journal: those that
/// ended after `after` (unix seconds, real time; 0 for the whole journal), at
/// most `maxSessions`, oldest first. The caller closes pdm/acc before doing
/// network I/O.
JournalScan collectPendingPlaySessions(const IngestConfig& cfg, s64 after, size_t maxSessions,
                                       std::vector<PlayJournalSession>* out);

/// Follows a reading of the whole journal, which takes half a minute.
class JournalReader {
public:
    /// `done` of the `total` entries to read are read, a share that only grows;
    /// false stops the reading.
    virtual bool reached(s32 done, s32 total) = 0;

protected:
    ~JournalReader() {}
};

/// The same in one pass, every slice owed at once: for a caller with the memory
/// for years of play, which the module has not. Slices written under different
/// user clocks come together, so the caller sends one clockOffsetSeconds a batch.
JournalScan collectWholeJournal(const IngestConfig& cfg, s64 after, JournalReader* reader,
                                std::vector<PlayJournalSession>* out);

/// What the last reading met and left out for good.
struct JournalLeftOut {
    int undated = 0;    ///< sessions none of whose clocks gives a possible date
    int ownerless = 0;  ///< sessions neither the journal nor the console names an owner for
    int unread = 0;     ///< entries that cannot be read, and the sessions in them
};
const JournalLeftOut& playJournalLeftOut();

/// How far the journal is settled: the entry the last scan started at, of how
/// many. Both 0 before the first scan.
void playJournalProgress(s32* position, s32* total);

/// Whether the last scan came to the journal's end, so that what it found is all
/// there is.
bool playJournalReadToEnd();

const char* playJournalEventTypeName(PlayJournalEventType type);
