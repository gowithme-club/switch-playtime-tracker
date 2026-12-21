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

    const Entry old = entry(3600, DAYS_BEHIND);

    // The newest entry measures the gap, and then the entry lands where it was played.
    int64_t skew = 0;
    const Entry newest = entry(60, DAYS_BEHIND);
    assert(measureJournalSteadySkew(a, newest.user, newest.network, newest.steady, &skew) == SkewReading::Known);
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
    assert(measureJournalSteadySkew(a, close.user, close.network, close.steady, &skew) == SkewReading::Known &&
           skew == 0);
    const Entry closeOld = entry(3600, 12);
    assert(placeCurrentRunEntry(a, 0, closeOld.user, closeOld.network, closeOld.steady, STEADY_NOW) == NOW - 3600);

    // The user clock moved since the newest entry: its network time alone still
    // shows there is no gap, but cannot measure one.
    skew = 1;
    assert(measureJournalSteadySkew(a, close.user + 86400, close.network, close.steady, &skew) == SkewReading::Known &&
           skew == 0);
    assert(measureJournalSteadySkew(a, newest.user + 86400, newest.network, newest.steady, &skew) ==
           SkewReading::Unclear);

    // Nor can an entry without a network time.
    skew = 1;
    assert(measureJournalSteadySkew(a, close.user, 0, close.steady, &skew) == SkewReading::Known && skew == 0);
    assert(measureJournalSteadySkew(a, newest.user, 0, newest.steady, &skew) == SkewReading::Unclear);

    // The network clock corrected by ten minutes since is no gap and no reason
    // to wait.
    assert(measureJournalSteadySkew(a, close.user, close.network - 600, close.steady, &skew) == SkewReading::Nothing);
    assert(measureJournalSteadySkew(a, close.user, close.network, 0, &skew) == SkewReading::Nothing);

    // Without anchors from the server nothing is measured.
    ClockAnchors unknown;
    assert(measureJournalSteadySkew(unknown, newest.user, newest.network, newest.steady, &skew) ==
           SkewReading::Nothing);

    // One journal, two gaps: measured by the newer stretch, 4 days behind, an
    // entry of the older one, 100 days behind, still lands where it was played.
    const int64_t LONG_AGO = 200 * 86400;
    const Entry stretch = entry(LONG_AGO, -100 * 86400);
    assert(placeCurrentRunEntry(a, 4 * 86400, stretch.user, stretch.network, stretch.steady, STEADY_NOW) ==
           NOW - LONG_AGO);

    // Both clocks ten minutes slow and corrected since: the steady time knows.
    const Entry slow = entry(3600, 0);
    assert(placeCurrentRunEntry(a, 0, slow.user - 600, slow.network - 600, slow.steady, STEADY_NOW) == NOW - 3600);

    // Both clocks a year ahead are no time an entry can have.
    const int64_t YEAR = 365 * 86400;
    assert(placeCurrentRunEntry(a, 0, slow.user + YEAR, slow.network + YEAR, slow.steady, STEADY_NOW) == NOW - 3600);

    printf("journal_clock_test: ok\n");
    return 0;
}
