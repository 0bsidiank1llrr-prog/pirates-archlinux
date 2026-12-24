"""Verify the explicit UTF-8 resources and pin the original CP1251 blobs."""

from __future__ import annotations

import hashlib
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
RU = ROOT / "localization" / "ru"

# Git blob IDs from the pre-migration upstream main. They pin the exact bytes,
# not merely the decoded text or a new file generated from the same translation.
ORIGINAL_CP1251_BLOBS = {
    "CityNames_ENU.txt": "95b9aa5cda09e93f4a5e0c12983b2bdf18c4ca90",
    "Location_Names_ENU.txt": "7e50a82d923425d2631795e6e8d930362ae79314",
    "PirateNames_ENU.txt": "f1c2aa9b71a377894b91bf58280374b037f8ba75",
    "ShipNames_ENU.txt": "5c9d512e42dc1d852aa19e4012e6c3586e83fb94",
}

EXPECTED = {
    "CityNames": (
        ["#CITY_NAMES"],
        [47],
    ),
    "Location_Names": (
        [
            "#SPANISH VILLAGE NAMES", "#ENGLISH VILLAGE NAMES", "#FRENCH VILLAGE NAMES",
            "#DUTCH VILLAGE NAMES", "#PIRATE HAVEN NAMES", "#INDIAN VILLAGE NAMES",
            "#MISSION NAMES", "#END INDIAN VILLAGE NAMES",
        ],
        [20, 20, 20, 20, 20, 20, 20, 0],
    ),
    "ShipNames": (
        [
            "#SPANISH MERCHANT SHIPS", "#SPANISH WARSHIPS", "#SPANISH PIRATES",
            "#ENGLISH MERCHANT SHIPS", "#ENGLISH WARSHIPS", "#ENGLISH PIRATES",
            "#FRENCH MERCHANT SHIPS", "#FRENCH WARSHIPS", "#FRENCH PIRATES",
            "#DUTCH MERCHANT SHIPS", "#DUTCH WARSHIPS", "#DUTCH PIRATES",
            "#PIRATE MERCHANT SHIPS", "#PIRATE WARSHIPS", "#PIRATE PIRATES",
            "#END ENGLISH SHIP NAMES",
        ],
        [40, 40, 40, 43, 43, 43, 40, 40, 40, 40, 40, 40, 43, 43, 43, 0],
    ),
    "PirateNames": (
        [
            "#TOP10", "#SPANISH_PIRATES", "#ENGLISH_PIRATES", "#FRENCH_PIRATES",
            "#DUTCH_PIRATES", "#EVILNAME", "#NPCNAME",
        ],
        [10, 16, 16, 16, 16, 3, 5],
    ),
}


def git_blob_sha(data: bytes) -> str:
    header = b"blob " + str(len(data)).encode("ascii") + b"\0"
    return hashlib.sha1(header + data).hexdigest()


def table_shape(text: str, has_metadata: bool) -> tuple[list[str], list[int], list[str]]:
    headers: list[str] = []
    counts: list[int] = []
    names: list[str] = []
    current = -1
    for line in text.splitlines():
        if line.startswith("#"):
            headers.append(line)
            counts.append(0)
            current += 1
        elif line.strip() and not line.startswith(";"):
            if current < 0:
                raise AssertionError(f"record before first section: {line!r}")
            counts[current] += 1
            names.append(line.rsplit(",", 1)[0].strip() if has_metadata else line)
    return headers, counts, names


class NameTableResourceTests(unittest.TestCase):
    def test_original_cp1251_files_keep_the_exact_pre_migration_git_blobs(self):
        for filename, expected_blob in ORIGINAL_CP1251_BLOBS.items():
            with self.subTest(path=filename):
                raw = (RU / filename).read_bytes()
                self.assertEqual(git_blob_sha(raw), expected_blob)
                self.assertFalse(raw.startswith(b"\xef\xbb\xbf"))
                self.assertNotIn(b"\0", raw)
                # The originals are CP1251 data and remain usable by Matching.
                raw.decode("cp1251", errors="strict")

    def test_utf8_tables_have_expected_names_sections_and_record_counts(self):
        for stem, (expected_headers, expected_counts) in EXPECTED.items():
            with self.subTest(table=stem):
                path = RU / f"{stem}_UTF8_ENU.txt"
                raw = path.read_bytes()
                self.assertFalse(raw.startswith(b"\xef\xbb\xbf"))
                self.assertNotIn(b"\0", raw)
                text = raw.decode("utf-8", errors="strict")
                headers, counts, _ = table_shape(
                    text, has_metadata=stem in {"CityNames", "Location_Names", "ShipNames"}
                )
                self.assertEqual(headers, expected_headers)
                self.assertEqual(counts, expected_counts)

    def test_utf8_and_fallback_names_keep_the_same_section_and_row_order(self):
        for stem in EXPECTED:
            with self.subTest(table=stem):
                utf8_text = (RU / f"{stem}_UTF8_ENU.txt").read_bytes().decode("utf-8")
                cp1251_text = (RU / f"{stem}_ENU.txt").read_bytes().decode("cp1251")
                metadata = stem in {"CityNames", "Location_Names", "ShipNames"}
                self.assertEqual(
                    table_shape(utf8_text, metadata),
                    table_shape(cp1251_text, metadata),
                )

    def test_no_renamed_cp1251_companions_are_shipped(self):
        for stem in EXPECTED:
            with self.subTest(table=stem):
                self.assertFalse((RU / f"{stem}_CP1251_ENU.txt").exists())
                self.assertTrue((RU / f"{stem}_UTF8_ENU.txt").is_file())
                self.assertTrue((RU / f"{stem}_ENU.txt").is_file())


if __name__ == "__main__":
    unittest.main()
