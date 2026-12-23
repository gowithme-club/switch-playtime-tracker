<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: hele din spilhistorik i én profil, fra moddede PS5-, PS3- og Switch-konsoller og officielle PlayStation-, Steam-, Xbox- og Nintendo-konti" width="100%"></a>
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
  <a href="README.sv.md" lang="sv">Svenska</a> ·
  <b>Dansk</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Seneste udgivelse" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch med Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT-licens" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

En homebrew-tracker med åben kildekode, der holder styr på spilletiden på en
moddet Nintendo Switch med Atmosphere CFW. Den registrerer spilletid,
spilsessioner og antal spillede timer i hvert spil og synkroniserer dem med din
profil på [gowithme.club](https://gowithme.club). Det kræver ikke Nintendo
Switch Online. Et enkelt installationsprogram sætter det hele op og tilknytter
konsollen med en QR-kode.

**Kræver:** en Nintendo Switch med Atmosphere og homebrew-menuen, en måde at lægge en fil på SD-kortet (kortlæser eller FTP) og en gratis konto på gowithme.club.<br>
**Testet på:** firmware 19.0.0–23.5.0 med Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="En profil på gowithme.club med sine Switch-spil: 196 timers spilletid og antal spillede timer i hvert spil" width="100%">
</p>

## Funktioner

**På konsollen**

- Registrerer hver spilsession: start, slut og længde.
- Uploader historikken fra før installationen.
- Tilføjer kun spillene fra den bruger, du vælger.
- Viser din spilletid efter hvert spil, med Ultrahand-overlayet.
- Indhenter dage spillet offline.
- Understøtter 13 sprog.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="Notifikationen på konsollen efter et spil: spillets navn, sessionens længde og den samlede tid" width="100%">
</p>

**På din gowithme.club-profil**

- Timer pr. spil og alle sessioner dag for dag.
- Live-status „spiller nu“.
- Statistik: aktivitetskalender, rekorder, timer pr. platform.
- Én profil til Switch, PlayStation, Xbox, Steam og pc.
- Ugentlige og månedlige rapporter.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Samme profils statistik for Switch: timer og spil, en aktivitetskalender, rekorder og timer pr. måned" width="100%">
</p>

## Installation

1. Download `gowithme.club_v<version>.nro` fra den
   [seneste udgivelse](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest),
   og læg den i mappen `switch` på SD-kortet.
2. Åbn homebrew-menuen (Album eller et hvilket som helst spil, du starter, mens
   du holder R nede), og start **gowithme.club**. Programmet installerer
   modulet, starter det uden genstart og viser en sekscifret kode med en
   QR-kode.
3. Scan QR-koden med telefonen, eller indtast koden på
   [gowithme.club/switch](https://gowithme.club/switch). Log ind med Google,
   Telegram eller Discord; første gang du logger ind, oprettes der en ny konto.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="Installationsprogrammet på konsollen: »Link this console«, en sekscifret kode og en QR-kode" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="Installationsprogrammet efter tilknytning: en QR-kode til profilen" width="49%">
</p>

Ingen konfigurationsfil at skrive. Du opdaterer ved at åbne
installationsprogrammet: når der er en nyere udgivelse, henter det den selv fra
GitHub og erstatter modulet på stedet. En version fra før 1.5.0 opdateres
manuelt: læg den nye `gowithme.club_v<version>.nro` i mappen `switch`, og åbn
den. Modulet skriver sin log til `config/gowithme.club/log.txt` på SD-kortet.

## Ofte stillede spørgsmål

**Hvordan holder jeg styr på spilletiden på en moddet Switch?**
Åbn dette installationsprogram, og tilknyt konsollen med den kode, det viser.
Derefter vises sessioner og timer på din profil.

**Skal jeg have Nintendo Switch Online?**
Nej. Trackeren læser konsollens spillelog og kontakter ikke Nintendos
tjenester.

**Tæller den spil, der er spillet før installationen?**
Ja. Første gang den kører, uploader den historikken over spilstarter, som
konsollens spillelog gemmer.

**Hvordan adskiller den sig fra NX Activity Log?**
NX Activity Log viser konsollens spillelog på selve konsollen. Denne tracker
læser den samme log og sender den til din profil på gowithme.club, hvor timerne
ligger på nettet ved siden af dine andre konsoller og konti.

**Flere deler én Switch. Er det et problem?**
En Switch tilknyttes én profil på gowithme.club. Når du tilknytter den, vælger
du din bruger, og kun den brugers spil tilføjes. De andre brugere kan tilføjes
til samme profil i dine kontoindstillinger.

**Virker den offline?**
Ja. Dage uden internet sendes fra loggen, når konsollen er online igen.

**Hvordan slår jeg den fra?**
Slå `gowithme.club` fra under **Sysmodules** i overlayet (Ultrahand eller Tesla).

**Er den sat op? Kører den?**
Åbn installationsprogrammet igen: det viser, om modulet kører, og om konsollen
er tilknyttet. Modulet står også under Sysmodules i overlayet.

**Hvad sender den?**
Spillets title ID og navn, start- og sluttidspunkter for sessioner, spilletid
og konsolprofilens kaldenavn.

**Hvordan fjerner jeg den?**
Åbn installationsprogrammet, tryk på Y for Settings, og vælg derefter **Remove the tracker**.
Hvis du vil fjerne konsollens tilknytning, skal du afbryde forbindelsen til den
i dine indstillinger på gowithme.club.

**Jeg har en umoddet Switch.**
En umoddet Switch kan tilknyttes på gowithme.club med en vennekode
(Friend Code), uden homebrew.

## Byg fra kildekoden

Du skal bruge [devkitPro](https://devkitpro.org) med `switch-libjson-c` og `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Andre platforme

- **Moddede konsoller:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Officielle konti:** PlayStation · Steam · Xbox · Nintendo · Discord, på [gowithme.club](https://gowithme.club)

## Support

[Support på Telegram](https://t.me/gowithme_club_support) ·
[Issues på GitHub](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
pull requests er velkomne.

## Licens

[MIT](../../LICENSE).

Uofficiel homebrew uden tilknytning til eller godkendelse fra Nintendo.
Nintendo Switch er et varemærke tilhørende Nintendo.
