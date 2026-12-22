#include "logging.hpp"

#include <malloc.h>
#include <stdarg.h>
#include <stdio.h>
#include <switch.h>
#include <sys/stat.h>
#include <time.h>

#include "shared_files.hpp"
#include "version.hpp"
#include "paths.hpp"

static const char* LOG_FILE_PATH = LOG_FILE;

void initLog() {
    // The folder arrives with the archive, but a card upgraded from an older
    // build only has the legacy one — and a log that cannot be opened is the
    // one thing this module must not fail silently on.
    mkdir(CONFIG_DIR, 0777);
    // The last run's log stays beside the new one: it holds what happened
    // before this start.
    remove(LOG_PREVIOUS_FILE);
    rename(LOG_FILE_PATH, LOG_PREVIOUS_FILE);
    FILE* f = fopen(LOG_FILE_PATH, "w");
    if (f) {
        fprintf(f, "--- gowithme.club module started ---\n");
        fclose(f);
    }
}

// The module runs for weeks between restarts, and the card is the player's:
// a log this long becomes the previous one and a new one begins, so the two
// together stay within twice this and a report for support carries both whole.
static const long MAX_LOG_BYTES = 2 * 1024 * 1024;

// The log open for one more line, or NULL when the card will not give it.
static FILE* openLog() {
    FILE* f = fopen(LOG_FILE_PATH, "a");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    if (ftell(f) < MAX_LOG_BYTES) return f;
    fclose(f);
    // A log that could not be put aside is not emptied: it goes on growing
    // until it can be, as when the installer is reading the previous one.
    remove(LOG_PREVIOUS_FILE);
    if (rename(LOG_FILE_PATH, LOG_PREVIOUS_FILE) != 0) return fopen(LOG_FILE_PATH, "a");
    f = fopen(LOG_FILE_PATH, "w");
    if (f) fprintf(f, "--- " MODULE_CLIENT ", log continued ---\n");
    return f;
}

void writeTrace(const char* stage) {
    FILE* f = openLog();
    if (!f) return;

    const u64 ms = armTicksToNs(armGetSystemTick()) / 1000000ULL;
    fprintf(f, "[+%llu.%03llu] %s\n", (unsigned long long)(ms / 1000), (unsigned long long)(ms % 1000), stage);
    fclose(f);
}

static unsigned g_heapPeak = 0;

unsigned heapUsedPeak() { return g_heapPeak; }

void logHeapUsage(const char* where) {
    // uordblks/fordblks are what newlib has actually handed out and what is
    // still on its free lists. The gap between fordblks and the largest single
    // allocation that succeeds is fragmentation, which is why both the total and
    // the block count are worth printing.
    const struct mallinfo info = mallinfo();
    if ((unsigned)info.uordblks > g_heapPeak) g_heapPeak = (unsigned)info.uordblks;
    writeToLog("[Heap] %s: %u KB in use, %u KB free across %u blocks.", where,
               (unsigned)(info.uordblks / 1024), (unsigned)(info.fordblks / 1024),
               (unsigned)info.ordblks);
}

void writeToLog(const char* format, ...) {
    FILE* f = openLog();
    if (!f) return;

    u64 timestamp;
    if (R_FAILED(timeGetCurrentTime(TimeType_Default, &timestamp))) {
        timestamp = time(NULL);
    }

    TimeLocationName location;
    timeGetDeviceLocationName(&location);
    static TimeZoneRule rule;  // 16KB, keep it off the tiny sysmodule stack
    timeLoadTimeZoneRule(&location, &rule);
    TimeCalendarTime t;
    timeToCalendarTime(&rule, timestamp, &t, nullptr);

    fprintf(f, "[%02d:%02d:%02d] ", t.hour, t.minute, t.second);

    va_list args;
    va_start(args, format);
    vfprintf(f, format, args);
    va_end(args);

    fprintf(f, "\n");
    fclose(f);
}
