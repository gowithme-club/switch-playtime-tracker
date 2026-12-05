#pragma once

// The installer keeps itself current. Opened, it asks GitHub for the latest
// release; when that is newer than itself it downloads the release's file
// beside itself and has the homebrew loader open it next. The new copy then
// updates the module as any copy does, and deletes this one (old_copies.hpp).

#include <functional>
#include <string>
#include <vector>

#include "release_notes.hpp"

namespace app {

/// What the new copy is opened with, so that it does not look for an update
/// again: a release whose file says it is older than its tag would otherwise
/// be downloaded over and over.
constexpr const char* kUpdatedArgument = "--updated";

struct Release {
    std::string version;  ///< "1.5.0"
    std::string tag;      ///< as GitHub names it, "v1.5.0"
    std::string url;      ///< the release's .nro
    long long size = 0;   ///< bytes
    std::string sha256;   ///< lowercase hex, empty when GitHub gave none
    /// What it and every release since this copy's change, newest first;
    /// empty when they could not be read.
    std::vector<ReleaseNotes> notes;
};

/// The latest release, when it is newer than `ownVersion` and carries this
/// installer's file under its own name, with what changed since `ownVersion`
/// as its CHANGELOG.md tells it. False offline, and when nothing newer is out.
bool findNewerRelease(const std::string& ownVersion, Release* release);

/// Downloads `release` into `folder` (as cardFolder gives it) under its own
/// name, and returns that path; "" when the download stops short or is not
/// the file the release describes. `progress` is told the fraction done.
std::string downloadRelease(const Release& release, const std::string& folder,
                            const std::function<void(float)>& progress);

}  // namespace app
