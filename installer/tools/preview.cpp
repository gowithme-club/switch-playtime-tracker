// Renders every installer screen to a PPM file on a workstation, in every
// language, so a change to a screen can be looked at without a console:
//
//   make -C installer preview FONT=<standard.ttf> SYMBOLS=<extension.ttf> \
//       EXTRA="ko=<korean.ttf> zh-Hans=<chinese.ttf>"
//
// The fonts are the console's shared fonts (pl:u), which are Nintendo's and are
// not in this repository; any TTF with Cyrillic and Japanese stands in for the
// first, and EXTRA gives a language a font of its own ahead of it, as the
// console gives Chinese and Korean. A language its fonts do not cover is
// rendered anyway and named on stderr: the console would show it in English.
#include <stdio.h>
#include <stdlib.h>

#include <string>
#include <utility>
#include <vector>

#include "screens.hpp"

using namespace app;

static std::vector<unsigned char> readFile(const char* path) {
    std::vector<unsigned char> data;
    FILE* file = fopen(path, "rb");
    if (file == NULL) return data;
    fseek(file, 0, SEEK_END);
    data.resize((size_t)ftell(file));
    fseek(file, 0, SEEK_SET);
    if (fread(data.data(), 1, data.size(), file) != data.size()) data.clear();
    fclose(file);
    return data;
}

static void writePpm(const Canvas& canvas, const std::string& path) {
    FILE* file = fopen(path.c_str(), "wb");
    if (file == NULL) return;
    fprintf(file, "P6\n%d %d\n255\n", canvas.width, canvas.height);
    for (int i = 0; i < canvas.width * canvas.height; i++) {
        uint32_t pixel = canvas.pixels[i];
        unsigned char rgb[3] = {(unsigned char)(pixel & 0xFF), (unsigned char)(pixel >> 8 & 0xFF),
                                (unsigned char)(pixel >> 16 & 0xFF)};
        fwrite(rgb, 1, 3, file);
    }
    fclose(file);
}

static void manyNotes(ScreenState& s, int scroll) {
    s.updateVersion = "1.9.0";
    s.updateScroll = scroll;
    const char* sentence = "A change worth a line or two, long enough to show how an item wraps in its column.";
    for (const char* version : {"1.9.0", "1.8.0", "1.7.0", "1.6.0"}) {
        ReleaseNotes release{version, {}};
        for (int i = 0; i < 5; i++) release.items.push_back(i % 2 ? "A short change." : sentence);
        s.updateNotes.push_back(release);
    }
}

int main(int argc, char** argv) {
    if (argc < 5) {
        fprintf(stderr, "usage: preview <standard.ttf> <extension.ttf> <assets-dir> <out-dir> [<lang>=<font>...]\n");
        return 1;
    }
    std::vector<unsigned char> text = readFile(argv[1]), symbols = readFile(argv[2]);
    // A language's own fonts, read once: Fonts point into these bytes.
    std::vector<std::pair<std::string, std::vector<unsigned char>>> own;
    for (int i = 5; i < argc; i++) {
        const std::string arg = argv[i];
        const size_t equals = arg.find('=');
        if (equals == std::string::npos) continue;
        own.emplace_back(arg.substr(0, equals), readFile(arg.substr(equals + 1).c_str()));
    }
    const std::string dir = argv[3];
    std::vector<unsigned char> wordmark = readFile((dir + "/wordmark.rgba").c_str()),
                               telegram = readFile((dir + "/telegram.rgba").c_str()),
                               discord = readFile((dir + "/discord.rgba").c_str()),
                               github = readFile((dir + "/github.rgba").c_str()),
                               emblem = readFile((dir + "/emblem.rgba").c_str());
    Assets assets;
    if (text.empty()) return fprintf(stderr, "no font %s\n", argv[1]), 1;
    assets.wordmark = imageFrom(wordmark);
    assets.telegram = imageFrom(telegram);
    assets.discord = imageFrom(discord);
    assets.github = imageFrom(github);
    assets.emblem = imageFrom(emblem);

    // What the update screen lists: the newest release in CHANGELOG.md, shown
    // as the next one, so the screen carries the file's real wording.
    std::vector<unsigned char> changelogBytes = readFile((dir + "/../../CHANGELOG.md").c_str());
    const std::string changelog(changelogBytes.begin(), changelogBytes.end());
    static std::vector<ReleaseNotes> latest = changesSince(changelog, "1.4.0", "1.5.0");
    if (latest.empty()) latest = {{"1.5.0", {"A change worth a line or two."}}};
    latest.front().version = "1.6.0";
    // A person on 1.2.0 who skipped every release since.
    static std::vector<ReleaseNotes> skipped = changesSince(changelog, "1.2.0", "1.5.0");

    std::vector<uint32_t> pixels(1280 * 720);
    Canvas canvas{pixels.data(), 1280, 720, 1280};

    ScreenState base;
    base.version = "1.5.0";
    base.moduleVersion = "1.5.0";
    base.moduleRunning = true;
    base.code = "482915";
    base.pairUrl = "https://gowithme.club/switch?code=482915";
    base.pairAddress = "gowithme.club/switch";
    base.secondsLeft = 581;
    base.consoleName = "Switch";
    base.profileUrl = "https://gowithme.club/skyrunner";
    base.overlayCombo = "L+DDOWN+RS";
    base.notifications = Notifications::On;
    base.notificationsHotkey = true;

    struct Case {
        const char* name;
        Screen screen;
        void (*tweak)(ScreenState&);
    };
    const Case cases[] = {
        // The screens of the standard, by its names.
        {"welcome", Screen::Welcome, [](ScreenState&) {}},
        {"steps", Screen::Welcome, [](ScreenState& s) { s.welcomePage = 1; }},
        {"pairing", Screen::Pairing, [](ScreenState&) {}},
        {"linked", Screen::Linked,
         [](ScreenState& s) {
             s.historyKnown = true;
             s.statsKnown = true;
             s.statSeconds = 73 * 3600;
             s.statGames = 42;
         }},
        {"linked-update", Screen::Linked,
         [](ScreenState& s) {
             s.historyKnown = true;
             s.statsKnown = true;
             s.statSeconds = 73 * 3600;
             s.statGames = 42;
             s.updateWaiting = true;
             s.updateVersion = "1.6.0";
         }},
        {"down", Screen::Linked, [](ScreenState& s) { s.historyKnown = true; s.moduleRunning = false; }},
        // Names too long for the list, cut inside a run of characters of
        // several bytes each.
        {"linked-recent-long", Screen::Linked,
         [](ScreenState& s) {
             s.historyKnown = true;
             s.statsKnown = true;
             s.statSeconds = 73 * 3600;
             s.statGames = 42;
             s.recent = {{"Ведьмак 3: Дикая Охота. Полное издание с дополнениями и улучшениями", 4920, 0, "2026-12-10"},
                         {"ゼルダの伝説　ティアーズ オブ ザ キングダム　コレクターズエディション", 2700, 1, "2026-12-09"}};
         }},
        {"linked-recent", Screen::Linked,
         [](ScreenState& s) {
             s.historyKnown = true;
             s.statsKnown = true;
             s.statSeconds = 73 * 3600;
             s.statGames = 42;
             s.recent = {{"The Legend of Zelda: Tears of the Kingdom", 4920, 0, "2026-12-10"},
                         {"Hades II", 2700, 1, "2026-12-09"},
                         {"Balatro", 40, 5, "2026-12-05"}};
         }},
        {"linked-wifi-off", Screen::Linked,
         [](ScreenState& s) {
             s.historyKnown = true;
             s.statsKnown = true;
             s.statSeconds = 73 * 3600;
             s.statGames = 42;
             s.network = Network::WifiOff;
             s.recent = {{"Hades II", 2700, 1, "2026-12-09"}};
         }},
        {"linked-no-internet", Screen::Linked,
         [](ScreenState& s) {
             s.historyKnown = true;
             s.statsKnown = true;
             s.statSeconds = 73 * 3600;
             s.statGames = 42;
             s.network = Network::NoInternet;
             s.recent = {{"The Legend of Zelda: Tears of the Kingdom", 4920, 0, "2026-12-10"},
                         {"Hades II", 2700, 1, "2026-12-09"},
                         {"Balatro", 40, 5, "2026-12-05"}};
         }},
        {"pairing-wifi-off", Screen::Pairing, [](ScreenState& s) { s.retrying = true; s.network = Network::WifiOff; }},
        {"linked-offline", Screen::Linked,
         [](ScreenState& s) {
             s.historyKnown = true;
             s.statsKnown = true;
             s.statSeconds = 73 * 3600;
             s.statGames = 42;
             s.offline = true;
         }},
        {"update", Screen::UpdateOffer,
         [](ScreenState& s) {
             s.updateVersion = "1.6.0";
             s.updateNotes = latest;
         }},
        {"help", Screen::Help, [](ScreenState&) {}},
        {"report-sending", Screen::Report, [](ScreenState& s) { s.reportSending = true; }},
        {"report-sent", Screen::Report, [](ScreenState& s) { s.reportCode = "K7MRX"; }},
        {"report-failed", Screen::Report, [](ScreenState& s) { s.reportDetail = "curl 28"; }},
        {"report-refused", Screen::Report,
         [](ScreenState& s) {
             s.reportDetail = "HTTP 503";
             s.reportRefused = true;
         }},
        {"choose-profile", Screen::ChooseProfile,
         [](ScreenState& s) { s.profileNames = {"Skyrunner", "Anna", "Гость"}; s.profileRow = 1; }},
        {"choose-profile-many", Screen::ChooseProfile, [](ScreenState& s) {
             s.profileNames = {"Skyrunner", "Anna", "Max", "Kid", "Guest", "Party", "Test", "Demo"};
             s.profileRow = 6;
         }},
        {"settings", Screen::Settings, [](ScreenState&) {}},
        {"settings-off", Screen::Settings, [](ScreenState& s) { s.toasts = false; }},
        {"settings-overlay-off", Screen::Settings,
         [](ScreenState& s) { s.notifications = Notifications::Off; s.settingsRow = 1; }},
        {"settings-no-overlay", Screen::Settings, [](ScreenState& s) { s.notifications = Notifications::None; }},
        {"settings-loading", Screen::Settings, [](ScreenState& s) { s.historyBehind = true; }},
        // The states between them.
        {"updating", Screen::Updating, [](ScreenState& s) { s.updateVersion = "1.6.0"; s.updateFraction = 0.4f; }},
        {"update-many", Screen::UpdateOffer,
         [](ScreenState& s) {
             s.version = "1.2.0";
             s.updateVersion = "1.5.0";
             s.updateNotes = skipped;
         }},
        {"update-scrolled", Screen::UpdateOffer, [](ScreenState& s) { manyNotes(s, 420); }},
        {"update-bare", Screen::UpdateOffer, [](ScreenState& s) { s.updateVersion = "1.6.0"; }},
        {"installing", Screen::Installing, [](ScreenState&) {}},
        {"pairing-retrying", Screen::Pairing, [](ScreenState& s) { s.retrying = true; }},
        {"linked-new", Screen::Linked, [](ScreenState& s) { s.justPaired = true; s.profileUrl.clear(); }},
        {"linked-loading", Screen::Linked,
         [](ScreenState& s) {
             s.justPaired = true;
             s.historyKnown = true;
             s.historyBehind = true;
             s.historyThrough = "2024-02-15T19:15:37.000Z";
             s.historyFraction = 0.42f;
             s.historySessions = 512;
             s.historyGames = 121;
             s.historySeconds = 990000;
             s.clockMs = 700;
         }},
        {"linked-uploading-start", Screen::Linked,
         [](ScreenState& s) {
             s.justPaired = s.historyKnown = s.historyBehind = s.historyUploading = true;
             s.clockMs = 700;
         }},
        {"linked-uploading", Screen::Linked,
         [](ScreenState& s) {
             s.justPaired = s.historyKnown = s.historyBehind = s.historyUploading = true;
             s.historyShown = 0.86f;
             s.historySessions = 512;
             s.historyGames = 121;
             s.historySeconds = 990000;
             s.clockMs = 900;
         }},
        {"linked-offline-loading", Screen::Linked,
         [](ScreenState& s) {
             s.offline = true;
             s.historyKnown = true;
             s.historyBehind = true;
             s.historyThrough = "2024-02-15T19:15:37.000Z";
             s.historyFraction = 0.42f;
             s.historySessions = 512;
             s.historyGames = 121;
             s.historySeconds = 990000;
         }},
        {"linked-new-offline", Screen::Linked, [](ScreenState& s) { s.justPaired = true; s.profileUrl.clear(); s.offline = true; }},
        // Numbers and a nickname as long as they get.
        {"linked-big", Screen::Linked,
         [](ScreenState& s) {
             s.historyKnown = true;
             s.statsKnown = true;
             s.statSeconds = 12345 * 3600;
             s.statGames = 1037;
             s.profileUrl = "https://gowithme.club/A_very-long_nickname_24c";
         }},
        {"linked-no-nick-stats", Screen::Linked,
         [](ScreenState& s) {
             s.historyKnown = true;
             s.statsKnown = true;
             s.statSeconds = 73 * 3600;
             s.statGames = 42;
             s.profileUrl.clear();
         }},
        {"pairing-down", Screen::Pairing, [](ScreenState& s) { s.moduleRunning = false; }},
        // Linked with nothing more known: no stats, no update.
        {"linked-plain", Screen::Linked, [](ScreenState& s) { s.historyKnown = true; }},
        {"linked-no-nick", Screen::Linked, [](ScreenState& s) { s.historyKnown = true; s.profileUrl.clear(); }},
        {"down-no-nick", Screen::Linked,
         [](ScreenState& s) { s.historyKnown = true; s.profileUrl.clear(); s.moduleRunning = false; }},
        {"help-pairing", Screen::Help, [](ScreenState& s) { s.helpFrom = Screen::Pairing; }},
        {"confirm-remove", Screen::ConfirmRemove, [](ScreenState&) {}},
        {"confirm-relink", Screen::ConfirmRelink, [](ScreenState&) {}},
        {"removed", Screen::Removed, [](ScreenState& s) { s.moduleVersion.clear(); }},
        {"failed-offline", Screen::Failed, [](ScreenState& s) { s.failure = Failure::Offline; s.failureDetail = "curl 6"; }},
        {"failed-wifi-off", Screen::Failed,
         [](ScreenState& s) { s.failure = Failure::Offline; s.failureDetail = "curl 6"; s.network = Network::WifiOff; }},
        {"failed-install", Screen::Failed,
         [](ScreenState& s) { s.failure = Failure::Install; s.failureDetail = "0x2ee202"; s.moduleRunning = false; }},
    };
    for (int index = 0; index < LANG_COUNT; index++) {
        const Lang lang = (Lang)index;
        const std::string tag = languageTag(lang);
        assets.fonts = Fonts();
        for (const auto& font : own) {
            if (font.first == tag && !font.second.empty()) addFont(assets.fonts, font.second.data());
        }
        addFont(assets.fonts, text.data());
        if (!symbols.empty()) addFont(assets.fonts, symbols.data());
        if (!fontsCover(assets.fonts, lang)) fprintf(stderr, "%s: the fonts lack some of its characters\n", tag.c_str());
        for (const Case& item : cases) {
            ScreenState state = base;
            state.lang = lang;
            state.screen = item.screen;
            item.tweak(state);
            drawScreen(canvas, assets, state);
            writePpm(canvas, std::string(argv[4]) + "/" + item.name + "-" + tag + ".ppm");
        }
    }
    return 0;
}
