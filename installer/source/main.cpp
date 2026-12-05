// gowithme.club for Nintendo Switch: the one file a person copies to the card.
//
// Opened from the homebrew menu, it puts the module it carries in place and
// starts it (no reboot), then links the console by a code shown with a QR
// code, the way the PS5 payload does. The module reads the token it writes.
// Opened again, it updates the module and shows where things stand. A newer
// release on GitHub, once out, replaces it first (self_update.hpp).

#include <curl/curl.h>
#include <json-c/json.h>
#include <stdio.h>
#include <string.h>
#include <switch.h>

#include <string>
#include <vector>

#include "console_id.hpp"
#include "module_files.hpp"
#include "old_copies.hpp"
#include "pairing.hpp"
#include "screens.hpp"
#include "self_update.hpp"
#include "settings_file.hpp"
#include "shared_files.hpp"
#include "version.hpp"

using namespace app;

namespace {

// How long a code lives on the server (PAIRING_TTL_MS in src/device-pairing.js);
// a new one is asked for when it runs out.
constexpr int kCodeLifetimeSeconds = 600;
constexpr int kWidth = 1280;
constexpr int kHeight = 720;

u64 nowSeconds() { return armTicksToNs(armGetSystemTick()) / 1'000'000'000ULL; }

std::vector<uint8_t> readFile(const char* path) {
    std::vector<uint8_t> data;
    FILE* file = fopen(path, "rb");
    if (file == NULL) return data;
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);
    if (size > 0) {
        data.resize((size_t)size);
        if (fread(data.data(), 1, data.size(), file) != data.size()) data.clear();
    }
    fclose(file);
    return data;
}

class App {
public:
    bool init() {
        romfsInit();
        // The console's language, and the shared fonts in the order the
        // system draws it with: Chinese and Korean have fonts of their own.
        u64 languageCode = 0;
        Lang lang = LANG_EN;
        if (R_SUCCEEDED(setInitialize())) {
            SetLanguage language;
            if (R_SUCCEEDED(setGetSystemLanguage(&languageCode)) &&
                R_SUCCEEDED(setMakeLanguage(languageCode, &language))) {
                lang = languageFromSystem(language);
            }
            setExit();
        }
        plInitialize(PlServiceType_User);
        PlFontData fonts[PlSharedFontType_Total] = {};
        s32 total = 0;
        if (R_FAILED(plGetSharedFont(languageCode, fonts, PlSharedFontType_Total, &total))) total = 0;
        bool standard = false, extension = false;
        for (s32 i = 0; i < total; i++) {
            addFont(assets_.fonts, static_cast<const unsigned char*>(fonts[i].address));
            standard = standard || fonts[i].type == PlSharedFontType_Standard;
            extension = extension || fonts[i].type == PlSharedFontType_NintendoExt;
        }
        PlFontData font = {};
        if (!standard && R_SUCCEEDED(plGetSharedFontByType(&font, PlSharedFontType_Standard))) {
            addFont(assets_.fonts, static_cast<const unsigned char*>(font.address));
        }
        if (!extension && R_SUCCEEDED(plGetSharedFontByType(&font, PlSharedFontType_NintendoExt))) {
            addFont(assets_.fonts, static_cast<const unsigned char*>(font.address));
        }
        state_.lang = fontsCover(assets_.fonts, lang) ? lang : LANG_EN;
        images_[0] = readFile("romfs:/wordmark.rgba");
        images_[1] = readFile("romfs:/telegram.rgba");
        images_[2] = readFile("romfs:/discord.rgba");
        images_[3] = readFile("romfs:/github.rgba");
        images_[4] = readFile("romfs:/emblem.rgba");
        assets_.wordmark = imageFrom(images_[0]);
        assets_.telegram = imageFrom(images_[1]);
        assets_.discord = imageFrom(images_[2]);
        assets_.github = imageFrom(images_[3]);
        assets_.emblem = imageFrom(images_[4]);

        state_.version = INSTALLER_VERSION;
        if (R_SUCCEEDED(setsysInitialize())) {
            SetSysDeviceNickName nickname = {};
            if (R_SUCCEEDED(setsysGetDeviceNickname(&nickname))) {
                nickname.nickname[sizeof(nickname.nickname) - 1] = '\0';
                state_.consoleName = nickname.nickname;
            }
            setsysExit();
        }
        if (R_SUCCEEDED(splInitialize())) {
            char consoleId[33];
            if (readConsoleId(consoleId)) consoleId_ = consoleId;
            splExit();
        }
        pmdmntInitialize();
        pmshellInitialize();
        socketInitializeDefault();
        curl_global_init(CURL_GLOBAL_DEFAULT);

        framebufferCreate(&framebuffer_, nwindowGetDefault(), kWidth, kHeight, PIXEL_FORMAT_RGBA_8888, 2);
        framebufferMakeLinear(&framebuffer_);
        return assets_.fonts.count > 0;
    }

    void exit() {
        remove(INSTALLER_OPEN_FILE);
        framebufferClose(&framebuffer_);
        curl_global_cleanup();
        socketExit();
        pmshellExit();
        pmdmntExit();
        plExit();
        romfsExit();
    }

    // Install, then link or show the link; also what "try again" does. A
    // console that is not linked yet is greeted first, unless the person has
    // already said to go ahead (`welcomed`).
    void start(bool welcomed) {
        state_.failure = Failure::None;
        state_.failureDetail.clear();
        settings_ = readSettings();
        if (settings_.token.empty() && !welcomed) {
            apply(inspectModule());
            state_.screen = Screen::Welcome;
            return;
        }
        state_.screen = Screen::Installing;
        render();
        ModuleState module = installModule(INSTALLER_VERSION);
        apply(module);
        if (!module.error.empty()) {
            fail(Failure::Install, module.error);
            return;
        }
        if (settings_.token.empty()) {
            beginPairing();
        } else {
            state_.justPaired = false;
            state_.screen = Screen::Linked;
        }
    }

    /// `updateFolder` is where a newer installer goes, "" to look for none.
    void run(const std::string& updateFolder) {
        padConfigureInput(1, HidNpadStyleSet_NpadStandard);
        PadState pad;
        padInitializeDefault(&pad);
        updateFolder_ = updateFolder;
        if (!offerUpdate()) start(false);
        render();
        while (appletMainLoop()) {
            padUpdate(&pad);
            const u64 down = padGetButtonsDown(&pad);
            if (down & HidNpadButton_Plus) break;
            if (!step(down, padGetButtons(&pad))) break;
            svcSleepThread(33'000'000ULL);
        }
    }

private:
    Framebuffer framebuffer_ = {};
    Assets assets_;
    std::vector<uint8_t> images_[5];  ///< what the Images in assets_ point into
    ScreenState state_;
    Settings settings_;
    std::string consoleId_;
    std::string secret_;
    int intervalSeconds_ = 5;
    u64 codeStartedAt_ = 0;
    u64 nextPollAt_ = 0;
    u64 nextModuleCheckAt_ = 0;
    u64 nextHeartbeatAt_ = 0;
    unsigned heartbeat_ = 0;
    std::string updateFolder_;
    Release release_;
    bool offerFromLinked_ = false;  ///< the offer on show was opened from the linked screen

    void render() {
        u32 stride = 0;
        uint32_t* pixels = static_cast<uint32_t*>(framebufferBegin(&framebuffer_, &stride));
        Canvas canvas{pixels, kWidth, kHeight, (int)(stride / sizeof(uint32_t))};
        drawScreen(canvas, assets_, state_);
        framebufferEnd(&framebuffer_);
    }

    // What the module last heard of the owner (PROFILE_FILE): their page, ""
    // without one, and what this console has recorded, when the server said.
    struct Profile {
        std::string url;
        bool recorded = false;
        int seconds = 0;
        int games = 0;
    };

    static Profile readProfile() {
        Profile profile;
        json_object* root = json_object_from_file(PROFILE_FILE);
        if (root == NULL) return profile;
        json_object* field = NULL;
        if (json_object_object_get_ex(root, "url", &field) && json_object_is_type(field, json_type_string)) {
            profile.url = json_object_get_string(field);
        }
        json_object* games = NULL;
        if (json_object_object_get_ex(root, "seconds", &field) && json_object_is_type(field, json_type_int) &&
            json_object_object_get_ex(root, "games", &games) && json_object_is_type(games, json_type_int)) {
            profile.recorded = true;
            profile.seconds = json_object_get_int(field);
            profile.games = json_object_get_int(games);
        }
        json_object_put(root);
        return profile;
    }

    // Tells the module someone is watching (INSTALLER_OPEN_FILE), and reads
    // back how far its journal upload has come (HISTORY_FILE) and whose
    // profile it reports to (PROFILE_FILE).
    bool watchHistory(u64 now) {
        if (now < nextHeartbeatAt_) return false;
        nextHeartbeatAt_ = now + 1;
        FILE* marker = fopen(INSTALLER_OPEN_FILE, "w");
        if (marker != NULL) {
            fprintf(marker, "%u\n", ++heartbeat_);
            fclose(marker);
        }
        // Help opened from the linked screen goes on watching: what it offers
        // depends on whether the history is uploading.
        const bool linked = state_.screen == Screen::Linked ||
                            (state_.screen == Screen::Help && state_.helpFrom == Screen::Linked);
        if (!linked) return false;
        bool changed = false;
        const Profile profile = readProfile();
        if (profile.url != state_.profileUrl || profile.recorded != state_.statsKnown ||
            profile.seconds / 3600 != state_.statSeconds / 3600 || profile.games != state_.statGames) {
            state_.profileUrl = profile.url;
            state_.statsKnown = profile.recorded;
            state_.statSeconds = profile.seconds;
            state_.statGames = profile.games;
            changed = true;
        }
        bool known = false, behind = false;
        std::string through;
        float fraction = 0;
        int sessions = 0, games = 0, seconds = 0;
        json_object* root = json_object_from_file(HISTORY_FILE);
        if (root != NULL) {
            json_object* field = NULL;
            if (json_object_object_get_ex(root, "behind", &field) && json_object_is_type(field, json_type_boolean)) {
                known = true;
                behind = json_object_get_boolean(field);
            }
            if (json_object_object_get_ex(root, "through", &field) && json_object_is_type(field, json_type_string)) {
                through = json_object_get_string(field);
            }
            json_object* position = NULL;
            json_object* total = NULL;
            if (json_object_object_get_ex(root, "position", &position) &&
                json_object_object_get_ex(root, "total", &total) && json_object_get_int(total) > 0) {
                fraction = (float)json_object_get_int(position) / (float)json_object_get_int(total);
            }
            if (json_object_object_get_ex(root, "sessions", &field)) sessions = json_object_get_int(field);
            if (json_object_object_get_ex(root, "games", &field)) games = json_object_get_int(field);
            if (json_object_object_get_ex(root, "seconds", &field)) seconds = json_object_get_int(field);
            json_object_put(root);
        }
        if (known == state_.historyKnown && behind == state_.historyBehind && through == state_.historyThrough &&
            (int)(fraction * 200) == (int)(state_.historyFraction * 200) && sessions == state_.historySessions &&
            games == state_.historyGames && seconds == state_.historySeconds) {
            return changed;
        }
        state_.historyKnown = known;
        state_.historyBehind = behind;
        state_.historyThrough = through;
        state_.historyFraction = fraction;
        state_.historySessions = sessions;
        state_.historyGames = games;
        state_.historySeconds = seconds;
        return true;
    }

    // A new link starts its upload from nothing, and may be someone else's:
    // the old progress and the old owner are not it.
    void forgetHistory() {
        remove(HISTORY_FILE);
        remove(PROFILE_FILE);
        state_.profileUrl.clear();
        state_.statsKnown = false;
        state_.statSeconds = 0;
        state_.statGames = 0;
        state_.historyKnown = false;
        state_.historyBehind = false;
        state_.historyThrough.clear();
        state_.historyFraction = 0;
        state_.historySessions = 0;
        state_.historyGames = 0;
        state_.historySeconds = 0;
    }

    // A newer release is offered before anything is installed, for it
    // carries a newer module. Not where the loader cannot open a file next,
    // as from a forwarder.
    bool offerUpdate() {
        if (updateFolder_.empty() || !envHasNextLoad()) return false;
        state_.screen = Screen::Updating;
        render();
        if (!findNewerRelease(INSTALLER_VERSION, &release_)) return false;
        state_.updateVersion = release_.version;
        state_.updateNotes = release_.notes;
        state_.updateScroll = 0;
        state_.screen = Screen::UpdateOffer;
        return true;
    }

    // Downloads the offered release beside this file and has the homebrew
    // loader open it once this copy exits; false when it did not come whole.
    bool takeUpdate() {
        state_.screen = Screen::Updating;
        state_.updateFraction = 0;
        render();
        const std::string path = downloadRelease(release_, updateFolder_, [this](float fraction) {
            state_.updateFraction = fraction;
            render();
        });
        if (path.empty()) return false;
        const std::string arguments = "\"" + path + "\" " + kUpdatedArgument;
        return R_SUCCEEDED(envSetNextLoad(path.c_str(), arguments.c_str()));
    }

    // The offer was put off, or its download failed: the header goes on
    // naming the newer version, and the linked screen offers it on X. An
    // offer opened from the linked screen goes back there; the one made on
    // opening goes on to install and link.
    void leaveOffer() {
        state_.updateWaiting = true;
        if (offerFromLinked_) {
            offerFromLinked_ = false;
            state_.screen = Screen::Linked;
        } else {
            start(false);
        }
    }

    void apply(const ModuleState& module) {
        state_.moduleVersion = module.version;
        state_.moduleRunning = module.running;
    }

    void fail(Failure failure, const std::string& detail) {
        state_.failure = failure;
        state_.failureDetail = detail;
        state_.screen = Screen::Failed;
    }

    void beginPairing() {
        state_.screen = Screen::Connecting;
        render();
        PairingStart pairing = startPairing(settings_.ingestUrl, state_.consoleName, consoleId_);
        if (pairing.code.empty()) {
            fail(pairing.answer.status == 0 ? Failure::Offline : Failure::Refused, describeFailure(pairing.answer));
            return;
        }
        secret_ = pairing.secret;
        intervalSeconds_ = pairing.intervalSeconds;
        codeStartedAt_ = nowSeconds();
        nextPollAt_ = codeStartedAt_ + intervalSeconds_;
        state_.code = pairing.code;
        state_.secondsLeft = kCodeLifetimeSeconds;
        state_.retrying = false;
        // The QR code opens the site's page with the code filled in; a server
        // run at home (ingestUrl) gets its own address instead.
        const bool home = settings_.ingestUrl != kDefaultIngestUrl;
        const std::string site = home ? settings_.ingestUrl : "https://gowithme.club";
        state_.pairUrl = site + "/switch?code=" + pairing.code;
        state_.pairAddress = (home ? settings_.ingestUrl.substr(strlen("http://")) : std::string("gowithme.club")) + "/switch";
        state_.screen = Screen::Pairing;
    }

    // One pass of the loop for the screen on show, with the buttons pressed
    // since the last and those held; false to leave the app.
    bool step(u64 down, u64 held) {
        bool dirty = false;
        const u64 now = nowSeconds();
        if (watchHistory(now)) dirty = true;
        if (now >= nextModuleCheckAt_ && state_.screen != Screen::Installing) {
            nextModuleCheckAt_ = now + 3;
            ModuleState module = inspectModule();
            if (module.version != state_.moduleVersion || module.running != state_.moduleRunning) {
                apply(module);
                dirty = true;
            }
        }
        const bool helpful =
            state_.screen == Screen::Linked || state_.screen == Screen::Pairing || state_.screen == Screen::Failed;
        if ((down & HidNpadButton_Minus) && helpful) {
            state_.helpFrom = state_.screen;
            state_.screen = Screen::Help;
            render();
            return true;
        }
        switch (state_.screen) {
            case Screen::UpdateOffer:
                if (down & HidNpadButton_A) {
                    if (takeUpdate()) return false;
                    leaveOffer();
                    dirty = true;
                } else if (down & HidNpadButton_B) {
                    leaveOffer();
                    dirty = true;
                } else if (held & (HidNpadButton_AnyUp | HidNpadButton_AnyDown)) {
                    // Either stick or the + Control Pad, a line every few frames.
                    const int limit = updateScrollLimit(assets_, state_);
                    int scroll = state_.updateScroll + ((held & HidNpadButton_AnyDown) ? 12 : -12);
                    scroll = scroll < 0 ? 0 : scroll > limit ? limit : scroll;
                    if (scroll != state_.updateScroll) {
                        state_.updateScroll = scroll;
                        dirty = true;
                    }
                }
                break;
            case Screen::Help:
                if (down & (HidNpadButton_B | HidNpadButton_Minus)) {
                    state_.screen = state_.helpFrom;
                    dirty = true;
                } else if (!helpManages(state_)) {
                    break;
                } else if (down & HidNpadButton_Y) {
                    // The module stops reporting until the new code is entered.
                    writeToken("");
                    forgetHistory();
                    settings_.token.clear();
                    state_.justPaired = false;
                    beginPairing();
                    dirty = true;
                } else if (down & HidNpadButton_X) {
                    state_.screen = Screen::ConfirmRemove;
                    dirty = true;
                }
                break;
            case Screen::Pairing: {
                const int left = kCodeLifetimeSeconds - (int)(now - codeStartedAt_);
                if (left != state_.secondsLeft) {
                    state_.secondsLeft = left;
                    dirty = true;
                }
                if (left <= 0) {
                    beginPairing();
                    dirty = true;
                } else if (now >= nextPollAt_) {
                    PollResult result = pollPairing(settings_.ingestUrl, secret_);
                    nextPollAt_ = nowSeconds() + intervalSeconds_;
                    if (result == PollResult::Paired) {
                        if (writeToken(secret_)) {
                            forgetHistory();
                            settings_.token = secret_;
                            state_.justPaired = true;
                            state_.screen = Screen::Linked;
                        } else {
                            fail(Failure::Install, "config.json");
                        }
                    } else if (result == PollResult::Expired) {
                        beginPairing();
                    } else {
                        state_.retrying = result == PollResult::Unreachable;
                    }
                    dirty = true;
                }
                break;
            }
            case Screen::Linked:
                if (down & HidNpadButton_A) return false;
                if ((down & HidNpadButton_X) && state_.updateWaiting) {
                    // The offer put off earlier, opened again from here.
                    state_.updateWaiting = false;
                    state_.updateScroll = 0;
                    offerFromLinked_ = true;
                    state_.screen = Screen::UpdateOffer;
                    dirty = true;
                }
                break;
            case Screen::ConfirmRemove:
                if (down & HidNpadButton_A) {
                    apply(removeModule());
                    state_.screen = Screen::Removed;
                    dirty = true;
                } else if (down & HidNpadButton_B) {
                    state_.screen = Screen::Help;
                    dirty = true;
                }
                break;
            case Screen::Removed:
                if (down & HidNpadButton_A) return false;
                break;
            case Screen::Welcome:
                if (down & (HidNpadButton_A | HidNpadButton_Right)) {
                    if (state_.welcomePage + 1 < kWelcomePages) {
                        state_.welcomePage++;
                    } else {
                        start(true);
                    }
                    dirty = true;
                } else if ((down & (HidNpadButton_B | HidNpadButton_Left)) && state_.welcomePage > 0) {
                    state_.welcomePage--;
                    dirty = true;
                } else if (down & HidNpadButton_B) {
                    return false;
                }
                break;
            case Screen::Failed:
                if (down & HidNpadButton_A) {
                    start(true);
                    dirty = true;
                }
                break;
            default:
                break;
        }
        // The light along the progress bar moves every frame.
        if (state_.screen == Screen::Linked && state_.historyBehind) {
            state_.clockMs = (uint32_t)(armTicksToNs(armGetSystemTick()) / 1'000'000ULL);
            dirty = true;
        }
        if (dirty) render();
        return true;
    }
};

}  // namespace

int main(int argc, char** argv) {
    App app;
    if (app.init()) {
        const char* self = argc > 0 ? argv[0] : NULL;
        // Only a copy that can draw its screens takes the others away.
        removeOldCopies("sdmc:/switch", self, INSTALLER_VERSION);
        const bool updated = argc > 1 && strcmp(argv[1], kUpdatedArgument) == 0;
        app.run(updated ? "" : cardFolder(self));
    }
    app.exit();
    return 0;
}
