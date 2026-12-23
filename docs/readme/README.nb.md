<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: hele spillhistorikken din i én profil, fra moddede PS5-, PS3- og Switch-konsoller og offisielle PlayStation-, Steam-, Xbox- og Nintendo-kontoer" width="100%"></a>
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
  <a href="README.da.md" lang="da">Dansk</a> ·
  <b>Norsk</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Siste versjon" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch med Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT-lisens" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Homebrew med åpen kildekode som sporer spilletid på en moddet Nintendo Switch
med Atmosphere CFW. Den registrerer spilletid, spilløkter og timer spilt i hvert
spill og synkroniserer dem til profilen din på
[gowithme.club](https://gowithme.club). Nintendo Switch Online trengs ikke. Én
installasjonsapp setter alt opp og kobler til konsollen med en QR-kode.

**Krever:** en Nintendo Switch med Atmosphere og homebrew-menyen, en måte å legge én fil på SD-kortet (kortleser eller FTP) og en gratis konto på gowithme.club.<br>
**Testet på:** fastvare 19.0.0–23.5.0 med Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="En profil på gowithme.club som viser Switch-spillene sine: 196 timer spilletid og timene spilt i hvert spill" width="100%">
</p>

## Funksjoner

**På konsollen**

- Registrerer hver spilløkt: start, slutt og lengde.
- Laster opp historikken fra før installasjonen.
- Legger bare til spillene til brukeren du velger.
- Viser spilletiden din etter hvert spill, med Ultrahand-overlayet.
- Henter inn dager spilt offline.
- Støtter 13 språk.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="Varselet på konsollen etter et spill: spillets navn, øktens lengde og total tid" width="100%">
</p>

**På gowithme.club-profilen din**

- Timer per spill og alle økter dag for dag.
- Live-status «spiller nå».
- Statistikk: aktivitetskalender, rekorder, timer per plattform.
- Én profil for Switch, PlayStation, Xbox, Steam og PC.
- Ukentlige og månedlige rapporter.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Statistikken for Switch i samme profil: timer og spill, en aktivitetskalender, rekorder og timer per måned" width="100%">
</p>

## Installering

1. Last ned `gowithme.club_v<version>.nro` fra
   [siste versjon](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   og legg den i mappen `switch` på SD-kortet.
2. Åpne homebrew-menyen (fra Album, eller fra et spill du starter mens du holder
   inne R) og start **gowithme.club**. Den installerer modulen, starter den uten
   omstart og viser en sekssifret kode med en QR-kode.
3. Skann QR-koden med telefonen, eller skriv inn koden på
   [gowithme.club/switch](https://gowithme.club/switch). Logg inn med Google,
   Telegram eller Discord; en ny konto opprettes første gang du logger inn.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="Installasjonsprogrammet på konsollen: «Link this console», en sekssifret kode og en QR-kode" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="Installasjonsprogrammet etter tilkobling: en QR-kode til profilen" width="49%">
</p>

Ingen konfigurasjonsfil å skrive. For å oppdatere åpner du
installasjonsprogrammet: når en nyere versjon er ute, laster det den ned fra
GitHub selv og erstatter modulen der den ligger. En versjon fra før 1.5.0
oppdateres manuelt: legg den nye `gowithme.club_v<version>.nro` i mappen
`switch` og åpne den. Modulen logger til `config/gowithme.club/log.txt` på
SD-kortet.

## Ofte stilte spørsmål

**Hvordan sporer jeg spilletid på en moddet Switch?**
Åpne installasjonsprogrammet og koble til konsollen med koden det viser. Økter
og timer dukker så opp på profilen din.

**Trenger jeg Nintendo Switch Online?**
Nei. Den leser spilleloggen på konsollen og kontakter ikke tjenestene til
Nintendo.

**Teller den spill som ble spilt før den ble installert?**
Ja. Første gang den kjører, laster den opp historikken over spillstarter som
ligger i spilleloggen på konsollen.

**Hva er forskjellen fra NX Activity Log?**
NX Activity Log viser spilleloggen på selve konsollen. Dette verktøyet leser den
samme loggen og sender den til profilen din på gowithme.club, der timene ligger
på nettet ved siden av de andre konsollene og kontoene dine.

**Flere deler én Switch. Er det et problem?**
En Switch kobles til én profil på gowithme.club. Når du kobler den til, velger
du brukeren din, og bare spillene til den brukeren legges til. De andre brukerne
kan legges til i samme profil i kontoinnstillingene dine.

**Fungerer den uten nett?**
Ja. Dager uten internett sendes fra loggen når konsollen er på nett igjen.

**Hvordan slår jeg den av?**
I **Sysmodules** i overlayet (Ultrahand eller Tesla) slår du av `gowithme.club`.

**Er den satt opp? Kjører den?**
Åpne installasjonsprogrammet igjen: det viser om modulen kjører og om konsollen
er koblet til. Sysmodules i overlayet viser den også.

**Hva sender den?**
Spillets title ID og navn, start- og sluttidspunkt for øktene, spilletid og
kallenavnet til profilen på konsollen.

**Hvordan fjerner jeg den?**
Åpne installasjonsprogrammet, trykk Y for Settings og velg deretter **Remove the tracker**.
Konsollen kobler du fra i innstillingene dine på gowithme.club.

**Jeg har en Switch uten modding.**
En Switch uten modding kobles til på gowithme.club med vennekode (Friend Code),
uten homebrew.

## Bygg fra kildekode

Du trenger [devkitPro](https://devkitpro.org) med `switch-libjson-c` og `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Andre plattformer

- **Moddede konsoller:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Offisielle kontoer:** PlayStation · Steam · Xbox · Nintendo · Discord, på [gowithme.club](https://gowithme.club)

## Støtte

[Støtte på Telegram](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
pull requests er velkomne.

## Lisens

[MIT](../../LICENSE).

Uoffisiell homebrew som ikke er tilknyttet eller godkjent av Nintendo. Nintendo
Switch er et varemerke som tilhører Nintendo.
