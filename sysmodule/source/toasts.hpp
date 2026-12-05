#pragma once

// The texts of the module's toasts, in the console's language (messages.hpp).
// Free of libnx, so the host tests run every language through them with the
// longest values a toast can get and check that each fits its buffer.

#include <stddef.h>

#include "language.hpp"

/// A toast's text: two lines at most, Ultrahand breaks at '\n'.
constexpr size_t kToastBytes = 128;
/// A play span: "1 h 23 min", "45 min", "< 1 min".
constexpr size_t kSpanBytes = 24;

// Each writes into `out` as snprintf does and returns what snprintf returned:
// the length the text needed, which the tests compare with the buffer.

int formatPlaySpan(Lang lang, int seconds, char* out, size_t outSize);
/// "Playing: <title>".
int formatPlaying(Lang lang, const char* title, char* out, size_t outSize);
/// The game on the first line, the session's span on the second, and the
/// game's total on the profile after it when `totalSeconds` is above zero.
int formatSession(Lang lang, const char* title, int seconds, int totalSeconds, char* out, size_t outSize);
/// How many sessions a catch-up sent, and their span.
int formatSessionsSent(Lang lang, int count, int seconds, char* out, size_t outSize);
int formatVersionOut(Lang lang, const char* version, char* out, size_t outSize);
