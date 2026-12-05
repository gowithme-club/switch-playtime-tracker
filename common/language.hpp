#pragma once

// The languages the installer and the module speak, and which one a console
// gets: its system language, with the regional variants the Switch offers
// folded into their base language (British English, Canadian French, Latin
// American Spanish), and English for anything else. Free of libnx, so the
// host tests check it.

/// The order of every string table: English first, it is the source.
enum Lang {
    LANG_EN,
    LANG_RU,
    LANG_JA,
    LANG_FR,
    LANG_ES,
    LANG_DE,
    LANG_IT,
    LANG_NL,
    LANG_PT,
    LANG_PT_BR,
    LANG_KO,
    LANG_ZH_HANS,
    LANG_ZH_HANT,
    LANG_COUNT
};

/// The language's tag, as the translations are named: "en", "pt-BR".
inline const char* languageTag(Lang lang) {
    static const char* const kTags[LANG_COUNT] = {"en", "ru", "ja", "fr", "es", "de", "it",
                                                  "nl", "pt", "pt-BR", "ko", "zh-Hans", "zh-Hant"};
    return lang >= 0 && lang < LANG_COUNT ? kTags[lang] : "en";
}

/// `language` in libnx's SetLanguage numbering, as setMakeLanguage gives it.
inline Lang languageFromSystem(int language) {
    switch (language) {
        case 0: return LANG_JA;
        case 1:   // American English
        case 12:  // British English
            return LANG_EN;
        case 2:   // French
        case 13:  // Canadian French
            return LANG_FR;
        case 3: return LANG_DE;
        case 4: return LANG_IT;
        case 5:   // Spanish
        case 14:  // Latin American Spanish
            return LANG_ES;
        case 6:   // Chinese, before 4.0.0
        case 15:  // Simplified Chinese
            return LANG_ZH_HANS;
        case 7: return LANG_KO;
        case 8: return LANG_NL;
        case 9: return LANG_PT;
        case 10: return LANG_RU;
        case 11:  // Taiwanese, before 4.0.0
        case 16:  // Traditional Chinese
            return LANG_ZH_HANT;
        case 17: return LANG_PT_BR;
        default: return LANG_EN;
    }
}
