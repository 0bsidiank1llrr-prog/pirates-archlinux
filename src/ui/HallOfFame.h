#ifndef UI_HALLOFFAME_H
#define UI_HALLOFFAME_H

#include "core/String.h"
#include "game/GameTypes.h"

class SceneModel;

// The professions a career can end in (@QUAYLE), by the points scored.
enum eRetirementJob {
    RJ_Pickpocket = 0,
    RJ_Pauper = 1,
    RJ_Clerk = 2,
    RJ_Fisherman = 3,
    RJ_Mortician = 4,
    RJ_Bartender = 5,
    RJ_Constable = 6,
    RJ_Butler = 7,
    RJ_Farmer = 8,
    RJ_Parson = 9,
    RJ_Merchant = 10,
    RJ_Innkeeper = 11,
    RJ_Shipwright = 12,
    RJ_FencingMaster = 13,
    RJ_Magistrate = 14,
    RJ_Surgeon = 15,
    RJ_Mayor = 16,
    RJ_Bishop = 17,
    RJ_Governor = 18,
};
const int RETIREMENT_JOB_COUNT = RJ_Governor + 1;
// The hall of champions keeps this many careers (champ.ion), the best first.
const int CHAMPION_COUNT = 10;

// One career in the hall of champions: the achievement points and what made them up, as the retirement screen
// computes them (ComputeChampionRecord). Saved as it is (44 bytes a record).
struct ChampionRecord {
    int fame;             // the achievement points, GetFamePoints
    int wealthPoints;
    int rankPoints;       // the ranks won with the four nations, Captain and up
    int piratesDefeated;
    int treasuresFound;
    int romancePoints;
    int questPoints;      // the relatives and lost cities found and the map pieces held, Montalban
    int retirementJob;    // eRetirementJob: the profession retired to
    int romanceCity;      // the city of the best romance, -1 for none
    int city;             // g_lastCityVisited: where the player retires
    int difficulty;       // eDifficulty
};
typedef char _check_size_ChampionRecord[sizeof(ChampionRecord) == 44 ? 1 : -1];

// The career's record as it stands (the profession from the points).
void ComputeChampionRecord(ChampionRecord* record);
// Enters the career into champ.ion under the name, if it scores at least the lowest kept one.
void AddChampion(const ChampionRecord* record, const NameRecord* name);
// Empties champ.ion.
void ClearChampions();
// The hall of champions: the ten best careers by points, with their points and professions, until Exit or Escape;
// "Clear Entries" empties it after asking.
void ShowHallOfChampions();
// The credits (Credits_<LANGUAGE>.txt, with the sizes, fonts and colours its lines name) rising over the pause
// menu's paper until a key or a click, or until they have passed; the credits music plays meanwhile.
void ShowCredits();
// "retired_PC_<profession>.dds": the retired player's portrait for the profession.
String GetRetirementPortraitPath(int job);
// A new model of the rank's insignia (eRank) for the interface.
SceneModel* CreateRankModel(int rank);
// The retirement screen's account of the career, into g_strBuffer.
void FormatRetirementText(ChampionRecord record);
// "daug_<plain|attr|beau>_<nation letter><1|2>_icon.dds": the city's governor's daughter.
String GetDaughterIconPath(int city);

#endif
