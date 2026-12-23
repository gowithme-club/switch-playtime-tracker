<p align="center">
  <a href="https://gowithme.club"><img src=".github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: your whole gaming history in one profile, from jailbroken PS5, PS3 and Switch consoles and official PlayStation, Steam, Xbox and Nintendo accounts" width="100%"></a>
</p>

<p align="center">
  <b>English</b> ·
  <a href="docs/readme/README.ru.md" lang="ru">Русский</a> ·
  <a href="docs/readme/README.ja.md" lang="ja">日本語</a> ·
  <a href="docs/readme/README.fr.md" lang="fr">Français</a> ·
  <a href="docs/readme/README.es.md" lang="es">Español</a> ·
  <a href="docs/readme/README.de.md" lang="de">Deutsch</a> ·
  <a href="docs/readme/README.it.md" lang="it">Italiano</a> ·
  <a href="docs/readme/README.nl.md" lang="nl">Nederlands</a> ·
  <a href="docs/readme/README.pt.md" lang="pt">Português (Portugal)</a> ·
  <a href="docs/readme/README.ko.md" lang="ko">한국어</a> ·
  <a href="docs/readme/README.zh-Hant.md" lang="zh-Hant">繁體中文</a> ·
  <a href="docs/readme/README.zh-Hans.md" lang="zh-Hans">简体中文</a> ·
  <a href="docs/readme/README.fi.md" lang="fi">Suomi</a> ·
  <a href="docs/readme/README.sv.md" lang="sv">Svenska</a> ·
  <a href="docs/readme/README.da.md" lang="da">Dansk</a> ·
  <a href="docs/readme/README.nb.md" lang="nb">Norsk</a> ·
  <a href="docs/readme/README.pl.md" lang="pl">Polski</a> ·
  <a href="docs/readme/README.pt-BR.md" lang="pt-BR">Português (Brasil)</a> ·
  <a href="docs/readme/README.tr.md" lang="tr">Türkçe</a> ·
  <a href="docs/readme/README.cs.md" lang="cs">Čeština</a> ·
  <a href="docs/readme/README.hu.md" lang="hu">Magyar</a> ·
  <a href="docs/readme/README.el.md" lang="el">Ελληνικά</a> ·
  <a href="docs/readme/README.ro.md" lang="ro">Română</a> ·
  <a href="docs/readme/README.th.md" lang="th">ไทย</a> ·
  <a href="docs/readme/README.vi.md" lang="vi">Tiếng Việt</a> ·
  <a href="docs/readme/README.id.md" lang="id">Bahasa Indonesia</a> ·
  <a href="docs/readme/README.uk.md" lang="uk">Українська</a> ·
  <a href="docs/readme/README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Latest release" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch with Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="LICENSE"><img alt="MIT license" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

An open-source homebrew playtime tracker for a modded Nintendo Switch running
Atmosphere CFW. It records play time, play sessions and hours played in each
game and syncs them to your [gowithme.club](https://gowithme.club) profile.
No Nintendo Switch Online needed. One installer app sets it up and links the
console by a QR code.

**Requires:** a Nintendo Switch running Atmosphere with the homebrew menu, a way to put one file on its SD card (card reader or FTP) and a free gowithme.club account.<br>
**Tested on:** firmware 19.0.0–23.5.0 with Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src=".github/assets/profile.png" alt="A gowithme.club profile showing its Switch games: 196 hours of playtime and the hours played in each game" width="100%">
</p>

## Features

**On the console**

- Records every play session: start, end and length.
- Uploads the history from before you installed it.
- Adds only the games of the user you choose.
- Shows your playtime after each game, with the Ultrahand overlay.
- Backfills days played offline.
- Supports 13 languages.

<p align="center">
  <img src=".github/assets/notification.png" alt="The notification on the console after a game: the game's name, the session's length and the total time" width="100%">
</p>

**On your gowithme.club profile**

- Hours per game and every session by day.
- Live “playing now” status.
- Statistics: activity calendar, records, hours by platform.
- One profile for Switch, PlayStation, Xbox, Steam and PC.
- Weekly and monthly reports.

<p align="center">
  <img src=".github/assets/profile-stats.png" alt="The same profile's statistics for Switch: hours and games, an activity calendar, records and hours by month" width="100%">
</p>

## Install

1. Download `gowithme.club_v<version>.nro` from the
   [latest release](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   and put it in the `switch` folder on the SD card.
2. Open the homebrew menu (the Album, or any game started while holding R)
   and launch **gowithme.club**. It installs the module, starts it without a
   reboot and shows a six-digit code with a QR code.
3. Scan the QR code with your phone, or enter the code at
   [gowithme.club/switch](https://gowithme.club/switch). Sign in with Google,
   Telegram or Discord; a new account is created on first sign-in.

<p align="center">
  <img src=".github/assets/installer-pairing.png" alt="The installer on the console: Link this console, a six-digit code and a QR code" width="49%">
  <img src=".github/assets/installer-linked.png" alt="The installer after linking: a QR code of the profile" width="49%">
</p>

No config file to write. To update, open the installer: when a newer release is
out, it downloads it from GitHub itself and replaces the module in place. A
version before 1.5.0 is updated by hand: put the new
`gowithme.club_v<version>.nro` in the `switch` folder and open it. The module
logs to `config/gowithme.club/log.txt` on the SD card.

## FAQ

**How do I track playtime on a modded Switch?**
Open this installer and link the console with the code it shows. Sessions and
hours then show up on your profile.

**Do I need Nintendo Switch Online?**
No. The tracker reads the console's play journal and does not contact Nintendo
services.

**Does it count games played before it was installed?**
Yes. On the first run it uploads the launch history kept in the console's
play journal.

**How is it different from NX Activity Log?**
NX Activity Log shows the console's play journal on the console itself. This
tracker reads the same journal and sends it to your gowithme.club profile, where
the hours are on the web next to your other consoles and accounts.

**Several people share one Switch. Is that a problem?**
A Switch links to one gowithme.club profile. When you link it, you choose your
user, and only that user's games are added. The others can be added to the same
profile in your account settings.

**Does it work offline?**
Yes. Days without internet are sent from the journal once the console is
online again.

**How do I turn it off?**
In the overlay's **Sysmodules** (Ultrahand or Tesla) switch off `gowithme.club`.

**Was it set up? Is it running?**
Open the installer again: it says whether the module runs and whether the
console is linked. The overlay's Sysmodules lists it too.

**What does it send?**
The game's title ID and name, session start and end times, playtime and the
console profile nickname.

**How do I remove it?**
Open the installer, press Y for Settings, then choose **Remove the tracker**. To
unlink the console, disconnect it in your gowithme.club settings.

**I have a stock Switch.**
A stock Switch connects on gowithme.club by Friend Code, with no homebrew.

## Build from source

You need [devkitPro](https://devkitpro.org) with `switch-libjson-c` and `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Other platforms

- **Jailbroken consoles:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Official accounts:** PlayStation · Steam · Xbox · Nintendo · Discord, on [gowithme.club](https://gowithme.club)

## Support

[Telegram support](https://t.me/gowithme_club_support) ·
[GitHub issues](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
pull requests are welcome.

## License

[MIT](LICENSE).

Unofficial homebrew, not affiliated with or endorsed by Nintendo. Nintendo
Switch is a trademark of Nintendo.
