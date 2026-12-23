<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: todo o seu histórico de jogos em um só perfil, de consoles PS5, PS3 e Switch modificados e de contas oficiais PlayStation, Steam, Xbox e Nintendo" width="100%"></a>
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
  <b>Português (Brasil)</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="Última versão" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Switch com Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licença MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Rastreador de tempo de jogo homebrew e de código aberto para Nintendo Switch
modificado com o CFW Atmosphere. Ele registra o tempo de jogo, as sessões de
jogo e as horas jogadas em cada jogo e sincroniza tudo com o seu perfil no
[gowithme.club](https://gowithme.club). Não é preciso ter Nintendo Switch Online.
Um único app instalador configura tudo e vincula o console por um código QR.

**Requisitos:** um Nintendo Switch com Atmosphere e o menu homebrew, um jeito de colocar um arquivo no cartão SD (leitor de cartão ou FTP) e uma conta gratuita no gowithme.club.<br>
**Testado em:** firmware 19.0.0–23.5.0 com Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Um perfil no gowithme.club com os jogos de Switch: 196 horas de tempo de jogo e as horas jogadas em cada jogo" width="100%">
</p>

## Recursos

**No console**

- Registra cada sessão de jogo: início, fim e duração.
- Envia o histórico anterior à instalação.
- Adiciona só os jogos do usuário que você escolher.
- Mostra seu tempo de jogo depois de cada jogo, com o overlay Ultrahand.
- Recupera os dias jogados offline.
- Disponível em 13 idiomas.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="A notificação no console depois de jogar: o nome do jogo, a duração da sessão e o tempo total" width="100%">
</p>

**No seu perfil do gowithme.club**

- Horas por jogo e todas as sessões por dia.
- Status “jogando agora” ao vivo.
- Estatísticas: calendário de atividade, recordes, horas por plataforma.
- Um perfil para Switch, PlayStation, Xbox, Steam e PC.
- Relatórios semanais e mensais.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="As estatísticas do mesmo perfil no Switch: horas e jogos, um calendário de atividade, recordes e horas por mês" width="100%">
</p>

## Instalação

1. Baixe `gowithme.club_v<version>.nro` da
   [versão mais recente](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   e coloque-o na pasta `switch` do cartão SD.
2. Abra o menu homebrew (pelo Álbum (Album) ou por qualquer jogo iniciado
   segurando R) e execute **gowithme.club**. Ele instala o módulo, coloca-o para
   rodar sem reiniciar o console e mostra um código de seis dígitos com um
   código QR.
3. Escaneie o código QR com o celular ou digite o código em
   [gowithme.club/switch](https://gowithme.club/switch). Entre com Google,
   Telegram ou Discord; a conta é criada no primeiro acesso.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="O instalador no console: “Vincule este console”, um código de seis dígitos e um código QR" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="O instalador depois da vinculação: um código QR do perfil" width="49%">
</p>

Sem arquivo de configuração para escrever. Para atualizar, abra o instalador:
quando sai uma versão mais recente, ele mesmo a baixa do GitHub e substitui o
módulo instalado. Uma versão anterior à 1.5.0 é atualizada manualmente: coloque
o novo `gowithme.club_v<version>.nro` na pasta `switch` e abra-o. O módulo grava
o log em `config/gowithme.club/log.txt` no cartão SD.

## Perguntas frequentes

**Como registrar o tempo de jogo em um Switch modificado?**
Abra este instalador e vincule o console com o código que ele mostra. As sessões
e as horas passam a aparecer no seu perfil.

**Preciso do Nintendo Switch Online?**
Não. O rastreador lê o registro de jogo do console e não se conecta aos serviços
da Nintendo.

**Ele conta os jogos jogados antes da instalação?**
Sim. Na primeira execução, ele envia o histórico de inicializações guardado no
registro de jogo do console.

**Qual é a diferença para o NX Activity Log?**
O NX Activity Log mostra o registro de jogo do console no próprio console. Este
rastreador lê o mesmo registro e o envia para o seu perfil no gowithme.club, onde
as horas ficam na web ao lado dos seus outros consoles e contas.

**Várias pessoas usam o mesmo Switch. Tem problema?**
Um Switch é vinculado a um só perfil do gowithme.club. Ao vinculá-lo, você
escolhe seu usuário, e só os jogos desse usuário são adicionados. Os outros
usuários podem ser adicionados ao mesmo perfil nas configurações da sua conta.

**Funciona offline?**
Sim. Os dias sem internet são enviados a partir do registro quando o console
volta a ficar online.

**Como desativo?**
No menu **Sysmodules** do overlay (Ultrahand ou Tesla), desative o `gowithme.club`.

**Foi instalado? Está rodando?**
Abra o instalador de novo: ele informa se o módulo está rodando e se o console
está vinculado. O menu Sysmodules do overlay também mostra o módulo.

**O que ele envia?**
O title ID e o nome do jogo, os horários de início e fim das sessões, o tempo de
jogo e o apelido do perfil do console.

**Como removo?**
Abra o instalador, pressione Y (Configurações) e depois escolha **Remover o rastreador**.
Para desvincular o console, desconecte-o nas suas configurações do
gowithme.club.

**Tenho um Switch sem modificações.**
Um Switch sem modificações se conecta ao gowithme.club pelo código de amigo, sem
homebrew.

## Compilar a partir do código-fonte

Você precisa do [devkitPro](https://devkitpro.org) com `switch-libjson-c` e `switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## Outras plataformas

- **Consoles modificados:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **Contas oficiais:** PlayStation · Steam · Xbox · Nintendo · Discord, no [gowithme.club](https://gowithme.club)

## Suporte

[Suporte no Telegram](https://t.me/gowithme_club_support) ·
[Issues no GitHub](https://github.com/gowithme-club/switch-playtime-tracker/issues) ·
pull requests são bem-vindos.

## Licença

[MIT](../../LICENSE).

Homebrew não oficial, não afiliado à Nintendo nem endossado por ela. Nintendo
Switch é uma marca comercial da Nintendo.
