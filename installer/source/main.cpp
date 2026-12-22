// gowithme.club for Nintendo Switch: the one file a person copies to the card.
//
// Opened from the homebrew menu, it puts the module it carries in place and
// starts it (no reboot), then links the console by a code shown with a QR
// code, the way the PS5 payload does. The module reads the token it writes.
// Opened again, it updates the module and shows where things stand. A newer
// release on GitHub, once out, replaces it first (self_update.hpp).

#include <ctype.h>
#include <curl/curl.h>
#include <json-c/json.h>
#include <stdio.h>
#include <string.h>
#include <switch.h>
#include <sys/stat.h>

#include <string>
#include <vector>

#include "console_id.hpp"
#include "history_upload.hpp"
#include "module_files.hpp"
#include "old_copies.hpp"
#include "overlay.hpp"
#include "pairing.hpp"
#include "report.hpp"
#include "screens.hpp"
#include "self_update.hpp"
#include "settings_file.hpp"
#include "shared_files.hpp"
#include "version.hpp"
#include "versions.hpp"

using namespace app;

namespace {

// How long a code lives on the server (PAIRING_TTL_MS in src/device-pairing.js);
// a new one is asked for when it runs out.
constexpr int kCodeLifetimeSeconds = 600;
// Tries at sending the history before it is left to the module, which also has
// this many seconds between two of them.
constexpr int kUploads = 3;
constexpr u64 kBetweenUploads = 120;
// The server reads the journal again, once, from a console whose module was
// older than this.
constexpr const char* kReadAgainBelow = "1.7.0";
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

// What an overlay's config gives `key`; empty when the file or the key is
// not there.
std::string readOverlaySetting(const char* path, const char* key) {
    char value[128];
    ::readOverlaySetting(path, key, value, sizeof(value));
    return value;
}

constexpr const char* kUltrahandConfig = ULTRAHAND_CONFIG_FILE;

// The key combination the overlay is set to open with: Ultrahand's own config,
// else the one Tesla and Ultrahand both read. Empty without an overlay.
std::string readOverlayCombo() {
    for (const char* path : {kUltrahandConfig, "sdmc:/config/tesla/config.ini"}) {
        const std::string combo = readOverlaySetting(path, "key_combo");
        if (!combo.empty()) return combo;
    }
    return "";
}

// Whether the overlay shows the tracker's notifications. Only Ultrahand does,
// from the version that made the folder the module writes them into; it
// shows them unless its settings say otherwise.
Notifications readNotifications() {
    if (!overlayPathIsFolder(ULTRAHAND_NOTIFY_DIR)) return Notifications::None;
    return ultrahandNotificationsOn() ? Notifications::On : Notifications::Off;
}

// Ultrahand switches its notifications when minus is held alone for three
// seconds, unless that is turned off or minus opens the overlay itself.
bool readNotificationsHotkey(const std::string& combo) {
    std::string upper = combo;
    for (char& c : upper) c = (char)toupper((unsigned char)c);
    return readOverlaySetting(kUltrahandConfig, "notifications_hotkey") != "false" && upper != "MINUS";
}

// Days from 1970-01-01 to a calendar date, for telling today from yesterday.
static int daysFromCivil(int year, int month, int day) {
    year -= month <= 2;
    const int era = (year >= 0 ? year : year - 399) / 400;
    const int yoe = year - era * 400;
    const int doy = (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
    const int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

// A moment on the console's own calendar, its time zone included: the day
// number and "2026-12-08". False when the time service cannot say.
static bool localDay(u64 posix, int* days, std::string* date) {
    TimeCalendarTime calendar = {};
    TimeCalendarAdditionalInfo info = {};
    if (R_FAILED(timeToCalendarTimeWithMyRule(posix, &calendar, &info))) return false;
    *days = daysFromCivil(calendar.year, calendar.month, calendar.day);
    char text[16];
    snprintf(text, sizeof(text), "%04d-%02d-%02d", calendar.year, calendar.month, calendar.day);
    *date = text;
    return true;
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
        assets_.wordmark = imageFrom(images_[0]);
        assets_.telegram = imageFrom(images_[1]);
        assets_.discord = imageFrom(images_[2]);
        assets_.github = imageFrom(images_[3]);

        state_.version = INSTALLER_VERSION;
        state_.overlayCombo = readOverlayCombo();
        state_.notifications = readNotifications();
        state_.notificationsHotkey = readNotificationsHotkey(state_.overlayCombo);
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
            // Atmosphère's own version, where exosphère answers for it.
            u64 api = 0;
            if (R_SUCCEEDED(splGetConfig((SplConfigItem)65000, &api))) {
                char version[32];
                snprintf(version, sizeof(version), "%u.%u.%u", (unsigned)((api >> 56) & 0xff),
                         (unsigned)((api >> 48) & 0xff), (unsigned)((api >> 40) & 0xff));
                atmosphere_ = version;
            }
            splExit();
        }
        readProfiles();
        pmdmntInitialize();
        pmshellInitialize();
        socketInitializeDefault();
        nifmReady_ = R_SUCCEEDED(nifmInitialize(NifmServiceType_User));
        curl_global_init(CURL_GLOBAL_DEFAULT);

        framebufferCreate(&framebuffer_, nwindowGetDefault(), kWidth, kHeight, PIXEL_FORMAT_RGBA_8888, 2);
        framebufferMakeLinear(&framebuffer_);
        return assets_.fonts.count > 0;
    }

    void exit() {
        // The homebrew menu goes on in this process, and may sleep.
        appletSetMediaPlaybackState(false);
        upload_.stop();
        remove(INSTALLER_OPEN_FILE);
        framebufferClose(&framebuffer_);
        curl_global_cleanup();
        if (nifmReady_) nifmExit();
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
        const bool readAgain = compareVersions(inspectModule().version, kReadAgainBelow) < 0;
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
            // What an older module last said of its upload no longer holds.
            if (readAgain) remove(HISTORY_FILE);
            if (!historyTold()) {
                state_.network = readNetwork();
                startUpload(nowSeconds());
            }
            showLinked();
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
    std::vector<uint8_t> images_[4];  ///< what the Images in assets_ point into
    ScreenState state_;
    bool nifmReady_ = false;
    Settings settings_;
    std::string consoleId_;
    std::string pairProfile_;
    bool profileChosen_ = false;
    std::string atmosphere_;
    std::string secret_;
    int intervalSeconds_ = 5;
    u64 codeStartedAt_ = 0;
    u64 nextPollAt_ = 0;
    u64 nextModuleCheckAt_ = 0;
    u64 nextHeartbeatAt_ = 0;
    unsigned heartbeat_ = 0;
    HistoryUpload upload_;
    int uploadsLeft_ = kUploads;
    u64 nextUploadAt_ = 0;
    std::string historyError_;  ///< what keeps the module from sending the history (HISTORY_FILE)
    int historyMissing_ = 0;    ///< looks in a row that found no HISTORY_FILE
    bool uploadShown_ = false;  ///< the progress on show is upload_'s
    u64 finishedAt_ = 0;        ///< when upload_ was first seen finished
    bool keptAwake_ = false;
    bool keyRefused_ = false;  ///< the console was removed on the site (LINK_FILE)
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

    // What the console's network service says: the wireless off (airplane
    // mode), on without a connection, or connected.
    Network readNetwork() {
        if (!nifmReady_) return Network::Unknown;
        bool wireless = true;
        if (R_SUCCEEDED(nifmIsWirelessCommunicationEnabled(&wireless)) && !wireless) {
            // A docked console may still be on a LAN adapter.
            NifmInternetConnectionType type;
            u32 strength = 0;
            NifmInternetConnectionStatus status;
            if (R_FAILED(nifmGetInternetConnectionStatus(&type, &strength, &status)) ||
                status != NifmInternetConnectionStatus_Connected)
                return Network::WifiOff;
            return Network::Ok;
        }
        NifmInternetConnectionType type;
        u32 strength = 0;
        NifmInternetConnectionStatus status;
        if (R_FAILED(nifmGetInternetConnectionStatus(&type, &strength, &status)) ||
            status != NifmInternetConnectionStatus_Connected)
            return Network::NoInternet;
        return Network::Ok;
    }

    // The sessions the module last heard the server store (RECENT_FILE),
    // each with the day it ended on this console's calendar.
    std::vector<RecentSession> readRecent() {
        std::vector<RecentSession> recent;
        json_object* root = json_object_from_file(RECENT_FILE);
        if (root == NULL) return recent;
        u64 now = 0;
        int today = 0;
        std::string todayDate;
        // `ended` is the server's time, so today is told by the clock the
        // network keeps, which a person cannot move; the console's own only
        // where that one was never set.
        const bool clock = (R_SUCCEEDED(timeGetCurrentTime(TimeType_NetworkSystemClock, &now)) ||
                            R_SUCCEEDED(timeGetCurrentTime(TimeType_UserSystemClock, &now))) &&
                           localDay(now, &today, &todayDate);
        json_object* list = NULL;
        if (json_object_object_get_ex(root, "sessions", &list) && json_object_is_type(list, json_type_array)) {
            for (size_t i = 0; i < json_object_array_length(list) && recent.size() < 3; i++) {
                json_object* row = json_object_array_get_idx(list, i);
                json_object *name = NULL, *seconds = NULL, *ended = NULL;
                if (!json_object_object_get_ex(row, "name", &name) ||
                    !json_object_object_get_ex(row, "seconds", &seconds) ||
                    !json_object_object_get_ex(row, "ended", &ended))
                    continue;
                RecentSession session;
                session.name = json_object_get_string(name);
                session.seconds = json_object_get_int(seconds);
                int day = 0;
                if (!clock || !localDay((u64)json_object_get_int64(ended), &day, &session.date)) continue;
                session.daysAgo = today - day;
                recent.push_back(session);
            }
        }
        json_object_put(root);
        return recent;
    }

    static bool sameRecent(const std::vector<RecentSession>& a, const std::vector<RecentSession>& b) {
        if (a.size() != b.size()) return false;
        for (size_t i = 0; i < a.size(); i++) {
            if (a[i].name != b[i].name || a[i].seconds != b[i].seconds || a[i].date != b[i].date ||
                a[i].daysAgo != b[i].daysAgo)
                return false;
        }
        return true;
    }

    // Whether the module has left word of its upload (HISTORY_FILE). Missing
    // once, the file may be the one it is replacing.
    static bool historyTold() {
        struct stat info;
        if (stat(HISTORY_FILE, &info) == 0) return true;
        svcSleepThread(100'000'000ULL);
        return stat(HISTORY_FILE, &info) == 0;
    }

    // The linked screen, with all it shows read before it is first drawn.
    void showLinked() {
        state_.screen = Screen::Linked;
        nextHeartbeatAt_ = 0;
        watchHistory(nowSeconds());
        if (keyRefused_) linkAgain();
    }

    // A code for a console that has, or had, a key: nothing on show is of the
    // new link.
    void linkAgain() {
        forgetHistory();
        settings_.token.clear();
        state_.justPaired = false;
        profileChosen_ = false;
        beginPairing();
    }

    // Whether the module does not reach the server (LINK_FILE), and whether
    // that is because the server does not know the console's key.
    bool readLink() {
        struct stat info;
        const bool down = stat(LINK_FILE, &info) == 0;
        json_object* root = down ? json_object_from_file(LINK_FILE) : NULL;
        json_object* refused = NULL;
        keyRefused_ = root != NULL && json_object_object_get_ex(root, "refused", &refused) &&
                      json_object_get_boolean(refused);
        if (root != NULL) json_object_put(root);
        return down;
    }

    // Tells the module someone is watching (INSTALLER_OPEN_FILE), and reads
    // back the console's network, how far its journal upload has come
    // (HISTORY_FILE), whose profile it reports to (PROFILE_FILE), what the
    // site received last (RECENT_FILE) and whether it reaches the server
    // (LINK_FILE).
    bool watchHistory(u64 now) {
        if (now < nextHeartbeatAt_) return false;
        nextHeartbeatAt_ = now + 1;
        writeMarker(upload_.running());
        // Left alone while the history goes up, the console would fall asleep
        // and cut it off.
        if (upload_.running() != keptAwake_) {
            keptAwake_ = upload_.running();
            appletSetMediaPlaybackState(keptAwake_);
            if (!keptAwake_) nextUploadAt_ = now + kBetweenUploads;
        }
        bool changed = false;
        const Network network = readNetwork();
        if (network != state_.network) {
            state_.network = network;
            changed = true;
        }
        // Help opened from the linked screen goes on watching: what it offers
        // depends on whether the history is uploading.
        const bool linked = state_.screen == Screen::Linked ||
                            (state_.screen == Screen::Help && state_.helpFrom == Screen::Linked);
        if (!linked) return changed;
        const Profile profile = readProfile();
        if (profile.url != state_.profileUrl || profile.recorded != state_.statsKnown ||
            profile.seconds / 3600 != state_.statSeconds / 3600 || profile.games != state_.statGames) {
            state_.profileUrl = profile.url;
            state_.statsKnown = profile.recorded;
            state_.statSeconds = profile.seconds;
            state_.statGames = profile.games;
            changed = true;
        }
        std::vector<RecentSession> recent = readRecent();
        if (!sameRecent(recent, state_.recent)) {
            state_.recent = recent;
            changed = true;
        }
        const bool offline = readLink();
        if (offline != state_.offline) {
            // The server answers again: an upload it cut off need not wait.
            if (!offline) nextUploadAt_ = 0;
            state_.offline = offline;
            changed = true;
        }
        bool known = false, behind = false;
        std::string through;
        float fraction = 0;
        int sessions = 0, games = 0, seconds = 0;
        bool uploading = false, stopped = false;
        json_object* root = upload_.running() ? NULL : json_object_from_file(HISTORY_FILE);
        if (root != NULL) {
            uploadShown_ = false;
            json_object* field = NULL;
            if (json_object_object_get_ex(root, "behind", &field) && json_object_is_type(field, json_type_boolean)) {
                known = true;
                behind = json_object_get_boolean(field);
            }
            if (json_object_object_get_ex(root, "through", &field) && json_object_is_type(field, json_type_string)) {
                through = json_object_get_string(field);
            }
            const bool failing =
                json_object_object_get_ex(root, "error", &field) && json_object_is_type(field, json_type_string);
            historyError_ = failing ? json_object_get_string(field) : "";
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
        // One look without the file may be the moment the module replaces it.
        historyMissing_ = known ? 0 : historyMissing_ + 1;
        if ((behind || historyMissing_ > 1) && !upload_.running()) startUpload(now);
        // With the module held up there is no progress to show, and no reason to
        // keep the settings from the person.
        if (!historyError_.empty()) behind = false;
        // The installer's own upload, and after it until the module has read
        // the journal's end and said so.
        if (upload_.running() || uploadShown_) {
            const HistoryUpload::Progress own = upload_.progress();
            uploadShown_ = known = true;
            if (upload_.running() || !upload_.finished()) {
                finishedAt_ = 0;
            } else if (finishedAt_ == 0) {
                finishedAt_ = now;
            }
            // All of it is up even if the module does not get to say so.
            behind = finishedAt_ == 0 || now < finishedAt_ + 30;
            uploading = behind && (upload_.running() || upload_.finished());
            stopped = !upload_.running() && !upload_.finished();
            through = own.through;
            fraction = own.fraction;
            sessions = own.sessions;
            games = own.games;
            seconds = own.seconds;
        }
        if (known == state_.historyKnown && behind == state_.historyBehind && through == state_.historyThrough &&
            (int)(fraction * 200) == (int)(state_.historyFraction * 200) && sessions == state_.historySessions &&
            games == state_.historyGames && seconds == state_.historySeconds && uploading == state_.historyUploading &&
            stopped == state_.historyStopped) {
            return changed;
        }
        state_.historyKnown = known;
        state_.historyBehind = behind;
        state_.historyThrough = through;
        state_.historyFraction = fraction;
        state_.historyUploading = uploading;
        state_.historyStopped = stopped;
        state_.historySessions = sessions;
        state_.historyGames = games;
        state_.historySeconds = seconds;
        return true;
    }

    void writeMarker(bool uploading) {
        FILE* marker = fopen(INSTALLER_OPEN_FILE, "w");
        if (marker == NULL) return;
        fprintf(marker, "%u%s\n", ++heartbeat_, uploading ? " " INSTALLER_UPLOADING : "");
        fclose(marker);
    }

    // Sends the history from here, where a module that steps aside for it
    // runs. The marker says so at once: the module starts on the journal
    // within the pass that finds the token.
    void startUpload(u64 now) {
        if (uploadsLeft_ == 0 || now < nextUploadAt_ || cutOff(state_) || upload_.finished() ||
            settings_.token.empty() || !state_.moduleRunning ||
            compareVersions(state_.moduleVersion, INSTALLER_VERSION) < 0)
            return;
        uploadsLeft_--;
        if (upload_.start(settings_.ingestUrl, settings_.token, kUploads - uploadsLeft_, uploadsLeft_ == 0)) {
            writeMarker(true);
        }
    }

    // A new link starts its upload from nothing, and may be someone else's:
    // the old progress and the old owner are not it.
    void forgetHistory() {
        upload_.stop();
        uploadsLeft_ = kUploads;
        nextUploadAt_ = 0;
        uploadShown_ = false;
        historyError_.clear();
        remove(HISTORY_FILE);
        remove(PROFILE_FILE);
        remove(RECENT_FILE);
        state_.recent.clear();
        state_.profileUrl.clear();
        state_.statsKnown = false;
        state_.statSeconds = 0;
        state_.statGames = 0;
        state_.historyKnown = false;
        state_.historyBehind = false;
        state_.historyThrough.clear();
        state_.historyFraction = 0;
        state_.historyUploading = false;
        state_.historyStopped = false;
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

    // Sends the module's files to support and shows the code they are filed
    // under. The request holds the loop, so the screen says so first.
    void report() {
        state_.reportSending = true;
        state_.reportCode.clear();
        state_.reportDetail.clear();
        state_.screen = Screen::Report;
        render();

        json_object* facts = json_object_new_object();
        const auto fact = [&](const char* key, const std::string& value) {
            json_object_object_add(facts, key, json_object_new_string(value.c_str()));
        };
        char firmware[32];
        const u32 hos = hosversionGet();
        snprintf(firmware, sizeof(firmware), "%u.%u.%u", HOSVER_MAJOR(hos), HOSVER_MINOR(hos), HOSVER_MICRO(hos));
        fact("installer", INSTALLER_VERSION);
        fact("firmware", firmware);
        if (!atmosphere_.empty()) fact("atmosphere", atmosphere_);
        fact("console", state_.consoleName);
        fact("language", languageTag(state_.lang));
        fact("network", state_.network == Network::Ok        ? "ok"
                        : state_.network == Network::WifiOff ? "wifi off"
                        : state_.network == Network::Unknown ? "unknown"
                                                             : "no internet");
        fact("overlayNotifications", state_.notifications == Notifications::None ? "no overlay"
                                    : readNotifications() == Notifications::On ? "on" : "off");
        json_object_object_add(facts, "moduleRunning", json_object_new_boolean(state_.moduleRunning));
        json_object_object_add(facts, "toasts", json_object_new_boolean(settings_.toasts));
        json_object_object_add(facts, "historyBehind", json_object_new_boolean(state_.historyBehind));
        if (!historyError_.empty()) fact("historyError", historyError_);
        json_object_object_add(facts, "applet", json_object_new_boolean(appletGetAppletType() != AppletType_Application));
        const std::string factsJson = json_object_to_json_string_ext(facts, JSON_C_TO_STRING_PLAIN);
        json_object_put(facts);

        const ReportAnswer answer = sendReport(settings_, factsJson, state_.consoleName, consoleId_);
        state_.reportSending = false;
        state_.reportCode = answer.code;
        state_.reportRefused = answer.code.empty() && answer.answer.status != 0;
        if (answer.code.empty()) state_.reportDetail = describeFailure(answer.answer);
    }

    void fail(Failure failure, const std::string& detail) {
        state_.failure = failure;
        state_.failureDetail = detail;
        state_.screen = Screen::Failed;
    }

    // The console's users by nickname, which is what the module reports a
    // session's `account` as and what the site knows a user by. One whose
    // nickname cannot be read is left out: it could not be named to the site.
    void readProfiles() {
        if (R_FAILED(accountInitialize(AccountServiceType_Application)) &&
            R_FAILED(accountInitialize(AccountServiceType_System))) {
            return;
        }
        AccountUid users[ACC_USER_LIST_SIZE] = {};
        s32 count = 0;
        if (R_SUCCEEDED(accountListAllUsers(users, ACC_USER_LIST_SIZE, &count))) {
            for (s32 index = 0; index < count && index < ACC_USER_LIST_SIZE; index++) {
                if (!accountUidIsValid(&users[index])) continue;
                std::string name;
                AccountProfile profile;
                if (R_SUCCEEDED(accountGetProfile(&profile, users[index]))) {
                    AccountProfileBase base = {};
                    if (R_SUCCEEDED(accountProfileGet(&profile, NULL, &base))) {
                        base.nickname[sizeof(base.nickname) - 1] = '\0';
                        name = base.nickname;
                    }
                    accountProfileClose(&profile);
                }
                if (!name.empty()) state_.profileNames.push_back(name);
            }
        }
        accountExit();
    }

    // A console with several users asks first which of them is linking it;
    // the answer stands until the console is linked again.
    void beginPairing() {
        if (state_.profileNames.size() == 1) pairProfile_ = state_.profileNames[0];
        if (state_.profileNames.size() > 1 && !profileChosen_) {
            state_.profileRow = 0;
            state_.screen = Screen::ChooseProfile;
            return;
        }
        state_.screen = Screen::Connecting;
        render();
        PairingStart pairing = startPairing(settings_.ingestUrl, state_.consoleName, consoleId_, pairProfile_);
        // A server that is restarting says so with 503 and is back in seconds:
        // ask again a few times before calling it a failure.
        for (int again = 0; again < 4 && pairing.answer.status == 503 && appletMainLoop(); again++) {
            svcSleepThread(5'000'000'000ULL);
            pairing = startPairing(settings_.ingestUrl, state_.consoleName, consoleId_, pairProfile_);
        }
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

    u64 nextOverlayReadAt_ = 0;
    /// The failure on show came with the console's network down.
    bool waitsForNetwork_ = false;

    // Whether the overlay's notifications changed since they were last read.
    bool rereadNotifications() {
        const Notifications now = readNotifications();
        if (now == state_.notifications) return false;
        state_.notifications = now;
        return true;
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
        // The overlay's own switch is watched while the settings are open:
        // held minus turns it, in this app as anywhere.
        if (state_.screen == Screen::Settings && now >= nextOverlayReadAt_) {
            nextOverlayReadAt_ = now + 1;
            if (rereadNotifications()) dirty = true;
        }
        const bool openHelp = (down & HidNpadButton_Minus) != 0;
        if (openHelp && helpful) {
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
                } else if (down & HidNpadButton_Y) {
                    report();
                    dirty = true;
                }
                break;
            case Screen::ChooseProfile: {
                const int last = (int)state_.profileNames.size() - 1;
                if (down & HidNpadButton_B) return false;
                if ((down & HidNpadButton_AnyDown) && state_.profileRow < last) {
                    state_.profileRow++;
                    dirty = true;
                } else if ((down & HidNpadButton_AnyUp) && state_.profileRow > 0) {
                    state_.profileRow--;
                    dirty = true;
                } else if (down & HidNpadButton_A) {
                    pairProfile_ = state_.profileNames[state_.profileRow];
                    profileChosen_ = true;
                    beginPairing();
                    dirty = true;
                }
                break;
            }
            case Screen::Report:
                if (down & HidNpadButton_B) {
                    state_.screen = Screen::Help;
                    dirty = true;
                } else if ((down & HidNpadButton_A) && state_.reportCode.empty()) {
                    report();
                    dirty = true;
                }
                break;
            case Screen::Settings: {
                const std::vector<Setting> rows = settingsRows(state_);
                const int last = (int)rows.size() - 1;
                if (state_.settingsRow > last) state_.settingsRow = last < 0 ? 0 : last;
                // The last rows go when a connection comes back and the history
                // goes on.
                if ((down & HidNpadButton_B) || last < 0) {
                    state_.screen = Screen::Linked;
                    dirty = true;
                } else if ((down & HidNpadButton_AnyDown) && state_.settingsRow < last) {
                    state_.settingsRow++;
                    dirty = true;
                } else if ((down & HidNpadButton_AnyUp) && state_.settingsRow > 0) {
                    state_.settingsRow--;
                    dirty = true;
                } else if (down & HidNpadButton_A) {
                    switch (rows[state_.settingsRow]) {
                        case Setting::Toasts:
                            // The module reads the change on its next pass.
                            if (writeToasts(!state_.toasts)) {
                                state_.toasts = !state_.toasts;
                                settings_.toasts = state_.toasts;
                            }
                            break;
                        case Setting::LinkAgain:
                            state_.screen = Screen::ConfirmRelink;
                            break;
                        case Setting::Remove:
                            state_.screen = Screen::ConfirmRemove;
                            break;
                    }
                    dirty = true;
                }
                break;
            }
            case Screen::Pairing: {
                if (down & HidNpadButton_B) return false;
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
                        forgetHistory();
                        // Said of the key before this one.
                        remove(LINK_FILE);
                        keyRefused_ = state_.offline = false;
                        settings_.token = secret_;
                        startUpload(now);
                        if (writeToken(secret_)) {
                            state_.justPaired = true;
                            showLinked();
                        } else {
                            upload_.stop();
                            settings_.token.clear();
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
                if (keyRefused_) {
                    linkAgain();
                    dirty = true;
                    break;
                }
                if (waitsForHistory(state_)) {
                    if (down & HidNpadButton_B) return false;
                    break;
                }
                if (down & HidNpadButton_A) return false;
                // Nothing to open while the settings hold no row: no overlay
                // to notify through, and the history still uploading.
                if ((down & HidNpadButton_Y) && rereadNotifications()) dirty = true;
                if ((down & HidNpadButton_Y) && !settingsRows(state_).empty()) {
                    settings_ = readSettings();
                    state_.toasts = settings_.toasts;
                    state_.settingsRow = 0;
                    state_.screen = Screen::Settings;
                    dirty = true;
                    break;
                }
                if ((down & HidNpadButton_X) && state_.updateWaiting) {
                    // The offer put off earlier, opened again from here.
                    state_.updateWaiting = false;
                    state_.updateScroll = 0;
                    offerFromLinked_ = true;
                    state_.screen = Screen::UpdateOffer;
                    dirty = true;
                }
                break;
            case Screen::ConfirmRelink:
                if (down & HidNpadButton_A) {
                    // The module stops reporting until the new code is entered.
                    writeToken("");
                    linkAgain();
                    dirty = true;
                } else if (down & HidNpadButton_B) {
                    state_.screen = Screen::Settings;
                    dirty = true;
                }
                break;
            case Screen::ConfirmRemove:
                if (down & HidNpadButton_A) {
                    upload_.stop();
                    apply(removeModule());
                    state_.screen = Screen::Removed;
                    dirty = true;
                } else if (down & HidNpadButton_B) {
                    state_.screen = Screen::Settings;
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
            case Screen::Failed: {
                if (down & HidNpadButton_B) return false;
                // A console that could not reach the server for want of a
                // network tries again by itself once it has one.
                const bool cut = state_.network == Network::WifiOff || state_.network == Network::NoInternet;
                const bool back = state_.failure == Failure::Offline && waitsForNetwork_ && state_.network == Network::Ok;
                if (state_.failure == Failure::Offline && cut) waitsForNetwork_ = true;
                if ((down & HidNpadButton_A) || back) {
                    waitsForNetwork_ = false;
                    start(true);
                    dirty = true;
                }
                break;
            }
            default:
                break;
        }
        // The light along the progress bar moves every frame.
        if (state_.screen == Screen::Linked && state_.historyBehind) {
            state_.clockMs = (uint32_t)(armTicksToNs(armGetSystemTick()) / 1'000'000ULL);
            // The progress comes once a second; the bar glides to it. Back to
            // the start, for another try, it goes at once.
            const float way = state_.historyFraction - state_.historyShown;
            state_.historyShown = way < 0 ? state_.historyFraction : state_.historyShown + way * 0.05f;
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
