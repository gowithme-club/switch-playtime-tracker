<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: je hele gamegeschiedenis in één profiel, van gemodde PS5-, PS3- en Switch-consoles en officiële PlayStation-, Steam-, Xbox- en Nintendo-accounts" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <a href="README.ja.md" lang="ja">日本語</a> ·
  <a href="README.fr.md" lang="fr">Français</a> ·
  <a href="README.es.md" lang="es">Español</a> ·
  <a href="README.de.md" lang="de">Deutsch</a> ·
  <a href="README.it.md" lang="it">Italiano</a> ·
  <b>Nederlands</b> ·
  <a href="README.pt.md" lang="pt">Português (Portugal)</a> ·
  <a href="README.ko.md" lang="ko">한국어</a> ·
  <a href="README.zh-Hant.md" lang="zh-Hant">繁體中文</a> ·
  <a href="README.zh-Hans.md" lang="zh-Hans">简体中文</a> ·
  <a href="README.fi.md" lang="fi">Suomi</a> ·
  <a href="README.sv.md" lang="sv">Svenska</a> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Nieuwste release" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch met Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT-licentie" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Een opensource homebrew-tracker voor een gemodde Nintendo Switch met
Atmosphere CFW. Hij houdt je speeltijd, speelsessies en gespeelde uren per game
bij en synchroniseert ze met je profiel op [gowithme.club](https://gowithme.club).
Geen Nintendo Switch Online nodig. Eén installatie-app zet alles op en koppelt
de console via een QR-code.

**Vereist:** een Nintendo Switch met Atmosphere en het homebrew-menu, een manier om één bestand op de SD-kaart te zetten (kaartlezer of FTP) en een gratis account op gowithme.club.<br>
**Getest op:** systeemsoftware 19.0.0–23.5.0 met Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Een profiel op gowithme.club met Switch-games: 196 uur speeltijd en de gespeelde uren per game" width="100%">
</p>

## Functies

**Op de console**

- Legt elke speelsessie vast: begin, einde en duur.
- Uploadt de geschiedenis van vóór de installatie.
- Voegt alleen de games toe van de gebruiker die je kiest.
- Toont je speeltijd na elke game, met de Ultrahand-overlay.
- Vult offline gespeelde dagen aan.
- Ondersteunt 13 talen.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="De melding op de console na een game: de naam van de game, de duur van de sessie en de totale tijd" width="100%">
</p>

**Op je gowithme.club-profiel**

- Uren per game en alle sessies per dag.
- Live status ‘speelt nu’.
- Statistieken: activiteitenkalender, records, uren per platform.
- Eén profiel voor Switch, PlayStation, Xbox, Steam en pc.
- Wekelijkse en maandelijkse rapporten.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="De statistieken van hetzelfde profiel voor Switch: uren en games, een activiteitenkalender, records en uren per maand" width="100%">
</p>

## Installatie

1. Download `gowithme.club_v<version>.nro` van de
   [nieuwste release](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   en zet het in de map `switch` op de SD-kaart.
2. Open het homebrew-menu (via het Album, of door een game te starten terwijl je
   R ingedrukt houdt) en start **gowithme.club**. Het installeert de module,
   start die zonder herstart en toont een zescijferige code met een QR-code.
3. Scan de QR-code met je telefoon, of voer de code in op
   [gowithme.club/switch](https://gowithme.club/switch). Log in met Google,
   Telegram of Discord; bij de eerste keer inloggen wordt er een nieuw account
   aangemaakt.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="Het installatieprogramma op de console: “Koppel deze console”, een zescijferige code en een QR-code" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="Het installatieprogramma na het koppelen: een QR-code van het profiel" width="49%">
</p>

Geen configuratiebestand om te schrijven. Om bij te werken, open je het
installatieprogramma: als er een nieuwere versie is, downloadt het die zelf van
GitHub en vervangt het de module ter plekke. Een versie van vóór 1.5.0 werk je
handmatig bij: zet het nieuwe bestand `gowithme.club_v<version>.nro` in de map
`switch` en open het. De module schrijft zijn log naar
`config/gowithme.club/log.txt` op de SD-kaart.

## Veelgestelde vragen

**Hoe houd ik mijn speeltijd bij op een gemodde Switch?**
Open dit installatieprogramma en koppel de console met de code die het toont.
Sessies en uren verschijnen daarna op je profiel.

**Heb ik Nintendo Switch Online nodig?**
Nee. De tracker leest het speellogboek van de console en maakt geen verbinding
met diensten van Nintendo.

**Telt hij ook games die vóór de installatie zijn gespeeld?**
Ja. Bij de eerste start uploadt hij de startgeschiedenis die in het
speellogboek van de console staat.

**Wat is het verschil met NX Activity Log?**
NX Activity Log toont het speellogboek van de console op de console zelf. Deze
tracker leest hetzelfde logboek en stuurt het naar je profiel op gowithme.club,
waar je uren op het web staan naast je andere consoles en accounts.

**Meerdere mensen delen één Switch. Is dat een probleem?**
Een Switch wordt aan één profiel op gowithme.club gekoppeld. Bij het koppelen
kies je je gebruiker, en alleen de games van die gebruiker worden toegevoegd. De
andere gebruikers kun je in je accountinstellingen aan hetzelfde profiel
toevoegen.

**Werkt het offline?**
Ja. Dagen zonder internet worden vanuit het logboek verstuurd zodra de console
weer online is.

**Hoe zet ik hem uit?**
Zet `gowithme.club` uit onder **Sysmodules** in de overlay (Ultrahand of Tesla).

**Is alles ingesteld? Draait hij?**
Open het installatieprogramma opnieuw: daar zie je of de module draait en of de
console gekoppeld is. Hij staat ook in de lijst Sysmodules van de overlay.

**Wat wordt er verstuurd?**
De title ID en naam van de game, de begin- en eindtijd van sessies, de speeltijd
en de bijnaam van het consoleprofiel.

**Hoe verwijder ik hem?**
Open het installatieprogramma, druk op Y voor Instellingen en kies daarna **Tracker verwijderen**.
De console ontkoppel je in je instellingen op gowithme.club.

**Ik heb een Switch zonder mods.**
Een Switch zonder mods koppel je op gowithme.club met je vriendcode, zonder
homebrew.

## Bouwen vanaf de broncode

Je hebt [devkitPro](https://devkitpro.org) nodig met `switch-libjson-c` en `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Andere platforms

- **Gemodde consoles:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Officiële accounts:** PlayStation · Steam · Xbox · Nintendo · Discord, op [gowithme.club](https://gowithme.club)

## Ondersteuning

[Ondersteuning via Telegram](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
pull requests zijn welkom.

## Licentie

[MIT](../../LICENSE).

Onofficiële homebrew, niet verbonden aan of goedgekeurd door Nintendo. Nintendo
Switch is een handelsmerk van Nintendo.
