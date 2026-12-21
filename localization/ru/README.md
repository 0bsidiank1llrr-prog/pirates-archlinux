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

The main-menu title and options, as well as code-built town descriptions, are translated through a separate STBL
string table. The UTF-8 TSV catalogue is `strings.tsv`; each source must match the exact runtime text, including
leading spaces, line breaks, trailing spaces and token placeholders left by the formatter. Rows with Russian
token values in the source can set the optional `source_encoding` column to `cp1251`.

The Russian 1C corpus is in the companion repository
[`pirates-archlinux-rus`](https://github.com/knightofflamingsword-beep/pirates-archlinux-rus), at
`Assets/ALLFILES/str_enc.str`. Rebuild the table from the project root with:

```bash
python tools/localization/build_string_table.py localization/ru/strings.tsv \
  --base-table /path/to/pirates-archlinux-rus/Assets/ALLFILES/str_enc.str
```

The 1C table contains 18,293 source hashes but stores text only for translated entries. The builder filters the
untranslated index references, imports the 12,853 available translations, then merges the curated entries in
`strings.tsv`. The current table also includes 1,584 variants of the six town-arrival descriptions, covering all
token nationalities, city types and city-name genders. Its exact case-sensitive path is the root of
`localization/ru/`, not `lang0/`.

The source table's language field is not used by the game's STBL reader; the builder writes the language ID used by
this port. Russian text is kept in CP1251. Curated TSV translations override an imported row with the same hash.
When no `--base-table` is supplied, the builder reuses an existing output table so a normal rebuild does not discard
the imported corpus.

## City, village, ship and pirate names

The four Russian name lists are supplied by the companion 1C repository under `Assets/ALLFILES/`. Build them
from the project root with:

```bash
python tools/localization/build_name_lists.py \
  --gog-unpacked /path/to/fpk/unpacked \
  --one-c-source /path/to/pirates-archlinux-rus/Assets/ALLFILES
```

The builder compares the line and section layout against the GOG originals in `fpk/unpacked/lang0/`, including
section labels and entry counts. It validates that the localized lists have valid M/F/N gender markers without
forcing Russian names to keep the grammatical gender of their English originals. It removes the 1C-only
`^U[...]` markup (which the game does not parse in name records), converts the UTF-8 files to CP1251, removes
the UTF-8 BOM and normalizes Ё/ё to Е/е for the supplied bitmap fonts. It writes these files at the root of
`localization/ru/`, matching the paths requested by the game:

- `CityNames_ENU.txt`
- `Location_Names_ENU.txt`
- `ShipNames_ENU.txt`
- `PirateNames_ENU.txt`

## Pirateopedia and credits

The companion 1C repository supplies the complete Russian `opedia_enu.txt` and `credits_enu.txt` resources
under `Assets/ALLFILES/`. Build them from the project root with:

```bash
python tools/localization/build_long_text.py --one-c-source /path/to/pirates-archlinux-rus/Assets/ALLFILES
```

The builder checks the Pirateopedia's article markers and inline links, as well as the credits formatting
directives consumed by the game. It removes the UTF-8 BOM, converts the text to CP1251 and normalizes Ё/ё to Е/е
for the supplied bitmap fonts. Unsupported accented Latin letters in credits are reduced to their base Latin letter
so names remain readable in the game's narrow-text renderer. The Russian Pirateopedia also includes the 1C
artillery article, which is an additional entry compared with the extracted GOG text.

Both runtime files are placed at the root of `localization/ru/`, not in `lang0/`.

## Current coverage

- 12,853 translated entries imported from the Russian 1C STBL corpus.
- 2,855 curated runtime string keys in `strings.tsv`; the merged table contains 15,707 unique translated keys.
- The curated keys cover the main and system menus, difficulty and era descriptions, town menus and arrival descriptions, the Hall of Champions, player status and career screens, fleet and trade screens, relations, tavern and governor interactions, duels, land battles, stealth scenes and gameplay messages.
- All 636 values in the GOG `text.ini` token groups.
- Russian subtitles for both opening sequences.
- 47 city names, 140 location names, 618 ship names and 82 pirate names.
- The Russian Pirateopedia and credits.

The source review covers the code-defined text paths listed above. A final play-through is still needed to catch text that may be supplied by other game assets or only shown in less common situations.

## Russian bitmap fonts

The five bitmap font pairs in this directory are the matching 1C Russian `.fnt` and `.dds` resources, sourced from
the companion repository's `Assets/ALLFILES/` directory. They override the English GOG font assets only when the
Russian locale is selected. The GOG high-resolution font atlases are not compatible with the 1C glyph maps; the
runtime therefore skips those generic HD atlases for Russian and uses the matching original 1C textures.
Russian-specific HD atlases can later be added under `localization/ru/pirates64_assets/fonts/` without affecting English.
