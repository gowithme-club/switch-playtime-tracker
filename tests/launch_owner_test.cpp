// The loop's answer for a launch the journal has no account for.

#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "launch_owner.hpp"

static const char* A = "00000000000000011000000000000001";
static const char* B = "00000000000000011000000000000002";
static const uint64_t PORT = 0x0100000000002000ULL;

int main() {
    const char* path = "build/test/owners.txt";
    remove(path);
    setLaunchOwnersPath(path);

    char uid[33] = {};
    assert(!findLaunchOwner(PORT, 1000, 2000, uid));

    // Launched at 1000, found running at 1008, closed at 2000.
    rememberLaunchOwner(PORT, 1008, A);
    assert(findLaunchOwner(PORT, 1000, 2000, uid) && strcmp(uid, A) == 0);

    // The session before it and the one after are somebody else's business.
    assert(!findLaunchOwner(PORT, 100, 900, uid));
    assert(!findLaunchOwner(PORT, 3000, 4000, uid));
    assert(!findLaunchOwner(0x0100000000001000ULL, 1000, 2000, uid));

    // Each side rounds to its own second.
    assert(findLaunchOwner(PORT, 1010, 2000, uid));
    assert(!findLaunchOwner(PORT, 1011, 2000, uid));

    // A later launch of the same game by another profile.
    rememberLaunchOwner(PORT, 5005, B);
    assert(findLaunchOwner(PORT, 5000, 6000, uid) && strcmp(uid, B) == 0);
    assert(findLaunchOwner(PORT, 1000, 2000, uid) && strcmp(uid, A) == 0);

    // Not a UID: nothing is written down.
    rememberLaunchOwner(PORT, 7005, "Fire");
    assert(!findLaunchOwner(PORT, 7000, 8000, uid));

    // Survives a restart of the module.
    setLaunchOwnersPath(path);
    assert(findLaunchOwner(PORT, 5000, 6000, uid) && strcmp(uid, B) == 0);

    // A month of play between two connections is all still there.
    for (uint64_t i = 0; i < 300; i++) rememberLaunchOwner(PORT, 10000 + i * 100, A);
    assert(findLaunchOwner(PORT, 1000, 2000, uid) && strcmp(uid, A) == 0);
    assert(findLaunchOwner(PORT, 39895, 39950, uid));

    // Past the limit the oldest go and the newest stay.
    for (uint64_t i = 300; i < 1200; i++) rememberLaunchOwner(PORT, 10000 + i * 100, A);
    assert(!findLaunchOwner(PORT, 1000, 2000, uid));
    assert(findLaunchOwner(PORT, 129895, 129950, uid));

    remove(path);
    puts("launch_owner_test: ok");
    return 0;
}
