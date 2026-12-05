// What a player reads, checked on a workstation for every language: the
// language a console gets, the toasts' printf conversions and whether the
// longest toast fits its buffer, and the installer's placeholders.
//
//   make test

#include <limits.h>
#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <string>
#include <vector>

#include "language.hpp"
#include "messages.hpp"
#include "strings.hpp"
#include "toasts.hpp"

static int failures = 0;

#define CHECK(cond, ...)                         \
    do {                                         \
        if (!(cond)) {                           \
            fprintf(stderr, "FAIL: " __VA_ARGS__); \
            fputc('\n', stderr);                 \
            failures++;                          \
        }                                        \
    } while (0)

// The printf conversions of a format, in order: "%.60s", "%d"...
static std::vector<std::string> conversions(const char* format, bool* stray) {
    std::vector<std::string> out;
    *stray = false;
    for (const char* p = format; *p != '\0'; p++) {
        if (*p != '%') continue;
        const char* start = p++;
        while (*p == '.' || (*p >= '0' && *p <= '9')) p++;
        if (*p != 'd' && *p != 's') {
            *stray = true;
            if (*p == '\0') break;
            continue;
        }
        out.emplace_back(start, p + 1);
    }
    return out;
}

// The placeholders of an installer string, in order: "{}", "{day}"...
static std::vector<std::string> placeholders(const char* text) {
    std::vector<std::string> out;
    for (const char* p = strchr(text, '{'); p != NULL; p = strchr(p + 1, '{')) {
        const char* end = strchr(p, '}');
        if (end == NULL) break;
        out.emplace_back(p, end + 1);
    }
    std::sort(out.begin(), out.end());
    return out;
}

static bool validUtf8(const char* text) {
    for (const unsigned char* p = (const unsigned char*)text; *p != 0;) {
        int extra = *p < 0x80 ? 0 : (*p & 0xE0) == 0xC0 ? 1 : (*p & 0xF0) == 0xE0 ? 2 : (*p & 0xF8) == 0xF0 ? 3 : -1;
        if (extra < 0) return false;
        p++;
        for (int i = 0; i < extra; i++, p++) {
            if ((*p & 0xC0) != 0x80) return false;
        }
    }
    return true;
}

static int count(const char* text, char c) {
    int n = 0;
    for (; *text != '\0'; text++) n += *text == c;
    return n;
}

static void checkLanguagePick() {
    CHECK(languageFromSystem(1) == LANG_EN && languageFromSystem(12) == LANG_EN, "English variants");
    CHECK(languageFromSystem(10) == LANG_RU, "Russian");
    CHECK(languageFromSystem(13) == LANG_FR && languageFromSystem(14) == LANG_ES, "regional variants fold");
    CHECK(languageFromSystem(6) == LANG_ZH_HANS && languageFromSystem(15) == LANG_ZH_HANS, "Simplified Chinese");
    CHECK(languageFromSystem(11) == LANG_ZH_HANT && languageFromSystem(16) == LANG_ZH_HANT, "Traditional Chinese");
    CHECK(languageFromSystem(17) == LANG_PT_BR && languageFromSystem(9) == LANG_PT, "Portuguese");
    CHECK(languageFromSystem(-1) == LANG_EN && languageFromSystem(18) == LANG_EN, "unknown -> English");
    bool reached[LANG_COUNT] = {};
    for (int language = 0; language < 18; language++) reached[languageFromSystem(language)] = true;
    for (int lang = 0; lang < LANG_COUNT; lang++) CHECK(reached[lang], "%s is never picked", languageTag((Lang)lang));
}

static void checkToastFormats() {
    for (int message = 0; message < MSG_COUNT; message++) {
        bool stray = false;
        const char* en = kMessages[message][LANG_EN];
        const std::vector<std::string> want = conversions(en, &stray);
        for (int lang = 0; lang < LANG_COUNT; lang++) {
            const char* text = kMessages[message][lang];
            const char* tag = languageTag((Lang)lang);
            CHECK(conversions(text, &stray) == want, "message %d in %s: conversions differ from English", message, tag);
            CHECK(!stray, "message %d in %s: a %% that is not a conversion", message, tag);
            CHECK(count(text, '\n') == count(en, '\n'), "message %d in %s: line breaks differ from English", message,
                  tag);
            CHECK(validUtf8(text) && text[0] != '\0', "message %d in %s: empty or not UTF-8", message, tag);
        }
    }
}

// The longest values each toast can get: an hour count from INT_MAX seconds,
// a title of three-byte characters cut mid-character, a full version.
static void checkToastSizes() {
    std::string cjk, mixed = "x";
    for (int i = 0; i < 40; i++) cjk += "\xE3\x81\x82";  // あ
    mixed += cjk;
    const char* const titles[] = {cjk.c_str(), mixed.c_str(), "A title of plain letters that runs well past sixty bytes"};
    const char* version = "999999.9999.999";  // the module keeps 15 bytes of it
    for (int lang = 0; lang < LANG_COUNT; lang++) {
        const Lang l = (Lang)lang;
        const char* tag = languageTag(l);
        char span[kSpanBytes], toast[kToastBytes];
        for (int seconds : {0, 59, 60, 3599, 3600, INT_MAX}) {
            const int need = formatPlaySpan(l, seconds, span, sizeof(span));
            CHECK(need >= 0 && (size_t)need < sizeof(span), "span of %d s in %s needs %d bytes", seconds, tag, need);
        }
        for (const char* title : titles) {
            int need = formatPlaying(l, title, toast, sizeof(toast));
            CHECK((size_t)need < sizeof(toast) && validUtf8(toast), "playing in %s needs %d bytes", tag, need);
            need = formatSession(l, title, INT_MAX, INT_MAX, toast, sizeof(toast));
            CHECK((size_t)need < sizeof(toast) && validUtf8(toast), "session in %s needs %d bytes", tag, need);
            CHECK(strstr(toast, "\n") != NULL, "session in %s: the game on its own line", tag);
            need = formatSession(l, title, 59, 0, toast, sizeof(toast));
            CHECK((size_t)need < sizeof(toast) && validUtf8(toast), "session without total in %s", tag);
        }
        int need = formatSessionsSent(l, INT_MAX, INT_MAX, toast, sizeof(toast));
        CHECK((size_t)need < sizeof(toast) && validUtf8(toast), "sessions sent in %s needs %d bytes", tag, need);
        need = formatVersionOut(l, version, toast, sizeof(toast));
        CHECK((size_t)need < sizeof(toast) && strstr(toast, version) != NULL, "version in %s", tag);
    }
}

static void checkInstallerStrings() {
    using namespace app;
    for (int text = 0; text < T_COUNT; text++) {
        const char* en = kTexts[text][LANG_EN];
        const std::vector<std::string> want = placeholders(en);
        for (int lang = 0; lang < LANG_COUNT; lang++) {
            const char* value = kTexts[text][lang];
            const char* tag = languageTag((Lang)lang);
            CHECK(value[0] != '\0' && validUtf8(value), "string %d in %s: empty or not UTF-8", text, tag);
            CHECK(placeholders(value) == want, "string %d in %s: placeholders differ from English (%s)", text, tag, en);
            CHECK(strchr(value, '%') == NULL && strchr(value, '\n') == NULL, "string %d in %s: no %% or line break",
                  text, tag);
        }
    }
    CHECK(kPluralRules[LANG_EN] == PLURAL_ONE && kPluralRules[LANG_RU] == PLURAL_RU, "plural rules");
    for (int lang = 0; lang < LANG_COUNT; lang++) {
        if (kPluralRules[lang] != PLURAL_NONE) continue;
        CHECK(strcmp(kTexts[T_GAMES_0][lang], kTexts[T_GAMES_2][lang]) == 0, "%s has one form", languageTag((Lang)lang));
    }
}

int main() {
    checkLanguagePick();
    checkToastFormats();
    checkToastSizes();
    checkInstallerStrings();
    if (failures > 0) {
        fprintf(stderr, "%d failed\n", failures);
        return 1;
    }
    printf("strings: %d languages, %d toasts, %d installer strings: OK\n", (int)LANG_COUNT, (int)MSG_COUNT,
           (int)app::T_COUNT);
    return 0;
}
