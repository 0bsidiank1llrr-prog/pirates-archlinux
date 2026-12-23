#ifndef GAME_SAVEGAME_H
#define GAME_SAVEGAME_H

#include <stddef.h>

#ifdef PIRATES_MODERN
#include <string>
#endif

#include "game/GameTypes.h"

// What LoadOrSaveGameCore does. Saves of the old format have no format marker after the header and a shorter player
// record and event log.
enum eSaveMode {
    SV_Save = 0,
    SV_Load = 1,
    SV_LoadOld = 2,
};

// Written where saves of the old format have the difficulty: a save whose first word after the header is not this
// is of the old format.
enum { SAVE_FORMAT_MARKER = 100 };

// The player record as saves of the old format hold it: PlayerData without promotionCities and reservedC8.
struct OldPlayerData {
    unsigned char upToPromotionCities[offsetof(PlayerData, promotionCities)];
    unsigned char allegianceOn[offsetof(PlayerData, reservedC8) - offsetof(PlayerData, allegiance)];
};

void ResetPlayer(bool bResetMissions, eResetPlayer resetType);
#ifdef PIRATES_MODERN
// Persistent UTF-8 names are kept separate from the byte-oriented legacy NameRecord strings.
void ResetUtf8NamesFromLegacy();
void UpdateUtf8PlayerNameFromLegacy();
void UpdateUtf8PlayerShipNameFromLegacy(int shipIndex);
std::string GetUtf8PlayerShipName(int shipIndex);
void SetUtf8PlayerShipName(int shipIndex, const std::string& name);
void MoveUtf8PlayerShipName(int fromIndex, int toIndex);
#endif
bool LoadOrSaveStrings(NameRecord* strings, int count);
bool LoadOrSaveGameCore(int mode);
String GetSaveFilePath(const char* saveName);
bool CopySavedGame(char* srcSaveName, char* destSaveName, bool bShowFeedbackMessage);
bool SaveGame(char* saveName, const char* confirmOverwriteGraphic, bool bShowFeedbackMessage);
bool LoadSavedGame(int* pXPosLo, char* saveName, int bHeaderOnly, bool bShowFeedbackMessage, int* pYPosLo);
void LoadOrSaveChampions(int* pNewestIndex, void* records, NameRecord* names, int count);
bool LoadChampions(const char* fileName, int* pNewestIndex, void* records, NameRecord* names, int count);
bool SaveChampions(const char* fileName, int newestIndex, void* records, NameRecord* names, int count);

#ifdef PIRATES_MODERN
// Writes g_ironManFight over the fight chunk of the Iron-man career's save on disk (game/Challenge.h), leaving the
// rest of the save as it was.
bool PatchIronManFightInSave();
#endif

#endif
