// Placing journal entries in time: a journal whose steady time counts from
// another zero than the steady clock, clocks that were moved, reset or never
// synced, and a steady clock below zero.

#include <assert.h>
#include <stdio.h>

#include "journal_clock.hpp"

static const int64_t DAY = 86400;
static const int64_t YEAR = 365 * DAY;
static const int64_t NOW = 1797789982;      // 2026-12-20T18:06:22Z on the server
static const int64_t LATEST = NOW + 3600;
static const int64_t STEADY_NOW = 30000000; // the steady clock now
static const int64_t NETWORK_LAG = 5;       // the network clock runs 5 s slow

static ClockAnchors anchors(int64_t steadyNow = STEADY_NOW) {
    ClockAnchors a;
    a.known = true;
    a.networkKnown = true;
    a.userOffset = 0;
    a.networkOffset = NETWORK_LAG;
    a.steadyOffset = NOW - steadyNow;
    a.networkMinusSteady = (NOW - NETWORK_LAG) - steadyNow;
    return a;
}

// An entry written `ago` seconds before now on a console whose journal's steady
// time sits `gap` seconds from the steady clock's.
struct Entry {
    uint64_t user, network;
    int64_t steady;
};
static Entry entry(int64_t ago, int64_t gap, int64_t steadyNow = STEADY_NOW) {
    return {(uint64_t)(NOW - ago), (uint64_t)(NOW - ago - NETWORK_LAG), steadyNow - ago + gap};
}

static JournalSkew measured(int64_t seconds) {
    JournalSkew skew;
    skew.known = true;
    skew.seconds = seconds;
    return skew;
}

static SkewReading measure(const ClockAnchors& a, const Entry& e, int64_t* skew) {
    return measureJournalSteadySkew(a, e.user, e.network, e.steady, skew);
}

static int64_t place(const ClockAnchors& a, const JournalSkew& skew, const Entry& e, int64_t steadyNow = STEADY_NOW) {
    return placeCurrentRunEntry(a, skew, e.user, e.network, e.steady, steadyNow);
}

static int64_t placeAny(const ClockAnchors& a, const JournalSkew& skew, const Entry& e, bool currentRun,
                        int64_t steadyNow = STEADY_NOW) {
    return placeJournalEntry(a, skew, e.user, e.network, e.steady, steadyNow, currentRun, LATEST);
}

static void testShiftedJournal(int64_t steadyNow) {
    const ClockAnchors a = anchors(steadyNow);
    const int64_t DAYS_BEHIND = -294 * DAY - 10368;
    const Entry old = entry(3600, DAYS_BEHIND, steadyNow);

    // The newest entry measures the gap, and then the entry lands where it was played.
    int64_t skew = 0;
    const Entry newest = entry(60, DAYS_BEHIND, steadyNow);
    assert(measure(a, newest, &skew) == SkewReading::Known && skew == -DAYS_BEHIND);
    const JournalSkew gap = measured(skew);
    assert(place(a, gap, old, steadyNow) == NOW - 3600);

    // An entry without a network time is placed by its steady time, as measured.
    assert(place(a, gap, {old.user, 0, old.steady}, steadyNow) == NOW - 3600);

    // An entry the network clock was adjusted after is placed by its steady time.
    assert(place(a, gap, {old.user, old.network - 600, old.steady}, steadyNow) == NOW - 3600);

    // Played with the user clock moved a year ahead: still its real time.
    assert(place(a, gap, {old.user + YEAR, old.network, old.steady}, steadyNow) == NOW - 3600);

    // Twelve seconds apart, as on most consoles, is no gap: nothing changes.
    const Entry close = entry(60, 12, steadyNow);
    assert(measure(a, close, &skew) == SkewReading::Known && skew == 0);
    assert(place(a, measured(0), entry(3600, 12, steadyNow), steadyNow) == NOW - 3600);

    // The user clock moved since the newest entry: its network time alone still
    // shows there is no gap, but cannot measure one.
    skew = 1;
    assert(measure(a, {close.user + DAY, close.network, close.steady}, &skew) == SkewReading::Known && skew == 0);
    assert(measure(a, {newest.user + DAY, newest.network, newest.steady}, &skew) == SkewReading::Unclear);

    // Nor can an entry without a network time.
    skew = 1;
    assert(measure(a, {close.user, 0, close.steady}, &skew) == SkewReading::Known && skew == 0);
    assert(measure(a, {newest.user, 0, newest.steady}, &skew) == SkewReading::Unclear);

    // The network clock corrected by ten minutes since is no gap and no reason
    // to wait.
    assert(measure(a, {close.user, close.network - 600, close.steady}, &skew) == SkewReading::Nothing);
    assert(measure(a, {close.user, close.network, 0}, &skew) == SkewReading::Nothing);

    // Without anchors from the server nothing is measured.
    assert(measure(ClockAnchors(), newest, &skew) == SkewReading::Nothing);

    // One journal, two gaps: measured by the newer stretch, 4 days behind, an
    // entry of the older one, 100 days behind, still lands where it was played.
    const int64_t LONG_AGO = 200 * DAY;
    assert(place(a, measured(4 * DAY), entry(LONG_AGO, -100 * DAY, steadyNow), steadyNow) == NOW - LONG_AGO);

    // Both clocks ten minutes slow and corrected since: the steady time knows.
    const Entry slow = entry(3600, 0, steadyNow);
    assert(place(a, measured(0), {slow.user - 600, slow.network - 600, slow.steady}, steadyNow) == NOW - 3600);

    // Both clocks a year ahead are no time an entry can have.
    assert(place(a, measured(0), {slow.user + YEAR, slow.network + YEAR, slow.steady}, steadyNow) == NOW - 3600);
}

// The clock the steady one is read from jumped 26 years ahead, the other two
// with it, and the user clock was set right since.
static void testClockJumpedAhead() {
    const int64_t JUMP = 828 * 1000000;
    const int64_t AGO = 40 * DAY;
    const Entry before = {(uint64_t)(NOW - AGO), (uint64_t)(NOW - AGO), STEADY_NOW - AGO};
    const Entry after = {(uint64_t)(NOW - 3600 + JUMP), (uint64_t)(NOW - 3600 + JUMP), STEADY_NOW - 3600 + JUMP};
    const Entry newest = {(uint64_t)(NOW - 60), (uint64_t)(NOW - 60 + JUMP), STEADY_NOW - 60 + JUMP};
    const int64_t steadyNow = STEADY_NOW + JUMP;

    // The network clock is still 26 years ahead.
    ClockAnchors a = anchors(steadyNow);
    a.networkOffset = -JUMP;
    a.networkMinusSteady = (NOW + JUMP) - steadyNow;
    int64_t skew = 1;
    assert(measure(a, newest, &skew) == SkewReading::Known && skew == 0);
    assert(placeAny(a, measured(0), newest, true, steadyNow) == NOW - 60);
    assert(placeAny(a, measured(0), after, true, steadyNow) == NOW - 3600);
    assert(placeAny(a, measured(0), before, true, steadyNow) == NOW - AGO);

    // Or it has synced since.
    a.networkOffset = 0;
    a.networkMinusSteady = NOW - steadyNow;
    assert(placeAny(a, measured(0), after, true, steadyNow) == NOW - 3600);
    assert(placeAny(a, measured(0), before, true, steadyNow) == NOW - AGO);
}

// Nintendo's time servers out of reach since a reset: no network clock.
static void testNoNetworkClock() {
    ClockAnchors a = anchors();
    a.networkKnown = false;
    a.networkOffset = a.networkMinusSteady = 0;

    // First played with the user clock 340 days behind, then set right.
    const Entry early = {(uint64_t)(NOW - 90 * DAY - 340 * DAY), 0, STEADY_NOW - 90 * DAY - 12};
    const Entry newest = {(uint64_t)(NOW - 60), 0, STEADY_NOW - 60 - 12};

    int64_t skew = 1;
    assert(measure(a, newest, &skew) == SkewReading::Known && skew == 0);
    const int64_t placed = placeAny(a, measured(0), early, true);
    assert(placed == NOW - 90 * DAY - 12);

    // The user clock moved since the newest entry: nothing to go by, and
    // nothing to wait for either.
    assert(measure(a, {newest.user + DAY, 0, newest.steady}, &skew) == SkewReading::Nothing);
    // Until the two are seen to agree, the user clock places an entry: the
    // journal's steady time may count from another zero.
    assert(placeAny(a, JournalSkew(), newest, true) == NOW - 60);
    assert(placeAny(a, JournalSkew(), {newest.user, 0, newest.steady - 100 * DAY}, true) == NOW - 60);
}

static void testImpossibleDates() {
    const ClockAnchors a = anchors();
    const JournalSkew skew = measured(0);

    // An older run of the steady clock: its own clocks, the network one first.
    const Entry older = {(uint64_t)(NOW - 300 * DAY + 40), (uint64_t)(NOW - 300 * DAY), 77};
    assert(placeAny(a, skew, older, false) == NOW - 300 * DAY);
    assert(placeAny(a, skew, {older.user, 0, older.steady}, false) == NOW - 300 * DAY + 40);

    // Written with the clocks reset to 2015, or years ahead: the one that can be
    // right places it.
    const uint64_t RESET = 1420070400;
    assert(placeAny(a, skew, {older.user, RESET, older.steady}, false) == NOW - 300 * DAY + 40);
    assert(placeAny(a, skew, {RESET, older.network, older.steady}, false) == NOW - 300 * DAY);
    assert(placeAny(a, skew, {(uint64_t)(NOW + YEAR), older.network, older.steady}, false) == NOW - 300 * DAY);

    // None can: no place.
    assert(placeAny(a, skew, {RESET, 0, older.steady}, false) == 0);
    assert(placeAny(a, skew, {(uint64_t)(NOW + YEAR), RESET, older.steady}, false) == 0);
    assert(placeAny(a, skew, {0, 0, 0}, false) == 0);

    // A user clock moved ahead since: today's offset would put the entry a year
    // back, and before the console existed it is no place at all.
    ClockAnchors ahead = a;
    ahead.userOffset = -20 * YEAR;
    ahead.networkKnown = false;
    assert(placeAny(ahead, JournalSkew(), {(uint64_t)(NOW - DAY), 0, 5}, true) == NOW - DAY);

    // Never later than a session can have ended.
    assert(placeAny(a, skew, {(uint64_t)LATEST, 0, 0}, true) == LATEST);
    assert(placeAny(a, skew, {(uint64_t)LATEST + 1, 0, 0}, true) == 0);
}

int main() {
    testShiftedJournal(STEADY_NOW);
    testShiftedJournal(-5'000'000'000);
    // Zero falls inside the journal.
    testShiftedJournal(1800);
    testClockJumpedAhead();
    testNoNetworkClock();
    testImpossibleDates();
    printf("journal_clock_test: ok\n");
    return 0;
}
