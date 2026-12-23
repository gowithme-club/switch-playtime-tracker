<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Switch Playtime Tracker. gowithme.club: تاريخك الكامل في الألعاب ضمن ملف تعريف واحد، من أجهزة PS5 وPS3 وSwitch المعدّلة ومن حسابات PlayStation وSteam وXbox وNintendo الرسمية" width="100%"></a>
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
  <a href="README.id.md" lang="id">Bahasa Indonesia</a> ·
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <b>العربية</b>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/switch-playtime-tracker/releases/latest"><img alt="أحدث إصدار" src="https://img.shields.io/github/v/release/gowithme-club/switch-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="جهاز Switch يعمل بـ Atmosphere" src="https://img.shields.io/badge/Switch-Atmosphere-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="ترخيص MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Switch Playtime Tracker

متتبع homebrew مفتوح المصدر لوقت اللعب على جهاز Nintendo Switch معدّل يعمل بنظام
Atmosphere CFW. يسجل وقت اللعب وجلسات اللعب وساعات اللعب في كل لعبة، ويزامنها مع
ملف تعريفك على [gowithme.club](https://gowithme.club). لا حاجة إلى
Nintendo Switch Online. تطبيق تثبيت واحد يجهّز كل شيء ويربط الجهاز برمز QR.

**المتطلبات:** جهاز Nintendo Switch يعمل بـ Atmosphere مع قائمة homebrew (homebrew menu)، ووسيلة لنسخ ملف واحد إلى بطاقة SD (قارئ بطاقات أو FTP)، وحساب مجاني على gowithme.club.<br>
**تم الاختبار على:** برنامج النظام 19.0.0–23.5.0 مع Atmosphere 1.10.1–1.12.2.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="ملف تعريف على gowithme.club يعرض ألعاب Switch: 196 ساعة من وقت اللعب وعدد ساعات اللعب في كل لعبة" width="100%">
</p>

## الميزات

**على الجهاز**

- يسجّل كل جلسة لعب: البداية والنهاية والمدة.
- يرفع السجل السابق لتثبيته.
- يضيف فقط ألعاب المستخدم الذي تختاره.
- يعرض وقت لعبك بعد كل لعبة، مع الـ overlay (Ultrahand).
- يستكمل الأيام التي لعبتها دون اتصال.
- يدعم 13 لغة.

<p align="center">
  <img src="../../.github/assets/notification.png" alt="الإشعار على الجهاز بعد اللعب: اسم اللعبة ومدة الجلسة والوقت الإجمالي" width="100%">
</p>

**في ملفك على gowithme.club**

- الساعات لكل لعبة وكل الجلسات حسب اليوم.
- حالة «يلعب الآن» مباشرة.
- إحصاءات: تقويم النشاط والأرقام القياسية والساعات حسب المنصة.
- ملف واحد لـ Switch وPlayStation وXbox وSteam والكمبيوتر.
- تقارير أسبوعية وشهرية.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="إحصاءات ملف التعريف نفسه على Switch: الساعات والألعاب، وتقويم النشاط، والأرقام القياسية، والساعات حسب الشهر" width="100%">
</p>

## التثبيت

1. نزّل `gowithme.club_v<version>.nro` من
   [أحدث إصدار](https://github.com/gowithme-club/switch-playtime-tracker/releases/latest)
   وضعه في مجلد `switch` على بطاقة SD.
2. افتح قائمة homebrew من الألبوم (Album) أو بتشغيل أي لعبة مع الضغط على R، ثم
   شغّل **gowithme.club**. سيثبّت الوحدة ويشغّلها دون إعادة تشغيل الجهاز، ويعرض
   رمزًا من ستة أرقام مع رمز QR.
3. امسح رمز QR بهاتفك، أو أدخل الرمز على
   [gowithme.club/switch](https://gowithme.club/switch). سجّل الدخول عبر Google أو
   Telegram أو Discord؛ يُنشأ حساب جديد عند أول تسجيل دخول.

<p align="center">
  <img src="../../.github/assets/installer-pairing.png" alt="برنامج التثبيت على الجهاز: «Link this console»، ورمز من ستة أرقام ورمز QR" width="49%">
  <img src="../../.github/assets/installer-linked.png" alt="برنامج التثبيت بعد الربط: رمز QR لملف التعريف" width="49%">
</p>

لا حاجة إلى كتابة ملف إعدادات. للتحديث، افتح برنامج التثبيت: إذا صدر إصدار أحدث،
فإنه ينزّله من GitHub بنفسه ويستبدل الوحدة في مكانها. أما الإصدارات الأقدم
من 1.5.0 فتُحدَّث يدويًا: ضع `gowithme.club_v<version>.nro` الجديد في مجلد
`switch` وافتحه. تكتب الوحدة سجل عملها في `config/gowithme.club/log.txt` على
بطاقة SD.

## الأسئلة الشائعة

**كيف أتتبع وقت اللعب على جهاز Switch معدّل؟**
افتح برنامج التثبيت هذا واربط الجهاز بالرمز الذي يعرضه. ستظهر بعدها الجلسات
والساعات في ملف تعريفك.

**هل أحتاج إلى Nintendo Switch Online؟**
لا. يقرأ المتتبع سجل اللعب في الجهاز ولا يتصل بخدمات Nintendo.

**هل يحتسب الألعاب التي لُعبت قبل تثبيته؟**
نعم. في التشغيل الأول يرفع تاريخ تشغيل الألعاب المحفوظ في سجل اللعب على الجهاز.

**ما الفرق بينه وبين NX Activity Log؟**
يعرض NX Activity Log سجل اللعب على الجهاز نفسه. أما هذا المتتبع فيقرأ السجل ذاته
ويرسله إلى ملف تعريفك على gowithme.club، حيث تظهر الساعات على الويب بجانب أجهزتك
وحساباتك الأخرى.

**يتشارك عدة أشخاص جهاز Switch واحدًا. هل هذه مشكلة؟**
يُربط جهاز Switch بملف تعريف واحد على gowithme.club. عند ربطه تختار المستخدم
الخاص بك، ولا تُضاف إلا ألعاب هذا المستخدم. ويمكن إضافة الآخرين إلى ملف التعريف
نفسه من إعدادات حسابك.

**هل يعمل دون اتصال بالإنترنت؟**
نعم. الأيام التي تمر دون إنترنت تُرسل من السجل فور عودة اتصال الجهاز.

**كيف أوقفه؟**
أوقف `gowithme.club` في قائمة **Sysmodules** ضمن الـ overlay (Ultrahand أو Tesla).

**هل اكتمل التثبيت؟ وهل يعمل؟**
افتح برنامج التثبيت مرة أخرى: سيُظهر ما إذا كانت الوحدة تعمل وما إذا كان الجهاز
مرتبطًا. وتظهر الوحدة أيضًا في قائمة Sysmodules ضمن الـ overlay.

**ماذا يرسل؟**
الـ title ID للعبة واسمها، ووقتي بدء الجلسة وانتهائها، ووقت اللعب، ولقب ملف التعريف على
الجهاز.

**كيف أزيله؟**
افتح برنامج التثبيت، واضغط Y لفتح Settings، ثم اختر **Remove the tracker**.
يمكنك إلغاء ربط الجهاز من إعداداتك على gowithme.club.

**لدي جهاز Switch غير معدّل.**
يُربط جهاز Switch غير المعدّل على gowithme.club عبر رمز الصديق (Friend Code)، دون
أي homebrew.

## البناء من المصدر

تحتاج إلى [devkitPro](https://devkitpro.org) مع `switch-libjson-c` و`switch-curl`:

```bash
dkp-pacman -S switch-libjson-c switch-curl
make            # dist/switch/gowithme.club_v<version>.nro
```

## منصات أخرى

- **أجهزة معدّلة:** [PS5 Playtime Tracker](https://github.com/gowithme-club/ps5-playtime-tracker) · [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker)
- **حسابات رسمية:** PlayStation · Steam · Xbox · Nintendo · Discord، على [gowithme.club](https://gowithme.club)

## الدعم

راسلنا عبر [دعم Telegram](https://t.me/gowithme_club_support) أو
[المشكلات على GitHub](https://github.com/gowithme-club/switch-playtime-tracker/issues)،
ونرحب بطلبات pull request.

## الترخيص

‏[MIT](../../LICENSE).

برنامج homebrew غير رسمي، غير تابع لشركة Nintendo ولا معتمد منها.
Nintendo Switch علامة تجارية لشركة Nintendo.
