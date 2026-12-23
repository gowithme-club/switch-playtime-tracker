<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: 모든 게임 기록을 하나의 프로필에. 탈옥하거나 CFW를 설치한 PS5, PS3, Switch 콘솔부터 PlayStation, Steam, Xbox, Nintendo 공식 계정까지" width="100%"></a>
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
  <b>한국어</b> ·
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
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="최신 릴리스" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Atmosphere를 쓰는 Switch" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT 라이선스" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

Atmosphere CFW를 설치한 Nintendo Switch용 오픈 소스 홈브류 플레이 시간 트래커입니다. 게임별 플레이 시간, 플레이 기록, 누적 플레이 시간을 기록해 [gowithme.club](https://gowithme.club) 프로필에 동기화합니다. Nintendo Switch Online은 필요 없습니다. 설치 앱 하나로 설치하고 QR 코드로 콘솔을 연결합니다.

**필요 사항:** 홈브류 메뉴를 쓸 수 있는 Atmosphere 설치 Nintendo Switch, SD 카드에 파일 하나를 넣을 방법(카드 리더 또는 FTP), 무료 gowithme.club 계정.<br>
**테스트 환경:** 펌웨어 19.0.0–23.5.0, Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Switch 게임이 표시된 gowithme.club 프로필: 총 플레이 시간 196시간과 게임별 플레이 시간" width="100%">
</p>

## 기능

**콘솔에서**

- 모든 플레이 세션을 기록: 시작, 종료, 길이.
- 설치 이전의 기록도 업로드.
- 선택한 사용자의 게임만 추가.
- 게임이 끝날 때마다 플레이 시간 표시(Ultrahand 오버레이 사용).
- 오프라인으로 플레이한 날도 나중에 반영.
- 13개 언어 지원.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="게임이 끝난 뒤 콘솔에 표시되는 알림: 게임 이름, 세션 길이, 총 플레이 시간" width="100%">
</p>

**gowithme.club 프로필에서**

- 게임별 플레이 시간과 날짜별 모든 세션.
- 실시간 ‘플레이 중’ 상태.
- 통계: 활동 캘린더, 기록, 플랫폼별 시간.
- Switch, PlayStation, Xbox, Steam, PC를 하나의 프로필로.
- 주간 및 월간 리포트.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="같은 프로필의 Switch 통계: 플레이 시간과 게임 수, 활동 캘린더, 최고 기록, 월별 플레이 시간" width="100%">
</p>

## 설치

1. [최신 릴리스](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)에서 `gowithme.club_v<version>.nro`를 다운로드해 SD 카드의 `switch` 폴더에 넣으세요.
2. 홈브류 메뉴(앨범, 또는 R 버튼을 누른 채 실행한 아무 게임)를 열고 **gowithme.club**을 실행하세요. 모듈을 설치하고 재부팅 없이 실행한 뒤 6자리 코드와 QR 코드를 보여 줍니다.
3. 스마트폰으로 QR 코드를 스캔하거나 [gowithme.club/switch](https://gowithme.club/switch)에서 코드를 입력하세요. Google, Telegram, Discord 중 하나로 로그인하면 됩니다. 처음 로그인하면 새 계정이 만들어집니다.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="콘솔의 설치 프로그램: “이 콘솔을 연동하세요”, 6자리 코드, QR 코드" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="연결 후의 설치 프로그램: 프로필 QR 코드" width="49%">
</p>

직접 작성할 설정 파일은 없습니다. 업데이트하려면 설치 프로그램을 여세요. 새 버전이 나와 있으면 GitHub에서 직접 내려받아 모듈을 그 자리에서 교체합니다. 1.5.0 이전 버전은 수동으로 업데이트해야 합니다. 새 `gowithme.club_v<version>.nro`를 `switch` 폴더에 넣고 여세요. 모듈의 로그는 SD 카드의 `config/gowithme.club/log.txt`에 저장됩니다.

## 자주 묻는 질문

**CFW를 설치한 Switch에서 플레이 시간을 기록하려면 어떻게 하나요?**
이 설치 프로그램을 열고 화면에 표시된 코드로 콘솔을 연결하세요. 그러면 플레이 기록과 플레이 시간이 프로필에 표시됩니다.

**Nintendo Switch Online이 필요한가요?**
아니요. 트래커는 콘솔의 플레이 로그를 읽으며, Nintendo 서비스에 접속하지 않습니다.

**설치하기 전에 플레이한 게임도 집계되나요?**
네. 처음 실행할 때 콘솔의 플레이 로그에 남아 있는 실행 기록을 업로드합니다.

**NX Activity Log와 무엇이 다른가요?**
NX Activity Log는 콘솔의 플레이 로그를 콘솔 화면에서 보여 줍니다. 이 트래커는 같은 로그를 읽어 gowithme.club 프로필로 보내므로, 다른 콘솔과 계정의 기록과 함께 웹에서 플레이 시간을 볼 수 있습니다.

**Switch 한 대를 여러 명이 씁니다. 문제가 되나요?**
Switch 한 대는 하나의 gowithme.club 프로필에 연결됩니다. 연결할 때 본인 사용자를 선택하면 그 사용자의 게임만 추가됩니다. 다른 사용자는 계정 설정에서 같은 프로필에 추가할 수 있습니다.

**오프라인에서도 작동하나요?**
네. 인터넷이 없던 날의 기록은 콘솔이 다시 온라인이 되면 로그에서 전송됩니다.

**어떻게 끄나요?**
오버레이(Ultrahand 또는 Tesla)의 **Sysmodules**에서 `gowithme.club`을 끄세요.

**제대로 설치됐나요? 실행 중인가요?**
설치 프로그램을 다시 열어 보세요. 모듈이 실행 중인지, 콘솔이 연결됐는지 알려 줍니다. 오버레이의 Sysmodules 목록에도 표시됩니다.

**무엇을 전송하나요?**
게임의 타이틀 ID와 이름, 플레이 시작·종료 시각, 플레이 시간, 콘솔 사용자 닉네임입니다.

**어떻게 삭제하나요?**
설치 프로그램을 열고 Y를 눌러 설정으로 이동한 다음, **트래커 삭제**를 선택하세요. 콘솔 연결은 gowithme.club 설정에서 해제할 수 있습니다.

**순정 Switch를 쓰고 있습니다.**
순정 Switch는 홈브류 없이 gowithme.club에서 친구 코드로 연결할 수 있습니다.

## 소스에서 빌드

`switch-libjson-c`와 `switch-curl`이 포함된 [devkitPro](https://devkitpro.org)가 필요합니다.

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## 다른 플랫폼

- **탈옥·CFW 콘솔:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **공식 계정:** PlayStation · Steam · Xbox · Nintendo · Discord ([gowithme.club](https://gowithme.club)에서 연결)

## 지원

[Telegram 지원](https://t.me/gowithme_club_support) · [GitHub 이슈](https://github.com/gowithme-club/switch-playtime-tracker/issues) · 풀 리퀘스트도 환영합니다.

## 라이선스

[MIT](../../LICENSE).

비공식 홈브류이며 Nintendo와 제휴하거나 Nintendo의 승인을 받지 않았습니다. Nintendo Switch는 Nintendo의 상표입니다.
