<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: уся ігрова історія в одному профілі — з модифікованих консолей PS5, PS3 і Switch та офіційних акаунтів PlayStation, Steam, Xbox і Nintendo" width="100%"></a>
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
  <a href="README.ro.md" lang="ro">Română</a> ·
  <a href="README.th.md" lang="th">ไทย</a> ·
  <a href="README.vi.md" lang="vi">Tiếng Việt</a> ·
  <a href="README.id.md" lang="id">Bahasa Indonesia</a> ·
  <b>Українська</b> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Остання версія" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch з Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Ліцензія MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Homebrew-трекер часу гри з відкритим вихідним кодом для модифікованого
Nintendo Switch з Atmosphere CFW. Він записує час гри, ігрові сесії та зіграні
години в кожній грі й синхронізує їх із вашим профілем на
[gowithme.club](https://gowithme.club). Підписка Nintendo Switch Online не
потрібна. Один застосунок-інсталятор усе налаштовує й прив’язує консоль
за QR-кодом.

**Що потрібно:** Nintendo Switch з Atmosphere і меню homebrew, спосіб записати один файл на його SD-карту (кардридер або FTP) і безкоштовний акаунт на gowithme.club.<br>
**Перевірено на:** версії прошивки 19.0.0–23.5.0 з Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Профіль на gowithme.club з іграми для Switch: 196 годин гри та кількість годин у кожній грі" width="100%">
</p>

## Можливості

**На консолі**

- Записує кожну сесію: початок, кінець і тривалість.
- Вивантажує історію, накопичену до встановлення.
- Додає ігри лише того користувача, якого ви вибрали.
- Показує час після кожної гри, з оверлеєм Ultrahand.
- Досилає дні, зіграні без мережі.
- Працює 13 мовами.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="Сповіщення на консолі після гри: назва гри, тривалість сесії та загальний час" width="100%">
</p>

**У профілі на gowithme.club**

- Години в кожній грі та всі сесії по днях.
- Статус «зараз грає».
- Статистика: календар активності, рекорди, години за платформами.
- Один профіль для Switch, PlayStation, Xbox, Steam і ПК.
- Звіти за тиждень і місяць.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Статистика того самого профілю для Switch: години та ігри, календар активності, рекорди та години за місяцями" width="100%">
</p>

## Встановлення

1. Завантажте `gowithme.club_v<version>.nro` з
   [останнього релізу](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   і покладіть його в теку `switch` на SD-карті.
2. Відкрийте меню homebrew — через «Альбом» (Album) або будь-яку гру, запущену
   із затиснутою кнопкою R, — і запустіть **gowithme.club**. Інсталятор
   встановить модуль, запустить його без перезавантаження й покаже
   шестизначний код і QR-код.
3. Відскануйте QR-код телефоном або введіть код на
   [gowithme.club/switch](https://gowithme.club/switch). Увійдіть через Google,
   Telegram або Discord; під час першого входу буде створено новий акаунт.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="Інсталятор на консолі: «Link this console», шестизначний код і QR-код" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="Інсталятор після прив’язки: QR-код профілю" width="49%">
</p>

Файл конфігурації писати не потрібно. Щоб оновити, відкрийте інсталятор: якщо
вийшла новіша версія, він сам завантажить її з GitHub і замінить модуль на
місці. Версії до 1.5.0 оновлюються вручну: покладіть новий
`gowithme.club_v<version>.nro` в теку `switch` і відкрийте його. Модуль веде лог
у `config/gowithme.club/log.txt` на SD-карті.

## Часті запитання

**Як відстежувати час гри на модифікованому Switch?**
Відкрийте цей інсталятор і прив’яжіть консоль кодом, який він покаже. Після
цього сесії та години з’являться у вашому профілі.

**Чи потрібна підписка Nintendo Switch Online?**
Ні. Трекер зчитує журнал ігор консолі й не звертається до сервісів Nintendo.

**Чи враховує він ігри, у які грали до встановлення?**
Так. Під час першого запуску він надсилає історію запусків, що зберігається
в журналі ігор консолі.

**Чим він відрізняється від NX Activity Log?**
NX Activity Log показує журнал ігор консолі на самій консолі. Цей трекер
зчитує той самий журнал і надсилає його у ваш профіль на gowithme.club, де
години видно на сайті поруч з іншими вашими консолями та акаунтами.

**Одним Switch користуються кілька людей. Це проблема?**
Switch прив’язується до одного профілю gowithme.club. Під час прив’язки ви
вибираєте свого користувача, і в профіль потрапляють лише його ігри. Інших
користувачів можна додати в той самий профіль у налаштуваннях акаунта.

**Чи працює він без інтернету?**
Так. Дні без інтернету надсилаються з журналу, щойно консоль знову
з’явиться в мережі.

**Як його вимкнути?**
В оверлеї (Ultrahand або Tesla) відкрийте **Sysmodules** і вимкніть
`gowithme.club`.

**Чи встановився він? Чи працює?**
Знову відкрийте інсталятор: він покаже, чи працює модуль і чи прив’язана
консоль. Його також видно в меню Sysmodules в оверлеї.

**Що він надсилає?**
Title ID і назву гри, час початку й завершення сесії, час гри та нікнейм
профілю консолі.

**Як його видалити?**
Відкрийте інсталятор, натисніть Y, щоб відкрити Settings, а потім виберіть **Remove the tracker**.
Щоб відв’язати консоль, відключіть її в налаштуваннях на gowithme.club.

**У мене звичайний Switch, без модифікацій.**
Звичайний Switch підключається на сайті gowithme.club за кодом друга
(Friend Code), без homebrew.

## Збірка з вихідного коду

Потрібен [devkitPro](https://devkitpro.org) з `switch-libjson-c` і `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Інші платформи

- **Модифіковані консолі:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Офіційні акаунти:** PlayStation · Steam · Xbox · Nintendo · Discord — на [gowithme.club](https://gowithme.club)

## Підтримка

[Підтримка в Telegram](https://t.me/gowithme_club_support) ·
[Issues на GitHub](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
пул-реквести вітаються.

## Ліцензія

[MIT](../../LICENSE).

Неофіційний homebrew, не пов’язаний із Nintendo і не схвалений нею. Nintendo
Switch — торговельна марка Nintendo.
