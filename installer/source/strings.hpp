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
    T_MODULE_MISSING,
    T_MODULE_RUNNING,
    T_MODULE_STOPPED,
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
    T_LINKED_LEAD,
    T_LINKED_LEAD_SITE,
    T_LINKED_STOPPED,
    T_PROFILE_CAPTION,
    T_HISTORY_SOON,
    T_HISTORY_LOADED,
    T_HISTORY_LOADING,
    T_HISTORY_REACHED,
    T_CLOSE_HINT,
    T_OVERLAY_HINT,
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
    T_WELCOME_HISTORY,
    T_WELCOME_PROFILE,
    T_WELCOME_LEAD,
    T_WELCOME_PLATFORMS,
    T_STEPS_TITLE,
    T_STEP_LINK_TEXT,
    T_STEP_SIGN_IN,
    T_STEP_SIGN_IN_TEXT,
    T_STEP_PLAY,
    T_STEP_PLAY_TEXT,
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
        "Remove the sysmodule",  // en
        "Удалить sysmodule",  // ru
        "sysmoduleを削除",  // ja
        "Supprimer le sysmodule",  // fr
        "Eliminar el sysmodule",  // es
        "Sysmodule entfernen",  // de
        "Rimuovi il sysmodule",  // it
        "Sysmodule verwijderen",  // nl
        "Remover o sysmodule",  // pt
        "Remover o sysmodule",  // pt-BR
        "sysmodule 삭제",  // ko
        "移除sysmodule",  // zh-Hans
        "移除sysmodule",  // zh-Hant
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
    {  // T_MODULE_MISSING
        "The sysmodule is not installed",  // en
        "Sysmodule не установлен",  // ru
        "sysmodule未インストール",  // ja
        "Le sysmodule n’est pas installé",  // fr
        "El sysmodule no está instalado",  // es
        "Sysmodule nicht installiert",  // de
        "Il sysmodule non è installato",  // it
        "Sysmodule niet geïnstalleerd",  // nl
        "O sysmodule não está instalado",  // pt
        "O sysmodule não está instalado",  // pt-BR
        "sysmodule이 설치되지 않음",  // ko
        "sysmodule未安装",  // zh-Hans
        "sysmodule未安裝",  // zh-Hant
    },
    {  // T_MODULE_RUNNING
        "Sysmodule {} is running",  // en
        "Sysmodule {} работает",  // ru
        "sysmodule {}が動作中",  // ja
        "Sysmodule {} actif",  // fr
        "Sysmodule {} en ejecución",  // es
        "Sysmodule {} läuft",  // de
        "Sysmodule {} in esecuzione",  // it
        "Sysmodule {} is actief",  // nl
        "Sysmodule {} em execução",  // pt
        "Sysmodule {} em execução",  // pt-BR
        "sysmodule {} 실행 중",  // ko
        "sysmodule {}正在运行",  // zh-Hans
        "sysmodule {}執行中",  // zh-Hant
    },
    {  // T_MODULE_STOPPED
        "Sysmodule {} is not running",  // en
        "Sysmodule {} не запущен",  // ru
        "sysmodule {}が動作していません",  // ja
        "Sysmodule {} inactif",  // fr
        "Sysmodule {} detenido",  // es
        "Sysmodule {} läuft nicht",  // de
        "Sysmodule {} non avviato",  // it
        "Sysmodule {} is niet actief",  // nl
        "Sysmodule {} parado",  // pt
        "Sysmodule {} parado",  // pt-BR
        "sysmodule {} 실행되지 않음",  // ko
        "sysmodule {}未运行",  // zh-Hans
        "sysmodule {}未執行",  // zh-Hant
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
        "Installing the sysmodule…",  // en
        "Устанавливаем sysmodule…",  // ru
        "sysmoduleをインストール中…",  // ja
        "Installation du sysmodule…",  // fr
        "Instalando el sysmodule…",  // es
        "Sysmodule wird installiert\u00a0…",  // de
        "Installazione del sysmodule…",  // it
        "Sysmodule wordt geïnstalleerd…",  // nl
        "A instalar o sysmodule…",  // pt
        "Instalando o sysmodule…",  // pt-BR
        "sysmodule 설치 중…",  // ko
        "正在安装sysmodule…",  // zh-Hans
        "正在安裝sysmodule…",  // zh-Hant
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
    {  // T_LINKED_LEAD
        "The sysmodule runs in the background: games and hours go to the profile",  // en
        "Sysmodule работает в фоне: игры и часы загружаются в профиль",  // ru
        "sysmoduleがバックグラウンドで、ゲームとプレイ時間をプロフィールへ",  // ja
        "Le sysmodule tourne en arrière-plan\u00a0: jeux et heures vers le profil",  // fr
        "En segundo plano, el sysmodule envía juegos y horas al perfil",  // es
        "Das sysmodule läuft im Hintergrund: Spiele und Stunden ins Profil",  // de
        "In background, il sysmodule invia giochi e ore al profilo",  // it
        "De sysmodule draait op de achtergrond: games en uren naar je profiel",  // nl
        "Em segundo plano, o sysmodule envia jogos e horas ao perfil",  // pt
        "Em segundo plano, o sysmodule envia jogos e horas ao perfil",  // pt-BR
        "sysmodule이 백그라운드에서 게임과 플레이 시간을 프로필로",  // ko
        "sysmodule在后台运行：游戏和游玩时间会同步到个人资料",  // zh-Hans
        "sysmodule在背景執行：遊戲和遊玩時間會同步至個人檔案",  // zh-Hant
    },
    {  // T_LINKED_LEAD_SITE
        "The sysmodule runs in the background: games and hours go to your gowithme.club profile.",  // en
        "Sysmodule работает в фоне: игры и часы загружаются в ваш профиль на gowithme.club",  // ru
        "sysmoduleが\u200bバックグラウンドで、\u200bゲームと\u200bプレイ時間を\u200bgowithme.clubの\u200bプロフィールへ\u200b送ります。",  // ja
        "Le sysmodule tourne en arrière-plan\u00a0: vos jeux et vos heures sont envoyés sur votre profil gowithme.club.",  // fr
        "En segundo plano, el sysmodule envía juegos y horas a tu perfil de gowithme.club.",  // es
        "Das sysmodule läuft im Hintergrund: Spiele und Stunden landen in deinem Profil auf gowithme.club.",  // de
        "In background, il sysmodule invia giochi e ore al tuo profilo su gowithme.club.",  // it
        "De sysmodule draait op de achtergrond: games en uren gaan naar je profiel op gowithme.club.",  // nl
        "Em segundo plano, o sysmodule envia jogos e horas ao teu perfil no gowithme.club.",  // pt
        "Em segundo plano, o sysmodule envia jogos e horas ao seu perfil no gowithme.club.",  // pt-BR
        "sysmodule이 백그라운드에서 게임과 플레이 시간을 gowithme.club 프로필로 보냅니다.",  // ko
        "sysmodule\u200b在后台运行：\u200b游戏和游玩时间\u200b会同步到\u200bgowithme.club上的\u200b个人资料。",  // zh-Hans
        "sysmodule\u200b在背景執行：\u200b遊戲和遊玩時間\u200b會同步至\u200bgowithme.club上的\u200b個人檔案。",  // zh-Hant
    },
    {  // T_LINKED_STOPPED
        "The sysmodule isn't running: open this app again and it will start it.",  // en
        "Sysmodule не запущен: откройте это приложение ещё раз, и оно его запустит.",  // ru
        "sysmoduleが\u200b動作していません。\u200bこのアプリを\u200bもう一度\u200b開くと\u200b起動します。",  // ja
        "Le sysmodule n’est pas actif\u00a0: rouvrez cette application pour le relancer.",  // fr
        "El sysmodule no está en ejecución: vuelve a abrir esta app para iniciarlo.",  // es
        "Das sysmodule läuft nicht. Öffne diese App erneut, um es zu starten.",  // de
        "Il sysmodule non è in esecuzione: riapri questa app per avviarlo.",  // it
        "De sysmodule is niet actief. Open deze app opnieuw om hem te starten.",  // nl
        "O sysmodule não está em execução: abre esta app outra vez para o iniciar.",  // pt
        "O sysmodule não está em execução: abra este app de novo para iniciá-lo.",  // pt-BR
        "sysmodule이 실행 중이 아닙니다. 이 앱을 다시 열면 실행됩니다.",  // ko
        "sysmodule\u200b未运行：\u200b再次打开\u200b本应用\u200b即可启动。",  // zh-Hans
        "sysmodule\u200b未執行：\u200b再次開啟\u200b本程式\u200b即可啟動。",  // zh-Hant
    },
    {  // T_PROFILE_CAPTION
        "profile on gowithme.club",  // en
        "профиль на gowithme.club",  // ru
        "gowithme.clubのプロフィール",  // ja
        "profil sur gowithme.club",  // fr
        "perfil en gowithme.club",  // es
        "Profil auf gowithme.club",  // de
        "profilo su gowithme.club",  // it
        "profiel op gowithme.club",  // nl
        "perfil no gowithme.club",  // pt
        "perfil no gowithme.club",  // pt-BR
        "gowithme.club 프로필",  // ko
        "gowithme.club个人资料",  // zh-Hans
        "gowithme.club個人檔案",  // zh-Hant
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
    {  // T_CLOSE_HINT
        "You can close this app: the sysmodule loads the history on its own.",  // en
        "Приложение можно закрыть: sysmodule загрузит историю сам.",  // ru
        "このアプリを閉じても、sysmoduleが履歴の送信を続けます。",  // ja
        "Vous pouvez fermer l’application\u00a0: le sysmodule s’occupe du reste.",  // fr
        "Puedes cerrar esta app: el sysmodule cargará el historial por sí solo.",  // es
        "Du kannst die App schließen: Das sysmodule lädt die Historie selbst.",  // de
        "Puoi chiudere questa app: il sysmodule caricherà la cronologia da solo.",  // it
        "Je kunt deze app sluiten: de sysmodule laadt de geschiedenis zelf.",  // nl
        "Podes fechar esta app: o sysmodule carrega o historial sozinho.",  // pt
        "Você pode fechar este app: o sysmodule carrega o histórico sozinho.",  // pt-BR
        "이 앱은 닫아도 됩니다. 기록은 sysmodule이 알아서 전송합니다.",  // ko
        "可以关闭本应用，sysmodule会自行上传游玩记录。",  // zh-Hans
        "可以關閉本程式，sysmodule會自行上傳遊玩紀錄。",  // zh-Hant
    },
    {  // T_OVERLAY_HINT
        "Sysmodules in the overlay",  // en
        "Sysmodules в оверлее",  // ru
        "オーバーレイのSysmodules",  // ja
        "Sysmodules dans l’overlay",  // fr
        "Sysmodules en el overlay",  // es
        "Sysmodules im Overlay",  // de
        "Sysmodules nell’overlay",  // it
        "Sysmodules in de overlay",  // nl
        "Sysmodules no overlay",  // pt
        "Sysmodules no overlay",  // pt-BR
        "오버레이의 Sysmodules",  // ko
        "插件中的Sysmodules",  // zh-Hans
        "外掛中的Sysmodules",  // zh-Hant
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
        "Got a question, or something isn't working? Write to us, we're happy to help.",  // en
        "Есть вопрос или что-то не работает? Пишите — с радостью поможем.",  // ru
        "ご質問や\u200b不具合が\u200bあれば、\u200bお気軽に\u200bご連絡ください。",  // ja
        "Une question ou un souci\u00a0? Écrivez-nous, nous serons ravis de vous aider.",  // fr
        "¿Tienes alguna duda o algo no funciona? Escríbenos, te ayudaremos encantados.",  // es
        "Eine Frage oder klappt etwas nicht? Schreib uns, wir helfen gern.",  // de
        "Hai una domanda o qualcosa non funziona? Scrivici, saremo felici di aiutarti.",  // it
        "Een vraag of werkt iets niet? Stuur ons een bericht, we helpen graag.",  // nl
        "Tens dúvidas ou algo não funciona? Escreve-nos, teremos gosto em ajudar.",  // pt
        "Tem dúvidas ou algo não funciona? Fale conosco, teremos prazer em ajudar.",  // pt-BR
        "궁금한 점이나 문제가 있나요? 편하게 문의해 주세요. 기꺼이 도와드릴게요.",  // ko
        "有疑问或遇到问题？\u200b欢迎联系我们，\u200b我们很乐意帮忙。",  // zh-Hans
        "有疑問或遇到問題？\u200b歡迎聯絡我們，\u200b我們很樂意協助。",  // zh-Hant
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
        "Couldn't install the sysmodule",  // en
        "Не удалось установить sysmodule",  // ru
        "sysmoduleをインストールできませんでした",  // ja
        "Impossible d’installer le sysmodule",  // fr
        "No se pudo instalar el sysmodule",  // es
        "Sysmodule konnte nicht installiert werden",  // de
        "Impossibile installare il sysmodule",  // it
        "Sysmodule installeren mislukt",  // nl
        "Não foi possível instalar o sysmodule",  // pt
        "Não foi possível instalar o sysmodule",  // pt-BR
        "sysmodule을 설치하지 못했습니다",  // ko
        "无法安装sysmodule",  // zh-Hans
        "無法安裝sysmodule",  // zh-Hant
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
        "Remove the sysmodule?",  // en
        "Удалить sysmodule?",  // ru
        "sysmoduleを削除しますか？",  // ja
        "Supprimer le sysmodule\u00a0?",  // fr
        "¿Eliminar el sysmodule?",  // es
        "Sysmodule entfernen?",  // de
        "Rimuovere il sysmodule?",  // it
        "Sysmodule verwijderen?",  // nl
        "Remover o sysmodule?",  // pt
        "Remover o sysmodule?",  // pt-BR
        "sysmodule을 삭제할까요?",  // ko
        "要移除sysmodule吗？",  // zh-Hans
        "要移除sysmodule嗎？",  // zh-Hant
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
        "Sysmodule removed",  // en
        "Sysmodule удалён",  // ru
        "sysmoduleを削除しました",  // ja
        "Sysmodule supprimé",  // fr
        "Sysmodule eliminado",  // es
        "Sysmodule entfernt",  // de
        "Sysmodule rimosso",  // it
        "Sysmodule verwijderd",  // nl
        "Sysmodule removido",  // pt
        "Sysmodule removido",  // pt-BR
        "sysmodule 삭제됨",  // ko
        "sysmodule已移除",  // zh-Hans
        "sysmodule已移除",  // zh-Hant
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
    {  // T_WELCOME_HISTORY
        "Your whole gaming history.",  // en
        "Вся ваша игровая история.",  // ru
        "すべてのゲーム履歴。",  // ja
        "Tout votre historique de jeu.",  // fr
        "Todo tu historial de juego.",  // es
        "Deine ganze Gaming-Geschichte.",  // de
        "Tutta la tua storia di gioco.",  // it
        "Je hele gamegeschiedenis.",  // nl
        "Todo o teu historial de jogos.",  // pt
        "Todo o seu histórico de jogos.",  // pt-BR
        "모든 게임 기록.",  // ko
        "全部游戏历程。",  // zh-Hans
        "所有遊戲歷程。",  // zh-Hant
    },
    {  // T_WELCOME_PROFILE
        "In one profile.",  // en
        "В одном профиле.",  // ru
        "ひとつのプロフィールに。",  // ja
        "Dans un seul profil.",  // fr
        "En un solo perfil.",  // es
        "In einem Profil.",  // de
        "In un unico profilo.",  // it
        "In één profiel.",  // nl
        "Num só perfil.",  // pt
        "Em um só perfil.",  // pt-BR
        "하나의 프로필에.",  // ko
        "尽在一份个人资料。",  // zh-Hans
        "盡在一份個人檔案。",  // zh-Hant
    },
    {  // T_WELCOME_LEAD
        "Free cross-platform game tracker.",  // en
        "Бесплатный кросс-платформенный трекер игровой статистики.",  // ru
        "クロスプラットフォームの無料ゲームトラッカー。",  // ja
        "Suivi de jeux multiplateforme gratuit.",  // fr
        "Tracker de juegos gratuito y multiplataforma.",  // es
        "Kostenloser plattformübergreifender Spiele-Tracker.",  // de
        "Tracker di gioco gratuito e multipiattaforma.",  // it
        "Gratis gametracker voor alle platforms.",  // nl
        "Estatísticas de jogos gratuitas e multiplataforma.",  // pt
        "Estatísticas de jogos gratuitas e multiplataforma.",  // pt-BR
        "무료 크로스 플랫폼 게임 트래커.",  // ko
        "免费跨平台游戏追踪器。",  // zh-Hans
        "免費跨平台遊戲追蹤器。",  // zh-Hant
    },
    {  // T_WELCOME_PLATFORMS
        "PlayStation, Steam, Xbox, Nintendo and jailbroken consoles",  // en
        "PlayStation, Steam, Xbox, Nintendo и прошитые консоли",  // ru
        "PlayStation、Steam、Xbox、Nintendo、改造機",  // ja
        "PlayStation, Steam, Xbox, Nintendo et consoles hackées",  // fr
        "PlayStation, Steam, Xbox, Nintendo y consolas hackeadas",  // es
        "PlayStation, Steam, Xbox, Nintendo und gemoddete Konsolen",  // de
        "PlayStation, Steam, Xbox, Nintendo e console modificate",  // it
        "PlayStation, Steam, Xbox, Nintendo en gemodde consoles",  // nl
        "PlayStation, Steam, Xbox, Nintendo e consolas desbloqueadas",  // pt
        "PlayStation, Steam, Xbox, Nintendo e consoles desbloqueados",  // pt-BR
        "PlayStation, Steam, Xbox, Nintendo 및 커펌 콘솔",  // ko
        "PlayStation、Steam、Xbox、Nintendo和破解主机",  // zh-Hans
        "PlayStation、Steam、Xbox、Nintendo和破解主機",  // zh-Hant
    },
    {  // T_STEPS_TITLE
        "Three steps. The rest runs itself.",  // en
        "Три шага — дальше всё само.",  // ru
        "3ステップで、あとは自動",  // ja
        "Trois étapes. Le reste se fait tout seul.",  // fr
        "Tres pasos. El resto es automático.",  // es
        "Drei Schritte. Der Rest läuft von selbst.",  // de
        "Tre passi. Il resto è automatico.",  // it
        "Drie stappen. De rest gaat vanzelf.",  // nl
        "Três passos. O resto é automático.",  // pt
        "Três passos. O resto é automático.",  // pt-BR
        "단 세 단계. 나머지는 자동으로 진행됩니다.",  // ko
        "只需三步，其余全自动",  // zh-Hans
        "只需三步，其餘全自動",  // zh-Hant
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
};
static_assert(sizeof(kTexts) / sizeof(kTexts[0]) == T_COUNT, "one row per string");

}  // namespace app
