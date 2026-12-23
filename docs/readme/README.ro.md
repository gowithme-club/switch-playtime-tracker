<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: tot istoricul tău de jocuri într-un profil, de pe console PS5, PS3 și Switch modate și din conturi oficiale PlayStation, Steam, Xbox și Nintendo" width="100%"></a>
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
  <a href="README.nb.md" lang="nb">Norsk</a> ·
  <a href="README.pl.md" lang="pl">Polski</a> ·
  <a href="README.pt-BR.md" lang="pt-BR">Português (Brasil)</a> ·
  <a href="README.tr.md" lang="tr">Türkçe</a> ·
  <a href="README.cs.md" lang="cs">Čeština</a> ·
  <a href="README.hu.md" lang="hu">Magyar</a> ·
  <a href="README.el.md" lang="el">Ελληνικά</a> ·
  <b>Română</b> ·
  <a href="README.th.md" lang="th">ไทย</a> ·
  <a href="README.vi.md" lang="vi">Tiếng Việt</a> ·
  <a href="README.id.md" lang="id">Bahasa Indonesia</a> ·
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Ultima versiune" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch cu Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licență MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Un tracker homebrew open-source pentru timpul de joc pe un Nintendo Switch
modat, cu Atmosphere CFW. Înregistrează timpul de joc, sesiunile de joc și
orele jucate în fiecare joc și le sincronizează cu profilul tău de pe
[gowithme.club](https://gowithme.club). Nu ai nevoie de Nintendo Switch Online.
O singură aplicație de instalare îl configurează și leagă consola printr-un
cod QR.

**Cerințe:** un Nintendo Switch cu Atmosphere și meniul homebrew, o modalitate de a copia un fișier pe cardul SD (cititor de carduri sau FTP) și un cont gratuit pe gowithme.club.<br>
**Testat pe:** firmware 19.0.0–23.5.0 cu Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Un profil pe gowithme.club cu jocurile sale de Switch: 196 de ore de joc și orele jucate în fiecare joc" width="100%">
</p>

## Funcții

**Pe consolă**

- Înregistrează fiecare sesiune de joc: început, sfârșit și durată.
- Încarcă istoricul dinaintea instalării.
- Adaugă doar jocurile utilizatorului pe care îl alegi.
- Arată timpul de joc după fiecare joc, cu overlay-ul Ultrahand.
- Recuperează zilele jucate offline.
- Disponibil în 13 limbi.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="Notificarea de pe consolă după un joc: numele jocului, durata sesiunii și timpul total" width="100%">
</p>

**În profilul tău gowithme.club**

- Ore pe joc și toate sesiunile pe zile.
- Stare „se joacă acum” în timp real.
- Statistici: calendar de activitate, recorduri, ore pe platformă.
- Un singur profil pentru Switch, PlayStation, Xbox, Steam și PC.
- Rapoarte săptămânale și lunare.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Statisticile aceluiași profil pentru Switch: ore și jocuri, un calendar de activitate, recorduri și ore pe luni" width="100%">
</p>

## Instalare

1. Descarcă `gowithme.club_v<version>.nro` din
   [ultima versiune](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   și pune-l în folderul `switch` de pe cardul SD.
2. Deschide meniul homebrew (din Album sau din orice joc pornit ținând apăsat
   R) și lansează **gowithme.club**. Aplicația instalează modulul, îl pornește
   fără repornire și afișează un cod din șase cifre cu un cod QR.
3. Scanează codul QR cu telefonul sau introdu codul pe
   [gowithme.club/switch](https://gowithme.club/switch). Conectează-te cu
   Google, Telegram sau Discord; la prima conectare se creează un cont nou.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="Programul de instalare pe consolă: „Link this console”, un cod din șase cifre și un cod QR" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="Programul de instalare după legare: codul QR al profilului" width="49%">
</p>

Nu ai nevoie de fișier de configurare. Pentru actualizare, deschide programul de
instalare: dacă a apărut o versiune mai nouă, o descarcă singur de pe GitHub și
înlocuiește modulul pe loc. O versiune mai veche de 1.5.0 se actualizează
manual: pune noul `gowithme.club_v<version>.nro` în folderul `switch` și
deschide-l. Modulul își scrie logul în `config/gowithme.club/log.txt` de pe
cardul SD.

## Întrebări frecvente

**Cum urmăresc timpul de joc pe un Switch modat?**
Deschide acest program de instalare și leagă consola cu codul afișat.
Sesiunile și orele apar apoi în profilul tău.

**Am nevoie de Nintendo Switch Online?**
Nu. Trackerul citește jurnalul de joc al consolei și nu contactează serviciile
Nintendo.

**Numără și jocurile jucate înainte de instalare?**
Da. La prima rulare, trackerul încarcă istoricul lansărilor păstrat în jurnalul
de joc al consolei.

**Prin ce diferă de NX Activity Log?**
NX Activity Log afișează jurnalul de joc pe consola însăși. Acest tracker
citește același jurnal și îl trimite în profilul tău de pe gowithme.club, unde
orele apar pe web alături de celelalte console și conturi ale tale.

**Mai multe persoane folosesc același Switch. E o problemă?**
Un Switch se leagă la un singur profil gowithme.club. La legare îți alegi
utilizatorul și se adaugă doar jocurile acelui utilizator. Ceilalți utilizatori
pot fi adăugați la același profil din setările contului tău.

**Funcționează offline?**
Da. Zilele fără internet se trimit din jurnal când consola e din nou online.

**Cum îl dezactivez?**
În meniul **Sysmodules** din overlay (Ultrahand sau Tesla), dezactivează
`gowithme.club`.

**S-a instalat? Rulează?**
Deschide din nou programul de instalare: îți arată dacă modulul rulează și dacă
consola e legată. Apare și în lista Sysmodules din overlay.

**Ce trimite?**
Title ID-ul și numele jocului, ora de început și de sfârșit a sesiunilor,
timpul de joc și pseudonimul profilului de pe consolă.

**Cum îl dezinstalez?**
Deschide programul de instalare, apasă Y pentru Settings, apoi alege **Remove the tracker**.
Ca să anulezi legarea consolei, deconecteaz-o din setările tale de pe
gowithme.club.

**Am un Switch nemodat.**
Un Switch nemodat se conectează pe gowithme.club prin codul de prieten (Friend
Code), fără homebrew.

## Compilare din cod sursă

Ai nevoie de [devkitPro](https://devkitpro.org) cu `switch-libjson-c` și `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Alte platforme

- **Console modate:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Conturi oficiale:** PlayStation · Steam · Xbox · Nintendo · Discord, pe [gowithme.club](https://gowithme.club)

## Asistență

[Asistență pe Telegram](https://t.me/gowithme_club_support) ·
[Issues pe GitHub](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
orice pull request e binevenit.

## Licență

[MIT](../../LICENSE).

Homebrew neoficial, fără legătură cu Nintendo și neaprobat de aceasta. Nintendo
Switch este o marcă comercială a companiei Nintendo.
