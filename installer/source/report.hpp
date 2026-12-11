#pragma once

// A report for support, ingest v1 (docs/ingest-api-v1-client.md in the server
// repository, "POST /ingest/v1/report"): the module's logs and the files it
// keeps on the card, sent when the player asks. The server answers with a
// short code the player quotes to support.

#include <string>

#include "pairing.hpp"
#include "settings_file.hpp"

namespace app {

struct ReportAnswer {
    std::string code;   ///< empty when the report was not taken
    HttpAnswer answer;  ///< why
};

/// Sends the module's files and `factsJson`, a JSON object of what the
/// installer knows about the console. The config goes without its token. A
/// console that is not linked sends it too, named by `deviceName` and
/// `consoleId` as in a pairing request.
ReportAnswer sendReport(const Settings& settings, const std::string& factsJson, const std::string& deviceName,
                        const std::string& consoleId);

}  // namespace app
