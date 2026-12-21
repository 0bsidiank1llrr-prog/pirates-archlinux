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

## String table

Edit `strings.tsv` as UTF-8 with two tab-separated columns, `source` and `translation`. Build the binary table
with:

```bash
python tools/localization/build_string_table.py localization/ru/strings.tsv
```

The output is `str_rus.str` in CP1251. The source text must match the exact string seen by the runtime after token
expansion, including placeholders such as `@__NUM0`.

## Remaining work

This is a first translation pass, not a complete localization. The encyclopedia, credits, names, and most hard-coded
interface strings still need translation. The bitmap fonts also need Cyrillic glyphs before all Russian text can
display correctly.


## Russian bitmap fonts

The five bitmap font pairs in this directory are the matching 1C Russian `.fnt` and `.dds` resources, sourced from [pirates-archlinux-rus](https://github.com/knightofflamingsword-beep/pirates-archlinux-rus/tree/main/Assets/ALLFILES). They override the English GOG font assets only when the Russian locale is selected. The GOG high-resolution font atlases are not compatible with the 1C glyph maps; the runtime therefore skips those generic HD atlases for Russian and uses the matching original 1C textures. Russian-specific HD atlases can later be added under `localization/ru/pirates64_assets/fonts/` without affecting English.
