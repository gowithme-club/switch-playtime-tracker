<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker。gowithme.club：脱獄・CFW導入済みのPS5、PS3、Switchと、PlayStation、Steam、Xbox、Nintendoの公式アカウントから、すべてのゲーム履歴をひとつのプロフィールに" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <b>日本語</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="最新リリース" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Atmosphere導入済みのSwitch" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MITライセンス" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

CFWのAtmosphereを導入したNintendo Switch向けの、オープンソースのhomebrewプレイ時間トラッカーです。ゲームごとのプレイ時間、プレイ履歴、総プレイ時間を記録し、[gowithme.club](https://gowithme.club)のプロフィールに同期します。Nintendo Switch Onlineへの加入は不要です。インストーラーアプリひとつでセットアップでき、QRコードで本体をリンクできます。

**必要なもの**：Atmosphereとhomebrewメニューが使えるNintendo Switch、SDカードにファイルをひとつ置く手段（カードリーダーまたはFTP）、gowithme.clubの無料アカウント。<br>
**動作確認環境**：ファームウェア19.0.0–23.5.0とAtmosphere 1.10.1–1.12.2。

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Switchのゲームを表示したgowithme.clubのプロフィール：総プレイ時間196時間と、ゲームごとのプレイ時間" width="100%">
</p>

## 機能

**本体で**

- すべてのプレイセッションを記録：開始、終了、長さ。
- インストール前の履歴もアップロード。
- 選んだユーザーのゲームだけを追加。
- ゲーム終了のたびにプレイ時間を表示（Ultrahandオーバーレイを使用）。
- オフラインで遊んだ日もあとから反映。
- 13言語に対応。

<p align="center">
  <img src="../../.github/assets/notification.png" alt="ゲーム終了後に本体に表示される通知：ゲーム名、セッションの長さ、合計プレイ時間" width="100%">
</p>

**gowithme.clubのプロフィールで**

- ゲームごとのプレイ時間と日ごとの全セッション。
- 「プレイ中」をリアルタイム表示。
- 統計：アクティビティカレンダー、自己ベスト、プラットフォーム別の時間。
- Switch、PlayStation、Xbox、Steam、PCをひとつのプロフィールに。
- 週間・月間レポート。

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="同じプロフィールのSwitchの統計：プレイ時間、ゲーム数、アクティビティカレンダー、自己ベスト、月別のプレイ時間" width="100%">
</p>

## インストール

1. [最新リリース](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)から`gowithme.club_v<version>.nro`をダウンロードし、SDカードの`switch`フォルダに置きます。
2. homebrewメニュー（「アルバム」、またはRボタンを押しながら起動した任意のゲーム）を開き、**gowithme.club**を起動します。モジュールがインストールされ、再起動なしで起動し、6桁のコードとQRコードが表示されます。
3. スマートフォンでQRコードを読み取るか、[gowithme.club/switch](https://gowithme.club/switch)でコードを入力します。Google、Telegram、Discordのいずれかでサインインしてください。初回のサインイン時に新しいアカウントが作成されます。

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="本体上のインストーラー：「この本体を連携」、6桁のコード、QRコード" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="リンク後のインストーラー：プロフィールのQRコード" width="49%">
</p>

設定ファイルの作成は不要です。アップデートするには、インストーラーを開きます。新しいリリースがあれば、GitHubから自動でダウンロードし、モジュールをその場で置き換えます。1.5.0より前のバージョンは手動でアップデートします。新しい`gowithme.club_v<version>.nro`を`switch`フォルダに置いて開いてください。モジュールのログはSDカードの`config/gowithme.club/log.txt`に出力されます。

## よくある質問

**CFW導入済みのSwitchでプレイ時間を記録するには？**
このインストーラーを開き、表示されるコードで本体をリンクします。すると、プレイ履歴とプレイ時間がプロフィールに表示されます。

**Nintendo Switch Onlineへの加入は必要ですか？**
いいえ。トラッカーは本体のプレイログを読み取るだけで、任天堂のサービスには接続しません。

**インストール前にプレイしたゲームも記録されますか？**
はい。初回の起動時に、本体のプレイログに残っている起動履歴をアップロードします。

**NX Activity Logとの違いは？**
NX Activity Logは、本体のプレイログを本体上で表示します。このトラッカーは同じプレイログを読み取ってgowithme.clubのプロフィールに送信するので、プレイ時間をほかのゲーム機やアカウントと並べてWebで確認できます。

**1台のSwitchを複数人で使っています。問題はありますか？**
1台のSwitchは、ひとつのgowithme.clubのプロフィールにリンクされます。リンクするときに自分のユーザーを選び、そのユーザーのゲームだけが追加されます。ほかのユーザーは、アカウント設定から同じプロフィールに追加できます。

**オフラインでも使えますか？**
はい。インターネットに接続できなかった日の分も、本体が再びオンラインになるとプレイログから送信されます。

**オフにするには？**
オーバーレイ（UltrahandまたはTesla）の**Sysmodules**で`gowithme.club`をオフにします。

**正しくセットアップされたか、動作中かを確認するには？**
インストーラーをもう一度開いてください。モジュールが動作しているか、本体がリンクされているかが表示されます。オーバーレイのSysmodulesにも表示されます。

**何が送信されますか？**
ゲームのタイトルIDと名前、プレイの開始・終了時刻、プレイ時間、本体のユーザーのニックネームです。

**アンインストールするには？**
インストーラーを開き、Yで設定を開いてから、**トラッカーを削除**を選びます。本体のリンクを解除するには、gowithme.clubの設定で本体の連携を解除してください。

**CFWを導入していないSwitchを使っています。**
CFWを導入していないSwitchも、homebrewなしでフレンドコードを使ってgowithme.clubにリンクできます。

## ソースからビルド

`switch-libjson-c`と`switch-curl`を導入した[devkitPro](https://devkitpro.org)が必要です。

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## ほかのプラットフォーム

- **脱獄・CFW導入済みのゲーム機**：[PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **公式アカウント**：PlayStation · Steam · Xbox · Nintendo · Discord（[gowithme.club](https://gowithme.club)でリンク）

## サポート

[Telegramサポート](https://t.me/gowithme_club_support) · [GitHub Issues](https://github.com/gowithme-club/switch-playtime-tracker/issues) · プルリクエストも歓迎します。

## ライセンス

[MIT](../../LICENSE).

非公式のhomebrewであり、任天堂とは提携しておらず、同社の承認も受けていません。Nintendo Switchは任天堂の商標です。
