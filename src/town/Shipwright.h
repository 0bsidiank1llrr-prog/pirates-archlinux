#ifndef TOWN_SHIPWRIGHT_H
#define TOWN_SHIPWRIGHT_H

#include "core/String.h"
#include "game/CityEconomy.h"
#include "game/GameState.h"
#include "game/GameTypes.h"
#include "render/SceneModel.h"
#include "ui/FxWidgetBase.h"

class FxWidgetManager;
class Shipwright;

// What the shipwright can do for the ship shown (Shipwright::m_selected): the three action buttons, their click
// regions and their keys (INPUT_KEY_REGION + action).
enum eShipwrightAction {
    SA_None = -1,
    SA_Repair = 0,
    SA_Sell = 1,
    SA_Upgrade = 2,
};

// The screen's widget buttons: the three actions, one per fleet slot (a model of the ship's hull), and an exit
// button (placed off the screen, NOTES 2026-11-13). The exit the player uses is the message box's Continue button,
// with the click region SHIPWRIGHT_REGION_EXIT.
const int SHIPWRIGHT_BUTTON_NONE = -1;
const int SHIPWRIGHT_BUTTON_SHIP = 3;  // + fleet slot
const int SHIPWRIGHT_BUTTON_SHIP_LAST = SHIPWRIGHT_BUTTON_SHIP + FLEET_SIZE - 1;
const int SHIPWRIGHT_BUTTON_EXIT = SHIPWRIGHT_BUTTON_SHIP_LAST + 1;
const int SHIPWRIGHT_BUTTON_COUNT = SHIPWRIGHT_BUTTON_EXIT + 1;
const int SHIPWRIGHT_REGION_EXIT = 11;

// The city's shipwright offers no upgrade (Shipwright::m_upgrade).
const int SHIPWRIGHT_NO_UPGRADE = -1;

inline bool IsShipwrightShipButton(int button)
{
    return button >= SHIPWRIGHT_BUTTON_SHIP && button <= SHIPWRIGHT_BUTTON_SHIP_LAST;
}

// The player's animations in the shipwright's scene (shipw_pc.kfm), played once and back to 0.
enum eShipwrightPlayerAnimation {
    SPA_Idle = 0,
    SPA_Repair = 2,
    SPA_Upgrade = 4,
    SPA_Sell = 6,
};

// Reports the ship buttons' events to the screen: a click selects the ship, the mouse over one highlights it.
class ShipwrightListener : public FxWidgetListener {
public:
    explicit ShipwrightListener(Shipwright* shipwright)
        : m_shipwright(shipwright), m_activeButton(SHIPWRIGHT_BUTTON_NONE) {
    }
    virtual bool OnEvent(FxWidget* widget, int event, int arg1, int arg2);

    Shipwright* m_shipwright;
    int m_activeButton;  // the ship button clicked or under the mouse, SHIPWRIGHT_BUTTON_NONE once it left
};

// The shipwright's screen: the yard's scene with the player's fleet afloat, the ship chosen with its damage and
// upgrades, and the repair, sale and upgrade on offer. Constructing it runs it; deleting it takes the scene down.
class Shipwright {
public:
    // upgrade: the bit (eShipUpgrades) of the upgrade the city's shipwright offers, SHIPWRIGHT_NO_UPGRADE for none.
    Shipwright(int upgrade, int cityIndex);
    ~Shipwright();

    // The scene: the yard, the shipwright, the player and the fleet's models, the lights.
    void Open();
    void Close();
    // The loop, until the player leaves.
    void Run();
    // The keyboard's down / up through the actions the player can take.
    void MoveSelectionDown(bool canRepair, bool canSell, bool canUpgrade);
    void MoveSelectionUp(bool canRepair, bool canSell, bool canUpgrade);
    // Highlights the action's button (SA_None: none) and plays the highlight sound.
    void Select(int action);
    // Shows the fleet's ship (the refusal sound for a slot without a ship).
    void SelectShip(int shipIndex);
    // Makes the buttons that are missing, and a ship's again when the ship in its slot changed.
    void UpdateButtons();

    int m_unused0;
    int m_unused4;
    int m_cityIndex;
    int m_selected;  // eShipwrightAction
    int m_upgrade;   // the bit number of the upgrade on offer (eShipUpgrades), SHIPWRIGHT_NO_UPGRADE
    bool m_unused14;
    bool m_bWaterShown;  // the sea was shown when the screen opened (the scene shows it)
    int m_savedTimeOfDay;
    NiPoint3 m_savedLightDirection;
    FxWidgetManager* m_widgets;
    ShipwrightListener* m_listener;
    FxWidgetPtr m_buttons[SHIPWRIGHT_BUTTON_COUNT];
    SceneModelPtr m_spShipModel;  // the ship shown, a clone of its fleet model; made again when the ship changes
};

// What the shipwright asks for a repair, pays for the ship, and asks for the city's upgrade: by the city's kind and
// the player's rank with its nation, the ship's size, damage and upgrades. The repair costs nothing to a Count and up.
int GetShipRepairCost(int cityIndex, int shipIndex);
int GetShipSalePrice(int cityIndex, int shipIndex);
int GetShipUpgradeCost(int cityIndex, int shipIndex);

// The button's .kfm and name: the action's, the fleet slot's ship hull's, the exit's.
String GetShipwrightButtonModel(int button, int upgrade);
String GetShipwrightButtonName(int button);
// "button<hull>:<slot>"; every type from 8 is "buttonTreasureGalleon".
String GetShipButtonName(int type, int slot);
// The ship hull's button model (type % 9).
String GetShipButtonModel(int kind);
// The upgrade's button model (the bit of eShipUpgrades); bronze cannon for anything else.
String GetUpgradeButtonModel(int upgrade);
// Where the button goes, in interface units (1024 x 768), and its size in percent. Leaves all three as they were
// for the exit button.
void GetShipwrightButtonPlace(int button, int* x, int* y, int* scale);
// One frame of the yard: the player's animation, the fleet scrolled to the ship shown, the camera.
void DrawShipwrightScene();

#endif
