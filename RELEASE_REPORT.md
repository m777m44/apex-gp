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

- Command: `scons release=1` — **failed, exit 2** (see `/tmp/build.log`):
  `pkg-config: not found` → `ParseConfig('pkg-config bullet ...') exited 127`.
- Root cause is the sandbox environment, not the rebrand: no `pkg-config`, and
  the SDL3 / Bullet / Vorbis / curl / libdeflate development headers are not
  installed; the sandbox has no root and no package/network access to add them.
- Syntax checks that were possible all pass: `SConstruct` (Python compile),
  `heroes-car.appdata.xml` (XML parse), `heroes-car.desktop`,
  `src/branding.h` (g++ -fsyntax-level build with warnings level `-Wall -Wextra`).
- No sed-broken C++ identifiers: every remaining `heroes-car` occurrence in
  `src/` is inside string literals or comments.

## 7. Smoke test

**Not run — blocked by the build (§6).** The binary cannot compile in this
headless environment (no OpenGL display for the game either). A manual smoke
pass on a desktop machine is required before merging:
launch `./build/heroes-car`, enter the main menu, open settings, change
language, start a 30s test race, exit cleanly.

## 8. Legal compliance (GPL)

- `LICENSE` (GPL-3.0): **untouched** — verified via `git diff`.
- `docs/Authors_and_contributors.md` (author credits): **untouched**.
- Upstream identity preserved in `NOTICE` + `REBRANDING.md`; only
  branding/packaging/doc references were renamed.
- Upstream service URLs (`vdrift.net`, SourceForge `vdrift`/`vdrift-data`) kept
  functional on purpose (update system + docs).

## 9. Roadmap (next steps)

1. Merge the PR, then build on a machine with the dev dependencies and run the
   smoke pass (§7).
2. Apply the glassmorphism + motion spec to the GUI pages in the data pack
   (`vdrift-data`), including Cairo/Inter fonts.
3. Capture real screenshots into `docs/screenshots/`.
4. Cut `v1.1.0-heroes` with the themed data pack.

## 10. Links

- Pull request: see the PR opened from `heroes-car-dev` → `master`.
- Release: `v1.0.0-heroes` on GitHub Releases.
- Brand guide: `docs/BRAND_GUIDE.md` · Rebrand log: `REBRANDING.md`.
