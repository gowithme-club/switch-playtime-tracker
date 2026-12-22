// gowithme.club for Nintendo Switch: the sysmodule that reports play activity
// to the gowithme.club server over the ingest API (docs/ingest-api-v1.md).
//
// Derived from llsc12/SwitchRPC (MIT), which supplied the sysmodule skeleton:
// the npdm permissions, heap sizing, socket configuration, psc sleep/wake
// protocol and the HTTP `Date` clock correction. The Discord client it was
// built around is gone; what replaces it talks to our own ingest endpoints.
//
// This build implements the heartbeat stream (live "who is playing now").
// Closed sessions come from the console's own play records (pdm) and are added
// on top of the watermark this loop already reads back from the server.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <switch.h>
#include <sys/stat.h>
#include <time.h>

#include <string>
#include <vector>

#include "config.hpp"
#include "console_id.hpp"
#include "ingest.hpp"
#include "logging.hpp"
#include "notify.hpp"
#include "play_journal.hpp"
#include "journal_dump.hpp"
#include "journal_upload.hpp"
#include "launch_owner.hpp"
#include "overlay.hpp"
#include "shared_files.hpp"
#include "toasts.hpp"
#include "utilities.hpp"
#include "version.hpp"

// The console's language, for the toasts.
static Lang g_lang = LANG_EN;

// Whether the server answered lately, for the installer to show (LINK_FILE).
// One failed heartbeat is a blink of the wifi and is retried in thirty
// seconds; the second in a row is a connection that is gone, or a key the
// server does not know: the console was removed on the site. Written only when
// that changes, not every minute.
enum class Link { Up, Down, Refused };
static unsigned g_failedHeartbeats = 0;
static Link g_linkShown = Link::Up;

// Another link: what was said of the one before is not about it.
static void forgetLink() {
    remove(LINK_FILE);
    g_failedHeartbeats = 0;
    g_linkShown = Link::Up;
}

static void noteHeartbeat(const HttpResult& sent) {
    if (sent) {
        g_failedHeartbeats = 0;
        if (g_linkShown != Link::Up) {
            remove(LINK_FILE);
            g_linkShown = Link::Up;
            writeToLog("[Network] The server answers again.");
        }
        return;
    }
    const Link link = sent.status == 401 ? Link::Refused : Link::Down;
    if (++g_failedHeartbeats < 2 || link == g_linkShown) return;
    FILE* file = fopen(LINK_FILE ".tmp", "w");
    if (file == NULL) return;
    fprintf(file, "{\"since\":%llu,\"refused\":%s}\n", (unsigned long long)getCorrectedNowSec(),
            link == Link::Refused ? "true" : "false");
    fclose(file);
    remove(LINK_FILE);
    rename(LINK_FILE ".tmp", LINK_FILE);
    g_linkShown = link;
    writeToLog(link == Link::Refused
                   ? "[Network] The server does not know this console's key; the installer links it again."
                   : "[Network] The server has not answered twice in a row; the installer shows the console offline.");
}

// The overlay menu on the card and the two switches a notification passes,
// the overlay's own and the module's, for the heartbeat (`system`). Read
// before every heartbeat, since a person turns either at any time: three
// looks at the card and one short file a minute, logged when the answer
// changes.
static void noteOverlay(const IngestConfig& cfg) {
    const char* overlay = "none";
    int notifications = -1;
    if (overlayPathIsFile(OVERLAY_LOADER_FILE)) {
        overlay = overlayPathIsFolder(ULTRAHAND_DIR) ? "Ultrahand" : "Tesla";
        if (overlayPathIsFolder(ULTRAHAND_NOTIFY_DIR)) notifications = ultrahandNotificationsOn();
    }
    ingestSetOverlay(overlay, notifications, cfg.ultrahandNotify);

    static char s_last[48] = "";
    char now[48];
    snprintf(now, sizeof(now), "%s, its notifications %s, ours %s", overlay,
             notifications < 0 ? "not there" : notifications ? "on" : "off", cfg.ultrahandNotify ? "on" : "off");
    if (strcmp(now, s_last) == 0) return;
    snprintf(s_last, sizeof(s_last), "%s", now);
    writeToLog("[Overlay] %s.", now);
}

// Which ready-made pack set this card up, by what only that pack puts on it
// (read from each pack's own archive, 2026-12-03): Kefir keeps its build
// number in its updater's folder, 4IFIR and UltraNX each write a config
// folder under their own name. Plain Atmosphère, or a pack not listed here,
// leaves it empty.
static void readPack(char* out, size_t size) {
    out[0] = '\0';
    FILE* file = fopen("sdmc:/switch/kefir-updater/version", "r");
    if (file != NULL) {
        char build[16] = "";
        if (fgets(build, sizeof(build), file) != NULL) build[strcspn(build, "\r\n")] = '\0';
        fclose(file);
        snprintf(out, size, build[0] != '\0' ? "Kefir %s" : "Kefir", build);
        return;
    }
    struct stat info;
    if (stat("sdmc:/config/4IFIR", &info) == 0) {
        snprintf(out, size, "4IFIR");
    } else if (stat("sdmc:/config/UltraNX", &info) == 0) {
        snprintf(out, size, "UltraNX");
    }
}

static bool versionNewer(const char* candidate, const char* current) {
    unsigned a[3] = {0, 0, 0}, b[3] = {0, 0, 0};
    if (sscanf(candidate, "%u.%u.%u", &a[0], &a[1], &a[2]) != 3) return false;
    sscanf(current, "%u.%u.%u", &b[0], &b[1], &b[2]);
    for (int i = 0; i < 3; i++) {
        if (a[i] != b[i]) return a[i] > b[i];
    }
    return false;
}

// Once a run, when the server names a newer release than this one: a new
// installer is how the module is updated, and only its owner can fetch it.
static void announceUpdate(const IngestConfig& cfg) {
    static bool announced = false;
    const char* latest = ingestLatestVersion();
    if (announced || latest[0] == '\0' || !versionNewer(latest, MODULE_VERSION)) return;
    announced = true;
    writeToLog("[Update] %s is out; this is %s.", latest, MODULE_VERSION);
    char text[kToastBytes];
    formatVersionOut(g_lang, latest, text, sizeof(text));
    notifyUltrahand(cfg, text);
}

// What a pass of the journal upload put on the site, as toasts. A few sessions
// get one each, named and timed by the server. A long backfill gets one line
// with the total: Ultrahand shows three toasts at once and queues the rest, and
// a week offline is not worth a queue of forty. History older than RECENT_SEC
// gets nothing at all — that is the journal draining, which the person did not
// just do.
static void announceSessions(const IngestConfig& cfg, const IngestBatchResult& stored) {
    if (stored.recent <= 0) return;
    char text[kToastBytes];
    if (stored.accepted > (int)IngestBatchResult::MAX_KEPT || stored.kept.size() != (size_t)stored.accepted) {
        formatSessionsSent(g_lang, stored.accepted, stored.totalSeconds, text, sizeof(text));
        notifyUltrahand(cfg, text);
        return;
    }
    // Same shape as the Telegram session card: the game on its own line, "7 min
    // · 41 min total" under it — Ultrahand breaks the text at '\n'. The total is
    // the server's, across every platform the person plays on, and is left out
    // when the server could not count it.
    for (const IngestStoredSession& row : stored.kept) {
        if (!row.recent) continue;
        formatSession(g_lang, row.titleName.c_str(), row.seconds, row.totalSeconds, text, sizeof(text));
        notifyUltrahand(cfg, text);
    }
}

// Every byte here is reserved for the life of the console — it is a static
// array, not a high-water mark — and it comes out of the pool the system also
// draws on when a game opens an applet. On this console 0x80000 (inherited from
// SwitchRPC, which had no reason to be frugal) made the album and Ni No Kuni's
// privacy-policy browser fail to open: hid died with kernel LimitReached and
// took the game with it, at the same instruction every time, and the game was
// fine the moment the sysmodule was switched off. Halving it was not enough —
// the browser appeared and died a second later — which is what sent libcurl and
// its TLS stack out of this module altogether.
//
// What has to fit: the socket driver's transfer memory (see the formula at
// socketInitialize — 128 KB), json-c, the psc thread's stack, and a journal
// scan's sessions; requests and answers pass through buffers of a kilobyte
// (http.cpp). 0x20000 was
// one step too far — the psc thread could not get its stack, and the module
// died quietly at startup. Measured here: 201 KB in use at boot, peaking at
// 223 KB during a journal backfill.
//
// 0x80000 was tried again, deliberately, because it is the only size that can
// hold the 144 KB control-data read that yields a game's name, and because the
// evidence against it had been gathered while this module was also wrong about
// several other things. The album opened, which the old evidence said it would
// not. Ni No Kuni's browser did not: the console froze on the applet opening,
// with the game's music still playing. Not the old crash — hid dying at
// 2001-0132 and taking the game with it — but a hang, which is what an applet
// refused its memory does instead.
//
// So the ceiling is real, it is somewhere below 0x80000, and it is worth more
// than the 144 KB read. A title's name is read from its control.nacp instead,
// which needs no heap (getTitleName).
#define INNER_HEAP_SIZE 0x50000

// How the module does, for the heartbeat (`diagnostics`).
static void noteDiagnostics() {
    static const u64 s_startTick = armGetSystemTick();
    IngestDiagnostics diagnostics;
    diagnostics.uptimeSec = (unsigned)(armTicksToNs(armGetSystemTick() - s_startTick) / 1000000000ULL);
    diagnostics.heapLow = INNER_HEAP_SIZE - heapUsedPeak();
    s32 position = 0;
    playJournalProgress(&position, &diagnostics.entries);
    diagnostics.failures = httpFailures();
    diagnostics.error = journalUploadError();
    diagnostics.skipped = journalUploadLeftOut();
    ingestSetDiagnostics(diagnostics);
}

#ifdef __cplusplus
extern "C" {
#endif

// Sysmodules must not use applet*.
u32 __nx_applet_type = AppletType_None;

// Sysmodules normally only want one FS session.
u32 __nx_fs_num_sessions = 1;

void __libnx_initheap(void) {
    static u8 inner_heap[INNER_HEAP_SIZE];
    extern void* fake_heap_start;
    extern void* fake_heap_end;

    fake_heap_start = inner_heap;
    fake_heap_end = inner_heap + sizeof(inner_heap);
}

void __appInit(void) {
    Result rc;

    rc = smInitialize();
    if (R_FAILED(rc)) diagAbortWithResult(MAKERESULT(Module_Libnx, LibnxError_InitFail_SM));

    // What the console runs, for the heartbeat. Atmosphère hands its own
    // "21.2.0|AMS 1.10.1|E" only to the HOME menu: every other program, this
    // one included, reads the plain system version, so the rest comes from
    // spl below.
    // The language goes up as the console writes it ("en-GB"): the code is
    // those characters in a u64.
    char languageCode[sizeof(u64) + 1] = "";
    if (R_SUCCEEDED(setInitialize())) {
        u64 code = 0;
        SetLanguage language;
        if (R_SUCCEEDED(setGetSystemLanguage(&code))) {
            memcpy(languageCode, &code, sizeof(code));
            if (R_SUCCEEDED(setMakeLanguage(code, &language))) g_lang = languageFromSystem(language);
        }
        setExit();
    }

    char firmware[0x19] = "";
    const char* model = "";
    rc = setsysInitialize();
    if (R_SUCCEEDED(rc)) {
        SetSysFirmwareVersion fw;
        rc = setsysGetFirmwareVersion(&fw);
        if (R_SUCCEEDED(rc)) {
            hosversionSet(MAKEHOSVERSION(fw.major, fw.minor, fw.micro));
            snprintf(firmware, sizeof(firmware), "%.*s", (int)sizeof(fw.display_version), fw.display_version);
        }
        // The console's own name, read while set:sys is open anyway: holding a
        // session for it would cost the system one more for a value that
        // changes only when someone renames the console.
        SetSysDeviceNickName nickname;
        if (R_SUCCEEDED(setsysGetDeviceNickname(&nickname))) {
            nickname.nickname[sizeof(nickname.nickname) - 1] = '\0';
            ingestSetDeviceName(nickname.nickname);
        }
        // The model, by the name its box carries. The two development units
        // keep their code names.
        SetSysProductModel product = SetSysProductModel_Invalid;
        if (R_SUCCEEDED(setsysGetProductModel(&product))) {
            switch (product) {
                case SetSysProductModel_Nx: model = "Switch"; break;
                case SetSysProductModel_Iowa: model = "Switch (2019)"; break;
                case SetSysProductModel_Hoag: model = "Switch Lite"; break;
                case SetSysProductModel_Aula: model = "Switch OLED"; break;
                case SetSysProductModel_Copper: model = "Copper"; break;
                case SetSysProductModel_Calcio: model = "Calcio"; break;
                default: break;
            }
        }
        setsysExit();
    }

    // Atmosphère's version and whether it boots from emuMMC: config items 65000
    // and 65007 that exosphère adds to spl (Atmosphère's spl_types.hpp; libnx
    // does not name them). Major, minor and micro are the API version's top
    // three bytes; an emuMMC type of 0 is sysMMC. The same values whatever pack
    // renamed "AMS" in the HOME menu's string.
    char cfw[24] = "";
    int emummc = -1;
    if (R_SUCCEEDED(splInitialize())) {
        u64 value = 0;
        if (R_SUCCEEDED(splGetConfig((SplConfigItem)65000, &value))) {
            snprintf(cfw, sizeof(cfw), "AMS %u.%u.%u", (unsigned)((value >> 56) & 0xff),
                     (unsigned)((value >> 48) & 0xff), (unsigned)((value >> 40) & 0xff));
        }
        if (R_SUCCEEDED(splGetConfig((SplConfigItem)65007, &value))) emummc = value != 0;
        char consoleId[33];
        if (readConsoleId(consoleId)) ingestSetConsoleId(consoleId);
        splExit();
    }
    ingestSetSystem(firmware, cfw, emummc);
    ingestSetConsole(model, languageCode);

    rc = fsInitialize();
    if (R_FAILED(rc)) diagAbortWithResult(MAKERESULT(Module_Libnx, LibnxError_InitFail_FS));

    timeInitialize();
    nifmInitialize(NifmServiceType_System);
    fsdevMountSdmc();
    initLog();
    char pack[24];
    readPack(pack, sizeof(pack));
    ingestSetPack(pack);
    writeToLog("[Init] System %s, %s, %s%s%s.", firmware[0] ? firmware : "version unknown",
               cfw[0] ? cfw : "Atmosphère version unknown",
               emummc < 0 ? "storage unknown" : (emummc ? "emuMMC" : "sysMMC"), pack[0] ? ", " : "", pack);
    writeToLog("[Init] Console %s, language %s.", model[0] ? model : "of an unknown model",
               languageCode[0] ? languageCode : "unknown");

    // These numbers are not "how much memory the sockets may use". They are the
    // socket driver's own working memory, and libnx sizes a transfer memory
    // block from them, exactly:
    //
    //   tmem = page_up(tcp_tx_max + tcp_rx_max + udp_tx + udp_rx) × sb_efficiency
    //
    // libnx's own comment on that formula: below the size the config implies,
    // "the BSD sockets service would only send ZeroWindow packets (for TCP),
    // resulting in a transfer rate not exceeding 1 byte/s". Here that does not
    // mean a slow send: a 300-byte POST into an established connection stays in
    // one send() call for over a minute without returning, and no timeout can
    // end a call that never comes back.
    //
    // So these are SwitchRPC's values, which carry heavier traffic than this
    // module will ever produce, on this same hardware: 0x8000 × 4 = 128 KB of
    // transfer memory. Do not trim them to save heap; if they must change, move
    // sb_efficiency one step at a time and confirm a POST goes through after each.
    SocketInitConfig sockConf = {
        .tcp_tx_buf_size = 0x800,
        .tcp_rx_buf_size = 0x1000,
        .tcp_tx_buf_max_size = 0x2EE0,
        .tcp_rx_buf_max_size = 0x2EE0,

        .udp_tx_buf_size = 0x1000,
        .udp_rx_buf_size = 0x1000,

        .sb_efficiency = 4,

        .num_bsd_sessions = 2,
        .bsd_service_type = BsdServiceType_System,
    };
    rc = socketInitialize(&sockConf);
    if (R_FAILED(rc)) {
        writeToLog(
            "[Init] socketInitialize failed (0x%08X) — probably memory pressure. "
            "Nothing will be reported. Try disabling other sysmodules.",
            rc);
    } else {
        writeToLog("[Init] Socket driver up on bsd:s, %u session, sb_efficiency %u.",
                   (unsigned)sockConf.num_bsd_sessions, (unsigned)sockConf.sb_efficiency);
    }

    pmdmntInitialize();
    // acc, pdm:qry and ncm are deliberately *not* opened here — see
    // openUserServices and getTitleName.
    pscmInitialize();

    smExit();
}

void __appExit(void) {
    g_pscThreadRun = false;
    if (g_pscReady) {
        threadWaitForExit(&g_pscThread);
        threadClose(&g_pscThread);
        pscPmModuleFinalize(&g_pscModule);
        pscPmModuleClose(&g_pscModule);
    }
    pscmExit();

    writeToLog("[Exit] Sysmodule stopping.");

    socketExit();
    closeUserServices();
    pmdmntExit();
    nifmExit();
    timeExit();

    fsdevUnmountAll();
    fsExit();
}

#ifdef __cplusplus
}
#endif

// How long to wait for the launching profile to show itself before settling for
// whoever the console already had open. A game opens its user during its own
// startup — splash screens first — so the answer is not there the moment the
// title appears; it usually lands within a few seconds and always well inside a
// minute.
#define USER_GRACE_SEC 60

// How far before the launch a play-journal entry may be stamped and still count
// as this session's. The profile is picked before the game starts, the module
// notices the title up to a poll late, and the console clock is its own idea of
// time — but a previous launch of the same game is minutes or days away, not
// two, so this separates them without being tight.
#define PDM_LAUNCH_SLACK_SEC 120

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    // The heap size identifies the build in the log: this module is tuned
    // against a limit that is only visible on the console, and a test run that
    // cannot name the build it ran proves nothing.
    writeToLog("[Init] %s started (heap %u KB).", MODULE_CLIENT,
               (unsigned)(INNER_HEAP_SIZE / 1024));
    // What the socket driver's transfer memory left behind. This is the budget
    // everything else in the module has to fit in.
    logHeapUsage("after socket init");
    // A file left from before a restart says nothing about now (LINK_FILE).
    remove(LINK_FILE);

    noteDiagnostics();  // counts the time from here

    IngestConfig cfg;
    loadConfigIfChanged(&cfg);
    journalUploadLinkedAs(cfg);

    AppInfo lastInfo = {};
    u64 accumulatedAwake = 0;  // awake seconds already banked for the current game
    u64 chunkStartRaw = 0;     // raw clock when the current awake chunk started
    u64 launchSeenRaw = 0;     // raw clock when the running game was first found
    u64 lastHeartbeatRaw = 0;
    bool installerHadHistory = false;  // whether the installer was sending the history at the last pass
    std::string watermark;
    std::string sessionUser;      // profile of the running session, empty = use the config's account
    std::string sessionUid;       // that profile's uid, sent beside its name
    bool profilesListed = false;  // whether the console's profile list has gone to ingest yet
    bool sessionUserSettled = true;  // false while we are still waiting for the launching profile
    AccountUid userBeforeLaunch = {};
    u64 userGraceUntilRaw = 0;
    u64 launchRawSec = 0;  // earliest play-journal stamp that can belong to this session

    waitForNetworkReady();

    // Register with psc and start the thread that watches for sleep/wake.
    {
        ueventCreate(&g_pscWakeMain, true);
        ueventCreate(&g_sleepPrepDone, true);
        static const u32 pscDeps[] = {PscPmModuleId_Fs, PscPmModuleId_Nifm};
        Result prc = pscmGetPmModule(&g_pscModule, (PscPmModuleId)0x5250, pscDeps,
                                     sizeof(pscDeps) / sizeof(pscDeps[0]), true);
        if (R_SUCCEEDED(prc)) {
            if (R_SUCCEEDED(threadCreate(&g_pscThread, pscThreadFunc, NULL, NULL, 0x4000, 0x2C, -2))) {
                threadStart(&g_pscThread);
                g_pscReady = true;
                writeToLog("[Init] PSC power-state monitoring active.");
            } else {
                // Without the ack thread we would stall power transitions.
                pscPmModuleFinalize(&g_pscModule);
                pscPmModuleClose(&g_pscModule);
                writeToLog("[Init] Warning: could not start the PSC thread; sleep detection is off.");
            }
        } else {
            writeToLog("[Init] Warning: pscmGetPmModule failed (0x%08X); sleep detection is off.", prc);
        }
    }

    while (true) {
        bool forceHeartbeat = false;

        dumpJournalIfAsked();

        // Just woke up: the network stack needs a moment, and the game that was
        // running is still running.
        if (g_wokeFromSleep) {
            g_wokeFromSleep = false;
            g_asleep = false;
            waitForNetworkReady();

            if (lastInfo.tid != 0) {
                writeToLog("[Loop] Woke up, resuming %016llX", (unsigned long long)lastInfo.tid);
                chunkStartRaw = getRawNowSec();
            }
            forceHeartbeat = true;
        }

        // Config is re-read whenever the file changes, so the URL or token can
        // be fixed without rebooting the console.
        writeTrace("loop: loadConfigIfChanged");
        if (loadConfigIfChanged(&cfg)) {
            forceHeartbeat = cfg.valid;
            if (journalUploadLinkedAs(cfg)) forgetLink();
        }

        // The installer took the history over, or is done with it: either way
        // the next step is this module's heartbeat, and a person is watching.
        const bool uploading = installerSendsHistory();
        if (uploading != installerHadHistory) {
            installerHadHistory = uploading;
            forceHeartbeat = true;
            writeToLog(uploading ? "[Journal] The installer is sending the history; this module waits."
                                 : "[Journal] The installer no longer sends the history.");
        }

        if (!g_asleep && cfg.valid) {
            AppInfo info = {};
            writeTrace("loop: get_app_info");
            get_app_info(&info);
            writeTrace("loop: app info read");

            // tid is filled before the name lookup, so a title with no control
            // data still counts as playing — the name is what goes missing.
            const bool playing = info.tid != 0;

            if (playing && info.tid != lastInfo.tid) {
                lastInfo = info;
                accumulatedAwake = 0;
                chunkStartRaw = getRawNowSec();
                launchSeenRaw = chunkStartRaw;

                // Whoever the console has open right now is the *previous*
                // player: the new game has not opened its user yet. Keep it as
                // the baseline — a change away from it is the launch we want,
                // and no change means the same person started another game.
                sessionUser.clear();
                sessionUid.clear();
                sessionUserSettled = false;
                userBeforeLaunch = AccountUid{};

                writeTrace("launch: openUserServices for the baseline profile");
                if (openUserServices()) {
                    writeTrace("launch: accountGetLastOpenedUser");
                    getCurrentUserUid(&userBeforeLaunch);
                    // A launch is when the list is read again: a profile added
                    // or deleted since reaches the site with the next game.
                    std::vector<RegisteredUser> profiles;
                    if (getRegisteredUsers(&profiles)) {
                        ingestSetProfiles(profiles);
                        profilesListed = true;
                    }
                    writeTrace("launch: closeUserServices");
                    closeUserServices();
                }
                writeTrace("launch: baseline profile done");

                userGraceUntilRaw = chunkStartRaw + USER_GRACE_SEC;
                launchRawSec = chunkStartRaw > PDM_LAUNCH_SLACK_SEC ? chunkStartRaw - PDM_LAUNCH_SLACK_SEC : 0;

                writeToLog("[Loop] Now playing %016llX (%s), waiting for the profile", (unsigned long long)info.tid,
                           info.title_name);
            } else if (!playing && lastInfo.tid != 0) {
                writeToLog("[Loop] Stopped playing %016llX", (unsigned long long)lastInfo.tid);
                lastInfo = AppInfo{};
                sessionUser.clear();
                sessionUid.clear();
                sessionUserSettled = true;
                accumulatedAwake = 0;
                chunkStartRaw = 0;
                forceHeartbeat = true;
            }

            if (lastInfo.tid != 0 && !sessionUserSettled) writeTrace("profile: openUserServices");

            if (lastInfo.tid != 0 && !sessionUserSettled && openUserServices()) {
                writeTrace("profile: services open");
                const bool graceOver = getRawNowSec() >= userGraceUntilRaw;
                AccountUid uid = {};
                const char* how = NULL;
                writeTrace("profile: getUserForTitle (pdm scan)");

                // In order of authority. pdm ties the account to the very
                // application, so it is the only source that cannot be confused
                // by whatever happened just before the launch.
                if (getUserForTitle(lastInfo.tid, launchRawSec, &uid)) {
                    how = "play journal";
                } else if ((writeTrace("profile: getOnlyRegisteredUser (acc ListAllUsers)"),
                            getOnlyRegisteredUser(&uid))) {
                    how = "the console's only profile";
                } else if ((writeTrace("profile: getSingleOpenUser (acc ListOpenUsers)"), getSingleOpenUser(&uid))) {
                    how = "the only open profile";
                } else if ((writeTrace("profile: accountGetLastOpenedUser"), getCurrentUserUid(&uid)) &&
                           memcmp(&uid, &userBeforeLaunch, sizeof(uid)) != 0) {
                    how = "a profile opened after the launch";
                }
                writeTrace("profile: sources consulted");

                if (how != NULL || graceOver) {
                    char selectedUid[33] = {};
                    const bool namedByJournal = how != NULL && strcmp(how, "play journal") == 0;

                    if (how == NULL) {
                        // Out of grace with nothing better: whoever was open
                        // when the game started, which is right whenever the
                        // same person simply started another game.
                        how = "nothing better than the profile from before";
                        uid = userBeforeLaunch;
                    }

                    if (!accountUidIsValid(&uid) &&
                        (writeTrace("profile: getConfiguredDefaultUser (config defaultUid)"),
                         getConfiguredDefaultUser(cfg.defaultUid.c_str(), &uid))) {
                        // Nobody was open before the launch either, so there is
                        // no evidence left to weigh — the console has simply
                        // never been told who is at it. defaultUid is the owner
                        // answering that question in advance, which beats
                        // reporting the session under the config account as if
                        // no profile existed.
                        how = "the configured default profile";
                    }

                    UserInfo user = {};
                    writeTrace("profile: getUserInfo (nickname)");
                    if (getUserInfo(&uid, &user)) {
                        sessionUser = resolveServerAccount(cfg, &user);
                        sessionUid = user.uid_string;
                        memcpy(selectedUid, user.uid_string, sizeof(selectedUid));

                        // The journal has no account for this launch, and it is
                        // read after the game has closed: it files the session
                        // under the profile settled on here.
                        if (!namedByJournal) rememberLaunchOwner(lastInfo.tid, launchSeenRaw, selectedUid);
                    }

                    sessionUserSettled = true;
                    // The session is only reported once it has an owner, so the
                    // wait costs a little live-status latency and nothing else:
                    // startedAt is measured from the launch either way.
                    forceHeartbeat = true;

                    char sources[160];
                    writeTrace("profile: describeUserSources (re-scans pdm and acc)");
                    describeUserSources(lastInfo.tid, launchRawSec, sources, sizeof(sources));
                    writeToLog("[Loop] Playing as %s uid=%s, by %s (%s)",
                               sessionUser.empty() ? "<unknown, using the config account>" : sessionUser.c_str(),
                               selectedUid[0] != '\0' ? selectedUid : "-", how, sources);
                }

                writeTrace("profile: closeUserServices");
                closeUserServices();
                writeTrace("profile: done");
            }

            const u64 nowRaw = getRawNowSec();
            const bool due = nowRaw - lastHeartbeatRaw >= (u64)HEARTBEAT_SECONDS;

            if (forceHeartbeat || due) {
                u64 startedAt = 0;
                // A session with no owner yet is not reported at all. Naming the
                // wrong profile and correcting it a minute later would leave the
                // server holding a real, if short, session for somebody who was
                // not playing — worse than a late badge.
                const bool report = lastInfo.tid != 0 && sessionUserSettled;

                if (report) {
                    // Sleep is excluded: only awake seconds count towards the
                    // "playing for N minutes" the dashboard shows.
                    const u64 awake = accumulatedAwake + (nowRaw - chunkStartRaw);
                    startedAt = getCorrectedNowSec() - awake;
                }

                // "switch" is the fallback, not the answer: it names the
                // console when the profile could not be read.
                const std::string account = sessionUser.empty() ? std::string("switch") : sessionUser;

                // Once after start, so the site knows the console's profiles
                // before the first game is launched.
                if (!profilesListed && openUserServices()) {
                    std::vector<RegisteredUser> profiles;
                    if (getRegisteredUsers(&profiles)) {
                        ingestSetProfiles(profiles);
                        profilesListed = true;
                    }
                    closeUserServices();
                }

                noteOverlay(cfg);
                noteDiagnostics();
                writeTrace("heartbeat: POST /ingest/v1/heartbeat");
                const HttpResult sent =
                    ingestHeartbeat(cfg, report ? &lastInfo : NULL, startedAt, account, sessionUid, &watermark);
                noteHeartbeat(sent);
                if (sent) {
                    writeTrace("heartbeat: accepted");
                    lastHeartbeatRaw = nowRaw;
                    announceUpdate(cfg);

                    // PDM is the durable offline buffer: the closed sessions
                    // are read from it after every heartbeat, from the
                    // watermark the server answers with.
                    const JournalPass pass = passJournalUpload(cfg, &watermark, report);
                    if (pass.handedOver) installerHadHistory = true;  // it may have asked since this pass began
                    announceSessions(cfg, pass.stored);
                    writeTrace("journal: pass done");
                } else {
                    writeTrace("heartbeat: failed");
                    // Retry sooner than the full interval — a failed heartbeat
                    // usually means the NAS or the wifi blinked.
                    const u64 retryDelay = 30;
                    lastHeartbeatRaw = (u64)HEARTBEAT_SECONDS > retryDelay
                                           ? nowRaw + retryDelay - (u64)HEARTBEAT_SECONDS
                                           : nowRaw;
                }
            }
        }

        // Sleep ~10s, or wake early when psc pokes us. Less while the installer
        // is open: a person waits there for a new key to be read, and for the
        // history to change hands.
        writeTrace("loop: idle");
        const bool watched = installerHadHistory || installerIsOpen();
        waitSingle(waiterForUEvent(&g_pscWakeMain), (watched ? 2ULL : 10ULL) * 1000 * 1000 * 1000);

        // About to sleep with wifi still up: this is the only moment we can tell
        // the server the console is going away. Otherwise live status would sit
        // there until the server's 5 minute TTL expires it.
        if (g_sleepPending) {
            g_sleepPending = false;
            writeToLog("[Loop] Sleep imminent, flushing an idle heartbeat.");

            if (lastInfo.tid != 0) {
                accumulatedAwake += getRawNowSec() - chunkStartRaw;
            }

            if (cfg.valid) {
                ingestHeartbeat(cfg, NULL, 0, "switch", "", &watermark);
            }

            g_asleep = true;
            ueventSignal(&g_sleepPrepDone);
        }
    }

    return 0;
}
