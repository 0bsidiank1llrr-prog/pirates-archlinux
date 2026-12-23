#ifndef SAILING_GAMEMODELS_H
#define SAILING_GAMEMODELS_H

#include "battle/BattleShipMotion.h"
#include "game/GameTypes.h"
#include "render/SceneModel.h"

// Loads the game's static models once, before the main menu: the ships (the map's, with their low-detail models, and
// the sea battle's), the effects, the weather, the HUD's icons, buttons and keypads, the quest icons, the dialog frame,
// then the places (LoadLocationModels). Most load in the background.
void LoadGameModels();

// The models LoadGameModels loads (the file each is loaded from). Others it loads are declared with their users:
// g_shipTypeModels, g_upgradeIconModels (render/SceneModel.h); g_bowFrothModel, g_sideFrothModels,
// g_battleCompassFrame, g_sailButtonModels, g_systemButtonModels, g_wakeMaterial, g_wakeFoamMaterial
// (battle/BattleShipMotion.h); g_dolphinModel (sailing/Dolphins.h); g_continueButtonModel (ui/MessageBox.h);
// g_seaLifeSplashModel and the HUD's in game/GameGlobals.h.

enum {
    CANNON_EFFECT_VARIANTS = 3,  // the cannon effects' variants; a shot or a gun picks one by its slot
};

// g_burningSmokeModels, by how badly the ship is damaged.
enum eBurningSmoke {
    BURNING_SMOKE_LOW = 0,
    BURNING_SMOKE_MEDIUM = 1,
    BURNING_SMOKE_HIGH = 2,
    BURNING_SMOKE_LEVELS = 3,
};

extern SceneModel g_cloudModel;                     // cloud00.nif
extern SceneModel g_stormModel;                     // stormcloud_sound.kfm
extern SceneModel g_shotModels[3];                  // ABV shot ball002 / Chain002 / Grape002.nif, by eShotType
extern SceneModel g_cannonBallShadowModel;          // cannon_ball_shadow.nif
extern SceneModel g_cannonFlashModel;               // flash.nif
extern SceneModel g_smokeExplosionModel;            // smoke explosion.nif
extern SceneModel g_columnFireModel;                // ColumnFire.nif
extern SceneModel g_sinkingFrothModel;              // fx_ship_sinking_froth.nif
extern SceneModel g_shipExplosionModel;             // fx_ship_destruction_explosion.nif
extern SceneModel g_smokeTrailModel;                // smoketrail.nif
extern SceneModel g_cannonFireModels[CANNON_EFFECT_VARIANTS];  // fx_cannon_fire_01..03.nif
extern SceneModel g_cannonHitImpactModels[CANNON_EFFECT_VARIANTS];  // fx_cannon_hit_impact01..03.nif
extern SceneModel g_cannonLightModel;               // fx_cannon_light.nif
// fx_burning_smoke_low / medium / high_damage.nif; the map's flagship shows the medium one from 50 hull damage.
extern SceneModel g_burningSmokeModels[BURNING_SMOKE_LEVELS];
extern SceneModel g_keypadModel;                    // keypad.dds
extern SceneModel g_cannonBallSplashModels[CANNON_EFFECT_VARIANTS];  // cannon_ball_splash_01..03.nif
extern SceneModel g_dustImpactModel;                // fx_dust_impact.nif
extern SceneModel g_mapTownIcon;                    // mapTownIcon.nif
extern SceneModel g_shipBattleModels[SHIP_KINDS];   // tartane-battle.kfm, sloop1-battle.kfm, ... by hull kind
extern SceneModel g_foodIcons[4];                   // food_01..04.nif
extern SceneModel g_sailDamageIcons[4];             // sailDamage_level01..04.dds
extern SceneModel g_hullDamageIcons[4];             // hullDamage_level1..4.dds
extern SceneModel g_keypadDanceButton;              // button_dance_up.dds
extern SceneModel g_statusPageButtons[2];           // status_down.nif, status_up.nif
extern SceneModel g_treasureMapButtons[2];          // treasuremap_down.nif, treasuremap_up.nif
extern SceneModel g_worldMapButtons[2];             // worldmap_down.nif, worldmap_up.nif
extern SceneModel g_famePointsFrame;                // famepointsframe.dds
extern SceneModel g_loadBarModel;                   // loadBar.dds
extern SceneModel g_logIcon;                        // logIcon.dds
extern SceneModel g_unusedMapIcon;                  // mapIcon.dds again (g_mapIcon's file); nothing draws it
// The dialog frame's pieces: TBB_UL, UR, LL, LR, TopCenter, RightSide, BottomCenter, LeftSide, Center (.dds).
extern SceneModel g_dialogFrameModels[9];

#endif
