<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Трекер игрового времени для Switch. gowithme.club: вся игровая история в одном профиле — прошитые PS5, PS3 и Switch и официальные аккаунты PlayStation, Steam, Xbox и Nintendo" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <b>Русский</b> ·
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
  <a href="README.ro.md" lang="ro">Română</a> ·
  <a href="README.th.md" lang="th">ไทย</a> ·
  <a href="README.vi.md" lang="vi">Tiếng Việt</a> ·
  <a href="README.id.md" lang="id">Bahasa Indonesia</a> ·
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Последний релиз" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch с Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Лицензия MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Время в играх на прошитой Nintendo Switch

Модуль для Atmosphere с открытым кодом: считает, сколько часов наиграно в каждой
игре на прошитой Nintendo Switch, и отправляет время и сессии в ваш профиль на
[gowithme.club](https://gowithme.club). Nintendo Switch Online не нужен.
Ставится одним приложением-установщиком, которое само настраивает модуль и
привязывает консоль по QR-коду.

**Нужно:** Nintendo Switch с Atmosphere и меню homebrew, способ положить один файл на SD-карту (картридер или FTP) и бесплатный аккаунт gowithme.club.<br>
**Проверено:** прошивки 19.0.0–23.5.0 с Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.ru.png" alt="Профиль на gowithme.club с играми Switch: 196 часов и время в каждой игре" width="100%">
</p>

## Возможности

**На консоли**

- Записывает каждую сессию: начало, конец и длительность.
- Выгружает историю, накопленную до установки.
- Добавляет игры только того пользователя, которого вы выбрали.
- Показывает время после каждой игры, с оверлеем Ultrahand.
- Досылает дни, сыгранные без сети.
- Работает на 13 языках.

<p align="center">
  <img src="../../.github/assets/notification.ru.png" alt="Уведомление на консоли после игры: название игры, длина сессии и общее время" width="100%">
</p>

**В профиле на gowithme.club**

- Часы в каждой игре и все сессии по дням.
- Статус «сейчас играет».
- Статистика: календарь активности, рекорды, часы по платформам.
- Один профиль для Switch, PlayStation, Xbox, Steam и ПК.
- Отчёты за неделю и месяц.

<p align="center">
  <img src="../../.github/assets/profile-stats.ru.png" alt="Статистика того же профиля по Switch: часы и игры, календарь активности, рекорды и часы по месяцам" width="100%">
</p>

## Установка

1. Скачайте `gowithme.club_v<версия>.nro` из
   [последнего релиза](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   и положите его в папку `switch` на SD-карте.
2. Откройте меню homebrew («Альбом» или любая игра, запущенная с зажатой R)
   и запустите **gowithme.club**. Установщик поставит модуль, запустит его без
   перезагрузки и покажет шестизначный код с QR-кодом.
3. Отсканируйте QR-код телефоном или введите код на
   [gowithme.club/switch](https://gowithme.club/switch). Войдите через Google,
   Telegram или Discord; аккаунт создастся при первом входе.

<p align="center">
  <img src="../../.github/assets/installer-pairing.ru.png" alt="Установщик на консоли: «Привяжите консоль», шестизначный код и QR-код" width="49%">
  <img src="../../.github/assets/installer-linked.ru.png" alt="Установщик после привязки: QR-код профиля" width="49%">
</p>

Конфиг писать не нужно. Для обновления откройте установщик: если вышла новая
версия, он сам скачает её с GitHub и заменит модуль на месте. Версии до 1.5.0
обновляются вручную: положите новый `gowithme.club_v<версия>.nro` в папку
`switch` и откройте его. Лог модуля — `config/gowithme.club/log.txt` на SD-карте.

## Вопросы

**Как считать игровое время на прошитой Switch?**
Откройте этот установщик и привяжите консоль кодом с экрана. Сессии и часы
появятся в профиле.

**Нужен ли Nintendo Switch Online?**
Нет. Трекер читает журнал активности консоли и не обращается к сервисам Nintendo.

**Посчитает игры, сыгранные до установки?**
Да. При первом запуске он выгружает историю запусков из журнала консоли.

**Чем это отличается от NX Activity Log?**
NX Activity Log показывает журнал активности на самой консоли. Этот трекер читает
тот же журнал и отправляет его в ваш профиль на gowithme.club: часы видны в
браузере рядом с другими консолями и аккаунтами.

**Switch общая на несколько человек. Это проблема?**
Switch привязывается к одному профилю gowithme.club. При привязке вы выбираете
своего пользователя, и в профиль попадают только его игры. Остальных можно
добавить в тот же профиль в настройках аккаунта.

**Работает без интернета?**
Да. Дни без сети отправляются из журнала, когда консоль снова выйдет в интернет.

**Как выключить?**
В оверлее, в разделе **Sysmodules** (Ultrahand или Tesla), выключите `gowithme.club`.

**Установилось ли? Работает ли?**
Откройте установщик снова: он покажет, работает ли модуль и привязана ли
консоль. В разделе Sysmodules оверлея модуль тоже виден.

**Что он отправляет?**
Title ID и название игры, время начала и конца сессии, игровое время и ник
профиля консоли.

**Как удалить?**
Откройте установщик, нажмите Y «Настройки», затем выберите **«Удалить трекер»**.
Чтобы отвязать консоль, отключите её в настройках gowithme.club.

**У меня обычная Switch без прошивки.**
Обычная Switch подключается на gowithme.club по Friend Code, без homebrew.

## Сборка из исходников

Нужен [devkitPro](https://devkitpro.org) с `switch-libjson-c` и `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<версия>.nro
```

## Другие платформы

- **Прошитые консоли:** [трекер для PS5](https://github.com/gowithme-club/ps5-playtime-tracker) · [трекер для PS3](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Официальные аккаунты:** PlayStation · Steam · Xbox · Nintendo · Discord — на [gowithme.club](https://gowithme.club)

## Поддержка

[Поддержка в Telegram](https://t.me/gowithme_club_support) ·
[issues на GitHub](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
пулреквесты приветствуются.

## Лицензия

[MIT](../../LICENSE).

Неофициальный homebrew, не связан с Nintendo и не одобрен ею. Nintendo Switch —
товарный знак Nintendo.
