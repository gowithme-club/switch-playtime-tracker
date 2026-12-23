<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: todo tu historial de juego en un solo perfil, de consolas PS5, PS3 y Switch modificadas y de cuentas oficiales de PlayStation, Steam, Xbox y Nintendo" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <a href="README.ja.md" lang="ja">日本語</a> ·
  <a href="README.fr.md" lang="fr">Français</a> ·
  <b>Español</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Última versión" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch con Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licencia MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Tracker homebrew de código abierto para una Nintendo Switch modificada con el
CFW Atmosphere. Registra el tiempo de juego, las sesiones de juego y las horas
jugadas en cada juego, y los sincroniza con tu perfil de
[gowithme.club](https://gowithme.club). No necesitas Nintendo Switch Online.
Una única aplicación instaladora lo configura todo y vincula la consola
mediante un código QR.

**Requisitos:** una Nintendo Switch con Atmosphere y acceso al menú homebrew, una forma de copiar un archivo a su tarjeta SD (lector de tarjetas o FTP) y una cuenta gratuita de gowithme.club.<br>
**Probado en:** firmware 19.0.0–23.5.0 con Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Un perfil de gowithme.club con sus juegos de Switch: 196 horas de juego y las horas jugadas en cada juego" width="100%">
</p>

## Funciones

**En la consola**

- Registra cada sesión de juego: inicio, fin y duración.
- Sube el historial anterior a la instalación.
- Añade solo los juegos del usuario que elijas.
- Muestra tu tiempo de juego después de cada partida, con el overlay Ultrahand.
- Recupera los días jugados sin conexión.
- Disponible en 13 idiomas.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="La notificación en la consola después de jugar: el nombre del juego, la duración de la sesión y el tiempo total" width="100%">
</p>

**En tu perfil de gowithme.club**

- Horas por juego y todas las sesiones por día.
- Estado «jugando ahora» en directo.
- Estadísticas: calendario de actividad, récords, horas por plataforma.
- Un perfil para Switch, PlayStation, Xbox, Steam y PC.
- Informes semanales y mensuales.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Estadísticas de Switch del mismo perfil: horas y juegos, un calendario de actividad, récords y horas por mes" width="100%">
</p>

## Instalación

1. Descarga `gowithme.club_v<version>.nro` de la
   [última versión](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   y cópialo en la carpeta `switch` de la tarjeta SD.
2. Abre el menú homebrew (desde el Álbum o desde cualquier juego iniciado
   manteniendo pulsado R) y ejecuta **gowithme.club**. Instala el módulo, lo
   inicia sin reiniciar y muestra un código de seis dígitos con un código QR.
3. Escanea el código QR con tu teléfono o escribe el código en
   [gowithme.club/switch](https://gowithme.club/switch). Inicia sesión con
   Google, Telegram o Discord; la cuenta se crea al iniciar sesión por primera
   vez.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="El instalador en la consola: «Vincula esta consola», un código de seis dígitos y un código QR" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="El instalador tras la vinculación: el código QR del perfil" width="49%">
</p>

Sin archivos de configuración que escribir. Para actualizar, abre el instalador:
si hay una versión más reciente, la descarga él mismo de GitHub y sustituye el
módulo directamente. Las versiones anteriores a la 1.5.0 se actualizan a mano:
pon el nuevo `gowithme.club_v<version>.nro` en la carpeta `switch` y ábrelo. El
módulo guarda su log en `config/gowithme.club/log.txt`, en la tarjeta SD.

## Preguntas frecuentes

**¿Cómo registro el tiempo de juego en una Switch modificada?**
Abre este instalador y vincula la consola con el código que muestra. A partir
de ahí, las sesiones y las horas aparecen en tu perfil.

**¿Necesito Nintendo Switch Online?**
No. El tracker lee el registro de juego de la consola y no se conecta a los
servicios de Nintendo.

**¿Cuenta las partidas de antes de instalarlo?**
Sí. La primera vez que se ejecuta, sube el historial de inicios de juegos que
guarda el registro de juego de la consola.

**¿En qué se diferencia de NX Activity Log?**
NX Activity Log muestra el registro de juego en la propia consola. Este tracker
lee el mismo registro y lo envía a tu perfil de gowithme.club, donde ves las
horas en la web junto a tus otras consolas y cuentas.

**Varias personas comparten una misma Switch. ¿Es un problema?**
Una Switch se vincula a un solo perfil de gowithme.club. Al vincularla, eliges
tu usuario y solo se añaden los juegos de ese usuario. Los demás usuarios se
pueden añadir al mismo perfil en los ajustes de tu cuenta.

**¿Funciona sin conexión?**
Sí. Los días sin internet se envían desde el registro en cuanto la consola
vuelve a tener conexión.

**¿Cómo lo desactivo?**
En **Sysmodules** del overlay (Ultrahand o Tesla), desactiva `gowithme.club`.

**¿Se ha instalado bien? ¿Está en ejecución?**
Vuelve a abrir el instalador: te dice si el módulo está en ejecución y si la
consola está vinculada. También aparece en Sysmodules del overlay.

**¿Qué envía?**
El title ID y el nombre del juego, las horas de inicio y fin de cada sesión, el
tiempo de juego y el apodo del perfil de la consola.

**¿Cómo lo desinstalo?**
Abre el instalador, pulsa Y para ir a Ajustes y luego elige **Eliminar el tracker**.
Para desvincular la consola, desconéctala en tus ajustes de gowithme.club.

**Tengo una Switch sin modificar.**
Una Switch sin modificar se vincula en gowithme.club con el código de amigo,
sin homebrew.

## Compilar desde el código fuente

Necesitas [devkitPro](https://devkitpro.org) con `switch-libjson-c` y `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Otras plataformas

- **Consolas modificadas:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Cuentas oficiales:** PlayStation · Steam · Xbox · Nintendo · Discord, en [gowithme.club](https://gowithme.club)

## Soporte

[Soporte en Telegram](https://t.me/gowithme_club_support) ·
[Incidencias en GitHub](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
se aceptan pull requests.

## Licencia

[MIT](../../LICENSE).

Homebrew no oficial, no afiliado a Nintendo ni respaldado por ella. Nintendo
Switch es una marca comercial de Nintendo.
