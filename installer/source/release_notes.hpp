#pragma once

// What a newer release changes, as the update offer lists it: read out of the
// repository's CHANGELOG.md at that release's tag. Free of libnx, so the host
// tests read it too.

#include <string>
#include <vector>

namespace app {

/// What one release changes, as it lists it.
struct ReleaseNotes {
    std::string version;             ///< "1.6.0"
    std::vector<std::string> items;  ///< one sentence or two each
};

/// The releases in `changelog` newer than `ownVersion` and no newer than
/// `newVersion`, newest first, each with its items as plain text. The file is
/// read as CHANGELOG.md is written: a "## 1.6.0" heading per release, then
/// "- " items, wrapped onto indented lines. Another "## " heading ends a
/// release; anything else, a "### " heading too, is passed over.
std::vector<ReleaseNotes> changesSince(const std::string& changelog, const std::string& ownVersion,
                                       const std::string& newVersion);

}  // namespace app
