<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: tutta la tua storia di gioco in un unico profilo, da console PS5, PS3 e Switch modificate e dagli account ufficiali PlayStation, Steam, Xbox e Nintendo" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <a href="README.ja.md" lang="ja">日本語</a> ·
  <a href="README.fr.md" lang="fr">Français</a> ·
  <a href="README.es.md" lang="es">Español</a> ·
  <a href="README.de.md" lang="de">Deutsch</a> ·
  <b>Italiano</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Ultima versione" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch con Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licenza MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Un tracker del tempo di gioco homebrew e open source per Nintendo Switch
modificata con il CFW Atmosphere. Registra tempo di gioco, sessioni di gioco e
ore giocate in ogni gioco e li sincronizza con il tuo profilo su
[gowithme.club](https://gowithme.club). Non serve Nintendo Switch Online.
Un’unica app di installazione configura tutto e collega la console tramite un
codice QR.

**Requisiti:** una Nintendo Switch con Atmosphere e il menu homebrew, un modo per copiare un file sulla scheda SD (lettore di schede o FTP) e un account gowithme.club gratuito.<br>
**Testato su:** firmware 19.0.0–23.5.0 con Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Un profilo gowithme.club con i suoi giochi Switch: 196 ore di gioco e le ore giocate in ciascun gioco" width="100%">
</p>

## Funzionalità

**Sulla console**

- Registra ogni sessione di gioco: inizio, fine e durata.
- Carica la cronologia precedente all'installazione.
- Aggiunge solo i giochi dell’utente che scegli.
- Mostra il tempo di gioco dopo ogni partita, con l’overlay Ultrahand.
- Recupera i giorni giocati offline.
- Disponibile in 13 lingue.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="La notifica sulla console dopo una partita: il nome del gioco, la durata della sessione e il tempo totale" width="100%">
</p>

**Sul tuo profilo gowithme.club**

- Ore per gioco e tutte le sessioni giorno per giorno.
- Stato «sta giocando» in tempo reale.
- Statistiche: calendario delle attività, record, ore per piattaforma.
- Un solo profilo per Switch, PlayStation, Xbox, Steam e PC.
- Report settimanali e mensili.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Le statistiche Switch dello stesso profilo: ore e giochi, un calendario delle attività, record e ore per mese" width="100%">
</p>

## Installazione

1. Scarica `gowithme.club_v<version>.nro` dall’[ultima
   versione](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   e copialo nella cartella `switch` della scheda SD.
2. Apri il menu homebrew (dall’Album, o avviando un gioco qualsiasi tenendo
   premuto R) e avvia **gowithme.club**. Installa il modulo, lo avvia senza
   riavviare la console e mostra un codice a sei cifre con un codice QR.
3. Scansiona il codice QR con il telefono, oppure inserisci il codice su
   [gowithme.club/switch](https://gowithme.club/switch). Accedi con Google,
   Telegram o Discord; al primo accesso viene creato un nuovo account.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="L’installer sulla console: «Collega questa console», un codice a sei cifre e un codice QR" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="L’installer dopo il collegamento: il codice QR del profilo" width="49%">
</p>

Nessun file di configurazione da scrivere. Per aggiornare, apri l’installer: se
è uscita una versione più recente, la scarica da solo da GitHub e sostituisce il
modulo sul posto. Una versione precedente alla 1.5.0 si aggiorna manualmente:
copia il nuovo `gowithme.club_v<version>.nro` nella cartella `switch` e aprilo.
Il modulo scrive il log in `config/gowithme.club/log.txt` sulla scheda SD.

## Domande frequenti

**Come si tiene traccia del tempo di gioco su una Switch modificata?**
Apri questo installer e collega la console con il codice che mostra. Sessioni e
ore compariranno poi sul tuo profilo.

**Serve Nintendo Switch Online?**
No. Il tracker legge il registro di gioco della console e non contatta i
servizi Nintendo.

**Conta i giochi giocati prima dell’installazione?**
Sì. Al primo avvio carica la cronologia degli avvii conservata nel registro di
gioco della console.

**In cosa è diverso da NX Activity Log?**
NX Activity Log mostra il registro di gioco della console sulla console stessa.
Questo tracker legge lo stesso registro e lo invia al tuo profilo su
gowithme.club, dove le ore sono sul web accanto alle tue altre console e ai tuoi
account.

**Più persone usano la stessa Switch. È un problema?**
Una Switch si collega a un solo profilo gowithme.club. Durante il collegamento
scegli il tuo utente, e vengono aggiunti solo i giochi di quell’utente. Gli
altri utenti possono essere aggiunti allo stesso profilo nelle impostazioni del
tuo account.

**Funziona offline?**
Sì. I giorni senza Internet vengono inviati dal registro appena la console
torna online.

**Come lo disattivo?**
Nel menu **Sysmodules** dell’overlay (Ultrahand o Tesla) disattiva
`gowithme.club`.

**È stato installato? È in esecuzione?**
Apri di nuovo l’installer: indica se il modulo è in esecuzione e se la console
è collegata. Compare anche nell’elenco Sysmodules dell’overlay.

**Cosa invia?**
Il title ID e il nome del gioco, gli orari di inizio e fine delle sessioni, il
tempo di gioco e il nickname del profilo della console.

**Come lo rimuovo?**
Apri l’installer, premi Y per Impostazioni, poi scegli **Rimuovi il tracker**.
Puoi scollegare la console nelle impostazioni del tuo profilo su gowithme.club.

**Ho una Switch non modificata.**
Una Switch non modificata si collega su gowithme.club tramite codice amico,
senza homebrew.

## Compilazione dal codice sorgente

Ti serve [devkitPro](https://devkitpro.org) con `switch-libjson-c` e `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Altre piattaforme

- **Console modificate:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Account ufficiali:** PlayStation · Steam · Xbox · Nintendo · Discord, su [gowithme.club](https://gowithme.club)

## Supporto

[Supporto su Telegram](https://t.me/gowithme_club_support) ·
[Issue su GitHub](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
le pull request sono benvenute.

## Licenza

[MIT](../../LICENSE).

Homebrew non ufficiale, non affiliato a Nintendo né approvato da essa. Nintendo
Switch è un marchio di Nintendo.
