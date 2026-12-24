#pragma once

#include <string.h>

// Russian name resources have paired modern UTF-8 and legacy CP1251 files.
// All other languages continue to use the original game resource names.
inline const char* GetRussianNameTableResourcePath(
    bool isRussian,
    const char* tableName,
    const char* languageCode) {
    if (!isRussian || tableName == NULL || languageCode == NULL ||
        strcmp(languageCode, "_ENU") != 0) {
        return NULL;
    }
#ifdef PIRATES_MODERN
    if (strcmp(tableName, "CityNames") == 0) return "CityNames_ENU.txt";
    if (strcmp(tableName, "Location_Names") == 0) return "Location_Names_ENU.txt";
    if (strcmp(tableName, "ShipNames") == 0) return "ShipNames_ENU.txt";
    if (strcmp(tableName, "PirateNames") == 0) return "PirateNames_ENU.txt";
#else
    if (strcmp(tableName, "CityNames") == 0) return "CityNames_CP1251_ENU.txt";
    if (strcmp(tableName, "Location_Names") == 0) return "Location_Names_CP1251_ENU.txt";
    if (strcmp(tableName, "ShipNames") == 0) return "ShipNames_CP1251_ENU.txt";
    if (strcmp(tableName, "PirateNames") == 0) return "PirateNames_CP1251_ENU.txt";
#endif
    return NULL;
}
