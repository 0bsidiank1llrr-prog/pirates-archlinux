#include "game/Challenge.h"

#ifdef PIRATES_MODERN
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#include "core/Angles.h"
#include "core/TextFormat.h"
#include "game/GameGlobals.h"
#include "game/SaveGame.h"

int g_agingPercent = AGING_PERCENT_DEFAULT;
bool g_bTenaciousTopPirates = false;
bool g_bReformedCrewHappiness = false;
bool g_bIndianRelations = false;
bool g_bJesuitRelations = false;
bool g_bPirateHavenRelations = false;
bool g_bDisguisesOnFoot = false;
int g_shotSpeedMultiplier = SHOT_SPEED_ORIGINAL;
int g_promotionDifficulty = PROMOTION_DIFFICULTY_ORIGINAL;
bool g_bResetFavorOnPromotion = false;
bool g_bNoGovernorDiscount = false;
bool g_bAttackMakesWanted = false;
int g_attackRankCost = ATTACK_RANK_OFF;
bool g_bEndlessWars = false;
bool g_bEnemyMerchantsRefuse = false;

const char g_textIndianNoHelp[] =
    "'Your people have shown no understanding of ours, only cruelty. Why should I help you?'";
const char g_textIndianNoRisk[] =
    "'You may have a little understanding of our ways, but I will not risk my warriors' lives for you.'";
const char g_textIndianCruel[] =
    "'You may understand our ways, but you are no less cruel to us than your ignorant countrymen.'";
const char g_textAbbotNoHelp[] = "'Hello, friend. I'm sorry we can't be of more service. Our scarce resources must be "
                                 "spent helping our brothers in the faith.'";
const char g_textPirateHunter[] = "'You're a filthy pirate-hunter! Get out of here!'";
const char g_textHavenPlunder[] = "'How goes the plunder? Perhaps in the future we can work together.'";
const char g_textCaptainGrudge[] = "'Get out of here! The cap'n 'll have me neck if I'm caught helpin' you!'";
const char g_textMerchantEnemy[] = "'I'll not sell a single biscuit to the enemies of my King. Be off with you!'";
const char g_textMerchantVillain[] =
    "'Trade with villainous scum like you? Out of my shop before I call the guard, you black-hearted cutthroat!'";

bool g_bIronManNewCareers = false;
bool g_bIronManCareer = false;
char g_ironManSaveName[IRON_MAN_SAVE_NAME_SIZE];
const char g_ironManSavePrefix[] = "ironman_";
IronManFight g_ironManFight;
bool g_bIronManResolving = false;
bool g_bIronManSailing = false;
bool g_bIronManHeadingsTurned = false;
static int s_ironManSceneDepth;
static int s_ironManFightDepth;    // the scene depth the fight's own code runs at: its scenes start from it
static int s_ironManReplayCursor;  // the fight's scenes reached in the replay
static bool s_bIronManCloseRequested;
static bool s_bIronManForcedLoss;

static void ClearIronManFight() {
    memset(&g_ironManFight, 0, sizeof(g_ironManFight));
}

static bool IsIronManFightActive() {
    return g_bIronManCareer && g_ironManFight.kind != IMF_None && g_ironManFight.kind != IMF_Prison;
}

void StartIronManCareer() {
    g_bIronManCareer = g_bIronManNewCareers;
    ClearIronManFight();
    g_bIronManResolving = false;
    if (!g_bIronManCareer) {
        g_ironManSaveName[0] = '\0';
        return;
    }
    // The captain's name in letters and digits (a save name may not hold a path's characters), and a number from
    // the clocks, not from rand(): the game's own random numbers stay as they are.
    char captain[IRON_MAN_CAPTAIN_NAME_LENGTH + 1];
    int length = 0;
    for (const char* c = g_playerName.text.m_chars; c != NULL && *c != '\0' && length < IRON_MAN_CAPTAIN_NAME_LENGTH;
         ++c) {
        char ch = *c;
        bool alphanumeric = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
        captain[length++] = alphanumeric ? ch : '_';
    }
    captain[length] = '\0';
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    unsigned int id = (unsigned int)counter.QuadPart ^ (unsigned int)(counter.QuadPart >> 32) ^ GetTickCount()
                      ^ (unsigned int)time(NULL) * 2654435761u;
    _snprintf_s(g_ironManSaveName, sizeof(g_ironManSaveName), _TRUNCATE, "%s%s_%08x", g_ironManSavePrefix, captain,
                id);
}

static bool SaveIronManCareerTurned(bool bShowFeedbackMessage, bool bTurnBack);

bool SaveIronManCareer(bool bShowFeedbackMessage) {
    return SaveIronManCareerTurned(bShowFeedbackMessage, g_bIronManHeadingsTurned);
}

static bool SaveIronManCareerTurned(bool bShowFeedbackMessage, bool bTurnBack) {
    // In a town the fleet is turned about (EnterPort): saved as it arrived.
    if (bTurnBack) {
        for (int i = 0; i < FLEET_SIZE; i++) {
            g_ships[i].heading += ANGLE_HALF_TURN;
        }
    }
    g_textFormatter.SetText(g_ironManSaveName);
    bool ok = SaveGame(g_strBuffer, NULL, bShowFeedbackMessage);
    if (bTurnBack) {
        for (int i = 0; i < FLEET_SIZE; i++) {
            g_ships[i].heading += ANGLE_HALF_TURN;
        }
    }
    return ok;
}

IronManScene::IronManScene() : m_outerDepth(s_ironManSceneDepth) {
    ++s_ironManSceneDepth;
}

IronManScene::~IronManScene() {
    --s_ironManSceneDepth;
}

bool IronManScene::IsFightScene() const {
    return IsIronManFightActive() && m_outerDepth == s_ironManFightDepth;
}

int IronManScene::Replay(int* result, int* crew) {
    if (g_bIronManResolving && IsFightScene()) {
        int scene = s_ironManReplayCursor++;
        if (scene < g_ironManFight.scenes) {
            *result = g_ironManFight.results[scene];
            *crew = g_ironManFight.crews[scene];
            return IRP_Recorded;
        }
        if (scene == g_ironManFight.scenes && g_ironManFight.started) {
            return IRP_Lost;
        }
        return IRP_Play;
    }
    if (s_bIronManForcedLoss) {
        s_bIronManForcedLoss = false;
        return IRP_Lost;
    }
    return IRP_Play;
}

void IronManScene::Started() {
    if (!IsFightScene() || g_bQuitting || g_ironManFight.started) {
        return;
    }
    g_ironManFight.started = 1;
    PatchIronManFightInSave();
}

void IronManScene::Result(int result, int crew, bool bFullSave) {
    if (!IsFightScene() || g_bQuitting || g_ironManFight.scenes >= IRON_MAN_MAX_SCENES) {
        return;
    }
    g_ironManFight.results[g_ironManFight.scenes] = result;
    g_ironManFight.crews[g_ironManFight.scenes] = crew;
    g_ironManFight.scenes++;
    g_ironManFight.started = 0;
    if (bFullSave) {
        SaveIronManCareer(false);
    } else {
        PatchIronManFightInSave();
    }
    // A replayed fight: this scene has been reached, on to the next.
    if (g_bIronManResolving && s_ironManReplayCursor < g_ironManFight.scenes) {
        s_ironManReplayCursor = g_ironManFight.scenes;
    }
}

IronManFightGuard::IronManFightGuard(int kind, int target) : m_bOwner(false) {
    if (!g_bIronManCareer) {
        return;
    }
    if (g_bIronManResolving) {
        // The replay of a loaded fight: it is already noted, and in the save.
        if (g_ironManFight.kind == kind) {
            m_bOwner = true;
            s_ironManFightDepth = s_ironManSceneDepth;
            s_ironManReplayCursor = 0;
        }
        return;
    }
    if (g_ironManFight.kind != IMF_None || g_bQuitting) {
        return;
    }
    m_bOwner = true;
    ClearIronManFight();
    g_ironManFight.kind = kind;
    g_ironManFight.target = target;
    s_ironManFightDepth = s_ironManSceneDepth;
    SaveIronManCareer(false);
}

void IronManFightGuard::SetTarget(int target) {
    if (m_bOwner && g_ironManFight.kind != IMF_Prison) {
        g_ironManFight.target = target;
    }
}

IronManFightGuard::~IronManFightGuard() {
    End();
}

void IronManFightGuard::End() {
    if (!m_bOwner) {
        return;
    }
    m_bOwner = false;
    // Quitting: the fight's save, or the prison's, stands; the close does not save over it.
    if (g_bQuitting) {
        return;
    }
    ClearIronManFight();
    SaveIronManCareer(false);
}

void SaveIronManPrison(int cityIndex, int stage) {
    if (!g_bIronManCareer || g_bQuitting) {
        return;
    }
    // The fight that led here is over: the prison is saved as it stands, the fleet as it was put back on the map.
    ClearIronManFight();
    g_ironManFight.kind = IMF_Prison;
    g_ironManFight.target = cityIndex;
    g_ironManFight.stage = stage;
    SaveIronManCareerTurned(false, false);
}

void EndIronManPrison() {
    if (g_ironManFight.kind == IMF_Prison && !g_bQuitting) {
        ClearIronManFight();
    }
}

void BeginIronManReplay() {
    s_ironManReplayCursor = 0;
    s_ironManFightDepth = s_ironManSceneDepth;
}

bool RequestIronManClose() {
    // A second close before the first is picked up waits for it too.
    if (s_bIronManCloseRequested) {
        return true;
    }
    if (!g_bIronManCareer || !g_bIronManSailing || s_ironManSceneDepth != 0 || g_bQuitting) {
        return false;
    }
    s_bIronManCloseRequested = true;
    g_bQuitting = 1;
    return true;
}

bool SaveIronManCareerOnClose() {
    if (!s_bIronManCloseRequested) {
        return false;
    }
    s_bIronManCloseRequested = false;
    // A fight the close cut short is in the save made as it started; the state it was left in is not saved.
    if (g_ironManFight.kind == IMF_None) {
        // No "Game saved." box: the game is closing.
        SaveIronManCareer(false);
    }
    g_lastAutoSave = AUTOSAVE_Quit;
    return true;
}

void SetIronManForcedLoss() {
    s_bIronManForcedLoss = true;
}

void TakeRankForAttack(int nation) {
    if (nation >= NAT_Spanish && nation <= NAT_Dutch && (unsigned char)g_player.promotions[nation] != R_None) {
        g_player.promotions[nation]--;
    }
}

bool HasHavenCaptainGrudge(int cityIndex) {
    // The resident captain is SpeakToPirateCaptain's: the last top pirate still at large based here. The Challenge
    // Pack's helper took the first one based here, at large or not.
    int captain = -1;
    for (int pirate = 1; pirate < TOP_PIRATE_COUNT; ++pirate) {
        if (g_topPirates[pirate].goldPlundered != 0 && g_topPirates[pirate].baseCity == cityIndex) {
            captain = pirate;
        }
    }
    return captain != -1 && (g_topPirates[captain].flags & TPF_PlayerGotTreasure) != 0;
}

int GetAgingYears(int elapsedYears) {
    if (g_agingPercent >= AGING_PERCENT_DEFAULT) {
        return elapsedYears;
    }
    // From the game's clock rather than the whole years, so the slower age grows as smoothly as the real one.
    return (int)((long long)g_elapsedGameTicks * g_agingPercent / 100 / TICKS_PER_YEAR);
}

// The reformed crew (g_bReformedCrewHappiness). A man wants paying for his time at sea: for each level of happiness,
// (difficulty + 4) gold pieces a month, which is what his share of the purse is measured against. His patience runs
// out with the months: with a full patience left (at 22 months, for a crew without instruments) the pay is weighed as
// it is, before that more kindly, after it less, and at the patience's end (66 months, 6 more per level of musical
// instrument) no purse keeps him at sea. A new crew is content for its first months. The balance is the Challenge
// Pack's (Adam Milazzo's), which also counted the voyage in the division's share and morale.
static const int s_crewPatienceMonths = 66;
static const int s_patiencePerInstrument = 6;
static const int s_patienceScaleMonths = 44;     // the patience left at which the pay is weighed as it is
static const int s_honeymoonMonths = 4;          // a new crew is happy this long
static const int s_firstVoyageMonths = 24;       // until then the months count for less: a quarter of those left off
static const int s_divisionMoralePerPay = 6;     // the morale a division leaves per gold piece a man a month

// The pay the crew asks per month at sea, per man and level of happiness.
static int GetCrewMonthlyPay() {
    return g_difficulty + 4;
}

int GetReformedCrewHappiness() {
    int months = g_player.weariness;
    if (months <= s_honeymoonMonths) {
        return 4;
    }
    if (months < s_firstVoyageMonths) {
        months -= (s_firstVoyageMonths - months) / 4;
    }
    int patience = s_crewPatienceMonths + s_patiencePerInstrument * (unsigned char)g_player.specialItems[IT_Instrument]
                   - months;
    if (patience <= 0) {
        return 0;
    }
    // Each man's share of the purse, as the original weighs it: a cook makes the crew count as one man more, without
    // him as twenty.
    long long share = (g_player.stock[GT_Gold] + 500) / (g_player.crew + ((g_player.specialists & SP_Cook) ? 1 : 20));
    long long happiness = share * patience / ((long long)GetCrewMonthlyPay() * months * s_patienceScaleMonths);
    if (happiness < 0) {
        return 0;
    }
    return happiness > 4 ? 4 : (int)happiness;
}

// The pay a division gives each man for each month of the voyage, in units of the crew's monthly pay, rounded.
static int GetDivisionPayPerMonth() {
    int months = g_player.weariness > 1 ? g_player.weariness : 1;
    int crew = g_player.crew > 1 ? g_player.crew : 1;
    long long asked = (long long)GetCrewMonthlyPay() * months * crew;
    return (int)((g_player.stock[GT_Gold] + asked / 2) / asked);
}

int GetReformedShareStep() {
    return GetDivisionPayPerMonth();
}

int GetReformedDivisionMorale() {
    return (GetDivisionPayPerMonth() * s_divisionMoralePerPay + g_player.morale) / 2;
}
#endif
