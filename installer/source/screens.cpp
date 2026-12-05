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
constexpr Color kText = rgb(0xf2f3f4);
constexpr Color kMuted = rgb(0x9a9ea3);
constexpr Color kBrand = rgb(0xc7f547);
constexpr Color kDanger = rgb(0xff7b72);

// Controller buttons in Nintendo's extension font.
constexpr const char* kButtonA = "\uE0E0";
constexpr const char* kButtonB = "\uE0E1";
constexpr const char* kButtonX = "\uE0E2";
constexpr const char* kButtonY = "\uE0E3";
constexpr const char* kButtonPlus = "\uE0EF";
constexpr const char* kButtonMinus = "\uE0F0";

constexpr int kWidth = 1280;
constexpr int kLeft = 96;
constexpr int kRight = kWidth - 96;
constexpr int kTitleBaseline = 214;
constexpr int kLeadBaseline = 266;
constexpr float kLeadSize = 26;
constexpr int kFooterBaseline = 668;
// Every QR code stands on this line, whatever its size, so the codes and
// their captions do not jump between the screens.
constexpr int kQrBottom = 516;

struct Hint {
    const char* button;
    std::string label;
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

void drawHeader(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    drawImage(canvas, assets.wordmark, kLeft, 72);
    // The update offer shows this version beside the newer one instead.
    if (state.screen == Screen::UpdateOffer) return;
    int width = textWidth(assets.fonts, state.version, 22);
    drawText(canvas, assets.fonts, state.version, kRight - width, 102, 22, kMuted);
}

// One line within the margins: a title too long for 44 px is set smaller.
void drawTitle(Canvas& canvas, const Assets& assets, const std::string& title) {
    float size = 44;
    const int width = textWidth(assets.fonts, title, size);
    if (width > kRight - kLeft) size = size * (kRight - kLeft) / width;
    drawText(canvas, assets.fonts, title, kLeft, kTitleBaseline, size, kText);
}

int drawLead(Canvas& canvas, const Assets& assets, const std::string& text, int maxWidth) {
    return drawParagraph(canvas, assets.fonts, text, kLeft, kLeadBaseline, maxWidth, kLeadSize, 36, kMuted);
}

// Buttons and what they do, right-aligned along the bottom edge.
void drawHints(Canvas& canvas, const Assets& assets, const std::vector<Hint>& hints) {
    int x = kRight;
    for (auto it = hints.rbegin(); it != hints.rend(); ++it) {
        int labelWidth = textWidth(assets.fonts, it->label, 24);
        x -= labelWidth;
        drawText(canvas, assets.fonts, it->label, x, kFooterBaseline, 24, kText);
        int buttonWidth = textWidth(assets.fonts, it->button, 28);
        x -= buttonWidth + 8;
        drawText(canvas, assets.fonts, it->button, x, kFooterBaseline + 3, 28, kText);
        x -= 36;
    }
}

// Where the module stands, bottom left: it is what all of this is for.
void drawModuleStatus(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    std::string text;
    Color dot = kBrand;
    if (state.moduleVersion.empty()) {
        text = say(state, T_MODULE_MISSING);
        dot = kMuted;
    } else if (state.moduleRunning) {
        text = format(say(state, T_MODULE_RUNNING), state.moduleVersion);
    } else {
        text = format(say(state, T_MODULE_STOPPED), state.moduleVersion);
        dot = kDanger;
    }
    fillCircle(canvas, kLeft + 6, kFooterBaseline - 8, 6, dot);
    drawText(canvas, assets.fonts, text, kLeft + 22, kFooterBaseline, 22, kMuted);
}

void drawFooterRule(Canvas& canvas) { blendRect(canvas, kLeft, 624, kRight - kLeft, 2, kText, 36); }

std::string spacedCode(const std::string& code) {
    return code.size() == 6 ? code.substr(0, 3) + " " + code.substr(3) : code;
}

void drawPairing(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    const int qrSize = 344;
    const int qrX = kRight - qrSize;
    const int qrY = kQrBottom - qrSize;
    drawTitle(canvas, assets, say(state, T_LINK_CONSOLE));
    drawLead(canvas, assets,
             format(say(state, T_PAIR_LEAD),
                    state.pairAddress),
             qrX - kLeft - 48);
    const int baseline = 450;
    drawText(canvas, assets.fonts, spacedCode(state.code), kLeft - 4, baseline, 100, kText);

    char clock[16];
    int seconds = state.secondsLeft < 0 ? 0 : state.secondsLeft;
    snprintf(clock, sizeof(clock), "%d:%02d", seconds / 60, seconds % 60);
    std::string under = state.retrying
                            ? say(state, T_PAIR_RETRYING)
                            : format(say(state, T_PAIR_EXPIRES), clock);
    drawText(canvas, assets.fonts, under, kLeft, baseline + 48, 24, state.retrying ? kDanger : kMuted);

    drawQr(canvas, state.pairUrl, qrX, qrY, qrSize);
    drawFooterRule(canvas);
    if (!state.moduleRunning) drawModuleStatus(canvas, assets, state);
    drawHints(canvas, assets, {{kButtonMinus, say(state, T_HELP)}, {kButtonPlus, say(state, T_EXIT)}});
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

// One line no wider than `maxWidth`: set smaller when it would not fit, down
// to 18 px, so a long nickname or a long translation stays on its line.
// Returns the size it was set at.
float fitSize(const Assets& assets, const std::string& text, float size, int maxWidth) {
    const int width = textWidth(assets.fonts, text, size);
    if (width > maxWidth) size = size * maxWidth / width;
    return size < 18 ? 18 : size;
}

// A progress bar from the left margin, `width` long; returns how much of it
// is filled.
int drawBar(Canvas& canvas, int y, int width, float fraction) {
    fillRoundRect(canvas, kLeft, y, width, 8, 4, rgb(0x2b2e31));
    fraction = fraction < 0 ? 0 : fraction > 1 ? 1 : fraction;
    const int filled = (int)(width * fraction);
    if (filled >= 8) fillRoundRect(canvas, kLeft, y, filled, 8, 4, kBrand);
    return filled;
}

// The journal upload the module is doing in the background: a bar while the
// history is still arriving, one line once it is all there.
void drawHistory(Canvas& canvas, const Assets& assets, const ScreenState& state, int baseline, int width) {
    if (!state.historyKnown) {
        if (state.justPaired) {
            const std::string soon = say(state, T_HISTORY_SOON);
            drawText(canvas, assets.fonts, soon, kLeft, baseline, fitSize(assets, soon, 24, width), kMuted);
        }
        return;
    }
    if (!state.historyBehind) {
        fillCircle(canvas, kLeft + 6, baseline - 8, 6, kBrand);
        const std::string loaded = say(state, T_HISTORY_LOADED);
        drawText(canvas, assets.fonts, loaded, kLeft + 22, baseline, fitSize(assets, loaded, 24, width - 22), kText);
        return;
    }
    const int loading = drawText(canvas, assets.fonts, say(state, T_HISTORY_LOADING), kLeft, baseline, 24, kText);
    const std::string date = formatDate(state, state.historyThrough);
    if (!date.empty()) {
        // On the bar's right end, made smaller rather than run into the label.
        const std::string reached = format(say(state, T_HISTORY_REACHED), date);
        const float size = fitSize(assets, reached, 22, width - loading - 24);
        drawText(canvas, assets.fonts, reached, kLeft + width - textWidth(assets.fonts, reached, size), baseline, size,
                 kMuted);
    }
    const int barY = baseline + 16;
    const int filled = drawBar(canvas, barY, width, state.historyFraction);
    if (filled >= 8) drawShimmer(canvas, kLeft, barY, filled, 8, state.clockMs);
    if (state.historySessions > 0) {
        drawText(canvas, assets.fonts, historyCounts(state), kLeft, barY + 42, 22, kMuted);
    }
}

// While the history is on its way the app need not stay open: the module
// carries on by itself. It shares its line with the profile code's caption,
// so it stays within `width`.
void drawCloseHint(Canvas& canvas, const Assets& assets, const ScreenState& state, int baseline, int width) {
    if (!state.moduleRunning || !(state.historyBehind || (state.justPaired && !state.historyKnown))) return;
    const std::string hint = say(state, T_CLOSE_HINT);
    drawText(canvas, assets.fonts, hint, kLeft, baseline, fitSize(assets, hint, 22, width), kMuted);
}

// Where to check the module without this app: the overlay's Sysmodules,
// opened by the combination this console's overlay is set to.
void drawOverlayHint(Canvas& canvas, const Assets& assets, const ScreenState& state, int baseline) {
    const std::string combo = overlayComboGlyphs(state.overlayCombo);
    if (combo.empty()) return;
    int x = kLeft;
    x += drawText(canvas, assets.fonts, say(state, T_OVERLAY_HINT) + "  ", x, baseline, 22, kMuted);
    drawText(canvas, assets.fonts, combo, x, baseline + 2, 26, kText);
}

void drawCentered(Canvas& canvas, const Assets& assets, const std::string& text, int centre, int baseline, float size,
                  int maxWidth, Color color) {
    size = fitSize(assets, text, size, maxWidth);
    drawText(canvas, assets.fonts, text, centre - textWidth(assets.fonts, text, size) / 2, baseline, size, color);
}

// A QR code with what it opens written under it, centred on `centre`: every
// code on these screens says where it leads.
void drawLabelledQr(Canvas& canvas, const Assets& assets, const std::string& url, int centre, int top, int size,
                    const Image* icon, const std::string& name, Color nameColor, const std::string& detail,
                    int maxWidth) {
    drawQr(canvas, url, centre - size / 2, top, size);
    const int nameBaseline = top + size + 42;
    if (icon != nullptr && icon->rgba != nullptr) {
        const int gap = 10;
        const int nameWidth = textWidth(assets.fonts, name, 24);
        const int x = centre - (icon->width + gap + nameWidth) / 2;
        drawImage(canvas, *icon, x, nameBaseline - 22);
        drawText(canvas, assets.fonts, name, x + icon->width + gap, nameBaseline, 24, nameColor);
    } else {
        drawCentered(canvas, assets, name, centre, nameBaseline, 26, maxWidth, nameColor);
    }
    drawCentered(canvas, assets, detail, centre, nameBaseline + 30, 20, maxWidth, kMuted);
}

// The nickname at the end of the owner's page address (".../player/Fire");
// nicknames are letters, digits, "_" and "-", so the address holds it as is.
std::string profileNick(const std::string& url) {
    const size_t slash = url.rfind('/');
    return slash == std::string::npos ? "" : url.substr(slash + 1);
}

// An arrow from the end of a line of text to what that line names: it leaves
// the text level with its lowercase letters and sweeps a quarter turn down
// onto `tipX`, `tipY`. It runs through the middle of the pixels it is given,
// which keeps both ends of a 3 px line sharp.
void drawTurnArrow(Canvas& canvas, int fromX, int fromY, int tipX, int tipY, Color color) {
    const float arm = 14, spread = 0.62f;  // the head: its length, and its angle to the shaft
    const int steps = 24;
    float xy[(steps + 4) * 2];
    int count = 0;
    auto add = [&](float x, float y) {
        xy[count * 2] = x;
        xy[count * 2 + 1] = y;
        count++;
    };
    const float x = tipX + 0.5f, y = tipY + 0.5f;
    const float reach = x - (fromX + 0.5f), drop = y - (fromY + 0.5f);
    for (int step = 0; step <= steps; step++) {
        const float turn = 1.5707963f * step / steps;
        add(x - reach + reach * sinf(turn), y - drop * cosf(turn));
    }
    add(x - arm * sinf(spread), y - arm * cosf(spread));
    add(x, y);
    add(x + arm * sinf(spread), y - arm * cosf(spread));
    strokePath(canvas, xy, count, 3, color);
}

// Whose profile the games go to: the owner's page as a QR code, with their
// nickname under it. The code sits in a column of its own on the right,
// under a lead that runs the full width and ends on "the profile"; an arrow
// from that word to the code says which. The history starts level with the
// top of the code and the hints end level with its caption. Until the
// module's first heartbeat names the owner, or while they have no nickname,
// the lead says "your profile" and there is no code.
void drawLinked(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    drawTitle(canvas, assets, say(state, T_LINKED_TITLE));
    const std::string nick = state.moduleRunning ? profileNick(state.profileUrl) : "";
    const int qrSize = 196, qrTop = kQrBottom - qrSize;
    int columnWidth = kRight - kLeft;
    int leadBaseline = kLeadBaseline;
    if (!state.moduleRunning) {
        leadBaseline = drawParagraph(
            canvas, assets.fonts,
            say(state, T_LINKED_STOPPED),
            kLeft, kLeadBaseline, kRight - kLeft, kLeadSize, 36, kDanger);
    } else if (nick.empty()) {
        leadBaseline = drawLead(
            canvas, assets,
            say(state, T_LINKED_LEAD_SITE),
            kRight - kLeft);
    } else {
        const std::string lead = say(state, T_LINKED_LEAD);
        leadBaseline = drawLead(canvas, assets, lead, kRight - kLeft);
        const int width = 260;
        const int qrCentre = kRight - width / 2;
        columnWidth = kRight - width - 64 - kLeft;
        drawLabelledQr(canvas, assets, state.profileUrl, qrCentre, qrTop, qrSize, nullptr, nick, kBrand,
                       say(state, T_PROFILE_CAPTION), width);
        // The arrow comes down on the middle of the code, or as near to it as
        // the lead leaves room for; a lead that leaves none, or that runs to
        // a second line, goes without.
        const int from = kLeft + textWidth(assets.fonts, lead, kLeadSize) + 16;
        const int nearest = from + 40;
        const int tip = nearest > qrCentre ? nearest : qrCentre;
        if (leadBaseline == kLeadBaseline && tip <= qrCentre + qrSize / 2 - 20) {
            drawTurnArrow(canvas, from, kLeadBaseline - 8, tip, qrTop - 12, kBrand);
        }
    }
    // A lead that took a second line moves the history down by as much.
    drawHistory(canvas, assets, state, qrTop + 17 + leadBaseline - kLeadBaseline, columnWidth);
    drawCloseHint(canvas, assets, state, kQrBottom + 34, columnWidth);
    drawOverlayHint(canvas, assets, state, kQrBottom + 72);
    drawFooterRule(canvas);
    drawHints(canvas, assets, {{kButtonMinus, say(state, T_HELP)}, {kButtonA, say(state, T_DONE)}});
}

// Where to write, as QR codes a phone opens: the site's support contacts
// (src/public/brand.js in the server repository) and this repository, in
// three equal columns across the screen. Opened from a linked console it is
// also where that console is linked again or the module removed: what is
// seldom needed stays off the screen a person sees every time.
void drawHelp(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    drawTitle(canvas, assets, say(state, T_HELP));
    drawLead(canvas, assets,
             say(state, T_HELP_LEAD),
             kRight - kLeft);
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
    const int column = (kRight - kLeft) / count;
    for (int i = 0; i < count; i++) {
        drawLabelledQr(canvas, assets, contacts[i].url, kLeft + column * i + column / 2, kQrBottom - 200, 200,
                       contacts[i].icon, contacts[i].name, kText, contacts[i].detail, column - 32);
    }
    drawFooterRule(canvas);
    if (helpManages(state)) {
        drawHints(canvas, assets,
                  {{kButtonY, say(state, T_LINK_AGAIN)},
                   {kButtonX, say(state, T_REMOVE_MODULE)},
                   {kButtonB, say(state, T_BACK)}});
        return;
    }
    drawHints(canvas, assets, {{kButtonB, say(state, T_BACK)}});
}

// The changes on the update offer run across the page, from under its title
// to above the buttons, scrolled when they do not fit.
constexpr int kNotesX = kLeft;
constexpr int kNotesTop = 296;
constexpr int kNotesBottom = 600;

// Lays the changes out onto `canvas` from `baseline` down, and returns the
// baseline of the last line; on a canvas of no size it only measures. One
// release goes without its version, which the line under the title shows;
// several each have theirs above their changes.
int layOutNotes(Canvas& canvas, const Assets& assets, const ScreenState& state, int baseline) {
    const int width = kRight - kNotesX;
    const bool headed = state.updateNotes.size() > 1;
    int last = baseline;
    for (size_t r = 0; r < state.updateNotes.size(); r++) {
        const ReleaseNotes& release = state.updateNotes[r];
        if (headed) {
            if (r > 0) baseline += 20;
            last = baseline;
            drawText(canvas, assets.fonts, release.version, kNotesX, baseline, 24, kBrand);
            baseline += 46;
        }
        for (size_t i = 0; i < release.items.size(); i++) {
            if (i > 0) blendRect(canvas, kNotesX, baseline - 46, width, 1, kText, 30);
            last = drawParagraph(canvas, assets.fonts, release.items[i], kNotesX, baseline, width, 24, 34, kText);
            baseline = last + 72;
        }
    }
    return last;
}

// The baseline the changes start at, from the top of their window: clear of
// the fade at its top edge.
constexpr int kNotesFirstBaseline = 40;

// Shades the changes into the background across `height` rows from the
// window's edge at `edge`: solid there, gone `height` rows in. `step` is +1
// from the top edge, -1 from the bottom. There is more past that edge.
void drawFade(Canvas& canvas, int edge, int height, int step) {
    for (int row = 0; row < height; row++) {
        const float solid = 1.0f - (float)row / height;
        blendRect(canvas, kNotesX, edge + row * step, kRight - kNotesX, 1, kBackground, (int)(255 * solid * solid));
    }
}

// A newer version, what it changes and the choice. The title and the step
// from this version to the new one open it, as other screens open; the
// changes run across the page below, between hairlines.
void drawUpdateOffer(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    drawTitle(canvas, assets, say(state, T_UPDATE_AVAILABLE));
    int x = kLeft;
    x += drawText(canvas, assets.fonts, state.version + "  →  ", x, kLeadBaseline, 30, kMuted);
    drawText(canvas, assets.fonts, state.updateVersion, x, kLeadBaseline, 30, kBrand);

    // The changes in a window of their own, which cuts off what is past it.
    const int height = kNotesBottom - kNotesTop;
    Canvas window{canvas.pixels + kNotesTop * canvas.stride, canvas.width, height, canvas.stride};
    const int limit = updateScrollLimit(assets, state);
    const int scroll = state.updateScroll < 0 ? 0 : state.updateScroll > limit ? limit : state.updateScroll;
    layOutNotes(window, assets, state, kNotesFirstBaseline - scroll);
    if (limit > 0) {
        if (scroll > 0) drawFade(canvas, kNotesTop, 48, 1);
        if (scroll < limit) drawFade(canvas, kNotesBottom - 1, 48, -1);
        // A scroll bar in the margin, as long beside the window as the window
        // is beside all the changes.
        const int content = height + limit;
        const int thumb = height * height / content < 48 ? 48 : height * height / content;
        const int x = kRight + 32;
        fillRoundRect(canvas, x, kNotesTop, 4, height, 2, rgb(0x2b2e31));
        fillRoundRect(canvas, x, kNotesTop + (height - thumb) * scroll / limit, 4, thumb, 2, kMuted);
    }
    drawFooterRule(canvas);
    drawHints(canvas, assets, {{kButtonB, say(state, T_UPDATE_LATER)}, {kButtonA, say(state, T_UPDATE_NOW)}});
}

void drawMessage(Canvas& canvas, const Assets& assets, const std::string& title, const std::string& lead) {
    drawTitle(canvas, assets, title);
    if (!lead.empty()) drawLead(canvas, assets, lead, kRight - kLeft);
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
    drawMessage(canvas, assets, title, lead);
    if (!state.failureDetail.empty()) {
        drawText(canvas, assets.fonts,
                 format(say(state, T_SUPPORT_CODE), state.failureDetail), kLeft, 400,
                 22, kMuted);
    }
    drawFooterRule(canvas);
    drawHints(canvas, assets,
              {{kButtonMinus, say(state, T_HELP)},
               {kButtonA, say(state, T_TRY_AGAIN)},
               {kButtonPlus, say(state, T_EXIT)}});
}

// Which page of the onboarding this is, as dots by the buttons.
void drawPageDots(Canvas& canvas, const ScreenState& state) {
    for (int page = 0; page < kWelcomePages; page++) {
        fillCircle(canvas, kLeft + 6 + page * 22, kFooterBaseline - 8, 5, page == state.welcomePage ? kBrand : kMuted);
    }
}

// What someone who found this file without knowing the site sees first, in
// the landing page's own words (about.html): what gowithme.club is, then the
// three steps from here.
void drawWelcome(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    if (state.welcomePage == 0) {
        drawText(canvas, assets.fonts, say(state, T_WELCOME_HISTORY), kLeft, 246,
                 60, kText);
        drawText(canvas, assets.fonts, say(state, T_WELCOME_PROFILE), kLeft, 318, 60, kBrand);
        drawText(canvas, assets.fonts,
                 say(state, T_WELCOME_LEAD),
                 kLeft, 386, 28, kMuted);
        drawText(canvas, assets.fonts,
                 say(state, T_WELCOME_PLATFORMS),
                 kLeft, 470, 24, kText);
        drawFooterRule(canvas);
        drawPageDots(canvas, state);
        drawHints(canvas, assets, {{kButtonPlus, say(state, T_EXIT)}, {kButtonA, say(state, T_NEXT)}});
        return;
    }
    drawTitle(canvas, assets, say(state, T_STEPS_TITLE));
    struct Step {
        std::string title;
        std::string text;
    };
    const Step steps[] = {
        {say(state, T_LINK_CONSOLE),
         say(state, T_STEP_LINK_TEXT)},
        {say(state, T_STEP_SIGN_IN),
         say(state, T_STEP_SIGN_IN_TEXT)},
        {say(state, T_STEP_PLAY),
         say(state, T_STEP_PLAY_TEXT)},
    };
    int baseline = 318;
    int number = 1;
    for (const Step& step : steps) {
        fillCircle(canvas, kLeft + 22, baseline - 10, 22, kBrand);
        const std::string digit = std::to_string(number++);
        drawText(canvas, assets.fonts, digit, kLeft + 22 - textWidth(assets.fonts, digit, 26) / 2, baseline, 26,
                 kBackground);
        drawText(canvas, assets.fonts, step.title, kLeft + 68, baseline - 4, 26, kText);
        drawText(canvas, assets.fonts, step.text, kLeft + 68, baseline + 34, 22, kMuted);
        baseline += 96;
    }
    drawFooterRule(canvas);
    drawPageDots(canvas, state);
    drawHints(canvas, assets,
              {{kButtonB, say(state, T_BACK)}, {kButtonA, say(state, T_LINK_SWITCH)}});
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

bool fontsCover(const Fonts& fonts, Lang lang) {
    for (int text = 0; text < T_COUNT; text++) {
        if (!drawsAll(fonts, kTexts[text][lang])) return false;
    }
    return true;
}

int updateScrollLimit(const Assets& assets, const ScreenState& state) {
    Canvas none{nullptr, 0, 0, 0};
    // The last line's letters reach about 10 px below its baseline.
    const int bottom = layOutNotes(none, assets, state, kNotesFirstBaseline) + 10;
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
                drawMessage(canvas, assets, format(say(state, T_UPDATING), state.updateVersion), "");
                drawBar(canvas, kLeadBaseline - 8, kRight - kLeft, state.updateFraction);
            }
            break;
        case Screen::UpdateOffer:
            drawUpdateOffer(canvas, assets, state);
            break;
        case Screen::Welcome:
            drawWelcome(canvas, assets, state);
            break;
        case Screen::Installing:
            drawMessage(canvas, assets, say(state, T_INSTALLING), "");
            break;
        case Screen::Connecting:
            drawMessage(canvas, assets, say(state, T_GETTING_CODE), "");
            break;
        case Screen::Pairing:
            drawPairing(canvas, assets, state);
            break;
        case Screen::Linked:
            drawLinked(canvas, assets, state);
            break;
        case Screen::ConfirmRemove:
            drawMessage(canvas, assets, say(state, T_REMOVE_TITLE),
                        say(state, T_REMOVE_LEAD));
            drawFooterRule(canvas);
            drawHints(canvas, assets,
                      {{kButtonB, say(state, T_CANCEL)}, {kButtonA, say(state, T_REMOVE)}});
            break;
        case Screen::Removed:
            drawMessage(canvas, assets, say(state, T_REMOVED_TITLE),
                        say(state, T_REMOVED_LEAD));
            drawFooterRule(canvas);
            drawHints(canvas, assets, {{kButtonPlus, say(state, T_EXIT)}});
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
