#pragma once

#include <stdint.h>
#include <stdlib.h>

// Placing a journal entry written since the steady clock last restarted, kept
// free of Horizon services so the host tests can check it (tests/).

// How far two readings of one moment may sit apart and still count as the
// same clock: the scales' different zeros on the console where they agree
// (12 s measured) and a quantized second either side.
static const int64_t CLOCK_CONSISTENCY_SEC = 120;

// The console's clocks against the server, from one `Date` header
// (updateClockAnchors, updateTimeOffset).
struct ClockAnchors {
    bool known = false;
    int64_t userOffset = 0;          // server minus user clock
    int64_t networkOffset = 0;       // server minus network clock
    int64_t steadyOffset = 0;        // server minus steady clock
    int64_t networkMinusSteady = 0;  // network minus steady clock, now
};

// The journal's `timestamp_steady` does not always count from the zero the
// steady clock reports. On some consoles the two sit 12 s apart, on others the
// journal's runs days or months behind, by the same amount for every entry.
// Read on the clock's scale, such a gap fails the check on the network time and
// puts every entry that far in the past.
//
// The newest entry measures the gap: when its network and user times agree,
// neither clock was moved since, and the steady time it should have is known.
// Returns false when they disagree; a gap within CLOCK_CONSISTENCY_SEC is none.
inline bool measureJournalSteadySkew(const ClockAnchors& anchors, uint64_t user, uint64_t network, uint64_t steady,
                                     int64_t* skew) {
    if (!anchors.known || user == 0 || network == 0 || steady == 0) return false;
    const int64_t byNetwork = (int64_t)network + anchors.networkOffset;
    const int64_t byUser = (int64_t)user + anchors.userOffset;
    if (llabs(byNetwork - byUser) > CLOCK_CONSISTENCY_SEC) return false;
    const int64_t measured = byNetwork - ((int64_t)steady + anchors.steadyOffset);
    *skew = llabs(measured) <= CLOCK_CONSISTENCY_SEC ? 0 : measured;
    return true;
}

// Real time of an entry of the current steady run: its network time when the
// network clock has not been adjusted since (checked against the steady time),
// else its steady time, else its user time with today's offset; 0 when nothing
// places it. `skew` brings the journal's steady time onto the clock's scale.
inline int64_t placeCurrentRunEntry(const ClockAnchors& anchors, int64_t skew, uint64_t user, uint64_t network,
                                    uint64_t steady, uint64_t steadyNow) {
    if (anchors.known && steady != 0) {
        const int64_t onClock = (int64_t)steady + skew;
        if (network != 0 &&
            llabs((int64_t)network - onClock - anchors.networkMinusSteady) <= CLOCK_CONSISTENCY_SEC) {
            return (int64_t)network + anchors.networkOffset;
        }
        // A steady time past today's belongs to a steady clock that has since
        // been reset (a flat clock battery); it measures nothing now.
        if (steadyNow != 0 && onClock <= (int64_t)steadyNow + CLOCK_CONSISTENCY_SEC) {
            return onClock + anchors.steadyOffset;
        }
    }
    return user != 0 ? (int64_t)user + anchors.userOffset : 0;
}
