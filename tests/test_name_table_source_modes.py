"""Guard the explicit Modern resource path and unchanged Matching route."""

from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
SOURCE = (ROOT / "src/game/NameTables.cpp").read_text(encoding="utf-8")
RESOURCE = (ROOT / "src/game/NameTablesResource.h").read_text(encoding="utf-8")


def extract_function(source: str, signature: str) -> str:
    start = source.index(signature)
    opening = source.index("{", start)
    depth = 0
    for index in range(opening, len(source)):
        if source[index] == "{":
            depth += 1
        elif source[index] == "}":
            depth -= 1
            if depth == 0:
                return source[start:index + 1]
    raise AssertionError(f"unterminated function: {signature}")


class NameTableSourceModeTests(unittest.TestCase):
    def test_modern_has_explicit_utf8_primary_and_original_cp1251_fallback(self):
        self.assertIn("ReadUtf8TextAsset(path, document, &failureStage)", SOURCE)
        self.assertIn("NameTableText::DecodeUtf8Lines", SOURCE)
        self.assertIn("NameTableText::DecodeCp1251Lines", SOURCE)
        self.assertIn("NameTableReader::Open(primaryPath, fallbackPath", SOURCE)
        for filename in (
            "CityNames_UTF8_ENU.txt", "Location_Names_UTF8_ENU.txt",
            "ShipNames_UTF8_ENU.txt", "PirateNames_UTF8_ENU.txt",
            "CityNames_ENU.txt", "Location_Names_ENU.txt",
            "ShipNames_ENU.txt", "PirateNames_ENU.txt",
        ):
            self.assertIn(filename, RESOURCE)
        self.assertNotIn("_CP1251_ENU", SOURCE + RESOURCE)

    def test_russian_utf8_import_is_compiled_only_for_modern(self):
        helper = SOURCE.index("static bool ReadUtf8NameTable(")
        guard = SOURCE.rfind("#ifdef PIRATES_MODERN", 0, helper)
        end = SOURCE.index("#endif", helper)
        self.assertGreaterEqual(guard, 0)
        self.assertGreater(end, helper)
        for loader in ("LoadCityNames", "LoadShipNames", "LoadLocationNames", "LoadPirateNames"):
            function = extract_function(SOURCE, f"bool {loader}()")
            self.assertIn("#ifdef PIRATES_MODERN", function)
            self.assertIn("g_textFormatter.m_language == LANGUAGE_RUSSIAN", function)

    def test_matching_name_path_builder_keeps_original_suffix(self):
        builder = extract_function(SOURCE, "static __forceinline void MakeNameFilePath(")
        self.assertIn('path = baseName + suffix + ".txt";', builder)
        self.assertNotIn("GetRussianNameTableResourcePath", builder)
        self.assertNotIn("_CP1251_ENU", builder)

    def test_matching_loaders_keep_textfilestream_and_the_107_open_guard(self):
        for name in ("LoadCityNames", "LoadShipNames", "LoadLocationNames", "LoadPirateNames"):
            with self.subTest(loader=name):
                function = extract_function(SOURCE, f"bool {name}()")
                self.assertIn("TextFileStream file;", function)
                self.assertIn("MakeNameFilePath", function)
                self.assertIn("OpenNameTextFile", function)
        cp1251 = extract_function(SOURCE, "static bool ReadCp1251NameTable(")
        self.assertIn("TextFileStream file;", cp1251)
        self.assertIn("ReadNameLine(file, line)", cp1251)
        self.assertIn("OutputDebugStringF", SOURCE)
        self.assertIn("Failed to open name table", SOURCE)


if __name__ == "__main__":
    unittest.main()
