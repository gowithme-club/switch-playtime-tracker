// The upload of a history: one session the server cannot take does not hold up
// the rest, and a server that is down costs none.

#include <assert.h>
#include <stdio.h>

#include <algorithm>
#include <functional>
#include <set>
#include <vector>

#include "backfill.hpp"

using Fault = Backfill::Fault;
using Next = Backfill::Next;

// A host with a list of `total` sessions, positions being indexes in it, and a
// server that answers each offer with a status: 200 stores the batch.
struct Host {
    int total;
    std::function<int(int from, int count, int clock)> server;
    std::set<int> stored;
    int clock = 0;  // seconds
    int requests = 0;

    // Sends until all is offered or nothing goes any more.
    Next run(Backfill* backfill) {
        for (;;) {
            assert(++requests < 100000);
            const int from = (int)backfill->position();
            const int count = std::min((int)backfill->size(), total - from);
            if (count <= 0) {
                const Next end = backfill->ended();
                if (end == Next::Offer) continue;
                return end;
            }
            clock++;
            const int status = server(from, count, clock);
            if (status == 200) {
                for (int i = from; i < from + count; i++) stored.insert(i);
                backfill->went(from + count);
                continue;
            }
            const Next next = backfill->failed(Backfill::faultOf(status != 0, status), (size_t)count, from + count);
            if (next == Next::Stuck) return next;
            if (next == Next::Wait) {
                assert(backfill->waits() >= 1 && backfill->waits() <= 3);
                clock += 3 << (backfill->waits() - 1);
            }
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

// Set aside, then no longer where it was: the rest is not held up.
static void testAsideGone() {
    Backfill backfill(1, 1);
    assert(backfill.failed(Fault::Refused, 1, 10) == Next::Offer);
    assert(backfill.position() == 10);
    backfill.went(20);
    assert(backfill.position() == 0 && backfill.size() == 1);
    assert(backfill.ended() == Next::Offer);
    assert(backfill.position() == 20 && backfill.ended() == Next::Done && backfill.leftOut() == 0);
}

static void testRestart() {
    Backfill backfill(8, 4);
    for (int i = 0; i < 4; i++) backfill.failed(Fault::Batch, 1, 5);
    assert(backfill.position() == 5);
    backfill.restart(3);
    assert(backfill.position() == 3 && backfill.waits() == 0 && backfill.ended() == Next::Done);
}

int main() {
    testFaults();
    testAllGoes();
    testBrokenSessions();
    testBrokenRow();
    testWholeBatchBroken();
    testNewestBroken();
    testServerDown();
    testNoConnection();
    testBatchTooLarge();
    testComesBack();
    testAsideGone();
    testRestart();
    printf("backfill_test: ok\n");
    return 0;
}
