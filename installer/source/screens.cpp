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
constexpr int kSmallQr = 200;
// The first screen's lead runs wider than a lead under a title.
constexpr int kWelcomeLeadWidth = 900;
// A tile of the linked screen: a number over its word.
constexpr int kTileMin = 150;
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
float drawTitle(Canvas& canvas, const Assets& assets, const std::string& title, int maxWidth = kRight - kLeft) {
    drawLine(canvas, assets, title, kLeft, kBodyTop, kTitle, kText, maxWidth);
    return kBodyTop + kTitle.lineHeight;
}

// The rule over the footer and the actions along its right end, the primary
// one last, its button in the brand colour.
void drawFooter(Canvas& canvas, const Assets& assets, const std::vector<Action>& actions) {
    blendRect(canvas, kLeft, kFooterTop, kRight - kLeft, 2, kLine, kLineAlpha);
    const float top = kFooterMiddle - kBody.lineHeight / 2;
    float x = kRight;
    for (auto it = actions.rbegin(); it != actions.rend(); ++it) {
        x -= textWidth(assets.fonts, it->label, kBody.size);
        drawLine(canvas, assets, it->label, x, top, kBody, kText);
        x -= kS1 + kButtonDisc;
        drawSymbol(canvas, assets.fonts, it->button, x + kButtonDisc / 2.0f, kFooterMiddle, kButtonDisc,
                   it->primary ? kBrand : kText);
        x -= kS4;
    }
}

// A dot and a line about the tracker, from `top`; returns where it ends.
float drawStatus(Canvas& canvas, const Assets& assets, const std::string& text, float top, Color dot, int maxWidth) {
    fillRoundRect(canvas, kLeft, (int)lroundf(top + (kBody.lineHeight - kStatusDot) / 2), kStatusDot, kStatusDot,
                  kStatusDot / 2, dot);
    return drawLines(canvas, assets, text, kLeft + kStatusDot + kS1, top, maxWidth - kStatusDot - kS1, kBody, kMuted);
}

// Bottom left on the pairing screen, while the tracker is not running.
void drawModuleStatus(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    fillCircle(canvas, kLeft + kStatusDot / 2, kFooterMiddle, kStatusDot / 2, kDanger);
    drawLine(canvas, assets, say(state, T_TRACKER_DOWN), kLeft + kStatusDot + kS1,
             kFooterMiddle - kCaption.lineHeight / 2, kCaption, kMuted, 480);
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
        state.retrying ? say(state, T_PAIR_RETRYING) : format(say(state, T_PAIR_EXPIRES), clock);
    top = drawLines(canvas, assets, under, kLeft, top, width, kCaption, state.retrying ? kDanger : kMuted);

    // The code's middle on the text's middle.
    drawQrCode(canvas, state.pairUrl, qrX, (int)lroundf(kBodyTop + (top - kBodyTop - kSideQr) / 2), kSideQr);
    if (!state.moduleRunning) drawModuleStatus(canvas, assets, state);
    drawFooter(canvas, assets, {{kButtonMinus, say(state, T_HELP)}, {kButtonPlus, say(state, T_EXIT)}});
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
void drawShimmer(Canvas& canvas, int x, int y, int width, int height, uint32_t clockMs) {
    const int from = x + height / 2, to = x + width - height / 2;
    const int band = 180;
    if (to - from < band / 3) return;
    const int travel = (to - from) + band;
    const int centre = from - band / 2 + (int)((clockMs % 1600) * (uint32_t)travel / 1600);
    for (int column = centre - band / 2; column < centre + band / 2; column++) {
        if (column < from || column >= to) continue;
        const float distance = (float)(column - centre) / (band / 2.0f);
        const float light = 1.0f - distance * distance;
        if (light > 0) blendRect(canvas, column, y, 1, height, rgb(0xffffff), (int)(light * light * 150));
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
// numbers while it goes on; returns where it ends.
float drawHistory(Canvas& canvas, const Assets& assets, const ScreenState& state, float top, int width) {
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
    if (filled >= 8) drawShimmer(canvas, kLeft, barY, filled, 8, state.clockMs);
    top += 8 + kS1;
    if (state.historySessions > 0) top = drawLines(canvas, assets, historyCounts(state), kLeft, top, width, kCaption, kMuted);
    return top;
}

// What this console has recorded: hours and games, each number in a tile over
// its word, and a line under them saying whose numbers they are. Returns
// where it ends.
float drawStats(Canvas& canvas, const Assets& assets, const ScreenState& state, float top, int width) {
    const struct {
        int value;
        Text first;
    } stats[] = {
        {state.statSeconds / 3600, T_STAT_HOURS_0},
        {state.statGames, T_STAT_GAMES_0},
    };
    const float height = kS2 + kTitle.lineHeight + kCaption.lineHeight + kS2;
    float x = kLeft;
    for (const auto& stat : stats) {
        const std::string number = grouped(state, stat.value);
        const std::string label = say(state, (Text)(stat.first + pluralForm(state, stat.value)));
        const int numberWidth = textWidth(assets.fonts, number, kTitle.size) + 2;
        const int labelWidth = textWidth(assets.fonts, label, kCaption.size);
        int tile = kS3 + (numberWidth > labelWidth ? numberWidth : labelWidth) + kS3;
        if (tile < kTileMin) tile = kTileMin;
        fillRoundRect(canvas, (int)lroundf(x), (int)lroundf(top), tile, (int)lroundf(height), kSurfaceRadius, kSurface);
        drawLine(canvas, assets, number, x + kS3, top + kS2, kTitle, kText);
        drawLine(canvas, assets, label, x + kS3, top + kS2 + kTitle.lineHeight, kCaption, kMuted);
        x += tile + kS2;
    }
    return drawLines(canvas, assets, say(state, T_RECORDED_HERE), kLeft, top + height + kS1, width, kCaption, kMuted);
}

// The nickname at the end of the owner's page address (".../player/Fire");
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
    top = drawStatus(canvas, assets, say(state, T_TRACKER_DOWN), top, kDanger, width) + kS2;
    drawLines(canvas, assets, joined(state, say(state, T_STARTS), say(state, T_NOT_COUNTED)), kLeft, top,
              width < kLeadWidth ? width : kLeadWidth, kBody, kMuted);
    drawFooter(canvas, assets, {{kButtonMinus, say(state, T_HELP)}, {kButtonA, say(state, T_DONE), true}});
}

// The linked console: the owner's nickname as the title, the tracker's state
// under it, what this console has recorded, and the owner's page as a QR code
// on the right with its address under it. Until the tracker's first report
// names the owner, or while they have no nickname, the title says the console
// is linked and there is no code. While the play history uploads, its
// progress stands in place of the numbers.
void drawLinked(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    const std::string nick = profileNick(state.profileUrl);
    if (!state.moduleRunning) {
        drawDown(canvas, assets, state, nick);
        return;
    }
    const std::string name = say(state, T_YOUR_PROFILE);
    const size_t scheme = state.profileUrl.find("://");
    const std::string address = scheme == std::string::npos ? state.profileUrl : state.profileUrl.substr(scheme + 3);
    int side = 0;
    if (!nick.empty()) {
        side = kSideQr;
        const int nameWidth = textWidth(assets.fonts, name, kBody.size);
        const int addressWidth = textWidth(assets.fonts, address, kCaption.size);
        if (nameWidth > side) side = nameWidth;
        if (addressWidth > side) side = addressWidth;
        if (side > 400) side = 400;
    }
    const int width = side > 0 ? kRight - side - kS5 - kLeft : kRight - kLeft;
    float top = drawTitle(canvas, assets, nick.empty() ? say(state, T_LINKED_TITLE) : nick, width);
    // Under a nickname, what the tracker is doing; without one the title
    // already says the console is linked, and the lead says what comes next.
    if (!nick.empty()) {
        top = drawStatus(canvas, assets, say(state, T_RUNS_BACKGROUND), top + kS1, kBrand, width);
    } else {
        top = drawLines(canvas, assets, say(state, T_RUNS_YOUR_PROFILE), kLeft, top + kS2,
                        width < kLeadWidth ? width : kLeadWidth, kBody, kMuted);
    }
    if (state.historyBehind) {
        top = drawHistory(canvas, assets, state, top + kS3, width);
    } else if (state.justPaired && !state.historyKnown) {
        top = drawLines(canvas, assets, say(state, T_HISTORY_SOON), kLeft, top + kS3, width, kCaption, kMuted);
    } else if (state.statsKnown) {
        top = drawStats(canvas, assets, state, top + kS3, width);
    }
    if (!nick.empty()) {
        // The code's block, caption included, on the text's middle.
        const float nameHeight = kBody.size * 1.4f;
        const float block = kSideQr + kS1 + nameHeight + kCaption.lineHeight;
        const float centre = kRight - side / 2.0f;
        const float qrTop = kBodyTop + (top - kBodyTop - block) / 2;
        drawQrCode(canvas, state.profileUrl, (int)lroundf(centre - kSideQr / 2.0f), (int)lroundf(qrTop), kSideQr);
        const Type nameType{kBody.size, nameHeight, false};
        drawLineCentred(canvas, assets, name, centre, qrTop + kSideQr + kS1, nameType, kBrand, side);
        drawLineCentred(canvas, assets, address, centre, qrTop + kSideQr + kS1 + nameHeight, kCaption, kMuted, side);
    }

    std::vector<Action> actions = {{kButtonMinus, say(state, T_HELP)}};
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
    if (helpManages(state)) {
        drawFooter(canvas, assets,
                   {{kButtonY, say(state, T_LINK_AGAIN)},
                    {kButtonX, say(state, T_REMOVE_MODULE)},
                    {kButtonB, say(state, T_BACK), true}});
        return;
    }
    drawFooter(canvas, assets, {{kButtonB, say(state, T_BACK), true}});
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
            title = say(state, T_OFFLINE);
            lead = say(state, T_OFFLINE_LEAD);
            break;
    }
    const float top = drawMessage(canvas, assets, title, lead);
    if (!state.failureDetail.empty()) {
        drawLines(canvas, assets, format(say(state, T_SUPPORT_CODE), state.failureDetail), kLeft, top + kS4,
                  kRight - kLeft, kCaption, kMuted);
    }
    drawFooter(canvas, assets,
               {{kButtonMinus, say(state, T_HELP)},
                {kButtonPlus, say(state, T_EXIT)},
                {kButtonA, say(state, T_TRY_AGAIN), true}});
}

// What someone sees who found this file without knowing the site: what they
// have opened and what it does, then three steps from here.
void drawWelcome(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    const int width = kRight - kLeft;
    if (state.welcomePage == 0) {
        float top = drawTitle(canvas, assets, say(state, T_WELCOME_TITLE)) + kS2;
        top = drawLines(canvas, assets, say(state, T_WELCOME_LEAD), kLeft, top, kWelcomeLeadWidth, kBody, kMuted) + kS4;
        for (Text point : {T_POINT_BACKGROUND, T_POINT_LINK, T_POINT_FREE}) {
            fillCircle(canvas, kLeft + 5, (int)lroundf(top + kBody.lineHeight / 2), 5, kBrand);
            top = drawLines(canvas, assets, say(state, point), kLeft + kS3, top, width - kS3, kBody, kText) + kS2;
        }
        drawPageDots(canvas, state);
        drawFooter(canvas, assets, {{kButtonB, say(state, T_EXIT)}, {kButtonA, say(state, T_NEXT), true}});
        return;
    }
    float top = drawTitle(canvas, assets, say(state, T_STEPS_TITLE)) + kS4;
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
    int number = 1;
    for (const auto& step : steps) {
        if (number > 1) top += kS3;
        const int discTop = (int)lroundf(top) + 2;
        fillRoundRect(canvas, kLeft, discTop, disc, disc, disc / 2, kBrand);
        drawCentred(canvas, assets.fonts, std::to_string(number++), kLeft + disc / 2.0f, discTop + disc / 2.0f,
                    kCaption.size, kBackground, kBoldSpread);
        drawLine(canvas, assets, say(state, step.title), textX, top, kBodyBold, kText, kRight - textX);
        top = drawLines(canvas, assets, say(state, step.text), textX, top + kBody.lineHeight, kRight - textX, kCaption,
                        kMuted);
    }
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

// A screen's body is laid out from the top down; the linked and the pairing
// screens are then moved to the middle of the space between the header and
// the footer's rule, so a short one does not hang under the header. Done on
// the pixels: the rows from the first to the last that carry anything but
// background.
static void centreBody(Canvas& canvas) {
    const int top = 112, bottom = kFooterTop - kS1;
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
            break;
        case Screen::Connecting:
            drawTitle(canvas, assets, say(state, T_GETTING_CODE));
            break;
        case Screen::Pairing:
            drawPairing(canvas, assets, state);
            centreBody(canvas);
            break;
        case Screen::Linked:
            drawLinked(canvas, assets, state);
            centreBody(canvas);
            break;
        case Screen::ConfirmRemove:
            drawMessage(canvas, assets, say(state, T_REMOVE_TITLE), say(state, T_REMOVE_LEAD));
            drawFooter(canvas, assets, {{kButtonB, say(state, T_CANCEL)}, {kButtonA, say(state, T_REMOVE), true}});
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
    }
}

}  // namespace app
