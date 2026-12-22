#pragma once

#include <string>

#include "config.hpp"
#include "ingest.hpp"

/// The closed sessions of the play journal, sent by the module a few at a time
/// after every heartbeat the server accepts, for as long as it is behind. How
/// it stands goes to the server (ingestSetJournal) and to the installer
/// (HISTORY_FILE).

/// Whether the installer is open (INSTALLER_OPEN_FILE), and whether it is sending
/// the history itself (INSTALLER_UPLOADING).
bool installerIsOpen();
bool installerSendsHistory();

/// Call whenever the config was read: another link is another upload. Whether
/// it is another.
bool journalUploadLinkedAs(const IngestConfig& cfg);

struct JournalPass {
    bool handedOver = false;   ///< the installer sends the history: nothing was done here
    IngestBatchResult stored;  ///< what the server newly has from this pass, summed
};

/// One pass, after an accepted heartbeat that answered with `watermark`. Up to
/// JOURNAL_DRAIN_SEC long, a few seconds while a game runs (`playing`).
JournalPass passJournalUpload(const IngestConfig& cfg, std::string* watermark, bool playing);

/// What keeps the history from going up now, as a short code: the last request's
/// (HttpResult), "journal" for one that cannot be read, "clocks" for one that
/// cannot be placed in time; "" when nothing does.
const char* journalUploadError();

/// Sessions left out since the start because the server would not take them.
unsigned journalUploadLeftOut();
