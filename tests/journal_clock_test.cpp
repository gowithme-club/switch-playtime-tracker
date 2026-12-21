// Placing journal entries of the current steady run when the journal's steady
// time counts from another zero than the steady clock.

#include <assert.h>
#include <stdio.h>

#include "journal_clock.hpp"

static const int64_t NOW = 1797789982;      // 2026-12-20T18:06:22Z on the server
static const int64_t STEADY_NOW = 30000000; // the steady clock now
static const int64_t NETWORK_LAG = 5;       // the network clock runs 5 s slow

static ClockAnchors anchors() {
    ClockAnchors a;
    a.known = true;
    a.userOffset = 0;
    a.networkOffset = NETWORK_LAG;
    a.steadyOffset = NOW - STEADY_NOW;
    a.networkMinusSteady = (NOW - NETWORK_LAG) - STEADY_NOW;
    return a;
}

// An entry written `ago` seconds before now on a console whose journal's steady
// time sits `gap` seconds from the steady clock's.
struct Entry {
    uint64_t user, network, steady;
};
static Entry entry(int64_t ago, int64_t gap) {
    return {(uint64_t)(NOW - ago), (uint64_t)(NOW - ago - NETWORK_LAG), (uint64_t)(STEADY_NOW - ago + gap)};
}

int main() {
    const ClockAnchors a = anchors();
    const int64_t DAYS_BEHIND = -294 * 86400 - 10368;

    // Unmeasured, a journal 294 days behind puts an hour-old entry 294 days back.
    const Entry old = entry(3600, DAYS_BEHIND);
    assert(placeCurrentRunEntry(a, 0, old.user, old.network, old.steady, STEADY_NOW) == NOW - 3600 + DAYS_BEHIND);

    // The newest entry measures the gap, and then the entry lands where it was played.
    int64_t skew = 0;
    const Entry newest = entry(60, DAYS_BEHIND);
    assert(measureJournalSteadySkew(a, newest.user, newest.network, newest.steady, &skew));
    assert(skew == -DAYS_BEHIND);
    assert(placeCurrentRunEntry(a, skew, old.user, old.network, old.steady, STEADY_NOW) == NOW - 3600);

    // An entry without a network time is placed by its steady time, as measured.
    assert(placeCurrentRunEntry(a, skew, old.user, 0, old.steady, STEADY_NOW) == NOW - 3600);

    // An entry the network clock was adjusted after is placed by its steady time.
    assert(placeCurrentRunEntry(a, skew, old.user, old.network - 600, old.steady, STEADY_NOW) == NOW - 3600);

    // Played with the user clock moved a year ahead: still its real time.
    assert(placeCurrentRunEntry(a, skew, old.user + 365 * 86400, old.network, old.steady, STEADY_NOW) == NOW - 3600);

    // Twelve seconds apart, as on most consoles, is no gap: nothing changes.
    const Entry close = entry(60, 12);
    assert(measureJournalSteadySkew(a, close.user, close.network, close.steady, &skew) && skew == 0);
    const Entry closeOld = entry(3600, 12);
    assert(placeCurrentRunEntry(a, 0, closeOld.user, closeOld.network, closeOld.steady, STEADY_NOW) == NOW - 3600);

    // The newest entry written with the user clock moved measures nothing.
    const Entry moved = {newest.user + 86400, newest.network, newest.steady};
    assert(!measureJournalSteadySkew(a, moved.user, moved.network, moved.steady, &skew));

    // Without anchors from the server nothing is measured.
    ClockAnchors unknown;
    assert(!measureJournalSteadySkew(unknown, newest.user, newest.network, newest.steady, &skew));

    printf("journal_clock_test: ok\n");
    return 0;
}
