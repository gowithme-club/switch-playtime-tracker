#include "card_lines.hpp"

#include <stdio.h>
#include <string.h>

static size_t countLines(const char* path) {
    FILE* file = fopen(path, "r");
    if (file == NULL) return 0;

    size_t count = 0;
    char line[128];
    while (fgets(line, sizeof(line), file) != NULL) {
        if (strchr(line, '\n') != NULL) count++;
    }
    fclose(file);
    return count;
}

// Copies the newer half into a fresh file and puts it in the old one's place.
static void dropOlderHalf(const char* path, size_t count) {
    char fresh[160];
    snprintf(fresh, sizeof(fresh), "%s.new", path);

    FILE* in = fopen(path, "r");
    if (in == NULL) return;
    FILE* out = fopen(fresh, "w");
    if (out == NULL) {
        fclose(in);
        return;
    }

    const size_t skip = count / 2;
    size_t index = 0;
    char line[128];
    while (fgets(line, sizeof(line), in) != NULL) {
        if (index >= skip) fputs(line, out);
        if (strchr(line, '\n') != NULL) index++;
    }
    fclose(in);
    fclose(out);

    remove(path);
    rename(fresh, path);
}

bool appendCardLine(const char* path, const char* line, size_t maxLines) {
    const size_t count = countLines(path);
    if (maxLines > 0 && count >= maxLines) dropOlderHalf(path, count);

    FILE* file = fopen(path, "a");
    if (file == NULL) return false;
    fprintf(file, "%s\n", line);
    fclose(file);
    return true;
}
