"""Compile the production Russian name-table resource selector in Modern and Matching modes."""

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

DRIVER = r"""
#include <cstring>
#include "game/NameTablesResource.h"

int main() {
    const char* selected = GetRussianNameTableResourcePath(true, "CityNames", "enu");
    if (selected == NULL || std::strcmp(selected, "__EXPECTED_CITY__") != 0) return 1;
    if (GetRussianNameTableResourcePath(true, "Location_Names", "enu") == NULL) return 2;
    if (GetRussianNameTableResourcePath(true, "ShipNames", "enu") == NULL) return 3;
    if (GetRussianNameTableResourcePath(true, "PirateNames", "enu") == NULL) return 4;
    if (GetRussianNameTableResourcePath(true, "CityNames", "fra") != NULL) return 5;
    if (GetRussianNameTableResourcePath(false, "CityNames", "enu") != NULL) return 6;
    if (GetRussianNameTableResourcePath(true, "Unknown", "enu") != NULL) return 7;
    if (GetRussianNameTableResourcePath(true, NULL, "enu") != NULL) return 8;
    if (GetRussianNameTableResourcePath(true, "CityNames", NULL) != NULL) return 9;
    const char* fallback = GetRussianNameTableCp1251FallbackResourcePath(true, "CityNames", "enu");
    if (fallback == NULL || std::strcmp(fallback, "CityNames_CP1251_ENU.txt") != 0) return 10;
    if (GetRussianNameTableCp1251FallbackResourcePath(true, "Unknown", "enu") != NULL) return 11;
    if (GetRussianNameTableCp1251FallbackResourcePath(false, "CityNames", "enu") != NULL) return 12;
    return 0;
}
"""


class NameTablesResourceSelectionTests(unittest.TestCase):
    def test_modern_and_matching_builds_select_encoding_specific_resources(self):
        compiler = next(
            (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
            None,
        )
        if compiler is None:
            self.skipTest("no C++ compiler available")

        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            for name, define, expected in (
                ("modern", "-DPIRATES_MODERN", "CityNames_ENU.txt"),
                ("matching", None, "CityNames_CP1251_ENU.txt"),
            ):
                source = directory / f"{name}.cpp"
                executable = directory / name
                source.write_text(DRIVER.replace("__EXPECTED_CITY__", expected), encoding="utf-8")
                command = [compiler, "-std=c++98", "-I", str(ROOT / "src")]
                if define:
                    command.append(define)
                command.extend([str(source), "-o", str(executable)])
                build = subprocess.run(command, capture_output=True, text=True, timeout=60)
                self.assertEqual(build.returncode, 0, build.stdout + build.stderr)
                result = subprocess.run([str(executable)], capture_output=True, text=True, timeout=30)
                self.assertEqual(result.returncode, 0, result.stdout + result.stderr)


if __name__ == "__main__":
    unittest.main()
