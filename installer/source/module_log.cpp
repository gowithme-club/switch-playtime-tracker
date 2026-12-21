// Where the module's own sources, built into the installer for the history
// upload, write their log: a file beside the module's, which the module holds
// for itself.

#include <stdarg.h>
#include <stdio.h>
#include <switch.h>

#include "logging.hpp"
#include "shared_files.hpp"

void writeToLog(const char* format, ...) {
    FILE* file = fopen(INSTALLER_LOG_FILE, "a");
    if (file == NULL) return;
    const u64 ms = armTicksToNs(armGetSystemTick()) / 1000000ULL;
    fprintf(file, "[+%llu.%03llu] ", (unsigned long long)(ms / 1000), (unsigned long long)(ms % 1000));
    va_list args;
    va_start(args, format);
    vfprintf(file, format, args);
    va_end(args);
    fputc('\n', file);
    fclose(file);
}

void writeTrace(const char*) {}

void logHeapUsage(const char*) {}
