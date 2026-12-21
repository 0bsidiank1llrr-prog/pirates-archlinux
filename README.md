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

## Localization

Language files are loaded as loose-file overlays from `localization/<tag>/`. The overlay is mounted ahead of the
original `Assets/` index, so a translated file replaces the matching game resource without modifying an FPK archive.
The folder mirrors the resource paths the game requests: for example, `text.ini` at its root and external name lists
under `lang0/`.

The current Russian locale lives in `localization/ru/`. The GOG build requests its external text resources using the
original `_enu` filenames, so Russian copies keep those names (for example, `lang0/opedia_enu.txt`). The compiled
Russian string table is the exception: the game requests the exact case-sensitive filename `str_RUS.STR` from the
root of the locale folder.

The game's code-embedded strings use a separate STBL table. Edit the UTF-8 tab-separated
`localization/ru/strings.tsv` catalogue. To rebuild the full table from the Russian 1C string corpus, pass the
`str_enc.str` file from the companion `pirates-archlinux-rus` repository:

```bash
python tools/localization/build_string_table.py localization/ru/strings.tsv \
  --base-table /path/to/pirates-archlinux-rus/Assets/ALLFILES/str_enc.str
```

The builder imports only translated rows from the sparse 1C table, then merges the curated entries in
`strings.tsv`. Curated entries take precedence. If the output table already exists, ordinary rebuilds preserve its
imported translations even when `--base-table` is omitted. The output uses the language ID expected by this port
and stores Russian text as CP1251.

The Russian locale currently includes the imported string-table corpus, a complete catalogue for the 636 token
values, opening subtitles and matching 1C Cyrillic bitmap font replacements. Some standalone resources—such as the
credits, encyclopedia and name lists—are being added separately.

## Project layout

- `src/`: reconstructed game source.
- `linux/`: Arch/Linux platform layer, native dependencies and build configuration.
- `third_party/`: source code used by the engine and compatibility layers.
- `dist/`: Linux runtime assets and key map; no copyrighted game data.
