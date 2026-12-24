"""Run real city names through the production CP1251 bridge, name store and P64X codec."""

from __future__ import annotations

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

DRIVER = r"""
#include "core/Utf8NamesCodec.h"
#include "game/NameTableText.h"
#include "game/P64XSaveExtension.h"
#include "game/Utf8NamesStore.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

class MemoryStream final : public P64XSaveExtension::Stream {
public:
    std::size_t Read(void* destination, std::size_t size) override {
        const std::size_t count = std::min(size, bytes.size() - position);
        if (count) {
            std::memcpy(destination, bytes.data() + position, count);
            position += count;
        }
        return count;
    }
    std::size_t Write(const void* source, std::size_t size) override {
        if (size == 0) return 0;
        const auto* begin = static_cast<const std::uint8_t*>(source);
        bytes.insert(bytes.end(), begin, begin + size);
        position += size;
        return size;
    }
    std::uint64_t Position() override { return position; }
    std::uint64_t Length() override { return bytes.size(); }
    std::vector<std::uint8_t> bytes;
    std::size_t position = 0;
};

static void Require(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

static bool Equal(const Utf8NamesCodec::Names& a, const Utf8NamesCodec::Names& b) {
    return a.playerName == b.playerName && a.cityNames == b.cityNames &&
           a.playerShipNames == b.playerShipNames;
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    std::ifstream input(argv[1], std::ios::binary);
    if (!input) return 3;
    const std::string document((std::istreambuf_iterator<char>(input)),
                               std::istreambuf_iterator<char>());
    // Keep source rows in UTF-8 for the save-store assertion, and independently
    // verify that the production reader projects the same rows to CP1251.
    std::vector<std::string> utf8Lines;
    std::size_t lineStart = 0;
    while (lineStart < document.size()) {
        std::size_t lineEnd = document.find_first_of("\r\n", lineStart);
        if (lineEnd == std::string::npos) lineEnd = document.size();
        utf8Lines.emplace_back(document.substr(lineStart, lineEnd - lineStart));
        if (lineEnd == document.size()) break;
        if (document[lineEnd] == '\r' && lineEnd + 1 < document.size() &&
            document[lineEnd + 1] == '\n') {
            lineEnd += 2;
        } else {
            ++lineEnd;
        }
        lineStart = lineEnd;
    }
    std::vector<std::string> projectedLines;
    Require(NameTableText::DecodeUtf8Lines(document, projectedLines),
            "UTF-8 city table projection failed");
    Require(utf8Lines.size() == 48 && projectedLines.size() == 48 &&
            utf8Lines[0] == "#CITY_NAMES" && projectedLines[0] == "#CITY_NAMES",
            "city table shape changed");

    std::array<std::string, Utf8NamesCodec::CITY_NAME_COUNT> legacyStorage{};
    std::array<std::string, Utf8NamesCodec::CITY_NAME_COUNT> expectedUtf8{};
    std::size_t cityCount = 0;
    for (std::size_t line = 1; line < utf8Lines.size(); ++line) {
        const std::string& entry = utf8Lines[line];
        const std::size_t comma = entry.rfind(',');
        Require(comma != std::string::npos, "city row has no gender metadata");
        std::string name = entry.substr(0, comma);
        while (!name.empty() && (name.front() == ' ' || name.front() == '\t')) name.erase(name.begin());
        while (!name.empty() && (name.back() == ' ' || name.back() == '\t')) name.pop_back();
        Require(cityCount < 47, "too many city records");
        expectedUtf8[cityCount] = name;
        Require(NameTableText::Utf8ToLegacyCp1251(name, legacyStorage[cityCount]),
                "city name is not reversibly representable in CP1251");
        std::string projectedEntry;
        Require(NameTableText::Utf8ToLegacyCp1251(entry, projectedEntry) &&
                projectedEntry == projectedLines[line],
                "production reader projection differs from the source city row");
        ++cityCount;
    }
    Require(cityCount == 47, "city count changed");

    Utf8NamesStore::CityLegacyNames cities{};
    Utf8NamesStore::ShipLegacyNames ships{};
    for (std::size_t i = 0; i < cities.size(); ++i) cities[i] = legacyStorage[i];
    std::string playerLegacy;
    Require(NameTableText::Utf8ToLegacyCp1251("Ёжик", playerLegacy), "player CP1251 bridge failed");

    Utf8NamesStore store(Utf8NamesStore::LegacyEncoding::Windows1251);
    Require(store.ResetFromLegacy(playerLegacy, cities, ships), "legacy-to-UTF-8 name-store reset failed");
    const auto& stored = store.Get();
    Require(stored.playerName == "Ёжик", "player UTF-8 value changed");
    for (std::size_t i = 0; i < cityCount; ++i) {
        Require(stored.cityNames[i] == expectedUtf8[i], "city UTF-8 value changed before P64X");
    }

    MemoryStream stream;
    const std::array<std::uint8_t, 4> population = {1, 2, 3, 4};
    const std::array<std::uint8_t, 8> ironManName{};
    const std::array<std::uint8_t, 7> ironManFight{};
    Require(P64XSaveExtension::Write(
        stream, population.data(), population.size(), false,
        ironManName.data(), ironManName.size(), ironManFight.data(), ironManFight.size(), &stored),
        "P64X write failed");

    stream.position = 0;
    Utf8NamesCodec::Names restored;
    bool hasNames = false;
    const auto result = P64XSaveExtension::Read(stream, nullptr, nullptr, restored, hasNames);
    Require(result == P64XSaveExtension::ReadResult::Complete && hasNames,
            "P64X read did not restore the UTF-8 names chunk");
    Require(Equal(stored, restored), "P64X round trip changed UTF-8 name bytes");
    for (std::size_t i = 0; i < cityCount; ++i) {
        Require(restored.cityNames[i] == expectedUtf8[i], "P64X city name differs from source UTF-8");
    }
    return 0;
}
"""


class NameTableP64XRoundTripTests(unittest.TestCase):
    def test_real_city_table_names_round_trip_exactly_through_production_p64x(self) -> None:
        compiler = next((shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)), None)
        if compiler is None:
            self.skipTest("no C++ compiler available")

        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            source = directory / "driver.cpp"
            executable = directory / "name-table-p64x"
            source.write_text(DRIVER, encoding="utf-8")
            command = [
                compiler, "-std=c++17", "-Wall", "-Wextra",
                "-I", str(ROOT / "src"), str(source),
                str(ROOT / "src/core/Utf8.cpp"),
                str(ROOT / "src/core/Utf8NamesCodec.cpp"),
                str(ROOT / "src/game/Utf8NamesStore.cpp"),
                str(ROOT / "src/game/P64XSaveExtension.cpp"),
                "-o", str(executable),
            ]
            build = subprocess.run(command, capture_output=True, text=True, timeout=180)
            self.assertEqual(build.returncode, 0, build.stdout + build.stderr)
            result = subprocess.run(
                [str(executable), str(ROOT / "localization/ru/CityNames_ENU.txt")],
                capture_output=True, text=True, timeout=30,
            )
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)


if __name__ == "__main__":
    unittest.main()
