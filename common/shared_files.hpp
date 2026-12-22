#pragma once

// Files the module and the installer use to talk to each other on the card:
// they are separate processes and share nothing else.

/// The module's log since it last started, and the one before that: a start
/// keeps the log it finds as the previous one, so a report for support still
/// holds what led to a restart.
#define LOG_FILE "sdmc:/config/gowithme.club/log.txt"
#define LOG_PREVIOUS_FILE "sdmc:/config/gowithme.club/log.prev.txt"

/// Written by the module after every journal pass, read by the installer to
/// show the upload's progress: {"behind": bool, "through": "<ISO>", "error":
/// code of what holds the upload up, "" while it goes on, "position": entry,
/// "total": entries, "sessions", "games", "seconds": this upload's counts}.
/// "seconds" is of play, and 0 once some of it turns out to be stored already.
/// The installer removes it when it links the console again, so a new account
/// never sees the old one's progress.
#define HISTORY_FILE "sdmc:/config/gowithme.club/history.json"

/// Written by whichever of the two sends the history, read by the one that sends
/// next: the moment, unix seconds, the history is owed from when the server has
/// newer sessions than one it did not take (history_owed.hpp). There only while
/// something is. A new link leaves it: the server may know the console.
#define HISTORY_OWED_FILE "sdmc:/config/gowithme.club/history-owed"

/// Written by the module from its heartbeat's answer, read by the installer to
/// name the owner, show their page as a QR code and say what this console has
/// recorded: {"url": "<profileUrl>", "seconds": of play, "games": told apart}.
/// "url" is empty while the owner has no page on the site, and the two counts
/// are left out when the server sent none. The installer removes the file
/// when it links the console again.
#define PROFILE_FILE "sdmc:/config/gowithme.club/profile.json"

/// Present while the module cannot reach the server: written after two
/// heartbeats in a row failed, removed by the first that goes through and at
/// the module's start. {"since": <unix seconds>, "refused": whether the server
/// answers but does not know the console's key}. While it is there and the
/// module runs, the installer shows the console as offline; a refused one it
/// links again, and then removes the file.
#define LINK_FILE "sdmc:/config/gowithme.club/link.json"

/// Written by the module when the server stores sessions, read by the
/// installer to show what went up lately: {"sessions": [{"name", "seconds",
/// "ended": unix seconds}]}, the three that ended last, newest first. The
/// installer removes it when it links the console again.
#define RECENT_FILE "sdmc:/config/gowithme.club/recent.json"

/// Rewritten every second with a counter while the installer is open, removed
/// when it closes. A counter the module has not seen before means someone is
/// watching the upload, so it drains at full speed even though the system
/// reports an application running (the homebrew menu, or a game it was
/// started over). A counter that stops changing is an installer that is gone.
#define INSTALLER_OPEN_FILE "sdmc:/config/gowithme.club/installer-open"
/// While the installer sends the history itself, the counter is followed by
/// this word, and the module leaves the journal alone.
#define INSTALLER_UPLOADING "upload"

/// Written by the module once it has stepped aside for the installer's upload
/// and the server has had its heartbeat, which comes before any session from a
/// console it does not know. The installer removes it before it asks.
#define HISTORY_HANDOFF_FILE "sdmc:/config/gowithme.club/history-handoff"

/// What the installer's own upload of the history did, for a report.
#define INSTALLER_LOG_FILE "sdmc:/config/gowithme.club/installer-log.txt"
