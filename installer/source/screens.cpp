#include "screens.hpp"

#include <ctype.h>
#include <math.h>
#include <stdio.h>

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

std::string say(const ScreenState& state, const char* ru, const char* en) {
    return state.lang == Lang::Ru ? ru : en;
}

std::string format(const std::string& pattern, const std::string& value) {
    std::string out = pattern;
    size_t at = out.find("{}");
    if (at != std::string::npos) out.replace(at, 2, value);
    return out;
}

void drawImage(Canvas& canvas, const Image& image, int x, int y) {
    if (image.rgba != nullptr) blitRgba(canvas, image.rgba, image.width, image.height, x, y);
}

void drawHeader(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    drawImage(canvas, assets.wordmark, kLeft, 72);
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
        text = say(state, "Sysmodule не установлен", "The sysmodule is not installed");
        dot = kMuted;
    } else if (state.moduleRunning) {
        text = format(say(state, "Sysmodule {} работает", "Sysmodule {} is running"), state.moduleVersion);
    } else {
        text = format(say(state, "Sysmodule {} не запущен", "Sysmodule {} is not running"), state.moduleVersion);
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
    drawTitle(canvas, assets, say(state, "Привяжите консоль", "Link this console"));
    drawLead(canvas, assets,
             format(say(state, "Отсканируйте QR-код телефоном или введите код на {}",
                        "Scan the QR code or enter the code at {}"),
                    state.pairAddress),
             qrX - kLeft - 48);
    const int baseline = 450;
    drawText(canvas, assets.fonts, spacedCode(state.code), kLeft - 4, baseline, 100, kText);

    char clock[16];
    int seconds = state.secondsLeft < 0 ? 0 : state.secondsLeft;
    snprintf(clock, sizeof(clock), "%d:%02d", seconds / 60, seconds % 60);
    std::string under = state.retrying
                            ? say(state, "Нет связи с gowithme.club, пробуем снова", "Can't reach gowithme.club, retrying")
                            : format(say(state, "Код сменится через {}", "The code changes in {}"), clock);
    drawText(canvas, assets.fonts, under, kLeft, baseline + 48, 24, state.retrying ? kDanger : kMuted);

    drawQr(canvas, state.pairUrl, qrX, qrY, qrSize);
    drawFooterRule(canvas);
    if (!state.moduleRunning) drawModuleStatus(canvas, assets, state);
    drawHints(canvas, assets, {{kButtonMinus, say(state, "Помощь", "Help")}, {kButtonPlus, say(state, "Выйти", "Exit")}});
}

// "2024-02-15T…" as the person's language writes a date.
std::string formatDate(const ScreenState& state, const std::string& iso) {
    int year = 0, month = 0, day = 0;
    if (sscanf(iso.c_str(), "%d-%d-%d", &year, &month, &day) != 3 || month < 1 || month > 12) return "";
    static const char* const ru[] = {"января", "февраля", "марта", "апреля", "мая", "июня",
                                     "июля", "августа", "сентября", "октября", "ноября", "декабря"};
    static const char* const en[] = {"January", "February", "March", "April", "May", "June",
                                     "July", "August", "September", "October", "November", "December"};
    char text[48];
    if (state.lang == Lang::Ru) {
        snprintf(text, sizeof(text), "%d %s %d", day, ru[month - 1], year);
    } else {
        snprintf(text, sizeof(text), "%s %d, %d", en[month - 1], day, year);
    }
    return text;
}

// The journal upload the module is doing in the background: a bar while the
// history is still arriving, one line once it is all there.
const char* ruPlural(int n, const char* one, const char* few, const char* many) {
    const int tens = n % 100, units = n % 10;
    if (units == 1 && tens != 11) return one;
    if (units >= 2 && units <= 4 && (tens < 12 || tens > 14)) return few;
    return many;
}

// 1 037 in Russian, 1,037 in English.
std::string grouped(const ScreenState& state, int n) {
    std::string digits = std::to_string(n), out;
    for (size_t i = 0; i < digits.size(); i++) {
        if (i > 0 && (digits.size() - i) % 3 == 0) out += state.lang == Lang::Ru ? " " : ",";
        out += digits[i];
    }
    return out;
}

// Hours from one on, minutes below: "275 ч", "45 мин".
std::string playTime(const ScreenState& state, int seconds) {
    if (seconds >= 3600) return grouped(state, seconds / 3600) + say(state, " ч", " h");
    return std::to_string(seconds / 60) + say(state, " мин", " min");
}

std::string historyCounts(const ScreenState& state) {
    const int games = state.historyGames, sessions = state.historySessions;
    std::string counts;
    if (state.lang == Lang::Ru) {
        counts = grouped(state, games) + " " + ruPlural(games, "игра", "игры", "игр") + "  ·  " +
                 grouped(state, sessions) + " " + ruPlural(sessions, "сессия", "сессии", "сессий");
    } else {
        counts = grouped(state, games) + (games == 1 ? " game" : " games") + "  ·  " + grouped(state, sessions) +
                 (sessions == 1 ? " session" : " sessions");
    }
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

void drawHistory(Canvas& canvas, const Assets& assets, const ScreenState& state, int baseline, int width) {
    if (!state.historyKnown) {
        if (state.justPaired) {
            drawText(canvas, assets.fonts,
                     say(state, "Загрузка истории игр начнётся в течение минуты.",
                         "Your play history starts loading within a minute."),
                     kLeft, baseline, 24, kMuted);
        }
        return;
    }
    if (!state.historyBehind) {
        fillCircle(canvas, kLeft + 6, baseline - 8, 6, kBrand);
        drawText(canvas, assets.fonts, say(state, "История игр загружена", "Play history loaded"), kLeft + 22,
                 baseline, 24, kText);
        return;
    }
    drawText(canvas, assets.fonts, say(state, "Загружаем историю игр", "Loading your play history"), kLeft, baseline,
             24, kText);
    const std::string date = formatDate(state, state.historyThrough);
    if (!date.empty()) {
        const std::string reached = format(say(state, "дошли до {}", "reached {}"), date);
        drawText(canvas, assets.fonts, reached, kLeft + width - textWidth(assets.fonts, reached, 22), baseline, 22,
                 kMuted);
    }
    const int barY = baseline + 16;
    const int barWidth = width;
    fillRoundRect(canvas, kLeft, barY, barWidth, 8, 4, rgb(0x2b2e31));
    float fraction = state.historyFraction < 0 ? 0 : state.historyFraction > 1 ? 1 : state.historyFraction;
    const int filled = (int)(barWidth * fraction);
    if (filled >= 8) {
        fillRoundRect(canvas, kLeft, barY, filled, 8, 4, kBrand);
        drawShimmer(canvas, kLeft, barY, filled, 8, state.clockMs);
    }
    if (state.historySessions > 0) {
        drawText(canvas, assets.fonts, historyCounts(state), kLeft, barY + 42, 22, kMuted);
    }
}

// While the history is on its way the app need not stay open: the module
// carries on by itself.
void drawCloseHint(Canvas& canvas, const Assets& assets, const ScreenState& state, int baseline) {
    if (!state.moduleRunning || !(state.historyBehind || (state.justPaired && !state.historyKnown))) return;
    drawText(canvas, assets.fonts,
             say(state, "Приложение можно закрыть: sysmodule загрузит историю сам.",
                 "You can close this app: the sysmodule loads the history on its own."),
             kLeft, baseline, 22, kMuted);
}

// Where to check the module without this app: the overlay's Sysmodules,
// opened by the combination this console's overlay is set to.
void drawOverlayHint(Canvas& canvas, const Assets& assets, const ScreenState& state, int baseline) {
    const std::string combo = overlayComboGlyphs(state.overlayCombo);
    if (combo.empty()) return;
    int x = kLeft;
    x += drawText(canvas, assets.fonts, say(state, "Sysmodules в оверлее  ", "Sysmodules in the overlay  "), x, baseline,
                  22, kMuted);
    drawText(canvas, assets.fonts, combo, x, baseline + 2, 26, kText);
}

// One line no wider than `maxWidth`: set smaller when it would not fit, down
// to 18 px, so a long nickname or a long translation stays on its line.
// Returns the size it was set at.
float fitSize(const Assets& assets, const std::string& text, float size, int maxWidth) {
    const int width = textWidth(assets.fonts, text, size);
    if (width > maxWidth) size = size * maxWidth / width;
    return size < 18 ? 18 : size;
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
    drawTitle(canvas, assets, say(state, "Консоль привязана", "Console linked"));
    const std::string nick = state.moduleRunning ? profileNick(state.profileUrl) : "";
    const int qrSize = 196, qrTop = kQrBottom - qrSize;
    int columnWidth = kRight - kLeft;
    int leadBaseline = kLeadBaseline;
    if (!state.moduleRunning) {
        leadBaseline = drawParagraph(
            canvas, assets.fonts,
            say(state, "Sysmodule не запущен: откройте это приложение ещё раз, и оно его запустит.",
                "The sysmodule isn't running: open this app again and it will start it."),
            kLeft, kLeadBaseline, kRight - kLeft, kLeadSize, 36, kDanger);
    } else if (nick.empty()) {
        leadBaseline = drawLead(
            canvas, assets,
            say(state, "Sysmodule работает в фоне: игры и часы загружаются в ваш профиль на gowithme.club",
                "The sysmodule runs in the background: games and hours go to your gowithme.club profile."),
            kRight - kLeft);
    } else {
        const std::string lead = say(state, "Sysmodule работает в фоне: игры и часы загружаются в профиль",
                                     "The sysmodule runs in the background: games and hours go to the profile");
        leadBaseline = drawLead(canvas, assets, lead, kRight - kLeft);
        const int width = 260;
        const int qrCentre = kRight - width / 2;
        columnWidth = kRight - width - 64 - kLeft;
        drawLabelledQr(canvas, assets, state.profileUrl, qrCentre, qrTop, qrSize, nullptr, nick, kBrand,
                       say(state, "профиль на gowithme.club", "profile on gowithme.club"), width);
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
    drawCloseHint(canvas, assets, state, kQrBottom + 34);
    drawOverlayHint(canvas, assets, state, kQrBottom + 72);
    drawFooterRule(canvas);
    drawHints(canvas, assets, {{kButtonMinus, say(state, "Помощь", "Help")}, {kButtonA, say(state, "Готово", "Done")}});
}

// Where to write, as QR codes a phone opens: the site's support contacts
// (src/public/brand.js in the server repository) and this repository, in
// three equal columns across the screen. Opened from a linked console it is
// also where that console is linked again or the module removed: what is
// seldom needed stays off the screen a person sees every time.
void drawHelp(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    drawTitle(canvas, assets, say(state, "Помощь", "Help"));
    drawLead(canvas, assets,
             say(state, "Есть вопрос или что-то не работает? Пишите — с радостью поможем.",
                 "Got a question, or something isn't working? Write to us, we're happy to help."),
             kRight - kLeft);
    struct Contact {
        const char* url;
        const Image* icon;
        const char* name;
        std::string detail;
    };
    const Contact contacts[] = {
        {"https://t.me/gowithme_club_support", &assets.telegram, "Telegram", "@gowithme_club_support"},
        {"https://discord.gg/Zyn8TFWPEv", &assets.discord, "Discord", say(state, "Канал #support", "The #support channel")},
        {"https://github.com/gowithme-club/switch-playtime-tracker", &assets.github, "GitHub",
         say(state, "Открытый код", "Open source")},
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
                  {{kButtonY, say(state, "Привязать заново", "Link again")},
                   {kButtonX, say(state, "Удалить sysmodule", "Remove the sysmodule")},
                   {kButtonB, say(state, "Назад", "Back")}});
        return;
    }
    drawHints(canvas, assets, {{kButtonB, say(state, "Назад", "Back")}});
}

void drawMessage(Canvas& canvas, const Assets& assets, const std::string& title, const std::string& lead) {
    drawTitle(canvas, assets, title);
    if (!lead.empty()) drawLead(canvas, assets, lead, kRight - kLeft);
}

void drawFailed(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    std::string title, lead;
    switch (state.failure) {
        case Failure::Install:
            title = say(state, "Не удалось установить sysmodule", "Couldn't install the sysmodule");
            lead = say(state, "Проверьте, что на SD-карте есть место, и попробуйте ещё раз.",
                       "Check that the SD card has free space, and try again.");
            break;
        case Failure::Refused:
            title = say(state, "Не удалось получить код", "Couldn't get a code");
            lead = say(state, "Попробуйте ещё раз через минуту.", "Try again in a minute.");
            break;
        default:
            title = say(state, "Нет связи с gowithme.club", "Can't reach gowithme.club");
            lead = say(state, "Проверьте подключение консоли к интернету. Если обновления заблокированы через DNS, разрешите gowithme.club",
                       "Check the console's internet connection. If you block updates through DNS, let gowithme.club through.");
            break;
    }
    drawMessage(canvas, assets, title, lead);
    if (!state.failureDetail.empty()) {
        drawText(canvas, assets.fonts,
                 format(say(state, "Код для поддержки: {}", "Code for support: {}"), state.failureDetail), kLeft, 400,
                 22, kMuted);
    }
    drawFooterRule(canvas);
    drawHints(canvas, assets,
              {{kButtonMinus, say(state, "Помощь", "Help")},
               {kButtonA, say(state, "Повторить", "Try again")},
               {kButtonPlus, say(state, "Выйти", "Exit")}});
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
        drawText(canvas, assets.fonts, say(state, "Вся ваша игровая история.", "Your whole gaming history."), kLeft, 246,
                 60, kText);
        drawText(canvas, assets.fonts, say(state, "В одном профиле.", "In one profile."), kLeft, 318, 60, kBrand);
        drawText(canvas, assets.fonts,
                 say(state, "Бесплатный кросс-платформенный трекер игровой статистики.", "Free cross-platform game tracker."),
                 kLeft, 386, 28, kMuted);
        drawText(canvas, assets.fonts,
                 say(state, "PlayStation, Steam, Xbox, Nintendo и прошитые консоли",
                     "PlayStation, Steam, Xbox, Nintendo and jailbroken consoles"),
                 kLeft, 470, 24, kText);
        drawFooterRule(canvas);
        drawPageDots(canvas, state);
        drawHints(canvas, assets, {{kButtonPlus, say(state, "Выйти", "Exit")}, {kButtonA, say(state, "Далее", "Next")}});
        return;
    }
    drawTitle(canvas, assets, say(state, "Три шага — дальше всё само.", "Three steps. The rest runs itself."));
    struct Step {
        std::string title;
        std::string text;
    };
    const Step steps[] = {
        {say(state, "Привяжите консоль", "Link this console"),
         say(state, "Отсканируйте QR-код телефоном на следующем экране.", "Scan the QR code on the next screen with your phone.")},
        {say(state, "Войдите на сайт", "Sign in"),
         say(state, "Через Google, Telegram или Discord.", "With Google, Telegram or Discord.")},
        {say(state, "Играйте", "Play"),
         say(state, "Игры и часы появятся в профиле, прошлые годы тоже.", "Games and hours show up in your profile, past years too.")},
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
              {{kButtonB, say(state, "Назад", "Back")}, {kButtonA, say(state, "Привязать Switch", "Link this Switch")}});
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

void drawScreen(Canvas& canvas, const Assets& assets, const ScreenState& state) {
    fillRect(canvas, 0, 0, canvas.width, canvas.height, kBackground);
    drawHeader(canvas, assets, state);
    switch (state.screen) {
        case Screen::Welcome:
            drawWelcome(canvas, assets, state);
            break;
        case Screen::Installing:
            drawMessage(canvas, assets, say(state, "Устанавливаем sysmodule…", "Installing the sysmodule…"), "");
            break;
        case Screen::Connecting:
            drawMessage(canvas, assets, say(state, "Получаем код…", "Getting a code…"), "");
            break;
        case Screen::Pairing:
            drawPairing(canvas, assets, state);
            break;
        case Screen::Linked:
            drawLinked(canvas, assets, state);
            break;
        case Screen::ConfirmRemove:
            drawMessage(canvas, assets, say(state, "Удалить sysmodule?", "Remove the sysmodule?"),
                        say(state, "Консоль перестанет отправлять игры на gowithme.club. История в профиле останется.",
                            "The console will stop sending games to gowithme.club. The history on your profile stays."));
            drawFooterRule(canvas);
            drawHints(canvas, assets,
                      {{kButtonB, say(state, "Отмена", "Cancel")}, {kButtonA, say(state, "Удалить", "Remove")}});
            break;
        case Screen::Removed:
            drawMessage(canvas, assets, say(state, "Sysmodule удалён", "Sysmodule removed"),
                        say(state, "Чтобы вернуть его, откройте это приложение снова.",
                            "Open this app again to bring it back."));
            drawFooterRule(canvas);
            drawHints(canvas, assets, {{kButtonPlus, say(state, "Выйти", "Exit")}});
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
