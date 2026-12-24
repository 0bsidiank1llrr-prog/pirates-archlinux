"""Compiler-backed tests for the production standalone UTF-8 primitives.

The harness compiles src/core/Utf8.cpp and includes src/core/Utf8.h directly.
No Python or test-only UTF-8 implementation is used as the system under test.
"""

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

DRIVER = r"""
#include "core/Utf8.h"

#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

static bool FromHex(std::string_view hex, std::string& output) {
    output.clear();
    if (hex == "-") return true;
    if ((hex.size() % 2) != 0) return false;
    auto digit = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    for (std::size_t i = 0; i < hex.size(); i += 2) {
        const int hi = digit(hex[i]);
        const int lo = digit(hex[i + 1]);
        if (hi < 0 || lo < 0) return false;
        output.push_back(static_cast<char>((hi << 4) | lo));
    }
    return true;
}

static void PrintHex(std::string_view bytes) {
    static constexpr char digits[] = "0123456789abcdef";
    for (unsigned char byte : bytes) {
        std::cout << digits[byte >> 4] << digits[byte & 0x0F];
    }
}

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        char operation = 0;
        input >> operation;

        if (operation == 'D') {
            std::string hex;
            std::size_t offset = 0;
            input >> hex >> offset;
            std::string bytes;
            if (!FromHex(hex, bytes)) return 2;
            char32_t cp = 0x1234;
            std::size_t next = 0x5678;
            const auto status = Utf8::DecodeNext(bytes, offset, cp, next);
            char status_char = status == Utf8::DecodeStatus::Success ? 'S' :
                               status == Utf8::DecodeStatus::End ? 'E' : 'I';
            std::cout << status_char << ' ' << static_cast<std::uint32_t>(cp)
                      << ' ' << next << '\n';
        } else if (operation == 'E') {
            std::uint32_t cp = 0;
            input >> cp;
            std::string output = "pre";
            const bool ok = Utf8::Encode(static_cast<char32_t>(cp), output);
            std::cout << (ok ? '1' : '0') << ' ';
            PrintHex(output);
            std::cout << '\n';
        } else if (operation == 'V') {
            std::string hex, bytes;
            input >> hex;
            if (!FromHex(hex, bytes)) return 2;
            std::cout << (Utf8::IsValid(bytes) ? '1' : '0') << '\n';
        } else if (operation == 'C') {
            std::string hex, bytes;
            input >> hex;
            if (!FromHex(hex, bytes)) return 2;
            std::size_t count = 0x9876;
            const bool ok = Utf8::CountCodePoints(bytes, count);
            std::cout << (ok ? '1' : '0') << ' ' << count << '\n';
        } else if (operation == 'O') {
            std::string hex, bytes;
            std::size_t index = 0;
            input >> hex >> index;
            if (!FromHex(hex, bytes)) return 2;
            std::size_t offset = 0x9876;
            const bool ok = Utf8::ByteOffsetForCodePoint(bytes, index, offset);
            std::cout << (ok ? '1' : '0') << ' ' << offset << '\n';
        } else if (operation == 'R') {
            std::string hex, bytes;
            input >> hex;
            if (!FromHex(hex, bytes)) return 2;
            std::string rebuilt;
            std::size_t offset = 0;
            while (offset < bytes.size()) {
                char32_t cp = 0;
                std::size_t next = 0;
                if (Utf8::DecodeNext(bytes, offset, cp, next) != Utf8::DecodeStatus::Success ||
                    !Utf8::Encode(cp, rebuilt)) return 4;
                offset = next;
            }
            std::cout << (rebuilt == bytes ? '1' : '0') << '\n';
        } else if (operation == 'Q') {
            const char raw[] = {
                'A', static_cast<char>(0xC3), static_cast<char>(0xA9)
            };
            const std::string_view view(raw, sizeof(raw));
            std::size_t count = 0;
            std::size_t first_offset = 99;
            std::size_t end_offset = 0;
            char32_t cp = 0;
            std::size_t next = 0;
            const bool ok =
                Utf8::IsValid(view) &&
                Utf8::CountCodePoints(view, count) && count == 2 &&
                Utf8::ByteOffsetForCodePoint(view, 1, first_offset) && first_offset == 1 &&
                Utf8::ByteOffsetForCodePoint(view, 2, end_offset) && end_offset == sizeof(raw) &&
                Utf8::DecodeNext(view, 1, cp, next) == Utf8::DecodeStatus::Success &&
                cp == 0x00E9 && next == sizeof(raw);
            std::cout << (ok ? "ok" : "fail") << '\n';
        } else if (operation == 'X') {
            for (std::uint32_t value = 0; value <= 0x10FFFF; ++value) {
                if (value >= 0xD800 && value <= 0xDFFF) continue;
                std::string encoded;
                if (!Utf8::Encode(static_cast<char32_t>(value), encoded)) return 10;
                char32_t decoded = 0;
                std::size_t next = 0;
                if (Utf8::DecodeNext(encoded, 0, decoded, next) != Utf8::DecodeStatus::Success ||
                    decoded != value || next != encoded.size() || !Utf8::IsValid(encoded)) return 11;
                std::size_t count = 0;
                if (!Utf8::CountCodePoints(encoded, count) || count != 1) return 12;
                std::size_t start = 1;
                if (!Utf8::ByteOffsetForCodePoint(encoded, 0, start) || start != 0) return 13;
                std::size_t end = 0;
                if (!Utf8::ByteOffsetForCodePoint(encoded, 1, end) || end != encoded.size()) return 14;
            }
            std::cout << "ok\n";
        } else {
            return 3;
        }
    }
    return 0;
}
"""


class Utf8PrimitivesTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next(
            (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
            None,
        )
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")

        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        driver = directory / "driver.cpp"
        executable = directory / "utf8-primitives"
        driver.write_text(DRIVER, encoding="utf-8")

        result = subprocess.run(
            [
                compiler,
                "-std=c++23",
                "-Wall",
                "-Wextra",
                "-Werror",
                "-pedantic",
                "-fshort-wchar",
                "-I",
                str(ROOT / "src"),
                str(ROOT / "src/core/Utf8.cpp"),
                str(driver),
                "-o",
                str(executable),
            ],
            capture_output=True,
            text=True,
            timeout=180,
        )
        if result.returncode != 0:
            raise AssertionError("failed to compile production Utf8.cpp:\n" + result.stderr)
        cls.executable = executable

    def run_commands(self, commands):
        result = subprocess.run(
            [str(self.executable)],
            input=("\n".join(commands) + "\n").encode("ascii"),
            capture_output=True,
            timeout=60,
        )
        self.assertEqual(result.returncode, 0, result.stderr.decode("utf-8", "replace"))
        return result.stdout.decode("ascii").splitlines()

    def test_empty_ascii_and_embedded_nul(self):
        commands = [
            "V -", "C -", "O - 0", "D - 0",
            "V 410042", "C 410042",
            "D 410042 0", "D 410042 1", "D 410042 2", "D 410042 3",
            "O 410042 0", "O 410042 1", "O 410042 2", "O 410042 3",
        ]
        self.assertEqual(
            self.run_commands(commands),
            [
                "1", "1 0", "1 0", "E 4660 22136",
                "1", "1 3",
                "S 65 1", "S 0 2", "S 66 3", "E 4660 22136",
                "1 0", "1 1", "1 2", "1 3",
            ],
        )

    def test_two_three_four_byte_russian_and_combining_sequences(self):
        samples = [
            ("c3a9", 0x00E9),
            ("e282ac", 0x20AC),
            ("f09f8c8d", 0x1F30D),
            ("d09fd180d0b8d0b2d0b5d182", None),
            ("65cc81", None),
        ]
        for encoded, expected in samples:
            with self.subTest(encoded=encoded):
                lines = self.run_commands([f"V {encoded}", f"R {encoded}", f"C {encoded}", f"D {encoded} 0"])
                self.assertEqual(lines[0:2], ["1", "1"])
                if expected is not None:
                    self.assertEqual(lines[3], f"S {expected} {len(bytes.fromhex(encoded))}")
        self.assertEqual(self.run_commands(["C d09fd180d0b8d0b2d0b5d182", "C 65cc81"]), ["1 6", "1 2"])

    def test_unicode_scalar_boundaries_encode_and_decode(self):
        scalars = [
            (0x007F, "7f"),
            (0x0080, "c280"),
            (0x07FF, "dfbf"),
            (0x0800, "e0a080"),
            (0xD7FF, "ed9fbf"),
            (0xE000, "ee8080"),
            (0xFFFF, "efbfbf"),
            (0x10000, "f0908080"),
            (0x10FFFF, "f48fbfbf"),
        ]
        commands = [f"E {cp}" for cp, _ in scalars]
        actual = self.run_commands(commands)
        for (cp, expected), line in zip(scalars, actual):
            self.assertEqual(line, "1 707265" + expected)
            self.assertEqual(self.run_commands([f"D {expected} 0"]), [f"S {cp} {len(bytes.fromhex(expected))}"])

    def test_rejects_malformed_utf8(self):
        invalid = (
            [f"{value:02x}" for value in range(0x80, 0xC0)]
            + ["c0", "c1", "c080", "c1bf"]
            + [f"{value:02x}" for value in range(0xF5, 0x100)]
            + [
                "e0", "e080", "e08080", "e282",
                "e24180", "e28241",
                "f0", "f090", "f09080", "f0908041",
                "eda080", "edbfbf", "f4908080",
                "c3", "61c3", "61e282", "61f09080",
                "f0808080", "f08fbfbf", "61c08062",
            ]
        )
        lines = self.run_commands([f"V {value}" for value in invalid])
        self.assertEqual(lines, ["0"] * len(invalid))

    def test_decode_status_and_output_values_are_unchanged_on_failure(self):
        commands = [
            "D 61 1",
            "D 61 2",
            "D 80 0",
            "D c3 0",
            "D c3a9 1",
            "D e282ac 1",
        ]
        self.assertEqual(
            self.run_commands(commands),
            [
                "E 4660 22136",
                "I 4660 22136",
                "I 4660 22136",
                "I 4660 22136",
                "I 4660 22136",
                "I 4660 22136",
            ],
        )

    def test_encoder_rejects_surrogates_and_values_above_unicode_max(self):
        self.assertEqual(
            self.run_commands(["E 55296", "E 57343", "E 1114112", "E 4294967295"]),
            ["0 707265"] * 4,
        )

    def test_count_and_offset_reject_invalid_or_out_of_range_input_without_mutation(self):
        malformed = "61c08062"
        commands = [
            f"C {malformed}",
            f"O {malformed} 0",
            "O 61c3a9 3",
            "O 61c3a9 2",
            "O 61c3a9 1",
        ]
        self.assertEqual(
            self.run_commands(commands),
            [
                "0 39030",
                "0 39030",
                "0 39030",
                "1 3",
                "1 1",
            ],
        )

    def test_valid_sequence_reencoding_preserves_original_bytes(self):
        for encoded in (
            "00", "616263", "d09fd180d0b8d0b2d0b5d182",
            "65cc81", "f09f8c8d", "efbfbf", "f48fbfbf",
        ):
            with self.subTest(encoded=encoded):
                self.assertEqual(self.run_commands([f"R {encoded}"]), ["1"])

    def test_non_nul_terminated_input_buffer(self):
        self.assertEqual(self.run_commands(["Q"]), ["ok"])

    def test_exhaustive_round_trip_for_every_unicode_scalar_value(self):
        self.assertEqual(self.run_commands(["X"]), ["ok"])


if __name__ == "__main__":
    unittest.main()
