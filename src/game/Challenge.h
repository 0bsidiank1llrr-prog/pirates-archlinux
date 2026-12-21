#ifndef GAME_CHALLENGE_H
#define GAME_CHALLENGE_H

#ifdef PIRATES_MODERN
// The Challenge Pack's mods (Adam Milazzo's byte patches of the 2005 exe, ChallengePack.exe), rebuilt as settings in
// Config.ini's [Challenge] group (platform/WinMain.cpp) and the options page's Challenge list. Each is off by default:
// the original's game. Not the original's: the modern build defines them.

// How fast the effects of age come on, in percent of the original's rate ([Challenge] AgingRate). The years shown
// still count at the full rate; the health level (GetAgeLevel: duels, retirement) comes from the slower age. 75 is
// the Challenge Pack's Slower Aging, 0 never ages.
enum {
    AGING_PERCENT_DEFAULT = 100,
    AGING_PERCENT_SLOWER = 75,
    AGING_PERCENT_SLOW = 50,
    AGING_PERCENT_SLOWEST = 25,
    AGING_PERCENT_NONE = 0,
};
extern int g_agingPercent;
// Top pirates never strike their colours: the player has to board and duel them, as with the quest villains
// ([Challenge] TenaciousTopPirates).
extern bool g_bTenaciousTopPirates;
// The crew's happiness and the plunder division weigh the voyage's length, the difficulty and the instruments
// instead of the gold per man alone, so a crew cannot be kept at sea forever without a share ([Challenge]
// CrewHappiness).
extern bool g_bReformedCrewHappiness;
// The Challenge Pack's Minor Relations mod, one setting per part. Indian villages ([Challenge] IndianRelations): the
// chief and the trader want the Indian artifact and no ill will, and a negative Indian favour recovers by 1 a month,
// one month in four.
extern bool g_bIndianRelations;
// Jesuit missions ([Challenge] JesuitRelations): the abbot offers nothing without the Jesuit artifact, and only the
// Sacred Relic gets a wanted player the amnesty offer (the Golden Cross gets the refugees).
extern bool g_bJesuitRelations;
// Pirate havens ([Challenge] PirateHavenRelations): the haven's captain, merchant, shipwright and tavern turn away a
// player in poor favour with the pirates (below -1), the merchant and shipwright also one whose treasure the resident
// captain has dug up, and the captain offers his raid only at a favour of 8 or more. A negative favour with the
// pirates recovers by 1 a month, one month in four.
extern bool g_bPirateHavenRelations;
enum {
    HAVEN_HOSTILE_FAVOR_BELOW = -1,  // the pirates' favour below which a haven turns the player away
    HAVEN_RAID_FAVOR = 8,            // the pirates' favour from which the haven's captain offers a raid
};
// Disguises on foot ([Challenge] DisguisesOnFoot): a landing party's disguise counts 4 favour with the town per level
// when it decides whether the batteries open fire.
extern bool g_bDisguisesOnFoot;
enum {
    DISGUISE_FAVOR_PER_LEVEL = 4,
};
// How many times the original's speed a cannonball flies in the sea battle ([Challenge] ShotSpeed), taken when the
// battle begins. The fast ball keeps the original's spread and arc over the same distance and hits the first hull its
// path crosses, so a ship can no longer sail out of a broadside's way. The Challenge Pack's Realistic Cannonball
// Speed was 10 times, with extra hull damage from the other hits; that part is left out.
enum {
    SHOT_SPEED_ORIGINAL = 1,
    SHOT_SPEED_FAST = 3,
    SHOT_SPEED_FASTER = 5,
    SHOT_SPEED_FASTEST = 10,
};
extern int g_shotSpeedMultiplier;
// Settings of our own, in the Challenge Pack's spirit. Promotions: how many times the original's favour a promotion
// needs ([Challenge] PromotionDifficulty), the governor's requirement and the favour that brings the unasked letter of
// marque alike.
enum {
    PROMOTION_DIFFICULTY_ORIGINAL = 1,
    PROMOTION_DIFFICULTY_HARD = 2,
    PROMOTION_DIFFICULTY_HARDER = 4,
    PROMOTION_DIFFICULTY_HARDEST = 8,
};
extern int g_promotionDifficulty;
// A promotion spends the nation's favour ([Challenge] ResetFavorOnPromotion): after it, and after the estate the
// governor makes of what is left over, a favour above 0 goes back to 0, so the next rank's whole requirement has to
// be earned again.
extern bool g_bResetFavorOnPromotion;
// The favour the player has with a governor's own town (the daughter rescued, the earlier promotions there) no longer
// counts towards a promotion ([Challenge] NoGovernorDiscount).
extern bool g_bNoGovernorDiscount;
// An attack that angers a European nation (AdjustFavorAfterAttack) leaves its favour below 0, at most minus the
// attack's favour points: a price on the player's head ([Challenge] AttackMakesWanted).
extern bool g_bAttackMakesWanted;
// Attacks on a European nation cost a rank with it, a letter of marque included ([Challenge] AttackCostsRank): never
// (0, the original), for sacking one of its towns (1), or for every attack that angers it (2). Only a nation whose
// rank the player holds can take one: privateering against the enemies of his patrons costs nothing.
enum {
    ATTACK_RANK_OFF = 0,
    ATTACK_RANK_TOWNS = 1,
    ATTACK_RANK_EVERY = 2,
};
extern int g_attackRankCost;
// Takes a rank with the nation for an attack on it (g_attackRankCost): the European nations only.
void TakeRankForAttack(int nation);
// Wars never end in a truce by themselves (the monthly update); a peace proposal a governor sends with the player's
// escort still makes peace ([Challenge] EndlessWars).
extern bool g_bEndlessWars;
// The original's Spanish merchants' refusal of "heretics" for every European nation's merchants ([Challenge]
// EnemyMerchantsRefuse): a nation at war with the player's own refuses as Spain does, and any nation refuses a player
// it is hostile to, unless the disguise makes up for it.
extern bool g_bEnemyMerchantsRefuse;
// Iron-man: a career that cannot be reloaded after a mistake. Whether a career is Iron-man is decided when it starts
// (StartIronManCareer, from g_bIronManNewCareers, [Challenge] IronMan) and travels with its saves (game/SaveGame.cpp's
// extension); changing the setting never changes a running career. Each career has its own save,
// g_ironManSaveName ("ironman_<captain>_<8 hex digits>", chosen as it starts), written on arrival in port (in place of
// "arrival"), as a fight starts, after it and on quitting; there is no battle save, no load or save in the game (the
// Files tab and the quick keys) and no Abandon Game. The Challenge Pack's Iron-man Mod did some of this for every
// game; its quit wrote "quit" and it ignored the window's close.
enum {
    IRON_MAN_SAVE_NAME_SIZE = 64,
    IRON_MAN_CAPTAIN_NAME_LENGTH = 24,  // the most of the captain's name the save's name keeps
};
extern bool g_bIronManNewCareers;
extern bool g_bIronManCareer;
extern char g_ironManSaveName[IRON_MAN_SAVE_NAME_SIZE];
extern const char g_ironManSavePrefix[];  // "ironman_": the load page lists the saves named so

// A fight in progress (eIronManFight, the ship or city it is against, and its scenes decided so far). The career is
// saved as the fight starts, and each scene's start and result are written into that save's fight chunk
// (PatchIronManFightInSave). Loading a save with a fight replays it from its start through the game's own code
// (ResolveIronManFight, sailing/SailingLoop.cpp): a decided scene returns its result at once, a scene that had started
// and was cut short by a close is lost (a sea battle as a sunk flagship; a duel, land battle or sneak with all of the
// player's men), and what follows (a ransom, a duel after a won battle, a prison) is played again. The sea battle's
// result is a full save instead, as the battle changes the ships. A sneak's crew slot holds where it led
// (g_sneakDestination).
// The prison has its own: a save as each of its choices (the bribe, the window) and stretches comes up, which loading
// resumes (ResumeIronManPrison, scene/MaroonAndPrison.cpp; target: the city, stage: ePrisonStage).
enum eIronManFight {
    IMF_None,
    IMF_SeaBattle,   // target: the ship fought (DoShipBattle's, after an escort takes its place)
    IMF_TownAttack,  // target: the city (ApproachTown's attack: the ramparts duel or the land battle)
    IMF_TownSneak,   // target: the city (ApproachTown's sneak)
    IMF_Hideout,     // Montalban's hideout (the landing party's land battle, then the duel)
    IMF_Prison,      // in prison (SpendTimeInPrison)
};
enum {
    IRON_MAN_MAX_SCENES = 4,
};
struct IronManFight {
    int kind;
    int target;
    int stage;     // the prison's ePrisonStage
    int scenes;    // the scenes decided
    int started;   // the next scene had started
    int results[IRON_MAN_MAX_SCENES];  // a duel's or land battle's wonLost, the sea battle's outcome, a sneak's return
    int crews[IRON_MAN_MAX_SCENES];    // the player's men after it
};
extern IronManFight g_ironManFight;
extern bool g_bIronManResolving;  // a loaded fight is being replayed
// The sailing loop is running (its window close saves: RequestIronManClose).
extern bool g_bIronManSailing;
// EnterPort turned the fleet about for the town visit: a save made in the town turns it back, so that it is the
// arrival save's state (loading one replays the arrival).
extern bool g_bIronManHeadingsTurned;

// Scenes in which a window close is the original's (it saves nothing): a town visit, a sea battle, a duel, a land
// battle, a sneak, the prison. Anywhere else in the sailing loop, at sea, ashore or at one of its message boxes, a
// close is the options page's Quit with saving (unless a fight or the prison is noted: its save stands).
// A scene directly in a fight (not inside another of its scenes) is one of the fight's scenes: Replay, then Started
// and Result when it is played.
enum eIronManReplay {
    IRP_Play,      // play the scene
    IRP_Recorded,  // the replay of a decided scene: *result and *crew are its
    IRP_Lost,      // the replay of a scene a close cut short, or the prison's sneak: lose it at once
};
struct IronManScene {
    IronManScene();
    ~IronManScene();
    int Replay(int* result, int* crew);
    void Started();
    // bFullSave: the career saved as it stands (the sea battle), else the result written into the fight's save.
    void Result(int result, int crew, bool bFullSave);
    bool IsFightScene() const;
    int m_outerDepth;
};
// A fight, from where it starts to where its caller's code for it ends. In an Iron-man career, outside another fight
// and not quitting: notes the fight and saves. At the end the fight is cleared and the career saved, unless the game
// is quitting: then the fight's save (with its decided scenes) stands, and the close does not save over it.
struct IronManFightGuard {
    IronManFightGuard(int kind, int target);
    ~IronManFightGuard();
    // The ship fought, once an escort has taken the attacked ship's place.
    void SetTarget(int target);
    // Ends the fight before the guard's scope does (what follows is not part of it).
    void End();
    bool m_bOwner;
};
// The prison's saves (scene/MaroonAndPrison.cpp): one as a stage comes up, and the prison cleared as it ends.
void SaveIronManPrison(int cityIndex, int stage);
void EndIronManPrison();

// The Minor Relations refusals.
extern const char g_textIndianNoHelp[];
extern const char g_textIndianNoRisk[];
extern const char g_textIndianCruel[];
extern const char g_textAbbotNoHelp[];
extern const char g_textPirateHunter[];
extern const char g_textHavenPlunder[];
extern const char g_textCaptainGrudge[];
// EnemyMerchantsRefuse's refusals: the enemy of the merchant's King, and a villain in bad standing.
extern const char g_textMerchantEnemy[];
extern const char g_textMerchantVillain[];

// The elapsed years the effects of age are taken from, at g_agingPercent of the real rate.
int GetAgingYears(int elapsedYears);
// The Challenge Pack's crew formulas (g_bReformedCrewHappiness): the happiness level (0 to 4), the division's
// share-text step and the morale the division leaves.
int GetReformedCrewHappiness();
int GetReformedShareStep();
int GetReformedDivisionMorale();
// Whether the haven's resident top pirate holds a grudge: the player dug up his treasure (g_bPirateHavenRelations).
bool HasHavenCaptainGrudge(int cityIndex);
// A career starts (PlayCareer): Iron-man or not, by the setting, and an Iron-man career's save name; no fight.
void StartIronManCareer();
// Writes the Iron-man career's save.
bool SaveIronManCareer(bool bShowFeedbackMessage);
// The window procedure's WM_CLOSE: in an Iron-man career in the sailing loop outside its scenes (IronManScene), notes
// the request, sets g_bQuitting so the game unwinds as from Quit, and returns true (the close is the game's to
// finish); otherwise false.
bool RequestIronManClose();
// Where the game picks a close request up (the sailing loop after its input and as it ends, the pause menu as it
// closes): saves the career as Quit does, unless a fight is left undecided. True when there was a request.
bool SaveIronManCareerOnClose();
// The prison's resumed sneak (a close cut it short) is lost at once: set before it, taken by IronManScene::Replay.
void SetIronManForcedLoss();
// ResolveIronManFight: the replay starts.
void BeginIronManReplay();
#endif

#endif
