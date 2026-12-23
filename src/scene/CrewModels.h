#ifndef SCENE_CREWMODELS_H
#define SCENE_CREWMODELS_H

#include "game/GameGlobals.h"
#include "game/GameTypes.h"

class NiNode;
class SceneModel;

// ---- The people of the scenes: the player's crewmen in each scene they appear in, and the town's people (governor,
// mayor, shipwright, butler, bartender, barmaid, merchant, ...) dressed for a nation. Every model is new (the caller
// deletes it) and loads under g_spActorRoot unless a parent is passed.

// Lets the tavern room's lights for the character ("cl_interface01".."05", "cl_crewmen01"; TownSceneCharacterId) light
// the character's model instead of the whole scene node, and gives the model the room's "shadow_01" point.
void LightTavernCharacter(SceneModel* room, int character, SceneModel* model);

// The scenes a crewman model is made for (CreateCrewmanModel's kind); each has its own models and, by index, the
// crewman's place in the scene.
enum CrewmanScene {
    CREWMAN_DUEL = 0,             // boarding duels: index 0 the player's crew, otherwise the enemy's (by his nation)
    CREWMAN_TAVERN = 1,           // index 0..3 (the tavern scene's captain and crewmen); seeded by seed
    CREWMAN_PLUNDER_SHIP = 2,     // index 0..1
    CREWMAN_PLUNDER_TREASURE = 3, // a treasure fleet's plunder, index 0..1
    CREWMAN_DIVIDE_PLUNDER = 4,   // index 0..3
    CREWMAN_JOINING = 5,          // the specialist or crew who join, index 0..2; with a cutlass
    CREWMAN_RECRUIT = 6,          // index 0..2: one model each
    CREWMAN_TREASURE_DIG = 7,     // index 0..4: one model each
    CREWMAN_LOST_CITY = 8,        // index 0..1
    CREWMAN_TOWN_SNEAK = 9,       // index 0..2
    CREWMAN_LANDING_PARTY = 10,   // any of eight; with a shovel for index above 0
};
// A crewman of the scene (CrewmanScene), one of the scene's models for the index at random, with a texture variant at
// random for some. The duel's crewmen get no texture variant: the variant drawn for each is returned in the three ints
// instead (0 for none; crew2aVariant 0..3, the others 0..1). nation is the duel enemy's. Only CREWMAN_TAVERN reads
// seed; the other scenes pass CREWMAN_NO_SEED.
const unsigned int CREWMAN_NO_SEED = 0xffffffff;
SceneModel* CreateCrewmanModel(int kind, int index, unsigned int seed, int* crew2aVariant, int* crew6aVariant,
                               int* crew6bVariant, int nation, NiNode* parent);

// The props of the governor's study: tall ones for the Spanish and English, short ones for the others (none: the
// Spanish), by the city's daughter's looks.
SceneModel* CreateGovernorPropsModel(int cityIndex);

// The kinds of CreateCrewModel.
enum CrewModelKind {
    CREW_MODEL_GOVERNOR = 0,
    CREW_MODEL_BARMAID = 1,          // the tavern scene's barmaid
    CREW_MODEL_BARMAID_DUEL = 2,     // the barmaid of the tavern duel
    CREW_MODEL_BARTENDER = 3,
    CREW_MODEL_SHIPWRIGHT = 4,
    CREW_MODEL_MAYOR = 5,
    CREW_MODEL_MERCHANT = 6,
    CREW_MODEL_BUTLER = 7,
    CREW_MODEL_KINDS = 8,
    // Past g_bCrewModelHasPirateNation: the tavern scene's foreigner (the mysterious stranger) and annoying captain.
    CREW_MODEL_FOREIGNER = 8,
    CREW_MODEL_ANNOYING_CAPTAIN = 9,
};
// A person of the town of a kind (CrewModelKind) for the nation, or for the city's nation when city is not -1;
// the nation is clamped to those the kind has models for. The city picks the variant of some.
SceneModel* CreateCrewModel(int nation, int kind, int city);
// CREW_MODEL_GOVERNOR: the governor of the nation (gov_<nation letter><1..3>_govm.kfm, the variant by city index);
// texture, when given, replaces his own.
SceneModel* CreateGovernorModel(int cityIndex, int nation, const char* texture);
// CREW_MODEL_MAYOR: the mayor (a Spanish or English one; the others are a governor in a mayor's coat).
SceneModel* CreateMayorModel(int cityIndex, int nation);
// CREW_MODEL_SHIPWRIGHT, for the nation (the pirate one with a variant for odd cities).
SceneModel* CreateShipwrightModel(int cityIndex, int nation);
// CREW_MODEL_BUTLER, dressed for the nation.
SceneModel* CreateButlerModel(int nation);
// CREW_MODEL_BARTENDER: "bartender.kfm" with the nation's texture; the pirate one with a variant the city seeds.
SceneModel* CreateBartenderModel(int cityIndex, int nation);

// By CreateCrewModel's kind: whether it has a pirate (NAT_Pirate) model; the others stop at the Dutch one.
extern bool g_bCrewModelHasPirateNation[CREW_MODEL_KINDS];

// The nation whose model of the kind the city's people wear: the city's (none for city -1), clamped to the nations
// the kind has models for.
inline int GetCrewModelNation(int kind, int city)
{
    int nation = city == -1 ? -1 : g_cityStats[city].nation;
    if (g_bCrewModelHasPirateNation[kind]) {
        if (nation < NAT_Spanish) {
            nation = NAT_Spanish;
        } else if (nation > NAT_Pirate) {
            nation = NAT_Pirate;
        }
    } else {
        if (nation < NAT_Spanish) {
            nation = NAT_Spanish;
        } else if (nation > NAT_Dutch) {
            nation = NAT_Dutch;
        }
    }
    return nation;
}

#endif
