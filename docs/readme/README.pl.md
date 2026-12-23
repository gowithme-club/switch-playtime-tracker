<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: cała historia gier w jednym profilu, z przerobionych konsol PS5, PS3 i Switch oraz z oficjalnych kont PlayStation, Steam, Xbox i Nintendo" width="100%"></a>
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
  <b>Polski</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Najnowsze wydanie" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch z Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licencja MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Otwartoźródłowy tracker czasu gry typu homebrew dla przerobionego Nintendo
Switch z CFW Atmosphere. Zapisuje czas gry, sesje i przegrane godziny w każdej
grze i synchronizuje je z profilem na [gowithme.club](https://gowithme.club).
Abonament Nintendo Switch Online nie jest potrzebny. Jedna aplikacja
instalacyjna wszystko konfiguruje i łączy konsolę przez kod QR.

**Wymagania:** Nintendo Switch z Atmosphere i menu homebrew, sposób na wgranie jednego pliku na kartę SD (czytnik kart lub FTP) oraz darmowe konto na gowithme.club.<br>
**Przetestowano:** oprogramowanie systemowe 19.0.0–23.5.0 z Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Profil na gowithme.club z grami na Switchu: 196 godzin gry i przegrane godziny w każdej grze" width="100%">
</p>

## Funkcje

**Na konsoli**

- Zapisuje każdą sesję gry: początek, koniec i długość.
- Wysyła historię sprzed instalacji.
- Dodaje tylko gry wybranego użytkownika.
- Z nakładką Ultrahand pokazuje czas gry po każdej grze.
- Uzupełnia dni rozegrane offline.
- Obsługuje 13 języków.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="Powiadomienie na konsoli po grze: nazwa gry, długość sesji i łączny czas" width="100%">
</p>

**W Twoim profilu na gowithme.club**

- Godziny w każdej grze i wszystkie sesje dzień po dniu.
- Status „gra teraz” na żywo.
- Statystyki: kalendarz aktywności, rekordy, godziny według platformy.
- Jeden profil dla Switcha, PlayStation, Xboksa, Steama i PC.
- Raporty tygodniowe i miesięczne.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Statystyki tego samego profilu dla Switcha: godziny i gry, kalendarz aktywności, rekordy i godziny w poszczególnych miesiącach" width="100%">
</p>

## Instalacja

1. Pobierz `gowithme.club_v<version>.nro` z
   [najnowszego wydania](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   i umieść go w folderze `switch` na karcie SD.
2. Otwórz menu homebrew (przez Album albo dowolną grę uruchomioną z wciśniętym R)
   i uruchom **gowithme.club**. Instalator zainstaluje moduł, uruchomi go bez
   restartu i pokaże sześciocyfrowy kod z kodem QR.
3. Zeskanuj kod QR telefonem albo wpisz kod na
   [gowithme.club/switch](https://gowithme.club/switch). Zaloguj się przez Google,
   Telegram lub Discord; przy pierwszym logowaniu powstanie nowe konto.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="Instalator na konsoli: Link this console, sześciocyfrowy kod i kod QR" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="Instalator po połączeniu: kod QR profilu" width="49%">
</p>

Bez pisania pliku konfiguracyjnego. Aby zaktualizować, otwórz instalator: gdy
wyjdzie nowsza wersja, sam pobierze ją z GitHuba i zastąpi moduł na miejscu.
Wersje starsze niż 1.5.0 aktualizuje się ręcznie: umieść nowy
`gowithme.club_v<version>.nro` w folderze `switch` i otwórz go.
Moduł zapisuje log w `config/gowithme.club/log.txt` na karcie SD.

## Najczęstsze pytania

**Jak śledzić czas gry na przerobionym Switchu?**
Otwórz ten instalator i połącz konsolę kodem, który pokaże. Sesje i godziny
pojawią się wtedy w profilu.

**Czy potrzebuję Nintendo Switch Online?**
Nie. Tracker odczytuje dziennik gier konsoli i nie łączy się z usługami
Nintendo.

**Czy liczy gry, w które grano przed instalacją?**
Tak. Przy pierwszym uruchomieniu wysyła historię uruchomień zapisaną
w dzienniku gier konsoli.

**Czym się różni od NX Activity Log?**
NX Activity Log pokazuje dziennik gier konsoli na samej konsoli. Ten tracker
odczytuje ten sam dziennik i wysyła go do profilu na gowithme.club, gdzie
godziny są w internecie obok innych konsol i kont.

**Kilka osób korzysta z jednego Switcha. Czy to problem?**
Switch łączy się z jednym profilem na gowithme.club. Podczas łączenia wybierasz
swojego użytkownika i do profilu trafiają tylko jego gry. Pozostałych
użytkowników możesz dodać do tego samego profilu w ustawieniach konta.

**Czy działa offline?**
Tak. Dni bez internetu są wysyłane z dziennika, gdy konsola znów połączy się
z siecią.

**Jak go wyłączyć?**
W sekcji **Sysmodules** nakładki (Ultrahand lub Tesla) wyłącz `gowithme.club`.

**Czy został zainstalowany? Czy działa?**
Otwórz ponownie instalator: pokaże, czy moduł działa i czy konsola jest
połączona. Widać go też w sekcji Sysmodules nakładki.

**Co jest wysyłane?**
Title ID i nazwa gry, czas rozpoczęcia i zakończenia sesji, czas gry i pseudonim
profilu konsoli.

**Jak go usunąć?**
Otwórz instalator, naciśnij Y, aby otworzyć Settings, a potem wybierz **Remove the tracker**.
Konsolę odłączysz w ustawieniach konta na gowithme.club.

**Mam Switcha bez przeróbek.**
Switcha bez przeróbek można połączyć na gowithme.club przez kod znajomego
(Friend Code), bez homebrew.

## Kompilacja ze źródeł

Potrzebujesz [devkitPro](https://devkitpro.org) z `switch-libjson-c` i `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Inne platformy

- **Przerobione konsole:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Oficjalne konta:** PlayStation · Steam · Xbox · Nintendo · Discord, na [gowithme.club](https://gowithme.club)

## Pomoc

[Pomoc na Telegramie](https://t.me/gowithme_club_support) ·
[Zgłoszenia na GitHubie](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
pull requesty są mile widziane.

## Licencja

[MIT](../../LICENSE).

Nieoficjalne homebrew, niepowiązane z firmą Nintendo ani przez nią
niezatwierdzone. Nintendo Switch jest znakiem towarowym firmy Nintendo.
