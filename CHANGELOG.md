# Changelog — Heroes Car / سيارة هيروس

All notable changes to this project are documented in this file.
The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [v1.0.0-heroes] — 2026-12-10

### Added
- Full mirror of the VDrift repository: all branches, tags, and commit history preserved.
- **Android port, milestone 1:** `android/` SDL3 scaffold + CI that builds a
  debug APK artifact (boot-screen core with the animated brand gradient).
- CI workflow producing a playable Linux bundle artifact (binary + official game data).
- Full rebrand to Heroes Car / سيارة هيروس (executable `heroes-car`, settings `~/.heroes-car`).
- Central brand identity header `src/branding.h` with the animated UI palette
  (Cyan → Magenta → Gold) and brand strings.
- Window title uses the new bilingual brand title.
- `NOTICE`, `REBRANDING.md`, `CONTRIBUTING.md`, `CODE_OF_CONDUCT.md`.
- `docs/BRAND_GUIDE.md` design system (palette, typography, motion).
- SCons build options `lto=1` and `march_native=1` for optimized release builds.
- `.clang-format`, `.editorconfig`, `.gitattributes`.

### Changed
- All textual branding references updated (docs, packaging, desktop entries, build scripts).
- Files renamed: `vdrift/` → `heroes-car/`, `vdrift.desktop` → `heroes-car.desktop`,
  `vdrift.appdata.xml` → `heroes-car.appdata.xml`, plus tools/ and docs/ counterparts.

### Preserved
- All original VDrift branches, tags, and history.
- GPL-3.0 license and original author credits (`LICENSE`, `docs/Authors_and_contributors.md`).
- Upstream service URLs (`vdrift.net`, SourceForge `vdrift`/`vdrift-data`) used by
  the update system and documentation.
