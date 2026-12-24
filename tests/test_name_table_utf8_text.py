"""Compile and exercise exact conversion to the configured legacy code page."""

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

PRIMARY_DRIVER = r"""
#include "game/NameTableText.h"

#include <string>
#include <vector>

int main() {
    std::string legacy = "sentinel";
#if PIRATES_LEGACY_CODEPAGE == 1251
    if (!NameTableText::Utf8ToLegacy("Ёжик, M", legacy)) return 1;
    if (legacy != std::string("\xA8\xE6\xE8\xEA, M", 7)) return 2;
    if (!NameTableText::Utf8ToLegacy("Sea — Wolf", legacy)) return 3;
    if (legacy != std::string("Sea \x97 Wolf", 10)) return 4;
#else
    if (NameTableText::Utf8ToLegacy("Ёжик, M", legacy)) return 1;
    if (legacy != "sentinel") return 2;
    if (!NameTableText::Utf8ToLegacy("Antigua, M", legacy)) return 3;
    if (legacy != "Antigua, M") return 4;
#endif

    std::string unchanged = "sentinel";
    if (NameTableText::Utf8ToLegacy(std::string("bad\xC0\xAF", 5), unchanged)) return 5;
    if (unchanged != "sentinel") return 6;
    if (NameTableText::Utf8ToLegacy(std::string("bad\0text", 8), unchanged)) return 7;
    if (unchanged != "sentinel") return 8;
    if (NameTableText::Utf8ToLegacy("\xEF\xBB\xBFname", unchanged)) return 9;
    if (unchanged != "sentinel") return 10;

    std::vector<std::string> lines = {"sentinel"};
#if PIRATES_LEGACY_CODEPAGE == 1251
    const std::string document = "#CITY_NAMES\r\nЁж, M\r\n\r\nёлка, F\n";
    if (!NameTableText::DecodeUtf8Lines(document, lines)) return 11;
    if (lines.size() != 4 || lines[0] != "#CITY_NAMES" ||
        lines[1] != std::string("\xA8\xE6, M", 5) ||
        !lines[2].empty() ||
        lines[3] != std::string("\xB8\xEB\xEA\xE0, F", 7)) return 12;
#else
    if (!NameTableText::DecodeUtf8Lines("ASCII\r\n", lines)) return 11;
    if (lines.size() != 1 || lines[0] != "ASCII") return 12;
#endif
    std::vector<std::string> preserved = {"sentinel"};
    if (NameTableText::DecodeUtf8Lines("valid\nΩ", preserved)) return 13;
    if (preserved.size() != 1 || preserved[0] != "sentinel") return 14;
    if (NameTableText::DecodeUtf8Lines("\xEF\xBB\xBFname\n", preserved)) return 15;
    if (preserved.size() != 1 || preserved[0] != "sentinel") return 16;
    return 0;
}
"""

FALLBACK_DRIVER = r"""
#include "game/NameTableText.h"
#include <string>

int main() {
    std::string output = "sentinel";
    if (!NameTableText::Cp1251ToLegacy("Latin", output) || output != "Latin") return 1;
#if PIRATES_LEGACY_CODEPAGE == 1251
    if (!NameTableText::Cp1251ToLegacy(std::string("\xC0", 1), output)) return 2;
    if (output != std::string("\xC0", 1)) return 3;
#else
    if (NameTableText::Cp1251ToLegacy(std::string("\xC0", 1), output)) return 2;
    if (output != "Latin") return 3;
#endif
    return 0;
}
"""


class NameTableUtf8TextTests(unittest.TestCase):
    def compiler(self):
        compiler = next(
            (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
            None,
        )
        if compiler is None:
            self.skipTest("no C++ compiler available")
        return compiler

    def compile_and_run(self, source_text: str, codepage: int) -> None:
        compiler = self.compiler()
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            source, executable = directory / "driver.cpp", directory / "driver"
            source.write_text(source_text, encoding="utf-8")
            build = subprocess.run(
                [
                    compiler, "-std=c++23", f"-DPIRATES_LEGACY_CODEPAGE={codepage}",
                    "-I", str(ROOT / "src"), str(source),
                    str(ROOT / "src/core/Utf8.cpp"), "-o", str(executable),
                ],
                capture_output=True, text=True, timeout=90,
            )
            self.assertEqual(build.returncode, 0, build.stdout + build.stderr)
            result = subprocess.run([str(executable)], capture_output=True, text=True, timeout=30)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_primary_utf8_bridge_is_strict_and_transactional_for_both_codepages(self):
        for codepage in (1251, 1252):
            with self.subTest(codepage=codepage):
                self.compile_and_run(PRIMARY_DRIVER, codepage)

    def test_cp1251_fallback_decodes_before_converting_to_the_selected_page(self):
        for codepage in (1251, 1252):
            with self.subTest(codepage=codepage):
                self.compile_and_run(FALLBACK_DRIVER, codepage)


if __name__ == "__main__":
    unittest.main()
