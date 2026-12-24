"""Exercise the production name-table transaction, legacy store and P64X names chunk."""

from __future__ import annotations

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

DRIVER = r"""
#include "core/Utf8NamesCodec.h"
#include "game/NameTableReader.h"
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
        if (count != 0) {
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

static bool ReadBytes(const char* path, std::string& bytes,
                      std::string& stage, std::string& cause) {
    stage = "open";
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        cause = "could not open resource";
        return false;
    }
    stage = "read";
    bytes.assign(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>());
    if (input.bad()) {
        cause = "resource read failed";
        return false;
    }
    return true;
}

static bool ReadUtf8(const char* path, std::vector<std::string>& lines,
                     std::string& stage, std::string& cause) {
    std::string bytes;
    if (!ReadBytes(path, bytes, stage, cause)) return false;
    stage = "UTF-8 conversion";
    if (!NameTableText::DecodeUtf8Lines(bytes, lines)) {
        cause = "strict UTF-8 validation or selected-codepage conversion failed";
        return false;
    }
    return true;
}

static bool ReadCp1251(const char* path, std::vector<std::string>& lines,
                       std::string& stage, std::string& cause) {
    std::string bytes;
    if (!ReadBytes(path, bytes, stage, cause)) return false;
    stage = "CP1251 fallback conversion";
    if (!NameTableText::DecodeCp1251Lines(bytes, lines)) {
        cause = "fallback bytes are not representable in the selected code page";
        return false;
    }
    return true;
}

static bool Equal(const Utf8NamesCodec::Names& left, const Utf8NamesCodec::Names& right) {
    return left.playerName == right.playerName &&
           left.cityNames == right.cityNames &&
           left.playerShipNames == right.playerShipNames;
}

static bool ReadCityTable(
    const char* primaryPath,
    const char* fallbackPath,
    NameTableStructure::ParsedTable& table,
    NameTableReader::Diagnostics& diagnostics) {
    const auto primary = [](const char* path, std::vector<std::string>& lines,
                            std::string& stage, std::string& cause) {
        return ReadUtf8(path, lines, stage, cause);
    };
    const auto fallback = [](const char* path, std::vector<std::string>& lines,
                             std::string& stage, std::string& cause) {
        return ReadCp1251(path, lines, stage, cause);
    };
    return NameTableReader::Open(primaryPath, fallbackPath,
        NameTableStructure::Kind::City, primary, fallback, table, diagnostics);
}

static Utf8NamesCodec::Names MakeStore(const NameTableStructure::ParsedTable& parsed,
                                       std::string& playerLegacy,
                                       Utf8NamesStore& store,
                                       std::array<std::string, Utf8NamesCodec::CITY_NAME_COUNT>& legacyStorage,
                                       Utf8NamesStore::CityLegacyNames& cities,
                                       Utf8NamesStore::ShipLegacyNames& ships) {
    Require(parsed.sections.size() == 1 && parsed.sections[0].size() == 47,
            "validated city record count changed");
    for (std::size_t i = 0; i < parsed.sections[0].size(); ++i) {
        const auto& record = parsed.sections[0][i];
        Require(record.gender >= 0 && record.gender <= 2, "gender metadata was lost");
        Require(record.plural == 0 || record.plural == 1, "plural metadata was lost");
        legacyStorage[i] = record.text;
    }
    for (std::size_t i = 0; i < cities.size(); ++i) cities[i] = legacyStorage[i];

    Require(NameTableText::Utf8ToLegacy("Ёжик", playerLegacy),
            "player legacy projection failed");
    Require(store.ResetFromLegacy(playerLegacy, cities, ships),
            "legacy-to-UTF-8 store reset failed");
    Require(store.Get().playerName == "Ёжик", "player UTF-8 value changed");
    return store.Get();
}

int main(int argc, char** argv) {
    if (argc != 4) return 2;
    const char* primaryPath = argv[1];
    const char* fallbackPath = argv[2];
    const bool expectFallback = std::string(argv[3]) == "fallback";

    NameTableStructure::ParsedTable parsed;
    parsed.sections.resize(1);
    parsed.sections[0].push_back(NameTableStructure::Record{"sentinel", 2, 1});
    NameTableReader::Diagnostics diagnostics;
    const bool loaded = ReadCityTable(primaryPath, fallbackPath, parsed, diagnostics);
    if (std::string(argv[3]) == "reject") {
        Require(!loaded, "NameTableReader unexpectedly accepted two invalid sources");
        Require(parsed.sections.size() == 1 && parsed.sections[0].size() == 1 &&
                parsed.sections[0][0].text == "sentinel" &&
                parsed.sections[0][0].gender == 2 && parsed.sections[0][0].plural == 1,
                "failed transaction published partial or fallback records");
        Require(diagnostics.primaryStage == "structure validation" &&
                diagnostics.fallbackStage == "structure validation",
                "failed primary/fallback validation stage was not reported");
        return 0;
    }
    Require(loaded, "production NameTableReader rejected both resources");
    Require(diagnostics.usedFallback == expectFallback,
            "NameTableReader chose an unexpected resource");
    Require(parsed.sections[0].size() == 47, "city table did not contain 47 validated records");
    Require(parsed.sections[0][0].text == "Антигуа" &&
            parsed.sections[0][0].gender == 1 && parsed.sections[0][0].plural == 0,
            "first city value or F metadata changed");
    Require(parsed.sections[0][1].text == "Барбадос" &&
            parsed.sections[0][1].gender == 0 && parsed.sections[0][1].plural == 0,
            "second city value or M metadata changed");

    std::array<std::string, Utf8NamesCodec::CITY_NAME_COUNT> legacyStorage{};
    Utf8NamesStore::CityLegacyNames cities{};
    Utf8NamesStore::ShipLegacyNames ships{};
    std::string playerLegacy;
    Utf8NamesStore store(Utf8NamesStore::LegacyEncoding::Windows1251);
    const auto& stored = MakeStore(parsed, playerLegacy, store, legacyStorage, cities, ships);
    for (std::size_t i = 0; i < parsed.sections[0].size(); ++i) {
        std::string expected;
        Require(NameTableText::LegacyToUtf8(legacyStorage[i], expected),
                "validated city bytes did not convert back to UTF-8");
        Require(stored.cityNames[i] == expected, "city value changed while populating UTF-8 store");
    }

    // Reconcile sees unchanged legacy snapshots. They must not overwrite a newer UTF-8-only edit.
    std::string playerSnapshot = playerLegacy;
    Utf8NamesStore::CitySnapshots citySnapshots{};
    Utf8NamesStore::ShipSnapshots shipSnapshots{};
    for (std::size_t i = 0; i < legacyStorage.size(); ++i) citySnapshots[i] = legacyStorage[i];
    Utf8NamesCodec::Names edited = store.Get();
    edited.cityNames[0] += " — UTF8";
    Require(store.Replace(edited), "could not install newer UTF-8 city value");
    Require(store.ReconcileFromLegacy(playerLegacy, cities, ships,
                                      playerSnapshot, citySnapshots, shipSnapshots),
            "legacy reconciliation failed");
    Require(store.Get().cityNames[0] == edited.cityNames[0],
            "stale legacy city bytes overwrote a valid UTF-8 edit");

    MemoryStream stream;
    const std::array<std::uint8_t, 4> cityPopulation = {1, 2, 3, 4};
    const std::array<std::uint8_t, 8> ironManName{};
    const std::array<std::uint8_t, 7> ironManFight{};
    const Utf8NamesCodec::Names toSave = store.Get();
    Require(P64XSaveExtension::Write(
        stream, cityPopulation.data(), cityPopulation.size(), false,
        ironManName.data(), ironManName.size(), ironManFight.data(), ironManFight.size(), &toSave),
        "P64X save failed");

    stream.position = 0;
    Utf8NamesCodec::Names restored;
    bool hasNames = false;
    const auto readResult = P64XSaveExtension::Read(stream, nullptr, nullptr, restored, hasNames);
    Require(readResult == P64XSaveExtension::ReadResult::Complete && hasNames,
            "P64X did not restore its UTF-8 names chunk");
    Require(Equal(toSave, restored), "P64X changed a name during save/restore");
    Require(restored.cityNames[0] == edited.cityNames[0],
            "P64X lost the newer UTF-8-only city edit");
    return 0;
}
"""


class NameTableP64XRoundTripTests(unittest.TestCase):
    def compiler(self):
        compiler = next(
            (shutil.which(name) for name in ("c++", "g++", "clang++") if shutil.which(name)),
            None,
        )
        if compiler is None:
            self.skipTest("no C++ compiler available")
        return compiler

    def compile_driver(self, directory: Path) -> Path:
        source = directory / "driver.cpp"
        executable = directory / "name-table-reader-p64x"
        source.write_text(DRIVER, encoding="utf-8")
        command = [
            self.compiler(), "-std=c++23", "-Wall", "-Wextra",
            "-DPIRATES_LEGACY_CODEPAGE=1251",
            "-I", str(ROOT / "src"), str(source),
            str(ROOT / "src/core/Utf8.cpp"),
            str(ROOT / "src/core/Utf8NamesCodec.cpp"),
            str(ROOT / "src/game/Utf8NamesStore.cpp"),
            str(ROOT / "src/game/P64XSaveExtension.cpp"),
            "-o", str(executable),
        ]
        build = subprocess.run(command, capture_output=True, text=True, timeout=180)
        self.assertEqual(build.returncode, 0, build.stdout + build.stderr)
        return executable

    def run_reader(self, executable: Path, primary: Path, fallback: Path, expected: str) -> None:
        result = subprocess.run(
            [str(executable), str(primary), str(fallback), expected],
            capture_output=True, text=True, timeout=30,
        )
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_primary_utf8_reader_populates_store_and_round_trips_through_p64x(self):
        with tempfile.TemporaryDirectory() as temporary:
            executable = self.compile_driver(Path(temporary))
            self.run_reader(
                executable,
                ROOT / "localization/ru/CityNames_UTF8_ENU.txt",
                ROOT / "localization/ru/CityNames_ENU.txt",
                "primary",
            )

    def test_invalid_utf8_and_bad_structure_trigger_the_original_cp1251_fallback(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            executable = self.compile_driver(directory)
            valid = (ROOT / "localization/ru/CityNames_UTF8_ENU.txt").read_bytes()
            fallback = ROOT / "localization/ru/CityNames_ENU.txt"
            variants = {
                "invalid-utf8.txt": valid.replace("Антигуа".encode("utf-8"),
                                                  b"\xC0\xAF", 1),
                "wrong-header.txt": valid.replace(b"#CITY_NAMES", b"#NOT_CITY_NAMES", 1),
            }
            for name, contents in variants.items():
                with self.subTest(primary=name):
                    primary = directory / name
                    primary.write_bytes(contents)
                    self.run_reader(executable, primary, fallback, "fallback")

    def test_when_both_sources_are_invalid_the_reader_keeps_output_unpublished(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            executable = self.compile_driver(directory)
            primary = directory / "bad-primary.txt"
            fallback = directory / "bad-fallback.txt"
            primary.write_bytes(b"#NOT_CITY_NAMES\n")
            cp1251 = (ROOT / "localization/ru/CityNames_ENU.txt").read_bytes()
            fallback.write_bytes(cp1251.replace(b"#CITY_NAMES", b"#NOT_CITY_NAMES", 1))
            self.run_reader(executable, primary, fallback, "reject")




if __name__ == "__main__":
    unittest.main()
