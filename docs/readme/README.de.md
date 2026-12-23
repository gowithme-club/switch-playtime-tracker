<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: deine ganze Gaming-Geschichte in einem Profil, von gemoddeten PS5-, PS3- und Switch-Konsolen sowie offiziellen PlayStation-, Steam-, Xbox- und Nintendo-Konten" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <a href="README.ja.md" lang="ja">日本語</a> ·
  <a href="README.fr.md" lang="fr">Français</a> ·
  <a href="README.es.md" lang="es">Español</a> ·
  <b>Deutsch</b> ·
  <a href="README.it.md" lang="it">Italiano</a> ·
  <a href="README.nl.md" lang="nl">Nederlands</a> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Neueste Version" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch mit Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT-Lizenz" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Ein quelloffener Homebrew-Spielzeit-Tracker für eine gemoddete Nintendo Switch
mit Atmosphere-CFW. Er erfasst Spielzeit, Spielsitzungen und gespielte Stunden
in jedem Spiel und synchronisiert sie mit Ihrem Profil auf
[gowithme.club](https://gowithme.club). Nintendo Switch Online ist nicht
nötig. Eine einzige Installer-App richtet alles ein und verknüpft die Konsole
per QR-Code.

**Voraussetzungen:** eine Nintendo Switch mit Atmosphere und Homebrew-Menü, eine Möglichkeit, eine Datei auf ihre SD-Karte zu kopieren (Kartenleser oder FTP), sowie ein kostenloses Konto bei gowithme.club.<br>
**Getestet auf:** Firmware 19.0.0–23.5.0 mit Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Ein Profil auf gowithme.club mit seinen Switch-Spielen: 196 Stunden Spielzeit und die gespielten Stunden pro Spiel" width="100%">
</p>

## Funktionen

**Auf der Konsole**

- Zeichnet jede Spielsitzung auf: Beginn, Ende und Dauer.
- Lädt den Verlauf aus der Zeit vor der Installation hoch.
- Fügt nur die Spiele des ausgewählten Nutzers hinzu.
- Zeigt nach jedem Spiel Ihre Spielzeit, mit dem Ultrahand-Overlay.
- Trägt offline gespielte Tage nach.
- Unterstützt 13 Sprachen.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="Die Benachrichtigung auf der Konsole nach einem Spiel: Name des Spiels, Länge der Sitzung und Gesamtzeit" width="100%">
</p>

**In Ihrem gowithme.club-Profil**

- Stunden pro Spiel und alle Sitzungen nach Tagen.
- Live-Status „spielt gerade“.
- Statistik: Aktivitätskalender, Rekorde, Stunden pro Plattform.
- Ein Profil für Switch, PlayStation, Xbox, Steam und PC.
- Wochen- und Monatsberichte.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Die Statistik desselben Profils für Switch: Stunden und Spiele, ein Aktivitätskalender, Rekorde und Stunden pro Monat" width="100%">
</p>

## Installation

1. Laden Sie `gowithme.club_v<version>.nro` aus der
   [neuesten Version](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   herunter und legen Sie die Datei in den Ordner `switch` auf der SD-Karte.
2. Öffnen Sie das Homebrew-Menü (über das Album oder ein beliebiges Spiel, das
   Sie mit gedrückter R-Taste starten) und starten Sie **gowithme.club**. Es
   installiert das Modul, startet es ohne Neustart und zeigt einen
   sechsstelligen Code mit QR-Code an.
3. Scannen Sie den QR-Code mit Ihrem Smartphone, oder geben Sie den Code auf
   [gowithme.club/switch](https://gowithme.club/switch) ein. Melden Sie sich
   mit Google, Telegram oder Discord an; bei der ersten Anmeldung wird ein neues
   Konto erstellt.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="Der Installer auf der Konsole: „Verknüpfe diese Konsole“, ein sechsstelliger Code und ein QR-Code" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="Der Installer nach dem Verknüpfen: ein QR-Code des Profils" width="49%">
</p>

Keine Konfigurationsdatei nötig. Zum Aktualisieren öffnen Sie den Installer: Ist
eine neuere Version erschienen, lädt er sie selbst von GitHub und ersetzt das
Modul direkt. Eine Version vor 1.5.0 aktualisieren Sie manuell: Legen Sie die
neue Datei `gowithme.club_v<version>.nro` in den Ordner `switch` und öffnen Sie
sie. Das Modul schreibt sein Log nach `config/gowithme.club/log.txt` auf der
SD-Karte.

## Häufige Fragen

**Wie erfasse ich die Spielzeit auf einer gemoddeten Switch?**
Öffnen Sie diesen Installer und verknüpfen Sie die Konsole mit dem angezeigten
Code. Danach erscheinen Sitzungen und Stunden in Ihrem Profil.

**Brauche ich Nintendo Switch Online?**
Nein. Der Tracker liest das Spielprotokoll der Konsole und kontaktiert keine
Dienste von Nintendo.

**Zählt der Tracker auch Spiele, die vor der Installation gespielt wurden?**
Ja. Beim ersten Start lädt er den Verlauf der Spielstarts hoch, den das
Spielprotokoll der Konsole speichert.

**Was ist der Unterschied zu NX Activity Log?**
NX Activity Log zeigt das Spielprotokoll der Konsole auf der Konsole selbst an.
Dieser Tracker liest dasselbe Protokoll und sendet es an Ihr Profil auf
gowithme.club, wo die Stunden im Web neben Ihren anderen Konsolen und Konten
stehen.

**Mehrere Personen teilen sich eine Switch. Ist das ein Problem?**
Eine Switch wird mit einem Profil auf gowithme.club verknüpft. Beim Verknüpfen
wählen Sie Ihren Nutzer, und nur dessen Spiele werden hinzugefügt. Die anderen
Nutzer können Sie in Ihren Kontoeinstellungen demselben Profil hinzufügen.

**Funktioniert der Tracker offline?**
Ja. Tage ohne Internet werden aus dem Protokoll gesendet, sobald die Konsole
wieder online ist.

**Wie schalte ich den Tracker aus?**
Schalten Sie `gowithme.club` im Menü **Sysmodules** des Overlays (Ultrahand
oder Tesla) aus.

**Ist alles eingerichtet? Läuft der Tracker?**
Öffnen Sie den Installer erneut: Er zeigt an, ob das Modul läuft und ob die
Konsole verknüpft ist. Auch unter Sysmodules im Overlay ist es aufgeführt.

**Was wird gesendet?**
Die Title-ID und der Name des Spiels, Beginn und Ende der Sitzungen, die
Spielzeit und der Nickname des Konsolenprofils.

**Wie entferne ich den Tracker?**
Öffnen Sie den Installer, drücken Sie Y für Einstellungen und wählen Sie dann **Tracker entfernen**.
Um die Verknüpfung der Konsole aufzuheben, trennen Sie sie in Ihren
Einstellungen auf gowithme.club.

**Ich habe eine Switch ohne Mods.**
Eine Switch ohne Mods verknüpfen Sie auf gowithme.club per Freundescode, ganz
ohne Homebrew.

## Aus dem Quellcode bauen

Sie benötigen [devkitPro](https://devkitpro.org) mit `switch-libjson-c` und `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Andere Plattformen

- **Gemoddete Konsolen:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Offizielle Konten:** PlayStation · Steam · Xbox · Nintendo · Discord, auf [gowithme.club](https://gowithme.club)

## Support

[Support über Telegram](https://t.me/gowithme_club_support) ·
[GitHub-Issues](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
Pull-Requests sind willkommen.

## Lizenz

[MIT](../../LICENSE).

Inoffizielle Homebrew-Software, weder mit Nintendo verbunden noch von Nintendo
unterstützt. Nintendo Switch ist eine Marke von Nintendo.
