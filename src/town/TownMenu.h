#ifndef TOWN_TOWNMENU_H
#define TOWN_TOWNMENU_H

#include "core/String.h"
#include "game/GameTypes.h"
#include "render/SceneModel.h"

// The town menu's options, in the order a colony lists them; a village or mission lists only the first, the
// trade and the status, and the menu maps its choices onto these. Any other choice leaves the town.
enum eTownOption {
    TOWN_OPTION_TALK = 0,
    TOWN_OPTION_TAVERN = 1,
    TOWN_OPTION_MERCHANT = 2,
    TOWN_OPTION_SHIPWRIGHT = 3,
    TOWN_OPTION_DIVIDE_PLUNDER = 4,
    TOWN_OPTION_STATUS = 5,
};

// The card's timeout: wait for the player, or the polled form the town menu shows as it closes.
enum {
    TOWN_CARD_WAIT = -1,
    TOWN_CARD_POLLED = 10,
};

// The town card's 3D backdrop (tm_<nation>_menu.nif), for the city g_townCardCity, while g_bTownCardSceneBuilt.
extern SceneModelPtr g_spTownCardScene;
extern int g_townCardCity;
extern char g_bTownCardSceneBuilt;

// Whether the city's merchant trades with the player. Only a populous, wealthy Spanish city (not a settlement)
// refuses, and only a player sailing for another nation: without a disguise, one with no Spanish rank or out of
// Spanish favour; with a disguise of level n, one whose favour there is below -5n.
bool WillCityTradeWithPlayer(int cityIndex);
// Whether the merchant can pay for any of the player's goods at its prices.
bool CanCityBuyPlayerGoods(int cityIndex);
void VisitMerchant(int cityIndex);
void VisitShipwright(int cityIndex);
// Divide the plunder: the crew's shares, then retire or sail again (true: a new voyage begins in the same town).
bool DivideLoot();
void BuildTownCardScene(int cityIndex);
// The town card's draw callback: the backdrop and the nation's flag on it.
void DrawTownCardScene();
// The card's backdrop: the 3D scene for a colony or a pirate haven, a picture's file name for the others.
void PrepareTownCard(int cityIndex, String* background);
// Shows the text in g_strBuffer on the town's card; disabledOptions has a bit per option (eTownOption) not
// offered. Returns the option chosen.
#ifdef PIRATES_MODERN
// highlighted: the option highlighted when it opens (scene fades: a polled card drawn as the player left it).
int ShowTownCard(int timeout, int disabledOptions, int cityIndex, int highlighted = -1);
#else
int ShowTownCard(int timeout, int disabledOptions, int cityIndex);
#endif
// The town menu, until the player leaves; false when the town turned him away at the gate.
bool VisitTown(int cityIndex);
// Pushes the town's screen state (a landing party's when the player has come ashore).
void PushTownScreenState();

#endif
