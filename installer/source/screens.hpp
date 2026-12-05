#pragma once

// What the installer shows, one full screen at a time, in the console's
// language (strings.hpp). Like canvas.hpp, free of libnx.

#include <stdint.h>

#include <string>
#include <vector>

#include "canvas.hpp"
#include "language.hpp"
#include "release_notes.hpp"

namespace app {

enum class Screen {
    Updating,       ///< looking for a newer installer, then downloading it
    UpdateOffer,    ///< a newer installer is out: what it changes, and whether to take it
    Welcome,        ///< what this is, for a console not linked yet
    Installing,     ///< copying the module onto the card
    Connecting,     ///< asking the server for a code
    Pairing,        ///< the code and its QR code
    Linked,         ///< the console has a key
    ConfirmRemove,  ///< "remove the sysmodule?"
    Removed,
    Failed,
    Help,           ///< where to write, as QR codes
};

/// Why `Failed` is shown; the screen says what to do about each.
enum class Failure {
    None,
    Install,  ///< the module could not be written or started
    Offline,  ///< the server could not be reached
    Refused,  ///< the server answered, but not with a code
};

struct ScreenState {
    Lang lang = LANG_EN;
    Screen screen = Screen::Installing;
    int welcomePage = 0;  ///< of kWelcomePages
    std::string version;  ///< this installer's, which is its module's

    /// The newer installer being offered or downloaded; empty while it is
    /// looked for.
    std::string updateVersion;
    /// The person put the newer installer off ("Later"): the header names it
    /// beside this version, and the linked screen offers it on X.
    bool updateWaiting = false;
    /// What it changes, newest release first: every release since this
    /// one, for a person may open the app again only months later.
    std::vector<ReleaseNotes> updateNotes;
    int updateScroll = 0;  ///< how far down the changes are scrolled, in pixels
    float updateFraction = 0;  ///< of its download, 0–1

    std::string moduleVersion;  ///< installed now; empty when there is none
    bool moduleRunning = false;

    std::string code;         ///< six digits
    std::string pairUrl;      ///< what the QR code opens
    std::string pairAddress;  ///< what the screen says to type, "gowithme.club/switch"
    int secondsLeft = 0;      ///< until the code is replaced
    bool retrying = false;    ///< the last poll did not reach the server

    bool justPaired = false;
    std::string consoleName;
    /// The owner's page on the site (PROFILE_FILE), empty until the module's
    /// heartbeat has brought it or while the owner has no nickname.
    std::string profileUrl;
    /// What this console has recorded to the owner's profile (PROFILE_FILE);
    /// the linked screen shows it only when known.
    bool statsKnown = false;
    int statSeconds = 0;
    int statGames = 0;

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

    Screen helpFrom = Screen::Linked;  ///< where help was opened, and where B on it goes back to
};

/// Whether the help screen also offers to link again and to remove the
/// module: only when it was opened from a linked console, and not while the
/// history uploads, which either would cut off.
inline bool helpManages(const ScreenState& state) {
    return state.helpFrom == Screen::Linked && !state.historyBehind;
}

/// The onboarding a console not linked yet opens on, page by page.
constexpr int kWelcomePages = 2;

/// A picture from installer/assets: width and height as 32-bit little-endian
/// words, then straight RGBA. Points into the bytes it was read from.
struct Image {
    const uint8_t* rgba = nullptr;
    int width = 0;
    int height = 0;
};

/// `data` as an Image, or an empty one when it is shorter than it says.
Image imageFrom(const std::vector<uint8_t>& data);

struct Assets {
    Fonts fonts;
    Image wordmark;
    // The services the help screen links, in their own marks.
    Image telegram;
    Image discord;
    Image github;
    /// The gamepad drawn beside a module that is not running.
    Image emblem;
};

/// Whether `fonts` draw every string the screens show in `lang`: a console
/// whose fonts lack a script is better shown English than gaps.
bool fontsCover(const Fonts& fonts, Lang lang);

/// How far the changes on `UpdateOffer` can be scrolled down: 0 when they
/// fit.
int updateScrollLimit(const Assets& assets, const ScreenState& state);

/// Paints the whole 1280×720 screen for `state`.
void drawScreen(Canvas& canvas, const Assets& assets, const ScreenState& state);

}  // namespace app
