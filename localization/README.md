# Localization overlays

Each language has its own loose-file overlay under this directory. The runtime selects the folder from the system
language and mounts it ahead of the original game assets. No FPK repacking is required.

Supported folder tags:

| Language | Folder |
| --- | --- |
| English (US) | `en` |
| English (UK) | `en-gb` |
| English (Canada) | `en-ca` |
| Russian | `ru` |
| German | `de` |
| French | `fr` |
| Italian | `it` |
| Dutch | `nl` |
| Portuguese | `pt` |
| Brazilian Portuguese | `pt-br` |
| Spanish | `es` |

Mirror the resource's virtual path inside the language folder. For example, put `text.ini` at the locale root and
files requested from `lang0/` inside a matching `lang0/` subdirectory. File and directory names should be lowercase
on Linux.

A locale can start with only text resources. Its compiled string table is optional; when present, use the filename
expected by the game's language ID (Russian: `str_rus.str`). The source translation catalogue and builder are
documented in the locale's README and `tools/localization/`.
