<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: teljes játékos múltad egyetlen profilban, a moddolt PS5, PS3 és Switch konzoloktól a hivatalos PlayStation-, Steam-, Xbox- és Nintendo-fiókokig" width="100%"></a>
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
  <b>Magyar</b> ·
  <a href="README.el.md" lang="el">Ελληνικά</a> ·
  <a href="README.ro.md" lang="ro">Română</a> ·
  <a href="README.th.md" lang="th">ไทย</a> ·
  <a href="README.vi.md" lang="vi">Tiếng Việt</a> ·
  <a href="README.id.md" lang="id">Bahasa Indonesia</a> ·
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Legújabb kiadás" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch Atmosphere-rel" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT licenc" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Nyílt forráskódú homebrew játékidő-követő moddolt, Atmosphere CFW-t futtató
Nintendo Switch konzolokhoz. Rögzíti az egyes játékokban töltött játékidőt, a
játékmeneteket és a játszott órákat, majd szinkronizálja őket a
[gowithme.club](https://gowithme.club) profiloddal. Nem kell hozzá Nintendo
Switch Online. Egyetlen telepítőalkalmazás beállít mindent, és QR-kóddal
csatolja a konzolt.

**Szükséges:** Atmosphere-t futtató Nintendo Switch homebrew menüvel, valamilyen mód egy fájl SD-kártyára másolására (kártyaolvasó vagy FTP), valamint egy ingyenes gowithme.club fiók.<br>
**Tesztelve:** firmware: 19.0.0–23.5.0, Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Egy gowithme.club profil a Switch-játékaival: 196 óra játékidő és az egyes játékokban játszott órák" width="100%">
</p>

## Funkciók

**A konzolon**

- Rögzít minden játékmenetet: kezdet, vég és hossz.
- Feltölti a telepítés előtti előzményeket.
- Csak az általad kiválasztott felhasználó játékait adja hozzá.
- Minden játék után megmutatja a játékidőt az Ultrahand overlay segítségével.
- Pótolja az offline játszott napokat.
- 13 nyelvet támogat.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="Az értesítés a konzolon játék után: a játék neve, a munkamenet hossza és az összes idő" width="100%">
</p>

**A gowithme.club-profilodban**

- Órák játékonként és minden játékmenet naponként.
- Élő „most játszik” állapot.
- Statisztika: aktivitási naptár, rekordok, órák platformonként.
- Egy profil Switchhez, PlayStationhöz, Xboxhoz, Steamhez és PC-hez.
- Heti és havi összesítők.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Ugyanennek a profilnak a Switch-statisztikái: órák és játékok, aktivitási naptár, rekordok és havi órák" width="100%">
</p>

## Telepítés

1. Töltsd le a `gowithme.club_v<version>.nro` fájlt a
   [legújabb kiadásból](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest),
   és másold az SD-kártya `switch` mappájába.
2. Nyisd meg a homebrew menüt (az Albumból, vagy bármelyik játékot az R gomb
   nyomva tartása közben indítva), és indítsd el a **gowithme.club**
   alkalmazást. Telepíti a modult, újraindítás nélkül elindítja, és kiír egy
   hatjegyű kódot QR-kóddal.
3. Olvasd be a QR-kódot a telefonoddal, vagy írd be a kódot a
   [gowithme.club/switch](https://gowithme.club/switch) oldalon. Jelentkezz be
   Google-, Telegram- vagy Discord-fiókkal; az első bejelentkezéskor új fiók jön
   létre.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="A telepítő a konzolon: „Link this console”, hatjegyű kód és QR-kód" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="A telepítő csatolás után: a profil QR-kódja" width="49%">
</p>

Konfigurációs fájlt nem kell írni. Frissítéshez nyisd meg a telepítőt: ha újabb
kiadás jelent meg, magától letölti a GitHubról, és a helyén lecseréli a modult.
Az 1.5.0 előtti verziókat kézzel kell frissíteni: tedd az új
`gowithme.club_v<version>.nro` fájlt a `switch` mappába, és nyisd meg.
A modul az SD-kártyán lévő `config/gowithme.club/log.txt` fájlba naplóz.

## GYIK

**Hogyan követhetem a játékidőt moddolt Switch konzolon?**
Nyisd meg ezt a telepítőt, és csatold a konzolt a megjelenő kóddal. A
játékmenetek és az órák ezután megjelennek a profilodban.

**Kell Nintendo Switch Online?**
Nem. A követő a konzol játéknaplóját olvassa, és nem kapcsolódik a Nintendo
szolgáltatásaihoz.

**Számolja a telepítése előtt játszott játékokat?**
Igen. Az első futáskor feltölti a konzol játéknaplójában tárolt indítási
előzményeket.

**Miben különbözik az NX Activity Log alkalmazástól?**
Az NX Activity Log magán a konzolon mutatja a konzol játéknaplóját. Ez a
követő ugyanazt a naplót olvassa, és elküldi a gowithme.club profilodba, ahol
az órák a weben, a többi konzolod és fiókod mellett látszanak.

**Többen használnak egy Switch konzolt. Gond ez?**
A Switch egyetlen gowithme.club-profilhoz csatolódik. Csatoláskor kiválasztod a
felhasználódat, és csak az ő játékai kerülnek a profilba. A többieket a
fiókbeállításaidban adhatod hozzá ugyanehhez a profilhoz.

**Működik offline?**
Igen. Az internet nélküli napokat a naplóból küldi el, amint a konzol újra
online.

**Hogyan kapcsolhatom ki?**
Az overlay (Ultrahand vagy Tesla) **Sysmodules** menüjében kapcsold ki a
`gowithme.club` elemet.

**Be van állítva? Fut?**
Nyisd meg újra a telepítőt: kiírja, hogy fut-e a modul, és csatolva van-e a
konzol. Az overlay Sysmodules menüje is mutatja.

**Mit küld el?**
A játék title ID-ját és nevét, a játékmenetek kezdetét és végét, a játékidőt és
a konzolprofil becenevét.

**Hogyan távolíthatom el?**
Nyisd meg a telepítőt, nyomd meg az Y gombot a Settings megnyitásához, majd válaszd a **Remove the tracker** lehetőséget.
A konzolt a gowithme.club oldalon, a beállításaidban tudod leválasztani.

**Nem moddolt Switch konzolom van.**
Nem moddolt Switch konzolt homebrew nélkül, barátkóddal (Friend Code) lehet
csatlakoztatni a gowithme.club oldalon.

## Fordítás forráskódból

Szükséged lesz a [devkitPro](https://devkitpro.org) eszközkészletre a `switch-libjson-c` és a `switch-curl` csomaggal:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Más platformok

- **Moddolt konzolok:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Hivatalos fiókok:** PlayStation · Steam · Xbox · Nintendo · Discord, a [gowithme.club](https://gowithme.club) oldalon

## Támogatás

[Támogatás Telegramon](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
szívesen fogadjuk a pull requesteket.

## Licenc

[MIT](../../LICENSE).

Nem hivatalos homebrew, nem áll kapcsolatban a Nintendo vállalattal, és az nem
is hagyta jóvá. A Nintendo Switch a Nintendo védjegye.
