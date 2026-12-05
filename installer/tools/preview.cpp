// Renders every installer screen to a PPM file on a workstation, in both
// languages, so a change to a screen can be looked at without a console:
//
//   make -C installer preview FONT=<standard.ttf> SYMBOLS=<extension.ttf>
//
// The fonts are the console's shared fonts (pl:u), which are Nintendo's and are
// not in this repository; any TTF with Cyrillic stands in for the first.
#include <stdio.h>
#include <stdlib.h>

#include <string>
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

int main(int argc, char** argv) {
    if (argc < 5) {
        fprintf(stderr, "usage: preview <standard.ttf> <extension.ttf> <assets-dir> <out-dir>\n");
        return 1;
    }
    std::vector<unsigned char> text = readFile(argv[1]), symbols = readFile(argv[2]);
    const std::string dir = argv[3];
    std::vector<unsigned char> wordmark = readFile((dir + "/wordmark.rgba").c_str()),
                               telegram = readFile((dir + "/telegram.rgba").c_str()),
                               discord = readFile((dir + "/discord.rgba").c_str()),
                               github = readFile((dir + "/github.rgba").c_str());
    Assets assets;
    if (!loadFont(assets.fonts.text, text.data())) return fprintf(stderr, "no font %s\n", argv[1]), 1;
    loadFont(assets.fonts.symbols, symbols.empty() ? NULL : symbols.data());
    assets.wordmark = imageFrom(wordmark);
    assets.telegram = imageFrom(telegram);
    assets.discord = imageFrom(discord);
    assets.github = imageFrom(github);

    std::vector<uint32_t> pixels(1280 * 720);
    Canvas canvas{pixels.data(), 1280, 720, 1280};

    ScreenState base;
    base.version = "1.2.2";
    base.moduleVersion = "1.2.2";
    base.moduleRunning = true;
    base.code = "482915";
    base.pairUrl = "https://gowithme.club/switch?code=482915";
    base.pairAddress = "gowithme.club/switch";
    base.secondsLeft = 581;
    base.consoleName = "Switch";
    base.overlayCombo = "L+R+DUP";
    base.profileUrl = "https://gowithme.club/player/skyrunner";

    struct Case {
        const char* name;
        Screen screen;
        void (*tweak)(ScreenState&);
    };
    const Case cases[] = {
        {"welcome", Screen::Welcome, [](ScreenState&) {}},
        {"welcome-steps", Screen::Welcome, [](ScreenState& s) { s.welcomePage = 1; }},
        {"installing", Screen::Installing, [](ScreenState&) {}},
        {"pairing", Screen::Pairing, [](ScreenState&) {}},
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
        {"linked", Screen::Linked, [](ScreenState& s) { s.historyKnown = true; }},
        {"linked-no-nick", Screen::Linked, [](ScreenState& s) { s.historyKnown = true; s.profileUrl.clear(); }},
        {"linked-stopped", Screen::Linked, [](ScreenState& s) { s.historyKnown = true; s.moduleRunning = false; }},
        {"help", Screen::Help, [](ScreenState&) {}},
        {"help-pairing", Screen::Help, [](ScreenState& s) { s.helpFrom = Screen::Pairing; }},
        {"confirm-remove", Screen::ConfirmRemove, [](ScreenState&) {}},
        {"removed", Screen::Removed, [](ScreenState& s) { s.moduleVersion.clear(); }},
        {"failed-offline", Screen::Failed, [](ScreenState& s) { s.failure = Failure::Offline; s.failureDetail = "curl 6"; }},
        {"failed-install", Screen::Failed,
         [](ScreenState& s) { s.failure = Failure::Install; s.failureDetail = "0x2ee202"; s.moduleRunning = false; }},
    };
    for (Lang lang : {Lang::Ru, Lang::En}) {
        for (const Case& item : cases) {
            ScreenState state = base;
            state.lang = lang;
            state.screen = item.screen;
            item.tweak(state);
            drawScreen(canvas, assets, state);
            writePpm(canvas, std::string(argv[4]) + "/" + item.name + (lang == Lang::Ru ? "-ru" : "-en") + ".ppm");
        }
    }
    return 0;
}
