#include "toasts.hpp"

#include <stdio.h>
#include <string.h>

#include "messages.hpp"

namespace {

// The toasts take at most 60 bytes of a title (%.60s). Cut here first, on a
// character's boundary, so that a long Japanese or Russian title loses whole
// characters rather than ending in half of one.
constexpr size_t kTitleBytes = 60;

void clipTitle(const char* title, char (&out)[kTitleBytes + 1]) {
    size_t length = strnlen(title, kTitleBytes + 1);
    if (length > kTitleBytes) {
        length = kTitleBytes;
        // Back off the continuation bytes of the character the cut falls in.
        while (length > 0 && ((unsigned char)title[length] & 0xC0) == 0x80) length--;
    }
    memcpy(out, title, length);
    out[length] = '\0';
}

}  // namespace

int formatPlaySpan(Lang lang, int seconds, char* out, size_t outSize) {
    if (seconds < 60) return snprintf(out, outSize, "%s", kMessages[MSG_SPAN_LT1][lang]);
    const int minutes = seconds / 60;
    if (minutes < 60) return snprintf(out, outSize, kMessages[MSG_SPAN_MIN][lang], minutes);
    return snprintf(out, outSize, kMessages[MSG_SPAN_HMIN][lang], minutes / 60, minutes % 60);
}

int formatPlaying(Lang lang, const char* title, char* out, size_t outSize) {
    char clipped[kTitleBytes + 1];
    clipTitle(title, clipped);
    return snprintf(out, outSize, kMessages[MSG_PLAYING][lang], clipped);
}

int formatSession(Lang lang, const char* title, int seconds, int totalSeconds, char* out, size_t outSize) {
    char clipped[kTitleBytes + 1], span[kSpanBytes];
    clipTitle(title, clipped);
    formatPlaySpan(lang, seconds, span, sizeof(span));
    if (totalSeconds <= 0) return snprintf(out, outSize, "%s\n%s", clipped, span);
    char total[kSpanBytes];
    formatPlaySpan(lang, totalSeconds, total, sizeof(total));
    return snprintf(out, outSize, kMessages[MSG_SESSION_TOTAL][lang], clipped, span, total);
}

int formatSessionsSent(Lang lang, int count, int seconds, char* out, size_t outSize) {
    char span[kSpanBytes];
    formatPlaySpan(lang, seconds, span, sizeof(span));
    return snprintf(out, outSize, kMessages[MSG_SESSIONS_SENT][lang], count, span);
}

int formatVersionOut(Lang lang, const char* version, char* out, size_t outSize) {
    return snprintf(out, outSize, kMessages[MSG_VERSION_OUT][lang], version);
}
