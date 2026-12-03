#pragma once

// The module on the card: what is installed, putting this installer's copy in
// place, starting it, and taking it away.

#include <switch.h>

#include <string>

namespace app {

constexpr u64 kModuleProgramId = 0x4200000000505341ULL;

struct ModuleState {
    std::string version;  ///< from its toolbox.json; empty when not installed
    bool running = false;
    std::string error;    ///< what failed, for the screen; empty on success
};

/// Compares "1.2.3" strings by number; a missing or malformed one sorts first.
int compareVersions(const std::string& a, const std::string& b);

/// What is there now, without changing anything.
ModuleState inspectModule();

/// Puts the bundled module (romfs:/module) in place unless the same or a newer
/// version is already installed, turns it on at boot, and makes sure it runs.
/// A running older module is stopped only once the new file is fully written,
/// and the file replaces it by rename, so a failure leaves the old one working.
ModuleState installModule(const std::string& bundledVersion);

/// Stops the module and deletes its folder. Its config and log stay, so
/// installing again later picks up the same link.
ModuleState removeModule();

}  // namespace app
