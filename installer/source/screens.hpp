#pragma once

// What the installer shows, one full screen at a time, in the console's
// language (Russian, otherwise English). Like canvas.hpp, free of libnx.

#include <stdint.h>

#include <string>

#include "canvas.hpp"

namespace app {

enum class Lang { Ru, En };

enum class Screen {
    Welcome,        ///< what this is, for a console not linked yet
    Installing,     ///< copying the module onto the card
    Connecting,     ///< asking the server for a code
    Pairing,        ///< the code and its QR code
    Linked,         ///< the console has a key
    ConfirmRemove,  ///< "remove the module?"
    Removed,
    Failed,
};

/// Why `Failed` is shown; the screen says what to do about each.
enum class Failure {
    None,
    Install,  ///< the module could not be written or started
    Offline,  ///< the server could not be reached
    Refused,  ///< the server answered, but not with a code
};

struct ScreenState {
    Lang lang = Lang::En;
    Screen screen = Screen::Installing;
    int welcomePage = 0;  ///< of kWelcomePages
    std::string version;  ///< this installer's, which is its module's

    std::string moduleVersion;  ///< installed now; empty when there is none
    bool moduleRunning = false;

    std::string code;         ///< six digits
    std::string pairUrl;      ///< what the QR code opens
    std::string pairAddress;  ///< what the screen says to type, "gowithme.club/switch"
    int secondsLeft = 0;      ///< until the code is replaced
    bool retrying = false;    ///< the last poll did not reach the server

    bool justPaired = false;
    std::string consoleName;

    /// The overlay's key combination as its config writes it ("L+R+DUP"),
    /// empty when no overlay is installed.
    std::string overlayCombo;

    // The module's journal upload (HISTORY_FILE), while the console is linked.
    bool historyKnown = false;
    bool historyBehind = false;
    std::string historyThrough;   ///< ISO; the date the upload has reached
    float historyFraction = 0;    ///< of the journal's entries settled, 0–1
    int historySessions = 0;      ///< sent in this upload so far
    int historyGames = 0;         ///< told apart in this upload so far
    int historySeconds = 0;       ///< the play time this upload has brought
    /// A steady clock in milliseconds, for the light that runs along the
    /// progress bar while the upload goes on.
    uint32_t clockMs = 0;

    Failure failure = Failure::None;
    std::string failureDetail;  ///< a result code or HTTP status, for support
};

/// The onboarding a console not linked yet opens on, page by page.
constexpr int kWelcomePages = 2;

struct Assets {
    Fonts fonts;
    const uint8_t* wordmark = nullptr;  ///< RGBA
    int wordmarkWidth = 0;
    int wordmarkHeight = 0;
};

/// "L+R+DUP" as the controller's own button glyphs, "" when a key is not one
/// the overlay's config knows.
std::string overlayComboGlyphs(const std::string& combo);

/// Paints the whole 1280×720 screen for `state`.
void drawScreen(Canvas& canvas, const Assets& assets, const ScreenState& state);

}  // namespace app
