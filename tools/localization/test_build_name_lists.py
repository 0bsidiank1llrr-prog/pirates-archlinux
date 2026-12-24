import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import build_name_lists as builder
from build_name_lists import build_name_lists, clean_runtime_text, encode_runtime_text, read_text

SHIP_HEADERS = [
    "#SPANISH MERCHANT SHIPS", "#SPANISH WARSHIPS", "#SPANISH PIRATES",
    "#ENGLISH MERCHANT SHIPS", "#ENGLISH WARSHIPS", "#ENGLISH PIRATES",
    "#FRENCH MERCHANT SHIPS", "#FRENCH WARSHIPS", "#FRENCH PIRATES",
    "#DUTCH MERCHANT SHIPS", "#DUTCH WARSHIPS", "#DUTCH PIRATES",
    "#PIRATE MERCHANT SHIPS", "#PIRATE WARSHIPS", "#PIRATE PIRATES",
    "#END ENGLISH SHIP NAMES",
]
LOCATION_HEADERS = [
    "#SPANISH VILLAGE NAMES", "#ENGLISH VILLAGE NAMES", "#FRENCH VILLAGE NAMES",
    "#DUTCH VILLAGE NAMES", "#PIRATE HAVEN NAMES", "#INDIAN VILLAGE NAMES",
    "#MISSION NAMES", "#END INDIAN VILLAGE NAMES",
]
PIRATE_HEADERS = [
    "#TOP10", "#SPANISH_PIRATES", "#ENGLISH_PIRATES", "#FRENCH_PIRATES",
    "#DUTCH_PIRATES", "#EVILNAME", "#NPCNAME",
]


class NameListBuilderTests(unittest.TestCase):
    def write_sources(self, root: Path) -> tuple[Path, Path]:
        gog = root / "gog"
        one_c = root / "one-c"
        (gog / "lang0").mkdir(parents=True)
        one_c.mkdir(parents=True)

        city_original = "#CITY_NAMES\nAntigua, M\nBarbados, M\n"
        city_russian = "#CITY_NAMES\nАнтигуа, M\nБарбадос, M\n"

        location_original, location_russian = [], []
        for index, header in enumerate(LOCATION_HEADERS):
            location_original.append(header)
            location_russian.append(header)
            if index < 7:
                location_original.append(f"Original place {index}, M")
                location_russian.append(f"Место {index}, M")

        corrected_rows = {
            "#FRENCH MERCHANT SHIPS": ["Порядочность, M", "Сердце дуба, M"],
            "#FRENCH WARSHIPS": ["Весталка, M"],
            "#DUTCH MERCHANT SHIPS": ["Южное море, M"],
            "#DUTCH WARSHIPS": ["Тревога, M"],
            "#DUTCH PIRATES": ["Гадюка, M"],
            "#PIRATE MERCHANT SHIPS": ["Победа, M"],
        }
        ship_original, ship_russian = [], []
        ship_index = 0
        for header in SHIP_HEADERS:
            ship_original.append(header)
            ship_russian.append(header)
            if header in corrected_rows:
                rows = corrected_rows[header]
                ship_original.extend(
                    f"Original ship {ship_index + row}, M" for row in range(len(rows))
                )
                ship_russian.extend(rows)
                ship_index += len(rows)
            elif header != "#END ENGLISH SHIP NAMES":
                ship_original.append(f"Original ship {ship_index}, M")
                ship_russian.append(f"Корабль {ship_index}, M")
                ship_index += 1

        # Comment rows must remain identical because the source-structure checker
        # validates their order and content as well as section and record rows.
        pirate_original = ["; names in source order"]
        pirate_russian = ["; names in source order"]
        for index, header in enumerate(PIRATE_HEADERS):
            pirate_original.extend((header, f"Original pirate {index}"))
            pirate_russian.extend((header, f"Пират {index}"))

        originals = {
            "citynames_enu.txt": city_original,
            "location_names_enu.txt": "\n".join(location_original) + "\n",
            "shipnames_enu.txt": "\n".join(ship_original) + "\n",
            "piratenames_enu.txt": "\n".join(pirate_original) + "\n",
        }
        translations = {
            "citynames_enu.txt": city_russian,
            "location_names_enu.txt": "\n".join(location_russian) + "\n",
            "shipnames_enu.txt": "\n".join(ship_russian) + "\n",
            "piratenames_enu.txt": "\n".join(pirate_russian) + "\n",
        }
        for filename, original in originals.items():
            (gog / "lang0" / filename).write_text(original, encoding="utf-8", newline="")
            (one_c / filename).write_text(translations[filename], encoding="utf-8", newline="")
        return gog, one_c

    @staticmethod
    def utf8_outputs():
        return (
            "CityNames_UTF8_ENU.txt", "Location_Names_UTF8_ENU.txt",
            "ShipNames_UTF8_ENU.txt", "PirateNames_UTF8_ENU.txt",
        )

    @staticmethod
    def original_cp1251_outputs():
        return (
            "CityNames_ENU.txt", "Location_Names_ENU.txt",
            "ShipNames_ENU.txt", "PirateNames_ENU.txt",
        )

    def test_only_utf8_files_are_generated_and_original_cp1251_paths_are_untouched(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            gog, one_c = self.write_sources(root)
            output = root / "output"
            output.mkdir()
            previous = {}
            for name in self.original_cp1251_outputs():
                previous[name] = ("preserve:" + name).encode("ascii")
                (output / name).write_bytes(previous[name])

            written = build_name_lists(gog, one_c, output, 1251)
            self.assertEqual(tuple(path.name for path in written), self.utf8_outputs())
            for name, old_bytes in previous.items():
                self.assertEqual((output / name).read_bytes(), old_bytes)
            for name in self.utf8_outputs():
                data = (output / name).read_bytes()
                self.assertFalse(data.startswith(b"\xef\xbb\xbf"))
                data.decode("utf-8", errors="strict")

    def test_seven_reviewed_ship_gender_overrides_are_applied(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            gog, one_c = self.write_sources(root)
            output = root / "output"
            build_name_lists(gog, one_c, output)
            generated = (output / "ShipNames_UTF8_ENU.txt").read_text(encoding="utf-8")
            for row in (
                "Порядочность, F", "Сердце дуба, N", "Весталка, F",
                "Южное море, N", "Тревога, F", "Гадюка, F", "Победа, F",
            ):
                with self.subTest(row=row):
                    self.assertEqual(generated.count(row), 1)

    def test_utf16le_source_is_accepted_and_utf8_output_has_no_bom(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            gog, one_c = self.write_sources(root)
            source = one_c / "citynames_enu.txt"
            source.write_bytes("#CITY_NAMES\r\nЁж, M\r\nёлка, F\r\n".encode("utf-16"))
            (gog / "lang0" / "citynames_enu.txt").write_bytes(
                "#CITY_NAMES\r\nCity, M\r\nTree, F\r\n".encode("utf-16")
            )
            output = root / "output"
            build_name_lists(gog, one_c, output)
            raw = (output / "CityNames_UTF8_ENU.txt").read_bytes()
            self.assertFalse(raw.startswith(b"\xef\xbb\xbf"))
            self.assertEqual(raw.decode("utf-8"), "#CITY_NAMES\r\nЁж, M\r\nёлка, F\r\n")

    def test_codepage_1252_rejects_cyrillic_and_cp1251_em_dash_is_encoded_exactly(self):
        with self.assertRaisesRegex(ValueError, r"U\+0410.*CP1252"):
            encode_runtime_text("Антигуа", "citynames_enu.txt", 1252)
        encoded = encode_runtime_text("Sea — Wolf", "shipnames_enu.txt", 1251)
        self.assertEqual(encoded, "Sea — Wolf".encode("cp1251"))
        self.assertIn(b"\x97", encoded)
        self.assertNotEqual(encoded, b"Sea - Wolf")

    def test_markup_is_removed_and_controls_or_unrepresentable_scalars_are_rejected(self):
        source = "^U[Сент]-Киттс, M; ^U[Пор]-^U[де]-Пэ, M\r\n"
        cleaned = "Сент-Киттс, M; Пор-де-Пэ, M\r\n"
        self.assertEqual(clean_runtime_text(source), cleaned)
        self.assertEqual(encode_runtime_text(source, "citynames_enu.txt").decode("cp1251"), cleaned)
        for value in ("name\tmetadata", "name\x85text", "Pirate Ω"):
            with self.subTest(value=value):
                with self.assertRaises(ValueError):
                    encode_runtime_text(value, "sample.txt")

    def test_invalid_conversion_does_not_publish_any_output(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            gog, one_c = self.write_sources(root)
            pirate = one_c / "piratenames_enu.txt"
            pirate.write_text(
                pirate.read_text(encoding="utf-8").replace("Пират 0", "Пират 0 Ω"),
                encoding="utf-8",
            )
            output = root / "output"
            output.mkdir()
            with self.assertRaisesRegex(ValueError, r"U\+03A9"):
                build_name_lists(gog, one_c, output)
            self.assertEqual(list(output.iterdir()), [])

    def test_staging_write_error_leaves_existing_outputs_unchanged(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            gog, one_c = self.write_sources(root)
            output = root / "output"
            output.mkdir()
            previous = {}
            for name in self.utf8_outputs():
                previous[name] = ("old:" + name).encode("utf-8")
                (output / name).write_bytes(previous[name])

            original_write = Path.write_bytes
            calls = {"count": 0}

            def fail_second_staged_write(path: Path, data: bytes) -> int:
                if path.parent.name.startswith(".name-tables-"):
                    calls["count"] += 1
                    if calls["count"] == 2:
                        raise OSError("injected staging write failure")
                return original_write(path, data)

            with patch.object(Path, "write_bytes", fail_second_staged_write):
                with self.assertRaisesRegex(OSError, "injected staging write failure"):
                    build_name_lists(gog, one_c, output)
            for name, data in previous.items():
                self.assertEqual((output / name).read_bytes(), data)
            self.assertEqual(sorted(path.name for path in output.iterdir()), sorted(previous))

    def test_mid_publication_failure_restores_the_previous_set(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            gog, one_c = self.write_sources(root)
            output = root / "output"
            output.mkdir()
            previous, fallback_previous = {}, {}
            for name in self.utf8_outputs():
                previous[name] = ("previous:" + name).encode("utf-8")
                (output / name).write_bytes(previous[name])
            for name in self.original_cp1251_outputs():
                fallback_previous[name] = ("fallback:" + name).encode("ascii")
                (output / name).write_bytes(fallback_previous[name])

            original_replace = builder.os.replace
            injected = {"published": 0, "failed": False}

            def fail_second_publish_once(source: Path, destination: Path) -> None:
                if source.parent.name.startswith(".name-tables-") and destination.parent == output:
                    injected["published"] += 1
                    if injected["published"] == 2 and not injected["failed"]:
                        injected["failed"] = True
                        raise OSError("injected publication failure")
                original_replace(source, destination)

            with patch.object(builder.os, "replace", fail_second_publish_once):
                with self.assertRaisesRegex(OSError, "injected publication failure"):
                    build_name_lists(gog, one_c, output)
            for name, data in previous.items():
                self.assertEqual((output / name).read_bytes(), data)
            for name, data in fallback_previous.items():
                self.assertEqual((output / name).read_bytes(), data)

    def test_source_reader_rejects_utf16be_and_embedded_nul(self):
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "source.txt"
            path.write_bytes(b"\xfe\xff" + "text".encode("utf-16-be"))
            with self.assertRaisesRegex(ValueError, "UTF-16BE"):
                read_text(path)
            path.write_bytes(b"a\x00b")
            with self.assertRaisesRegex(ValueError, "embedded NUL"):
                read_text(path)


if __name__ == "__main__":
    unittest.main()
