"""Compile and exercise the production UTF-8-to-legacy projection used by NameTables."""

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

DRIVER = r"""
#include "game/NameTableText.h"
#include <string>
#include <vector>

static bool Equal(const std::string& left, const std::string& right) {
    return left.size() == right.size() && left == right;
}

int main() {
    std::string cp1251 = "sentinel";
    if (!NameTableText::Utf8ToLegacyCp1251("Ёжик, M", cp1251)) return 1;
    if (!Equal(cp1251, std::string("\xA8\xE6\xE8\xEA, M", 7))) return 2;

    std::vector<std::string> lines = {"sentinel"};
    const std::string document = "#CITY_NAMES\r\nЁж, M\r\n\r\nёлка, F\n";
    if (!NameTableText::DecodeUtf8Lines(document, lines)) return 3;
    if (lines.size() != 4) return 4;
    if (lines[0] != "#CITY_NAMES" || lines[1] != std::string("\xA8\xE6, M", 5) ||
        !lines[2].empty() || lines[3] != std::string("\xB8\xEB\xEA\xE0, F", 7)) return 5;

    std::string unchanged = "sentinel";
    if (NameTableText::Utf8ToLegacyCp1251("Pirate 🏴‍☠️", unchanged)) return 6;
    if (unchanged != "sentinel") return 7;
    if (NameTableText::Utf8ToLegacyCp1251("dash —", unchanged)) return 8;
    if (unchanged != "sentinel") return 9;
    if (NameTableText::Utf8ToLegacyCp1251(std::string("bad\xC0\xAF", 5), unchanged)) return 10;
    if (unchanged != "sentinel") return 11;
    if (NameTableText::Utf8ToLegacyCp1251(std::string("bad\0text", 8), unchanged)) return 12;
    if (unchanged != "sentinel") return 13;
    if (NameTableText::Utf8ToLegacyCp1251("\xEF\xBB\xBFname", unchanged)) return 14;
    if (unchanged != "sentinel") return 15;

    std::vector<std::string> preserved = {"sentinel"};
    if (NameTableText::DecodeUtf8Lines("valid\nΩ", preserved)) return 16;
    if (preserved.size() != 1 || preserved[0] != "sentinel") return 17;
    if (NameTableText::DecodeUtf8Lines("\xEF\xBB\xBFname\n", preserved)) return 18;
    if (preserved.size() != 1 || preserved[0] != "sentinel") return 19;
    return 0;
}
"""

RESOURCE_DRIVER = r"""
#include "game/NameTableText.h"
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

static std::string Read(const char* path) {
    std::ifstream input(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>());
}

int main(int argc, char** argv) {
    if (argc != 9) return 1;
    for (int pair = 0; pair < 4; ++pair) {
        const std::string utf8 = Read(argv[1 + pair * 2]);
        const std::string cp1251 = Read(argv[2 + pair * 2]);
        if (utf8.size() >= 3 && utf8.compare(0, 3, "\xEF\xBB\xBF", 3) == 0) return 2;
        if (utf8.find('\0') != std::string::npos || cp1251.find('\0') != std::string::npos) return 3;
        std::vector<std::string> lines;
        if (!NameTableText::DecodeUtf8Lines(utf8, lines)) return 4;
        std::string projected;
        for (const std::string& line : lines) {
            projected += line;
            projected += "\r\n";
        }
        if (projected != cp1251) return 5;
    }
    return 0;
}
"""


class NameTableUtf8TextTests(unittest.TestCase):
    def test_production_projection_preserves_cp1251_round_trip_and_rejects_loss(self):
        compiler = next(
            (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
            None,
        )
        if compiler is None:
            self.skipTest("no C++ compiler available")

        with tempfile.TemporaryDirectory() as temporary:
            source = Path(temporary) / "driver.cpp"
            executable = Path(temporary) / "name-table-text"
            source.write_text(DRIVER, encoding="utf-8")
            build = subprocess.run(
                [compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
                 "-I", str(ROOT / "src"), str(source), str(ROOT / "src/core/Utf8.cpp"),
                 "-o", str(executable)],
                capture_output=True, text=True, timeout=60,
            )
            self.assertEqual(build.returncode, 0, build.stdout + build.stderr)
            result = subprocess.run([str(executable)], capture_output=True, text=True, timeout=30)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_all_four_real_tables_project_to_the_exact_matching_companions(self):
        compiler = next(
            (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
            None,
        )
        if compiler is None:
            self.skipTest("no C++ compiler available")

        names = (
            ("CityNames_ENU.txt", "CityNames_CP1251_ENU.txt"),
            ("Location_Names_ENU.txt", "Location_Names_CP1251_ENU.txt"),
            ("ShipNames_ENU.txt", "ShipNames_CP1251_ENU.txt"),
            ("PirateNames_ENU.txt", "PirateNames_CP1251_ENU.txt"),
        )
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            source = directory / "driver.cpp"
            executable = directory / "name-table-resource-pairs"
            source.write_text(RESOURCE_DRIVER, encoding="utf-8")
            build = subprocess.run(
                [compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
                 "-I", str(ROOT / "src"), str(source), str(ROOT / "src/core/Utf8.cpp"),
                 "-o", str(executable)],
                capture_output=True, text=True, timeout=60,
            )
            self.assertEqual(build.returncode, 0, build.stdout + build.stderr)
            paths = []
            for utf8_name, cp1251_name in names:
                paths.extend((str(ROOT / "localization/ru" / utf8_name),
                              str(ROOT / "localization/ru" / cp1251_name)))
            result = subprocess.run(
                [str(executable), *paths], capture_output=True, text=True, timeout=30,
            )
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)


if __name__ == "__main__":
    unittest.main()
