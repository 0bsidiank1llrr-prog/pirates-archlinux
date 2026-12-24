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
#include "game/NameTablesResource.h"
#ifdef PIRATES_MODERN
#include "core/Utf8TextFile.h"
#include "game/NameTableText.h"
#include "game/Utf8Names.h"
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

class NameTableReader {
public:
    NameTableReader()
#ifdef PIRATES_MODERN
        : m_nextLine(0), m_useUtf8(false)
#else
        : m_useUtf8(false)
#endif
    {
    }

    bool Open(const char* baseName) {
        String suffix = g_textFormatter.GetLanguageCode();
        const char* russianPath = GetRussianNameTableResourcePath(
            g_textFormatter.m_language == LANGUAGE_RUSSIAN, baseName, suffix.m_chars);
        if (russianPath != NULL) {
#ifdef PIRATES_MODERN
            Utf8Text document;
            if (!ReadUtf8TextAsset(russianPath, document) ||
                !NameTableText::DecodeUtf8Lines(document.Bytes(), m_utf8Lines)) {
                return false;
            }
            m_useUtf8 = true;
            return true;
#else
            m_legacy.OpenText(russianPath, FM_Read, FF_None, 0);
            return true;
#endif
        }

        String path;
        MakeNameFilePath(path, baseName);
        m_legacy.OpenText(path.m_chars, FM_Read, FF_None, 0);
        return true;
    }

    bool AtEnd() {
#ifdef PIRATES_MODERN
        if (m_useUtf8) return m_nextLine >= m_utf8Lines.size();
#endif
        return m_legacy.AtEnd();
    }

    void ReadLine(String& line) {
#ifdef PIRATES_MODERN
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
#endif
        ReadNameLine(m_legacy, line);
    }

    void Close() {
#ifdef PIRATES_MODERN
        if (m_useUtf8) {
            m_utf8Lines.clear();
            m_nextLine = 0;
            return;
        }
#endif
        m_legacy.Close();
    }

private:
    TextFileStream m_legacy;
#ifdef PIRATES_MODERN
    std::vector<std::string> m_utf8Lines;
    std::size_t m_nextLine;
#endif
    bool m_useUtf8;
};

// The name lists in PirateNames: lines up to the next list fill names[0], names[stride], ... until count names are
// read or the file ends. Headers and comments are skipped, not counted.
static __forceinline void ReadPirateNameList(NameTableReader& file, String& line, NameRecord* names, size_t count,
                                              int stride)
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
}

void LoadShipNames()
{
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
}

void LoadPirateNames()
{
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
}
