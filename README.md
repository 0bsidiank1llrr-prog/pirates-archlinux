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
Files are placed at the locale root when the game requests a root-level resource; opening-movie subtitle files keep
their `lang0/` path.

The current Russian locale lives in `localization/ru/`. The GOG build requests external resources using the original
`_ENU` filenames. Name lists, the encyclopedia and credits are looked up at the locale root (for example,
`CityNames_ENU.txt`, `opedia_ENU.txt` and `Credits_ENU.txt`); opening-movie subtitles are read from `lang0/`.
The compiled Russian string table is also at the locale root and must keep the exact case-sensitive filename
`str_RUS.STR`.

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

Build the four translated name lists against the locally extracted GOG files and the companion 1C assets:

```bash
python tools/localization/build_name_lists.py \
  --gog-unpacked /path/to/fpk/unpacked \
  --one-c-source /path/to/pirates-archlinux-rus/Assets/ALLFILES
```

The tool checks the GOG and 1C section layout and entry counts before writing the root-level game resources as
CP1251. It produces `CityNames_ENU.txt`, `Location_Names_ENU.txt`, `ShipNames_ENU.txt` and
`PirateNames_ENU.txt`.

Build the Russian Pirateopedia and credits from the 1C source files with:

```bash
python tools/localization/build_long_text.py --one-c-source /path/to/pirates-archlinux-rus/Assets/ALLFILES
```

The tool writes `opedia_ENU.txt` and `Credits_ENU.txt` at the locale root. It converts the UTF-8 source to
CP1251, removes the BOM, normalizes Ё/ё to Е/е for the supplied bitmap fonts and checks the article links and
credits formatting directives.

The Russian locale includes the imported string-table corpus, all 636 token values, opening subtitles, the four
name lists, the Pirateopedia, credits and matching 1C Cyrillic bitmap font replacements.

## Project layout

- `src/`: reconstructed game source.
- `linux/`: Arch/Linux platform layer, native dependencies and compatibility layers.
- `third_party/`: source code used by the engine and other third-party code.
- `dist/`: Linux runtime assets and key map; no copyrighted game data.
