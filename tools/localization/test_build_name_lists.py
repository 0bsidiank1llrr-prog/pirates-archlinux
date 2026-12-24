import tempfile
import unittest
from pathlib import Path

from build_name_lists import build_name_lists, clean_runtime_text, encode_runtime_text, read_text


class NameListBuilderTests(unittest.TestCase):
    def write_sources(self, root: Path, translated: dict[str, str] | None = None) -> tuple[Path, Path]:
        gog = root / "gog"
        one_c = root / "one-c"
        (gog / "lang0").mkdir(parents=True)
        one_c.mkdir(parents=True)

        originals = {
            "citynames_enu.txt": "#CITY_NAMES\nAntigua, M\nBarbados, M\n",
            "location_names_enu.txt": "#SPANISH VILLAGE NAMES\nHavana, M\nAlbuquerque-Nuevo, M\n",
            "shipnames_enu.txt": "#FRENCH MERCHANT SHIPS\nIntegrity, M\nOak Heart, M\n#DUTCH MERCHANT SHIPS\nSouth Sea, M\n#DUTCH WARSHIPS\nAlarm, M\n#FRENCH WARSHIPS\nVestal, M\n#DUTCH PIRATES\nViper, M\n#PIRATE MERCHANT SHIPS\nVictory, M\n",
            "piratenames_enu.txt": "; Names stay in this order\n#TOP10\nHenry Morgan\nCaptain Kidd\n",
        }
        for name, original in originals.items():
            (gog / "lang0" / name).write_text(original, encoding="utf-8-sig", newline="")
            value = (translated or {}).get(name)
            if value is None:
                if name == "shipnames_enu.txt":
                    value = (
                        "#FRENCH MERCHANT SHIPS\\nПорядочность, M\\nСердце дуба, M\\n"
                        "#DUTCH MERCHANT SHIPS\\nЮжное море, M\\n"
                        "#DUTCH WARSHIPS\\nТревога, M\\n"
                        "#FRENCH WARSHIPS\\nВесталка, M\\n"
                        "#DUTCH PIRATES\\nГадюка, M\\n"
                        "#PIRATE MERCHANT SHIPS\\nПобеда, M\\n"
                    )
                else:
                    value = (
                        original.replace("Antigua", "Антигуа")
                        .replace("Barbados", "Барбадос")
                        .replace("Havana", "Гавана")
                        .replace("Albuquerque-Nuevo", "Альбукерке-Нуэво")
                        .replace("Nina", "Нинья")
                        .replace("Antonio", "Антонио")
                        .replace("Henry Morgan", "Генри Морган")
                        .replace("Captain Kidd", "Кэп Инкогнито")
                    )
            (one_c / name).write_text(value, encoding="utf-8-sig", newline="")
        return gog, one_c

    def test_builds_four_utf8_and_four_cp1251_files(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            gog, one_c = self.write_sources(root)
            output = root / "output"
            written = build_name_lists(gog, one_c, output)
            self.assertEqual(len(written), 8)
            self.assertEqual(
                [path.name for path in written],
                [
                    "CityNames_ENU.txt", "CityNames_CP1251_ENU.txt",
                    "Location_Names_ENU.txt", "Location_Names_CP1251_ENU.txt",
                    "ShipNames_ENU.txt", "ShipNames_CP1251_ENU.txt",
                    "PirateNames_ENU.txt", "PirateNames_CP1251_ENU.txt",
                ],
            )
            utf8 = (output / "CityNames_ENU.txt").read_bytes()
            cp1251 = (output / "CityNames_CP1251_ENU.txt").read_bytes()
            self.assertFalse(utf8.startswith(b"\xef\xbb\xbf"))
            self.assertFalse(cp1251.startswith(b"\xef\xbb\xbf"))
            self.assertIn("Антигуа".encode("utf-8"), utf8)
            self.assertIn("Антигуа".encode("cp1251"), cp1251)
            self.assertEqual(utf8.decode("utf-8"), cp1251.decode("cp1251"))

    def test_reads_archive_utf16le_bom_and_writes_bomless_utf8(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            gog, one_c = self.write_sources(root)
            source = one_c / "citynames_enu.txt"
            source.write_bytes("#CITY_NAMES\r\nЁж, M\r\nёлка, F\r\n".encode("utf-16"))
            (gog / "lang0" / "citynames_enu.txt").write_bytes(
                "#CITY_NAMES\r\nCity, M\r\nTree, F\r\n".encode("utf-16")
            )
            output = root / "output"
            build_name_lists(gog, one_c, output)
            utf8 = (output / "CityNames_ENU.txt").read_bytes()
            cp1251 = (output / "CityNames_CP1251_ENU.txt").read_bytes()
            self.assertFalse(utf8.startswith(b"\xef\xbb\xbf"))
            self.assertEqual(utf8.decode("utf-8"), "#CITY_NAMES\r\nЁж, M\r\nёлка, F\r\n")
            self.assertEqual(cp1251.decode("cp1251"), utf8.decode("utf-8"))

    def test_generated_name_lists_preserve_yo_letters_in_both_encodings(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            gog, one_c = self.write_sources(root, {"citynames_enu.txt": "#CITY_NAMES\nЁж, M\nёлка, F\n"})
            output = root / "output"
            build_name_lists(gog, one_c, output)
            self.assertIn("Ёж".encode("utf-8"), (output / "CityNames_ENU.txt").read_bytes())
            self.assertIn("Ёж".encode("cp1251"), (output / "CityNames_CP1251_ENU.txt").read_bytes())

    def test_allows_russian_grammatical_gender_to_differ_from_english(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            gog, one_c = self.write_sources(root)
            (one_c / "citynames_enu.txt").write_text(
                "#CITY_NAMES\nАнтигуа, F\nБарбадос, M\n", encoding="utf-8", newline=""
            )
            written = build_name_lists(gog, one_c, root / "output")
            self.assertEqual(len(written), 8)
            self.assertIn("Антигуа, F".encode("cp1251"),
                          (root / "output" / "CityNames_CP1251_ENU.txt").read_bytes())


    def test_ship_metadata_overrides_preserve_russian_grammatical_gender_in_both_outputs(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            gog, one_c = self.write_sources(root)
            output = root / "output"
            build_name_lists(gog, one_c, output)
            utf8 = (output / "ShipNames_ENU.txt").read_text(encoding="utf-8")
            cp1251 = (output / "ShipNames_CP1251_ENU.txt").read_bytes().decode("cp1251")
            expected = (
                "Порядочность, F", "Сердце дуба, N", "Весталка, F",
                "Южное море, N", "Тревога, F", "Гадюка, F", "Победа, F",
            )
            for row in expected:
                with self.subTest(row=row):
                    self.assertEqual(utf8.count(row), 1)
                    self.assertEqual(cp1251.count(row), 1)


    def test_rejects_a_different_section_layout(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            gog, one_c = self.write_sources(root)
            (one_c / "shipnames_enu.txt").write_text(
                "#FRENCH MERCHANT SHIPS\nНинья, F\n", encoding="utf-8", newline=""
            )
            with self.assertRaisesRegex(ValueError, "structure"):
                build_name_lists(gog, one_c, root / "output")

    def test_rejects_an_invalid_gender_marker(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            gog, one_c = self.write_sources(root)
            (one_c / "citynames_enu.txt").write_text(
                "#CITY_NAMES\nАнтигуа, X\nБарбадос, M\n", encoding="utf-8", newline=""
            )
            with self.assertRaisesRegex(ValueError, "M/F/N"):
                build_name_lists(gog, one_c, root / "output")

    def test_strips_1c_uppercase_markup_from_both_runtime_files(self):
        source = "^U[Сент]-Киттс, M; ^U[Пор]-^U[де]-Пэ, M\r\n"
        self.assertEqual(clean_runtime_text(source), "Сент-Киттс, M; Пор-де-Пэ, M\r\n")
        self.assertEqual(encode_runtime_text(source, "citynames_enu.txt").decode("cp1251"),
                         "Сент-Киттс, M; Пор-де-Пэ, M\r\n")

    def test_rejects_characters_outside_cp1251_instead_of_replacing_them(self):
        with self.assertRaisesRegex(ValueError, r"U\+03A9"):
            encode_runtime_text("Pirate Ω", "sample.txt")

    def test_rejects_cp1251_typographic_dash_fallback_as_lossy(self):
        with self.assertRaisesRegex(ValueError, r"U\+2014.*losslessly"):
            encode_runtime_text("Sea — Wolf", "sample.txt")

    def test_rejects_controls_that_the_runtime_reader_will_not_accept(self):
        for value in ("name\tmetadata", "name\x85text"):
            with self.subTest(value=value):
                with self.assertRaisesRegex(ValueError, "control character"):
                    encode_runtime_text(value, "sample.txt")

    def test_cp1251_failure_does_not_leave_partially_generated_resources(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            gog, one_c = self.write_sources(root)
            pirate_file = one_c / "piratenames_enu.txt"
            pirate_file.write_text(
                pirate_file.read_text(encoding="utf-8").replace("Кэп Инкогнито", "Кэп Инкогнито Ω"),
                encoding="utf-8", newline=""
            )
            output = root / "output"
            with self.assertRaisesRegex(ValueError, r"U\+03A9"):
                build_name_lists(gog, one_c, output)
            self.assertFalse(output.exists())

    def test_rejects_utf16be_and_embedded_nul(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "source.txt"
            path.write_bytes(b"\xfe\xff" + "text".encode("utf-16-be"))
            with self.assertRaisesRegex(ValueError, "UTF-16BE"):
                read_text(path)
            path.write_bytes(b"a\x00b")
            with self.assertRaisesRegex(ValueError, "embedded NUL"):
                read_text(path)


if __name__ == "__main__":
    unittest.main()
