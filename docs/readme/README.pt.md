<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: todo o teu historial de jogos num só perfil, de consolas PS5, PS3 e Switch modificadas e de contas oficiais PlayStation, Steam, Xbox e Nintendo" width="100%"></a>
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
  <b>Português (Portugal)</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Versão mais recente" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch com Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licença MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Um rastreador de tempo de jogo homebrew, de código aberto, para a Nintendo
Switch modificada com o CFW Atmosphere. Regista o tempo de jogo, as sessões de
jogo e as horas jogadas em cada jogo e sincroniza-os com o teu perfil no
[gowithme.club](https://gowithme.club). Não precisas do Nintendo Switch Online.
Uma única aplicação de instalação configura tudo e vincula a consola através de
um código QR.

**Requisitos:** uma Nintendo Switch com Atmosphere e o menu homebrew, uma forma de copiar um ficheiro para o cartão SD (leitor de cartões ou FTP) e uma conta gratuita no gowithme.club.<br>
**Testado em:** firmware 19.0.0–23.5.0 com Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Um perfil no gowithme.club com jogos de Switch: 196 horas de jogo e as horas jogadas em cada jogo" width="100%">
</p>

## Funcionalidades

**Na consola**

- Regista cada sessão de jogo: início, fim e duração.
- Envia o histórico anterior à instalação.
- Adiciona só os jogos do utilizador escolhido.
- Mostra o teu tempo de jogo depois de cada jogo, com o overlay Ultrahand.
- Recupera os dias jogados offline.
- Disponível em 13 idiomas.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="A notificação na consola depois de jogar: o nome do jogo, a duração da sessão e o tempo total" width="100%">
</p>

**No teu perfil do gowithme.club**

- Horas por jogo e todas as sessões por dia.
- Estado «a jogar agora» em direto.
- Estatísticas: calendário de atividade, recordes, horas por plataforma.
- Um perfil para Switch, PlayStation, Xbox, Steam e PC.
- Relatórios semanais e mensais.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Estatísticas de Switch do mesmo perfil: horas e jogos, um calendário de atividade, recordes e horas por mês" width="100%">
</p>

## Instalação

1. Transfere `gowithme.club_v<version>.nro` da
   [versão mais recente](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   e coloca-o na pasta `switch` do cartão SD.
2. Abre o menu homebrew (a partir do Álbum ou de qualquer jogo iniciado com o
   botão R premido) e executa **gowithme.club**. A aplicação instala o módulo,
   inicia-o sem reiniciar e mostra um código de seis dígitos com um código QR.
3. Lê o código QR com o telemóvel, ou introduz o código em
   [gowithme.club/switch](https://gowithme.club/switch). Inicia sessão com Google,
   Telegram ou Discord; no primeiro início de sessão é criada uma conta nova.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="O instalador na consola: «Vincula esta consola», um código de seis dígitos e um código QR" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="O instalador depois da vinculação: um código QR do perfil" width="49%">
</p>

Sem ficheiro de configuração para escrever. Para atualizar, abre o instalador:
quando sai uma versão mais recente, ele próprio a transfere do GitHub e
substitui o módulo no mesmo sítio. Uma versão anterior à 1.5.0 atualiza-se
manualmente: coloca o novo `gowithme.club_v<version>.nro` na pasta `switch` e
abre-o. O módulo guarda o log em `config/gowithme.club/log.txt` no cartão SD.

## Perguntas frequentes

**Como registar o tempo de jogo numa Switch modificada?**
Abre este instalador e vincula a consola com o código que aparece. As sessões e
as horas aparecem depois no teu perfil.

**Preciso do Nintendo Switch Online?**
Não. O rastreador lê o registo de jogo da consola e não contacta os serviços da
Nintendo.

**Conta os jogos jogados antes da instalação?**
Sim. Na primeira execução, envia o historial de jogos iniciados guardado no
registo de jogo da consola.

**Em que difere do NX Activity Log?**
O NX Activity Log mostra o registo de jogo da consola na própria consola. Este
rastreador lê o mesmo registo e envia-o para o teu perfil no gowithme.club, onde
as horas ficam na web ao lado das tuas outras consolas e contas.

**Várias pessoas partilham a mesma Switch. Há algum problema?**
Uma Switch vincula-se a um só perfil do gowithme.club. Ao vinculá-la, escolhes o
teu utilizador, e só são adicionados os jogos desse utilizador. Os outros
utilizadores podem ser adicionados ao mesmo perfil nas definições da tua conta.

**Funciona sem internet?**
Sim. Os dias sem internet são enviados a partir do registo quando a consola
voltar a ter ligação.

**Como o desativo?**
No menu **Sysmodules** do overlay (Ultrahand ou Tesla), desliga `gowithme.club`.

**Ficou instalado? Está a funcionar?**
Volta a abrir o instalador: indica se o módulo está em execução e se a consola
está vinculada. O menu Sysmodules do overlay também o mostra.

**O que é enviado?**
O title ID e o nome do jogo, as horas de início e de fim das sessões, o tempo de
jogo e a alcunha do perfil da consola.

**Como o removo?**
Abre o instalador, prime Y (Definições) e depois escolhe **Remover o rastreador**.
Para desvincular a consola, termina a ligação nas tuas definições do
gowithme.club.

**A minha Switch não está modificada.**
Uma Switch não modificada é vinculada no gowithme.club pelo código de amigo,
sem homebrew.

## Compilar a partir do código-fonte

Precisas do [devkitPro](https://devkitpro.org) com `switch-libjson-c` e `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Outras plataformas

- **Consolas modificadas:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Contas oficiais:** PlayStation · Steam · Xbox · Nintendo · Discord, no [gowithme.club](https://gowithme.club)

## Suporte

[Suporte no Telegram](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
os pull requests são bem-vindos.

## Licença

[MIT](../../LICENSE).

Homebrew não oficial, sem qualquer afiliação nem aprovação da Nintendo. Nintendo
Switch é uma marca comercial da Nintendo.
