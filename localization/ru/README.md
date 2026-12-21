# Russian localization

This directory contains the Russian loose-file overlay. Original GOG assets remain outside this repository.

## Build the text overlay

The UTF-8 translation catalogue is in `catalogue.tsv`. It currently translates the game's token values in
`text.ini` and the subtitles in the two opening sequences. The builder checks every source phrase against the
extracted GOG version before replacing it, so it will stop rather than silently apply a translation to a different
source file.

From the project root, run:

```bash
python tools/localization/build_overlay.py --unpacked /path/to/fpk/unpacked
```

The `--unpacked` path must contain `Pak1/text.ini` and `lang0/` from the locally extracted GOG assets. The
builder writes these runtime files into this directory:

- `text.ini`
- `lang0/piratesopening1_enu.txt`
- `lang0/piratesopening2_enu.txt`

Runtime text files are encoded as CP1251, without a UTF-8 BOM. Edit `catalogue.tsv` in UTF-8 and rebuild; do not
edit the generated files by hand. The game expects the original `_enu` filenames, so those suffixes are intentional.

## Main menu and code-embedded strings

The main-menu title and its complete list of options are hard-coded in the game and translated through a separate
STBL string table. The UTF-8 TSV catalogue is `strings.tsv`; each source must match the exact runtime text,
including leading spaces, newlines and trailing newlines.

Build the table from the project root:

```bash
python tools/localization/build_string_table.py localization/ru/strings.tsv
```

This creates `localization/ru/str_RUS.STR`, the exact filename requested by the game. Translation values are stored
in CP1251. Keep the table in the root of `localization/ru/`, not under `lang0/`. Add further hard-coded interface
strings to `strings.tsv` as localization continues.

## Current coverage

The string table currently translates the main-menu title and all seven main-menu options. Other hard-coded screens,
credits, encyclopedia text and names still need translation. The separate `text.ini` catalogue covers token values,
and the two opening subtitle files are localized.

## Russian bitmap fonts

The five bitmap font pairs in this directory are the matching 1C Russian `.fnt` and `.dds` resources, sourced from
[pirates-archlinux-rus](https://github.com/knightofflamingsword-beep/pirates-archlinux-rus/tree/main/Assets/ALLFILES).
They override the English GOG font assets only when the Russian locale is selected. The GOG high-resolution font
atlases are not compatible with the 1C glyph maps; the runtime therefore skips those generic HD atlases for Russian
and uses the matching original 1C textures. Russian-specific HD atlases can later be added under
`localization/ru/pirates64_assets/fonts/` without affecting English.
