<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker。gowithme.club：一份个人资料，记录全部游戏历程，涵盖已越狱或装有自制系统的PS5、PS3和Switch主机，以及PlayStation、Steam、Xbox和Nintendo官方账号" width="100%"></a>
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
  <b>简体中文</b> ·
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
  <img alt="运行Atmosphere的Switch" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT许可证" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

一款开源的自制游戏时长追踪器，适用于运行Atmosphere自制系统（CFW）的Nintendo Switch。它会记录每款游戏的游戏时长、游玩记录和游玩小时数，并同步到你在[gowithme.club](https://gowithme.club)上的个人资料。无需Nintendo Switch Online。只需一个安装程序即可完成安装，并通过二维码关联主机。

**运行要求**：运行Atmosphere并可打开自制软件菜单（homebrew menu）的Nintendo Switch，可向其SD卡传入文件的读卡器或FTP，以及一个免费的gowithme.club账号。<br>
**测试环境**：固件19.0.0–23.5.0搭配Atmosphere 1.10.1–1.12.2。

<p align="center">
  <img src="../../.github/assets/profile.png" alt="gowithme.club个人资料中的Switch游戏：共196小时游戏时长，以及每款游戏的游玩时长" width="100%">
</p>

## 功能

**在主机上**

- 记录每次游玩：开始、结束和时长。
- 上传安装之前的历史记录。
- 只添加你所选用户的游戏。
- 每次游戏结束后显示游玩时间（需配合Ultrahand悬浮菜单）。
- 补传离线游玩的日子。
- 支持 13 种语言。

<p align="center">
  <img src="../../.github/assets/notification.png" alt="游戏结束后主机上的通知：游戏名称、本次游玩时长和累计时长" width="100%">
</p>

**在你的 gowithme.club 个人主页上**

- 每款游戏的时长和按天排列的全部游玩记录。
- 实时“正在游玩”状态。
- 统计：活动日历、个人纪录、各平台时长。
- Switch、PlayStation、Xbox、Steam 和 PC 汇于一个主页。
- 周报和月报。

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="同一份个人资料的Switch统计数据：游玩时长和游戏数、活动日历、个人纪录和每月游玩时长" width="100%">
</p>

## 安装

1. 从[最新版本](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)下载`gowithme.club_v<version>.nro`，放入SD卡的`switch`文件夹。
2. 打开自制软件菜单（homebrew menu）：从“相册”进入，或在启动任意游戏时按住R键。然后运行**gowithme.club**。它会安装模块，无需重启即可启动模块，并显示六位验证码和二维码。
3. 用手机扫描二维码，或在[gowithme.club/switch](https://gowithme.club/switch)输入验证码。使用Google、Telegram或Discord登录；首次登录时会自动创建新账号。

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="主机上的安装程序：“连动这台主机”、六位验证码和二维码" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="关联后的安装程序：个人资料的二维码" width="49%">
</p>

无需编写配置文件。更新时，打开安装程序即可：如有新版本，它会自动从GitHub下载，并直接替换模块。1.5.0之前的版本需要手动更新：将新的`gowithme.club_v<version>.nro`放入`switch`文件夹并打开。模块的日志保存在SD卡的`config/gowithme.club/log.txt`中。

## 常见问题

**如何在运行自制系统的Switch上记录游戏时长？**
打开安装程序，用它显示的验证码关联主机。之后，游玩记录和游玩时长就会显示在你的个人资料上。

**需要Nintendo Switch Online吗？**
不需要。追踪器读取的是主机的游玩日志，不会连接Nintendo的服务。

**会统计安装之前玩过的游戏吗？**
会。首次运行时，它会上传主机游玩日志中保存的启动记录。

**它和NX Activity Log有什么不同？**
NX Activity Log在主机上显示主机的游玩日志。本追踪器读取同一份日志，并发送到你的gowithme.club个人资料，让这些游玩时长与你的其他主机和账号一起显示在网页上。

**几个人共用一台Switch，会有问题吗？**
一台Switch只能关联到一份gowithme.club个人资料。关联时选择你的用户，只有该用户的游戏会被添加。其他用户可以在账号设置中添加到同一份个人资料。

**离线时能用吗？**
能。没有网络期间的游玩记录，会在主机重新联网后从日志中发送。

**如何关闭它？**
在悬浮菜单（Ultrahand或Tesla）的**Sysmodules**中关闭`gowithme.club`。

**安装成功了吗？正在运行吗？**
再次打开安装程序：它会显示模块是否在运行，以及主机是否已关联。悬浮菜单的Sysmodules中也会列出它。

**会发送哪些数据？**
游戏的Title ID和名称、每次游玩的开始和结束时间、游戏时长，以及主机用户的昵称。

**如何卸载？**
打开安装程序，按Y进入设置，再选择**卸载追踪器**。如需解除主机关联，请前往gowithme.club的设置，断开这台主机的连接。

**我的Switch没有装自制系统。**
没有装自制系统的Switch可以在gowithme.club上通过好友编号关联，无需任何自制软件。

## 从源码构建

需要安装[devkitPro](https://devkitpro.org)以及`switch-libjson-c`和`switch-curl`：

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## 其他平台

- **已越狱或装有自制系统的主机**：[PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **官方账号**：PlayStation · Steam · Xbox · Nintendo · Discord，可在[gowithme.club](https://gowithme.club)上关联

## 支持

[Telegram支持](https://t.me/gowithme_club_support) · [GitHub Issues](https://github.com/gowithme-club/switch-playtime-tracker/issues) · 欢迎提交Pull Request。

## 许可证

[MIT](../../LICENSE).

非官方自制软件，与Nintendo无关联，也未获得其认可。Nintendo Switch是Nintendo的商标。
