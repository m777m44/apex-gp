# Heroes Car — Brand Guide / دليل الهوية البصرية

## Color Palette — لوحة الألوان

| Token        | Value                          | Usage                        |
|--------------|--------------------------------|------------------------------|
| PRIMARY_1    | `#00E5FF` (cyan electric)      | Primary actions, focus glow  |
| PRIMARY_2    | `#FF2EC4` (magenta neon)       | Accents, hover states        |
| PRIMARY_3    | `#FFD54A` (gold premium)       | Premium highlights, focus ring |
| SURFACE      | `rgba(10, 12, 20, 0.72)`       | Dark glass panels            |
| OUTLINE      | `rgba(255, 255, 255, 0.18)`    | Thin 1px glowing borders     |
| TEXT_HIGH    | `#FFFFFF`                      | Primary text                 |
| TEXT_MED     | `#B8C2CC`                      | Secondary text               |
| DANGER       | `#FF5470`                      | Errors, destructive actions  |
| SUCCESS      | `#2BE59B`                      | Confirmations                |

Dynamic gradient: `linear-gradient(135deg, PRIMARY_1 → PRIMARY_2 → PRIMARY_3)`
with `animation: hue-rotate 8s infinite ease-in-out`.

The palette ships as code constants in `src/branding.h`
(`HeroesCar::color::*`), ready for UI widgets.

## Typography — الخطوط

- Arabic: **Cairo** (600/700) — full RTL support.
- Latin: **Inter** (400/500/700).
- Fonts live in the data pack (`data/fonts/`) with their OFL licenses.
  They are not bundled in this source repository.

## Glassmorphism — الزجاجية والعمق

- Backdrop: `blur(14px) saturate(140%)`.
- 1px `OUTLINE` border + soft outer shadow.
- Corner radius 12–16px, gold focus ring on keyboard focus.

## Motion — الحركة (delta-time based)

| Element          | Spec                                        |
|------------------|---------------------------------------------|
| UI transitions   | 220–360ms, `cubic-bezier(0.22, 1, 0.36, 1)` |
| Hover            | scale 1.02 + glow pulse 900ms               |
| Focus            | soft gold pulse 1.5s                        |
| Page transitions | fade 180ms + slide-Y 12px                   |
| Loading          | shimmer skeleton 1.2s                       |

All durations must be multiplied by `dt` in code so motion stays identical
at 30/60/144 FPS.

## Icons — الأيقونات

- Lucide or Phosphor sets only (SVG, MIT/CC0), stroke width unified at 1.5px.

## About / الحقوق

The About screen text is defined in `src/branding.h`
(`HEROES_CAR_BRAND_ABOUT`):

> Heroes Car — سيارة هيروس | © 2026 m777m44 | مبني على VDrift (GPL)

## Screenshots

Real in-game screenshots require a built binary with an OpenGL display
(see `docs/screenshots/README.md`).
