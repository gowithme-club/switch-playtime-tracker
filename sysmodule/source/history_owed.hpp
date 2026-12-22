#pragma once

#include <stdint.h>
#include <stdio.h>

// The moment, unix seconds, from which the history is still owed though the
// server has newer sessions: where the oldest one set aside begins
// (backfill.hpp). The server's watermark is past it by then, so it is kept on
// the card, and whoever sends next, this program after a restart or the other
// one, begins no later than there. Kept free of Horizon services so the host
// tests can check it (tests/).
class HistoryOwed {
public:
    explicit HistoryOwed(const char* path) : path_(path) {}

    /// Where an upload begins when the server has everything up to `mark`: a
    /// little before the moment kept, for the two programs measure the clocks
    /// each for itself and place one session some seconds apart.
    int64_t beginning(int64_t mark) {
        long long kept = -1;
        FILE* file = fopen(path_, "r");
        if (file != NULL) {
            char line[32] = "";
            if (fgets(line, sizeof(line), file) == NULL || sscanf(line, "%lld", &kept) != 1) kept = -1;
            fclose(file);
        }
        kept_ = kept;
        if (kept_ < 0) return mark;
        const int64_t owed = kept_ > kBetweenClocks ? kept_ - kBetweenClocks : 0;
        return owed < mark ? owed : mark;
    }

    /// Called before every offer, for the session after one set aside may go
    /// with it. `aside` is where the oldest one set aside begins, -1 for none,
    /// `position` how far the history has been offered.
    void update(int64_t aside, int64_t position, int64_t mark) {
        // Short of the server's mark only the card says that there is more.
        const int64_t owed = aside >= 0 ? aside : position < mark ? kept_ : -1;
        if (owed == kept_) return;
        if (owed < 0) {
            remove(path_);
        } else {
            // In place and always as long: a console that goes off meanwhile
            // leaves the old moment or the new one, never none.
            FILE* file = fopen(path_, "r+");
            if (file == NULL) file = fopen(path_, "w");
            if (file == NULL) return;
            fprintf(file, "%020lld\n", (long long)owed);
            fclose(file);
        }
        kept_ = owed;
    }

private:
    static constexpr int64_t kBetweenClocks = 60;

    const char* path_;
    int64_t kept_ = -1;
};
