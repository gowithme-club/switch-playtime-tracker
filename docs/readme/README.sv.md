<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: hela din spelhistorik i en profil, från moddade PS5-, PS3- och Switch-konsoler och officiella PlayStation-, Steam-, Xbox- och Nintendo-konton" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <a href="README.ja.md" lang="ja">日本語</a> ·
  <a href="README.fr.md" lang="fr">Français</a> ·
  <a href="README.es.md" lang="es">Español</a> ·
  <a href="README.de.md" lang="de">Deutsch</a> ·
  <a href="README.it.md" lang="it">Italiano</a> ·
  <a href="README.nl.md" lang="nl">Nederlands</a> ·
  <a href="README.pt.md" lang="pt">Português (Portugal)</a> ·
  <a href="README.ko.md" lang="ko">한국어</a> ·
  <a href="README.zh-Hant.md" lang="zh-Hant">繁體中文</a> ·
  <a href="README.zh-Hans.md" lang="zh-Hans">简体中文</a> ·
  <a href="README.fi.md" lang="fi">Suomi</a> ·
  <b>Svenska</b> ·
  <a href="README.da.md" lang="da">Dansk</a> ·
  <a href="README.nb.md" lang="nb">Norsk</a> ·
  <a href="README.pl.md" lang="pl">Polski</a> ·
  <a href="README.pt-BR.md" lang="pt-BR">Português (Brasil)</a> ·
  <a href="README.tr.md" lang="tr">Türkçe</a> ·
  <a href="README.cs.md" lang="cs">Čeština</a> ·
  <a href="README.hu.md" lang="hu">Magyar</a> ·
  <a href="README.el.md" lang="el">Ελληνικά</a> ·
  <a href="README.ro.md" lang="ro">Română</a> ·
  <a href="README.th.md" lang="th">ไทย</a> ·
  <a href="README.vi.md" lang="vi">Tiếng Việt</a> ·
  <a href="README.id.md" lang="id">Bahasa Indonesia</a> ·
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Senaste versionen" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch med Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT-licens" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Homebrew med öppen källkod som spårar speltiden på en moddad Nintendo Switch
med Atmosphere CFW. Den registrerar speltid, spelpass och spelade timmar i
varje spel och synkar dem till din profil på
[gowithme.club](https://gowithme.club). Nintendo Switch Online behövs inte. En
enda installationsapp sätter upp allt och länkar konsolen med en QR-kod.

**Krav:** en Nintendo Switch med Atmosphere och homebrew-menyn, ett sätt att lägga en fil på SD-kortet (kortläsare eller FTP) och ett gratis konto på gowithme.club.<br>
**Testad på:** systemprogramvara 19.0.0–23.5.0 med Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="En profil på gowithme.club med sina Switch-spel: 196 timmars speltid och antal spelade timmar i varje spel" width="100%">
</p>

## Funktioner

**På konsolen**

- Registrerar varje spelsession: start, slut och längd.
- Laddar upp historiken från före installationen.
- Lägger bara till spelen från den användare du väljer.
- Visar din speltid efter varje spel, med Ultrahand-overlayen.
- Fyller i dagar som spelats offline.
- Stöder 13 språk.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="Aviseringen på konsolen efter ett spel: spelets namn, sessionens längd och den totala tiden" width="100%">
</p>

**På din gowithme.club-profil**

- Timmar per spel och alla sessioner dag för dag.
- Livestatus ”spelar nu”.
- Statistik: aktivitetskalender, rekord, timmar per plattform.
- En profil för Switch, PlayStation, Xbox, Steam och pc.
- Vecko- och månadsrapporter.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Samma profils statistik för Switch: timmar och spel, en aktivitetskalender, rekord och timmar per månad" width="100%">
</p>

## Installation

1. Ladda ned `gowithme.club_v<version>.nro` från
   [den senaste versionen](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   och lägg den i mappen `switch` på SD-kortet.
2. Öppna homebrew-menyn (Album, eller valfritt spel som du startar medan du
   håller in R) och starta **gowithme.club**. Installationsappen installerar
   modulen, startar den utan omstart och visar en sexsiffrig kod med en QR-kod.
3. Skanna QR-koden med mobilen eller ange koden på
   [gowithme.club/switch](https://gowithme.club/switch). Logga in med Google,
   Telegram eller Discord; ett nytt konto skapas första gången du loggar in.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="Installationsappen på konsolen: ”Link this console”, en sexsiffrig kod och en QR-kod" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="Installationsappen efter länkningen: en QR-kod till profilen" width="49%">
</p>

Ingen konfigurationsfil att skriva. Uppdatera genom att öppna
installationsappen: finns det en nyare version laddar appen själv ner den från
GitHub och ersätter modulen på plats. En version som är äldre än 1.5.0
uppdateras manuellt: lägg den nya `gowithme.club_v<version>.nro` i mappen
`switch` och öppna den. Modulen loggar till `config/gowithme.club/log.txt` på
SD-kortet.

## Vanliga frågor

**Hur spårar jag speltid på en moddad Switch?**
Öppna installationsappen och länka konsolen med koden som visas. Spelpass och
timmar visas sedan på din profil.

**Behöver jag Nintendo Switch Online?**
Nej. Den läser konsolens spellogg och kontaktar inte Nintendos tjänster.

**Räknas spel som spelades innan den installerades?**
Ja. Vid första körningen laddar den upp historiken över spelstarter som finns
i konsolens spellogg.

**Vad skiljer den från NX Activity Log?**
NX Activity Log visar konsolens spellogg på själva konsolen. Det här
programmet läser samma logg och skickar den till din profil på gowithme.club,
där timmarna finns på webben bredvid dina andra konsoler och konton.

**Flera personer delar på en Switch. Är det ett problem?**
En Switch länkas till en enda profil på gowithme.club. När du länkar den väljer
du din användare, och bara den användarens spel läggs till. De andra användarna
kan läggas till i samma profil i dina kontoinställningar.

**Fungerar den offline?**
Ja. Dagar utan internet skickas från loggen när konsolen är online igen.

**Hur stänger jag av den?**
Stäng av `gowithme.club` under **Sysmodules** i overlayen (Ultrahand eller
Tesla).

**Är den installerad? Körs den?**
Öppna installationsappen igen: där ser du om modulen körs och om konsolen är
länkad. Den syns också under Sysmodules i overlayen.

**Vad skickas?**
Spelets title ID och namn, start- och sluttider för spelpassen, speltid och
konsolprofilens smeknamn.

**Hur tar jag bort den?**
Öppna installationsappen, tryck på Y för Settings och välj sedan **Remove the tracker**.
Om du vill ta bort länkningen kopplar du från konsolen i dina inställningar på
gowithme.club.

**Jag har en omoddad Switch.**
En omoddad Switch länkas på gowithme.club med vänkod (Friend Code), utan
homebrew.

## Bygga från källkod

Du behöver [devkitPro](https://devkitpro.org) med `switch-libjson-c` och `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Andra plattformar

- **Moddade konsoler:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Officiella konton:** PlayStation · Steam · Xbox · Nintendo · Discord, på [gowithme.club](https://gowithme.club)

## Support

[Support på Telegram](https://t.me/gowithme_club_support) ·
[Issues på GitHub](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
pull requests är välkomna.

## Licens

[MIT](../../LICENSE).

Inofficiell homebrew, inte ansluten till eller godkänd av Nintendo. Nintendo
Switch är ett varumärke som tillhör Nintendo.
