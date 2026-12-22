#include "screens.hpp"

#include "strings.hpp"

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include <string>
#include <utility>
#include <vector>

namespace app {

namespace {

// The site's dark theme (src/public/tokens.css in the server repository).
constexpr Color kBackground = rgb(0x16181a);
constexpr Color kRaised = rgb(0x2b2e31);
constexpr Color kSurface = rgb(0x202225);
constexpr Color kText = rgb(0xf2f3f4);
constexpr Color kMuted = rgb(0x9a9ea3);
constexpr Color kBrand = rgb(0xc7f547);
constexpr Color kDanger = rgb(0xff7b72);
// `line`: white at 0x24 over whatever is under it.
constexpr Color kLine = rgb(0xffffff);
constexpr int kLineAlpha = 0x24;

// Controller buttons in Nintendo's extension font, the filled ones.
constexpr const char* kButtonA = "";
constexpr const char* kButtonB = "";
constexpr const char* kButtonX = "";
constexpr const char* kButtonY = "";
constexpr const char* kButtonPlus = "";
constexpr const char* kButtonMinus = "";

// The frame, in pixels of the 1280×720 screen (one unit of the standard is a
// pixel here): margins of 7.5% of the width, a header, the body and a footer
// under a rule.
constexpr int kWidth = 1280;
constexpr int kHeight = 720;
constexpr int kLeft = 96;
constexpr int kRight = kWidth - 96;
constexpr int kHeaderTop = 66;
constexpr int kHeaderHeight = 40;
constexpr int kBodyTop = 176;
constexpr int kBodyBottom = kHeight - 104;
constexpr int kFooterTop = kHeight - 96;
constexpr int kFooterMiddle = kFooterTop + 48;
// The band a screen set on the middle is centred in: from under the header
// to just over the footer's rule.
constexpr int kMiddleTop = 112;
constexpr int kMiddleBottom = kFooterTop - 8;

// The only distances between things.
constexpr int kS1 = 8;
constexpr int kS2 = 16;
constexpr int kS3 = 24;
constexpr int kS4 = 32;
constexpr int kS5 = 48;

// A lead is kept to a measure a line can be read across.
constexpr int kLeadWidth = 720;
// QR codes on white, padding included: the one beside a screen's text, and
// the three in a row on Help.
constexpr int kSideQr = 260;
// The owner's page on the linked screen: smaller, it is not what the screen is for.
constexpr int kProfileQr = 220;
// The widest the list of last sessions gets.
constexpr int kRecentWidth = 660;
constexpr int kSmallQr = 200;
// The first screen's lead runs wider than a lead under a title.
constexpr int kWelcomeLeadWidth = 900;
// A tile of the linked screen: a number over its word.
constexpr int kQrPadding = 14;
constexpr int kSurfaceRadius = 16;
// The disc of a button glyph, and the dots beside a status and under the
// onboarding.
constexpr int kButtonDisc = 30;
constexpr int kStatusDot = 12;
constexpr int kPageDot = 10;

// One level of the type scale: its size, the height of its line, and whether
// it is bold.
struct Type {
    float size;
    float lineHeight;
    bool bold;
};

// Five sizes and nothing else. The system font has one weight, so bold is
// the regular face thickened by half a pixel on each side.
constexpr Type kCode{100, 100, true};
constexpr Type kDisplay{60, 63, true};
constexpr Type kTitle{44, 50.6f, true};
constexpr Type kBody{26, 35.88f, false};
constexpr Type kBodyBold{26, 35.88f, true};
constexpr Type kCaption{22, 30.8f, false};
constexpr float kBoldSpread = 0.5f;

struct Action {
    const char* button;
    std::string label;
    bool primary = false;
    bool danger = false;  ///< what it does cannot be undone
};

std::string say(const ScreenState& state, Text text) { return kTexts[text][state.lang]; }

/// `pattern` with its `slot` ("{}" unless named) replaced by `value`.
std::string format(const std::string& pattern, const std::string& value, const char* slot = "{}") {
    std::string out = pattern;
    size_t at = out.find(slot);
    if (at != std::string::npos) out.replace(at, strlen(slot), value);
    return out;
}

void drawImage(Canvas& canvas, const Image& image, int x, int y) {
    if (image.rgba != nullptr) blitRgba(canvas, image.rgba, image.width, image.height, x, y);
}

// Where the baseline of a line of `size` falls in a line box of `type` that
// starts at `top`.
float baselineIn(const Assets& assets, const Type& type, float size, float top) {
    return top + (type.lineHeight - size) / 2 + fontAscent(assets.fonts, size);
}

// One line of `type` in its line box from `top`; set smaller when wider than
// `maxWidth` (0 for no limit), so a long translation stays on its line.
// Returns its width.
int drawLine(Canvas& canvas, const Assets& assets, const std::string& text, float x, float top, const Type& type,
             Color color, int maxWidth = 0, float tracking = 0) {
    float size = type.size;
    if (maxWidth > 0) {
        const int width = textWidth(assets.fonts, text, size, tracking);
        if (width > maxWidth) size = size * maxWidth / width;
    }
    return drawText(canvas, assets.fonts, text, x, (int)lroundf(baselineIn(assets, type, size, top)), size, color,
                    type.bold ? kBoldSpread : 0, tracking);
}

// One line centred on `centre`.
void drawLineCentred(Canvas& canvas, const Assets& assets, const std::string& text, float centre, float top,
                     const Type& type, Color color, int maxWidth) {
    int width = textWidth(assets.fonts, text, type.size);
    if (width > maxWidth) width = maxWidth;
    drawLine(canvas, assets, text, centre - width / 2.0f, top, type, color, maxWidth);
}

// A paragraph of `type` from `top`; returns where the next line would start.
float drawLines(Canvas& canvas, const Assets& assets, const std::string& text, float x, float top, int maxWidth,
                const Type& type, Color color, const Mark* mark = nullptr) {
    const int lines = drawParagraph(canvas, assets.fonts, text, x, baselineIn(assets, type, type.size, top), maxWidth,
                                    type.size, type.lineHeight, color, type.bold ? kBoldSpread : 0, mark);
    return top + lines * type.lineHeight;
}

// The wordmark left, this version right; while a newer one waits, its offer
// beside it in the brand colour.
void drawHeader(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    drawImage(canvas, assets.wordmark, kLeft, kHeaderTop + (kHeaderHeight - assets.wordmark.height) / 2);
    const float top = kHeaderTop + (kHeaderHeight - kCaption.lineHeight) / 2;
    const std::string offer =
        state.updateWaiting && !state.updateVersion.empty() ? format(say(state, T_UPDATE_TO), state.updateVersion) : "";
    const std::string version = offer.empty() ? state.version : state.version + " · ";
    float x = kRight - textWidth(assets.fonts, offer, kCaption.size) - textWidth(assets.fonts, version, kCaption.size);
    x += drawLine(canvas, assets, version, x, top, kCaption, kMuted);
    if (!offer.empty()) drawLine(canvas, assets, offer, x, top, kCaption, kBrand);
}

// The screen's title at the top of the body; returns where it ends.
float drawTitle(Canvas& canvas, const Assets& assets, const std::string& title, int maxWidth = kRight - kLeft,
                float top = kBodyTop) {
    drawLine(canvas, assets, title, kLeft, top, kTitle, kText, maxWidth);
    return top + kTitle.lineHeight;
}

// The rule over the footer and the actions along its right end, the primary
// one last, its button in the brand colour. Returns where the actions begin.
float drawFooter(Canvas& canvas, const Assets& assets, const std::vector<Action>& actions) {
    blendRect(canvas, kLeft, kFooterTop, kRight - kLeft, 2, kLine, kLineAlpha);
    const float top = kFooterMiddle - kBody.lineHeight / 2;
    float x = kRight;
    for (auto it = actions.rbegin(); it != actions.rend(); ++it) {
        x -= textWidth(assets.fonts, it->label, kBody.size);
        drawLine(canvas, assets, it->label, x, top, kBody, kText);
        x -= kS1 + kButtonDisc;
        drawSymbol(canvas, assets.fonts, it->button, x + kButtonDisc / 2.0f, kFooterMiddle, kButtonDisc,
                   it->danger ? kDanger : it->primary ? kBrand : kText);
        x -= kS4;
    }
    return x + kS4;
}

// A dot and a line about the tracker, from `top`; returns where it ends. A
// line a little too long for its column is set smaller, down to the caption's
// size, and only a longer one is wrapped.
float drawStatus(Canvas& canvas, const Assets& assets, const std::string& text, float top, Color dot, int maxWidth) {
    fillRoundRect(canvas, kLeft, (int)lroundf(top + (kBody.lineHeight - kStatusDot) / 2), kStatusDot, kStatusDot,
                  kStatusDot / 2, dot);
    const float x = kLeft + kStatusDot + kS1;
    const int room = maxWidth - kStatusDot - kS1;
    const int width = textWidth(assets.fonts, text, kBody.size);
    if (width > room && width * kCaption.size <= room * kBody.size) {
        drawLine(canvas, assets, text, x, top, kBody, kMuted, room);
        return top + kBody.lineHeight;
    }
    return drawLines(canvas, assets, text, x, top, room, kBody, kMuted);
}

// Bottom left on the pairing screen, while the tracker is not running.
void drawModuleStatus(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    fillCircle(canvas, kLeft + kStatusDot / 2, kFooterMiddle, kStatusDot / 2, kDanger);
    drawLine(canvas, assets, say(state, T_TRACKER_DOWN), kLeft + kStatusDot + kS1,
             kFooterMiddle - kCaption.lineHeight / 2, kCaption, kMuted, 480);
}

// Under the lead while the tracker is not running: where to look whether it
// is there and switched on, the overlay's Sysmodules, and the keys this
// console opens it with. One line from `top`, no wider than `maxWidth`, the
// keys included: the words give way to them.
void drawOverlayHint(Canvas& canvas, const Assets& assets, const ScreenState& state, float top, int maxWidth) {
    const std::string combo = overlayComboGlyphs(state.overlayCombo);
    if (combo.empty()) return;
    const int keys = kS1 + textWidth(assets.fonts, combo, kBody.size);
    const int label = drawLine(canvas, assets, say(state, T_OVERLAY_HINT), kLeft, top, kBody, kMuted, maxWidth - keys);
    drawLine(canvas, assets, combo, kLeft + label + kS1, top, kBody, kText);
}

// The overlay's own switch is off, and how it is turned back on: small print
// from (`x`, `top`), no wider than `maxWidth`; the button is left out when
// the overlay does not listen for it or the line has no room.
void drawOverlayOff(Canvas& canvas, const Assets& assets, const ScreenState& state, float x, float top, int maxWidth) {
    const std::string label = say(state, T_NOTIFY_OFF);
    const std::string hold = say(state, T_NOTIFY_HOLD);
    const size_t slot = hold.find("{}");
    const std::string before = "  \u00b7  " + hold.substr(0, slot == std::string::npos ? 0 : slot);
    const std::string after = slot == std::string::npos ? "" : hold.substr(slot + 2);
    const int total = textWidth(assets.fonts, label + before + after, kCaption.size) +
                      textWidth(assets.fonts, kButtonMinus, kBody.size);
    if (!state.notificationsHotkey || slot == std::string::npos || total > maxWidth) {
        drawLine(canvas, assets, label, x, top, kCaption, kDanger, maxWidth);
        return;
    }
    x += drawLine(canvas, assets, label, x, top, kCaption, kDanger);
    x += drawLine(canvas, assets, before, x, top, kCaption, kMuted);
    x += drawLine(canvas, assets, kButtonMinus, x, top + (kCaption.lineHeight - kBody.lineHeight) / 2, kBody, kText);
    drawLine(canvas, assets, after, x, top, kCaption, kMuted);
}

// Which page of the onboarding this is, as dots at the left of the footer.
void drawPageDots(Canvas& canvas, const ScreenState& state) {
    for (int page = 0; page < kWelcomePages; page++) {
        fillCircle(canvas, kLeft + kPageDot / 2 + page * (kPageDot + kS1), kFooterMiddle, kPageDot / 2,
                   page == state.welcomePage ? kBrand : kRaised);
    }
}

void drawQrCode(Canvas& canvas, const std::string& url, int x, int y, int size) {
    drawQr(canvas, url, x, y, size, kQrPadding, kSurfaceRadius);
}

std::string spacedCode(const std::string& code) {
    return code.size() == 6 ? code.substr(0, 3) + " " + code.substr(3) : code;
}

// The code to type and the QR code to scan, side by side.
void drawPairing(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    const int qrX = kRight - kSideQr;
    const int width = qrX - kS5 - kLeft;
    float top = drawTitle(canvas, assets, say(state, T_LINK_CONSOLE), width) + kS2;
    // The address to type stands out of the lead.
    const std::string pattern = say(state, T_PAIR_LEAD);
    const size_t slot = pattern.find("{}");
    Mark address;
    if (slot != std::string::npos) {
        address.from = slot;
        address.to = slot + state.pairAddress.size();
        address.color = kText;
    }
    top = drawLines(canvas, assets, format(pattern, state.pairAddress), kLeft, top,
                    width < kLeadWidth ? width : kLeadWidth, kBody, kMuted, &address) +
          kS4;
    drawLine(canvas, assets, spacedCode(state.code), kLeft, top, kCode, kText, width, 2);
    top += kCode.lineHeight + kS1;

    char clock[16];
    const int seconds = state.secondsLeft < 0 ? 0 : state.secondsLeft;
    snprintf(clock, sizeof(clock), "%d:%02d", seconds / 60, seconds % 60);
    const std::string under =
        !state.retrying                         ? format(say(state, T_PAIR_EXPIRES), clock)
        : state.network == Network::WifiOff     ? say(state, T_WIFI_TURN_ON)
        : state.network == Network::NoInternet  ? say(state, T_CHECK_NETWORK)
                                                : say(state, T_PAIR_RETRYING);
    top = drawLines(canvas, assets, under, kLeft, top, width, kCaption, state.retrying ? kDanger : kMuted);
    // Nothing is pressed here once the phone has done its part.
    if (!state.retrying) top = drawLines(canvas, assets, say(state, T_PAIR_AUTO), kLeft, top, width, kCaption, kMuted);

    // The code's middle on the text's middle.
    drawQrCode(canvas, state.pairUrl, qrX, (int)lroundf(kBodyTop + (top - kBodyTop - kSideQr) / 2), kSideQr);
    if (!state.moduleRunning) drawModuleStatus(canvas, assets, state);
    drawFooter(canvas, assets, {{kButtonMinus, say(state, T_HELP)}, {kButtonB, say(state, T_EXIT)}});
}

// "2024-02-15T…" as the person's language writes a date.
std::string formatDate(const ScreenState& state, const std::string& iso) {
    int year = 0, month = 0, day = 0;
    if (sscanf(iso.c_str(), "%d-%d-%d", &year, &month, &day) != 3 || month < 1 || month > 12) return "";
    std::string date = say(state, T_DATE);
    date = format(date, std::to_string(day), "{day}");
    date = format(date, say(state, (Text)(T_MONTH_1 + month - 1)), "{month}");
    return format(date, std::to_string(year), "{year}");
}

// The same without the year, for a day not long past.
std::string formatDay(const ScreenState& state, const std::string& iso) {
    int year = 0, month = 0, day = 0;
    if (sscanf(iso.c_str(), "%d-%d-%d", &year, &month, &day) != 3 || month < 1 || month > 12) return "";
    std::string date = say(state, T_DATE_SHORT);
    date = format(date, std::to_string(day), "{day}");
    return format(date, say(state, (Text)(T_MONTH_1 + month - 1)), "{month}");
}

// Which of a plural's three rows a number takes in the person's language.
int pluralForm(const ScreenState& state, int n) {
    switch (kPluralRules[state.lang]) {
        case PLURAL_ONE:
            return n == 1 ? 0 : 1;
        case PLURAL_FR:
            return n < 2 ? 0 : 1;
        case PLURAL_RU: {
            // 1 игра, 2 игры, 5 игр, 21 игра, 11 игр
            const int tens = n % 100, units = n % 10;
            if (tens >= 11 && tens <= 14) return 2;
            return units == 1 ? 0 : units >= 2 && units <= 4 ? 1 : 2;
        }
        case PLURAL_NONE:
            break;
    }
    return 0;
}

// 1,037 in English, 1 037 in Russian, 1.037 in German.
std::string grouped(const ScreenState& state, int n) {
    const std::string digits = std::to_string(n), separator = say(state, T_THOUSANDS);
    std::string out;
    for (size_t i = 0; i < digits.size(); i++) {
        if (i > 0 && (digits.size() - i) % 3 == 0) out += separator;
        out += digits[i];
    }
    return out;
}

// `n` with the form of `first`'s plural that it takes: "121 games".
std::string counted(const ScreenState& state, Text first, int n) {
    return format(say(state, (Text)(first + pluralForm(state, n))), grouped(state, n));
}

// Hours from one on, minutes below: "275 h", "45 min".
std::string playTime(const ScreenState& state, int seconds) {
    if (seconds >= 3600) return format(say(state, T_HOURS_SHORT), grouped(state, seconds / 3600));
    return format(say(state, T_MINUTES_SHORT), std::to_string(seconds / 60));
}

std::string historyCounts(const ScreenState& state) {
    std::string counts = counted(state, T_GAMES_0, state.historyGames) + "  ·  " +
                         counted(state, T_SESSIONS_0, state.historySessions);
    if (state.historySeconds > 0) counts += "  ·  " + playTime(state, state.historySeconds);
    return counts;
}

// A soft light that runs along the filled part of the bar, once every
// 1.6 seconds: the upload is alive even while the date stands still. It stays
// inside the bar's straight run, clear of the rounded ends.
void drawShimmer(Canvas& canvas, int x, int y, int width, int height, uint32_t clockMs, int strength = 150) {
    const int from = x + height / 2, to = x + width - height / 2;
    const int band = 180;
    if (to - from < band / 3) return;
    const int travel = (to - from) + band;
    const int centre = from - band / 2 + (int)((clockMs % 1600) * (uint32_t)travel / 1600);
    for (int column = centre - band / 2; column < centre + band / 2; column++) {
        if (column < from || column >= to) continue;
        const float distance = (float)(column - centre) / (band / 2.0f);
        const float light = 1.0f - distance * distance;
        if (light > 0) blendRect(canvas, column, y, 1, height, rgb(0xffffff), (int)(light * light * strength));
    }
}

// A progress bar from the left margin, `width` long; returns how much of it
// is filled.
int drawBar(Canvas& canvas, int y, int width, float fraction) {
    fillRoundRect(canvas, kLeft, y, width, 8, 4, kRaised);
    fraction = fraction < 0 ? 0 : fraction > 1 ? 1 : fraction;
    const int filled = (int)(width * fraction);
    if (filled >= 8) fillRoundRect(canvas, kLeft, y, filled, 8, 4, kBrand);
    return filled;
}

// The journal upload the module is doing in the background, in place of the
// numbers while it goes on; returns where it ends. `cut`: it stands still, with
// no connection.
float drawHistory(Canvas& canvas, const Assets& assets, const ScreenState& state, float top, int width, bool cut) {
    const int loading = drawLine(canvas, assets, say(state, T_HISTORY_LOADING), kLeft, top, kBody, kText, width);
    const std::string date = formatDate(state, state.historyThrough);
    if (!date.empty()) {
        // On the bar's right end, made smaller rather than run into the label.
        const std::string reached = format(say(state, T_HISTORY_REACHED), date);
        const int room = width - loading - kS3;
        int reachedWidth = textWidth(assets.fonts, reached, kCaption.size);
        if (reachedWidth > room) reachedWidth = room;
        drawLine(canvas, assets, reached, kLeft + width - reachedWidth, top + (kBody.lineHeight - kCaption.lineHeight) / 2,
                 kCaption, kMuted, room);
    }
    top += kBody.lineHeight + kS1;
    const int barY = (int)lroundf(top);
    const int filled = drawBar(canvas, barY, width, state.historyFraction);
    if (filled >= 8 && !cut) drawShimmer(canvas, kLeft, barY, filled, 8, state.clockMs);
    top += 8 + kS1;
    if (state.historySessions > 0) top = drawLines(canvas, assets, historyCounts(state), kLeft, top, width, kCaption, kMuted);
    return top;
}

// The history on its way from here: what goes on, that the app has to stay
// open, and how far it is. The text beside it is the linked screen's again once
// it is done, and says the app can be closed.
void drawUploading(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    const int width = kRight - kLeft;
    const auto layOut = [&](Canvas& on, float origin) {
        float top = drawTitle(on, assets, say(state, T_HISTORY_LOADING), width, origin) + kS2;
        top = drawLines(on, assets, say(state, T_HISTORY_WAIT), kLeft, top, width, kBody, kText) + kS4;
        const int barY = (int)lroundf(top);
        const int filled = drawBar(on, barY, width, state.historyShown);
        // Until there is a bar for the light to run along, it runs along the track.
        if (filled >= kS5) {
            drawShimmer(on, kLeft, barY, filled, 8, state.clockMs);
        } else {
            drawShimmer(on, kLeft + filled, barY, width - filled, 8, state.clockMs, 70);
        }
        top += 8 + kS1;
        const std::string percent =
            format(say(state, T_PERCENT), std::to_string((int)lroundf(state.historyShown * 100)));
        const int percentWidth = textWidth(assets.fonts, percent, kCaption.size);
        drawLine(on, assets, percent, kRight - percentWidth, top, kCaption, kMuted);
        if (state.historySessions > 0) {
            drawLine(on, assets, historyCounts(state), kLeft, top, kCaption, kMuted, width - percentWidth - kS3);
        }
        return top + kCaption.lineHeight;
    };
    Canvas none{nullptr, 0, 0, 0};
    layOut(canvas, kMiddleTop + (kMiddleBottom - kMiddleTop - layOut(none, 0)) / 2);
    // No primary action: the one a person presses without reading would stop it.
    drawFooter(canvas, assets, {{kButtonMinus, say(state, T_HELP)}, {kButtonB, say(state, T_EXIT)}});
}

// A number and its word, with the space the language puts between them:
// "429 hours", "429時間".
std::string numbered(const ScreenState& state, int value, Text first) {
    const bool spaced = kPluralRules[state.lang] != PLURAL_NONE;
    return grouped(state, value) + (spaced ? " " : "") + say(state, (Text)(first + pluralForm(state, value)));
}

// What this console has recorded, on one line: hours and games, then whose
// numbers they are in small print, under them when the line has no room.
// Returns where it ends.
float drawStats(Canvas& canvas, const Assets& assets, const ScreenState& state, float top, int width) {
    const std::string numbers = numbered(state, state.statSeconds / 3600, T_STAT_HOURS_0) + "  \u00b7  " +
                                numbered(state, state.statGames, T_STAT_GAMES_0);
    const int numbersWidth = drawLine(canvas, assets, numbers, kLeft, top, kBody, kText, width);
    const std::string whose = say(state, T_RECORDED_HERE);
    if (numbersWidth + kS2 + textWidth(assets.fonts, whose, kCaption.size) <= width) {
        drawLine(canvas, assets, whose, kLeft + numbersWidth + kS2, top + (kBody.size - kCaption.size) * 0.8f, kCaption,
                 kMuted);
        return top + kBody.lineHeight;
    }
    return drawLines(canvas, assets, whose, kLeft, top + kBody.lineHeight, width, kCaption, kMuted);
}

// When a recent session ended: today, yesterday, or its date, with the
// year once that is needed to tell which.
std::string sessionDay(const ScreenState& state, const RecentSession& session) {
    if (session.daysAgo == 0) return say(state, T_TODAY);
    if (session.daysAgo == 1) return say(state, T_YESTERDAY);
    // Half a year back a day and a month name one day only.
    return session.daysAgo < 180 ? formatDay(state, session.date) : formatDate(state, session.date);
}

// A session's length to the minute: "1 h 22 min", "45 min", "< 1 min".
std::string sessionLength(const ScreenState& state, int seconds) {
    const int hours = seconds / 3600, minutes = seconds % 3600 / 60;
    if (seconds < 60) return say(state, T_MINUTES_UNDER);
    if (hours == 0) return format(say(state, T_MINUTES_SHORT), std::to_string(minutes));
    const std::string whole = format(say(state, T_HOURS_SHORT), grouped(state, hours));
    return minutes == 0 ? whole : whole + " " + format(say(state, T_MINUTES_SHORT), std::to_string(minutes));
}

// `text` cut to `maxWidth` at `size`, with an ellipsis in place of what does
// not fit.
std::string fitted(const Assets& assets, const std::string& text, float size, int maxWidth) {
    if (textWidth(assets.fonts, text, size) <= maxWidth) return text;
    std::string cut = text;
    while (!cut.empty()) {
        // One character back, all of its bytes, and any space left at the end.
        // A character ends with its lead byte when read from the back.
        unsigned char gone;
        do {
            gone = (unsigned char)cut.back();
            cut.pop_back();
        } while (!cut.empty() && (gone & 0xC0) == 0x80);
        while (!cut.empty() && cut.back() == ' ') cut.pop_back();
        if (textWidth(assets.fonts, cut + "\u2026", size) <= maxWidth) return cut + "\u2026";
    }
    return "";
}

// The last sessions the site received, a heading over one line each: the
// game on the left, how long and when on the right; as many as fit above
// `bottom`, none when not one does. The list is no wider than `kRecentWidth`,
// so that it stands clear of the code beside it; a long name is cut short.
// Returns where it ends.
float drawRecent(Canvas& canvas, const Assets& assets, const ScreenState& state, float top, int width, float bottom) {
    if (width > kRecentWidth) width = kRecentWidth;
    const float head = kS4 + kCaption.lineHeight + kS1;
    const int room = (int)((bottom - top - head) / kBody.lineHeight);
    if (state.recent.empty() || room < 1) return top;
    top += kS4;
    drawLine(canvas, assets, say(state, T_RECENT_SESSIONS), kLeft, top, kCaption, kMuted, width);
    top += kCaption.lineHeight + kS1;
    int shown = 0;
    for (const RecentSession& session : state.recent) {
        if (shown++ >= room) break;
        const std::string when = sessionLength(state, session.seconds) + "  \u00b7  " + sessionDay(state, session);
        const int whenWidth = textWidth(assets.fonts, when, kCaption.size);
        drawLine(canvas, assets, when, kLeft + width - whenWidth, top + (kBody.size - kCaption.size) * 0.8f, kCaption,
                 kMuted);
        drawLine(canvas, assets, fitted(assets, session.name, kBody.size, width - whenWidth - kS3), kLeft, top, kBody,
                 kText);
        top += kBody.lineHeight;
    }
    return top;
}

// The nickname at the end of the owner's page address ("gowithme.club/Fire");
// nicknames are letters, digits, "_" and "-", so the address holds it as is.
std::string profileNick(const std::string& url) {
    const size_t slash = url.rfind('/');
    return slash == std::string::npos ? "" : url.substr(slash + 1);
}

// Two sentences as one paragraph: Japanese and Chinese put no space between
// them, only a place where the line may break.
std::string joined(const ScreenState& state, const std::string& first, const std::string& second) {
    const bool spaced = state.lang != LANG_JA && state.lang != LANG_ZH_HANS && state.lang != LANG_ZH_HANT;
    return first + (spaced ? " " : "\u200b") + second;
}

// A tracker that is not running: whose console this is, what is wrong and
// what to do, beside the gamepad.
void drawDown(Canvas& canvas, const Assets& assets, const ScreenState& state, const std::string& nick) {
    int right = kRight;
    if (assets.emblem.rgba != nullptr) {
        drawImage(canvas, assets.emblem, kRight - assets.emblem.width, kBodyTop);
        right = kRight - assets.emblem.width - kS5;
    }
    const int width = right - kLeft;
    float top = drawTitle(canvas, assets, nick.empty() ? say(state, T_LINKED_TITLE) : nick, width) + kS1;
    top = drawStatus(canvas, assets, say(state, T_TRACKER_DOWN), top, kDanger, width) + kS1;
    const int column = width < kLeadWidth ? width : kLeadWidth;
    top = drawLines(canvas, assets, joined(state, say(state, T_STARTS), say(state, T_NOT_COUNTED)), kLeft, top, column,
                    kBody, kMuted);
    drawOverlayHint(canvas, assets, state, top + kS2, column);
    std::vector<Action> actions = {{kButtonMinus, say(state, T_HELP)}};
    if (!settingsRows(state).empty()) actions.push_back({kButtonY, say(state, T_SETTINGS)});
    actions.push_back({kButtonA, say(state, T_DONE), true});
    drawFooter(canvas, assets, actions);
}

// The linked screen's text column, `width` wide, its title from `origin`
// and nothing below `bottom`; returns where it ends.
float layOutLinked(Canvas& canvas, const Assets& assets, const ScreenState& state, const std::string& nick, int width,
                   float origin, float bottom) {
    float top = drawTitle(canvas, assets, nick.empty() ? say(state, T_LINKED_TITLE) : nick, width, origin);
    // Under a nickname, what the tracker is doing; without one the title
    // already says the console is linked, and the lead says what comes next.
    // A tracker that cannot reach the server says so in either case, and that
    // nothing is lost: the console keeps the games until it can.
    // The console's own network service names the cause, and does so at once;
    // the module's missed heartbeats cover the server itself being out of reach.
    const bool wifiOff = state.network == Network::WifiOff, noInternet = state.network == Network::NoInternet;
    const bool cut = wifiOff || noInternet || state.offline;
    if (cut) {
        const Text status = wifiOff ? T_WIFI_OFF : noInternet ? T_NO_INTERNET : T_NO_CONNECTION;
        const std::string lead = wifiOff      ? joined(state, say(state, T_WIFI_TURN_ON), say(state, T_NO_CONNECTION_KEPT))
                                 : noInternet ? joined(state, say(state, T_CHECK_NETWORK), say(state, T_NO_CONNECTION_KEPT))
                                              : say(state, T_NO_CONNECTION_KEPT);
        top = drawStatus(canvas, assets, say(state, status), top + kS1, kDanger, width);
        top = drawLines(canvas, assets, lead, kLeft, top + kS1, width < kLeadWidth ? width : kLeadWidth, kBody, kMuted);
    } else {
        top = drawStatus(canvas, assets, say(state, T_RUNS_BACKGROUND), top + kS1, kBrand, width);
    }
    if (state.historyBehind) {
        top = drawHistory(canvas, assets, state, top + kS3, width, cut);
    } else if (state.justPaired && !state.historyKnown && !cut) {
        top = drawLines(canvas, assets, say(state, T_HISTORY_SOON), kLeft, top + kS3, width, kCaption, kMuted);
    } else if (state.statsKnown) {
        top = drawStats(canvas, assets, state, top + kS3, width);
    }
    if (!state.historyBehind) top = drawRecent(canvas, assets, state, top, width, bottom);
    return top;
}

// The linked console: the owner's nickname as the title, the tracker's state
// under it, what this console has recorded, and the owner's page as a QR code
// on the right with its address under it. Until the tracker's first report
// names the owner, or while they have no nickname, the title says the console
// is linked and there is no code. While the play history uploads, its
// progress stands in place of the numbers.
//
// The text is set on the middle of the body as it stands with the server in
// reach, and keeps that place when the connection goes: the title and the
// status do not move, the explanation opens under them. Only a column too
// tall for what is left under it moves up. The code has its own place on the
// middle, whatever the text beside it.
void drawLinked(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    const std::string nick = profileNick(state.profileUrl);
    if (!state.moduleRunning) {
        drawDown(canvas, assets, state, nick);
        return;
    }
    if (waitsForHistory(state)) {
        drawUploading(canvas, assets, state);
        return;
    }
    const std::string name = say(state, T_YOUR_PROFILE);
    const size_t scheme = state.profileUrl.find("://");
    const std::string address = scheme == std::string::npos ? state.profileUrl : state.profileUrl.substr(scheme + 3);
    int side = 0;
    if (!nick.empty()) {
        side = kProfileQr;
        const int nameWidth = textWidth(assets.fonts, name, kBody.size);
        const int addressWidth = textWidth(assets.fonts, address, kCaption.size);
        if (nameWidth > side) side = nameWidth;
        if (addressWidth > side) side = addressWidth;
        if (side > 400) side = 400;
    }
    const int width = side > 0 ? kRight - side - kS5 - kLeft : kRight - kLeft;
    const float band = kMiddleBottom - kMiddleTop;
    Canvas none{nullptr, 0, 0, 0};
    ScreenState calm = state;
    calm.offline = false;
    calm.network = Network::Ok;
    float origin = kMiddleTop + (band - layOutLinked(none, assets, calm, nick, width, 0, band)) / 2;
    if (state.offline || state.network == Network::WifiOff || state.network == Network::NoInternet) {
        const float over = layOutLinked(none, assets, state, nick, width, origin, kMiddleBottom) - kMiddleBottom;
        if (over > 0) origin -= over;
    }
    if (origin < kMiddleTop) origin = kMiddleTop;
    layOutLinked(canvas, assets, state, nick, width, origin, kMiddleBottom);
    if (!nick.empty()) {
        const float nameHeight = kBody.size * 1.4f;
        const float block = kProfileQr + kS1 + nameHeight + kCaption.lineHeight;
        const float centre = kRight - side / 2.0f;
        const float qrTop = kMiddleTop + (band - block) / 2;
        drawQrCode(canvas, state.profileUrl, (int)lroundf(centre - kProfileQr / 2.0f), (int)lroundf(qrTop), kProfileQr);
        const Type nameType{kBody.size, nameHeight, false};
        drawLineCentred(canvas, assets, name, centre, qrTop + kProfileQr + kS1, nameType, kBrand, side);
        drawLineCentred(canvas, assets, address, centre, qrTop + kProfileQr + kS1 + nameHeight, kCaption, kMuted, side);
    }

    // The settings are offered while they hold anything (settingsRows).
    std::vector<Action> actions = {{kButtonMinus, say(state, T_HELP)}};
    if (!settingsRows(state).empty()) actions.push_back({kButtonY, say(state, T_SETTINGS)});
    if (state.updateWaiting && !state.updateVersion.empty()) actions.push_back({kButtonX, say(state, T_UPDATE_NOW)});
    actions.push_back({kButtonA, say(state, T_DONE), true});
    drawFooter(canvas, assets, actions);
}

// Where to write, as QR codes a phone opens: the site's support contacts
// (src/public/brand.js in the server repository) and this repository, in
// three equal columns under the lead. Opened from a linked console it is also
// where that console is linked again or the tracker removed: what is seldom
// needed stays off the screen a person sees every time.
void drawHelp(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    float top = drawTitle(canvas, assets, say(state, T_HELP)) + kS2;
    // The lead takes the whole width: on two lines it would push the codes
    // onto the footer's rule.
    top = drawLines(canvas, assets, say(state, T_HELP_LEAD), kLeft, top, kRight - kLeft, kBody, kMuted) + kS4;
    struct Contact {
        const char* url;
        const Image* icon;
        const char* name;
        std::string detail;
    };
    const Contact contacts[] = {
        {"https://t.me/gowithme_club_support", &assets.telegram, "Telegram", "@gowithme_club_support"},
        {"https://discord.gg/Zyn8TFWPEv", &assets.discord, "Discord", say(state, T_SUPPORT_CHANNEL)},
        {"https://github.com/gowithme-club/switch-playtime-tracker", &assets.github, "GitHub",
         say(state, T_OPEN_SOURCE)},
    };
    const int count = sizeof(contacts) / sizeof(contacts[0]);
    // Everything in a column starts at its left edge.
    const int column = (kRight - kLeft - kS5 * (count - 1)) / count;
    float x = kLeft;
    for (const Contact& contact : contacts) {
        drawQrCode(canvas, contact.url, (int)lroundf(x), (int)lroundf(top), kSmallQr);
        const float nameTop = top + kSmallQr + kS1;
        float pen = x;
        if (contact.icon->rgba != nullptr) {
            drawImage(canvas, *contact.icon, (int)lroundf(pen),
                      (int)lroundf(nameTop + (kBody.lineHeight - contact.icon->height) / 2));
            pen += contact.icon->width + kS1;
        }
        drawLine(canvas, assets, contact.name, pen, nameTop, kBody, kText);
        drawLine(canvas, assets, contact.detail, x, nameTop + kBody.lineHeight, kCaption, kMuted, column);
        x += column + kS5;
    }
    drawFooter(canvas, assets, {{kButtonY, say(state, T_SEND_REPORT)}, {kButtonB, say(state, T_BACK), true}});
}

float drawMessage(Canvas& canvas, const Assets& assets, const std::string& title, const std::string& lead);

constexpr int kSettingsWidth = 720;

// Which of the console's users the person linking it is: their games become
// the owner's on the site. The same list as the settings, four rows at a time
// around the cursor, with a bar beside it when there are more.
constexpr int kProfileRows = 4;
constexpr int kProfileRow = 60;

void drawChooseProfile(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    float top = drawTitle(canvas, assets, say(state, T_CHOOSE_PROFILE)) + kS2;
    top = drawLines(canvas, assets, say(state, T_CHOOSE_PROFILE_LEAD), kLeft, top, kRight - kLeft, kBody, kMuted) + kS3;
    const int width = kSettingsWidth, pad = kS2;
    const int count = (int)state.profileNames.size();
    const int shown = count < kProfileRows ? count : kProfileRows;
    int first = state.profileRow - kProfileRows / 2;
    if (first > count - shown) first = count - shown;
    if (first < 0) first = 0;
    const float listTop = top;
    for (int index = first; index < first + shown; index++) {
        const int y = (int)lroundf(top);
        const bool selected = index == state.profileRow;
        if (selected) {
            fillRoundRect(canvas, kLeft - 6, y - 2, width + 12, kProfileRow + 5, 8, kBrand);
            fillRoundRect(canvas, kLeft - 3, y + 1, width + 6, kProfileRow - 1, 5, kRaised);
        } else if (index != state.profileRow + 1) {
            blendRect(canvas, kLeft, y, width, 1, kLine, kLineAlpha);
        }
        drawLine(canvas, assets, state.profileNames[index], kLeft + pad, top + (kProfileRow - kBody.lineHeight) / 2, kBody,
                 kText, width - 2 * pad);
        top += kProfileRow;
    }
    if (count > shown) {
        const int height = shown * kProfileRow;
        const int thumb = height * shown / count;
        const int x = kLeft + width + kS3;
        fillRoundRect(canvas, x, (int)lroundf(listTop), 4, height, 2, kSurface);
        fillRoundRect(canvas, x, (int)lroundf(listTop) + (height - thumb) * first / (count - shown), 4, thumb, 2, kMuted);
    }
    drawFooter(canvas, assets, {{kButtonB, say(state, T_EXIT)}, {kButtonA, say(state, T_SELECT), true}});
}

// A report for support: on its way, then the code the server gave for it,
// large enough to read off a television, or why it did not go.
void drawReport(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    if (state.reportSending) {
        drawMessage(canvas, assets, say(state, T_SENDING_REPORT), say(state, T_REPORT_CONTENTS));
        return;
    }
    if (!state.reportCode.empty()) {
        const float top = drawMessage(canvas, assets, say(state, T_REPORT_SENT), say(state, T_REPORT_CODE)) + kS4;
        drawLine(canvas, assets, state.reportCode, kLeft, top, kCode, kText, kRight - kLeft, 2);
        drawLines(canvas, assets, say(state, T_REPORT_CONTENTS), kLeft, top + kCode.lineHeight + kS3, kRight - kLeft,
                  kCaption, kMuted);
        drawFooter(canvas, assets, {{kButtonB, say(state, T_BACK), true}});
        return;
    }
    // A server that answered, though not with a code, is not the network's fault.
    const std::string lead = state.network == Network::WifiOff ? say(state, T_WIFI_TURN_ON)
                             : state.reportRefused             ? say(state, T_REFUSED_LEAD)
                                                               : say(state, T_CHECK_NETWORK);
    const float top = drawMessage(canvas, assets, say(state, T_REPORT_FAILED), lead);
    if (!state.reportDetail.empty() && state.network != Network::WifiOff && state.network != Network::NoInternet) {
        drawLines(canvas, assets, format(say(state, T_SUPPORT_CODE), state.reportDetail), kLeft, top + kS4,
                  kRight - kLeft, kCaption, kMuted);
    }
    drawFooter(canvas, assets, {{kButtonB, say(state, T_BACK)}, {kButtonA, say(state, T_TRY_AGAIN), true}});
}

// What a linked console lets its owner change, as a list of the kind the
// console's own settings use: rows between thin rules, the name on the left
// and the value on the right, the row under the cursor raised inside a green
// frame. First whether the module shows a notification after a game, with a
// line under it saying what that is, or that the overlay's own switch is off;
// then, apart, linking again and removing the tracker. The gamepad stands on
// the right, as on the first screen.
constexpr int kSettingsRow = 68;

void drawSettings(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    float top = drawTitle(canvas, assets, say(state, T_SETTINGS)) + kS3;
    const float listTop = top;
    const int width = kSettingsWidth, pad = kS2;
    const std::vector<Setting> rows = settingsRows(state);
    const auto rule = [&](float y) { blendRect(canvas, kLeft, (int)lroundf(y), width, 1, kLine, kLineAlpha); };
    for (size_t index = 0; index < rows.size(); index++) {
        const Setting row = rows[index];
        // A group opens with a rule of its own: the switch, then the rest.
        if (index == 0 || rows[index - 1] == Setting::Toasts) rule(top);
        const int y = (int)lroundf(top);
        if ((int)index == state.settingsRow) {
            fillRoundRect(canvas, kLeft - 6, y - 2, width + 12, kSettingsRow + 5, 8, kBrand);
            fillRoundRect(canvas, kLeft - 3, y + 1, width + 6, kSettingsRow - 1, 5, kRaised);
        }
        const float text = top + (kSettingsRow - kBody.lineHeight) / 2;
        const Text label = row == Setting::Toasts      ? T_SETTING_TOASTS
                           : row == Setting::LinkAgain ? T_LINK_AGAIN
                                                       : T_REMOVE_MODULE;
        int room = width - 2 * pad;
        if (row == Setting::Toasts) {
            const std::string value = say(state, state.toasts ? T_SETTING_ON : T_SETTING_OFF);
            const int valueWidth = textWidth(assets.fonts, value, kBody.size);
            drawLine(canvas, assets, value, kLeft + width - pad - valueWidth, text, kBody,
                     state.toasts ? kBrand : kMuted);
            room -= valueWidth + kS3;
        }
        drawLine(canvas, assets, say(state, label), kLeft + pad, text, kBody, row == Setting::Remove ? kDanger : kText,
                 room);
        top += kSettingsRow;
        if ((int)index != state.settingsRow && (int)index + 1 != state.settingsRow) rule(top);
        if (row == Setting::Toasts) {
            if ((int)index + 1 == state.settingsRow) rule(top);
            top += kS1 + 2;
            if (state.toasts && state.notifications == Notifications::Off) {
                drawOverlayOff(canvas, assets, state, kLeft + pad, top, width - 2 * pad);
                top += kCaption.lineHeight;
            } else {
                top = drawLines(canvas, assets, say(state, T_SETTING_TOASTS_TEXT), kLeft + pad, top, width - 2 * pad,
                                kCaption, kMuted);
            }
            top += kS4;
        }
    }
    if (assets.emblem.rgba != nullptr) {
        drawImage(canvas, assets.emblem, kRight - assets.emblem.width, (int)lroundf(listTop));
    }
    drawFooter(canvas, assets, {{kButtonB, say(state, T_BACK)}, {kButtonA, say(state, T_SELECT), true}});
}

// The changes on the update offer, by a bar down their left edge, from under
// the versions to the bottom of the body, scrolled when they do not fit.
constexpr int kNotesBar = 4;
constexpr int kNotesX = kLeft + kNotesBar + kS3;
constexpr int kNotesWidth = 960;
constexpr int kNotesTop = 302;  // the title, 8, the versions, 32
constexpr int kNotesBottom = kBodyBottom;

// Lays the changes out onto `canvas` from `top` down, and returns where they
// end; on a canvas of no size it only measures. One release goes without its
// version, which the line under the title shows; several each have theirs
// above their changes.
float layOutNotes(Canvas& canvas, const Assets& assets, const ScreenState& state, float top) {
    const bool headed = state.updateNotes.size() > 1;
    float y = top;
    for (size_t r = 0; r < state.updateNotes.size(); r++) {
        const ReleaseNotes& release = state.updateNotes[r];
        if (r > 0) y += kS4 - kS2;
        if (headed) {
            drawLine(canvas, assets, release.version, kNotesX, y, kBody, kBrand);
            y += kBody.lineHeight + kS1;
        }
        for (const std::string& item : release.items) {
            y = drawLines(canvas, assets, item, kNotesX, y, kNotesWidth, kBody, kText) + kS2;
        }
    }
    return y > top ? y - kS2 : top;
}

// Shades the changes into the background across `height` rows from the
// window's edge at `edge`: solid there, gone `height` rows in. `step` is +1
// from the top edge, -1 from the bottom. There is more past that edge.
void drawFade(Canvas& canvas, int edge, int height, int step) {
    for (int row = 0; row < height; row++) {
        const float solid = 1.0f - (float)row / height;
        blendRect(canvas, kNotesX, edge + row * step, kRight - kNotesX, 1, kBackground, (int)(255 * solid * solid));
    }
}

// A newer version, what it changes and the choice.
void drawUpdateOffer(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    const float top = drawTitle(canvas, assets, say(state, T_UPDATE_AVAILABLE)) + kS1;
    float x = kLeft;
    x += drawLine(canvas, assets, state.version + " → ", x, top, kBody, kMuted);
    drawLine(canvas, assets, state.updateVersion, x, top, kBody, kBrand);

    // The changes in a window of their own, which cuts off what is past it.
    const int height = kNotesBottom - kNotesTop;
    Canvas window{canvas.pixels + kNotesTop * canvas.stride, canvas.width, height, canvas.stride};
    const int limit = updateScrollLimit(assets, state);
    const int scroll = state.updateScroll < 0 ? 0 : state.updateScroll > limit ? limit : state.updateScroll;
    const float end = layOutNotes(window, assets, state, (float)-scroll);
    if (!state.updateNotes.empty()) {
        const int bar = limit > 0 ? height : (int)lroundf(end + scroll);
        fillRect(canvas, kLeft, kNotesTop, kNotesBar, bar, kRaised);
    }
    if (limit > 0) {
        if (scroll > 0) drawFade(canvas, kNotesTop, kS5, 1);
        if (scroll < limit) drawFade(canvas, kNotesBottom - 1, kS5, -1);
        // A scroll bar in the margin, as long beside the window as the window
        // is beside all the changes.
        const int content = height + limit;
        const int thumb = height * height / content < kS5 ? kS5 : height * height / content;
        const int barX = kRight + kS4;
        fillRoundRect(canvas, barX, kNotesTop, 4, height, 2, kRaised);
        fillRoundRect(canvas, barX, kNotesTop + (height - thumb) * scroll / limit, 4, thumb, 2, kMuted);
    }
    drawFooter(canvas, assets, {{kButtonB, say(state, T_UPDATE_LATER)}, {kButtonA, say(state, T_UPDATE_NOW), true}});
}

// A title and, under it, what it means; returns where the lead ends.
float drawMessage(Canvas& canvas, const Assets& assets, const std::string& title, const std::string& lead) {
    const float top = drawTitle(canvas, assets, title);
    if (lead.empty()) return top;
    return drawLines(canvas, assets, lead, kLeft, top + kS2, kLeadWidth, kBody, kMuted);
}

void drawFailed(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    std::string title, lead;
    switch (state.failure) {
        case Failure::Install:
            title = say(state, T_INSTALL_FAILED);
            lead = say(state, T_INSTALL_FAILED_LEAD);
            break;
        case Failure::Refused:
            title = say(state, T_REFUSED);
            lead = say(state, T_REFUSED_LEAD);
            break;
        default:
            // The console's own network service names the nearer cause.
            if (state.network == Network::WifiOff) {
                title = say(state, T_WIFI_OFF);
                lead = say(state, T_WIFI_TURN_ON);
            } else if (state.network == Network::NoInternet) {
                title = say(state, T_NO_INTERNET);
                lead = say(state, T_CHECK_NETWORK);
            } else {
                title = say(state, T_OFFLINE);
                lead = say(state, T_OFFLINE_LEAD);
            }
            break;
    }
    const float top = drawMessage(canvas, assets, title, lead);
    // A cause the console names itself needs no code for support.
    const bool named = state.failure == Failure::Offline &&
                       (state.network == Network::WifiOff || state.network == Network::NoInternet);
    if (!state.failureDetail.empty() && !named) {
        drawLines(canvas, assets, format(say(state, T_SUPPORT_CODE), state.failureDetail), kLeft, top + kS4,
                  kRight - kLeft, kCaption, kMuted);
    }
    drawFooter(canvas, assets,
               {{kButtonMinus, say(state, T_HELP)},
                {kButtonB, say(state, T_EXIT)},
                {kButtonA, say(state, T_TRY_AGAIN), true}});
}

// Where a block `height` tall starts to stand in the middle of the screen.
float middleOrigin(float height) {
    const float origin = kMiddleTop + (kMiddleBottom - kMiddleTop - height) / 2;
    return origin < kMiddleTop ? kMiddleTop : origin;
}

// What someone sees who found this file without knowing the site: what they
// have opened and what it does, then three steps from here.
void drawWelcome(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    const int width = kRight - kLeft;
    Canvas none{nullptr, 0, 0, 0};
    // Both pages stand in the middle of the screen, as the screens after
    // them do: each is laid out once unseen to learn its height.
    if (state.welcomePage == 0) {
        const int column = width < kWelcomeLeadWidth ? width : kWelcomeLeadWidth;
        const auto layOut = [&](Canvas& on, float origin) {
            float top = drawTitle(on, assets, say(state, T_WELCOME_TITLE), width, origin) + kS2;
            top = drawLines(on, assets, say(state, T_WELCOME_LEAD), kLeft, top, column, kBody, kMuted) + kS4;
            for (Text point : {T_POINT_BACKGROUND, T_POINT_HISTORY, T_POINT_FREE}) {
                if (on.pixels != nullptr) fillCircle(on, kLeft + 5, (int)lroundf(top + kBody.lineHeight / 2), 5, kBrand);
                top = drawLines(on, assets, say(state, point), kLeft + kS3, top, column - kS3, kBody, kText) + kS2;
            }
            return top - kS2;
        };
        layOut(canvas, middleOrigin(layOut(none, 0)));
        drawPageDots(canvas, state);
        drawFooter(canvas, assets, {{kButtonB, say(state, T_EXIT)}, {kButtonA, say(state, T_NEXT), true}});
        return;
    }
    const struct {
        Text title;
        Text text;
    } steps[] = {
        {T_LINK_CONSOLE, T_STEP_LINK_TEXT},
        {T_STEP_SIGN_IN, T_STEP_SIGN_IN_TEXT},
        {T_STEP_PLAY, T_STEP_PLAY_TEXT},
    };
    // A disc with the step's number beside its name, and what it takes under
    // the name.
    const int disc = 32;
    const int textX = kLeft + disc + kS2;
    const auto layOut = [&](Canvas& on, float origin) {
        float top = drawTitle(on, assets, say(state, T_STEPS_TITLE), width, origin) + kS4;
        int number = 1;
        for (const auto& step : steps) {
            if (number > 1) top += kS3;
            const int discTop = (int)lroundf(top) + 2;
            if (on.pixels != nullptr) {
                fillRoundRect(on, kLeft, discTop, disc, disc, disc / 2, kBrand);
                drawCentred(on, assets.fonts, std::to_string(number), kLeft + disc / 2.0f, discTop + disc / 2.0f,
                            kCaption.size, kBackground, kBoldSpread);
            }
            number++;
            drawLine(on, assets, say(state, step.title), textX, top, kBodyBold, kText, kRight - textX);
            top = drawLines(on, assets, say(state, step.text), textX, top + kBody.lineHeight, kRight - textX, kCaption,
                            kMuted);
        }
        return top;
    };
    layOut(canvas, middleOrigin(layOut(none, 0)));
    drawPageDots(canvas, state);
    drawFooter(canvas, assets, {{kButtonB, say(state, T_BACK)}, {kButtonA, say(state, T_LINK_SWITCH), true}});
}

}  // namespace

Image imageFrom(const std::vector<uint8_t>& data) {
    Image image;
    if (data.size() < 8) return image;
    const int width = data[0] | data[1] << 8 | data[2] << 16;
    const int height = data[4] | data[5] << 8 | data[6] << 16;
    if (data.size() < 8 + (size_t)width * height * 4) return image;
    image.rgba = data.data() + 8;
    image.width = width;
    image.height = height;
    return image;
}

bool fontsCover(const Fonts& fonts, Lang lang) {
    for (int text = 0; text < T_COUNT; text++) {
        if (!drawsAll(fonts, kTexts[text][lang])) return false;
    }
    return true;
}

// A screen's body is laid out from the top down; the pairing screen and a
// linked one whose tracker is down are then moved to the middle of the space
// between the header and the footer's rule, so a short one does not hang
// under the header. Done on the pixels: the rows from the first to the last
// that carry anything but background. A running tracker's linked screen sets
// itself there (drawLinked).
static void centreBody(Canvas& canvas) {
    const int top = kMiddleTop, bottom = kMiddleBottom;
    const uint32_t background = kBackground & 0xFFFFFF;
    int first = -1, last = -1;
    if (canvas.pixels == nullptr || bottom > canvas.height) return;
    for (int y = top; y < bottom; y++) {
        const uint32_t* row = canvas.pixels + (size_t)y * canvas.stride;
        for (int x = 0; x < canvas.width; x++) {
            if ((row[x] & 0xFFFFFF) != background) {
                if (first < 0) first = y;
                last = y;
                break;
            }
        }
    }
    if (first < 0) return;
    const int height = last - first + 1, to = top + (bottom - top - height) / 2;
    if (to == first) return;
    memmove(canvas.pixels + (size_t)to * canvas.stride, canvas.pixels + (size_t)first * canvas.stride,
            (size_t)height * canvas.stride * sizeof(uint32_t));
    for (int y = top; y < bottom; y++) {
        if (y >= to && y < to + height) continue;
        uint32_t* row = canvas.pixels + (size_t)y * canvas.stride;
        for (int x = 0; x < canvas.width; x++) row[x] = kBackground;
    }
}

int updateScrollLimit(const Assets& assets, const ScreenState& state) {
    Canvas none{nullptr, 0, 0, 0};
    const int bottom = (int)ceilf(layOutNotes(none, assets, state, 0));
    const int limit = bottom - (kNotesBottom - kNotesTop);
    return limit > 0 ? limit : 0;
}

void drawScreen(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    fillRect(canvas, 0, 0, canvas.width, canvas.height, kBackground);
    drawHeader(canvas, assets, state);
    switch (state.screen) {
        case Screen::Updating:
            // Only the header while GitHub is asked: most of the time
            // nothing newer is out, and the screen moves on in a moment.
            if (!state.updateVersion.empty()) {
                const float top = drawTitle(canvas, assets, format(say(state, T_UPDATING), state.updateVersion));
                drawBar(canvas, (int)lroundf(top + kS4), kRight - kLeft, state.updateFraction);
            }
            break;
        case Screen::UpdateOffer:
            drawUpdateOffer(canvas, assets, state);
            break;
        case Screen::Welcome:
            drawWelcome(canvas, assets, state);
            break;
        case Screen::Installing:
            drawTitle(canvas, assets, say(state, T_INSTALLING));
            centreBody(canvas);
            break;
        case Screen::Connecting:
            drawTitle(canvas, assets, say(state, T_GETTING_CODE));
            centreBody(canvas);
            break;
        case Screen::Pairing:
            drawPairing(canvas, assets, state);
            centreBody(canvas);
            break;
        case Screen::Linked:
            drawLinked(canvas, assets, state);
            if (!state.moduleRunning) centreBody(canvas);
            break;
        case Screen::ConfirmRemove:
            drawMessage(canvas, assets, say(state, T_REMOVE_TITLE), say(state, T_REMOVE_LEAD));
            drawFooter(canvas, assets, {{kButtonB, say(state, T_CANCEL)}, {kButtonA, say(state, T_REMOVE), false, true}});
            break;
        case Screen::ConfirmRelink:
            drawMessage(canvas, assets, say(state, T_RELINK_TITLE), say(state, T_RELINK_LEAD));
            drawFooter(canvas, assets, {{kButtonB, say(state, T_CANCEL)}, {kButtonA, say(state, T_LINK_AGAIN), true}});
            break;
        case Screen::Removed:
            drawMessage(canvas, assets, say(state, T_REMOVED_TITLE), say(state, T_REMOVED_LEAD));
            drawFooter(canvas, assets, {{kButtonA, say(state, T_EXIT), true}});
            break;
        case Screen::Failed:
            drawFailed(canvas, assets, state);
            break;
        case Screen::Help:
            drawHelp(canvas, assets, state);
            break;
        case Screen::Settings:
            drawSettings(canvas, assets, state);
            break;
        case Screen::ChooseProfile:
            drawChooseProfile(canvas, assets, state);
            break;
        case Screen::Report:
            drawReport(canvas, assets, state);
            centreBody(canvas);
            break;
    }
}

std::string overlayComboGlyphs(const std::string& combo) {
    // The names Tesla and Ultrahand write in key_combo, and the glyphs
    // Nintendo's extension font draws for them.
    static const struct {
        const char* key;
        const char* glyph;
    } kKeys[] = {
        {"A", "\uE0E0"},     {"B", "\uE0E1"},      {"X", "\uE0E2"},     {"Y", "\uE0E3"},
        {"L", "\uE0E4"},     {"R", "\uE0E5"},      {"ZL", "\uE0E6"},    {"ZR", "\uE0E7"},
        {"SL", "\uE0E8"},    {"SR", "\uE0E9"},     {"DUP", "\uE0EB"},   {"DDOWN", "\uE0EC"},
        {"DLEFT", "\uE0ED"}, {"DRIGHT", "\uE0EE"}, {"PLUS", "\uE0EF"},  {"MINUS", "\uE0F0"},
        {"LS", "\uE104"},    {"RS", "\uE105"},     {"LSTICK", "\uE104"}, {"RSTICK", "\uE105"},
    };
    std::string out;
    size_t start = 0;
    while (start <= combo.size()) {
        size_t end = combo.find('+', start);
        if (end == std::string::npos) end = combo.size();
        std::string key = combo.substr(start, end - start);
        while (!key.empty() && (key.back() == ' ' || key.back() == '\r')) key.pop_back();
        while (!key.empty() && key.front() == ' ') key.erase(0, 1);
        for (char& c : key) c = (char)toupper((unsigned char)c);
        const char* glyph = nullptr;
        for (const auto& known : kKeys) {
            if (key == known.key) glyph = known.glyph;
        }
        if (glyph == nullptr) return "";
        if (!out.empty()) out += " + ";
        out += glyph;
        start = end + 1;
    }
    return out;
}

}  // namespace app
