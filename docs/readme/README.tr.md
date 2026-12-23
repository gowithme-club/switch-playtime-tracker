<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: tüm oyun geçmişiniz tek profilde, modlu PS5, PS3 ve Switch konsollarından ve resmî PlayStation, Steam, Xbox ve Nintendo hesaplarından" width="100%"></a>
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
  <b>Türkçe</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Son sürüm" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Atmosphere yüklü Switch" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT lisansı" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Atmosphere CFW çalıştıran modlu Nintendo Switch için açık kaynaklı homebrew
oynama süresi takip aracı. Her oyundaki oynama süresini, oyun oturumlarını ve
oynanan saatleri kaydeder ve [gowithme.club](https://gowithme.club) profilinize
aktarır. Nintendo Switch Online gerekmez. Tek bir yükleyici uygulama her şeyi
kurar ve konsolu QR koduyla ilişkilendirir.

**Gerekenler:** homebrew menüsüne erişilebilen, Atmosphere çalıştıran bir Nintendo Switch; SD karta bir dosya kopyalamanın bir yolu (kart okuyucu veya FTP) ve ücretsiz bir gowithme.club hesabı.<br>
**Test edilen sürüm:** sistem yazılımı 19.0.0–23.5.0, Atmosphere 1.10.1–1.12.2 ile.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Switch oyunlarını gösteren bir gowithme.club profili: 196 saat oynama süresi ve her oyunda oynanan saatler" width="100%">
</p>

## Özellikler

**Konsolda**

- Her oyun oturumunu kaydeder: başlangıç, bitiş ve süre.
- Kurulumdan önceki geçmişi yükler.
- Yalnızca seçtiğiniz kullanıcının oyunlarını ekler.
- Ultrahand overlay'iyle her oyundan sonra oynama sürenizi gösterir.
- Çevrimdışı oynanan günleri sonradan ekler.
- 13 dili destekler.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="Oyundan sonra konsoldaki bildirim: oyunun adı, oturumun süresi ve toplam süre" width="100%">
</p>

**gowithme.club profilinizde**

- Oyun başına saatler ve gün gün tüm oturumlar.
- Canlı “şu anda oynuyor” durumu.
- İstatistikler: etkinlik takvimi, rekorlar, platforma göre saatler.
- Switch, PlayStation, Xbox, Steam ve PC için tek profil.
- Haftalık ve aylık raporlar.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Aynı profilin Switch istatistikleri: saatler ve oyunlar, etkinlik takvimi, rekorlar ve aylara göre saatler" width="100%">
</p>

## Kurulum

1. [Son sürüm](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   sayfasından `gowithme.club_v<version>.nro` dosyasını indirin ve SD karttaki `switch`
   klasörüne koyun.
2. Albüm (Album) uygulamasını açarak ya da R tuşunu basılı tutup herhangi bir
   oyunu başlatarak homebrew menüsüne girin ve **gowithme.club** uygulamasını
   çalıştırın. Modülü kurar, yeniden başlatmadan çalıştırır ve QR koduyla
   birlikte altı haneli bir kod gösterir.
3. QR kodunu telefonunuzla tarayın ya da kodu
   [gowithme.club/switch](https://gowithme.club/switch) adresinde girin. Google,
   Telegram veya Discord ile giriş yapın; ilk girişte yeni bir hesap oluşturulur.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="Konsoldaki yükleyici: “Link this console”, altı haneli kod ve QR kodu" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="İlişkilendirmeden sonra yükleyici: profilin QR kodu" width="49%">
</p>

Yapılandırma dosyası yazmanız gerekmez. Güncellemek için yükleyiciyi açın; daha
yeni bir sürüm çıktıysa onu GitHub'dan kendisi indirir ve modülü yerinde
değiştirir. 1.5.0'dan önceki sürümler elle güncellenir: yeni
`gowithme.club_v<version>.nro` dosyasını `switch` klasörüne koyup açın. Modül,
kayıtlarını SD karttaki `config/gowithme.club/log.txt` dosyasına yazar.

## Sık sorulan sorular

**Modlu Switch'te oynama süresi nasıl takip edilir?**
Bu yükleyiciyi açın ve gösterdiği kodla konsolu ilişkilendirin. Ardından
oturumlar ve saatler profilinizde görünür.

**Nintendo Switch Online gerekir mi?**
Hayır. Takip aracı konsolun oyun günlüğünü okur ve Nintendo hizmetlerine
bağlanmaz.

**Kurulumdan önce oynanan oyunları da sayar mı?**
Evet. İlk çalıştırmada konsolun oyun günlüğünde tutulan başlatma geçmişini
gönderir.

**NX Activity Log'dan farkı ne?**
NX Activity Log, konsolun oyun günlüğünü konsolun kendisinde gösterir. Bu takip
aracı aynı günlüğü okur ve gowithme.club profilinize gönderir; orada
saatleriniz diğer konsollarınız ve hesaplarınızla yan yana internette görünür.

**Bir Switch'i birkaç kişi kullanıyor. Sorun olur mu?**
Bir Switch tek bir gowithme.club profiliyle ilişkilendirilir. İlişkilendirirken
kendi kullanıcınızı seçersiniz ve yalnızca o kullanıcının oyunları eklenir.
Diğer kullanıcılar hesap ayarlarınızdan aynı profile eklenebilir.

**Çevrimdışı çalışır mı?**
Evet. İnternetsiz geçen günler, konsol yeniden çevrimiçi olunca günlükten
gönderilir.

**Nasıl kapatılır?**
Overlay'deki (Ultrahand veya Tesla) **Sysmodules** menüsünde `gowithme.club`
modülünü kapatın.

**Kuruldu mu? Çalışıyor mu?**
Yükleyiciyi yeniden açın: modülün çalışıp çalışmadığını ve konsolun
ilişkilendirilip ilişkilendirilmediğini gösterir. Overlay'deki Sysmodules
menüsünde de listelenir.

**Neler gönderiliyor?**
Oyunun title ID'si ve adı, oturumların başlangıç ve bitiş zamanları, oynama
süresi ve konsol profilinin takma adı.

**Nasıl kaldırılır?**
Yükleyiciyi açın, Settings için Y tuşuna basın, ardından **Remove the tracker** seçeneğini seçin.
Konsolun ilişkisini kesmek için gowithme.club ayarlarınızda bağlantısını kesin.

**Modsuz bir Switch'im var.**
Modsuz bir Switch, homebrew olmadan Arkadaş Kodu (Friend Code) ile
gowithme.club sitesinde bağlanır.

## Kaynaktan derleme

`switch-libjson-c` ve `switch-curl` paketleriyle birlikte
[devkitPro](https://devkitpro.org) gerekir:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Diğer platformlar

- **Modlu konsollar:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Resmî hesaplar:** PlayStation · Steam · Xbox · Nintendo · Discord, [gowithme.club](https://gowithme.club) sitesinde

## Destek

[Telegram'da destek](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
pull request'lere açığız.

## Lisans

[MIT](../../LICENSE).

Resmî olmayan homebrew; Nintendo ile bağlantılı değildir ve Nintendo tarafından
onaylanmamıştır. Nintendo Switch, Nintendo'nun ticari markasıdır.
