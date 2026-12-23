#ifndef TOWN_TOWNSCENE_H
#define TOWN_TOWNSCENE_H

#include "game/GameTypes.h"

// The town's ambient sounds, a sound group on g_townAmbience: the tavern's, the merchant's, the shipwright's, a
// settlement's mayor's. Both are inline in the original.
enum eTownAmbience {
    TOWN_AMBIENCE_TAVERN = 9,
    TOWN_AMBIENCE_MERCHANT = 10,
    TOWN_AMBIENCE_SHIPWRIGHT = 11,
    TOWN_AMBIENCE_MAYOR = 12,
};

void PlayTownAmbience(int group);
// Fades the group out over fadeTime seconds; not above 0, stops it at once.
void StopTownAmbience(float fadeTime);

// ---- The leader's scene: one person and the player before a painted backdrop. The person is the city's: the chief
// of an Indian village, the abbot of a Jesuit mission, the mayor of a settlement, or the merchant (any other city,
// and every city when the scene is the merchant's).

// What UpdateLeaderScene is asked to show (g_leaderSceneAnimation, the trade screen's merchant animation): one of
// the leader's animations, or one of these.
enum eLeaderSceneRequest {
    LEADER_REQUEST_NONE = -2,   // g_leaderSceneAnimation after each frame
    LEADER_REQUEST_IDLE = -1,
    LEADER_REQUEST_SOLD = 0,    // the trade screen: the player sold a good
    LEADER_REQUEST_BOUGHT = 1,  // and bought one
};

// The leaders' animations (the person's and the player's models play the same one), by their event codes in the
// .kfm files. A trader is a village's chief or a mission's abbot.
enum eLeaderAnimation {
    LEADER_ANIM_NONE = -1,  // nothing playing, queued or asked for
    LEADER_ANIM_MERCHANT_IDLE = 0,
    LEADER_ANIM_MERCHANT_SOLD = 10,    // "recieve_money"
    LEADER_ANIM_MERCHANT_BOUGHT = 11,  // "give_money"
    LEADER_ANIM_TRADER_IDLE = 51,
    LEADER_ANIM_ABBOT_AMNESTY = 60,
    LEADER_ANIM_TRADER_GENERIC = 101,  // the abbot's "generic_fidget", the chief's "good_mood"
    LEADER_ANIM_CHIEF_MAD = 111,
    LEADER_ANIM_TRADER_SOLD = 151,
    LEADER_ANIM_TRADER_BOUGHT = 153,
    LEADER_ANIM_MAYOR_IDLE = 901,
    LEADER_ANIM_MAYOR_BRAG = 903,
};

// Loads the scene of the city's leader under the wait cursor, or of the city's merchant when bMerchant (a village's
// or a mission's trader is its chief or abbot): the backdrop texture, the floor and lights, the person and the
// player; turns the world lights off and pushes a screen.
void BeginLeaderScene(int cityIndex, bool bMerchant);
// One frame: moves the leader's animation on to the one asked for (a request or an animation), when the playing one
// has run out (or, outside a merchant's scene, at once), and draws the scene. A village's or a mission's trade
// animations start their music. While g_leaderSceneFlash is set the frame is drawn without the people, rendered
// once with it as the message box anchor, and drawn again.
void UpdateLeaderScene(int animation);
// Frees the scene and restores what BeginLeaderScene changed; a village's or a mission's scene is drawn and rendered
// once more first.
void EndLeaderScene();

#endif
