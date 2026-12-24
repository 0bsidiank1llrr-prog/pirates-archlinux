"""Tests for UTF-8 opening-subtitle unescaping, timing, formatting and wrapping."""

from __future__ import annotations

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

MOVIE_HEADER_STUB = r"""
#pragma once
#include "core/Utf8Text.h"
struct String {};
class Subtitle {
public:
    explicit Subtitle(const Utf8Text& line);
    Utf8Text m_utf8Text;
    bool m_usesUtf8Text = false;
    String m_text;
    unsigned int m_endMs = 0;
    unsigned int m_fadeInMs = 0;
    unsigned int m_fadeOutMs = 0;
    unsigned int m_startMs = 0;
};
"""

DRIVER = r"""
#include "platform/MovieSubtitleText.h"
#include "platform/MovieAndGamepad.h"
#include <iostream>
#include <string>
#include <string_view>

static bool DecodeHex(const std::string& hex, std::string& bytes) {
    if (hex.size() % 2 != 0) return false;
    bytes.clear();
    for (std::size_t i = 0; i < hex.size(); i += 2) {
        const auto digit = [](char c) -> int {
            if (c >= '0' && c <= '9') return c - '0';
            if (c >= 'a' && c <= 'f') return c - 'a' + 10;
            if (c >= 'A' && c <= 'F') return c - 'A' + 10;
            return -1;
        };
        const int hi = digit(hex[i]), lo = digit(hex[i + 1]);
        if (hi < 0 || lo < 0) return false;
        bytes.push_back(static_cast<char>(hi * 16 + lo));
    }
    return true;
}
static std::string ToHex(std::string_view bytes) {
    static const char digits[] = "0123456789abcdef";
    std::string result;
    for (unsigned char byte : bytes) {
        result.push_back(digits[byte >> 4]);
        result.push_back(digits[byte & 15]);
    }
    return result;
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    std::string hex, raw;
    if (!std::getline(std::cin, hex) || !DecodeHex(hex, raw)) return 3;
    const std::string mode(argv[1]);
    if (mode == "is-opening") {
        std::cout << (IsOpeningMovieSubtitlePath(raw.c_str()) ? 1 : 0) << "\n";
        return 0;
    }
    if (mode == "unescape") {
        Utf8Text output;
        if (!Utf8Text::TryCreate("sentinel", output)) return 4;
        const bool ok = TryUnescapeMovieSubtitleLine(raw, output);
        std::cout << (ok ? 1 : 0) << "|" << ToHex(output.Bytes()) << "\n";
        return 0;
    }
    Utf8Text line;
    if (mode == "subtitle") {
        if (!Utf8Text::TryCreate(raw, line)) return 5;
    } else if (mode == "escaped-subtitle") {
        if (!TryUnescapeMovieSubtitleLine(raw, line)) return 6;
    } else return 2;
    Subtitle subtitle(line);
    std::cout << (subtitle.m_usesUtf8Text ? 1 : 0) << "|" << subtitle.m_startMs << "|"
              << subtitle.m_endMs << "|" << subtitle.m_fadeInMs << "|" << subtitle.m_fadeOutMs << "|"
              << ToHex(subtitle.m_utf8Text.Bytes()) << "\n";
    return 0;
}
"""


class MovieSubtitleUtf8Tests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(n) for n in ("c++", "g++", "clang++") if shutil.which(n)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        (directory / "platform").mkdir()
        (directory / "platform/MovieAndGamepad.h").write_text(MOVIE_HEADER_STUB, encoding="utf-8")
        (directory / "driver.cpp").write_text(DRIVER, encoding="utf-8")
        cls.executable = directory / "movie-subtitles"
        build = subprocess.run(
            [compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
             "-I", str(directory), "-I", str(ROOT / "src"),
             str(directory / "driver.cpp"),
             str(ROOT / "src/platform/MovieSubtitleText.cpp"),
             str(ROOT / "src/core/Utf8Text.cpp"),
             str(ROOT / "src/core/Utf8.cpp"), "-o", str(cls.executable)],
            capture_output=True, text=True, timeout=180,
        )
        if build.returncode:
            raise AssertionError("failed to compile production subtitle parser:\n" + build.stderr)

    def run_text(self, mode, value):
        raw = value.encode("utf-8") if isinstance(value, str) else value
        result = subprocess.run(
            [str(self.executable), mode], input=raw.hex() + "\n",
            capture_output=True, text=True, timeout=30,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        return result.stdout.strip()

    def test_only_the_two_opening_movie_files_use_the_utf8_subtitle_path(self):
        for value, expected in (
            ("PiratesOpening1.bik", "1"),
            ("Assets/lang0/PiratesOpening2.bik", "1"),
            ("Assets/lang0/Pirates!.bik", "0"),
            ("Credits.bik", "0"),
        ):
            with self.subTest(value=value):
                self.assertEqual(self.run_text("is-opening", value), expected)

    def test_unescape_preserves_utf8_and_legacy_backslash_formats(self):
        encoded = self.run_text("unescape", r'Капитан\nсказал:\t\"вперёд\"\\!')
        ok, data = encoded.split("|")
        self.assertEqual(ok, "1")
        self.assertEqual(bytes.fromhex(data).decode("utf-8"), 'Капитан\nсказал:\t"вперёд"\\!')

    def test_unescape_supports_octal_hex_and_unknown_escape_fallback(self):
        ok, data = self.run_text("unescape", r"слово\101-\x42-\q").split("|")
        self.assertEqual(ok, "1")
        self.assertEqual(bytes.fromhex(data).decode("utf-8"), r"словоA-B-\q")

    def test_unescape_rejects_nul_and_non_utf8_escape_bytes(self):
        for value in (r"text\0end", r"text\xFF"):
            with self.subTest(value=value):
                ok, data = self.run_text("unescape", value).split("|")
                self.assertEqual(ok, "0")
                self.assertEqual(bytes.fromhex(data), b"sentinel")

    def test_invalid_escaped_byte_is_rejected_without_corrupting_output(self):
        ok, data = self.run_text("unescape", r"10,20,30,40,caf\xE9").split("|")
        self.assertEqual(ok, "0")
        self.assertEqual(bytes.fromhex(data), b"sentinel")

    def test_subtitle_parser_preserves_timing_and_commas_in_body(self):
        encoded = self.run_text("subtitle", "1260,5090,500,250,  Привет, капитан!  ")
        utf8, start, end, fade_in, fade_out, body = encoded.split("|")
        self.assertEqual(utf8, "1")
        self.assertEqual((start, end, fade_in, fade_out), ("1260","5090","500","250"))
        self.assertEqual(bytes.fromhex(body).decode("utf-8"), "Привет, капитан!")

    def test_subtitle_unescape_happens_before_timing_and_body_parsing(self):
        encoded = self.run_text("escaped-subtitle", r"10,20,30,40,Первая\nВторая")
        utf8, start, end, fade_in, fade_out, body = encoded.split("|")
        self.assertEqual(utf8, "1")
        self.assertEqual((start, end, fade_in, fade_out), ("10","20","30","40"))
        self.assertEqual(bytes.fromhex(body).decode("utf-8"), "Первая\nВторая")

    def test_wrap_width_counts_codepoints_not_utf8_bytes(self):
        first_line = "я" * 63
        encoded = self.run_text("subtitle", "1,2,3,4," + first_line + " конец")
        body = bytes.fromhex(encoded.split("|")[5]).decode("utf-8")
        self.assertEqual(body, first_line + "\nконец")

    def test_subtitle_whitespace_normalization_matches_legacy(self):
        encoded = self.run_text("subtitle", "1,2,3,4,  Ёж\t  и кит  ")
        body = bytes.fromhex(encoded.split("|")[5]).decode("utf-8")
        self.assertEqual(body, "Ёж и кит")


if __name__ == "__main__":
    unittest.main()
