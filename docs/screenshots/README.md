# Screenshots

In-game screenshots (main menu, HUD, settings) require a compiled
`heroes-car` binary and an OpenGL-capable display (X11/Wayland). This
environment is headless, so no real screenshots are included yet.

To capture them after building on a desktop machine:

```bash
./build/heroes-car
# main menu → press F12 (or your system screenshot key)
# save as: main-menu.png, hud.png, settings.png in this folder
```

The brand look they should reflect is documented in `docs/BRAND_GUIDE.md`.
