#pragma once

#include <stddef.h>

// A list kept on the card, one entry a line, and nowhere else: the module has
// little memory, and what these lists hold is asked for long after it was
// written — weeks later, on a console that is seldom online.
//
// Nothing here touches libnx: the host tests build this file as it is.

/// Adds `line` (without the newline) to the end of the file at `path`. A file
/// that already holds `maxLines` first loses its older half: an entry stops
/// mattering once the server's watermark has passed it, the file does not know
/// the watermark, and the newest are the ones still waiting.
/// Returns false when the card could not be written.
bool appendCardLine(const char* path, const char* line, size_t maxLines);
