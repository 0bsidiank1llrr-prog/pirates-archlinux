"""Pin the shipped Russian name-table resources and their encoding pairs."""

from __future__ import annotations

from pathlib import Path
import hashlib
import unittest

ROOT = Path(__file__).resolve().parents[1]
RU = ROOT / "localization" / "ru"

EXPECTED = {
    "CityNames": {
        "utf8": "CityNames_ENU.txt",
        "cp1251": "CityNames_CP1251_ENU.txt",
        "lines": 48,
        "data": 47,
        "headers": ["#CITY_NAMES"],
        "comments": [],
        "gendered": True,
        "utf8_sha256": "18d2b99b949fabafa1643d59e96420bbc37f7541da3da8bd057720aa439287bb",
        "cp1251_sha256": "6947760db9e30e65a25fc93bec0cde9190beb8ea4c15371914f4232e0427f9b9",
    },
    "Location_Names": {
        "utf8": "Location_Names_ENU.txt",
        "cp1251": "Location_Names_CP1251_ENU.txt",
        "lines": 148,
        "data": 140,
        "headers": [
            "#SPANISH VILLAGE NAMES",
            "#ENGLISH VILLAGE NAMES",
            "#FRENCH VILLAGE NAMES",
            "#DUTCH VILLAGE NAMES",
            "#PIRATE HAVEN NAMES",
            "#INDIAN VILLAGE NAMES",
            "#MISSION NAMES",
            "#END INDIAN VILLAGE NAMES",
        ],
        "comments": [],
        "gendered": True,
        "utf8_sha256": "596f0b667a76901cd1bc0548c01dd23f46180bdc1bdcd336c84a900d774ef703",
        "cp1251_sha256": "af1bff82562e1f1415e3e8590843e565561e9f076ea8fc7c1be2bd7066584410",
    },
    "ShipNames": {
        "utf8": "ShipNames_ENU.txt",
        "cp1251": "ShipNames_CP1251_ENU.txt",
        "lines": 634,
        "data": 618,
        "headers": [
            "#SPANISH MERCHANT SHIPS", "#SPANISH WARSHIPS", "#SPANISH PIRATES",
            "#ENGLISH MERCHANT SHIPS", "#ENGLISH WARSHIPS", "#ENGLISH PIRATES",
            "#FRENCH MERCHANT SHIPS", "#FRENCH WARSHIPS", "#FRENCH PIRATES",
            "#DUTCH MERCHANT SHIPS", "#DUTCH WARSHIPS", "#DUTCH PIRATES",
            "#PIRATE MERCHANT SHIPS", "#PIRATE WARSHIPS", "#PIRATE PIRATES",
            "#END ENGLISH SHIP NAMES",
        ],
        "comments": [],
        "gendered": True,
        "utf8_sha256": "33d5073256260b045a90421164fcb8618ff6ad4ce6fd841d95329e7bcea0ee34",
        "cp1251_sha256": "0d59ed472c58b99bcf8a5b6886247550badc801add3d19e28df9cfe3bba26c88",
    },
    "PirateNames": {
        "utf8": "PirateNames_ENU.txt",
        "cp1251": "PirateNames_CP1251_ENU.txt",
        "lines": 91,
        "data": 82,
        "headers": [
            "#TOP10", "#SPANISH_PIRATES", "#ENGLISH_PIRATES", "#FRENCH_PIRATES",
            "#DUTCH_PIRATES", "#EVILNAME", "#NPCNAME",
        ],
        "comments": [
            ";Names must remain in this order",
            "; NOTE: All names are masculine singular",
        ],
        "gendered": False,
        "utf8_sha256": "0081199ce6709b16bc9e6be21a1e566034aa0180c5def7cd3dc8c48dc988055e",
        "cp1251_sha256": "f7d4bd50181b6aea39ce065e72261f748727fec69ec9117eb151f549edc36af7",
    },
}


class NameTableResourceTests(unittest.TestCase):
    def test_utf8_and_matching_resources_are_exact_decoding_pairs(self) -> None:
        for resource, spec in EXPECTED.items():
            with self.subTest(resource=resource):
                utf8_raw = (RU / spec["utf8"]).read_bytes()
                cp_raw = (RU / spec["cp1251"]).read_bytes()
                self.assertFalse(utf8_raw.startswith(b"\xef\xbb\xbf"))
                self.assertFalse(cp_raw.startswith(b"\xef\xbb\xbf"))
                self.assertEqual(hashlib.sha256(utf8_raw).hexdigest(), spec["utf8_sha256"])
                self.assertEqual(hashlib.sha256(cp_raw).hexdigest(), spec["cp1251_sha256"])
                self.assertNotIn(b"\x00", utf8_raw)
                self.assertNotIn(b"\x00", cp_raw)
                text = utf8_raw.decode("utf-8", errors="strict")
                legacy_text = cp_raw.decode("cp1251", errors="strict")
                self.assertEqual(text, legacy_text)
                self.assertEqual(text.encode("utf-8"), utf8_raw)
                self.assertEqual(legacy_text.encode("cp1251"), cp_raw)

    def test_source_layout_comments_metadata_and_crlf_are_preserved(self) -> None:
        for resource, spec in EXPECTED.items():
            with self.subTest(resource=resource):
                raw = (RU / spec["utf8"]).read_bytes()
                text = raw.decode("utf-8", errors="strict")
                lines = text.splitlines()
                self.assertEqual(len(lines), spec["lines"])
                self.assertEqual(text.count("\r\n"), spec["lines"])
                self.assertEqual(text.count("\n"), spec["lines"])
                self.assertEqual(text.count("\r"), spec["lines"])
                self.assertTrue(text.endswith("\r\n"))
                self.assertEqual(sum(not line for line in lines), 0)
                self.assertEqual([line for line in lines if line.startswith("#")], spec["headers"])
                self.assertEqual([line for line in lines if line.startswith(";")], spec["comments"])
                data = [line for line in lines if line and not line.startswith(("#", ";"))]
                self.assertEqual(len(data), spec["data"])
                if spec["gendered"]:
                    for line in data:
                        name, separator, gender = line.rpartition(",")
                        self.assertTrue(separator)
                        self.assertTrue(name)
                        self.assertIn(gender.strip(), {"M", "F", "N"})

    def test_one_c_case_markup_is_absent_from_runtime_resources(self) -> None:
        for spec in EXPECTED.values():
            text = (RU / spec["utf8"]).read_text(encoding="utf-8")
            self.assertNotIn("^U[", text)


if __name__ == "__main__":
    unittest.main()
