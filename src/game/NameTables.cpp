#include "game/NameTables.h"

#include <string.h>
#include <wchar.h>

#include "core/AssetIndex.h"
#include "core/String.h"
#include "core/TextFile.h"
#include "core/TextFormat.h"
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "game/ShipSpawn.h"
#ifdef PIRATES_MODERN
#include "core/Utf8TextFile.h"
#include "game/NameTableText.h"
#include "game/NameTablesResource.h"
#include "game/Utf8Names.h"
#include <stdio.h>
#include <string>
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
#ifndef PIRATES_MODERN
    // Matching resources are still read byte-for-byte by the original TextFileStream.
    if (g_textFormatter.m_language == LANGUAGE_RUSSIAN) {
        suffix = "_CP1251_ENU";
    }
#endif
    path = baseName + suffix + ".txt";
}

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

class NameTableReader {
public:
    NameTableReader() : m_nextLine(0), m_useUtf8(false) {}

    bool Open(const char* baseName) {
        String suffix = g_textFormatter.GetLanguageCode();
        const char* russianPath = GetRussianNameTableResourcePath(
            g_textFormatter.m_language == LANGUAGE_RUSSIAN, baseName, suffix.m_chars);
        if (russianPath != NULL) {
            Utf8Text document;
            if (ReadUtf8TextAsset(russianPath, document) &&
                NameTableText::DecodeUtf8Lines(document.Bytes(), m_utf8Lines)) {
                m_useUtf8 = true;
                m_nextLine = 0;
                return true;
            }

            std::fprintf(stderr,
                "[NameTables] warning: failed to read/decode UTF-8 resource '%s'; trying CP1251 companion\n",
                russianPath);
            const char* fallbackPath = GetRussianNameTableCp1251FallbackResourcePath(
                g_textFormatter.m_language == LANGUAGE_RUSSIAN, baseName, suffix.m_chars);
            if (fallbackPath != NULL &&
                m_legacy.OpenText(fallbackPath, FM_Read, FF_None, 0) == FR_Ok) {
                m_useUtf8 = false;
                std::fprintf(stderr,
                    "[NameTables] warning: using CP1251 fallback resource '%s'\n", fallbackPath);
                return true;
            }

            std::fprintf(stderr,
                "[NameTables] error: UTF-8 resource '%s' and its CP1251 fallback could not be opened\n",
                russianPath);
            return false;
        }

        String path;
        MakeNameFilePath(path, baseName);
        if (m_legacy.OpenText(path.m_chars, FM_Read, FF_None, 0) != FR_Ok) {
            std::fprintf(stderr, "[NameTables] error: failed to open name resource '%s'\n", path.m_chars);
            return false;
        }
        m_useUtf8 = false;
        return true;
    }

    bool AtEnd() {
        if (m_useUtf8) return m_nextLine >= m_utf8Lines.size();
        return m_legacy.AtEnd();
    }

    void ReadLine(String& line) {
        if (m_useUtf8) {
            if (m_nextLine >= m_utf8Lines.size()) {
                line.Clear();
                return;
            }
            const std::string& value = m_utf8Lines[m_nextLine++];
            line.Assign(value.data(), static_cast<int>(value.size()));
            line.TrimStart();
            line.TrimEnd();
            return;
        }
        ReadNameLine(m_legacy, line);
    }

    void Close() {
        if (m_useUtf8) {
            m_utf8Lines.clear();
            m_nextLine = 0;
            return;
        }
        m_legacy.Close();
    }

private:
    TextFileStream m_legacy;
    std::vector<std::string> m_utf8Lines;
    std::size_t m_nextLine;
    bool m_useUtf8;
};

static __forceinline void ReadPirateNameList(NameTableReader& file, String& line, NameRecord* names,
                                              size_t count, int stride)
{
    NameRecord* end = names + count * stride;
    for (NameRecord* name = names; !file.AtEnd() && name < end;) {
        file.ReadLine(line);
        char first = line.m_chars[0];
        if (line.Length() != 0 && first != ';' && first != '#') {
            String* text = &name->text;
            name += stride;
            *text = line.m_chars;
        }
    }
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

void LoadCityNames()
{
#ifdef PIRATES_MODERN

    String line;
    NameTableReader file;
    if (!file.Open("CityNames")) return;
    NameRecord* name = g_cityNames;
    while (!file.AtEnd()) {
        file.ReadLine(line);
        char first = line.m_chars[0];
        if (line.Length() != 0 && first != '#' && first != ';') {
            ParseNameRecord(&line, name);
            name++;
        }
    }
    file.Close();

#else

    String line;
    TextFileStream file;
    MakeNameFilePath(line, "CityNames");
    file.OpenText(line.m_chars, FM_Read, FF_None, 0);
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

#endif
}
void LoadShipNames()
{
#ifdef PIRATES_MODERN

    NameTableReader file;
    String line;
    int shipClass = -1;
    int index = 0;
    if (!file.Open("ShipNames")) return;
    // The lists are in nation order, SHIP_NAME_CLASSES lists per nation, each opened by a '#' header.
    int nationList = 0;
    do {
        file.ReadLine(line);
        char first = line.m_chars[0];
        if (line.Length() != 0 && first != ';') {
            if (first == '#') {
                if (++shipClass >= SHIP_NAME_CLASSES) {
                    shipClass = 0;
                    nationList += SHIP_NAME_CLASSES;
                }
                index = 0;
            } else {
                ParseNameRecord(&line, &g_shipNames[(nationList + shipClass) * SHIP_NAMES_PER_LIST + index]);
                index++;
            }
        }
#ifdef PIRATES_BUGFIX
    // A file with fewer lists than nations would be read past its end for ever.
    } while (nationList <= NAT_Pirate * SHIP_NAME_CLASSES && !file.AtEnd());
#else
    } while (nationList <= NAT_Pirate * SHIP_NAME_CLASSES);
#endif
    file.Close();

#else

    TextFileStream file;
    String line;
    int shipClass = -1;
    int index = 0;
    MakeNameFilePath(line, "ShipNames");
    file.OpenText(line.m_chars, FM_Read, FF_None, 0);
    // The lists are in nation order, SHIP_NAME_CLASSES lists per nation, each opened by a '#' header.
    int nationList = 0;
    do {
        ReadNameLine(file, line);
        char first = line.m_chars[0];
        if (line.Length() != 0 && first != ';') {
            if (first == '#') {
                if (++shipClass >= SHIP_NAME_CLASSES) {
                    shipClass = 0;
                    nationList += SHIP_NAME_CLASSES;
                }
                index = 0;
            } else {
                ParseNameRecord(&line, &g_shipNames[(nationList + shipClass) * SHIP_NAMES_PER_LIST + index]);
                index++;
            }
        }
#ifdef PIRATES_BUGFIX
    // A file with fewer lists than nations would be read past its end for ever.
    } while (nationList <= NAT_Pirate * SHIP_NAME_CLASSES && !file.AtEnd());
#else
    } while (nationList <= NAT_Pirate * SHIP_NAME_CLASSES);
#endif
    file.Close();

#endif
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

void LoadLocationNames()
{
#ifdef PIRATES_MODERN

    NameTableReader file;
    String line;
    int index = 0;
    if (!file.Open("Location_Names")) return;
    // One list per nation, each opened by a '#' header.
    int list = -LOCATION_NAMES_PER_NATION;
    do {
        file.ReadLine(line);
        char first = line.m_chars[0];
        if (line.Length() != 0 && first != ';') {
            if (first == '#') {
                list += LOCATION_NAMES_PER_NATION;
                index = 0;
            } else {
                ParseNameRecord(&line, &g_locationNames[list + index]);
                index++;
            }
        }
#ifdef PIRATES_BUGFIX
    // A file with fewer lists than nations would be read past its end for ever.
    } while (list <= NAT_Jesuit * LOCATION_NAMES_PER_NATION && !file.AtEnd());
#else
    } while (list <= NAT_Jesuit * LOCATION_NAMES_PER_NATION);
#endif
    file.Close();
    memset(g_locationNamesUsed, 0, sizeof(g_locationNamesUsed));

#else

    TextFileStream file;
    String line;
    int index = 0;
    MakeNameFilePath(line, "Location_Names");
    file.OpenText(line.m_chars, FM_Read, FF_None, 0);
    // One list per nation, each opened by a '#' header.
    int list = -LOCATION_NAMES_PER_NATION;
    do {
        ReadNameLine(file, line);
        char first = line.m_chars[0];
        if (line.Length() != 0 && first != ';') {
            if (first == '#') {
                list += LOCATION_NAMES_PER_NATION;
                index = 0;
            } else {
                ParseNameRecord(&line, &g_locationNames[list + index]);
                index++;
            }
        }
#ifdef PIRATES_BUGFIX
    // A file with fewer lists than nations would be read past its end for ever.
    } while (list <= NAT_Jesuit * LOCATION_NAMES_PER_NATION && !file.AtEnd());
#else
    } while (list <= NAT_Jesuit * LOCATION_NAMES_PER_NATION);
#endif
    file.Close();
    memset(g_locationNamesUsed, 0, sizeof(g_locationNamesUsed));

#endif
}
void LoadPirateNames()
{
#ifdef PIRATES_MODERN

    NameTableReader file;
    String line;
    if (!file.Open("PirateNames")) return;
    ReadPirateNameList(file, line, g_topPirateNames, NAME_COUNT(g_topPirateNames), 1);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_Spanish], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_English], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_French], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_Dutch], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, g_evilNames, NAME_COUNT(g_evilNames), 1);
    ReadPirateNameList(file, line, g_criminalNames, NAME_COUNT(g_criminalNames), 1);
    file.Close();

#else

    TextFileStream file;
    String line;
    MakeNameFilePath(line, "PirateNames");
    file.OpenText(line.m_chars, FM_Read, FF_None, 0);
    ReadPirateNameList(file, line, g_topPirateNames, NAME_COUNT(g_topPirateNames), 1);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_Spanish], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_English], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_French], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, &g_nationalPirateNames[0][NAT_Dutch], PIRATE_NAMES_PER_NATION, PIRATE_NATIONS);
    ReadPirateNameList(file, line, g_evilNames, NAME_COUNT(g_evilNames), 1);
    ReadPirateNameList(file, line, g_criminalNames, NAME_COUNT(g_criminalNames), 1);
    file.Close();

#endif
}