#include "takeover.hpp"

#include <stdio.h>
#include <string.h>

#include "card_lines.hpp"
#include "logging.hpp"
#include "paths.hpp"
#include "utilities.hpp"

// Atmosphère's extension to pm:dmnt, command 65000 (pm_debug_monitor_service.hpp):
// a handle to the process, where it was loaded from, and cfg::OverrideStatus,
// whose flags carry bit 0 when the loader put the homebrew loader in place of
// the program. libnx does not wrap it. Any other firmware answers with an
// error, and the title then counts as before.
struct AmsOverrideStatus {
    u64 keys_held;
    u64 flags;
};

static const u64 AMS_OVERRIDE_HBL = 1;

static Result amsGetProcessInfo(u64 pid, AmsOverrideStatus* status) {
    struct {
        NcmProgramLocation location;
        AmsOverrideStatus status;
    } out = {};
    Handle process = INVALID_HANDLE;

    const Result rc = serviceDispatchInOut(pmdmntGetServiceSession(), 65000, pid, out,
                                           .out_handle_attrs = {SfOutHandleAttr_HipcCopy},
                                           .out_handles = &process, );
    if (process != INVALID_HANDLE) svcCloseHandle(process);
    if (R_SUCCEEDED(rc)) *status = out.status;
    return rc;
}

// The launches found to be the homebrew menu, kept on the card and read through
// whenever the journal asks (card_lines.hpp): the journal is read long after
// the fact — weeks later, when the console was offline — and the module may
// have restarted in between.
static const char* TAKEOVERS_PATH = CONFIG_DIR "/takeovers.txt";
static const size_t MAX_MARKS = 1024;

// Seconds of slack around each bound: the journal and the loop read the same
// user clock, but each rounds to its own second.
static const u64 MARK_SLACK_SEC = 2;

static void addMark(u64 titleId, u64 sinceRaw, u64 seenRaw) {
    char line[96];
    snprintf(line, sizeof(line), "%016llX %llu %llu", (unsigned long long)titleId, (unsigned long long)sinceRaw,
             (unsigned long long)seenRaw);
    if (!appendCardLine(TAKEOVERS_PATH, line, MAX_MARKS)) {
        writeToLog("[Takeover] Could not write %s; the journal may still count this launch.", TAKEOVERS_PATH);
    }
}

// The launches already said to be left out, so that a scan repeated every
// heartbeat says each once. The newest few: past them a line repeats, no more.
static u64 g_reported[16];
static size_t g_reportedNext = 0;

static bool firstReport(u64 seenRaw) {
    for (u64 reported : g_reported) {
        if (reported == seenRaw) return false;
    }
    g_reported[g_reportedNext] = seenRaw;
    g_reportedNext = (g_reportedNext + 1) % (sizeof(g_reported) / sizeof(g_reported[0]));
    return true;
}

// Asked once per process: a process cannot change what it was loaded as.
static u64 g_verdictPid = 0;
static bool g_verdictKnown = false;
static bool g_verdict = false;
static bool g_unansweredReported = false;

bool isHomebrewTakeover(u64 pid, u64 titleId, u64 sincePollRaw) {
    if (g_verdictKnown && g_verdictPid == pid) return g_verdict;
    g_verdictPid = pid;
    g_verdictKnown = true;
    g_verdict = false;

    AmsOverrideStatus status = {};
    const Result rc = amsGetProcessInfo(pid, &status);
    if (R_FAILED(rc)) {
        if (!g_unansweredReported) {
            g_unansweredReported = true;
            writeToLog("[Takeover] Atmosphère does not say what it loaded (0x%08X); a homebrew menu opened "
                       "over a game counts as that game.", rc);
        }
        return false;
    }
    if ((status.flags & AMS_OVERRIDE_HBL) == 0) return false;

    g_verdict = true;
    addMark(titleId, sincePollRaw, getRawNowSec());
    writeToLog("[Takeover] %016llX is running the homebrew menu; its time is not counted as play.",
               (unsigned long long)titleId);
    return true;
}

bool isTakeoverLaunch(u64 titleId, u64 launchRaw, u64 endRaw) {
    FILE* file = fopen(TAKEOVERS_PATH, "r");
    if (file == NULL) return false;

    const u64 base = titleId & ~0xFFFULL;
    bool found = false;
    u64 foundSeenRaw = 0;
    char line[96];

    while (!found && fgets(line, sizeof(line), file) != NULL) {
        unsigned long long markTitle = 0, sinceRaw = 0, seenRaw = 0;
        if (sscanf(line, "%llx %llu %llu", &markTitle, &sinceRaw, &seenRaw) != 3 || markTitle == 0 || seenRaw == 0) {
            continue;
        }
        if (((u64)markTitle & ~0xFFFULL) != base) continue;

        // The launch came after the previous look and no later than the one
        // that found the homebrew menu. A real session of the same game just
        // before it started earlier, while the previous look still saw it, so
        // it falls outside. With no previous look the launch has no lower
        // bound, and the session must instead have still been open when found.
        const bool afterPreviousLook = sinceRaw != 0 ? launchRaw + MARK_SLACK_SEC >= sinceRaw
                                                     : endRaw + MARK_SLACK_SEC >= seenRaw;
        if (!afterPreviousLook || launchRaw > seenRaw + MARK_SLACK_SEC) continue;

        found = true;
        foundSeenRaw = seenRaw;
    }
    fclose(file);

    if (found && firstReport(foundSeenRaw)) {
        writeToLog("[Journal] Leaving out the launch of %016llX at %llu: the homebrew menu ran in its place.",
                   (unsigned long long)titleId, (unsigned long long)launchRaw);
    }
    return found;
}
