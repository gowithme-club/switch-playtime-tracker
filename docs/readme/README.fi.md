<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: koko pelihistoriasi yhdessä profiilissa, modatuilta PS5-, PS3- ja Switch-konsoleilta sekä virallisilta PlayStation-, Steam-, Xbox- ja Nintendo-tileiltä" width="100%"></a>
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
  <b>Suomi</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Uusin julkaisu" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch, jossa on Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT-lisenssi" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Avoimen lähdekoodin homebrew-sovellus peliajan seurantaan modatulla Nintendo
Switch -konsolilla, jossa on Atmosphere CFW. Se kirjaa peliajan, pelikerrat ja
kussakin pelissä pelatut tunnit ja siirtää ne profiiliisi palvelussa
[gowithme.club](https://gowithme.club). Nintendo Switch Online -jäsenyyttä ei
tarvita. Yksi asennussovellus asentaa kaiken ja yhdistää konsolin QR-koodilla.

**Vaatimukset:** Nintendo Switch, jossa on Atmosphere ja homebrew-valikko (homebrew menu), keino siirtää yksi tiedosto sen SD-kortille (kortinlukija tai FTP) ja ilmainen tili palvelussa gowithme.club.<br>
**Testattu:** järjestelmäohjelmisto 19.0.0–23.5.0 ja Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Profiili palvelussa gowithme.club ja sen Switch-pelit: 196 tuntia peliaikaa ja kussakin pelissä pelatut tunnit" width="100%">
</p>

## Ominaisuudet

**Konsolilla**

- Tallentaa jokaisen pelikerran: alun, lopun ja keston.
- Lähettää asennusta edeltävän historian.
- Lisää vain valitsemasi käyttäjän pelit.
- Näyttää peliaikasi jokaisen pelin jälkeen, kun käytössä on Ultrahand-overlay.
- Täydentää offline-tilassa pelatut päivät.
- Tukee 13 kieltä.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="Ilmoitus konsolilla pelin jälkeen: pelin nimi, pelikerran pituus ja kokonaisaika" width="100%">
</p>

**gowithme.club-profiilissasi**

- Tunnit peleittäin ja kaikki pelikerrat päivittäin.
- Reaaliaikainen ”pelaa nyt” -tila.
- Tilastot: aktiivisuuskalenteri, ennätykset, tunnit alustoittain.
- Yksi profiili Switchille, PlayStationille, Xboxille, Steamille ja PC:lle.
- Viikko- ja kuukausiraportit.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Saman profiilin Switch-tilastot: tunnit ja pelit, aktiivisuuskalenteri, ennätykset ja tunnit kuukausittain" width="100%">
</p>

## Asennus

1. Lataa `gowithme.club_v<version>.nro`
   [uusimmasta julkaisusta](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   ja kopioi se SD-kortin kansioon `switch`.
2. Avaa homebrew-valikko: avaa albumi (Album) tai käynnistä mikä tahansa peli
   R-painike pohjassa. Käynnistä valikosta **gowithme.club**. Se asentaa
   moduulin, käynnistää sen ilman uudelleenkäynnistystä ja näyttää
   kuusinumeroisen koodin ja QR-koodin.
3. Skannaa QR-koodi puhelimellasi tai syötä koodi osoitteessa
   [gowithme.club/switch](https://gowithme.club/switch). Kirjaudu sisään
   Google-, Telegram- tai Discord-tilillä; uusi tili luodaan ensimmäisellä
   kirjautumiskerralla.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="Asennusohjelma konsolilla: Link this console, kuusinumeroinen koodi ja QR-koodi" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="Asennusohjelma yhdistämisen jälkeen: profiilin QR-koodi" width="49%">
</p>

Asetustiedostoa ei tarvitse kirjoittaa. Päivitä avaamalla asennusohjelma: kun
uudempi versio on julkaistu, se lataa sen itse GitHubista ja korvaa moduulin
paikallaan. Versiota 1.5.0 vanhempi versio päivitetään käsin: kopioi uusi
`gowithme.club_v<version>.nro` kansioon `switch` ja avaa se. Moduuli kirjoittaa
lokinsa SD-kortin tiedostoon `config/gowithme.club/log.txt`.

## Usein kysyttyä

**Miten seuraan peliaikaa modatulla Switch-konsolilla?**
Avaa tämä asennusohjelma ja yhdistä konsoli sen näyttämällä koodilla.
Pelikerrat ja tunnit näkyvät sen jälkeen profiilissasi.

**Tarvitsenko Nintendo Switch Online -jäsenyyden?**
Et. Seuranta lukee konsolin pelaamislokia eikä ota yhteyttä Nintendon
palveluihin.

**Laskeeko se pelit, joita pelattiin ennen asennusta?**
Laskee. Ensimmäisellä käynnistyskerralla se lähettää konsolin pelaamislokiin
tallennetun käynnistyshistorian.

**Miten se eroaa NX Activity Log -sovelluksesta?**
NX Activity Log näyttää konsolin pelaamislokin konsolilla itsellään. Tämä
seuranta lukee saman lokin ja lähettää sen profiiliisi palvelussa
gowithme.club, jossa tunnit näkyvät verkossa muiden konsoliesi ja tiliesi
rinnalla.

**Samaa Switch-konsolia käyttää useampi ihminen. Haittaako se?**
Switch yhdistetään yhteen profiiliin palvelussa gowithme.club. Kun yhdistät sen,
valitset oman käyttäjäsi, ja vain sen käyttäjän pelit lisätään. Muut voit lisätä
samaan profiiliin tilisi asetuksissa.

**Toimiiko se ilman verkkoyhteyttä?**
Toimii. Päivät ilman internetyhteyttä lähetetään lokista, kun konsoli on taas
verkossa.

**Miten kytken sen pois päältä?**
Kytke `gowithme.club` pois päältä overlayn (Ultrahand tai Tesla) valikossa
**Sysmodules**.

**Onko se asennettu? Onko se käynnissä?**
Avaa asennusohjelma uudelleen: se kertoo, onko moduuli käynnissä ja onko
konsoli yhdistetty. Se näkyy myös overlayn Sysmodules-valikossa.

**Mitä se lähettää?**
Pelin title ID:n ja nimen, pelikertojen alkamis- ja päättymisajat, peliajan ja
konsoliprofiilin nimimerkin.

**Miten poistan sen?**
Avaa asennusohjelma, avaa Settings painamalla Y ja valitse sitten **Remove the tracker**.
Konsolin yhdistämisen voit poistaa asetuksistasi palvelussa gowithme.club.

**Minulla on modaamaton Switch.**
Modaamattoman Switchin voi yhdistää palvelussa gowithme.club kaverikoodilla
(Friend Code) ilman homebrew-sovelluksia.

## Kääntäminen lähdekoodista

Tarvitset ympäristön [devkitPro](https://devkitpro.org) sekä paketit `switch-libjson-c` ja `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Muut alustat

- **Modatut konsolit:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Viralliset tilit:** PlayStation · Steam · Xbox · Nintendo · Discord palvelussa [gowithme.club](https://gowithme.club)

## Tuki

[Tuki Telegramissa](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
pull requestit ovat tervetulleita.

## Lisenssi

[MIT](../../LICENSE).

Epävirallinen homebrew, jolla ei ole yhteyttä Nintendoon ja jota Nintendo ei
ole hyväksynyt. Nintendo Switch on Nintendon tavaramerkki.
