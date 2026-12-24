"""Guard the compile-time split between Modern and Matching name loaders."""

from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
SOURCE = (ROOT / "src/game/NameTables.cpp").read_text(encoding="utf-8")


def function_source(name: str) -> str:
    start = SOURCE.index(f"void {name}()")
    end = SOURCE.find("\\nvoid ", start + 1)
    return SOURCE[start:] if end < 0 else SOURCE[start:end]


class NameTableSourceModeTests(unittest.TestCase):
    def test_modern_reader_is_in_a_modern_only_block(self):
        start = SOURCE.index('#ifdef PIRATES_MODERN\\n\\nclass NameTableReader')
        end = SOURCE.index("\\n#endif", start)
        block = SOURCE[start:end]
        self.assertIn("ReadUtf8TextAsset", block)
        self.assertIn("GetRussianNameTableCp1251FallbackResourcePath", block)
        self.assertNotIn("#else", block)

        include_start = SOURCE.index('#ifdef PIRATES_MODERN\\n#include "core/Utf8TextFile.h"')
        include_end = SOURCE.index("#endif", include_start)
        includes = SOURCE[include_start:include_end]
        self.assertIn("NameTablesResource.h", includes)

    def test_each_matching_loader_keeps_its_textfilestream_implementation(self):
        for name in ("LoadCityNames", "LoadShipNames", "LoadLocationNames", "LoadPirateNames"):
            with self.subTest(loader=name):
                source = function_source(name)
                matching_marker = source.index("#else\\n\\n    TextFileStream file;")
                matching_end = source.rindex("#endif")
                modern_body = source[:matching_marker]
                matching_body = source[matching_marker:matching_end]
                self.assertIn("NameTableReader file;", modern_body)
                self.assertNotIn("NameTableReader", matching_body)
                self.assertIn("TextFileStream file;", matching_body)
                self.assertIn("MakeNameFilePath(line,", matching_body)
                self.assertIn("file.OpenText(line.m_chars, FM_Read, FF_None, 0);", matching_body)

    def test_matching_resource_change_is_confined_to_the_path_suffix(self):
        self.assertIn('suffix = "_CP1251_ENU";', SOURCE)
        self.assertIn("ReadNameLine(file, line);", SOURCE)


if __name__ == "__main__":
    unittest.main()
