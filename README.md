# Heroes Car — سيارة هيروس

> لعبة سباق مبنية على محرك VDrift مفتوح المصدر، بهوية بصرية حديثة، ألوان متحركة،
> وتجربة قيادة سلسة وأنيقة واحترافية.

![License](https://img.shields.io/badge/License-GPL--3.0-blue)
![Version](https://img.shields.io/badge/Version-v1.0.0--heroes-00E5FF)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS%20%7C%20Windows-lightgrey)

Heroes Car is a cross-platform, open source driving simulation based on the
[VDrift](https://github.com/VDrift/vdrift) engine, rebranded and polished with a
modern visual identity.

## الميزات

- قيادة واقعية بمحاكاة فيزياء دقيقة (VDrift physics).
- واجهة عصرية بأسلوب Glassmorphism وألوان متحركة (Cyan → Magenta → Gold).
- حركات سلسة مبنية على delta-time لثبات التجربة على 30/60/144 FPS.
- أكثر من 40 سيارة وحلبة، قابلة للتنزيل عبر نظام التحديث المدمج.

## التثبيت

 حمّل الإصدار الرسمي من صفحة
[Releases](https://github.com/m777m44/apex-gp/releases)، أو ثبّت من المصدر
كما في القسم التالي. تحتاج بطاقة رسومية تدعم OpenGL 2.0 (ويُنصح بـ 3.3)،
ومعالج 2 GHz أو أسرع، و512 MB ذاكرة على الأقل.

## البناء من المصدر

المتطلبات: `scons`, `libsdl3-dev`, `libbullet-dev`, `libvorbis-dev`,
`libcurl4-*-dev`, `libdeflate-dev`, ومكتبات OpenGL للتطوير.

```bash
scons release=1          # بناء Release (-O3)
scons release=1 lto=1    # مع تحسين الربط LTO (اختياري)
./build/heroes-car       # تشغيل اللعبة
```

لتثبيت النظام: `scons release=1 install prefix=/usr/local`

## الحقوق

- الكود الأصلي: VDrift (GPL-3.0) — حقوق المؤلفين الأصليين محفوظة، راجع
  `LICENSE` و`docs/Authors_and_contributors.md`.
- العلامة التجارية والتصميم والتوثيق الجديد: © 2026 m777m44 — راجع `NOTICE`
  و`REBRANDING.md` لتفاصيل إعادة الهوية الكاملة.

## للمطورين

- راجع `CONTRIBUTING.md` قبل إرسال أي PR.
- دليل الهوية البصرية: `docs/BRAND_GUIDE.md`.
- سجل التغييرات: `CHANGELOG.md`.
