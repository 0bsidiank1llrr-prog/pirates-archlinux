"""Guard formatter selection, transactional loading, validation and error propagation."""

from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
FORMATTER = (ROOT / "src/core/TextFormat.cpp").read_text(encoding="utf-8")
NAME_TABLES = (ROOT / "src/game/NameTables.cpp").read_text(encoding="utf-8")
READER = (ROOT / "src/game/NameTableReader.h").read_text(encoding="utf-8")
GAME_STATE = (ROOT / "src/game/GameState.cpp").read_text(encoding="utf-8")
WORLD = (ROOT / "src/sailing/WorldLocations.cpp").read_text(encoding="utf-8")
SAILING = (ROOT / "src/sailing/SailingLoop.cpp").read_text(encoding="utf-8")


def extract_function(source: str, signature: str) -> str:
    start = source.index(signature)
    opening = source.index("{", start)
    depth = 0
    for index in range(opening, len(source)):
        if source[index] == "{":
            depth += 1
        elif source[index] == "}":
            depth -= 1
            if depth == 0:
                return source[start:index + 1]
    raise AssertionError(f"unterminated function: {signature}")


class NameTablesFormatterContractTests(unittest.TestCase):
    def test_actual_russian_formatter_suffix_selects_the_explicit_resource_names(self):
        base = extract_function(FORMATTER, "String TextFormatter::GetLanguageCode()")
        pirates = extract_function(FORMATTER, "String PiratesTextFormatter::GetLanguageCode()")
        russian = base.index("case LANGUAGE_RUSSIAN:")
        self.assertIn('code = "enu";', base[russian:])
        self.assertIn('code = "_" + TextFormatter::GetLanguageCode();', pirates)
        self.assertIn("_strupr(code.m_chars);", pirates)
        self.assertEqual(("_" + "enu").upper(), "_ENU")

        selector = (ROOT / "src/game/NameTablesResource.h").read_text(encoding="utf-8")
        self.assertIn('strcmp(languageCode, "_ENU") == 0', selector)
        self.assertIn('return "CityNames_UTF8_ENU.txt";', selector)
        self.assertIn('return "CityNames_ENU.txt";', selector)
        self.assertNotIn("_CP1251_ENU", selector)

    def test_modern_transaction_retries_on_any_primary_failure_including_structure(self):
        open_function = extract_function(READER, "static bool Open(")
        self.assertIn("readPrimary(primaryPath", open_function)
        self.assertIn("NameTableStructure::Parse(kind", open_function)
        self.assertIn("readFallback(fallbackPath", open_function)
        self.assertIn("diagnostics.usedFallback = true;", open_function)
        self.assertIn("output = std::move(staged);", open_function)

        primary = extract_function(NAME_TABLES, "static bool ReadUtf8NameTable(")
        fallback = extract_function(NAME_TABLES, "static bool ReadCp1251NameTable(")
        validate = extract_function(NAME_TABLES, "static bool LoadValidatedRussianNameTable(")
        self.assertIn("ReadUtf8TextAsset(path, document, &failureStage)", primary)
        self.assertIn("NameTableText::DecodeUtf8Lines", primary)
        self.assertIn("OpenNameTextFile(file, resourcePath)", fallback)
        self.assertIn("NameTableText::DecodeCp1251Lines", fallback)
        self.assertIn("NameTableReader::Open(primaryPath, fallbackPath", validate)
        self.assertIn("primary='%s'", validate)
        self.assertIn("fallback='%s'", validate)
        self.assertIn("stage='%s' cause='%s'", validate)

    def test_all_four_modern_loaders_publish_only_after_complete_validation(self):
        for loader, kind, publisher in (
            ("LoadCityNames", "Kind::City", "PublishCityNames"),
            ("LoadShipNames", "Kind::Ship", "PublishShipNames"),
            ("LoadLocationNames", "Kind::Location", "PublishLocationNames"),
            ("LoadPirateNames", "Kind::Pirate", "PublishPirateNames"),
        ):
            with self.subTest(loader=loader):
                function = extract_function(NAME_TABLES, f"bool {loader}()")
                self.assertIn("#ifdef PIRATES_MODERN", function)
                self.assertIn("LoadValidatedRussianNameTable", function)
                self.assertIn(kind, function)
                self.assertLess(function.index("LoadValidatedRussianNameTable"),
                                function.index(publisher))
                self.assertIn("g_bQuitting = 1;", function)
                self.assertIn("return false;", function)

        copy = extract_function(NAME_TABLES, "static void CopyNameRecord(")
        self.assertIn("target.gender = source.gender;", copy)
        self.assertIn("target.plural = source.plural;", copy)
        self.assertIn("target.text.Assign", copy)

    def test_load_errors_reach_game_data_and_world_career_entrypoints(self):
        initialize_game = extract_function(GAME_STATE, "bool InitializeGameData()")
        self.assertIn("if (!LoadShipNames() || !LoadCityNames() || !LoadPirateNames())", initialize_game)
        self.assertIn("g_bQuitting = 1;", initialize_game)
        self.assertIn("return false;", initialize_game)

        initialize_world = extract_function(WORLD, "void InitializeWorld(bool loaded)")
        self.assertIn("if (!LoadLocationNames())", initialize_world)
        self.assertIn("g_bQuitting = 1;", initialize_world)
        self.assertIn("return;", initialize_world)

        play_career = extract_function(SAILING, "void PlayCareer(int quickStart)")
        self.assertIn("if (!InitializeGameData())", play_career)
        self.assertIn("g_bQuitting = 1;", play_career)
        self.assertIn("return;", play_career)

    def test_matching_keeps_the_original_resource_and_loader_path(self):
        path_builder = extract_function(NAME_TABLES, "static __forceinline void MakeNameFilePath(")
        self.assertIn('path = baseName + suffix + ".txt";', path_builder)
        for loader in ("LoadCityNames", "LoadShipNames", "LoadLocationNames", "LoadPirateNames"):
            function = extract_function(NAME_TABLES, f"bool {loader}()")
            self.assertIn("TextFileStream file;", function)
            self.assertIn("MakeNameFilePath", function)
        self.assertNotIn("_CP1251_ENU", NAME_TABLES)


if __name__ == "__main__":
    unittest.main()
