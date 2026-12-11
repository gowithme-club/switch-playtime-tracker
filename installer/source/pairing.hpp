#pragma once

// Pairing by code, ingest v1 (docs/ingest-api-v1-client.md in the server
// repository, "Pairing by code"): ask for a code and a secret, show the code,
// poll with the secret until someone enters the code on the site. The secret
// then becomes the module's token.

#include <string>

namespace app {

struct HttpAnswer {
    long status = 0;  ///< 0 when nothing came back
    int curlCode = 0;
    std::string body;
};

struct PairingStart {
    std::string code;
    std::string secret;
    int intervalSeconds = 5;
    HttpAnswer answer;  ///< why `code` is empty
};

enum class PollResult {
    Pending,
    Paired,
    Expired,  ///< the code ran out or the server forgot it: ask for another
    Unreachable,
};

/// What a failed request is called on the screen, for support: "HTTP 503",
/// "curl 6".
std::string describeFailure(const HttpAnswer& answer);

/// POSTs `body` as JSON, as the console `token` names when it is not empty,
/// and waits `timeoutSeconds` at most for the whole exchange.
HttpAnswer postText(const std::string& url, const std::string& body, const std::string& token, long timeoutSeconds);

/// `profile` is the nickname of the console's user whose games are the
/// owner's, the same the module sends as a session's `account`; empty when
/// the console could not say.
PairingStart startPairing(const std::string& ingestUrl, const std::string& deviceName, const std::string& consoleId,
                          const std::string& profile);

PollResult pollPairing(const std::string& ingestUrl, const std::string& secret);

}  // namespace app
