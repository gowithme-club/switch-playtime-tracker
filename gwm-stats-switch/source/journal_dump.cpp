#include "journal_dump.hpp"

#include <stdio.h>
#include <string.h>
#include <switch.h>
#include <unistd.h>

#include "logging.hpp"
#include "paths.hpp"
#include "utilities.hpp"

static const char* DUMP_MARKER_PATH = GWM_CONFIG_DIR "/dump-journal.txt";
static const char* DUMP_PATH = GWM_CONFIG_DIR "/journal.tsv";

#define DUMP_READ_WINDOW 32

static u64 swappedId(const u32 halves[2]) {
    return ((u64)halves[0] << 32) | (u64)halves[1];
}

static void writeEntry(FILE* file, s32 index, const PdmPlayEvent& event) {
    fprintf(file, "%d\t%u\t", index, (unsigned)event.play_event_type);
    switch (event.play_event_type) {
        case PdmPlayEventType_Applet:
            fprintf(file, "applet\t%016llX\t%u\t%u\t%u", (unsigned long long)swappedId(event.event_data.applet.program_id),
                    (unsigned)event.event_data.applet.applet_id, (unsigned)event.event_data.applet.log_policy,
                    (unsigned)event.event_data.applet.event_type);
            break;
        case PdmPlayEventType_Account:
            fprintf(file, "account\t%08X%08X%08X%08X\t%016llX\t%u\t", event.event_data.account.uid[0],
                    event.event_data.account.uid[1], event.event_data.account.uid[2], event.event_data.account.uid[3],
                    (unsigned long long)swappedId(event.event_data.account.application_id),
                    (unsigned)event.event_data.account.type);
            break;
        case PdmPlayEventType_PowerStateChange:
            fprintf(file, "power\t%u\t\t\t", (unsigned)event.event_data.power_state_change.value);
            break;
        case PdmPlayEventType_OperationModeChange:
            fprintf(file, "mode\t%u\t\t\t", (unsigned)event.event_data.operation_mode_change.value);
            break;
        default:
            fprintf(file, "other\t\t\t\t");
            break;
    }
    fprintf(file, "\t%llu\t%llu\t%llu\n", (unsigned long long)event.timestamp_user,
            (unsigned long long)event.timestamp_network, (unsigned long long)event.timestamp_steady);
}

void dumpJournalIfAsked() {
    if (access(DUMP_MARKER_PATH, F_OK) != 0) return;
    remove(DUMP_MARKER_PATH);

    if (!openUserServices()) {
        writeToLog("[Dump] Could not open acc/pdm services; no journal dump.");
        return;
    }

    s32 total = 0, start = 0, end = 0;
    Result rc = pdmqryGetAvailablePlayEventRange(&total, &start, &end);
    FILE* file = R_SUCCEEDED(rc) ? fopen(DUMP_PATH, "w") : NULL;
    if (file == NULL) {
        closeUserServices();
        writeToLog("[Dump] No journal dump: range 0x%08X, file %s.", rc, R_SUCCEEDED(rc) ? "not opened" : "-");
        return;
    }

    fprintf(file, "# total %d start %d end %d steadyNow %llu\n", total, start, end,
            (unsigned long long)getSteadyNowSec());
    fprintf(file, "index\ttype\tkind\tid\tapplet_or_uid_app\tpolicy_or_type\tevent\tuser\tnetwork\tsteady\n");

    PdmPlayEvent events[DUMP_READ_WINDOW];
    s32 written = 0;
    for (s32 offset = 0; offset < total;) {
        s32 count = 0;
        memset(events, 0, sizeof(events));
        rc = pdmqryQueryPlayEvent(offset, events, DUMP_READ_WINDOW, &count);
        if (R_FAILED(rc) || count <= 0) break;
        for (s32 i = 0; i < count; i++) writeEntry(file, offset + i, events[i]);
        written += count;
        offset += count;
    }

    fclose(file);
    closeUserServices();
    writeToLog("[Dump] Wrote %d of %d journal entries to journal.tsv (last read 0x%08X).", written, total, rc);
}
