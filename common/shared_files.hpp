#pragma once

// Files the module and the installer use to talk to each other on the card:
// they are separate processes and share nothing else.

/// Written by the module after every journal pass, read by the installer to
/// show the upload's progress: {"behind": bool, "through": "<ISO>",
/// "position": entry, "total": entries, "sessions", "games", "seconds": this
/// upload's counts}. The installer removes it when it links
/// the console again, so a new account never sees the old one's progress.
#define HISTORY_FILE "sdmc:/config/gowithme.club/history.json"

/// Written by the module from its heartbeat's answer, read by the installer to
/// name the owner, show their page as a QR code and say what this console has
/// recorded: {"url": "<profileUrl>", "seconds": of play, "games": told apart}.
/// "url" is empty while the owner has no page on the site, and the two counts
/// are left out when the server sent none. The installer removes the file
/// when it links the console again.
#define PROFILE_FILE "sdmc:/config/gowithme.club/profile.json"

/// Rewritten every second with a counter while the installer is open, removed
/// when it closes. A counter the module has not seen before means someone is
/// watching the upload, so it drains at full speed even though the system
/// reports an application running (the homebrew menu, or a game it was
/// started over). A counter that stops changing is an installer that is gone.
#define INSTALLER_OPEN_FILE "sdmc:/config/gowithme.club/installer-open"
