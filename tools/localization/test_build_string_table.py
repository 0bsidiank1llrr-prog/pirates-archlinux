import struct
import unittest

from build_string_table import build_table, read_base_table, source_hash


def make_sparse_base_table():
    translated = "Привет".encode("cp1251")
    entry_size = len(translated)
    index = (
        struct.pack("<II", source_hash("Hello"), 0)
        + struct.pack("<II", source_hash("Untranslated"), 1)
    )
    data = struct.pack("<I", len(translated)) + translated
    header = struct.pack("<4s6I", b"STBL", 1, 7, 0, 2, entry_size, len(index))
    return header + index + data


def lookup(table, source, source_encoding="cp1252"):
    magic, version, language, wide, count, entry_size, index_size = struct.unpack_from(
        "<4s6I", table, 0
    )
    hashes = {
        struct.unpack_from("<II", table, 28 + i * 8)[0]:
        struct.unpack_from("<II", table, 28 + i * 8)[1]
        for i in range(count)
    }
    index = hashes[source_hash(source, source_encoding)]
    offset = 28 + index_size + index * (entry_size + 4)
    length, = struct.unpack_from("<I", table, offset)
    return table[offset + 4:offset + 4 + length]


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
        self.assertEqual(lookup(result, title_source), title_translation.encode("cp1251"))
        self.assertEqual(lookup(result, menu_source), menu_translation.encode("cp1251"))

    def test_build_table_supports_cp1251_sources_with_russian_token_values(self):
        source = (
            "The английский Торговый пост of @CITYNAME__MALE0 "
            "(pop. @__NUM0) is brimming with wealth. "
        )
        translation = (
            "@CITYNAME__MALE0 — торговый пост в землях Англии "
            "(население: @__NUM0). Здесь царит изобилие. "
        )

        result = build_table([(source, translation, "cp1251")])

        self.assertEqual(
            lookup(result, source, "cp1251"),
            translation.encode("cp1251"),
        )

    def test_reads_optional_source_encoding_from_catalogue(self):
        import tempfile
        from pathlib import Path

        from build_string_table import read_catalog

        contents = (
            "source\ttranslation\tsource_encoding\n"
            "The английский пост\tРусский пост\tcp1251\n"
        )
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "strings.tsv"
            path.write_text(contents, encoding="utf-8")
            self.assertEqual(
                read_catalog(path),
                [("The английский пост", "Русский пост", "cp1251")],
            )

    def test_fixed_width_entries_use_nul_padding(self):
        result = build_table(
            [("A", "Длинный перевод"), ("B", "Короткий")],
            source_encoding="ascii",
        )
        magic, version, language, wide, count, entry_size, index_size = struct.unpack_from(
            "<4s6I", result, 0
        )
        self.assertEqual(count, 2)
        self.assertEqual(entry_size, len("Длинный перевод".encode("cp1251")))
        self.assertEqual(index_size, 16)

        offset = 28 + index_size
        first_length, = struct.unpack_from("<I", result, offset)
        second_offset = offset + entry_size + 4
        second_length, = struct.unpack_from("<I", result, second_offset)
        second_padding = result[second_offset + 4 + second_length:second_offset + 4 + entry_size]
        self.assertEqual(first_length, entry_size)
        self.assertEqual(second_length, len("Короткий".encode("cp1251")))
        self.assertEqual(second_padding, b"\0" * (entry_size - second_length))

    def test_rejects_embedded_nul_bytes(self):
        with self.assertRaisesRegex(ValueError, "NUL"):
            build_table([("Hello", "Привет\0")])

    def test_imports_nonempty_rows_from_sparse_1c_table(self):
        base = make_sparse_base_table()
        self.assertEqual(
            read_base_table(base),
            {source_hash("Hello"): "Привет".encode("cp1251")},
        )

        result = build_table([("Custom", "Свой перевод")], base_table=base)
        magic, version, language, wide, count, entry_size, index_size = struct.unpack_from(
            "<4s6I", result, 0
        )
        self.assertEqual((magic, version, language, wide, count, index_size),
                         (b"STBL", 1, 25, 0, 2, 16))
        self.assertEqual(lookup(result, "Hello"), "Привет".encode("cp1251"))
        self.assertEqual(lookup(result, "Custom"), "Свой перевод".encode("cp1251"))

    def test_curated_translation_overrides_imported_row(self):
        base = make_sparse_base_table()
        result = build_table([("Hello", "Здравствуйте")], base_table=base)
        self.assertEqual(lookup(result, "Hello"), "Здравствуйте".encode("cp1251"))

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
