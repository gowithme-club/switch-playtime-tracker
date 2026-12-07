#pragma once

#include <stdint.h>

// A homebrew port or a forwarder never asks for a profile, so the console's
// play journal has no account for its launch. The loop still settles on an
// owner while the game runs; the journal is read after the fact and cannot.
// Without a shared answer the two disagree: live status under one profile,
// and a closed session that is dropped for having nobody.
//
// So the loop writes down whom it gave such a launch to, and the journal files
// the same launch under the same profile. A launch the loop never saw has no
// entry here and is treated as before.
//
// Nothing here touches libnx: the host tests build this file as it is.

/// Remembers that the launch of `titleId` found running at `seenRaw` (user
/// clock) went to the profile `uid`, a canonical 32-digit UID.
void rememberLaunchOwner(uint64_t titleId, uint64_t seenRaw, const char* uid);

/// Finds the profile the loop gave the journal's launch of `titleId` at
/// `launchRaw`, last seen at `endRaw` (user clock, as pdm stamps it). Writes
/// the 32-digit UID to `uid` and returns true when there is one.
bool findLaunchOwner(uint64_t titleId, uint64_t launchRaw, uint64_t endRaw, char uid[33]);

/// Where the entries are kept. Tests point this at a scratch file.
void setLaunchOwnersPath(const char* path);
