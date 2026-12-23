<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: seluruh riwayat game Anda dalam satu profil, dari konsol PS5, PS3, dan Switch yang dimodifikasi serta akun resmi PlayStation, Steam, Xbox, dan Nintendo" width="100%"></a>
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
  <b>Bahasa Indonesia</b> ·
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Rilis terbaru" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch dengan Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Lisensi MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Pelacak waktu bermain homebrew open source untuk Nintendo Switch yang sudah
dimodifikasi dengan CFW Atmosphere. Pelacak ini mencatat waktu bermain, sesi
bermain, dan jam bermain di setiap game, lalu menyinkronkannya ke profil Anda di
[gowithme.club](https://gowithme.club). Tidak perlu Nintendo Switch Online.
Satu aplikasi installer memasang semuanya dan menautkan konsol lewat kode QR.

**Persyaratan:** Nintendo Switch dengan Atmosphere dan menu homebrew, cara untuk menyalin satu file ke kartu SD-nya (pembaca kartu atau FTP), serta akun gowithme.club gratis.<br>
**Diuji pada:** firmware 19.0.0–23.5.0 dengan Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Profil gowithme.club yang menampilkan game Switch: 196 jam waktu bermain dan jam bermain di setiap game" width="100%">
</p>

## Fitur

**Di konsol**

- Mencatat setiap sesi bermain: mulai, selesai, dan durasi.
- Mengunggah riwayat sebelum pemasangan.
- Hanya menambahkan game dari pengguna yang Anda pilih.
- Menampilkan waktu bermain setelah setiap game, dengan overlay Ultrahand.
- Menyusulkan hari-hari bermain saat offline.
- Mendukung 13 bahasa.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="Notifikasi di konsol setelah bermain: nama game, lama sesi, dan total waktu" width="100%">
</p>

**Di profil gowithme.club Anda**

- Jam per game dan semua sesi per hari.
- Status “sedang bermain” secara langsung.
- Statistik: kalender aktivitas, rekor, jam per platform.
- Satu profil untuk Switch, PlayStation, Xbox, Steam, dan PC.
- Laporan mingguan dan bulanan.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Statistik Switch dari profil yang sama: jam dan game, kalender aktivitas, rekor, serta jam per bulan" width="100%">
</p>

## Instalasi

1. Unduh `gowithme.club_v<version>.nro` dari
   [rilis terbaru](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   lalu salin ke folder `switch` di kartu SD.
2. Buka menu homebrew (lewat Album, atau game apa pun yang dijalankan sambil
   menahan R) lalu jalankan **gowithme.club**. Aplikasi ini memasang modul,
   menjalankannya tanpa restart, dan menampilkan kode enam digit beserta kode
   QR.
3. Pindai kode QR dengan ponsel atau masukkan kode di
   [gowithme.club/switch](https://gowithme.club/switch). Masuk dengan Google,
   Telegram, atau Discord; akun baru dibuat saat pertama kali masuk.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="Installer di konsol: “Link this console”, kode enam digit, dan kode QR" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="Installer setelah konsol tertaut: kode QR profil" width="49%">
</p>

Tidak perlu menulis file konfigurasi. Untuk memperbarui, buka installer: jika
ada rilis yang lebih baru, installer akan mengunduhnya sendiri dari GitHub dan
langsung mengganti modul lama. Versi sebelum 1.5.0 diperbarui secara manual:
salin `gowithme.club_v<version>.nro` yang baru ke folder `switch`, lalu buka.
Modul menulis log ke `config/gowithme.club/log.txt` di kartu SD.

## Pertanyaan umum

**Bagaimana cara melacak waktu bermain di Switch yang sudah dimodifikasi?**
Buka installer ini dan tautkan konsol dengan kode yang ditampilkan. Setelah itu,
sesi dan jam bermain akan muncul di profil Anda.

**Apakah perlu Nintendo Switch Online?**
Tidak. Pelacak membaca jurnal bermain konsol dan tidak menghubungi layanan
Nintendo.

**Apakah game yang dimainkan sebelum instalasi ikut dihitung?**
Ya. Saat pertama kali dijalankan, pelacak mengunggah riwayat peluncuran game
yang tersimpan di jurnal bermain konsol.

**Apa bedanya dengan NX Activity Log?**
NX Activity Log menampilkan jurnal bermain konsol di konsol itu sendiri.
Pelacak ini membaca jurnal yang sama dan mengirimkannya ke profil Anda di
gowithme.club, tempat jam bermain bisa dilihat di web bersama konsol dan akun
Anda yang lain.

**Beberapa orang memakai satu Switch. Apakah itu masalah?**
Satu Switch tertaut ke satu profil gowithme.club. Saat menautkannya, Anda
memilih pengguna Anda, dan hanya game pengguna itu yang ditambahkan. Pengguna
lain bisa ditambahkan ke profil yang sama di pengaturan akun Anda.

**Apakah bisa bekerja offline?**
Bisa. Hari-hari tanpa internet dikirim dari jurnal setelah konsol kembali
online.

**Bagaimana cara mematikannya?**
Di menu **Sysmodules** pada overlay (Ultrahand atau Tesla), matikan
`gowithme.club`.

**Apakah sudah terpasang? Apakah sedang berjalan?**
Buka lagi installer: di sana terlihat apakah modul berjalan dan apakah konsol
sudah tertaut. Menu Sysmodules pada overlay juga menampilkannya.

**Data apa saja yang dikirim?**
Title ID dan nama game, waktu mulai dan selesai sesi, waktu bermain, dan nama
panggilan profil konsol.

**Bagaimana cara menghapusnya?**
Buka installer, tekan Y untuk Settings, lalu pilih **Remove the tracker**.
Untuk menghapus tautan konsol, putuskan koneksinya di pengaturan akun Anda di
gowithme.club.

**Switch saya tidak dimodifikasi.**
Switch tanpa modifikasi bisa ditautkan di gowithme.club lewat kode teman
(Friend Code), tanpa homebrew.

## Build dari kode sumber

Anda memerlukan [devkitPro](https://devkitpro.org) dengan `switch-libjson-c` dan `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Platform lain

- **Konsol yang dimodifikasi:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Akun resmi:** PlayStation · Steam · Xbox · Nintendo · Discord, di [gowithme.club](https://gowithme.club)

## Dukungan

[Dukungan di Telegram](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
pull request dipersilakan.

## Lisensi

[MIT](../../LICENSE).

Homebrew tidak resmi, tidak berafiliasi dengan maupun didukung oleh Nintendo.
Nintendo Switch adalah merek dagang Nintendo.
