#include "game/NameTables.h"

#include <string.h>
#include <wchar.h>

#include "core/AssetIndex.h"
#include "core/String.h"
#include "core/TextFile.h"
#include "core/TextFormat.h"
#ifdef PIRATES_BUGFIX
#include "core/Remarks.h"
#endif
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "game/ShipSpawn.h"
#ifdef PIRATES_MODERN
#include "core/Utf8TextFile.h"
#include "game/NameTableText.h"
#include "game/NameTableStructure.h"
#include "game/NameTableReader.h"
#include "game/NameTablesResource.h"
#include "game/Utf8Names.h"
#include <cstdio>
#include <string>
#include <utility>
#include <vector>
#endif

enum {
    SHIP_NAME_CLASSES = 3,  // merchant ships, warships, pirates
    SHIP_NAMES_PER_LIST = 64,
    LOCATION_NAME_NATIONS = NAT_Jesuit + 1,
    LOCATION_NAMES_PER_NATION = 20,
    PIRATE_NATIONS = NAT_Dutch + 1,
    PIRATE_NAMES_PER_NATION = 16,
};

#define NAME_COUNT(names) (sizeof(names) / sizeof((names)[0]))

// Builds "<base><language suffix>.txt", the name of a text file in the language pack.
static __forceinline void MakeNameFilePath(String& path, const char* baseName)
{
    String suffix = g_textFormatter.GetLanguageCode();
    path = baseName + suffix + ".txt";
}

#ifdef PIRATES_BUGFIX
static __forceinline bool OpenNameTextFile(TextFileStream& file, const String& path)
{
    if (file.OpenText(path.m_chars, FM_Read, FF_None, 0) != FR_Ok) {
        OutputDebugStringF("Failed to open name table '%s'.", path.m_chars);
        return false;
    }
    return true;
}
#endif

// One line, without leading and trailing white space; a UTF-16 file's lines are converted to the code page.
static __forceinline void ReadNameLine(TextFileStream& file, String& line)
{
    if (file.m_bWide == 1) {
        WideString wideLine;
        file.ReadLineWide(&wideLine);
        if (wideLine.m_chars != NULL) {
            int length = wcslen(wideLine.m_chars);
            if (length >= 0) {
                WideString wideCopy(wideLine.m_chars, length);
                String converted;
                converted.Format("%S", wideCopy.m_chars);
                line.Assign(converted.m_chars, converted.Length());
            }
        }
    } else {
        file.ReadLine(&line);
    }
    line.TrimStart();
    line.TrimEnd();
}

#ifdef PIRATES_MODERN

static bool ReadUtf8NameTable(const char* path, std::vector<std::string>& lines,
                              std::string& stage, std::string& reason)
{
    stage = "open";
    Utf8Text document;
    const char* failureStage = "open";
    if (!ReadUtf8TextAsset(path, document, &failureStage)) {
        stage = failureStage;
        reason = "ReadUtf8TextAsset failed";
        return false;
    }

    stage = "legacy code-page conversion";
    if (!NameTableText::DecodeUtf8Lines(document.Bytes(), lines)) {
        reason = "UTF-8 contains a control or an exactly unrepresentable scalar";
        return false;
    }
    return true;
}

static bool ReadCp1251NameTable(const char* path, std::vector<std::string>& lines,
                                std::string& stage, std::string& reason)
{
    stage = "fallback open";
    TextFileStream file;
#ifdef PIRATES_BUGFIX
    String resourcePath(path);
    if (!OpenNameTextFile(file, resourcePath)) {
        reason = "TextFileStream could not open the original CP1251 resource";
        return false;
    }
#else
    if (file.OpenText(path, FM_Read, FF_None, 0) != FR_Ok) {
        reason = "TextFileStream could not open the original CP1251 resource";
        return false;
    }
#endif
    if (file.m_bWide == 1) {
        file.Close();
        stage = "fallback read";
        reason = "the CP1251 fallback was unexpectedly detected as UTF-16";
        return false;
    }

    std::string document;
    String line;
    while (!file.AtEnd()) {
        ReadNameLine(file, line);
        if (line.Length() != 0) {
            document.append(line.m_chars, static_cast<std::size_t>(line.Length()));
        }
        document.push_back('\n');
    }
    file.Close();

    stage = "fallback code-page conversion";
    if (!NameTableText::DecodeCp1251Lines(document, lines)) {
        reason = "CP1251 bytes cannot be represented exactly in the selected legacy code page";
        return false;
    }
    return true;
}

static bool LoadValidatedRussianNameTable(
    const char* baseName,
    NameTableStructure::Kind kind,
    NameTableStructure::ParsedTable& output)
{
    String languageSuffix = g_textFormatter.GetLanguageCode();
    const char* primaryPath = GetRussianNameTableResourcePath(
        g_textFormatter.m_language == LANGUAGE_RUSSIAN, baseName, languageSuffix.m_chars);
    const char* fallbackPath = GetRussianNameTableCp1251FallbackResourcePath(
        g_textFormatter.m_language == LANGUAGE_RUSSIAN, baseName, languageSuffix.m_chars);
    if (primaryPath == NULL || fallbackPath == NULL) {
        std::fprintf(stderr,
            "[NameTables] error: language=%s table=%s resource selection failed\n",
            languageSuffix.m_chars, baseName);
        return false;
    }

    NameTableReader::Diagnostics diagnostics;
    const auto readPrimary = [](const char* path, std::vector<std::string>& lines,
                                std::string& stage, std::string& cause) {
        const bool ok = ReadUtf8NameTable(path, lines, stage, cause);
        return ok;
    };
    const auto readFallback = [](const char* path, std::vector<std::string>& lines,
                                 std::string& stage, std::string& cause) {
        const bool ok = ReadCp1251NameTable(path, lines, stage, cause);
        return ok;
    };

    if (NameTableReader::Open(primaryPath, fallbackPath, kind,
                              readPrimary, readFallback, output, diagnostics)) {
        if (diagnostics.usedFallback) {
            std::fprintf(stderr,
                "[NameTables] warning: language=%s primary='%s' stage='%s' cause='%s'; fallback='%s' result=validated\n",
                languageSuffix.m_chars, primaryPath, diagnostics.primaryStage.c_str(),
                diagnostics.primaryCause.c_str(), fallbackPath);
        }
        return true;
    }

    std::fprintf(stderr,
        "[NameTables] error: language=%s primary='%s' stage='%s' cause='%s'; fallback='%s' stage='%s' cause='%s' result=failed\n",
        languageSuffix.m_chars, primaryPath, diagnostics.primaryStage.c_str(),
        diagnostics.primaryCause.c_str(), fallbackPath, diagnostics.fallbackStage.c_str(),
        diagnostics.fallbackCause.c_str());
    return false;
}

static void ClearNameRecord(NameRecord& name)
{
    name.gender = NG_MALE;
    name.plural = 0;
    name.text.Clear();
}

static void CopyNameRecord(const NameTableStructure::Record& source, NameRecord& target)
{
    target.gender = source.gender;
    target.plural = source.plural;
    target.text.Assign(source.text.data(), static_cast<int>(source.text.size()));
}

static void PublishCityNames(const NameTableStructure::ParsedTable& table)
{
    for (std::size_t i = 0; i < NAME_COUNT(g_cityNames); ++i) ClearNameRecord(g_cityNames[i]);
    for (std::size_t i = 0; i < table.sections[0].size(); ++i)
        CopyNameRecord(table.sections[0][i], g_cityNames[i]);
}

static void PublishShipNames(const NameTableStructure::ParsedTable& table)
{
    for (std::size_t i = 0; i < NAME_COUNT(g_shipNames); ++i) ClearNameRecord(g_shipNames[i]);
    for (std::size_t section = 0; section < 15; ++section) {
        for (std::size_t i = 0; i < table.sections[section].size(); ++i) {
            CopyNameRecord(table.sections[section][i],
                g_shipNames[section * SHIP_NAMES_PER_LIST + i]);
        }
    }
}

static void PublishLocationNames(const NameTableStructure::ParsedTable& table)
{
    for (std::size_t i = 0; i < NAME_COUNT(g_locationNames); ++i) ClearNameRecord(g_locationNames[i]);
    for (std::size_t section = 0; section < 7; ++section) {
        for (std::size_t i = 0; i < table.sections[section].size(); ++i) {
            CopyNameRecord(table.sections[section][i],
                g_locationNames[section * LOCATION_NAMES_PER_NATION + i]);
        }
    }
    memset(g_locationNamesUsed, 0, sizeof(g_locationNamesUsed));
}

static void PublishPirateNames(const NameTableStructure::ParsedTable& table)
{
    for (std::size_t i = 0; i < NAME_COUNT(g_topPirateNames); ++i) ClearNameRecord(g_topPirateNames[i]);
    for (std::size_t i = 0; i < PIRATE_NAMES_PER_NATION; ++i) {
        for (std::size_t nation = 0; nation < PIRATE_NATIONS; ++nation) {
            ClearNameRecord(g_nationalPirateNames[i][nation]);
        }
    }
    for (std::size_t i = 0; i < NAME_COUNT(g_evilNames); ++i) ClearNameRecord(g_evilNames[i]);
    for (std::size_t i = 0; i < NAME_COUNT(g_criminalNames); ++i) ClearNameRecord(g_criminalNames[i]);

    for (std::size_t i = 0; i < table.sections[0].size(); ++i)
        CopyNameRecord(table.sections[0][i], g_topPirateNames[i]);
    const int nations[4] = {NAT_Spanish, NAT_English, NAT_French, NAT_Dutch};
    for (int section = 0; section < 4; ++section) {
        for (std::size_t i = 0; i < table.sections[section + 1].size(); ++i) {
            CopyNameRecord(table.sections[section + 1][i],
                g_nationalPirateNames[i][nations[section]]);
        }
    }
    for (std::size_t i = 0; i < table.sections[5].size(); ++i)
        CopyNameRecord(table.sections[5][i], g_evilNames[i]);
    for (std::size_t i = 0; i < table.sections[6].size(); ++i)
        CopyNameRecord(table.sections[6][i], g_criminalNames[i]);
}

#endif

// The name lists in PirateNames: lines up to the next list fill names[0], names[stride], ... until count names are
// read or the file ends. Headers and comments are skipped, not counted.
static __forceinline void ReadPirateNameList(TextFileStream& file, String& line, NameRecord* names, size_t count,
                                              int stride)
{
    NameRecord* end = names + count * stride;
    for (NameRecord* name = names; !file.AtEnd() && name < end;) {
        ReadNameLine(file, line);
        char first = line.m_chars[0];
        if (line.Length() != 0 && first != ';' && first != '#') {
            String* text = &name->text;
            name += stride;
            *text = line.m_chars;
        }
    }
}

void LoadCityLocations()
{
    AssetStream file;
    file.AssetStream::Open("cityloc.dta", FM_Read, FF_None, 0x8000);
    if (file.m_entry == NULL) {
        file.FileStream::Read(g_cityLocations, sizeof(g_cityLocations));
    } else {
        file.m_archive->ReadEntry(sizeof(g_cityLocations), file.m_entry, g_cityLocations);
    }
}

bool LoadCityNames()
{
#ifdef PIRATES_MODERN
    if (g_textFormatter.m_language == LANGUAGE_RUSSIAN) {
        NameTableStructure::ParsedTable parsed;
        if (!LoadValidatedRussianNameTable("CityNames", NameTableStructure::Kind::City, parsed)) {
            g_bQuitting = 1;
            return false;
        }
        PublishCityNames(parsed);
        return true;
    }
#endif
    String line;
    TextFileStream file;
    MakeNameFilePath(line, "CityNames");
#ifdef PIRATES_BUGFIX
    if (!OpenNameTextFile(file, line)) return false;
#else
    if (file.OpenText(line.m_chars, FM_Read, FF_None, 0) != FR_Ok) return false;
#endif
    NameRecord* name = g_cityNames;
    while (!file.AtEnd()) {
        ReadNameLine(file, line);
        char first = line.m_chars[0];
        if (line.Length() != 0 && first != '#' && first != ';') {
            ParseNameRecord(&line, name);
            name++;
        }
    }
    file.Close();
    return true;
}

bool LoadShipNames()
{
#ifdef PIRATES_MODERN
    if (g_textFormatter.m_language == LANGUAGE_RUSSIAN) {
        NameTableStructure::ParsedTable parsed;
        if (!LoadValidatedRussianNameTable("ShipNames", NameTableStructure::Kind::Ship, parsed)) {
            g_bQuitting = 1;
            return false;
        }
        PublishShipNames(parsed);
        return true;
    }
#endif
    TextFileStream file;
    String line;
    int shipClass = -1;
    int index = 0;
    MakeNameFilePath(line, "ShipNames");
#ifdef PIRATES_BUGFIX
    if (!OpenNameTextFile(file, line)) return false;
#else
    if (file.OpenText(line.m_chars, FM_Read, FF_None, 0) != FR_Ok) return false;
#endif
    int nationList = 0;
    do {
        ReadNameLine(file, line);
        if (line.Length() != 0 && line.m_chars[0] != ';') {
            if (line.m_chars[0] == '#') {
                if (++shipClass >= SHIP_NAME_CLASSES) {
                    shipClass = 0;
                    nationList += SHIP_NAME_CLASSES;
                }
                index = 0;
            } else {
                if (shipClass < 0 || index >= SHIP_NAMES_PER_LIST ||
                    nationList + shipClass >= 15) {
                    file.Close();
                    g_bQuitting = 1;
                    return false;
                }
                ParseNameRecord(&line,
                    &g_shipNames[(nationList + shipClass) * SHIP_NAMES_PER_LIST + index]);
                ++index;
            }
        }
#ifdef PIRATES_BUGFIX
    } while (nationList <= NAT_Pirate * SHIP_NAME_CLASSES && !file.AtEnd());
#else
    } while (nationList <= NAT_Pirate * SHIP_NAME_CLASSES);
#endif
    file.Close();
    return true;
}

void NamePlayerShipsRevenge()
{
    g_textFormatter.SetText("Revenge");
    for (int i = 0; i < FLEET_SIZE; i++) {
        g_playerShipNames[i].text = g_strBuffer;
#ifdef PIRATES_MODERN
        SyncUtf8PlayerShipNameFromLegacy(i);
#endif
    }
}

bool LoadLocationNames()
{
#ifdef PIRATES_MODERN
    if (g_textFormatter.m_language == LANGUAGE_RUSSIAN) {
        NameTableStructure::ParsedTable parsed;
        if (!LoadValidatedRussianNameTable("Location_Names", NameTableStructure::Kind::Location, parsed)) {
            g_bQuitting = 1;
            return false;
        }
        PublishLocationNames(parsed);
        return true;
    }
#endif
    TextFileStream file;
    String line;
    int index = 0;
    MakeNameFilePath(line, "Location_Names");
#ifdef PIRATES_BUGFIX
    memset(g_locationNamesUsed, 0, sizeof(g_locationNamesUsed));
    if (!OpenNameTextFile(file, line)) return false;
#else
    if (file.OpenText(line.m_chars, FM_Read, FF_None, 0) != FR_Ok) return false;
#endif
    int list = -LOCATION_NAMES_PER_NATION;
    do {
        ReadNameLine(file, line);
        if (line.Length() != 0 && line.m_chars[0] != ';') {
            if (line.m_chars[0] == '#') {
                list += LOCATION_NAMES_PER_NATION;
                index = 0;
            } else {
                if (list < 0 || list + index >= LOCATION_NAME_NATIONS * LOCATION_NAMES_PER_NATION ||
                    index >= LOCATION_NAMES_PER_NATION) {
                    file.Close();
                    g_bQuitting = 1;
                    return false;
                }
                ParseNameRecord(&line, &g_locationNames[list + index]);
                ++index;
            }
        }
#ifdef PIRATES_BUGFIX
    } while (list <= NAT_Jesuit * LOCATION_NAMES_PER_NATION && !file.AtEnd());
#else
    } while (list <= NAT_Jesuit * LOCATION_NAMES_PER_NATION);
#endif
    file.Close();
#ifndef PIRATES_BUGFIX
    memset(g_locationNamesUsed, 0, sizeof(g_locationNamesUsed));
#endif
    return true;
}

bool LoadPirateNames()
{
#ifdef PIRATES_MODERN
    if (g_textFormatter.m_language == LANGUAGE_RUSSIAN) {
        NameTableStructure::ParsedTable parsed;
        if (!LoadValidatedRussianNameTable("PirateNames", NameTableStructure::Kind::Pirate, parsed)) {
            g_bQuitting = 1;
            return false;
        }
        PublishPirateNames(parsed);
        return true;
    }
#endif
    TextFileStream file;
    String line;
    MakeNameFilePath(line, "PirateNames");
#ifdef PIRATES_BUGFIX
    if (!OpenNameTextFile(file, line)) return false;
#else
    if (file.OpenText(line.m_chars, FM_Read, FF_None, 0) != FR_Ok) return false;
#endif
    ReadPirateNameList(file, line, g_topPirateNames, NAME_COUNT(g_topPirateNames), 1);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_Spanish], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_English], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_French], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_Dutch], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, g_evilNames, NAME_COUNT(g_evilNames), 1);
    ReadPirateNameList(file, line, g_criminalNames, NAME_COUNT(g_criminalNames), 1);
    file.Close();
    return true;
}
