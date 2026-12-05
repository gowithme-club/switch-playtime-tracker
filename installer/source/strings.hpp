#pragma once

// The installer's words in every language it speaks (language.hpp): one row
// per string, one entry per language in Lang's order; English is the
// source. {} stands for a value, and a date takes {day}, {month} and {year}.
// A plural is three rows, _0 to _2, picked by the language's rule
// (kPluralRules); a language with fewer forms repeats its last. A
// translation keeps English's placeholders, which tests/strings_test.cpp
// checks; in Japanese and Chinese a U+200B marks where a paragraph may break.

#include "language.hpp"

namespace app {

enum Text {
    T_HELP,
    T_EXIT,
    T_BACK,
    T_DONE,
    T_NEXT,
    T_TRY_AGAIN,
    T_CANCEL,
    T_REMOVE,
    T_LINK_AGAIN,
    T_REMOVE_MODULE,
    T_LINK_SWITCH,
    T_LINK_CONSOLE,
    T_PAIR_LEAD,
    T_PAIR_RETRYING,
    T_PAIR_EXPIRES,
    T_GETTING_CODE,
    T_INSTALLING,
    T_UPDATING,
    T_UPDATE_AVAILABLE,
    T_UPDATE_NOW,
    T_UPDATE_LATER,
    T_LINKED_TITLE,
    T_HISTORY_SOON,
    T_HISTORY_LOADED,
    T_HISTORY_LOADING,
    T_HISTORY_REACHED,
    T_GAMES_0,
    T_GAMES_1,
    T_GAMES_2,
    T_SESSIONS_0,
    T_SESSIONS_1,
    T_SESSIONS_2,
    T_HOURS_SHORT,
    T_MINUTES_SHORT,
    T_DATE,
    T_MONTH_1,
    T_MONTH_2,
    T_MONTH_3,
    T_MONTH_4,
    T_MONTH_5,
    T_MONTH_6,
    T_MONTH_7,
    T_MONTH_8,
    T_MONTH_9,
    T_MONTH_10,
    T_MONTH_11,
    T_MONTH_12,
    T_THOUSANDS,
    T_HELP_LEAD,
    T_SUPPORT_CHANNEL,
    T_OPEN_SOURCE,
    T_INSTALL_FAILED,
    T_INSTALL_FAILED_LEAD,
    T_REFUSED,
    T_REFUSED_LEAD,
    T_OFFLINE,
    T_OFFLINE_LEAD,
    T_SUPPORT_CODE,
    T_REMOVE_TITLE,
    T_REMOVE_LEAD,
    T_REMOVED_TITLE,
    T_REMOVED_LEAD,
    T_WELCOME_LEAD,
    T_STEPS_TITLE,
    T_STEP_LINK_TEXT,
    T_STEP_SIGN_IN,
    T_STEP_SIGN_IN_TEXT,
    T_STEP_PLAY,
    T_STEP_PLAY_TEXT,
    T_WELCOME_TITLE,
    T_POINT_BACKGROUND,
    T_POINT_LINK,
    T_POINT_FREE,
    T_TRACKER_DOWN,
    T_NOT_COUNTED,
    T_STARTS,
    T_RUNS_BACKGROUND,
    T_RUNS_YOUR_PROFILE,
    T_YOUR_PROFILE,
    T_RECORDED_HERE,
    T_UPDATE_TO,
    T_STAT_HOURS_0,
    T_STAT_HOURS_1,
    T_STAT_HOURS_2,
    T_STAT_GAMES_0,
    T_STAT_GAMES_1,
    T_STAT_GAMES_2,
    T_COUNT
};

/// Which form of a plural a number takes: ONE has one and other, FR counts
/// 0 and 1 as one, RU has one, few and many, NONE has one form for all.
enum PluralRule { PLURAL_ONE, PLURAL_FR, PLURAL_RU, PLURAL_NONE };

static const PluralRule kPluralRules[LANG_COUNT] = {
    PLURAL_ONE,  // en
    PLURAL_RU,  // ru
    PLURAL_NONE,  // ja
    PLURAL_FR,  // fr
    PLURAL_ONE,  // es
    PLURAL_ONE,  // de
    PLURAL_ONE,  // it
    PLURAL_ONE,  // nl
    PLURAL_ONE,  // pt
    PLURAL_FR,  // pt-BR
    PLURAL_NONE,  // ko
    PLURAL_NONE,  // zh-Hans
    PLURAL_NONE,  // zh-Hant
};

static const char* const kTexts[][LANG_COUNT] = {
    {  // T_HELP
        "Help",  // en
        "Помощь",  // ru
        "ヘルプ",  // ja
        "Aide",  // fr
        "Ayuda",  // es
        "Hilfe",  // de
        "Aiuto",  // it
        "Help",  // nl
        "Ajuda",  // pt
        "Ajuda",  // pt-BR
        "도움말",  // ko
        "帮助",  // zh-Hans
        "說明",  // zh-Hant
    },
    {  // T_EXIT
        "Exit",  // en
        "Выйти",  // ru
        "終了",  // ja
        "Quitter",  // fr
        "Salir",  // es
        "Beenden",  // de
        "Esci",  // it
        "Afsluiten",  // nl
        "Sair",  // pt
        "Sair",  // pt-BR
        "종료",  // ko
        "退出",  // zh-Hans
        "結束",  // zh-Hant
    },
    {  // T_BACK
        "Back",  // en
        "Назад",  // ru
        "戻る",  // ja
        "Retour",  // fr
        "Atrás",  // es
        "Zurück",  // de
        "Indietro",  // it
        "Terug",  // nl
        "Voltar",  // pt
        "Voltar",  // pt-BR
        "돌아가기",  // ko
        "返回",  // zh-Hans
        "返回",  // zh-Hant
    },
    {  // T_DONE
        "Done",  // en
        "Готово",  // ru
        "完了",  // ja
        "Terminé",  // fr
        "Listo",  // es
        "Fertig",  // de
        "Fine",  // it
        "Klaar",  // nl
        "Concluir",  // pt
        "Concluir",  // pt-BR
        "완료",  // ko
        "完成",  // zh-Hans
        "完成",  // zh-Hant
    },
    {  // T_NEXT
        "Next",  // en
        "Далее",  // ru
        "次へ",  // ja
        "Suivant",  // fr
        "Siguiente",  // es
        "Weiter",  // de
        "Avanti",  // it
        "Volgende",  // nl
        "Seguinte",  // pt
        "Avançar",  // pt-BR
        "다음",  // ko
        "下一步",  // zh-Hans
        "下一步",  // zh-Hant
    },
    {  // T_TRY_AGAIN
        "Try again",  // en
        "Повторить",  // ru
        "再試行",  // ja
        "Réessayer",  // fr
        "Reintentar",  // es
        "Erneut versuchen",  // de
        "Riprova",  // it
        "Opnieuw proberen",  // nl
        "Tentar novamente",  // pt
        "Tentar novamente",  // pt-BR
        "다시 시도",  // ko
        "重试",  // zh-Hans
        "重試",  // zh-Hant
    },
    {  // T_CANCEL
        "Cancel",  // en
        "Отмена",  // ru
        "キャンセル",  // ja
        "Annuler",  // fr
        "Cancelar",  // es
        "Abbrechen",  // de
        "Annulla",  // it
        "Annuleren",  // nl
        "Cancelar",  // pt
        "Cancelar",  // pt-BR
        "취소",  // ko
        "取消",  // zh-Hans
        "取消",  // zh-Hant
    },
    {  // T_REMOVE
        "Remove",  // en
        "Удалить",  // ru
        "削除",  // ja
        "Supprimer",  // fr
        "Eliminar",  // es
        "Entfernen",  // de
        "Rimuovi",  // it
        "Verwijderen",  // nl
        "Remover",  // pt
        "Remover",  // pt-BR
        "삭제",  // ko
        "移除",  // zh-Hans
        "移除",  // zh-Hant
    },
    {  // T_LINK_AGAIN
        "Link again",  // en
        "Привязать заново",  // ru
        "連携し直す",  // ja
        "Associer à nouveau",  // fr
        "Volver a vincular",  // es
        "Neu verknüpfen",  // de
        "Collega di nuovo",  // it
        "Opnieuw koppelen",  // nl
        "Voltar a vincular",  // pt
        "Vincular de novo",  // pt-BR
        "다시 연동",  // ko
        "重新连动",  // zh-Hans
        "重新連動",  // zh-Hant
    },
    {  // T_REMOVE_MODULE
        "Remove the tracker",  // en
        "Удалить трекер",  // ru
        "トラッカーを削除",  // ja
        "Supprimer le suivi",  // fr
        "Eliminar el tracker",  // es
        "Tracker entfernen",  // de
        "Rimuovi il tracker",  // it
        "Tracker verwijderen",  // nl
        "Remover o rastreador",  // pt
        "Remover o rastreador",  // pt-BR
        "트래커 삭제",  // ko
        "卸载追踪器",  // zh-Hans
        "移除追蹤器",  // zh-Hant
    },
    {  // T_LINK_SWITCH
        "Link this Switch",  // en
        "Привязать Switch",  // ru
        "このSwitchを連携",  // ja
        "Associer cette Switch",  // fr
        "Vincular tu Switch",  // es
        "Diese Switch verknüpfen",  // de
        "Collega questa Switch",  // it
        "Deze Switch koppelen",  // nl
        "Vincular esta Switch",  // pt
        "Vincular este Switch",  // pt-BR
        "이\u00a0Switch 연동하기",  // ko
        "连动这台Switch",  // zh-Hans
        "連動這台Switch",  // zh-Hant
    },
    {  // T_LINK_CONSOLE
        "Link this console",  // en
        "Привяжите консоль",  // ru
        "この本体を連携",  // ja
        "Associez cette console",  // fr
        "Vincula esta consola",  // es
        "Verknüpfe diese Konsole",  // de
        "Collega questa console",  // it
        "Koppel deze console",  // nl
        "Vincula esta consola",  // pt
        "Vincule este console",  // pt-BR
        "이 콘솔을 연동하세요",  // ko
        "连动这台主机",  // zh-Hans
        "連動這台主機",  // zh-Hant
    },
    {  // T_PAIR_LEAD
        "Scan the QR code or enter the code at {}",  // en
        "Отсканируйте QR-код телефоном или введите код на {}",  // ru
        "スマートフォンで\u200bQRコードを\u200b読み取るか、\u200b{}で\u200bコードを\u200b入力してください",  // ja
        "Scannez le code QR avec votre téléphone ou\u00a0saisissez le code sur {}",  // fr
        "Escanea el código QR con tu teléfono o escribe el código en {}",  // es
        "Scanne den QR-Code mit deinem Smartphone oder\u00a0gib den Code auf {}\u00a0ein",  // de
        "Scansiona il codice QR con il telefono o inserisci il codice su {}",  // it
        "Scan de QR-code met je telefoon of\u00a0voer de code in op {}",  // nl
        "Lê o código QR com o telemóvel ou introduz o código em {}",  // pt
        "Escaneie o código QR com o celular ou digite o código em {}",  // pt-BR
        "스마트폰으로 QR 코드를 스캔하거나 {}에서 코드를 입력하세요",  // ko
        "用手机\u200b扫描QR码，\u200b或在{}\u200b输入验证码",  // zh-Hans
        "用手機\u200b掃描QR碼，\u200b或在{}\u200b輸入驗證碼",  // zh-Hant
    },
    {  // T_PAIR_RETRYING
        "Can't reach gowithme.club, retrying",  // en
        "Нет связи с gowithme.club, пробуем снова",  // ru
        "gowithme.clubに接続できません。再試行中",  // ja
        "Impossible de joindre gowithme.club, nouvel essai…",  // fr
        "Sin conexión con gowithme.club, reintentando",  // es
        "Keine Verbindung zu gowithme.club, neuer Versuch\u00a0…",  // de
        "Nessuna connessione a gowithme.club, riproviamo",  // it
        "Kan gowithme.club niet bereiken, nieuwe poging…",  // nl
        "Sem ligação ao gowithme.club, a tentar de novo",  // pt
        "Sem conexão com o gowithme.club, tentando de novo",  // pt-BR
        "gowithme.club에 접속할 수 없음, 재시도 중",  // ko
        "无法连接到gowithme.club，正在重试",  // zh-Hans
        "無法連線至gowithme.club，正在重試",  // zh-Hant
    },
    {  // T_PAIR_EXPIRES
        "The code changes in {}",  // en
        "Код сменится через {}",  // ru
        "あと{}でコードが変わります",  // ja
        "Nouveau code dans {}",  // fr
        "El código cambia en {}",  // es
        "Neuer Code in {}",  // de
        "Il codice cambia tra {}",  // it
        "Nieuwe code over {}",  // nl
        "O código muda daqui a {}",  // pt
        "O código muda em {}",  // pt-BR
        "코드 변경까지 {}",  // ko
        "验证码将在{}后更新",  // zh-Hans
        "驗證碼將在{}後更新",  // zh-Hant
    },
    {  // T_GETTING_CODE
        "Getting a code…",  // en
        "Получаем код…",  // ru
        "コードを取得中…",  // ja
        "Obtention du code…",  // fr
        "Obteniendo el código…",  // es
        "Code wird abgerufen\u00a0…",  // de
        "Recupero del codice…",  // it
        "Code wordt opgehaald…",  // nl
        "A obter o código…",  // pt
        "Obtendo o código…",  // pt-BR
        "코드를 받는 중…",  // ko
        "正在获取验证码…",  // zh-Hans
        "正在取得驗證碼…",  // zh-Hant
    },
    {  // T_INSTALLING
        "Installing the tracker…",  // en
        "Устанавливаем трекер…",  // ru
        "トラッカーを\u200bインストール中…",  // ja
        "Installation du suivi…",  // fr
        "Instalando el tracker…",  // es
        "Tracker wird installiert …",  // de
        "Installazione del tracker…",  // it
        "Tracker wordt geïnstalleerd…",  // nl
        "A instalar o rastreador…",  // pt
        "Instalando o rastreador…",  // pt-BR
        "트래커 설치 중…",  // ko
        "正在\u200b安装追踪器…",  // zh-Hans
        "正在\u200b安裝追蹤器…",  // zh-Hant
    },
    {  // T_UPDATING
        "Updating to {}…",  // en
        "Обновляемся до {}…",  // ru
        "バージョン{}に更新中…",  // ja
        "Mise à jour vers la version {}…",  // fr
        "Actualizando a la versión {}…",  // es
        "Update auf Version {} …",  // de
        "Aggiornamento alla versione {}…",  // it
        "Bijwerken naar versie {}…",  // nl
        "A atualizar para a versão {}…",  // pt
        "Atualizando para a versão {}…",  // pt-BR
        "{} 버전으로 업데이트 중…",  // ko
        "正在更新至{}版…",  // zh-Hans
        "正在更新至{}版…",  // zh-Hant
    },
    {  // T_UPDATE_AVAILABLE
        "Update available",  // en
        "Доступно обновление",  // ru
        "更新データがあります",  // ja
        "Mise à jour disponible",  // fr
        "Actualización disponible",  // es
        "Update verfügbar",  // de
        "Aggiornamento disponibile",  // it
        "Update beschikbaar",  // nl
        "Atualização disponível",  // pt
        "Atualização disponível",  // pt-BR
        "업데이트가 있습니다",  // ko
        "有可用更新",  // zh-Hans
        "有可用的更新",  // zh-Hant
    },
    {  // T_UPDATE_NOW
        "Update",  // en
        "Обновить",  // ru
        "更新する",  // ja
        "Mettre à jour",  // fr
        "Actualizar",  // es
        "Aktualisieren",  // de
        "Aggiorna",  // it
        "Bijwerken",  // nl
        "Atualizar",  // pt
        "Atualizar",  // pt-BR
        "업데이트",  // ko
        "更新",  // zh-Hans
        "更新",  // zh-Hant
    },
    {  // T_UPDATE_LATER
        "Later",  // en
        "Позже",  // ru
        "あとで",  // ja
        "Plus tard",  // fr
        "Más tarde",  // es
        "Später",  // de
        "Più tardi",  // it
        "Later",  // nl
        "Mais tarde",  // pt
        "Mais tarde",  // pt-BR
        "나중에",  // ko
        "稍后",  // zh-Hans
        "稍後",  // zh-Hant
    },
    {  // T_LINKED_TITLE
        "Console linked",  // en
        "Консоль привязана",  // ru
        "本体は連携済みです",  // ja
        "Console associée",  // fr
        "Consola vinculada",  // es
        "Konsole verknüpft",  // de
        "Console collegata",  // it
        "Console gekoppeld",  // nl
        "Consola vinculada",  // pt
        "Console vinculado",  // pt-BR
        "콘솔 연동 완료",  // ko
        "主机已连动",  // zh-Hans
        "主機已連動",  // zh-Hant
    },
    {  // T_HISTORY_SOON
        "Your play history starts loading within a minute.",  // en
        "Загрузка истории игр начнётся в течение минуты.",  // ru
        "1分以内にプレイ履歴の送信が始まります。",  // ja
        "Votre historique de jeu arrive d’ici une minute.",  // fr
        "Tu historial empieza a cargarse en un minuto.",  // es
        "Deine Spielhistorie folgt binnen einer Minute.",  // de
        "La cronologia inizia a caricarsi entro un minuto.",  // it
        "Je speelgeschiedenis wordt binnen een minuut geladen.",  // nl
        "O historial de jogos começa a carregar num minuto.",  // pt
        "O histórico de jogos começa a carregar em um minuto.",  // pt-BR
        "1분 안에 플레이 기록 전송이 시작됩니다.",  // ko
        "游玩记录将在1分钟内开始上传。",  // zh-Hans
        "遊玩紀錄將在1分鐘內開始上傳。",  // zh-Hant
    },
    {  // T_HISTORY_LOADED
        "Play history loaded",  // en
        "История игр загружена",  // ru
        "プレイ履歴を送信しました",  // ja
        "Historique de jeu chargé",  // fr
        "Historial de juego cargado",  // es
        "Spielhistorie geladen",  // de
        "Cronologia di gioco caricata",  // it
        "Speelgeschiedenis geladen",  // nl
        "Historial de jogos carregado",  // pt
        "Histórico de jogos carregado",  // pt-BR
        "플레이 기록 전송 완료",  // ko
        "游玩记录已上传",  // zh-Hans
        "遊玩紀錄已上傳",  // zh-Hant
    },
    {  // T_HISTORY_LOADING
        "Loading your play history",  // en
        "Загружаем историю игр",  // ru
        "プレイ履歴を送信中",  // ja
        "Chargement de l’historique",  // fr
        "Cargando tu historial",  // es
        "Spielhistorie wird geladen",  // de
        "Caricamento cronologia",  // it
        "Speelgeschiedenis laden",  // nl
        "A carregar o historial",  // pt
        "Carregando o histórico",  // pt-BR
        "플레이 기록 전송 중",  // ko
        "正在上传游玩记录",  // zh-Hans
        "正在上傳遊玩紀錄",  // zh-Hant
    },
    {  // T_HISTORY_REACHED
        "reached {}",  // en
        "дошли до {}",  // ru
        "{}まで送信済み",  // ja
        "en est au {}",  // fr
        "hasta el {}",  // es
        "Stand: {}",  // de
        "fino al giorno {}",  // it
        "nu bij {}",  // nl
        "até {}",  // pt
        "até {}",  // pt-BR
        "{}까지 완료",  // ko
        "已上传至{}",  // zh-Hans
        "已上傳至{}",  // zh-Hant
    },
    {  // T_GAMES_0
        "{} game",  // en
        "{} игра",  // ru
        "{}本のゲーム",  // ja
        "{}\u00a0jeu",  // fr
        "{}\u00a0juego",  // es
        "{}\u00a0Spiel",  // de
        "{}\u00a0gioco",  // it
        "{}\u00a0game",  // nl
        "{}\u00a0jogo",  // pt
        "{}\u00a0jogo",  // pt-BR
        "{}개\u00a0게임",  // ko
        "{}款游戏",  // zh-Hans
        "{}款遊戲",  // zh-Hant
    },
    {  // T_GAMES_1
        "{} games",  // en
        "{} игры",  // ru
        "{}本のゲーム",  // ja
        "{}\u00a0jeux",  // fr
        "{}\u00a0juegos",  // es
        "{}\u00a0Spiele",  // de
        "{}\u00a0giochi",  // it
        "{}\u00a0games",  // nl
        "{}\u00a0jogos",  // pt
        "{}\u00a0jogos",  // pt-BR
        "{}개\u00a0게임",  // ko
        "{}款游戏",  // zh-Hans
        "{}款遊戲",  // zh-Hant
    },
    {  // T_GAMES_2
        "{} games",  // en
        "{} игр",  // ru
        "{}本のゲーム",  // ja
        "{}\u00a0jeux",  // fr
        "{}\u00a0juegos",  // es
        "{}\u00a0Spiele",  // de
        "{}\u00a0giochi",  // it
        "{}\u00a0games",  // nl
        "{}\u00a0jogos",  // pt
        "{}\u00a0jogos",  // pt-BR
        "{}개\u00a0게임",  // ko
        "{}款游戏",  // zh-Hans
        "{}款遊戲",  // zh-Hant
    },
    {  // T_SESSIONS_0
        "{} session",  // en
        "{} сессия",  // ru
        "{}回のプレイ",  // ja
        "{}\u00a0session",  // fr
        "{}\u00a0sesión",  // es
        "{}\u00a0Sitzung",  // de
        "{}\u00a0sessione",  // it
        "{}\u00a0sessie",  // nl
        "{}\u00a0sessão",  // pt
        "{}\u00a0sessão",  // pt-BR
        "{}회\u00a0플레이",  // ko
        "{}次游玩",  // zh-Hans
        "{}次遊玩",  // zh-Hant
    },
    {  // T_SESSIONS_1
        "{} sessions",  // en
        "{} сессии",  // ru
        "{}回のプレイ",  // ja
        "{}\u00a0sessions",  // fr
        "{}\u00a0sesiones",  // es
        "{}\u00a0Sitzungen",  // de
        "{}\u00a0sessioni",  // it
        "{}\u00a0sessies",  // nl
        "{}\u00a0sessões",  // pt
        "{}\u00a0sessões",  // pt-BR
        "{}회\u00a0플레이",  // ko
        "{}次游玩",  // zh-Hans
        "{}次遊玩",  // zh-Hant
    },
    {  // T_SESSIONS_2
        "{} sessions",  // en
        "{} сессий",  // ru
        "{}回のプレイ",  // ja
        "{}\u00a0sessions",  // fr
        "{}\u00a0sesiones",  // es
        "{}\u00a0Sitzungen",  // de
        "{}\u00a0sessioni",  // it
        "{}\u00a0sessies",  // nl
        "{}\u00a0sessões",  // pt
        "{}\u00a0sessões",  // pt-BR
        "{}회\u00a0플레이",  // ko
        "{}次游玩",  // zh-Hans
        "{}次遊玩",  // zh-Hant
    },
    {  // T_HOURS_SHORT
        "{} h",  // en
        "{}\u00a0ч",  // ru
        "{}時間",  // ja
        "{}\u00a0h",  // fr
        "{}\u00a0h",  // es
        "{}\u00a0Std.",  // de
        "{}\u00a0h",  // it
        "{}\u00a0uur",  // nl
        "{}\u00a0h",  // pt
        "{}\u00a0h",  // pt-BR
        "{}시간",  // ko
        "{}小时",  // zh-Hans
        "{}小時",  // zh-Hant
    },
    {  // T_MINUTES_SHORT
        "{} min",  // en
        "{}\u00a0мин",  // ru
        "{}分",  // ja
        "{}\u00a0min",  // fr
        "{}\u00a0min",  // es
        "{}\u00a0Min.",  // de
        "{}\u00a0min",  // it
        "{}\u00a0min",  // nl
        "{}\u00a0min",  // pt
        "{}\u00a0min",  // pt-BR
        "{}분",  // ko
        "{}分钟",  // zh-Hans
        "{}分鐘",  // zh-Hant
    },
    {  // T_DATE
        "{month} {day}, {year}",  // en
        "{day} {month} {year}",  // ru
        "{year}年{month}{day}日",  // ja
        "{day} {month} {year}",  // fr
        "{day} de {month} de {year}",  // es
        "{day}. {month} {year}",  // de
        "{day} {month} {year}",  // it
        "{day} {month} {year}",  // nl
        "{day} de {month} de {year}",  // pt
        "{day} de {month} de {year}",  // pt-BR
        "{year}년 {month} {day}일",  // ko
        "{year}年{month}{day}日",  // zh-Hans
        "{year}年{month}{day}日",  // zh-Hant
    },
    {  // T_MONTH_1
        "January",  // en
        "января",  // ru
        "1月",  // ja
        "janvier",  // fr
        "enero",  // es
        "Januar",  // de
        "gennaio",  // it
        "januari",  // nl
        "janeiro",  // pt
        "janeiro",  // pt-BR
        "1월",  // ko
        "1月",  // zh-Hans
        "1月",  // zh-Hant
    },
    {  // T_MONTH_2
        "February",  // en
        "февраля",  // ru
        "2月",  // ja
        "février",  // fr
        "febrero",  // es
        "Februar",  // de
        "febbraio",  // it
        "februari",  // nl
        "fevereiro",  // pt
        "fevereiro",  // pt-BR
        "2월",  // ko
        "2月",  // zh-Hans
        "2月",  // zh-Hant
    },
    {  // T_MONTH_3
        "March",  // en
        "марта",  // ru
        "3月",  // ja
        "mars",  // fr
        "marzo",  // es
        "März",  // de
        "marzo",  // it
        "maart",  // nl
        "março",  // pt
        "março",  // pt-BR
        "3월",  // ko
        "3月",  // zh-Hans
        "3月",  // zh-Hant
    },
    {  // T_MONTH_4
        "April",  // en
        "апреля",  // ru
        "4月",  // ja
        "avril",  // fr
        "abril",  // es
        "April",  // de
        "aprile",  // it
        "april",  // nl
        "abril",  // pt
        "abril",  // pt-BR
        "4월",  // ko
        "4月",  // zh-Hans
        "4月",  // zh-Hant
    },
    {  // T_MONTH_5
        "May",  // en
        "мая",  // ru
        "5月",  // ja
        "mai",  // fr
        "mayo",  // es
        "Mai",  // de
        "maggio",  // it
        "mei",  // nl
        "maio",  // pt
        "maio",  // pt-BR
        "5월",  // ko
        "5月",  // zh-Hans
        "5月",  // zh-Hant
    },
    {  // T_MONTH_6
        "June",  // en
        "июня",  // ru
        "6月",  // ja
        "juin",  // fr
        "junio",  // es
        "Juni",  // de
        "giugno",  // it
        "juni",  // nl
        "junho",  // pt
        "junho",  // pt-BR
        "6월",  // ko
        "6月",  // zh-Hans
        "6月",  // zh-Hant
    },
    {  // T_MONTH_7
        "July",  // en
        "июля",  // ru
        "7月",  // ja
        "juillet",  // fr
        "julio",  // es
        "Juli",  // de
        "luglio",  // it
        "juli",  // nl
        "julho",  // pt
        "julho",  // pt-BR
        "7월",  // ko
        "7月",  // zh-Hans
        "7月",  // zh-Hant
    },
    {  // T_MONTH_8
        "August",  // en
        "августа",  // ru
        "8月",  // ja
        "août",  // fr
        "agosto",  // es
        "August",  // de
        "agosto",  // it
        "augustus",  // nl
        "agosto",  // pt
        "agosto",  // pt-BR
        "8월",  // ko
        "8月",  // zh-Hans
        "8月",  // zh-Hant
    },
    {  // T_MONTH_9
        "September",  // en
        "сентября",  // ru
        "9月",  // ja
        "septembre",  // fr
        "septiembre",  // es
        "September",  // de
        "settembre",  // it
        "september",  // nl
        "setembro",  // pt
        "setembro",  // pt-BR
        "9월",  // ko
        "9月",  // zh-Hans
        "9月",  // zh-Hant
    },
    {  // T_MONTH_10
        "October",  // en
        "октября",  // ru
        "10月",  // ja
        "octobre",  // fr
        "octubre",  // es
        "Oktober",  // de
        "ottobre",  // it
        "oktober",  // nl
        "outubro",  // pt
        "outubro",  // pt-BR
        "10월",  // ko
        "10月",  // zh-Hans
        "10月",  // zh-Hant
    },
    {  // T_MONTH_11
        "November",  // en
        "ноября",  // ru
        "11月",  // ja
        "novembre",  // fr
        "noviembre",  // es
        "November",  // de
        "novembre",  // it
        "november",  // nl
        "novembro",  // pt
        "novembro",  // pt-BR
        "11월",  // ko
        "11月",  // zh-Hans
        "11月",  // zh-Hant
    },
    {  // T_MONTH_12
        "December",  // en
        "декабря",  // ru
        "12月",  // ja
        "décembre",  // fr
        "diciembre",  // es
        "Dezember",  // de
        "dicembre",  // it
        "december",  // nl
        "dezembro",  // pt
        "dezembro",  // pt-BR
        "12월",  // ko
        "12月",  // zh-Hans
        "12月",  // zh-Hant
    },
    {  // T_THOUSANDS
        ",",  // en
        "\u00a0",  // ru
        ",",  // ja
        "\u00a0",  // fr
        "\u00a0",  // es
        ".",  // de
        ".",  // it
        ".",  // nl
        "\u00a0",  // pt
        ".",  // pt-BR
        ",",  // ko
        ",",  // zh-Hans
        ",",  // zh-Hant
    },
    {  // T_HELP_LEAD
        "A question, or something isn't working? Write to us.",  // en
        "Вопрос или что-то не работает? Напишите нам.",  // ru
        "ご質問や\u200b不具合が\u200bあれば、\u200bご連絡ください。",  // ja
        "Une question, ou quelque chose ne marche pas ? Écrivez-nous.",  // fr
        "¿Tienes una pregunta o algo no funciona? Escríbenos.",  // es
        "Eine Frage, oder funktioniert etwas nicht? Schreib uns.",  // de
        "Hai una domanda o qualcosa non funziona? Scrivici.",  // it
        "Een vraag, of werkt er iets niet? Stuur ons een bericht.",  // nl
        "Tens alguma dúvida ou algo não funciona? Escreve-nos.",  // pt
        "Tem alguma dúvida ou algo não está funcionando? Escreva para a gente.",  // pt-BR
        "궁금한 점이 있거나 작동하지 않나요? 연락 주세요.",  // ko
        "有疑问，\u200b或者\u200b遇到问题？\u200b请联系我们。",  // zh-Hans
        "有疑問，\u200b或是\u200b遇到問題嗎？\u200b請聯絡我們。",  // zh-Hant
    },
    {  // T_SUPPORT_CHANNEL
        "The #support channel",  // en
        "Канал #support",  // ru
        "#supportチャンネル",  // ja
        "Canal #support",  // fr
        "Canal #support",  // es
        "Kanal #support",  // de
        "Canale #support",  // it
        "Kanaal #support",  // nl
        "Canal #support",  // pt
        "Canal #support",  // pt-BR
        "#support 채널",  // ko
        "#support频道",  // zh-Hans
        "#support頻道",  // zh-Hant
    },
    {  // T_OPEN_SOURCE
        "Open source",  // en
        "Открытый код",  // ru
        "オープンソース",  // ja
        "Open source",  // fr
        "Código abierto",  // es
        "Open Source",  // de
        "Open source",  // it
        "Open source",  // nl
        "Código aberto",  // pt
        "Código aberto",  // pt-BR
        "오픈 소스",  // ko
        "开源",  // zh-Hans
        "開放原始碼",  // zh-Hant
    },
    {  // T_INSTALL_FAILED
        "Couldn't install the tracker",  // en
        "Не удалось установить трекер",  // ru
        "トラッカーを\u200bインストールできませんでした",  // ja
        "Impossible d’installer le suivi",  // fr
        "No se pudo instalar el tracker",  // es
        "Tracker konnte nicht installiert werden",  // de
        "Impossibile installare il tracker",  // it
        "Kan de tracker niet installeren",  // nl
        "Não foi possível instalar o rastreador",  // pt
        "Não foi possível instalar o rastreador",  // pt-BR
        "트래커를 설치할 수 없음",  // ko
        "无法\u200b安装追踪器",  // zh-Hans
        "無法\u200b安裝追蹤器",  // zh-Hant
    },
    {  // T_INSTALL_FAILED_LEAD
        "Check that the SD card has free space, and try again.",  // en
        "Проверьте, что на SD-карте есть место, и попробуйте ещё раз.",  // ru
        "SDカードの\u200b空き容量を\u200b確認して、\u200bもう一度\u200bお試しください。",  // ja
        "Vérifiez qu’il reste de l’espace libre sur la carte SD, puis réessayez.",  // fr
        "Revisa que la tarjeta SD tenga espacio libre y vuelve a intentarlo.",  // es
        "Prüfe, ob auf der SD-Karte genug Platz frei ist, und versuche es erneut.",  // de
        "Controlla che la scheda SD abbia spazio libero e riprova.",  // it
        "Controleer of er genoeg ruimte vrij is op de SD-kaart en probeer het opnieuw.",  // nl
        "Verifica se o cartão SD tem espaço livre e tenta novamente.",  // pt
        "Verifique se o cartão SD tem espaço livre e tente novamente.",  // pt-BR
        "SD 카드에 여유 공간이 있는지 확인한 후 다시 시도하세요.",  // ko
        "请确认\u200bSD卡\u200b有剩余空间，\u200b然后重试。",  // zh-Hans
        "請確認\u200bSD卡\u200b有剩餘空間，\u200b然後再試一次。",  // zh-Hant
    },
    {  // T_REFUSED
        "Couldn't get a code",  // en
        "Не удалось получить код",  // ru
        "コードを取得できませんでした",  // ja
        "Impossible d’obtenir un code",  // fr
        "No se pudo obtener un código",  // es
        "Kein Code erhalten",  // de
        "Impossibile ottenere un codice",  // it
        "Geen code ontvangen",  // nl
        "Não foi possível obter um código",  // pt
        "Não foi possível obter um código",  // pt-BR
        "코드를 받을 수 없음",  // ko
        "无法获取验证码",  // zh-Hans
        "無法取得驗證碼",  // zh-Hant
    },
    {  // T_REFUSED_LEAD
        "Try again in a minute.",  // en
        "Попробуйте ещё раз через минуту.",  // ru
        "1分ほど\u200b待ってから、\u200bもう一度\u200bお試しください。",  // ja
        "Réessayez dans une minute.",  // fr
        "Vuelve a intentarlo en un minuto.",  // es
        "Versuche es in einer Minute erneut.",  // de
        "Riprova tra un minuto.",  // it
        "Probeer het over een minuut opnieuw.",  // nl
        "Tenta novamente daqui a um minuto.",  // pt
        "Tente novamente em um minuto.",  // pt-BR
        "1분 후에 다시 시도하세요.",  // ko
        "请在1分钟后\u200b重试。",  // zh-Hans
        "請在1分鐘後\u200b再試一次。",  // zh-Hant
    },
    {  // T_OFFLINE
        "Can't reach gowithme.club",  // en
        "Нет связи с gowithme.club",  // ru
        "gowithme.clubに接続できません",  // ja
        "Impossible de joindre gowithme.club",  // fr
        "No se puede conectar con gowithme.club",  // es
        "Keine Verbindung zu\u00a0gowithme.club",  // de
        "Impossibile connettersi a gowithme.club",  // it
        "Kan gowithme.club niet bereiken",  // nl
        "Sem ligação ao gowithme.club",  // pt
        "Sem conexão com o gowithme.club",  // pt-BR
        "gowithme.club에 접속할 수 없음",  // ko
        "无法连接到gowithme.club",  // zh-Hans
        "無法連線至gowithme.club",  // zh-Hant
    },
    {  // T_OFFLINE_LEAD
        "Check the console's internet connection. If you block updates through DNS, let gowithme.club through.",  // en
        "Проверьте подключение консоли к интернету. Если обновления заблокированы через DNS, разрешите gowithme.club.",  // ru
        "本体の\u200bインターネット接続を\u200b確認してください。\u200bDNSで\u200bアップデートを\u200bブロックしている\u200b場合は、\u200bgowithme.clubへの\u200b接続を\u200b許可してください。",  // ja
        "Vérifiez la connexion Internet de la console. Si vous bloquez les mises à jour par\u00a0DNS, autorisez gowithme.club.",  // fr
        "Revisa la conexión a internet de la consola. Si bloqueas las actualizaciones por DNS, permite el acceso a gowithme.club.",  // es
        "Prüfe die Internetverbindung der Konsole. Wenn du Updates per\u00a0DNS blockierst, gib gowithme.club frei.",  // de
        "Controlla la connessione a Internet della console. Se blocchi gli aggiornamenti tramite DNS, consenti l’accesso a gowithme.club.",  // it
        "Controleer de internetverbinding van de console. Als je updates via\u00a0DNS blokkeert, laat gowithme.club dan door.",  // nl
        "Verifica a ligação da consola à internet. Se bloqueias as atualizações por DNS, permite o acesso ao gowithme.club.",  // pt
        "Verifique a conexão do console com a internet. Se você bloqueia as atualizações via DNS, libere o acesso ao gowithme.club.",  // pt-BR
        "콘솔의 인터넷 연결을 확인하세요. DNS로 업데이트를 차단했다면 gowithme.club은 허용하세요.",  // ko
        "请检查\u200b主机的\u200b互联网连接。\u200b如果\u200b通过DNS\u200b屏蔽了更新，\u200b请允许\u200b访问gowithme.club。",  // zh-Hans
        "請檢查\u200b主機的\u200b網際網路連線。\u200b若透過DNS\u200b封鎖了更新，\u200b請允許\u200b存取gowithme.club。",  // zh-Hant
    },
    {  // T_SUPPORT_CODE
        "Code for support: {}",  // en
        "Код для поддержки: {}",  // ru
        "エラーコード：{}",  // ja
        "Code pour l’assistance\u00a0: {}",  // fr
        "Código para soporte: {}",  // es
        "Code für den Support: {}",  // de
        "Codice per l’assistenza: {}",  // it
        "Code voor support: {}",  // nl
        "Código para o suporte: {}",  // pt
        "Código para o suporte: {}",  // pt-BR
        "문의용 코드: {}",  // ko
        "错误代码：{}",  // zh-Hans
        "錯誤代碼：{}",  // zh-Hant
    },
    {  // T_REMOVE_TITLE
        "Remove the tracker?",  // en
        "Удалить трекер?",  // ru
        "トラッカーを\u200b削除しますか？",  // ja
        "Supprimer le suivi ?",  // fr
        "¿Eliminar el tracker?",  // es
        "Tracker entfernen?",  // de
        "Rimuovere il tracker?",  // it
        "Tracker verwijderen?",  // nl
        "Remover o rastreador?",  // pt
        "Remover o rastreador?",  // pt-BR
        "트래커를 삭제할까요?",  // ko
        "要卸载\u200b追踪器吗？",  // zh-Hans
        "要移除\u200b追蹤器嗎？",  // zh-Hant
    },
    {  // T_REMOVE_LEAD
        "The console will stop sending games to gowithme.club. The history on your profile stays.",  // en
        "Консоль перестанет отправлять игры на gowithme.club. История в профиле останется.",  // ru
        "この本体から\u200bgowithme.clubへ\u200bゲームが\u200b送信されなくなります。\u200bプロフィールの\u200b履歴は\u200bそのまま残ります。",  // ja
        "La console n’enverra plus vos jeux sur gowithme.club. L’historique de votre profil est conservé.",  // fr
        "La consola dejará de enviar juegos a gowithme.club. El historial de tu perfil se conserva.",  // es
        "Die Konsole sendet keine Spiele mehr an gowithme.club. Die Historie in deinem Profil bleibt erhalten.",  // de
        "La console smetterà di inviare giochi a gowithme.club. La cronologia sul tuo profilo resta.",  // it
        "De console stuurt geen games meer naar gowithme.club. De geschiedenis in je profiel blijft bewaard.",  // nl
        "A consola deixará de enviar jogos para o gowithme.club. O historial no teu perfil mantém-se.",  // pt
        "O console vai parar de enviar jogos para o gowithme.club. O histórico do seu perfil será mantido.",  // pt-BR
        "콘솔이 더 이상 gowithme.club으로 게임을 보내지 않습니다. 프로필의 기록은 그대로 남습니다.",  // ko
        "这台主机\u200b将不再\u200b向gowithme.club\u200b同步游戏。\u200b个人资料中的\u200b历史记录\u200b会保留。",  // zh-Hans
        "這台主機\u200b將不再\u200b向gowithme.club\u200b同步遊戲。\u200b個人檔案中的\u200b歷史紀錄\u200b會保留。",  // zh-Hant
    },
    {  // T_REMOVED_TITLE
        "Tracker removed",  // en
        "Трекер удалён",  // ru
        "トラッカーを\u200b削除しました",  // ja
        "Suivi supprimé",  // fr
        "Tracker eliminado",  // es
        "Tracker entfernt",  // de
        "Tracker rimosso",  // it
        "Tracker verwijderd",  // nl
        "Rastreador removido",  // pt
        "Rastreador removido",  // pt-BR
        "트래커 삭제됨",  // ko
        "追踪器\u200b已卸载",  // zh-Hans
        "追蹤器\u200b已移除",  // zh-Hant
    },
    {  // T_REMOVED_LEAD
        "Open this app again to bring it back.",  // en
        "Чтобы вернуть его, откройте это приложение снова.",  // ru
        "元に戻すには、\u200bこのアプリを\u200bもう一度\u200b開いてください。",  // ja
        "Rouvrez cette application pour le réinstaller.",  // fr
        "Vuelve a abrir esta app para reinstalarlo.",  // es
        "Öffne diese App erneut, um es wieder zu installieren.",  // de
        "Riapri questa app per reinstallarlo.",  // it
        "Open deze app opnieuw om hem weer te installeren.",  // nl
        "Abre esta app outra vez para o reinstalar.",  // pt
        "Abra este app de novo para reinstalá-lo.",  // pt-BR
        "다시 설치하려면 이 앱을 다시 여세요.",  // ko
        "再次打开\u200b本应用\u200b即可恢复。",  // zh-Hans
        "再次開啟\u200b本程式\u200b即可恢復。",  // zh-Hant
    },
    {  // T_WELCOME_LEAD
        "gowithme.club records what you play and for how long, and shows it in your profile on the site.",  // en
        "gowithme.club записывает, во что и сколько вы играете, и показывает это в вашем профиле на сайте.",  // ru
        "gowithme.clubは、\u200bプレイした\u200bゲームと\u200bプレイ時間を\u200b記録し、\u200bサイトの\u200bプロフィールに\u200b表示します。",  // ja
        "gowithme.club enregistre vos jeux et votre temps de jeu, et les affiche dans votre profil sur le site.",  // fr
        "gowithme.club registra a qué juegas y cuánto tiempo, y lo muestra en tu perfil en la web.",  // es
        "gowithme.club erfasst, was und wie lange du spielst, und zeigt alles in deinem Profil auf der Website.",  // de
        "gowithme.club registra a cosa giochi e per quanto tempo, e mostra tutto nel tuo profilo sul sito.",  // it
        "gowithme.club legt vast wat je speelt en hoe lang, en toont het in je profiel op de website.",  // nl
        "gowithme.club regista o que jogas e durante quanto tempo, e mostra tudo no teu perfil no site.",  // pt
        "gowithme.club registra o que você joga e por quanto tempo, e mostra tudo no seu perfil no site.",  // pt-BR
        "gowithme.club은 플레이한 게임과 플레이 시간을 기록하여 사이트의 프로필에 표시합니다.",  // ko
        "gowithme.club\u200b会记录\u200b你玩的游戏\u200b和游戏时长，\u200b并显示在\u200b网站的\u200b个人资料中。",  // zh-Hans
        "gowithme.club\u200b會記錄\u200b你玩的遊戲\u200b和遊戲時數，\u200b並顯示在\u200b網站的\u200b個人檔案中。",  // zh-Hant
    },
    {  // T_STEPS_TITLE
        "Three steps",  // en
        "Три шага",  // ru
        "3つの\u200bステップ",  // ja
        "Trois étapes",  // fr
        "Tres pasos",  // es
        "Drei Schritte",  // de
        "Tre passaggi",  // it
        "Drie stappen",  // nl
        "Três passos",  // pt
        "Três passos",  // pt-BR
        "세 단계",  // ko
        "三个步骤",  // zh-Hans
        "三個步驟",  // zh-Hant
    },
    {  // T_STEP_LINK_TEXT
        "Scan the QR code on the next screen with your phone.",  // en
        "Отсканируйте QR-код телефоном на следующем экране.",  // ru
        "次の画面のQRコードをスマートフォンで読み取ります。",  // ja
        "Scannez ensuite le code QR avec votre téléphone.",  // fr
        "En la siguiente pantalla, escanea el QR con tu teléfono.",  // es
        "Scanne als Nächstes den QR-Code mit dem Smartphone.",  // de
        "Scansiona col telefono il QR della prossima schermata.",  // it
        "Scan de QR-code op het volgende scherm met je telefoon.",  // nl
        "Lê o código QR do ecrã seguinte com o telemóvel.",  // pt
        "Escaneie o código QR da próxima tela com o celular.",  // pt-BR
        "다음 화면의 QR 코드를 스마트폰으로 스캔하세요.",  // ko
        "在下一个画面中用手机扫描QR码。",  // zh-Hans
        "在下一個畫面中用手機掃描QR碼。",  // zh-Hant
    },
    {  // T_STEP_SIGN_IN
        "Sign in",  // en
        "Войдите на сайт",  // ru
        "サイトにログイン",  // ja
        "Connectez-vous",  // fr
        "Inicia sesión",  // es
        "Melde dich an",  // de
        "Accedi",  // it
        "Log in",  // nl
        "Inicia sessão",  // pt
        "Faça login",  // pt-BR
        "로그인하세요",  // ko
        "登录网站",  // zh-Hans
        "登入網站",  // zh-Hant
    },
    {  // T_STEP_SIGN_IN_TEXT
        "With Google, Telegram or Discord.",  // en
        "Через Google, Telegram или Discord.",  // ru
        "Google、Telegram、Discordのアカウントで。",  // ja
        "Avec Google, Telegram ou Discord.",  // fr
        "Con Google, Telegram o Discord.",  // es
        "Mit Google, Telegram oder Discord.",  // de
        "Con Google, Telegram o Discord.",  // it
        "Met Google, Telegram of Discord.",  // nl
        "Com Google, Telegram ou Discord.",  // pt
        "Com Google, Telegram ou Discord.",  // pt-BR
        "Google, Telegram 또는 Discord 계정으로.",  // ko
        "使用Google、Telegram或Discord。",  // zh-Hans
        "使用Google、Telegram或Discord。",  // zh-Hant
    },
    {  // T_STEP_PLAY
        "Play",  // en
        "Играйте",  // ru
        "プレイ",  // ja
        "Jouez",  // fr
        "Juega",  // es
        "Leg los",  // de
        "Gioca",  // it
        "Speel",  // nl
        "Joga",  // pt
        "Jogue",  // pt-BR
        "플레이하세요",  // ko
        "开始游戏",  // zh-Hans
        "開始遊戲",  // zh-Hant
    },
    {  // T_STEP_PLAY_TEXT
        "Games and hours show up in your profile, past years too.",  // en
        "Игры и часы появятся в профиле, прошлые годы тоже.",  // ru
        "ゲームとプレイ時間が、過去の分もプロフィールに表示されます。",  // ja
        "Jeux et heures s’affichent sur votre profil, passé compris.",  // fr
        "Juegos y horas llegan a tu perfil, incluso de años pasados.",  // es
        "Spiele und Stunden landen im Profil, auch frühere Jahre.",  // de
        "Giochi e ore arrivano sul profilo, anche degli anni passati.",  // it
        "Games en uren verschijnen in je profiel, ook van vorige jaren.",  // nl
        "Jogos e horas chegam ao teu perfil, mesmo de anos passados.",  // pt
        "Jogos e horas aparecem no seu perfil, até de anos passados.",  // pt-BR
        "게임과 플레이 시간이 지난 기록까지 프로필에 표시됩니다.",  // ko
        "游戏和游玩时间会显示在个人资料中，包括往年的记录。",  // zh-Hans
        "遊戲和遊玩時間會顯示在個人檔案中，包括往年的紀錄。",  // zh-Hant
    },
    {  // T_WELCOME_TITLE
        "Switch playtime tracker",  // en
        "Трекер игрового времени для Switch",  // ru
        "Switch用\u200bプレイ時間\u200bトラッカー",  // ja
        "Suivi du temps de jeu pour Switch",  // fr
        "Tracker de tiempo de juego para Switch",  // es
        "Spielzeit-Tracker für Switch",  // de
        "Tracker del tempo di gioco per Switch",  // it
        "Speeltijdtracker voor Switch",  // nl
        "Rastreador de tempo de jogo para Switch",  // pt
        "Rastreador de tempo de jogo para Switch",  // pt-BR
        "Switch용 플레이 시간 트래커",  // ko
        "Switch\u200b游戏时长\u200b追踪器",  // zh-Hans
        "Switch\u200b遊戲時數\u200b追蹤器",  // zh-Hant
    },
    {  // T_POINT_BACKGROUND
        "Runs by itself in the background",  // en
        "Работает сам, в фоне",  // ru
        "バックグラウンドで\u200b自動的に\u200b動作",  // ja
        "Fonctionne tout seul en arrière-plan",  // fr
        "Funciona solo en segundo plano",  // es
        "Läuft von selbst im Hintergrund",  // de
        "Funziona da solo in background",  // it
        "Draait vanzelf op de achtergrond",  // nl
        "Funciona sozinho em segundo plano",  // pt
        "Funciona sozinho em segundo plano",  // pt-BR
        "백그라운드에서 자동으로 실행됩니다",  // ko
        "在后台\u200b自动运行",  // zh-Hans
        "在背景\u200b自動執行",  // zh-Hant
    },
    {  // T_POINT_LINK
        "Linking takes a minute",  // en
        "Привязка занимает минуту",  // ru
        "リンクは\u200b1分で\u200b完了",  // ja
        "L’association prend une minute",  // fr
        "La vinculación lleva un minuto",  // es
        "Verknüpfen dauert eine Minute",  // de
        "Il collegamento richiede un minuto",  // it
        "Koppelen duurt een minuut",  // nl
        "A vinculação demora um minuto",  // pt
        "A vinculação leva um minuto",  // pt-BR
        "연결은 1분이면 끝납니다",  // ko
        "关联\u200b只需\u200b一分钟",  // zh-Hans
        "連結\u200b只需\u200b一分鐘",  // zh-Hant
    },
    {  // T_POINT_FREE
        "Free and open source",  // en
        "Бесплатно, код открыт",  // ru
        "無料・\u200bオープンソース",  // ja
        "Gratuit et open source",  // fr
        "Gratis y de código abierto",  // es
        "Kostenlos und Open Source",  // de
        "Gratuito e a codice aperto",  // it
        "Gratis en open source",  // nl
        "Gratuito e de código aberto",  // pt
        "Gratuito e de código aberto",  // pt-BR
        "무료, 오픈 소스",  // ko
        "免费，\u200b开源",  // zh-Hans
        "免費，\u200b開放原始碼",  // zh-Hant
    },
    {  // T_TRACKER_DOWN
        "The tracker isn't running",  // en
        "Трекер не запущен",  // ru
        "トラッカーが\u200b起動していません",  // ja
        "Le suivi n’est pas actif",  // fr
        "El tracker no está en ejecución",  // es
        "Der Tracker läuft nicht",  // de
        "Il tracker non è in esecuzione",  // it
        "De tracker is niet actief",  // nl
        "O rastreador não está em execução",  // pt
        "O rastreador não está em execução",  // pt-BR
        "트래커가 실행 중이 아닙니다",  // ko
        "追踪器\u200b未运行",  // zh-Hans
        "追蹤器\u200b未執行",  // zh-Hant
    },
    {  // T_NOT_COUNTED
        "Nothing is recorded while it is off.",  // en
        "Пока он не запущен, игры не записываются.",  // ru
        "起動していない間は、\u200bゲームは\u200b記録されません。",  // ja
        "Tant qu’il n’est pas lancé, rien n’est enregistré.",  // fr
        "Mientras no esté en marcha, no se registra nada.",  // es
        "Solange er nicht läuft, wird nichts erfasst.",  // de
        "Finché non è in esecuzione, non viene registrato nulla.",  // it
        "Zolang hij niet draait, wordt er niets vastgelegd.",  // nl
        "Enquanto não estiver a funcionar, nada é registado.",  // pt
        "Enquanto ele não estiver em execução, nada é registrado.",  // pt-BR
        "실행되지 않는 동안에는 게임이 기록되지 않습니다.",  // ko
        "未运行时\u200b不会记录\u200b游戏。",  // zh-Hans
        "未執行時\u200b不會記錄\u200b遊戲。",  // zh-Hant
    },
    {  // T_STARTS
        "Open this app again. The tracker starts by itself.",  // en
        "Откройте это приложение ещё раз — трекер запустится сам.",  // ru
        "このアプリを\u200bもう一度\u200b開くと、\u200bトラッカーが\u200b自動で\u200b起動します。",  // ja
        "Rouvrez cette application\u00a0: le suivi se lancera tout seul.",  // fr
        "Vuelve a abrir esta app: el tracker se iniciará solo.",  // es
        "Öffne diese App erneut – der Tracker startet von selbst.",  // de
        "Riapri questa app: il tracker si avvierà da solo.",  // it
        "Open deze app opnieuw – de tracker start vanzelf.",  // nl
        "Abre esta app outra vez: o rastreador arranca sozinho.",  // pt
        "Abra este app de novo: o rastreador inicia sozinho.",  // pt-BR
        "이 앱을 다시 열면 트래커가 자동으로 실행됩니다.",  // ko
        "再次打开\u200b本应用，\u200b追踪器\u200b会自动启动。",  // zh-Hans
        "再次開啟\u200b本程式，\u200b追蹤器\u200b會自動啟動。",  // zh-Hant
    },
    {  // T_RUNS_BACKGROUND
        "Runs in the background. You can close this app",  // en
        "Работает в фоне — приложение можно закрыть",  // ru
        "バックグラウンドで\u200b動作中。\u200bアプリは\u200b終了できます",  // ja
        "Actif en arrière-plan : vous pouvez fermer l’application",  // fr
        "Funciona en segundo plano: puedes cerrar la aplicación",  // es
        "Läuft im Hintergrund – du kannst die App schließen",  // de
        "Funziona in background: puoi chiudere questa app",  // it
        "Draait op de achtergrond – je kunt deze app sluiten",  // nl
        "Funciona em segundo plano: podes fechar a aplicação",  // pt
        "Funciona em segundo plano: você pode fechar o app",  // pt-BR
        "백그라운드에서 실행 중. 앱은 닫아도 됩니다",  // ko
        "正在\u200b后台运行，\u200b可以关闭\u200b此应用",  // zh-Hans
        "正在\u200b背景執行，\u200b可以關閉\u200b此應用程式",  // zh-Hant
    },
    {  // T_RUNS_YOUR_PROFILE
        "Games and hours will show up in your gowithme.club profile.",  // en
        "Игры и часы появятся в вашем профиле на gowithme.club.",  // ru
        "ゲームと\u200bプレイ時間が\u200bgowithme.clubの\u200bプロフィールに\u200b表示されます。",  // ja
        "Les jeux et les heures apparaîtront dans votre profil gowithme.club.",  // fr
        "Los juegos y las horas aparecerán en tu perfil de gowithme.club.",  // es
        "Spiele und Stunden erscheinen in deinem Profil auf gowithme.club.",  // de
        "Giochi e ore compariranno nel tuo profilo gowithme.club.",  // it
        "Games en uren verschijnen in je profiel op gowithme.club.",  // nl
        "Os jogos e as horas vão aparecer no teu perfil no gowithme.club.",  // pt
        "Os jogos e as horas vão aparecer no seu perfil no gowithme.club.",  // pt-BR
        "게임과 플레이 시간이 gowithme.club 프로필에 표시됩니다.",  // ko
        "游戏\u200b和时长\u200b会显示在\u200bgowithme.club上的\u200b个人资料中。",  // zh-Hans
        "遊戲\u200b和時數\u200b會顯示在\u200bgowithme.club上的\u200b個人檔案中。",  // zh-Hant
    },
    {  // T_YOUR_PROFILE
        "Your profile",  // en
        "Ваш профиль",  // ru
        "あなたのプロフィール",  // ja
        "Votre profil",  // fr
        "Tu perfil",  // es
        "Dein Profil",  // de
        "Il tuo profilo",  // it
        "Je profiel",  // nl
        "O teu perfil",  // pt
        "Seu perfil",  // pt-BR
        "내 프로필",  // ko
        "我的个人资料",  // zh-Hans
        "我的個人檔案",  // zh-Hant
    },
    {  // T_RECORDED_HERE
        "recorded on this console",  // en
        "записано с этой консоли",  // ru
        "この本体での記録",  // ja
        "enregistrés sur cette console",  // fr
        "registrados en esta consola",  // es
        "auf dieser Konsole erfasst",  // de
        "registrati su questa console",  // it
        "vastgelegd op deze console",  // nl
        "registados nesta consola",  // pt
        "registrados neste console",  // pt-BR
        "이 콘솔에서 기록됨",  // ko
        "这台主机的记录",  // zh-Hans
        "這台主機的紀錄",  // zh-Hant
    },
    {  // T_UPDATE_TO
        "Update to {}",  // en
        "Обновить до {}",  // ru
        "{}にアップデート",  // ja
        "Mettre à jour vers {}",  // fr
        "Actualizar a {}",  // es
        "Update auf {}",  // de
        "Aggiorna alla {}",  // it
        "Bijwerken naar {}",  // nl
        "Atualizar para {}",  // pt
        "Atualizar para {}",  // pt-BR
        "{} 업데이트",  // ko
        "更新至{}",  // zh-Hans
        "更新至{}",  // zh-Hant
    },
    {  // T_STAT_HOURS_0
        "hour",  // en
        "час",  // ru
        "時間",  // ja
        "heure",  // fr
        "hora",  // es
        "Stunde",  // de
        "ora",  // it
        "uur",  // nl
        "hora",  // pt
        "hora",  // pt-BR
        "시간",  // ko
        "小时",  // zh-Hans
        "小時",  // zh-Hant
    },
    {  // T_STAT_HOURS_1
        "hours",  // en
        "часа",  // ru
        "時間",  // ja
        "heures",  // fr
        "horas",  // es
        "Stunden",  // de
        "ore",  // it
        "uur",  // nl
        "horas",  // pt
        "horas",  // pt-BR
        "시간",  // ko
        "小时",  // zh-Hans
        "小時",  // zh-Hant
    },
    {  // T_STAT_HOURS_2
        "hours",  // en
        "часов",  // ru
        "時間",  // ja
        "heures",  // fr
        "horas",  // es
        "Stunden",  // de
        "ore",  // it
        "uur",  // nl
        "horas",  // pt
        "horas",  // pt-BR
        "시간",  // ko
        "小时",  // zh-Hans
        "小時",  // zh-Hant
    },
    {  // T_STAT_GAMES_0
        "game",  // en
        "игра",  // ru
        "ゲーム",  // ja
        "jeu",  // fr
        "juego",  // es
        "Spiel",  // de
        "gioco",  // it
        "game",  // nl
        "jogo",  // pt
        "jogo",  // pt-BR
        "게임",  // ko
        "游戏",  // zh-Hans
        "遊戲",  // zh-Hant
    },
    {  // T_STAT_GAMES_1
        "games",  // en
        "игры",  // ru
        "ゲーム",  // ja
        "jeux",  // fr
        "juegos",  // es
        "Spiele",  // de
        "giochi",  // it
        "games",  // nl
        "jogos",  // pt
        "jogos",  // pt-BR
        "게임",  // ko
        "游戏",  // zh-Hans
        "遊戲",  // zh-Hant
    },
    {  // T_STAT_GAMES_2
        "games",  // en
        "игр",  // ru
        "ゲーム",  // ja
        "jeux",  // fr
        "juegos",  // es
        "Spiele",  // de
        "giochi",  // it
        "games",  // nl
        "jogos",  // pt
        "jogos",  // pt-BR
        "게임",  // ko
        "游戏",  // zh-Hans
        "遊戲",  // zh-Hant
    },
};
static_assert(sizeof(kTexts) / sizeof(kTexts[0]) == T_COUNT, "one row per string");

}  // namespace app
