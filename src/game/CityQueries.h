#ifndef GAME_CITYQUERIES_H
#define GAME_CITYQUERIES_H

#include "game/GameTypes.h"

enum {
    MAX_STORMS = 3  // g_stormXMed / g_stormYMed
};

// Wildcards for the city searches.
const int ALL_NATIONS = -1;
const int ANY_CITY_TYPE = -1;
const int ANY_DISTANCE = 9999;  // farther than any two places on the map

int GetOverallCityAnger(int cityIndex);
void DoShipBattle(int shipIndex);
int CalculateWindSpeed(int xPosHi, int yPosHi, int bSetGlobalWind);
void ResetStormPositions();
int GetCityAtPosition(int xPosLo, int yPosLo);
int GetClosestCity(int xPosLo, int yPosLo, int nationMask, int maxDistance, int unwantedFlags);
int GetClosestCityMed(int xPosMed, int yPosMed, int nationMask, int maxDistance, int unwantedFlags);
int GetClosestCityEx(int xPosLo, int yPosLo, int nationMask, int maxDistance, int typeFilter, int unwantedFlags);
void ShowTransientPopupMessage();

#endif
