# Russian localization

This folder is the Russian loose-file overlay. Put only translated/replacement files here; the original GOG
`Assets/` directory remains untouched.

Mirror the paths requested by the game. The initial text resources go here:

```text
localization/ru/
├── text.ini
├── lang0/
│   ├── citynames_enu.txt
│   ├── credits_enu.txt
│   ├── location_names_enu.txt
│   ├── opedia_enu.txt
│   ├── piratenames_enu.txt
│   ├── piratesopening1_enu.txt
│   ├── piratesopening2_enu.txt
│   └── shipnames_enu.txt
├── strings.tsv
└── str_rus.str          # generated; do not edit by hand
```

The `_enu` suffix is intentional: the GOG game requests these loose resources under their original English filenames.
The file contents are the translations. Keep filenames lowercase for Linux.

Edit `strings.tsv` as UTF-8 with two tab-separated columns, `source` and `translation`. Leave a translation cell
empty until that entry is translated. Build the binary table with:

```bash
python tools/localization/build_string_table.py localization/ru/strings.tsv
```

The output is CP1251 and is named `str_rus.str`. The source text must match the exact string seen by the runtime after
token expansion, including placeholders such as `@__NUM0`.

No GOG or third-party localization assets are copied into this repository. The original bitmap fonts still need a
Cyrillic-capable replacement before every Russian character can be displayed correctly.
