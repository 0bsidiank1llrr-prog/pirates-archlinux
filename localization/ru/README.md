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
builder writes runtime files into this directory. Russian runtime resources use the encodings in the inventory below:
the four Russian name tables use paired UTF-8/CP1251 resources; `text.ini` remains CP1251; credits, Pirateopedia and opening subtitles use explicit UTF-8 paths.
Edit `catalogue.tsv` in UTF-8 and rebuild; do not edit generated files by hand. The game expects the original
`_enu` filenames, so those suffixes are intentional.

## Runtime resource encoding inventory

| Resource | Stored encoding | Runtime path |
| --- | --- | --- |
| `Credits_ENU.txt` | UTF-8, no BOM | `PIRATES_MODERN` selects this file and uses the strict UTF-8 reader and Unicode-aware renderer. |
| `Credits_CP1251_ENU.txt` | CP1251, no BOM | Matching builds select this companion for `_ENU` and pass it unchanged to the existing byte-oriented reader/renderer. |
| `opedia_ENU.txt` | UTF-8, no BOM | Explicit UTF-8 Pirateopedia reader and code-point-aware index/navigation. |
| `lang0/piratesopening1_enu.txt`, `lang0/piratesopening2_enu.txt` | UTF-8, no BOM | Opening-movie subtitle reader. |
| `CityNames_ENU.txt`, `Location_Names_ENU.txt`, `ShipNames_ENU.txt`, `PirateNames_ENU.txt` | UTF-8, no BOM | `PIRATES_MODERN` loads through `ReadUtf8TextAsset()` and performs a strict reversible CP1251 projection for legacy `NameRecord` storage. |
| `CityNames_CP1251_ENU.txt`, `Location_Names_CP1251_ENU.txt`, `ShipNames_CP1251_ENU.txt`, `PirateNames_CP1251_ENU.txt` | CP1251, no BOM | Matching builds select these companions and retain the original `TextFileStream` path. |
| `text.ini` | CP1251 | Existing legacy reader; unchanged by the name-table migration. |

This inventory describes runtime resource bytes, not source catalogues: `strings.tsv`,
`strings-dynamic.tsv` and `catalogue.tsv` remain UTF-8 source data.

## Main menu and code-embedded strings

All code-embedded translations, including the imported Russian 1C corpus, live in the UTF-8 TSV file
`strings.tsv`. The game reads this file directly at startup and builds its lookup index in memory. No `.STR`
file is generated or required.

The columns are:

- `hash`: the original 32-bit game hash in hexadecimal.
- `source`: the original phrase when it is known; blank for imported 1C entries that only preserve a hash.
- `translation`: the Russian translation, edited as normal UTF-8 text.
- `source_encoding`: the source encoding used to calculate the hash (`cp1252` by default, `cp1251` for
  source phrases that already contain Russian token values).

Curated entries retain their exact source text, including leading spaces, line breaks, trailing spaces and token
placeholders. Curated translations take precedence over imported 1C rows with the same hash. The merged catalogue
contains 18,397 unique translations.

Validate edits from the project root with:

```bash
python tools/localization/validate_string_catalog.py localization/ru/strings.tsv
```

The runtime converts UTF-8 translations to the game's CP1251 byte representation when loading the catalogue.
When a source phrase is present, validation also checks that its translation preserves every runtime placeholder,
including the token name, gender/number suffix and occurrence count.
The five localized 1C bitmap fonts include dedicated CP1251 glyphs for Ё/ё (`0xA8`/`0xB8`), and the Russian runtime text builders preserve those letters. Typographic em/en dashes remain unsupported by these atlases; use the ordinary hyphen (`-`). The catalogue validator checks translated characters against the glyphs present in the Russian fonts.

## City, village, ship and pirate names

The four Russian name lists are supplied by the companion 1C repository under `Assets/ALLFILES/`. Build them
from the project root with:

```bash
python tools/localization/build_name_lists.py \
  --gog-unpacked /path/to/fpk/unpacked \
  --one-c-source /path/to/pirates-archlinux-rus/Assets/ALLFILES
```

The builder reads the 1C source as strict UTF-8 (with an optional BOM) or UTF-16LE with a BOM and compares its line and
section layout against the GOG originals in `fpk/unpacked/lang0/`, including blank lines, comments, section labels,
entry counts and order. It validates M/F/N metadata without forcing Russian names to keep the grammatical gender of
their English originals. The versioned `tools/localization/name_table_metadata_overrides.json` manifest also
preserves reviewed Russian grammatical-gender corrections for seven ship-name rows whose markers in the external
1C source are known to be incorrect; the generator verifies section, name, source marker and uniqueness before
applying those corrections. It removes the 1C-only `^U[...]` case markup, which the game does not parse in name records,
and writes two byte-identical-in-meaning runtime variants: UTF-8 without a BOM for Modern and strict CP1251 without
a BOM for Matching. CP1251 generation is lossless: if a character cannot be represented, the builder stops and
reports its Unicode code point instead of replacing or transliterating it. Ё/ё are preserved for the dedicated
Russian bitmap-font glyphs.

The game's `TextFormatter::GetLanguageCode()` returns the base code `enu` for Russian, but `PiratesTextFormatter::GetLanguageCode()` turns this into the filename suffix `_ENU` (prefix underscore, uppercase). The selector compares that exact suffix. Modern selects the UTF-8 `_ENU` resource names and loads them through `ReadUtf8TextAsset()`, retaining the normal
`AssetStream` archive/loose-file lookup and overlay precedence. The reconstructed `NameRecord`/`String` fields remain
byte-oriented and unchanged: the Modern reader projects each UTF-8 line into CP1251 only when the mapping round-trips
exactly. If UTF-8 reading or strict projection fails, it logs a warning and attempts the paired CP1251 resource;
if both paths fail, it logs an error instead of silently returning. The existing UTF-8 name store decodes those bytes
into exact UTF-8 names, which are saved by the existing P64X schema-v1 names chunk. Matching selects the
`_CP1251_ENU` companions by changing only the resource suffix and keeps the original `TextFileStream` loader
implementations; the Modern adapter and selector are not compiled into Matching. The Linux CI build also compiles
the Matching `NameTables.cpp` branch as a compile-only target. Other languages continue to use their original
resource names and reader.

The generated files are placed at the root of `localization/ru/`, matching the resource paths requested by the game:

- `CityNames_ENU.txt` and `CityNames_CP1251_ENU.txt`
- `Location_Names_ENU.txt` and `Location_Names_CP1251_ENU.txt`
- `ShipNames_ENU.txt` and `ShipNames_CP1251_ENU.txt`
- `PirateNames_ENU.txt` and `PirateNames_CP1251_ENU.txt`

## Pirateopedia and credits

The companion 1C repository supplies the complete Russian `opedia_enu.txt` and `credits_enu.txt` resources
under `Assets/ALLFILES/`. Build them from the project root with:

```bash
python tools/localization/build_long_text.py --one-c-source /path/to/pirates-archlinux-rus/Assets/ALLFILES
```

The builder checks the Pirateopedia's article markers and inline links, as well as the credits formatting
directives consumed by the game. It also localizes the remaining English credit-role labels (CEO, IT manager,
PR and the Civ IV team) while preserving company and personal names. It emits two credits files from the same
decoded text: `Credits_ENU.txt` in UTF-8 for the modern build and `Credits_CP1251_ENU.txt` in CP1251 for the
matching build. Both retain the same line order, blank lines, CRLF boundaries, formatting directives, font names
and source characters. The matching build selects the CP1251 companion at compile time and uses the unchanged
`ReadTextAssetLines()` path; no UTF-8 bytes are sent to its byte-oriented renderer.

CP1251 generation is strict: characters representable in CP1251 are encoded directly, without normalization,
transliteration or replacement. If any character cannot be represented, the builder stops and reports its Unicode
code point. The current Russian credits therefore have to remain within the CP1251 repertoire. The Russian bitmap
fonts have dedicated Ё/ё glyph slots, and the regression tests cover those characters alongside Cyrillic, Latin
names and CP1251 punctuation. The Pirateopedia remains UTF-8 without a BOM, preserves Unicode text, and includes
the 1C artillery article, which is an additional entry compared with the extracted GOG text.

Both runtime files are placed at the root of `localization/ru/`, not in `lang0/`.

## Current coverage

- 18,397 unique code-embedded translations in the UTF-8 `strings.tsv` catalogue, including the imported Russian 1C corpus and curated runtime strings.
- The curated keys cover the main and system menus, difficulty and era descriptions, town menus and arrival descriptions, the Hall of Champions, player status and career screens, fleet and trade screens, relations, tavern and governor interactions, duels, land battles, stealth scenes and gameplay messages.
- All 636 values in the GOG `text.ini` token groups.
- Russian subtitles for both opening sequences.
- 47 city names, 140 location names, 618 ship names and 82 pirate names.
- The Russian Pirateopedia and credits.

The source review covers the code-defined text paths listed above. A final play-through is still needed to catch text that may be supplied by other game assets or only shown in less common situations.

## Pause menu map background

The Russian pause-menu backdrop is supplied as `pauseMenuBG.dds`, sourced from the companion
`pirates-archlinux-rus/Assets/ALLFILES/pausemenubg.dds` resource. It overrides the original menu background
through the Russian loose-file overlay, including the map's geographic labels.

## Russian bitmap fonts

The five bitmap font pairs in this directory are the matching 1C Russian `.fnt` and `.dds` resources, sourced from
the companion repository's `Assets/ALLFILES/` directory. They override the English GOG font assets only when the
Russian locale is selected. The GOG high-resolution font atlases are not compatible with the 1C glyph maps; the
runtime therefore skips those generic HD atlases for Russian and uses the matching original 1C textures.
Russian-specific HD atlases can later be added under `localization/ru/pirates64_assets/fonts/` without affecting English.


### Dynamic text entries

In addition to `strings.tsv`, the runtime loads the optional `strings-dynamic.tsv` sidecar into the same lookup table. It contains hashes for strings after Russian `text.ini` token values have been expanded (ship types, nationalities, city types, names, ranks, governor dialogue, crew recruitment, sailing prompts, career statistics, retirement summaries, and map labels). Token values are normalized exactly as the runtime overlay normalizes them before hashing. The localization validator checks both files together and rejects duplicate hashes.
