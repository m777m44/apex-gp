# Rebranding Log — VDrift → Heroes Car / سيارة هيروس

| Item                  | Before                | After                                  |
|-----------------------|-----------------------|----------------------------------------|
| Product Name          | VDrift                | Heroes Car / سيارة هيروس                |
| Package Folder        | `vdrift`              | `heroes-car`                           |
| Executable / Target   | `vdrift`              | `heroes-car`                           |
| Macro / Env Prefix    | `VDRIFT`              | `HEROES_CAR`                           |
| Settings Directory    | `~/.vdrift`           | `~/.heroes-car`                        |
| Data Install Path     | `share/games/vdrift`  | `share/games/heroes-car`               |
| Desktop / AppData     | `vdrift.desktop`      | `heroes-car.desktop`                   |
| Brand Owner           | VDrift                | m777m44 (© 2026)                       |
| License               | GPL-3.0               | GPL-3.0 (unchanged)                    |

## Preserved intentionally (functional / legal)

- `LICENSE` — original GPL-3.0 text, untouched.
- `docs/Authors_and_contributors.md` — original author attribution, untouched.
- Upstream service URLs: `vdrift.net`, `wiki.vdrift.net`, and the SourceForge
  `vdrift` / `vdrift-data` project paths used by the update system and docs.
  These are live external services; renaming them would break updates and
  documentation links.
- Window title shows the new brand; original project identity is kept in
  NOTICE and this file for GPL compliance.

## Renamed files

- `vdrift/` → `heroes-car/`
- `vdrift.desktop` → `heroes-car.desktop`
- `vdrift.appdata.xml` → `heroes-car.appdata.xml`
- `tools/autopackage/vdrift.apspec` → `tools/autopackage/heroes-car.apspec`
- `tools/autopackage/vdrift_64.apspec` → `tools/autopackage/heroes-car_64.apspec`
- `tools/autopackage/vdrift.desktop` → `tools/autopackage/heroes-car.desktop`
- `tools/valgrind/vdrift.supp` → `tools/valgrind/heroes-car.supp`
- `tools/debian/vdrift*.install` / `vdrift*.dirs` → `heroes-car*`
- `docs/VDrift_config.md` → `docs/Heroes_Car_config.md`
- `heroes-car/raw/.../miura_vdrift_899.jpg` → `miura_heroes-car_899.jpg`
