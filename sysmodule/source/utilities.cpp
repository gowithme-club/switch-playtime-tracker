#include "utilities.hpp"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <switch.h>
#include <time.h>

#include "journal_clock.hpp"
#include "logging.hpp"
#include "takeover.hpp"
#include "title_names.hpp"

void waitForNetworkReady() {
    writeToLog("[Network] Waiting for the network to come up...");

    while (true) {
        NifmInternetConnectionType connectionType;
        u32 wifiStrength;
        NifmInternetConnectionStatus connectionStatus;

        Result rc = nifmGetInternetConnectionStatus(&connectionType, &wifiStrength, &connectionStatus);

        if (R_SUCCEEDED(rc) && connectionStatus == NifmInternetConnectionStatus_Connected) {
            break;
        }

        svcSleepThread(1 * 1000 * 1000 * 1000ULL);
    }

    writeToLog("[Network] Network is up.");
}

// The user clock at the previous look at the running application, and which
// process that look found (0 for none): a launch that turns out to be the
// homebrew menu happened between that look and this one (takeover.hpp).
static u64 g_lastLookRaw = 0;
static u64 g_lastLookPid = 0;

Result get_app_info(AppInfo* info) {
    const u64 previousLookRaw = g_lastLookRaw;
    const u64 previousLookPid = g_lastLookPid;
    g_lastLookRaw = getRawNowSec();
    g_lastLookPid = 0;

    writeTrace("  pm: pmdmntGetApplicationProcessId");
    Result rc = pmdmntGetApplicationProcessId(&info->pid);
    if (R_FAILED(rc)) return rc;
    g_lastLookPid = info->pid;

    writeTrace("  pm: pmdmntGetProgramId");
    rc = pmdmntGetProgramId(&info->tid, info->pid);
    if (R_FAILED(rc)) {
        info->tid = 0;
        return rc;
    }

    writeTrace("  pm: AtmosphereGetProcessInfo");
    if (isHomebrewTakeover(info->pid, info->tid, previousLookPid != info->pid ? previousLookRaw : 0)) {
        info->tid = 0;
        return MAKERESULT(Module_Libnx, LibnxError_NotFound);
    }

    writeTrace("  ncm: getTitleName");
    getTitleName(info->tid, info->title_name, sizeof(info->title_name));
    return 0;
}

bool getCurrentUserUid(AccountUid* out) {
    if (out == NULL) return false;

    AccountUid uid = {};
    writeTrace("    acc: accountGetLastOpenedUser");
    if (R_FAILED(accountGetLastOpenedUser(&uid)) || !accountUidIsValid(&uid)) return false;

    *out = uid;
    return true;
}

bool getUserName(const AccountUid* uid, char* out, size_t outSize) {
    if (uid == NULL || out == NULL || outSize == 0 || !accountUidIsValid(uid)) return false;

    AccountProfile profile;
    if (R_FAILED(accountGetProfile(&profile, *uid))) return false;

    AccountProfileBase base = {};
    const Result rc = accountProfileGet(&profile, NULL, &base);
    accountProfileClose(&profile);
    if (R_FAILED(rc)) return false;

    // nickname is a fixed 0x20 field and is not guaranteed to be terminated.
    char nickname[sizeof(base.nickname) + 1];
    memcpy(nickname, base.nickname, sizeof(base.nickname));
    nickname[sizeof(base.nickname)] = '\0';

    if (nickname[0] == '\0') return false;

    strncpy(out, nickname, outSize - 1);
    out[outSize - 1] = '\0';
    return true;
}

static void formatAccountUid(const AccountUid& uid, char* out, size_t outSize) {
    snprintf(out, outSize, "%016llX%016llX", (unsigned long long)uid.uid[1],
             (unsigned long long)uid.uid[0]);
}

bool getUserInfo(const AccountUid* uid, UserInfo* out) {
    if (uid == NULL || out == NULL || !accountUidIsValid(uid)) return false;

    memset(out, 0, sizeof(*out));
    out->uid = *uid;
    formatAccountUid(*uid, out->uid_string, sizeof(out->uid_string));
    getUserName(uid, out->nickname, sizeof(out->nickname));
    return true;
}

bool getUserForPlayEventIndex(s32 entryIndex, UserInfo* out) {
    if (out == NULL || entryIndex < 0) return false;

    PdmAccountEvent events[8] = {};
    s32 count = 0;
    if (R_FAILED(pdmqryQueryAccountEvent(entryIndex, events, 8, &count))) return false;

    for (s32 i = 0; i < count; i++) {
        if ((s32)events[i].entry_index != entryIndex || !accountUidIsValid(&events[i].uid)) continue;
        return getUserInfo(&events[i].uid, out);
    }

    return false;
}

bool getUserForPlayLaunch(u64 titleId, s32 launchIndex, u64 launchTimestamp, UserInfo* out) {
    if (out == NULL || titleId == 0 || launchIndex < 0) return false;

    const u64 applicationId = titleId & ~0xFFFULL;
    s32 total = 0;
    s32 start = 0;
    s32 end = 0;
    if (R_FAILED(pdmqryGetAvailablePlayEventRange(&total, &start, &end))) return false;

    PdmAccountEvent accountEvents[64] = {};
    s32 queryStart = launchIndex - 24;
    if (queryStart < start) queryStart = start;
    s32 accountCount = 0;

    if (R_SUCCEEDED(pdmqryQueryAccountEvent(queryStart, accountEvents, 64, &accountCount))) {
        s32 best = -1;
        s32 bestIndexDistance = 0x7FFFFFFF;
        u64 bestTimeDistance = ~0ULL;

        for (s32 i = 0; i < accountCount; i++) {
            const PdmAccountEvent& event = accountEvents[i];
            if (!accountUidIsValid(&event.uid) || (event.program_id & ~0xFFFULL) != applicationId) continue;

            const s32 eventIndex = (s32)event.entry_index;
            const s32 indexDistance = eventIndex >= launchIndex ? eventIndex - launchIndex : launchIndex - eventIndex;
            if (indexDistance > 24) continue;

            const u64 eventTimestamp = event.timestamp_network != 0 ? event.timestamp_network : event.timestamp_user;
            const u64 timeDistance = eventTimestamp >= launchTimestamp ? eventTimestamp - launchTimestamp
                                                                        : launchTimestamp - eventTimestamp;
            if (launchTimestamp != 0 && eventTimestamp != 0 && timeDistance > 30) continue;

            if (best < 0 || timeDistance < bestTimeDistance ||
                (timeDistance == bestTimeDistance && indexDistance < bestIndexDistance)) {
                best = i;
                bestIndexDistance = indexDistance;
                bestTimeDistance = timeDistance;
            }
        }

        if (best >= 0) return getUserInfo(&accountEvents[best].uid, out);
    }

    AccountUid users[ACC_USER_LIST_SIZE] = {};
    s32 userCount = 0;
    if (R_FAILED(accountListAllUsers(users, ACC_USER_LIST_SIZE, &userCount))) return false;

    s32 bestUser = -1;
    s32 bestIndexDistance = 0x7FFFFFFF;
    u64 bestTimeDistance = ~0ULL;

    for (s32 i = 0; i < userCount; i++) {
        PdmPlayStatistics stats = {};
        if (R_FAILED(pdmqryQueryPlayStatisticsByApplicationIdAndUserAccountId(applicationId, users[i], true, &stats))) {
            continue;
        }

        const s32 statsIndex = (s32)stats.last_entry_index;
        const s32 indexDistance = statsIndex >= launchIndex ? statsIndex - launchIndex : launchIndex - statsIndex;
        if (indexDistance > 24) continue;

        const u64 statsTimestamp = stats.last_timestamp_network != 0 ? stats.last_timestamp_network
                                                                      : stats.last_timestamp_user;
        const u64 timeDistance = statsTimestamp >= launchTimestamp ? statsTimestamp - launchTimestamp
                                                                    : launchTimestamp - statsTimestamp;
        if (launchTimestamp != 0 && statsTimestamp != 0 && timeDistance > 30) continue;

        if (bestUser < 0 || timeDistance < bestTimeDistance ||
            (timeDistance == bestTimeDistance && indexDistance < bestIndexDistance)) {
            bestUser = i;
            bestIndexDistance = indexDistance;
            bestTimeDistance = timeDistance;
        }
    }

    return bestUser >= 0 && getUserInfo(&users[bestUser], out);
}

static bool g_userServicesOpen = false;

bool openUserServices() {
    if (g_userServicesOpen) return true;

    // sm hands out service handles and is not needed afterwards, so it is
    // opened and dropped around the two that are.
    writeTrace("  sm: smInitialize");
    if (R_FAILED(smInitialize())) return false;

    writeTrace("  acc: accountInitialize");
    Result rc = accountInitialize(AccountServiceType_System);
    if (R_SUCCEEDED(rc)) {
        writeTrace("  pdm: pdmqryInitialize");
        rc = pdmqryInitialize();
        if (R_FAILED(rc)) accountExit();
    }

    writeTrace("  sm: smExit");
    smExit();

    g_userServicesOpen = R_SUCCEEDED(rc);
    return g_userServicesOpen;
}

void closeUserServices() {
    if (!g_userServicesOpen) return;

    pdmqryExit();
    accountExit();
    g_userServicesOpen = false;
}

// ListOpenUsers, acc cmd 3. libnx wraps ListAllUsers (cmd 2) and not this one,
// though this is the one that says who is playing rather than who exists.
//
// It answers exactly as ListAllUsers does: an array of eight ids through a
// pointer buffer, the unused ones zero, and no count; the request is built as
// libnx builds that one. Asked any other way acc closes the session without an
// answer (0xF601), and every acc call after it fails until the service is
// opened again — a profile's nickname among them.
static Result accountListOpenUsers(AccountUid* uids, s32 max_uids, s32* total) {
    AccountUid all[ACC_USER_LIST_SIZE] = {};
    *total = 0;

    const Result rc = serviceDispatch(accountGetServiceSession(), 3,
        .buffer_attrs = {SfBufferAttr_HipcPointer | SfBufferAttr_Out},
        .buffers = {{all, sizeof(all)}}, );
    if (R_FAILED(rc)) {
        char stage[64];
        snprintf(stage, sizeof(stage), "    acc: ListOpenUsers failed, 0x%08X", rc);
        writeTrace(stage);
        return rc;
    }

    for (s32 i = 0; i < ACC_USER_LIST_SIZE; i++) {
        if (!accountUidIsValid(&all[i])) break;
        if (*total < max_uids) uids[*total] = all[i];
        (*total)++;
    }
    return 0;
}

// Every profile registered on the console, open or not, in creation order.
static bool listRegisteredUsers(AccountUid* users, s32* count) {
    *count = 0;
    writeTrace("    acc: ListAllUsers");
    return R_SUCCEEDED(accountListAllUsers(users, ACC_USER_LIST_SIZE, count)) && *count > 0;
}

bool getRegisteredUsers(std::vector<RegisteredUser>* out) {
    if (out == NULL) return false;

    AccountUid users[ACC_USER_LIST_SIZE] = {};
    s32 count = 0;
    if (!listRegisteredUsers(users, &count)) return false;

    out->clear();
    for (s32 i = 0; i < count && i < ACC_USER_LIST_SIZE; i++) {
        if (!accountUidIsValid(&users[i])) continue;
        char id[33];
        formatAccountUid(users[i], id, sizeof(id));
        char name[33] = "";
        getUserName(&users[i], name, sizeof(name));
        out->push_back(RegisteredUser{id, name});
    }
    return !out->empty();
}

bool getOnlyRegisteredUser(AccountUid* out) {
    if (out == NULL) return false;

    AccountUid users[ACC_USER_LIST_SIZE] = {};
    s32 count = 0;
    if (!listRegisteredUsers(users, &count)) return false;
    // Two profiles and nothing naming one is a guess; one profile is a fact.
    if (count != 1 || !accountUidIsValid(&users[0])) return false;

    *out = users[0];
    return true;
}

bool getConfiguredDefaultUser(const char* canonicalUid, AccountUid* out) {
    if (out == NULL || canonicalUid == NULL || canonicalUid[0] == '\0') return false;

    AccountUid users[ACC_USER_LIST_SIZE] = {};
    s32 count = 0;
    if (!listRegisteredUsers(users, &count)) return false;

    // Matched against the console rather than parsed and trusted: a typo in the
    // config must not invent a profile the server would then file sessions
    // under. No match means no answer, which is the same as no setting.
    for (s32 i = 0; i < count; i++) {
        char formatted[33];
        formatAccountUid(users[i], formatted, sizeof(formatted));
        if (strcmp(formatted, canonicalUid) != 0) continue;
        if (!accountUidIsValid(&users[i])) return false;

        *out = users[i];
        return true;
    }

    return false;
}

bool getSingleOpenUser(AccountUid* out) {
    if (out == NULL) return false;

    AccountUid uids[ACC_USER_LIST_SIZE] = {};
    s32 total = 0;

    writeTrace("    acc: ListOpenUsers");
    if (R_FAILED(accountListOpenUsers(uids, ACC_USER_LIST_SIZE, &total))) return false;
    // Two open users cannot be told apart from here, and none means the game
    // has not opened one yet. Only a single answer is an answer.
    if (total != 1 || !accountUidIsValid(&uids[0])) return false;

    *out = uids[0];
    return true;
}

bool getUserForTitle(u64 titleId, u64 sinceRawSec, AccountUid* out) {
    if (out == NULL || titleId == 0) return false;

    s32 total = 0;
    s32 start = 0;
    s32 end = 0;

    writeTrace("    pdm: pdmqryGetAvailablePlayEventRange");
    if (R_FAILED(pdmqryGetAvailablePlayEventRange(&total, &start, &end)) || total <= 0) return false;

    const s32 WINDOW = 32;
    const s32 MAX_BACK = 256;
    PdmAccountEvent events[WINDOW] = {};

    for (s32 back = 0; back < MAX_BACK; back += WINDOW) {
        s32 index = end - back - WINDOW;
        if (index < start) index = start;

        s32 count = 0;
        memset(events, 0, sizeof(events));
        writeTrace("    pdm: pdmqryQueryAccountEvent");
        if (R_FAILED(pdmqryQueryAccountEvent(index, events, WINDOW, &count)) || count <= 0) return false;
        if (count > WINDOW) count = WINDOW;

        for (s32 i = count - 1; i >= 0; i--) {
            if (events[i].program_id != titleId) continue;
            if (events[i].timestamp_user < sinceRawSec) return false;
            if (!accountUidIsValid(&events[i].uid)) continue;
            *out = events[i].uid;
            return true;
        }

        if (index == start) break;
    }

    return false;
}

void describeUserSources(u64 titleId, u64 sinceRawSec, char* out, size_t outSize) {
    if (out == NULL || outSize == 0) return;

    char name[0x21];
    AccountUid uid = {};
    size_t used = 0;

    used += snprintf(out + used, outSize - used, "pdm=");
    if (getUserForTitle(titleId, sinceRawSec, &uid) && getUserName(&uid, name, sizeof(name))) {
        used += snprintf(out + used, outSize - used, "%s", name);
    } else {
        used += snprintf(out + used, outSize - used, "-");
    }

    used += snprintf(out + used, outSize - used, " open=");
    if (getSingleOpenUser(&uid) && getUserName(&uid, name, sizeof(name))) {
        used += snprintf(out + used, outSize - used, "%s", name);
    } else {
        used += snprintf(out + used, outSize - used, "-");
    }

    used += snprintf(out + used, outSize - used, " last=");
    if (getCurrentUserUid(&uid) && getUserName(&uid, name, sizeof(name))) {
        snprintf(out + used, outSize - used, "%s", name);
    } else {
        snprintf(out + used, outSize - used, "-");
    }
}

// psc id 0x5250 is an arbitrary unused id (system ones stop at 127); the deps
// {fs, nifm} put us down before them on sleep and back up after them on wake.

PscPmModule g_pscModule;
Thread g_pscThread;
bool g_pscReady = false;
volatile bool g_pscThreadRun = true;
volatile bool g_wokeFromSleep = false;
volatile bool g_sleepPending = false;
volatile bool g_asleep = false;
UEvent g_pscWakeMain;
UEvent g_sleepPrepDone;

void pscThreadFunc(void* arg) {
    (void)arg;

    while (g_pscThreadRun) {
        // 1s timeout so shutdown isn't blocked waiting for a power transition
        if (R_FAILED(eventWait(&g_pscModule.event, 1000000000ULL))) continue;

        PscPmState state;
        u32 flags = 0;
        if (R_FAILED(pscPmModuleGetRequest(&g_pscModule, &state, &flags))) continue;

        if (state == PscPmState_ReadySleep) {
            // Let the main thread flush a final heartbeat while wifi is still
            // up, wait briefly, then ack — never stall the sleep for long.
            g_sleepPending = true;
            ueventSignal(&g_pscWakeMain);
            waitSingle(waiterForUEvent(&g_sleepPrepDone), 4000000000ULL);  // up to 4s
        } else if (state == PscPmState_Awake) {
            g_wokeFromSleep = true;
            ueventSignal(&g_pscWakeMain);
        }

        pscPmModuleAcknowledge(&g_pscModule, state);
    }
}

int64_t g_timeOffset = 0;

u64 getRawNowSec() {
    u64 rawLocal = 0;
    if (R_FAILED(timeGetCurrentTime(TimeType_Default, &rawLocal)) || rawLocal == 0) {
        rawLocal = (u64)time(NULL);
    }
    return rawLocal;
}

u64 getCorrectedNowSec() {
    return (u64)((int64_t)getRawNowSec() + g_timeOffset);
}

// Both sides of the measured offset are whole seconds — the HTTP `Date` header
// carries no finer resolution, and neither does the console clock — and they are
// sampled a moment apart. Two clocks in perfect agreement therefore still
// measure an offset that flickers between two adjacent integers, decided by
// nothing but where each one happens to sit inside its own second.
//
// Adopting that flicker was enough to store a play session twice. The session's
// corrected end moved one second past the server's watermark, the journal scan
// below counted it as unsent, and it arrived again carrying the shifted
// correction — a second row for one launch, an hour after the first.
//
// Drift is not lost by ignoring a step this small: the comparison is against the
// adopted value rather than the previous measurement, so a clock genuinely
// running away keeps widening the delta until it crosses and is taken in one
// step. That bounds the error at the threshold, and a second on a session
// boundary is worth nothing beside a duplicated session.
static const int64_t CLOCK_OFFSET_HYSTERESIS_SEC = 1;

void updateTimeOffset(int64_t newOffset) {
    int64_t delta = newOffset - g_timeOffset;
    if (delta == 0) return;
    if (llabs(delta) <= CLOCK_OFFSET_HYSTERESIS_SEC) return;

    g_timeOffset = newOffset;
    writeToLog("[Time] Clock offset against the server is now %llds (delta %llds)", (long long)g_timeOffset,
               (long long)delta);
}

// The other two clocks, anchored to the server the way g_timeOffset anchors
// the user clock, with the same one-second hysteresis for the same reason.
//
// Measured on a console (2026-11-26): the user clock moved to 2052 and back
// left the network clock and the steady clock alone, the steady clock counts
// through sleep (an 11-day sleep moved it exactly as far as the network
// clock), and the journal's `timestamp_steady` sits a constant 12 s from what
// timeGetStandardSteadyClockTimePoint reports — a different zero, not drift.
static bool g_anchorsKnown = false;
static int64_t g_networkOffset = 0;      // server minus network clock
static int64_t g_steadyOffset = 0;       // server minus steady clock
static int64_t g_networkMinusSteady = 0; // network minus steady clock, now

u64 getSteadyNowSec() {
    TimeSteadyClockTimePoint point = {};
    if (R_FAILED(timeGetStandardSteadyClockTimePoint(&point)) || point.time_point <= 0) return 0;
    return (u64)point.time_point;
}

static void adopt(int64_t* current, int64_t measured) {
    if (!g_anchorsKnown || llabs(measured - *current) > CLOCK_OFFSET_HYSTERESIS_SEC) *current = measured;
}

void updateClockAnchors(int64_t serverUtc) {
    u64 network = 0;
    const u64 steady = getSteadyNowSec();
    if (R_FAILED(timeGetCurrentTime(TimeType_NetworkSystemClock, &network)) || network == 0 || steady == 0) return;

    adopt(&g_networkOffset, serverUtc - (int64_t)network);
    adopt(&g_steadyOffset, serverUtc - (int64_t)steady);
    adopt(&g_networkMinusSteady, (int64_t)network - (int64_t)steady);
    g_anchorsKnown = true;
}

// The day the Switch went on sale: nothing a journal holds is older, so a clock
// reading earlier than this one is a reset clock, not a time.
static const s64 SWITCH_RELEASE_EPOCH = 1488499200;  // 2017-03-03T00:00:00Z

// What brings the journal's steady time onto the steady clock's scale
// (measureJournalSteadySkew), as the newest entry shows it.
static bool g_journalSteadySkewKnown = false;
static int64_t g_journalSteadySkew = 0;

static ClockAnchors currentAnchors() {
    ClockAnchors anchors;
    anchors.known = g_anchorsKnown;
    anchors.userOffset = g_timeOffset;
    anchors.networkOffset = g_networkOffset;
    anchors.steadyOffset = g_steadyOffset;
    anchors.networkMinusSteady = g_networkMinusSteady;
    return anchors;
}

s64 journalRealTime(u64 user, u64 network, u64 steady, u64 steadyNow, bool currentSteady) {
    // Written before the steady clock last restarted — a flat battery resets it
    // and the date with it — so its steady timestamp counts from another zero
    // and today's anchors say nothing about it. Placed by today's, it put a
    // 2023 launch in the last weeks (2026-12-01). The network clock is synced
    // time; on a console whose journal spanned eight such restarts it never
    // sat more than a day from the user clock, and where it is missing the
    // user clock is what is left.
    if (!currentSteady) {
        const s64 latest = (s64)getCorrectedNowSec() + 3600;
        if ((s64)network >= SWITCH_RELEASE_EPOCH && (s64)network <= latest) return (s64)network;
        if ((s64)user >= SWITCH_RELEASE_EPOCH && (s64)user <= latest) return (s64)user;
        return 0;
    }

    return placeCurrentRunEntry(currentAnchors(), g_journalSteadySkew, user, network, steady, steadyNow);
}

SkewReading measureJournalSteadyClock(u64 user, u64 network, u64 steady) {
    int64_t skew = 0;
    const SkewReading reading = measureJournalSteadySkew(currentAnchors(), user, network, steady, &skew);
    if (reading != SkewReading::Known) return reading;
    g_journalSteadySkewKnown = true;
    if (llabs(skew - g_journalSteadySkew) <= CLOCK_CONSISTENCY_SEC) return reading;
    g_journalSteadySkew = skew;
    writeToLog("[Journal] The journal's steady clock is %llds off the system's; entries are placed with it.",
               (long long)-skew);
    return reading;
}

bool journalSteadySkew(int64_t* skew) {
    *skew = g_journalSteadySkew;
    return g_journalSteadySkewKnown;
}

u64 parseIso8601(const char* text) {
    int year = 0, month = 0, day = 0, hour = 0, minute = 0, second = 0;
    if (text == NULL || sscanf(text, "%4d-%2d-%2dT%2d:%2d:%2d", &year, &month, &day, &hour, &minute, &second) != 6) {
        return 0;
    }
    if (year < 1970 || month < 1 || month > 12 || day < 1 || day > 31) return 0;
    // Days from civil, Howard Hinnant's formula: no timegm in newlib.
    const int y = year - (month <= 2 ? 1 : 0);
    const int era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = (unsigned)(y - era * 400);
    const unsigned doy = (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    const s64 days = (s64)era * 146097 + (s64)doe - 719468;
    return (u64)(days * 86400 + hour * 3600 + minute * 60 + second);
}

void formatIso8601(u64 epochSec, char* out, size_t outSize) {
    time_t t = (time_t)epochSec;
    struct tm utc;

    if (gmtime_r(&t, &utc) == NULL) {
        snprintf(out, outSize, "1970-01-01T00:00:00Z");
        return;
    }

    snprintf(out, outSize, "%04d-%02d-%02dT%02d:%02d:%02dZ", utc.tm_year + 1900, utc.tm_mon + 1, utc.tm_mday,
             utc.tm_hour, utc.tm_min, utc.tm_sec);
}
