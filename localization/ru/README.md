# Russian localization

This directory contains the Russian loose-file overlay. Original GOG game data remains outside this repository.

## Token values and opening subtitles

The UTF-8 translation catalogue is in `catalogue.tsv`. It covers all 636 token values from the GOG `text.ini`
and the subtitles in the two opening sequences. The builder checks every source phrase against the extracted GOG
version before replacing it, so it stops rather than silently applying a translation to a different source file.

From the project root, run:

```bash
python tools/localization/build_overlay.py --unpacked /path/to/fpk/unpacked
```

The `--unpacked` path must contain `Pak1/text.ini` and `lang0/` from the locally extracted GOG assets. The
builder writes runtime files into this directory. Runtime text files are encoded as CP1251, without a UTF-8 BOM.
Edit `catalogue.tsv` in UTF-8 and rebuild; do not edit generated files by hand. The game expects the original
`_enu` filenames, so those suffixes are intentional.

## Main menu and code-embedded strings

The main-menu title and options are hard-coded in the game and translated through a separate STBL string table.
The UTF-8 TSV catalogue is `strings.tsv`; each source must match the exact runtime text, including leading spaces,
line breaks and trailing newlines.

The Russian 1C corpus is in the companion repository
[`pirates-archlinux-rus`](https://github.com/knightofflamingsword-beep/pirates-archlinux-rus), at
`Assets/ALLFILES/str_enc.str`. Rebuild the table from the project root with:

```bash
python tools/localization/build_string_table.py localization/ru/strings.tsv \
  --base-table /path/to/pirates-archlinux-rus/Assets/ALLFILES/str_enc.str
```

The 1C table contains 18,293 source hashes but stores text only for translated entries. The builder filters the
untranslated index references, imports the 12,853 available translations, then merges the curated entries in
`strings.tsv`. The current `str_RUS.STR` therefore contains 12,855 entries. Its exact case-sensitive path is
the root of `localization/ru/`, not `lang0/`.

The source table's language field is not used by the game's STBL reader; the builder writes the language ID used by
this port. Russian text is kept in CP1251. Curated TSV translations override an imported row with the same hash.
When no `--base-table` is supplied, the builder reuses an existing output table so a normal rebuild does not discard
the imported corpus.

## Current coverage

- 12,855 hard-coded strings in `str_RUS.STR`, including the main-menu title and options.
- All 636 values in the GOG `text.ini` token groups.
- Russian subtitles for both opening sequences.

The standalone `credits_enu.txt`, `opedia_enu.txt`, city/location/pirate/ship name lists and remaining visual
assets are separate resources. They are the next localization stage.

## Russian bitmap fonts

The five bitmap font pairs in this directory are the matching 1C Russian `.fnt` and `.dds` resources, sourced from
the companion repository's `Assets/ALLFILES/` directory. They override the English GOG font assets only when the
Russian locale is selected. The GOG high-resolution font atlases are not compatible with the 1C glyph maps; the
runtime therefore skips those generic HD atlases for Russian and uses the matching original 1C textures.
Russian-specific HD atlases can later be added under `localization/ru/pirates64_assets/fonts/` without affecting English.
