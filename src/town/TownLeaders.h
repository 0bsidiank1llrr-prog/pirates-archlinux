#ifndef TOWN_TOWNLEADERS_H
#define TOWN_TOWNLEADERS_H

#include "game/GameTypes.h"

// The leaders of the places without a governor, each seen once until the city's CF_Cooldown is cleared: the
// captain of a pirate haven (a raid on a colony nearby), the mayor of a settlement (a new governor to escort, or
// seedlings to deliver), the abbot of a Jesuit mission (the family news that starts the Raymondo quest, refugees to
// deliver, or amnesty with a nation that has a price on the player's head), the chief of an Indian village (a raid by
// his war canoe).
void SpeakToPirateCaptain(int cityIndex);
void SpeakToMayor(int cityIndex);
void SpeakToAbbot(int cityIndex);
void SpeakToIndianChief(int cityIndex);

// The idle callback of the mayor's, abbot's and chief's dialog boxes: draws the leader's scene, starting
// g_leaderSceneAnimation if one is set.
void DrawLeaderScene();

// The governor's daughter's gift after a dance (scoreLevel, adjusted for her beauty): news of a lost relative, the
// Montalban mission or a lost city map, one of the special items, or a criminal to catch. Leaves the text of the last
// (or "" after a box) for the caller; always 1.
int ReceiveGiftFromDaughter(int cityIndex, int scoreLevel);

// The governor's daughter's animations (PlayTownSceneAnimation); the hundreds are the scene, the units the step.
// Named after their sequences in the study's .kfm files (reward_info, ring_request, suitor_forshadow ...).
enum eDaughterAnimation {
    DAUGHTER_ANIM_REWARD_INFO = 2100,  // also any other news she gives
    DAUGHTER_ANIM_ITEMS = 2200,
    DAUGHTER_ANIM_ITEM = 2206,
    DAUGHTER_ANIM_FAREWELL = 2208,  // she has said goodbye: the governor does not
    DAUGHTER_ANIM_ENTERS = 2510,
    DAUGHTER_ANIM_INVITES = 2520,
    DAUGHTER_ANIM_INVITE_IDLE = 2524,  // while she explains the dance
    DAUGHTER_ANIM_TO_BALL = 2526,
    DAUGHTER_ANIM_BALL_REFUSED = 2528,
    DAUGHTER_ANIM_RING_REQUEST = 2610,  // also her hint at the proposal after her rescue
    DAUGHTER_ANIM_JEWELRY_GIVEN = 2613,
    DAUGHTER_ANIM_JEWELRY_KEPT = 2618,
    DAUGHTER_ANIM_RING_HOPE = 2620,  // the player has none to give; also her hint at the proposal
    DAUGHTER_ANIM_FIANCE = 2710,
    DAUGHTER_ANIM_DUEL = 2810,
    DAUGHTER_ANIM_DUEL_ACCEPTED = 2816,
    DAUGHTER_ANIM_DUEL_REFUSED = 2818,
    DAUGHTER_ANIM_PROPOSAL_ACCEPTED = 2916,
    DAUGHTER_ANIM_PROPOSAL_DECLINED = 2918,
};

#endif
