#pragma once

// The module's toasts in every language it speaks (language.hpp): one row
// per message, one entry per language in Lang's order; English is the
// source. A translation keeps English's conversions in the same order and
// its line breaks; tests/strings_test.cpp checks both, and that every toast
// fits its buffer.

#include "language.hpp"

enum Message {
    MSG_PLAYING,
    MSG_SESSION_TOTAL,
    MSG_SESSIONS_SENT,
    MSG_VERSION_OUT,
    MSG_SPAN_LT1,
    MSG_SPAN_MIN,
    MSG_SPAN_HMIN,
    MSG_COUNT
};

static const char* const kMessages[][LANG_COUNT] = {
    {  // MSG_PLAYING
        "Playing: %.60s",  // en
        "Играет: %.60s",  // ru
        "プレイ中：%.60s",  // ja
        "En jeu : %.60s",  // fr
        "Jugando: %.60s",  // es
        "Im Spiel: %.60s",  // de
        "In gioco: %.60s",  // it
        "Nu aan het spelen: %.60s",  // nl
        "A jogar: %.60s",  // pt
        "Jogando: %.60s",  // pt-BR
        "플레이 중: %.60s",  // ko
        "正在游玩：%.60s",  // zh-Hans
        "正在遊玩：%.60s",  // zh-Hant
    },
    {  // MSG_SESSION_TOTAL
        "%.60s\n%s · %s total",  // en
        "%.60s\n%s · всего %s",  // ru
        "%.60s\n%sを記録 · 合計%s",  // ja
        "%.60s\n%s · %s au total",  // fr
        "%.60s\n%s · %s en total",  // es
        "%.60s\n%s · insgesamt %s",  // de
        "%.60s\n%s · %s in totale",  // it
        "%.60s\n%s · %s in totaal",  // nl
        "%.60s\n%s · %s no total",  // pt
        "%.60s\n%s · %s no total",  // pt-BR
        "%.60s\n%s · 총 %s",  // ko
        "%.60s\n已记录%s · 累计%s",  // zh-Hans
        "%.60s\n已記錄%s · 累計%s",  // zh-Hant
    },
    {  // MSG_SESSIONS_SENT
        "%d sessions sent, %s in total",  // en
        "Сессий ушло: %d, всего %s",  // ru
        "%d回分のプレイを送信、合計%s",  // ja
        "Sessions envoyées : %d, %s au total",  // fr
        "Sesiones enviadas: %d, %s en total",  // es
        "Sitzungen gesendet: %d, insgesamt %s",  // de
        "Sessioni inviate: %d, %s in totale",  // it
        "Sessies verstuurd: %d, %s in totaal",  // nl
        "Sessões enviadas: %d, %s no total",  // pt
        "Sessões enviadas: %d, %s no total",  // pt-BR
        "플레이 %d회 전송, 총 %s",  // ko
        "已上传%d次游玩，共计%s",  // zh-Hans
        "已上傳%d次遊玩，共計%s",  // zh-Hant
    },
    {  // MSG_VERSION_OUT
        "gowithme.club %s is out",  // en
        "Вышла gowithme.club %s",  // ru
        "gowithme.club %sが公開",  // ja
        "gowithme.club %s est disponible",  // fr
        "Nueva versión: gowithme.club %s",  // es
        "gowithme.club %s ist da",  // de
        "Nuova versione: gowithme.club %s",  // it
        "gowithme.club %s is beschikbaar",  // nl
        "Nova versão: gowithme.club %s",  // pt
        "Nova versão: gowithme.club %s",  // pt-BR
        "gowithme.club %s 출시",  // ko
        "gowithme.club %s已发布",  // zh-Hans
        "gowithme.club %s已推出",  // zh-Hant
    },
    {  // MSG_SPAN_LT1
        "< 1 min",  // en
        "< 1 мин",  // ru
        "1分未満",  // ja
        "< 1 min",  // fr
        "< 1 min",  // es
        "< 1 Min.",  // de
        "< 1 min",  // it
        "< 1 min",  // nl
        "< 1 min",  // pt
        "< 1 min",  // pt-BR
        "1분 미만",  // ko
        "不到1分钟",  // zh-Hans
        "不到1分鐘",  // zh-Hant
    },
    {  // MSG_SPAN_MIN
        "%d min",  // en
        "%d мин",  // ru
        "%d分",  // ja
        "%d min",  // fr
        "%d min",  // es
        "%d Min.",  // de
        "%d min",  // it
        "%d min",  // nl
        "%d min",  // pt
        "%d min",  // pt-BR
        "%d분",  // ko
        "%d分钟",  // zh-Hans
        "%d分鐘",  // zh-Hant
    },
    {  // MSG_SPAN_HMIN
        "%d h %d min",  // en
        "%d ч %d мин",  // ru
        "%d時間%d分",  // ja
        "%d h %d min",  // fr
        "%d h %d min",  // es
        "%d Std. %d Min.",  // de
        "%d h %d min",  // it
        "%d uur %d min",  // nl
        "%d h %d min",  // pt
        "%d h %d min",  // pt-BR
        "%d시간 %d분",  // ko
        "%d小时%d分钟",  // zh-Hans
        "%d小時%d分鐘",  // zh-Hant
    },
};
static_assert(sizeof(kMessages) / sizeof(kMessages[0]) == MSG_COUNT, "one row per message");
