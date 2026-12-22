// The upload of a history: one session the server cannot take does not hold up
// the rest, and a server that is down, or a console that is, costs none.

#include <assert.h>
#include <stdio.h>

#include <algorithm>
#include <functional>
#include <map>
#include <set>
#include <utility>
#include <vector>

#include "backfill.hpp"
#include "history_owed.hpp"

using Fault = Backfill::Fault;
using Next = Backfill::Next;

// A host with a list of `total` sessions, positions being indexes in it, and a
// server that answers each offer with a status: 200 stores the batch.
struct Host {
    int total;
    std::function<int(int from, int count, int clock)> server;
    std::set<int> stored;
    std::set<std::pair<int, int>> taken = {};  // the batches it answered with 200
    int clock = 0;                             // seconds
    int requests = 0;
    int probes = 0;

    void wait(const Backfill& backfill) {
        assert(backfill.waits() >= 1 && backfill.waits() <= 3);
        clock += 3 << (backfill.waits() - 1);
    }

    // Sends until all is offered or nothing goes any more.
    Next run(Backfill* backfill) {
        for (;;) {
            assert(++requests < 100000);
            const int from = (int)backfill->position();
            const int count = std::min((int)backfill->size(), total - from);
            if (count <= 0) {
                const Next end = backfill->ended();
                if (end == Next::Wait) wait(*backfill);
                if (end == Next::Offer || end == Next::Wait) continue;
                return end;
            }
            clock++;
            if (backfill->probing()) {
                assert(taken.count({from, count}));
                probes++;
            }
            const int status = server(from, count, clock);
            if (status == 200) {
                for (int i = from; i < from + count; i++) stored.insert(i);
                taken.insert({from, count});
                backfill->went((size_t)count, from + count);
                continue;
            }
            const Next next = backfill->failed(Backfill::faultOf(status != 0, status), (size_t)count, from + count);
            if (next == Next::Stuck) return next;
            if (next == Next::Wait) wait(*backfill);
        }
    }
};

static std::function<int(int, int, int)> broken(std::set<int> bad, int status) {
    return [bad, status](int from, int count, int) {
        for (int i = from; i < from + count; i++) {
            if (bad.count(i)) return status;
        }
        return 200;
    };
}

static void testAllGoes() {
    Backfill backfill(100, 2);
    Host host{1360, broken({}, 500), {}};
    assert(host.run(&backfill) == Next::Done);
    assert(host.stored.size() == 1360 && host.requests == 15 && backfill.leftOut() == 0);
}

// Broken ones anywhere, the first and one before the last among them.
static void testBrokenSessions() {
    for (const int status : {500, 400, 503, 403}) {
        const std::set<int> bad = {0, 1, 517, 700, 1358};
        Backfill backfill(100, 2);
        Host host{1360, broken(bad, status), {}};
        assert(host.run(&backfill) == Next::Done);
        assert(host.stored.size() == 1360 - bad.size() && backfill.leftOut() == bad.size());
        for (const int i : bad) assert(!host.stored.count(i));
    }
}

// Several in a row, as when the server fails on everything played under a
// moved clock.
static void testBrokenRow() {
    for (int length = 2; length <= 8; length++) {
        std::set<int> bad;
        for (int i = 0; i < length; i++) bad.insert(300 + i);
        Backfill backfill(100, 2);
        Host host{1360, broken(bad, 500), {}};
        assert(host.run(&backfill) == Next::Done);
        assert((int)host.stored.size() == 1360 - length && (int)backfill.leftOut() == length);
    }
    // More than that look like the server's trouble; it goes on once they go.
    std::set<int> bad;
    for (int i = 0; i < 9; i++) bad.insert(300 + i);
    Backfill backfill(100, 2);
    Host host{1360, broken(bad, 500), {}};
    assert(host.run(&backfill) == Next::Stuck);
    assert(backfill.position() == 300 && backfill.leftOut() == 0 && host.stored.size() == 300);
    host.server = broken({}, 500);
    assert(host.run(&backfill) == Next::Done && host.stored.size() == 1360 && backfill.leftOut() == 0);
}

// More than can be set aside at once, with some that go among them.
static void testManyBroken() {
    for (const int status : {500, 400}) {
        std::set<int> bad;
        for (int i = 300; i < 340; i++) {
            if (i % 9 != 0) bad.insert(i);
        }
        Backfill backfill(100, 2);
        Host host{1360, broken(bad, status), {}};
        assert(host.run(&backfill) == Next::Done);
        assert(host.stored.size() == 1360 - bad.size() && backfill.leftOut() == bad.size());
    }
}

// A server that leaves out of a batch what it cannot take, and fails only when
// that is all of it: a game it stumbles over, played for weeks on end.
static void testWholeBatchBroken() {
    for (const int length : {9, 40, 100}) {
        Backfill backfill(100, 2);
        Host host{1360, NULL, {}};
        host.server = [&](int from, int count, int) {
            for (int i = from; i < from + count; i++) {
                if (i < 300 || i >= 300 + length) return 200;
            }
            return 500;
        };
        assert(host.run(&backfill) == Next::Done && (int)host.stored.size() + (int)backfill.leftOut() == 1360);
    }
}

// The newest one broken: nothing after it shows whether it is the session or
// the server, so it stays owed until something does.
static void testNewestBroken() {
    Backfill backfill(8, 4);
    Host host{10, broken({9}, 500), {}};
    assert(host.run(&backfill) == Next::Stuck);
    assert(host.stored.size() == 9 && backfill.position() == 9 && backfill.leftOut() == 0);
    assert(host.run(&backfill) == Next::Stuck);
    host.total = 11;
    assert(host.run(&backfill) == Next::Done);
    assert(host.stored.size() == 10 && backfill.leftOut() == 1);
}

// The server is down for a while, at any point: everything goes once it is back.
static void testServerDown() {
    for (int from = 1; from < 16; from++) {
        for (const int length : {1, 10, 60, 90}) {
            Backfill backfill(100, 2);
            Host host{1360, NULL, {}};
            host.server = [&](int, int, int clock) { return clock >= from && clock < from + length ? 503 : 200; };
            assert(host.run(&backfill) == Next::Done);
            assert(host.stored.size() == 1360 && backfill.leftOut() == 0);
        }
    }
    // For longer, the upload soon stops and begins again where it was.
    Backfill backfill(100, 2);
    Host host{1360, NULL, {}};
    host.server = [&](int, int, int clock) { return clock >= 5 && clock < 1000 ? 503 : 200; };
    assert(host.run(&backfill) == Next::Stuck && backfill.position() == 400 && backfill.leftOut() == 0);
    assert(host.requests <= 30);
    host.clock = 1000;
    assert(host.run(&backfill) == Next::Done && host.stored.size() == 1360 && backfill.leftOut() == 0);
}

static void testFaults() {
    for (const int status : {400, 413, 422}) assert(Backfill::faultOf(true, status) == Fault::Refused);
    for (const int status : {0, 200, 403, 404, 500, 502, 503}) assert(Backfill::faultOf(true, status) == Fault::Batch);
    for (const int status : {401, 429}) assert(Backfill::faultOf(true, status) == Fault::Link);
    assert(Backfill::faultOf(false, 0) == Fault::Link);
}

// Without a connection nothing is halved, set aside or left out.
static void testNoConnection() {
    for (const int status : {0, 401, 429}) {
        Backfill backfill(100, 2);
        for (int i = 0; i < 1000; i++) assert(backfill.failed(Backfill::faultOf(status != 0, status), 100, 100) == Next::Wait);
        assert(backfill.position() == 0 && backfill.size() == 100 && backfill.waits() == 0);
    }
}

// A batch too large as a whole goes in parts, and the parts grow again.
static void testBatchTooLarge() {
    Backfill halved(100, 2);
    assert(halved.failed(Fault::Batch, 100, 100) == Next::Offer && halved.size() == 50 && halved.position() == 0);

    Backfill backfill(8, 4);
    size_t largest = 0;
    Host host{200, NULL, {}};
    host.server = [&](int, int count, int clock) {
        if (clock < 40 && count > 3) return 413;
        largest = std::max(largest, (size_t)count);
        return 200;
    };
    assert(host.run(&backfill) == Next::Done);
    assert(host.stored.size() == 200 && largest == 8 && backfill.leftOut() == 0);
}

// Taken when offered again.
static void testComesBack() {
    Backfill backfill(8, 4);
    int refusals = 0;
    Host host{20, NULL, {}};
    host.server = [&](int from, int count, int) {
        const bool holds = from <= 5 && 5 < from + count;
        return holds && ++refusals <= 7 ? 500 : 200;
    };
    assert(host.run(&backfill) == Next::Done);
    assert(host.stored.size() == 20 && backfill.leftOut() == 0);
}

// Gone, back for one batch and gone again: that one batch does not make the
// sessions before it the ones at fault.
static void testServerFlaps() {
    for (int first = 20; first <= 60; first += 5) {
        for (int second = 1; second <= 60; second++) {
            Backfill backfill(100, 2);
            Host host{300, NULL, {}};
            int back = 0;
            host.server = [&](int, int, int clock) {
                if (clock < 2) return 200;
                if (clock < 2 + first) return 503;
                if (back == 0) back = clock;
                return clock == back || clock > back + second ? 200 : 503;
            };
            while (host.run(&backfill) == Next::Stuck) host.clock += 30;
            assert(host.stored.size() == 300 && backfill.leftOut() == 0);
        }
    }
}

// The one before the newest is broken. What the server has already is offered
// between the tries; while it takes nothing at all, nothing is left out.
static void testBrokenNearTheEnd() {
    Backfill backfill(8, 4);
    Host host{10, broken({8}, 500), {}};
    assert(host.run(&backfill) == Next::Done);
    assert(host.stored.size() == 9 && backfill.leftOut() == 1 && host.requests < 30);
    // After longer and longer waits, as before it was set aside. Four turns
    // only found the end.
    assert(host.probes == 3 && host.clock == host.requests - 4 + 2 * (3 + 6 + 12));

    Backfill patient(8, 4);
    int until = 1000;
    Host other{10, NULL, {}};
    other.server = [&](int from, int count, int clock) {
        const bool holds = from <= 8 && 8 < from + count;
        if (other.stored.count(9)) return clock < until ? 503 : 200;
        return holds ? 500 : 200;
    };
    int stuck = 0;
    for (; other.run(&patient) == Next::Stuck; stuck++) other.clock += 30;
    assert(stuck > 0 && other.stored.size() == 10 && patient.leftOut() == 0 && other.clock >= until);
}

// The server takes a session among others and fails on it alone, and with it
// begins the last batch that went.
static void testFailsOnOneAlone() {
    Backfill backfill(8, 4);
    Host host{10, NULL, {}};
    host.server = [](int from, int count, int) {
        const bool holds = from <= 2 && 2 < from + count;
        return holds || (from == 3 && count == 1) ? 500 : 200;
    };
    assert(host.run(&backfill) == Next::Done && host.stored.size() == 9 && backfill.leftOut() == 1);
}

// Two of three times it does not take even that batch: it takes it in the end.
static void testTakesItNowAndThen() {
    Backfill backfill(8, 4);
    Host host{10, NULL, {}};
    int again = 0;
    host.server = [&](int from, int count, int) {
        if (from == 9 && host.stored.count(9)) return ++again % 3 ? 500 : 200;
        return from <= 8 && 8 < from + count ? 500 : 200;
    };
    assert(host.run(&backfill) == Next::Done && host.probes == 9 && backfill.leftOut() == 1);
}

// What the server took it no longer takes: that does not hold up what was
// played since.
static void testTakesNoLonger() {
    Backfill backfill(8, 4);
    Host host{10, NULL, {}};
    host.server = [&](int from, int count, int) {
        const bool again = host.stored.count(9) && from <= 9 && 9 < from + count;
        return again || (from <= 2 && 2 < from + count) ? 500 : 200;
    };
    assert(host.run(&backfill) == Next::Stuck && host.stored.size() == 9 && backfill.position() == 2);
    assert(host.probes == 4);
    host.total = 12;
    host.run(&backfill);
    assert(host.stored.count(11));
}

// For a while the server takes only what it has already. That speaks for a
// session it took nothing after no more than silence would.
static void testNothingNewGoes() {
    Backfill backfill(1, 1);
    const int until = 1000;
    Host host{10, NULL, {}};
    host.server = [&](int from, int, int clock) {
        if (host.stored.count(from)) return 200;
        return from == 7 || (from == 9 && clock < until) ? 500 : 200;
    };
    while (host.run(&backfill) == Next::Stuck) host.clock += 30;
    assert(host.clock >= until && host.stored.size() == 9 && host.stored.count(9) && backfill.leftOut() == 1);
}

// Refused, it is offered once more, after another went.
static void testRefused() {
    Backfill backfill(1, 1);
    assert(backfill.failed(Fault::Refused, 1, 10) == Next::Offer && backfill.firstAside() == 0);
    backfill.went(1, 20);
    assert(backfill.position() == 0 && backfill.failed(Fault::Refused, 1, 10) == Next::Offer);
    assert(backfill.leftOut() == 1 && backfill.position() == 20 && backfill.firstAside() == -1);
}

// Set aside, then no longer where it was: the rest is not held up.
static void testAsideGone() {
    Backfill backfill(1, 1);
    assert(backfill.failed(Fault::Refused, 1, 10) == Next::Offer);
    assert(backfill.position() == 10);
    backfill.went(1, 20);
    assert(backfill.position() == 0 && backfill.size() == 1);
    assert(backfill.ended() == Next::Offer);
    assert(backfill.position() == 20 && backfill.ended() == Next::Done && backfill.leftOut() == 0);

    // Nor is the last batch that went.
    Backfill other(1, 1);
    assert(other.failed(Fault::Refused, 1, 10) == Next::Offer);
    other.went(1, 20);
    assert(other.failed(Fault::Batch, 1, 10) == Next::Offer);
    assert(other.ended() == Next::Wait && other.probing() && other.position() == 10);
    assert(other.ended() == Next::Stuck && other.position() == 0 && !other.probing());
}

static void testRestart() {
    Backfill backfill(8, 4);
    for (int i = 0; i < 4; i++) backfill.failed(Fault::Batch, 1, 5);
    assert(backfill.position() == 5 && backfill.firstAside() == 0);
    backfill.went(1, 9);  // the one set aside is on offer
    backfill.restart(3);
    assert(backfill.position() == 3 && backfill.waits() == 0 && backfill.firstAside() == -1);
    assert(backfill.ended() == Next::Done);
}

static const char* const kCard = "build/test/history-owed";

static bool cardHolds(long long* moment) {
    FILE* file = fopen(kCard, "r");
    if (file == NULL) return false;
    const bool read = fscanf(file, "%lld", moment) == 1;
    fclose(file);
    return read;
}

static long cardSize() {
    FILE* file = fopen(kCard, "r");
    assert(file != NULL && fseek(file, 0, SEEK_END) == 0);
    const long size = ftell(file);
    fclose(file);
    return size;
}

// Kept while the upload is short of the server's mark, whoever goes on with it.
static void testOwed() {
    remove(kCard);
    long long moment = 0;
    {
        HistoryOwed owed(kCard);
        assert(owed.beginning(1000) == 1000);
        owed.update(-1, 1000, 1000);
        assert(!cardHolds(&moment));
        owed.update(1000, 1200, 1000);  // set aside, with nothing after it gone yet
        assert(cardHolds(&moment) && moment == 1000);
        owed.update(1000, 2000, 2000);
        assert(cardHolds(&moment) && moment == 1000);
    }
    // The other program may place that session a few seconds earlier.
    HistoryOwed other(kCard);
    assert(other.beginning(2000) == 940 && other.beginning(950) == 940 && other.beginning(500) == 500);
    assert(other.beginning(2000) == 940);
    other.update(-1, 940, 2000);
    other.update(-1, 1999, 2000);
    assert(cardHolds(&moment) && moment == 1000);
    // Written over, not anew: at no time does the card hold less than one.
    const long size = cardSize();
    other.update(150000, 199900, 200000);
    assert(cardHolds(&moment) && moment == 150000 && cardSize() == size);
    other.update(1500, 1999, 2000);
    assert(cardHolds(&moment) && moment == 1500 && cardSize() == size);
    other.update(-1, 2000, 2000);
    assert(!cardHolds(&moment) && other.beginning(2000) == 2000);
    HistoryOwed first(kCard);
    first.update(0, 100, 0);  // the very first session, with nothing on the server
    assert(cardHolds(&moment) && moment == 0 && first.beginning(100) == 0);
    first.update(30, 100, 100);
    assert(first.beginning(100) == 0);
    FILE* file = fopen(kCard, "w");  // the power went while it was written
    fclose(file);
    assert(first.beginning(100) == 100);
    remove(kCard);
}

// The module as it uploads: positions are moments, it begins at the server's
// mark or at the moment on the card, and the console may go off at any time;
// measured anew after that, its clocks place everything a second or two off.
// The server fails now and then, some of its answers get lost, some sessions
// are broken, and some it only leaves out of a batch, failing when there is
// nothing else in it.
struct Console {
    static constexpr int kApart = 90;  // session i ended at (i + 1) * kApart
    std::vector<bool> broken, odd;
    std::map<int, int64_t> stored;  // sessions, with the end the first one sent had
    unsigned seed;
    int clock = 0, changes = 0;
    bool up = true;
    int calmFrom;  // from then on nothing fails but the broken ones

    int random(int below) {
        seed = seed * 1103515245u + 12345u;
        return (int)((seed >> 16) % (unsigned)below);
    }
    int64_t mark() const {
        int64_t latest = 0;
        for (const auto& row : stored) latest = std::max(latest, row.second);
        return latest;
    }
    bool serverUp() {
        while (clock >= changes) {
            up = !up;
            changes += 1 + random(up ? 120 : 60);
        }
        return up || clock >= calmFrom;
    }

    // One life of the module; true once it has nothing more to send.
    bool live(int until) {
        Backfill backfill(8, 4);
        HistoryOwed owed(kCard);
        const int off = random(5) - 2;
        int64_t known = -1;
        while (clock < until) {
            if (known != mark()) {
                known = mark();
                backfill.restart(owed.beginning(known));
            }
            owed.update(backfill.firstAside(), backfill.position(), known);
            const int first = std::max((int)(backfill.position() - off) / kApart, 0);
            const int count = std::min((int)backfill.size(), (int)broken.size() - first);
            Next next = Next::Offer;
            if (count <= 0) {
                next = backfill.ended();
                if (next == Next::Done) {
                    owed.update(-1, known, known);
                    return true;
                }
            } else {
                clock++;
                bool goes = serverUp(), any = false;
                for (int i = first; i < first + count; i++) {
                    goes = goes && !broken[i];
                    any = any || !odd[i];
                }
                goes = goes && any;
                for (int i = first; goes && i < first + count; i++) {
                    if (!odd[i]) stored.insert({i, kApart * (i + 1) + off});
                }
                const bool heard = goes && (clock >= calmFrom || random(20) > 0);
                const int64_t ended = kApart * (first + count) + off;
                if (heard) {
                    known = mark();
                    backfill.went((size_t)count, known > backfill.position() ? std::min(known, ended) : ended);
                } else {
                    next = backfill.failed(Fault::Batch, (size_t)count, ended);
                }
            }
            if (next == Next::Wait) clock += 3 << (backfill.waits() - 1);
            if (next == Next::Stuck) clock += 30;
        }
        return false;
    }
};

static void testConsole() {
    int cuts = 0;
    for (unsigned run = 1; run <= 1000; run++) {
        Console console;
        console.seed = run * 7919;
        console.calmFrom = 200 + console.random(1500);
        size_t good = 0;
        for (int i = 0; i < 400; i++) {
            // The newest is a good one: nothing would tell of a broken one there.
            console.broken.push_back(i < 399 && console.random(80) == 0);
            console.odd.push_back(i < 399 && console.random(20) == 0);
            good += !console.broken.back() && !console.odd.back();
        }
        for (bool done = false; !done;) {
            done = console.live(console.clock < console.calmFrom ? console.clock + 1 + console.random(300) : 1 << 30);
            cuts += !done;
        }
        long long moment;
        assert(console.stored.size() == good && !cardHolds(&moment));
    }
    assert(cuts > 1500);
}

int main() {
    testFaults();
    testAllGoes();
    testBrokenSessions();
    testBrokenRow();
    testManyBroken();
    testWholeBatchBroken();
    testNewestBroken();
    testServerDown();
    testNoConnection();
    testBatchTooLarge();
    testComesBack();
    testServerFlaps();
    testBrokenNearTheEnd();
    testFailsOnOneAlone();
    testTakesItNowAndThen();
    testTakesNoLonger();
    testNothingNewGoes();
    testRefused();
    testAsideGone();
    testRestart();
    testOwed();
    testConsole();
    printf("backfill_test: ok\n");
    return 0;
}
