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
original `_enu` filenames, so Russian copies keep those names (for example, `lang0/opedia_enu.txt`). These loose
resource paths use lowercase filenames. The compiled Russian string table is the exception: the game requests the
exact case-sensitive filename `str_RUS.STR` from the root of the locale folder. Other locale tags are `en`, `en-gb`,
`en-ca`, `de`, `fr`, `it`, `nl`, `pt`, `pt-br` and `es`.

The game's code-embedded strings use a separate STBL table. Edit the UTF-8 tab-separated
`localization/ru/strings.tsv` catalogue and build `str_RUS.STR` with:

```bash
python tools/localization/build_string_table.py localization/ru/strings.tsv
```

The source column must exactly match the string after the game's token expansion, including spaces, line breaks and
numbered placeholders. The tool uses the game's byte-wise source hash and writes Russian translations as CP1251.
For another language, pass its three-letter table tag, numeric language ID and target encoding; for example,
`--language-tag FRA --language-id 13 --translation-encoding cp1252`.

The repository does not ship GOG game data or a completed translation. The Russian folder includes an initial
translated string table, token catalogue, opening subtitles and matching 1C Cyrillic bitmap font replacements.
The current string table covers only the main-menu title and options; other hard-coded interface text, credits,
encyclopedia content and names remain to be translated.

## Project layout

- `src/`: reconstructed game source.
- `linux/`: Arch/Linux platform layer, native dependencies and build configuration.
- `third_party/`: source code used by the engine and compatibility layers.
- `dist/`: Linux runtime assets and key map; no copyrighted game data.
