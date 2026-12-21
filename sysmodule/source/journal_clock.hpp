#pragma once

#include <stdint.h>
#include <stdlib.h>

// Placing a journal entry written since the steady clock last restarted, kept
// free of Horizon services so the host tests can check it (tests/).

// How far two readings of one moment may sit apart and still count as the
// same clock: the scales' different zeros on the console where they agree
// (12 s measured) and a quantized second either side.
static const int64_t CLOCK_CONSISTENCY_SEC = 120;

// A gap this large between an entry's steady time and its other clocks is the
// journal's own zero, never a clock the network has corrected.
static const int64_t SKEW_CERTAIN_SEC = 24 * 60 * 60;

// The console's clocks against the server, from one `Date` header
// (updateClockAnchors, updateTimeOffset).
struct ClockAnchors {
    bool known = false;
    int64_t userOffset = 0;          // server minus user clock
    int64_t networkOffset = 0;       // server minus network clock
    int64_t steadyOffset = 0;        // server minus steady clock
    int64_t networkMinusSteady = 0;  // network minus steady clock, now
};

inline bool sameMoment(int64_t left, int64_t right) {
    return llabs(left - right) <= CLOCK_CONSISTENCY_SEC;
}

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
// known.
inline SkewReading measureJournalSteadySkew(const ClockAnchors& anchors, uint64_t user, uint64_t network,
                                            uint64_t steady, int64_t* skew) {
    if (!anchors.known || steady == 0 || (user == 0 && network == 0)) return SkewReading::Nothing;
    const int64_t bySteady = (int64_t)steady + anchors.steadyOffset;
    const int64_t byUser = (int64_t)user + anchors.userOffset;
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
// places it. `skew` brings the journal's steady time onto the clock's scale.
inline int64_t placeCurrentRunEntry(const ClockAnchors& anchors, int64_t skew, uint64_t user, uint64_t network,
                                    uint64_t steady, uint64_t steadyNow) {
    const int64_t byUser = user != 0 ? (int64_t)user + anchors.userOffset : 0;
    if (anchors.known && steady != 0) {
        const int64_t onClock = (int64_t)steady + skew;
        if (network != 0) {
            const int64_t byNetwork = (int64_t)network + anchors.networkOffset;
            if (sameMoment((int64_t)network, onClock + anchors.networkMinusSteady)) return byNetwork;
            // The journal's zero can move between two entries: one stretch runs
            // a year behind, a later one a few days, and `skew` is the later
            // one's. An entry whose own two clocks agree, far from
            // its steady time and not ahead of today, is from the other stretch.
            if (user != 0 && steadyNow != 0 && sameMoment(byNetwork, byUser) &&
                llabs(byNetwork - onClock - anchors.steadyOffset) > SKEW_CERTAIN_SEC &&
                byNetwork <= (int64_t)steadyNow + anchors.steadyOffset + CLOCK_CONSISTENCY_SEC) {
                return byNetwork;
            }
        }
        // A steady time past today's belongs to a steady clock that has since
        // been reset (a flat clock battery); it measures nothing now.
        if (steadyNow != 0 && onClock <= (int64_t)steadyNow + CLOCK_CONSISTENCY_SEC) {
            return onClock + anchors.steadyOffset;
        }
    }
    return byUser;
}
