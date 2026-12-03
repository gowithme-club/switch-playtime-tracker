#pragma once

#include <switch.h>

/// The console's anonymous identifier for the server (`consoleId` in ingest
/// v1): the first 16 bytes of SHA-256 over "gowithme.club/switch-console/v1:"
/// and the fused device id in hex, as 32 lowercase hex characters. The server
/// uses it to tell a reinstalled console from a new one, so a console linked
/// again keeps its device and history instead of getting a second one.
///
/// The device id comes from spl (the caller has it open), not from set:cal:
/// spl reads the fuses, which survive the PRODINFO blanking some packs do, and
/// emuMMC and sysMMC read the same value. Returns false and leaves `out` empty
/// when spl does not answer or answers 0.
bool readConsoleId(char out[33]);
