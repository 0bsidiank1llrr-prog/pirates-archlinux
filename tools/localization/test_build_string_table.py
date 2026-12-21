import struct
import unittest

from build_string_table import build_table, source_hash


class StringTableBuilderTests(unittest.TestCase):
    def test_hash_matches_ascii_runtime_algorithm(self):
        self.assertEqual(source_hash("abc", "ascii"), 108966)

    def test_hash_uses_signed_cp1251_bytes(self):
        self.assertEqual(source_hash("А", "cp1251"), 0xFFFFFFC0)

    def test_builds_fixed_width_stbl_entries(self):
        translated = "Привет".encode("cp1251")
        result = build_table(
            [("Hello", "Привет")],
            language_id=25,
            source_encoding="ascii",
            translation_encoding="cp1251",
        )

        magic, version, language, wide, count, entry_size, index_size = struct.unpack_from(
            "<4s6I", result, 0
        )
        self.assertEqual(
            (magic, version, language, wide, count, entry_size, index_size),
            (b"STBL", 1, 25, 0, 1, len(translated), 8),
        )
        key, index = struct.unpack_from("<II", result, 28)
        self.assertEqual((key, index), (source_hash("Hello", "ascii"), 0))
        length = struct.unpack_from("<I", result, 36)[0]
        self.assertEqual(length, len(translated))
        self.assertEqual(result[40:40 + length], translated)
        self.assertEqual(len(result), 28 + 8 + 4 + len(translated))

    def test_empty_catalogue_produces_valid_empty_table(self):
        result = build_table([])
        self.assertEqual(struct.unpack_from("<4s6I", result), (b"STBL", 1, 25, 0, 0, 0, 0))
        self.assertEqual(len(result), 28)


if __name__ == "__main__":
    unittest.main()
