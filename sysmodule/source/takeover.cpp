#include "takeover.hpp"

#include <stdio.h>
#include <string.h>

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

// The launches found to be the homebrew menu, kept on the card: the journal is
// read long after the fact — days later, when the console was offline — and the
// module may have restarted in between. The newest few are enough, because a
// launch stops mattering once the server's watermark has passed it.
static const char* TAKEOVERS_PATH = CONFIG_DIR "/takeovers.txt";
static const size_t MAX_MARKS = 32;

// Seconds of slack around each bound: the journal and the loop read the same
// user clock, but each rounds to its own second.
static const u64 MARK_SLACK_SEC = 2;

struct TakeoverMark {
    u64 titleId;
    u64 sinceRaw;  // the previous look at the running application; 0 when there was none
    u64 seenRaw;   // when the homebrew menu was found running
    bool reported;
};

static TakeoverMark g_marks[MAX_MARKS];
static size_t g_markCount = 0;
static bool g_marksLoaded = false;

static void loadMarks() {
    if (g_marksLoaded) return;
    g_marksLoaded = true;

    FILE* file = fopen(TAKEOVERS_PATH, "r");
    if (file == NULL) return;

    char line[96];
    while (g_markCount < MAX_MARKS && fgets(line, sizeof(line), file) != NULL) {
        unsigned long long titleId = 0, sinceRaw = 0, seenRaw = 0;
        if (sscanf(line, "%llx %llu %llu", &titleId, &sinceRaw, &seenRaw) != 3 || titleId == 0 || seenRaw == 0) {
            continue;
        }
        g_marks[g_markCount++] = {(u64)titleId, (u64)sinceRaw, (u64)seenRaw, false};
    }
    fclose(file);
}

static void addMark(u64 titleId, u64 sinceRaw, u64 seenRaw) {
    loadMarks();
    if (g_markCount == MAX_MARKS) {
        memmove(&g_marks[0], &g_marks[1], (MAX_MARKS - 1) * sizeof(g_marks[0]));
        g_markCount--;
    }
    g_marks[g_markCount++] = {titleId, sinceRaw, seenRaw, false};

    FILE* file = fopen(TAKEOVERS_PATH, "w");
    if (file == NULL) {
        writeToLog("[Takeover] Could not write %s; the journal may still count this launch.", TAKEOVERS_PATH);
        return;
    }
    for (size_t i = 0; i < g_markCount; i++) {
        fprintf(file, "%016llX %llu %llu\n", (unsigned long long)g_marks[i].titleId,
                (unsigned long long)g_marks[i].sinceRaw, (unsigned long long)g_marks[i].seenRaw);
    }
    fclose(file);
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
    loadMarks();
    const u64 base = titleId & ~0xFFFULL;

    for (size_t i = 0; i < g_markCount; i++) {
        TakeoverMark& mark = g_marks[i];
        if ((mark.titleId & ~0xFFFULL) != base) continue;

        // The launch came after the previous look and no later than the one
        // that found the homebrew menu. A real session of the same game just
        // before it started earlier, while the previous look still saw it, so
        // it falls outside. With no previous look the launch has no lower
        // bound, and the session must instead have still been open when found.
        const bool afterPreviousLook = mark.sinceRaw != 0 ? launchRaw + MARK_SLACK_SEC >= mark.sinceRaw
                                                          : endRaw + MARK_SLACK_SEC >= mark.seenRaw;
        if (!afterPreviousLook || launchRaw > mark.seenRaw + MARK_SLACK_SEC) continue;

        if (!mark.reported) {
            mark.reported = true;
            writeToLog("[Journal] Leaving out the launch of %016llX at %llu: the homebrew menu ran in its place.",
                       (unsigned long long)titleId, (unsigned long long)launchRaw);
        }
        return true;
    }
    return false;
}
