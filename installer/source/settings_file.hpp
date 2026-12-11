#pragma once

// The module's config.json: the installer reads the server address and the
// token from it and writes the token the pairing hands over. Every other key
// is the person's own and is kept as it is.

#include <string>

namespace app {

/// The site and ingest address unless `ingestUrl` overrides it, as the module's
/// DEFAULT_INGEST_URL (sysmodule/source/config.hpp).
constexpr const char* kDefaultIngestUrl = "http://gowithme.club";

struct Settings {
    std::string token;
    std::string ingestUrl = kDefaultIngestUrl;  ///< no trailing slash
    bool toasts = true;                         ///< the module's `ultrahandNotify`: on unless switched off
};

/// The config the module reads.
Settings readSettings();

/// Writes `token` (or, when empty, removes it) into config.json, through a
/// temporary file. The module notices the change on
/// its next pass and starts or stops reporting. False when it could not write.
bool writeToken(const std::string& token);

/// config.json as text with its token taken out, for a report; empty when
/// there is no config.
std::string configWithoutToken();

/// Writes the module's `ultrahandNotify`, the same way: whether it shows a
/// notification after a game.
bool writeToasts(bool on);

}  // namespace app
