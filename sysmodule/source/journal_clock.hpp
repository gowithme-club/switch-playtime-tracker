#pragma once

#include <stdint.h>
#include <stdlib.h>

// Placing a journal entry in time, kept free of Horizon services so the host
// tests can check it (tests/).
//
// Steady time is signed: on some consoles the steady clock is below zero for
// months.

// How far two readings of one moment may sit apart and still count as the
// same clock: the scales' different zeros on the console where they agree
// (12 s measured) and a quantized second either side.
static const int64_t CLOCK_CONSISTENCY_SEC = 120;

// A gap this large between an entry's steady time and its other clocks is the
// journal's own zero, never a clock the network has corrected.
static const int64_t SKEW_CERTAIN_SEC = 24 * 60 * 60;

// The day the Switch went on sale: nothing a journal holds is older, so a clock
// reading earlier than this one is a reset clock, not a time.
static const int64_t SWITCH_RELEASE_EPOCH = 1488499200;  // 2017-03-03T00:00:00Z

// The console's clocks against the server, from one `Date` header
// (updateClockAnchors, updateTimeOffset).
struct ClockAnchors {
    bool known = false;              // the steady clock was read beside a server time
    bool networkKnown = false;       // and the network clock, which a console that never synced has not
    int64_t userOffset = 0;          // server minus user clock
    int64_t networkOffset = 0;       // server minus network clock
    int64_t steadyOffset = 0;        // server minus steady clock
    int64_t networkMinusSteady = 0;  // network minus steady clock, now
};

inline bool sameMoment(int64_t left, int64_t right) {
    return llabs(left - right) <= CLOCK_CONSISTENCY_SEC;
}

// What brings the journal's steady time onto the steady clock's scale, once an
// entry has shown it.
struct JournalSkew {
    bool known = false;
    int64_t seconds = 0;
};

enum class SkewReading {
    Nothing,  // the entry has no clocks to compare
    Unclear,  // far apart, and its own clocks disagree: one was moved since
    Known,
};

// The journal's `timestamp_steady` does not always count from the zero the
// steady clock reports. On some consoles the two sit 12 s apart, on others the
// journal's runs days or months behind, by the same amount for every entry.
// Read on the clock's scale, such a gap fails the check on the network time and
// puts every entry that far in the past.
//
// The newest entry measures the gap. Network and steady time that agree show
// there is none. Otherwise the entry's network and user times have to agree:
// then neither clock was moved since, and the steady time it should have is
// known. A console without a network clock can only show that there is no gap:
// one that seems to be there may as well be a user clock set since.
inline SkewReading measureJournalSteadySkew(const ClockAnchors& anchors, uint64_t user, uint64_t network,
                                            int64_t steady, int64_t* skew) {
    if (!anchors.known || steady == 0 || (user == 0 && network == 0)) return SkewReading::Nothing;
    const int64_t bySteady = steady + anchors.steadyOffset;
    const int64_t byUser = (int64_t)user + anchors.userOffset;
    if (!anchors.networkKnown) {
        if (user == 0 || !sameMoment(byUser, bySteady)) return SkewReading::Nothing;
        *skew = 0;
        return SkewReading::Known;
    }
    const int64_t byClock = network != 0 ? (int64_t)network + anchors.networkOffset : byUser;
    if (sameMoment(byClock, bySteady)) {
        *skew = 0;
        return SkewReading::Known;
    }
    if (network != 0 && user != 0 && sameMoment(byClock, byUser)) {
        *skew = byClock - bySteady;
        return SkewReading::Known;
    }
    return llabs(byClock - bySteady) > SKEW_CERTAIN_SEC ? SkewReading::Unclear : SkewReading::Nothing;
}

// Real time of an entry of the current steady run: its network time when the
// network clock has not been adjusted since (checked against the steady time),
// else its steady time, else its user time with today's offset; 0 when nothing
// places it.
inline int64_t placeCurrentRunEntry(const ClockAnchors& anchors, const JournalSkew& skew, uint64_t user,
                                    uint64_t network, int64_t steady, int64_t steadyNow) {
    const int64_t byUser = user != 0 ? (int64_t)user + anchors.userOffset : 0;
    // Without a network clock the steady one places an entry only once it has
    // been seen to agree with the journal's.
    if (!anchors.known || steady == 0 || (!anchors.networkKnown && !skew.known)) return byUser;

    const int64_t onClock = steady + skew.seconds;
    if (anchors.networkKnown && network != 0) {
        const int64_t byNetwork = (int64_t)network + anchors.networkOffset;
        if (sameMoment((int64_t)network, onClock + anchors.networkMinusSteady)) return byNetwork;
        // The journal's zero can move between two entries: one stretch runs
        // a year behind, a later one a few days, and `skew` is the later
        // one's. An entry whose own two clocks agree, far from
        // its steady time and not ahead of today, is from the other stretch.
        if (user != 0 && steadyNow != 0 && sameMoment(byNetwork, byUser) &&
            llabs(byNetwork - onClock - anchors.steadyOffset) > SKEW_CERTAIN_SEC &&
            byNetwork <= steadyNow + anchors.steadyOffset + CLOCK_CONSISTENCY_SEC) {
            return byNetwork;
        }
    }
    // A steady time past today's belongs to a steady clock that has since
    // been reset (a flat clock battery); it measures nothing now.
    if (steadyNow != 0 && onClock <= steadyNow + CLOCK_CONSISTENCY_SEC) return onClock + anchors.steadyOffset;
    return byUser;
}

// Real time of any entry; 0 when nothing places it. `latest` is the latest a
// session can have ended.
//
// An entry written before the steady clock last restarted (`currentRun` false:
// a flat battery resets it, and the date with it) counts from another zero, so
// today's anchors say nothing about it. Its own clocks place it, the network
// one first: that is synced time, and on a console whose journal spanned eight
// such restarts it never sat more than a day from the user clock.
//
// The same goes for one that today's anchors put where no session can be.
// Linux or Android started on the console writes the real date into the clock
// the steady one is read from: it jumps 26 years ahead, the other two clocks
// with it, and everything played before lands that far back.
inline int64_t placeJournalEntry(const ClockAnchors& anchors, const JournalSkew& skew, uint64_t user,
                                 uint64_t network, int64_t steady, int64_t steadyNow, bool currentRun,
                                 int64_t latest) {
    const int64_t anchored =
        currentRun ? placeCurrentRunEntry(anchors, skew, user, network, steady, steadyNow) : 0;
    const int64_t places[] = {anchored, (int64_t)network, (int64_t)user};
    for (const int64_t place : places) {
        if (place >= SWITCH_RELEASE_EPOCH && place <= latest) return place;
    }
    return 0;
}
