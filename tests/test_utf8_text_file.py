"""Strict UTF-8 asset reader tests against the production Utf8TextFile implementation."""

from __future__ import annotations

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

ASSET_INDEX_STUB = r"""
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>

using DWORD = std::uint32_t;
enum eFileMode { FM_Read = 0 };
enum eFileFlags { FF_None = 0 };
enum { FR_Ok = 0, FR_OpenFailed = 1 };

struct TestAsset {
    std::string bytes;
    std::size_t maxRead;
    std::size_t failAfter;
};

inline std::map<std::string, TestAsset>& TestAssets() {
    static std::map<std::string, TestAsset> assets;
    return assets;
}
inline std::size_t& TestOpenCount() { static std::size_t count = 0; return count; }
inline std::size_t& TestCloseCount() { static std::size_t count = 0; return count; }

inline void ResetTestAssets() {
    TestAssets().clear();
    TestOpenCount() = 0;
    TestCloseCount() = 0;
}
inline void AddTestAsset(const std::string& path, const std::string& bytes,
                         std::size_t maxRead, std::size_t failAfter) {
    TestAssets()[path] = TestAsset{bytes, maxRead, failAfter};
}

class AssetStream {
public:
    AssetStream() = default;
    ~AssetStream() { Close(); }
    int Open(const char* path, eFileMode mode, eFileFlags flags, int bufferSize) {
        if (path == NULL || mode != FM_Read || flags != FF_None || bufferSize != 0) return FR_OpenFailed;
        const auto found = TestAssets().find(path);
        if (found == TestAssets().end()) return FR_OpenFailed;
        m_asset = &found->second;
        m_position = 0;
        ++TestOpenCount();
        return FR_Ok;
    }
    bool IsOpen() const { return m_asset != NULL; }
    DWORD GetLength() const {
        return m_asset != NULL ? static_cast<DWORD>(m_asset->bytes.size()) : 0;
    }
    DWORD Read(void* destination, DWORD count) {
        if (m_asset == NULL || m_position >= m_asset->failAfter ||
            m_position >= m_asset->bytes.size() || m_asset->maxRead == 0) return 0;
        std::size_t available = m_asset->bytes.size() - m_position;
        available = std::min<std::size_t>(available, count);
        available = std::min<std::size_t>(available, m_asset->maxRead);
        available = std::min<std::size_t>(available, m_asset->failAfter - m_position);
        if (available == 0) return 0;
        std::memcpy(destination, m_asset->bytes.data() + m_position, available);
        m_position += available;
        return static_cast<DWORD>(available);
    }
    int Close() {
        if (m_asset != NULL) { m_asset = NULL; ++TestCloseCount(); }
        return 0;
    }
private:
    const TestAsset* m_asset = NULL;
    std::size_t m_position = 0;
};
"""

DRIVER = r"""
#include "core/Utf8TextFile.h"
#include "core/AssetIndex.h"
#include <cstdlib>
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
    if (argc != 4) return 2;
    const std::string path(argv[1]);
    const std::size_t maxRead = static_cast<std::size_t>(std::strtoull(argv[2], NULL, 10));
    const long long failArg = std::strtoll(argv[3], NULL, 10);
    const std::size_t failAfter = failArg < 0 ? static_cast<std::size_t>(-1)
                                               : static_cast<std::size_t>(failArg);
    std::string hex, bytes;
    if (!std::getline(std::cin, hex) || !DecodeHex(hex, bytes)) return 3;

    ResetTestAssets();
    if (path != "missing") AddTestAsset(path, bytes, maxRead, failAfter);
    Utf8Text output;
    if (!Utf8Text::TryCreate("sentinel", output)) return 4;
    const bool loaded = ReadUtf8TextAsset(path.c_str(), output);
    std::cout << (loaded ? 1 : 0) << "|" << ToHex(output.Bytes())
              << "|" << TestOpenCount() << "|" << TestCloseCount() << "\n";
    return 0;
}
"""


class Utf8TextFileTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = next((shutil.which(n) for n in ("c++", "g++", "clang++") if shutil.which(n)), None)
        if compiler is None:
            raise unittest.SkipTest("no C++ compiler available")
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        (directory / "core").mkdir()
        (directory / "core/AssetIndex.h").write_text(ASSET_INDEX_STUB, encoding="utf-8")
        (directory / "driver.cpp").write_text(DRIVER, encoding="utf-8")
        cls.executable = directory / "utf8-text-file"
        build = subprocess.run(
            [compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
             "-I", str(directory), "-I", str(ROOT / "src"),
             str(directory / "driver.cpp"),
             str(ROOT / "src/core/Utf8TextFile.cpp"),
             str(ROOT / "src/core/Utf8Text.cpp"),
             str(ROOT / "src/core/Utf8.cpp"), "-o", str(cls.executable)],
            capture_output=True, text=True, timeout=180,
        )
        if build.returncode:
            raise AssertionError("failed to compile production UTF-8 reader:\n" + build.stderr)

    def read_asset(self, raw=b"", path="subtitles.txt", max_read=65536, fail_after=-1):
        result = subprocess.run(
            [str(self.executable), path, str(max_read), str(fail_after)],
            input=raw.hex() + "\n", capture_output=True, text=True, timeout=30,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        loaded, data_hex, opened, closed = result.stdout.strip().split("|")
        return bool(int(loaded)), bytes.fromhex(data_hex), int(opened), int(closed)

    def test_reads_utf8_without_bom_and_handles_partial_reads(self):
        raw = "ASCII subtitle — Привет, капитан!".encode("utf-8")
        loaded, result, opened, closed = self.read_asset(raw, max_read=3)
        self.assertTrue(loaded)
        self.assertEqual(result, raw)
        self.assertEqual((opened, closed), (1, 1))

    def test_accepts_and_removes_leading_utf8_bom(self):
        raw = b"\xef\xbb\xbf" + "Привет".encode("utf-8")
        loaded, result, opened, closed = self.read_asset(raw, max_read=2)
        self.assertTrue(loaded)
        self.assertEqual(result, "Привет".encode("utf-8"))
        self.assertEqual((opened, closed), (1, 1))

    def test_ascii_only_empty_and_bom_only_files_are_valid(self):
        self.assertEqual(self.read_asset(b"plain ASCII")[0:2], (True, b"plain ASCII"))
        self.assertEqual(self.read_asset(b"")[0:2], (True, b""))
        self.assertEqual(self.read_asset(b"\xef\xbb\xbf")[0:2], (True, b""))

    def test_rejects_malformed_and_truncated_utf8(self):
        for raw in (b"\xc0\xaf", b"\x80", b"\xe2\x82", b"\xed\xa0\x80", b"\xf4\x90\x80\x80"):
            with self.subTest(raw=raw):
                loaded, result, opened, closed = self.read_asset(raw)
                self.assertFalse(loaded)
                self.assertEqual(result, b"sentinel")
                self.assertEqual((opened, closed), (1, 1))

    def test_rejects_embedded_nul_and_does_not_guess_utf16_or_utf32(self):
        for raw in (b"left\x00right", b"\xff\xfeA\x00", b"\xfe\xff\x00A", b"\x00\x00\xfe\xff", b"caf\xe9"):
            with self.subTest(raw=raw):
                loaded, result, _opened, _closed = self.read_asset(raw)
                self.assertFalse(loaded)
                self.assertEqual(result, b"sentinel")

    def test_rejects_second_bom_after_removing_the_file_bom(self):
        loaded, result, _opened, _closed = self.read_asset(b"\xef\xbb\xbf\xef\xbb\xbfHello")
        self.assertFalse(loaded)
        self.assertEqual(result, b"sentinel")

    def test_open_and_read_errors_leave_output_unchanged(self):
        self.assertEqual(self.read_asset(b"", path="missing"), (False, b"sentinel", 0, 0))
        loaded, result, opened, closed = self.read_asset("Привет".encode("utf-8"), fail_after=2)
        self.assertFalse(loaded)
        self.assertEqual(result, b"sentinel")
        self.assertEqual((opened, closed), (1, 1))


if __name__ == "__main__":
    unittest.main()
