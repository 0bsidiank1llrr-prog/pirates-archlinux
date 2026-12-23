"""Behavioural tests for ParseKeyName (src/input/Input.cpp).

The harness compiles the production numpad table, helper functions and parser verbatim. It checks the supported
single-character, Space, NumN and KeyN spellings, and cross-validates every value in the shipped Vim keymap.
Skipped without a C++ compiler.
"""

import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

DRIVER_TEMPLATE = r"""
#include <cstdio>
#include <string>

const int INPUT_KEY_VIRTUAL = 0x100;
#define VK_END 0x23
#define VK_DOWN 0x28
#define VK_NEXT 0x22
#define VK_LEFT 0x25
#define VK_CLEAR 0x0C
#define VK_RIGHT 0x27
#define VK_HOME 0x24
#define VK_UP 0x26
#define VK_PRIOR 0x21

__NUMPAD__
__ISDIGIT__
__ISSPACE__
__PARSER__

static int HexDigit(int c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static bool DecodeHex(const std::string& line, std::string* output) {
    if (line.size() % 2 != 0) return false;
    output->clear();
    for (size_t i = 0; i < line.size(); i += 2) {
        int high = HexDigit(line[i]);
        int low = HexDigit(line[i + 1]);
        if (high < 0 || low < 0) return false;
        output->push_back((char)(high * 16 + low));
    }
    return true;
}

int main() {
    std::string line;
    int c;
    while (true) {
        line.clear();
        while ((c = std::fgetc(stdin)) != EOF && c != '\n') {
            if (c != '\r') line.push_back((char)c);
        }
        if (c == EOF && line.empty()) break;
        std::string name;
        if (!DecodeHex(line, &name)) return 2;
        std::printf("%d\n", ParseKeyName(name.c_str()));
        std::fflush(stdout);
    }
    return 0;
}
"""

NUMPAD_VK = {1: 0x23, 2: 0x28, 3: 0x22, 4: 0x25, 5: 0x0C, 6: 0x27, 7: 0x24, 8: 0x26, 9: 0x21}
INPUT_KEY_VIRTUAL = 0x100


class KeyNameParserTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        source = (ROOT / "src/input/Input.cpp").read_text(encoding="utf-8")

        def extract_function(pattern):
            match = re.search(pattern, source, re.S)
            if match is None:
                raise AssertionError(pattern + " not found in Input.cpp; update the harness extraction")
            start = match.start()
            end = source.find("\n}", start)
            if end < 0:
                raise AssertionError("closing brace not found for " + pattern)
            return source[start:end + 2]

        numpad = re.search(r"static int s_numpadKeys\[10\]\s*=\s*\{.*?\};", source, re.S)
        if numpad is None:
            raise AssertionError("s_numpadKeys not found in Input.cpp")

        driver = (
            DRIVER_TEMPLATE.replace("__NUMPAD__", numpad.group(0))
            .replace(
                "__ISDIGIT__",
                extract_function(r"static __declspec\(noinline\) int IsDigitCharOutOfLine\(int c\) \{"),
            )
            .replace("__ISSPACE__", extract_function(r"static bool IsSpaceOrNul\(int c\) \{"))
            .replace("__PARSER__", extract_function(r"static int ParseKeyName\(const char\* name\) \{"))
        )

        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        (directory / "shim.h").write_text(
            "#pragma once\n"
            "#define __declspec(x)\n"
            "#include <ctype.h>\n"
            "#include <stdlib.h>\n"
            "#include <string.h>\n"
            "#include <strings.h>\n"
            "#define _strnicmp strncasecmp\n",
            encoding="utf-8",
        )
        (directory / "driver.cpp").write_text(driver, encoding="utf-8")
        cls.executable = directory / "key-name-harness"
        result = subprocess.run(
            [
                compiler,
                "-std=gnu++17",
                "-w",
                "-O0",
                "-include",
                str(directory / "shim.h"),
                str(directory / "driver.cpp"),
                "-o",
                str(cls.executable),
            ],
            capture_output=True,
            text=True,
            timeout=180,
        )
        if result.returncode != 0:
            raise AssertionError("failed to compile the key-name parser harness:\n" + result.stderr)

    def parse(self, names):
        payload = ("\n".join(name.encode("utf-8").hex() for name in names) + "\n").encode("ascii")
        result = subprocess.run([str(self.executable)], input=payload, capture_output=True, timeout=60)
        self.assertEqual(result.returncode, 0, result.stderr.decode("utf-8", "replace"))
        return [int(line) for line in result.stdout.decode("ascii").splitlines()]

    def test_single_characters_and_space(self):
        self.assertEqual(self.parse(["h", "?", "P", "Space"]), [ord("h"), ord("?"), ord("P"), 0x20])

    def test_numpad_maps_to_windows_virtual_keys(self):
        names = ["Num%d" % number for number in range(1, 10)]
        expected = [INPUT_KEY_VIRTUAL + NUMPAD_VK[number] for number in range(1, 10)]
        self.assertEqual(self.parse(names), expected)

    def test_key_code_spellings(self):
        self.assertEqual(self.parse(["Key11", "Key26", "Key1"]), [11, 26, 1])

    def test_case_insensitive_spellings(self):
        self.assertEqual(
            self.parse(["num5", "KEY11", "SPACE"]),
            [INPUT_KEY_VIRTUAL + NUMPAD_VK[5], 11, 0x20],
        )

    def test_unparsed_spellings_return_zero(self):
        self.assertEqual(self.parse(["Tab", "Shift", "ab", "Key0", ""]), [0, 0, 0, 0, 0])

    def test_character_followed_by_space_is_accepted(self):
        self.assertEqual(self.parse(["a b"]), [ord("a")])

    def test_numpad_zero_and_multi_digit_names_are_rejected(self):
        self.assertEqual(self.parse(["Num0", "Num10", "Key0"]), [0, 0, 0])

    def test_shipped_vim_map_bindings_parse(self):
        path = ROOT / "dist" / "KeyMap_Vim.ini"
        if not path.is_file():
            self.skipTest("dist/KeyMap_Vim.ini not present in this checkout")
        raw = path.read_bytes()
        if raw.startswith((b"\xff\xfe", b"\xfe\xff")):
            text = raw.decode("utf-16")
        else:
            text = raw.decode("utf-8-sig")

        values = []
        for raw_line in text.splitlines():
            line = raw_line.split(";", 1)[0].strip()
            if not line or line.startswith("[") or "=" not in line:
                continue
            values.append(line.split("=", 1)[1].strip())

        parsed = self.parse(values)
        self.assertEqual(len(parsed), len(values))
        for value, code in zip(values, parsed):
            lowered = value.lower()
            with self.subTest(value=value):
                if len(value) == 1 and value.isprintable():
                    self.assertEqual(code, ord(value))
                elif lowered == "space":
                    self.assertEqual(code, 0x20)
                elif re.fullmatch(r"num[1-9]", lowered):
                    self.assertEqual(code, INPUT_KEY_VIRTUAL + NUMPAD_VK[int(lowered[3])])
                elif re.fullmatch(r"key[0-9]+", lowered):
                    self.assertEqual(code, int(lowered[3:]))
                else:
                    self.assertEqual(code, 0)


if __name__ == "__main__":
    unittest.main()
