"""Compile and exercise the production legacy bridge and complete table validator."""

from __future__ import annotations

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

VALIDATOR_DRIVER = r"""
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "game/NameTableText.h"
#include "game/NameTableStructure.h"

int main(int argc, char** argv) {
    if (argc < 4) return 1;
    std::ifstream file(argv[1], std::ios::binary);
    if (!file) return 2;
    const std::string bytes((std::istreambuf_iterator<char>(file)),
                            std::istreambuf_iterator<char>());

    std::vector<std::string> lines;
    const bool cp1251 = std::string(argv[2]) == "cp1251";
    const bool decoded = cp1251
        ? NameTableText::DecodeCp1251Lines(bytes, lines)
        : NameTableText::DecodeUtf8Lines(bytes, lines);
    if (!decoded) return 3;

    if (argc > 4 && std::string(argv[4]) == "extra") {
        lines.push_back("Injected, M");
    }
    NameTableStructure::ParsedTable parsed;
    std::string error;
    const NameTableStructure::Kind kind =
        static_cast<NameTableStructure::Kind>(std::atoi(argv[3]));
    return NameTableStructure::Parse(kind, lines, parsed, error) ? 0 : 4;
}
"""

CODEPAGE_1252_DRIVER = r"""
#include "game/NameTableText.h"
#include <string>

int main() {
    std::string output = "sentinel";
    if (NameTableText::Utf8ToLegacy("Antigua", output) == false) return 1;
    if (output != "Antigua") return 2;
    if (NameTableText::Utf8ToLegacy("Антигуа", output)) return 3;
    if (output != "Antigua") return 4;

    std::string fallback = "sentinel";
    if (NameTableText::Cp1251ToLegacy(std::string("\xC0", 1), fallback)) return 5;
    if (fallback != "sentinel") return 6;
    return 0;
}
"""


class NameTableStructureTests(unittest.TestCase):
    def compiler(self) -> str:
        compiler = next(
            (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
            None,
        )
        if compiler is None:
            self.skipTest("no C++ compiler available")
        return compiler

    def compile_validator(self, directory: Path) -> Path:
        compiler = self.compiler()
        source = directory / "validator.cpp"
        executable = directory / "validator"
        source.write_text(VALIDATOR_DRIVER, encoding="utf-8")
        command = [
            compiler,
            "-std=c++23",
            "-DPIRATES_LEGACY_CODEPAGE=1251",
            "-I", str(ROOT / "src"),
            str(source),
            str(ROOT / "src/core/Utf8.cpp"),
            "-o", str(executable),
        ]
        build = subprocess.run(command, capture_output=True, text=True, timeout=90)
        self.assertEqual(build.returncode, 0, build.stdout + build.stderr)
        return executable

    def test_all_four_utf8_and_original_cp1251_resources_pass_full_validation(self):
        tables = (
            ("CityNames", 0),
            ("Location_Names", 1),
            ("ShipNames", 2),
            ("PirateNames", 3),
        )
        with tempfile.TemporaryDirectory() as temporary:
            binary = self.compile_validator(Path(temporary))
            for stem, kind in tables:
                for suffix, encoding in (("_UTF8_ENU.txt", "utf8"), ("_ENU.txt", "cp1251")):
                    with self.subTest(table=stem, resource=suffix):
                        path = ROOT / "localization" / "ru" / f"{stem}{suffix}"
                        result = subprocess.run(
                            [str(binary), str(path), encoding, str(kind)],
                            capture_output=True, text=True, timeout=30,
                        )
                        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_structure_validator_rejects_extra_rows_and_wrong_header_order(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            binary = self.compile_validator(directory)
            city = ROOT / "localization/ru/CityNames_UTF8_ENU.txt"

            extra = subprocess.run(
                [str(binary), str(city), "utf8", "0", "extra"],
                capture_output=True, text=True, timeout=30,
            )
            self.assertEqual(extra.returncode, 4, extra.stdout + extra.stderr)

            wrong = directory / "wrong-header.txt"
            wrong.write_bytes(city.read_bytes().replace(b"#CITY_NAMES", b"#NOT_CITY_NAMES", 1))
            mismatch = subprocess.run(
                [str(binary), str(wrong), "utf8", "0"],
                capture_output=True, text=True, timeout=30,
            )
            self.assertEqual(mismatch.returncode, 4, mismatch.stdout + mismatch.stderr)

    def test_cp1252_never_accepts_cyrillic_utf8_or_cp1251_fallback_bytes(self):
        compiler = self.compiler()
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            source, executable = directory / "codepage.cpp", directory / "codepage"
            source.write_text(CODEPAGE_1252_DRIVER, encoding="utf-8")
            build = subprocess.run(
                [
                    compiler, "-std=c++23", "-DPIRATES_LEGACY_CODEPAGE=1252",
                    "-I", str(ROOT / "src"),
                    str(source), str(ROOT / "src/core/Utf8.cpp"),
                    "-o", str(executable),
                ],
                capture_output=True, text=True, timeout=90,
            )
            self.assertEqual(build.returncode, 0, build.stdout + build.stderr)
            result = subprocess.run([str(executable)], capture_output=True, text=True, timeout=30)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)


if __name__ == "__main__":
    unittest.main()
