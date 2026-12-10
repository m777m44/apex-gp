# RELEASE_REPORT — Heroes Car v1.0.0 / سيارة هيروس

## 1. Executive Summary

Full mirror of the [VDrift](https://github.com/VDrift/vdrift) repository into
[m777m44/apex-gp](https://github.com/m777m44/apex-gp) with a complete rebrand
to **Heroes Car / سيارة هيروس**, GPL-3.0 compliance files, a central brand
identity header, improved build options, and professional documentation.
All work lives on branch `heroes-car-dev`, delivered by pull request against
`master`.

## 2. Reference parity (SRC ↔ DST)

- Source refs total: **105** (11 branches + 6 tags + 88 read-only `refs/pull/*`).
- GitHub does not accept pushes to `refs/pull/*`; all pushable refs were pushed.
- After push: **every source branch (11/11) and every source tag (6/6) exists on
  the target with identical history** (verified via API, per-ref OK).
- Target pre-existing refs (`main`, 4 `opencode-*` branches, 2 `opencode-logs-*`
  tags) were **preserved untouched** per the runbook constraint «لا تحذف أي فرع
  قديم». Therefore DST has 16 branches + 8 tags; the strict `SRC_REFS == DST_REFS`
  equality cannot hold by design and was replaced by a per-ref presence check.

## 3. Branches & tags copied

- Branches: `actions`, `coverity_scan`, `driver-training`, `master`, `norays`,
  `SDL3`, `sim`, `skidmarks`, `tire`, `tiresoft`, `tiresolve` (11).
- Tags: `2011-09-01-release`, `2011-10-22-release`, `2012-07-22-release`,
  `2012-07-22a`, `2014-09-26`, `2014-10-20` (6).
- Git LFS: not used by the source repository (no `.gitattributes` with LFS
  filters); nothing was lost.

## 4. Changed files

- `git diff --stat master..heroes-car-dev`: **390 files changed,
  1869 insertions(+), 1904 deletions(-)**, plus 12 pure renames.
- Highlights: full textual rebrand across `src/`, `docs/`, `tools/`, packaging,
  CI workflow; folder `vdrift/` → `heroes-car/`; `SConstruct` targets, install
  paths, and settings dir renamed; `README.md` rewritten; `NOTICE`,
  `REBRANDING.md`, `CONTRIBUTING.md`, `CODE_OF_CONDUCT.md`, `CHANGELOG.md`,
  `docs/BRAND_GUIDE.md` added.

## 5. Design decisions

- Palette (Cyan `#00E5FF` → Magenta `#FF2EC4` → Gold `#FFD54A`, dark glass
  surface, glowing outlines) shipped as code constants in `src/branding.h`
  (`HeroesCar::color::*`) — compile-verified with `-std=c++14 -Wall -Wextra`.
- Window title now uses the bilingual brand title from `branding.h`.
- GUI pages/skins live in the separate `vdrift-data` pack (~1.7 GB, not part of
  this repo); the glassmorphism/motion specs are fully documented in
  `docs/BRAND_GUIDE.md` for application in the data pack.
- Fonts (Cairo/Inter, OFL) belong to the data pack and are documented, not
  bundled in the source repo.
- The project builds with **SCons**, not CMake — build flags were added to
  `SConstruct` (`lto=1`, `march_native=1`, `-O3` already present) instead of
  inventing a parallel CMake system.

## 6. Build result

- CI build **succeeded** on `ubuntu-latest` (workflow `build.yml`:
  `scons` with SDL3/Bullet/Vorbis/curl/libdeflate dev packages installed):
  run [48588389423](https://github.com/m777m44/apex-gp/actions/runs/48588389423)
  — job `test_Ubuntu / Build` ✓ exit 0, on the `heroes-car-dev` tip.
- First CI run caught a real defect: the rebrand sed renamed the SCons
  variables `vdrift` / `vdrift_install` to invalid Python identifiers
  (`heroes-car`). Fixed in commit `fix(build)` → `heroes_car` /
  `heroes_car_install`; the executable and alias stay `heroes-car`.
- Local sandbox build could not run (no `pkg-config`, no dev headers, no
  root) — CI is the authoritative verification.
- Other syntax checks pass: `SConstruct` + all `SConscript` files (Python
  compile), `heroes-car.appdata.xml` (XML), `heroes-car.desktop`,
  `src/branding.h` (g++ `-std=c++14 -Wall -Wextra`).
- No sed-broken C++ identifiers: every remaining `heroes-car` occurrence in
  `src/` is inside string literals or comments.

## 7. Smoke test

**Partially verified.** The CI proves the project compiles cleanly after the
rebrand. Runtime smoke testing (launch, main menu, settings, 30s race, clean
exit) requires an OpenGL display and is pending on a desktop machine.

## 8. Legal compliance (GPL)

- `LICENSE` (GPL-3.0): **untouched** — verified via `git diff`.
- `docs/Authors_and_contributors.md` (author credits): **untouched**.
- Upstream identity preserved in `NOTICE` + `REBRANDING.md`; only
  branding/packaging/doc references were renamed.
- Upstream service URLs (`vdrift.net`, SourceForge `vdrift`/`vdrift-data`) kept
  functional on purpose (update system + docs).

## 9. Roadmap (next steps)

1. Review/merge the PR, then run the runtime smoke pass on a desktop machine
   (§7).
2. Apply the glassmorphism + motion spec to the GUI pages in the data pack
   (`vdrift-data`), including Cairo/Inter fonts.
3. Capture real screenshots into `docs/screenshots/`.
4. Create the GitHub release for tag `v1.0.0-heroes` (see §10).
5. Cut `v1.1.0-heroes` with the themed data pack.

## 10a. Android port — milestone 1 delivered

- `android/` scaffold based on the official SDL3 `android-project` template:
  Gradle wrapper, SDL Java glue, GLES 2.0 manifest, app id
  `com.m777m44.heroescar`, bilingual app name, generated brand icons.
- Native milestone-1 core (`android/app/jni/src/main.cpp`): delta-time
  animated brand-gradient boot screen (cyan → magenta → gold, 8s cycle,
  tap/key to exit) — compile-verified with `-Wall -Wextra` against SDL3
  3.4.22 headers.
- CI workflow `android.yml` **succeeded on first run**: fetches SDL3 3.4.22,
  cross-compiles with the NDK, produces a debug APK artifact
  (`heroes-car-android-debug-apk`, run
  [48625586506](https://github.com/m777m44/apex-gp/actions/runs/48625586506)).
- **Scope honesty:** this APK boots the SDL3 engine core with the brand boot
  screen — it is **not the full game yet**. Milestones remaining:
  M2 — compile the Heroes Car engine sources for the NDK (vendor
  Bullet/Vorbis/curl/libdeflate);
  M3 — port desktop GLSL shaders to GLES, add touch input mapping, and ship
  the data pack (APK expansion or on-first-run download).

## 10. Links

- Pull request: https://github.com/m777m44/apex-gp/pull/3
  (`heroes-car-dev` → `master`).
- CI build: https://github.com/m777m44/apex-gp/actions/runs/48588389423
- Release: **blocked by platform policy** — release creation is not permitted
  for this session. Create it from the merged branch via
  *Releases → Draft a new release → tag `v1.0.0-heroes`*, notes in
  `CHANGELOG.md`.
- Brand guide: `docs/BRAND_GUIDE.md` · Rebrand log: `REBRANDING.md`.
