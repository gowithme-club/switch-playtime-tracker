<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club : tout votre historique de jeu dans un seul profil, depuis des consoles PS5, PS3 et Switch modifiées et des comptes officiels PlayStation, Steam, Xbox et Nintendo" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <a href="README.ja.md" lang="ja">日本語</a> ·
  <b>Français</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Dernière version" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch sous Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licence MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Un outil homebrew open source de suivi du temps de jeu pour Nintendo Switch
modifiée sous le CFW Atmosphere. Il enregistre le temps de jeu, les sessions de
jeu et les heures jouées dans chaque jeu, et les synchronise avec votre profil
sur [gowithme.club](https://gowithme.club). Pas besoin de Nintendo Switch
Online. Une seule application d’installation met tout en place et associe la
console par code QR.

**Prérequis :** une Nintendo Switch sous Atmosphere avec le menu homebrew, un moyen de copier un fichier sur sa carte SD (lecteur de cartes ou FTP) et un compte gowithme.club gratuit.<br>
**Testé sur :** firmware 19.0.0–23.5.0 avec Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Un profil gowithme.club avec ses jeux Switch : 196 heures de jeu et les heures jouées dans chaque jeu" width="100%">
</p>

## Fonctionnalités

**Sur la console**

- Enregistre chaque session de jeu : début, fin et durée.
- Envoie l'historique d'avant l'installation.
- Ajoute uniquement les jeux de l’utilisateur que vous choisissez.
- Affiche votre temps de jeu après chaque partie, avec l’overlay Ultrahand.
- Rattrape les jours joués hors ligne.
- Disponible en 13 langues.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="La notification sur la console après une partie : le nom du jeu, la durée de la session et le temps total" width="100%">
</p>

**Sur votre profil gowithme.club**

- Heures par jeu et toutes les sessions jour par jour.
- Statut « en train de jouer » en direct.
- Statistiques : calendrier d'activité, records, heures par plateforme.
- Un seul profil pour Switch, PlayStation, Xbox, Steam et PC.
- Rapports hebdomadaires et mensuels.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Les statistiques Switch du même profil : heures et jeux, calendrier d’activité, records et heures par mois" width="100%">
</p>

## Installation

1. Téléchargez `gowithme.club_v<version>.nro` depuis la
   [dernière version](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   et placez-le dans le dossier `switch` de la carte SD.
2. Ouvrez le menu homebrew (l’Album, ou n’importe quel jeu lancé en maintenant
   R) et lancez **gowithme.club**. Il installe le module, le démarre sans
   redémarrage et affiche un code à six chiffres avec un code QR.
3. Scannez le code QR avec votre téléphone, ou saisissez le code sur
   [gowithme.club/switch](https://gowithme.club/switch). Connectez-vous avec
   Google, Telegram ou Discord ; un compte est créé à la première connexion.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="L’installateur sur la console : « Associez cette console », un code à six chiffres et un code QR" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="L’installateur après l’association : un code QR du profil" width="49%">
</p>

Aucun fichier de configuration à écrire. Pour mettre à jour, ouvrez
l’installateur : si une version plus récente est sortie, il la télécharge
lui-même depuis GitHub et remplace le module sur place. Une version antérieure à
la 1.5.0 se met à jour manuellement : placez le nouveau
`gowithme.club_v<version>.nro` dans le dossier `switch` et ouvrez-le. Les logs
du module sont dans `config/gowithme.club/log.txt` sur la carte SD.

## Questions fréquentes

**Comment suivre mon temps de jeu sur une Switch modifiée ?**
Ouvrez cet installateur et associez la console avec le code affiché. Les
sessions et les heures apparaissent ensuite sur votre profil.

**Faut-il Nintendo Switch Online ?**
Non. L’outil lit le journal d’activité de la console et ne contacte aucun
service Nintendo.

**Compte-t-il les jeux joués avant son installation ?**
Oui. Au premier lancement, il envoie l’historique des lancements conservé dans
le journal d’activité de la console.

**Quelle différence avec NX Activity Log ?**
NX Activity Log affiche le journal d’activité de la console sur la console
elle-même. Cet outil lit le même journal et l’envoie sur votre profil
gowithme.club, où les heures sont visibles sur le Web, à côté de vos autres
consoles et comptes.

**Plusieurs personnes partagent une Switch. Est-ce un problème ?**
Une Switch s’associe à un seul profil gowithme.club. Lors de l’association, vous
choisissez votre utilisateur, et seuls ses jeux sont ajoutés. Les autres
utilisateurs peuvent être ajoutés au même profil dans les paramètres de votre
compte.

**Fonctionne-t-il hors ligne ?**
Oui. Les jours sans Internet sont envoyés depuis le journal dès que la console
est de nouveau en ligne.

**Comment le désactiver ?**
Dans le menu **Sysmodules** de l’overlay (Ultrahand ou Tesla), désactivez
`gowithme.club`.

**L’installation a-t-elle réussi ? Le module tourne-t-il ?**
Rouvrez l’installateur : il indique si le module tourne et si la console est
associée. Le menu Sysmodules de l’overlay l’affiche aussi.

**Qu’envoie-t-il ?**
Le title ID et le nom du jeu, les heures de début et de fin des sessions, le
temps de jeu et le pseudo du profil de la console.

**Comment le désinstaller ?**
Ouvrez l’installateur, appuyez sur Y pour ouvrir Paramètres, puis choisissez **Supprimer le suivi**.
Pour dissocier la console, déconnectez-la dans vos paramètres sur gowithme.club.

**J’ai une Switch non modifiée.**
Une Switch non modifiée s’associe sur gowithme.club avec son code ami, sans
homebrew.

## Compiler à partir des sources

Il vous faut [devkitPro](https://devkitpro.org) avec `switch-libjson-c` et `switch-curl` :

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Autres plateformes

- **Consoles modifiées :** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Comptes officiels :** PlayStation · Steam · Xbox · Nintendo · Discord, sur [gowithme.club](https://gowithme.club)

## Assistance

[Assistance sur Telegram](https://t.me/gowithme_club_support) ·
[Issues sur GitHub](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
les pull requests sont les bienvenues.

## Licence

[MIT](../../LICENSE).

Homebrew non officiel, ni affilié à Nintendo, ni approuvé par Nintendo. Nintendo
Switch est une marque de Nintendo.
