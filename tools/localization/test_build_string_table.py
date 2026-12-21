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

    def test_russian_main_menu_entries_keep_exact_source_and_cp1251_text(self):
        title_source = "Main Menu"
        title_translation = "Главное меню"
        menu_source = "\n Play Sid Meier's Pirates!\n Load A Game\n Change Your System Options\n Visit The Firaxis Website\n Visit The Hall Of Champions\n View Credits\n Quit\n"
        menu_translation = "\n Новая игра\n Загрузить игру\n Настройки\n Сайт Firaxis\n Зал славы\n Авторы игры\n Выход\n"
        result = build_table(
            [(title_source, title_translation), (menu_source, menu_translation)]
        )
        magic, version, language, wide, count, entry_size, index_size = struct.unpack_from(
            "<4s6I", result, 0
        )
        self.assertEqual((magic, version, language, wide, count, index_size),
                         (b"STBL", 1, 25, 0, 2, 16))
        entries = {
            struct.unpack_from("<II", result, 28 + i * 8)[0]:
            struct.unpack_from("<II", result, 28 + i * 8)[1]
            for i in range(count)
        }
        data_offset = 28 + index_size
        for source, translation in (
            (title_source, title_translation),
            (menu_source, menu_translation),
        ):
            index = entries[source_hash(source)]
            offset = data_offset + index * (entry_size + 4)
            length = struct.unpack_from("<I", result, offset)[0]
            self.assertEqual(result[offset + 4:offset + 4 + length],
                             translation.encode("cp1251"))

    def test_empty_catalogue_produces_valid_empty_table(self):
        result = build_table([])
        self.assertEqual(struct.unpack_from("<4s6I", result), (b"STBL", 1, 25, 0, 0, 0, 0))
        self.assertEqual(len(result), 28)


    def test_reads_quoted_multiline_catalogue_rows(self):
        import tempfile
        from pathlib import Path

        from build_string_table import read_catalog

        contents = (
            "source\ttranslation\n"
            '"first line\nsecond line"\t"первая строка\nвторая строка"\n'
        )
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "strings.tsv"
            path.write_text(contents, encoding="utf-8")
            self.assertEqual(
                read_catalog(path),
                [("first line\nsecond line", "первая строка\nвторая строка")],
            )


if __name__ == "__main__":
    unittest.main()
