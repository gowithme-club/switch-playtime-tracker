<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker。gowithme.club：一份個人檔案，記錄所有遊戲歷程，來源包括已越獄或改機的PS5、PS3和Switch主機，以及PlayStation、Steam、Xbox和Nintendo官方帳號" width="100%"></a>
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
  <b>繁體中文</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="最新版本" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="使用Atmosphere的Switch" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT授權條款" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

開源的自製遊玩時間追蹤器，適用於執行Atmosphere CFW的改機Nintendo Switch。它會記錄每款遊戲的遊玩時間、每次遊玩紀錄和遊玩時數，並同步至你在[gowithme.club](https://gowithme.club)的個人檔案。不需要Nintendo Switch Online。只要一個安裝程式即可完成設定，並透過QR碼連結主機。

**需求**：執行Atmosphere並可使用自製軟體選單（homebrew menu）的Nintendo Switch、能將檔案放入SD卡的方式（讀卡機或FTP），以及免費的gowithme.club帳號。<br>
**測試環境**：韌體19.0.0–23.5.0搭配Atmosphere 1.10.1–1.12.2。

<p align="center">
  <img src="../../.github/assets/profile.png" alt="顯示Switch遊戲的gowithme.club個人檔案：總遊玩時間196小時，以及每款遊戲的遊玩時數" width="100%">
</p>

## 功能

**在主機上**

- 記錄每次遊玩：開始、結束與時長。
- 上傳安裝之前的歷史紀錄。
- 只加入你所選使用者的遊戲。
- 每次遊戲結束後顯示遊玩時間（需搭配Ultrahand Overlay選單）。
- 補傳離線遊玩的日子。
- 支援 13 種語言。

<p align="center">
  <img src="../../.github/assets/notification.png" alt="遊戲結束後主機上的通知：遊戲名稱、本次遊玩時長與累計時長" width="100%">
</p>

**在你的 gowithme.club 個人檔案上**

- 每款遊戲的時數與按日排列的全部遊玩紀錄。
- 即時「正在遊玩」狀態。
- 統計：活動日曆、個人紀錄、各平台時數。
- Switch、PlayStation、Xbox、Steam 和 PC 匯於一個檔案。
- 週報與月報。

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="同一份個人檔案的Switch統計資料：時數和遊戲數、活動日曆、個人紀錄，以及每月時數" width="100%">
</p>

## 安裝

1. 從[最新版本](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)下載`gowithme.club_v<version>.nro`，放入SD卡的`switch`資料夾。
2. 開啟自製軟體選單（homebrew menu；從「相簿」進入，或按住R鍵啟動任一遊戲），然後啟動**gowithme.club**。它會安裝模組，不需重新開機即可啟動，並顯示6位數驗證碼和QR碼。
3. 用手機掃描QR碼，或在[gowithme.club/switch](https://gowithme.club/switch)輸入驗證碼。使用Google、Telegram或Discord登入；首次登入時會自動建立新帳號。

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="主機上的安裝程式：「連動這台主機」、6位數驗證碼和QR碼" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="連結後的安裝程式：個人檔案的QR碼" width="49%">
</p>

不用編寫設定檔。若要更新，開啟安裝程式即可：如有新版本，它會自動從GitHub下載，並直接替換模組。1.5.0之前的版本需要手動更新：將新的`gowithme.club_v<version>.nro`放入`switch`資料夾並開啟。模組的日誌會寫入SD卡的`config/gowithme.club/log.txt`。

## 常見問題

**如何在改機的Switch上記錄遊玩時間？**
開啟這個安裝程式，再用它顯示的驗證碼連結主機。之後遊玩紀錄和時數就會顯示在你的個人檔案上。

**需要Nintendo Switch Online嗎？**
不需要。追蹤器會讀取主機的遊玩日誌，不會連線至任天堂的服務。

**安裝前玩過的遊戲也會計算嗎？**
會。首次執行時，它會上傳主機遊玩日誌中保存的遊戲啟動紀錄。

**和NX Activity Log有什麼不同？**
NX Activity Log在主機上顯示主機的遊玩日誌。這個追蹤器讀取同一份日誌，並傳送至你的gowithme.club個人檔案，讓時數和你的其他主機及帳號一起顯示在網頁上。

**多人共用一台Switch，會有問題嗎？**
一台Switch只能連結到一份gowithme.club個人檔案。連結時選擇你的使用者，只會加入該使用者的遊戲。其他使用者可以在帳號設定中新增到同一份個人檔案。

**可以離線使用嗎？**
可以。沒有網路的那幾天，會在主機恢復連線後從日誌傳送。

**如何關閉？**
在Overlay選單（Ultrahand或Tesla）的**Sysmodules**中關閉`gowithme.club`。

**安裝成功了嗎？正在執行嗎？**
再次開啟安裝程式：它會顯示模組是否正在執行，以及主機是否已連結。Overlay選單的Sysmodules中也會列出它。

**會傳送哪些資料？**
遊戲的Title ID和名稱、每次遊玩的開始與結束時間、遊玩時間，以及主機使用者的暱稱。

**如何移除？**
開啟安裝程式，按Y進入設定，再選擇**移除追蹤器**。若要取消連結主機，請前往gowithme.club的設定，中斷與這台主機的連結。

**我的Switch沒有改機。**
未改機的Switch可以在gowithme.club上透過好友編號連結，不需要任何自製軟體。

## 從原始碼建置

需要[devkitPro](https://devkitpro.org)，以及`switch-libjson-c`和`switch-curl`：

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## 其他平台

- **已越獄或改機的主機**：[PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **官方帳號**：PlayStation · Steam · Xbox · Nintendo · Discord，請在[gowithme.club](https://gowithme.club)上連結

## 支援

[Telegram支援](https://t.me/gowithme_club_support) · [GitHub Issues](https://github.com/gowithme-club/switch-playtime-tracker/issues) · 歡迎提交Pull Request。

## 授權條款

[MIT](../../LICENSE).

非官方自製軟體，與任天堂無關，亦未獲其認可。Nintendo Switch為任天堂的商標。
