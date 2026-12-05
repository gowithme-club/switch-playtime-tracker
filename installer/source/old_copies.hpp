#pragma once

// This installer's other copies on the card. Every release carries its
// version in its name (gowithme.club_v1.3.1.nro), so a new one is put beside
// the old rather than over it, and the homebrew menu would list both. Opened,
// the installer deletes the copies where the menu looks for apps: the
// `switch` folder and each folder directly in it. It keeps the file it was
// opened from and any copy newer than itself. Free of libnx, so the host
// tests run it on a folder of their own.

#include <string>

namespace app {

/// The version of a file named like this installer: "1.3.1" for
/// "gowithme.club_v1.3.1.nro", "" for "gowithme.club.nro" (the name up to
/// 1.3.0). False for any other name. Case is ignored, as the card ignores it.
bool installerCopyVersion(const std::string& name, std::string* version);

/// The name a release's file has on the card: "gowithme.club_v1.5.0.nro".
std::string installerFileName(const std::string& version);

/// The folder holding the file at `path`, as the card's device names it:
/// "sdmc:/switch" for "sdmc:/switch/gowithme.club_v1.4.0.nro", quotes aside,
/// and for "/switch/gowithme.club_v1.4.0.nro". "" for a path in any other
/// form, a NULL one included.
std::string cardFolder(const char* path);

/// Whether two paths name the same file on the card, case, quotes, doubled
/// slashes and the "sdmc:" device aside.
bool samePath(const std::string& a, const std::string& b);

/// Deletes the copies of this installer in `root` and in the folders directly
/// in it, except `self` (the path the installer was opened from) and copies
/// newer than `ownVersion`, and the ".part" files of downloads cut off. When `self` cannot be found, as a file or among
/// the copies, nothing is deleted: the open copy could not be told apart.
/// Returns how many files were deleted.
int removeOldCopies(const std::string& root, const char* self, const std::string& ownVersion);

}  // namespace app
