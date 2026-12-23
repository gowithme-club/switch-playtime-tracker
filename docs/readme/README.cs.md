<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: celá herní historie v jednom profilu, z upravených konzolí PS5, PS3 a Switch i z oficiálních účtů PlayStation, Steam, Xbox a Nintendo" width="100%"></a>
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
  <b>Čeština</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Nejnovější vydání" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch s Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licence MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Open-source homebrew tracker herního času pro upravenou konzoli Nintendo Switch
s Atmosphere CFW. Zaznamenává herní čas, herní relace a odehrané hodiny v každé
hře a synchronizuje je do tvého profilu na [gowithme.club](https://gowithme.club).
Nintendo Switch Online není potřeba. Jedna instalační aplikace všechno nastaví
a propojí konzoli přes QR kód.

**Požadavky:** konzole Nintendo Switch s Atmosphere a homebrew menu, možnost nahrát jeden soubor na její SD kartu (čtečka karet nebo FTP) a bezplatný účet na gowithme.club.<br>
**Testováno na:** firmware 19.0.0–23.5.0 s Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Profil na gowithme.club s hrami pro Switch: 196 hodin herního času a odehrané hodiny v každé hře" width="100%">
</p>

## Funkce

**Na konzoli**

- Zaznamená každou herní relaci: začátek, konec a délku.
- Nahraje historii z doby před instalací.
- Přidává jen hry vybraného uživatele.
- S overlayem Ultrahand po každé hře ukáže odehraný čas.
- Doplní dny odehrané offline.
- Podporuje 13 jazyků.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="Oznámení na konzoli po hře: název hry, délka relace a celkový čas" width="100%">
</p>

**Ve tvém profilu na gowithme.club**

- Hodiny u každé hry a všechny relace po dnech.
- Živý stav „právě hraje“.
- Statistiky: kalendář aktivity, rekordy, hodiny podle platformy.
- Jeden profil pro Switch, PlayStation, Xbox, Steam a PC.
- Týdenní a měsíční přehledy.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Statistiky stejného profilu pro Switch: hodiny a hry, kalendář aktivity, rekordy a hodiny po měsících" width="100%">
</p>

## Instalace

1. Stáhni `gowithme.club_v<version>.nro`
   z [nejnovějšího vydání](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   a nahraj ho do složky `switch` na SD kartě.
2. Otevři homebrew menu (přes Album nebo libovolnou hru spuštěnou s podrženým R)
   a spusť **gowithme.club**. Nainstaluje modul, spustí ho bez restartu a ukáže
   šestimístný kód s QR kódem.
3. Naskenuj QR kód telefonem, nebo zadej kód na
   [gowithme.club/switch](https://gowithme.club/switch). Přihlas se přes Google,
   Telegram nebo Discord; při prvním přihlášení se vytvoří nový účet.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="Instalátor na konzoli: „Link this console“, šestimístný kód a QR kód" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="Instalátor po propojení: QR kód profilu" width="49%">
</p>

Žádný konfigurační soubor není potřeba psát. Pro aktualizaci otevři instalátor:
když vyjde novější verze, sám ji stáhne z GitHubu a modul nahradí na místě.
Verze starší než 1.5.0 se aktualizují ručně: nahraj nový
`gowithme.club_v<version>.nro` do složky `switch` a otevři ho.
Modul zapisuje log do `config/gowithme.club/log.txt` na SD kartě.

## Časté dotazy

**Jak sledovat herní čas na upravené konzoli Switch?**
Otevři tento instalátor a propoj konzoli kódem, který ukáže. Relace a hodiny
se pak objeví v tvém profilu.

**Potřebuju Nintendo Switch Online?**
Ne. Tracker čte herní deník konzole a se službami Nintendo se nespojuje.

**Započítá i hry hrané před instalací?**
Ano. Při prvním spuštění nahraje historii spouštění her uloženou v herním
deníku konzole.

**Čím se liší od NX Activity Log?**
NX Activity Log zobrazuje herní deník přímo na konzoli. Tento tracker čte
stejný deník a posílá ho do tvého profilu na gowithme.club, kde máš hodiny
na webu vedle ostatních konzolí a účtů.

**Jeden Switch používá víc lidí. Vadí to?**
Switch se propojuje s jedním profilem na gowithme.club. Při propojení vybereš
svého uživatele a přidají se jen jeho hry. Ostatní uživatele můžeš přidat do
stejného profilu v nastavení svého účtu.

**Funguje offline?**
Ano. Dny bez internetu se odešlou z deníku, jakmile bude konzole znovu online.

**Jak ho vypnout?**
V nabídce **Sysmodules** v overlayi (Ultrahand nebo Tesla) vypni `gowithme.club`.

**Je nainstalovaný? Běží?**
Znovu otevři instalátor: ukáže, jestli modul běží a jestli je konzole
propojená. Najdeš ho i v nabídce Sysmodules v overlayi.

**Co odesílá?**
Title ID a název hry, začátek a konec relací, herní čas a přezdívku profilu
na konzoli.

**Jak ho odstranit?**
Otevři instalátor, tlačítkem Y přejdi do Settings a pak zvol **Remove the tracker**.
Konzoli odpojíš v nastavení svého účtu na gowithme.club.

**Mám neupravený Switch.**
Neupravený Switch se na gowithme.club propojí přes kód přítele (Friend Code),
bez homebrew.

## Sestavení ze zdrojového kódu

Potřebuješ [devkitPro](https://devkitpro.org) s balíčky `switch-libjson-c` a `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Další platformy

- **Upravené konzole:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Oficiální účty:** PlayStation · Steam · Xbox · Nintendo · Discord, na [gowithme.club](https://gowithme.club)

## Podpora

[Podpora přes Telegram](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
pull requesty vítáme.

## Licence

[MIT](../../LICENSE).

Neoficiální homebrew bez vazby na společnost Nintendo a bez jejího schválení.
Nintendo Switch je ochranná známka společnosti Nintendo.
