#ifndef GAME_CITYECONOMY_H
#define GAME_CITYECONOMY_H

#include <NiPoint3.h>

#include "game/GameTypes.h"

class FFont;
class SceneModel;

// Scene helpers used by the duel and the other land scenes.
void UnloadLandscapeForDuel();
void ReloadLandscapeAfterDuel();
// The stage model is the duel's or the land scene's.
void AttachStageLights(SceneModel* stage);
void DetachStageLights(SceneModel* stage);
void DrawHudTextCentred(const char* text, int x, int y, int colour, FFont* font);
// Sets the default light direction (g_lightDirection) and returns the one it replaces.
NiPoint3 SwapLightDirection(const NiPoint3& direction);

// The town economy: prices, stock, shop gold and recruits.
void SetGoodPrices(int cityIndex);
eCityRank GetCityRank(int cityIndex);
int GetCityProsperity(int cityIndex);
void UpdateAllCityAveragesAndGoodStatsAndReduceAnger(int mode);

// The world scene that lives for the whole session.
bool CreateWorldScene();
void DestroyWorldScene();

#endif
