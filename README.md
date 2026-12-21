# Sid Meier's Pirates! — Arch Linux

A native x86-64 Linux rebuild of the 2004 Firaxis game, targeted specifically at Arch Linux. The game uses SDL3 for
windowing, input and audio, and DXVK Native for Direct3D 9 on Vulkan. It does not use Wine to run.

The original game data is not included. You need a legitimate GOG, Steam or retail installation of Sid Meier's
Pirates! and its `Assets/` directory.

## Build

Install the build dependencies:

```bash
sudo pacman -S --needed base-devel clang cmake ffmpeg flex bison git glslang ninja pkgconf python sdl3 spirv-headers vulkan-headers vulkan-icd-loader wine perl-json meson
```

Then build:

```bash
./build.sh
```

The executable is created at `build/linux/pirates64`. The first build prepares the Gamebryo source tree, builds
vkd3d-shader 2.2 and DXVK Native locally, then compiles the game. Later builds reuse those dependencies.

Arch's `vkd3d` package currently provides vkd3d-shader 2.1, while this port uses the 2.2 API. The build therefore
compiles the pinned 2.2 library under `build/` instead of trying to use an incompatible system version.

The `wine` package is needed only for Windows SDK headers and WIDL during compilation. The game itself is a native
Linux executable and does not launch through Wine. Install the Vulkan driver appropriate for your graphics card.

## Run

The game needs a writable working directory containing the original game's `Assets/` and `custom/` directories,
plus `pirates64_assets/` and `KeyMap_WASD.ini` from `dist/`. The original game data must remain in your own
installation; it is not redistributed here.

For example, from a directory containing those files:

```bash
/path/to/pirates-archlinux/build/linux/pirates64
```

You can also set `PIRATES_GAME_DIR` to that directory. Saves are stored under
`~/.local/share/pirates64/Documents` by default. Set `PIRATES64_DEBUG=1` to print game diagnostics to stderr.

See `dist/README.txt` for controls, settings and save locations, and `docs/features/gamepad.md` for controller
configuration.

## Project layout

- `src/`: reconstructed game source.
- `linux/`: Arch/Linux platform layer, native dependencies and build configuration.
- `third_party/`: source code used by the engine and compatibility layers.
- `dist/`: Linux runtime assets and key map; no copyrighted game data.
