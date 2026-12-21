# Lane: town (handoff)

The town's people and places: the tavern, the governor and the leaders, the merchant, the shipwright, the town
scene. u003 (`src/town/TownGossip`, the tavern's helpers and the bartender's gossip) was written in wave 2 without
a handoff; its source and header are the reference for the tavern's slots and commands.

## u004 `src/town/Tavern` (2026-11-13, wave 3)

**State:** 1 function claimed, open (0 identical / 0 match / 0 inlined / 1 open / 0 not written).

- `VisitTavern` (6f60, 13930 bytes, the whole unit): open, sim 0.386, 3697 / 3710 instructions. Every difference
  read and explained, none behavioural that I know of:
  - `-OutputSoundRemarksF`, `-INT_008ecd78`: the original inlines `FUN_00489130` (stop a sound: audio-manager ready
    check, else a 0x1f command); ours calls it (`StopDialogSounds`).
  - `+GetRoughDistanceBetweenCities` (inlined twice in the original: treasure fleet, pirate hideout),
    `+VillainKind`, `+PostTavernMusic` (file-static helpers the original has inline), `+1AudioCommand` (ours calls
    the compiler's `~AudioCommand`; the original's is inline).
  - consts `+0x28000 +0x190 +0xffffdfff +0xfffffdff +0x27c +0x292`: the original has the same values as memory-
    operand immediates or LEA displacements, which the gate does not list; `+0x1170`: cl unrolled the
    treasure-fleet flag loop by 4.

**Edges:** the dispatch range is right: 6f60..a5c9 is one function, nothing else in it. The duel's options object
is destroyed by the compiler-generated `~DuelOptions` at a610 (u005's range, first function there).

**What it is:** the tavern loop. Each turn: click regions for the four people and the door, the evening's news
from the last log event, `ChooseTavernPerson`, then the bartender (gossip, a delivery mission's ship, the villain
hiding in the back and the duel with him, villains on their way or seen), the barmaid (eight rumours in a
`rand() % 8` loop, or the captain of the guard and his duel), the recruits, the mysterious traveler (treasure map
pieces, a city's details, the family news that starts the Raymondo quest, the trinket seller), or the door.
Both duels can end the visit (prison or a lost duel with the captain).

**Header changes outside town/Tavern.h:**
- `town/TownScene.h`: `FUN_00488d90`'s a4 / a5 are ints (pushed 1 and -1; u002's `proto` row said so).
- `ui/MessageBox.h`: the two `stringint_map*` parameters to `void*` (raced with another worker making the same
  fix; their comment is the one there).
- `duel/Duel.h`: `#include "core/String.h"` (u012 / u010 added `DuelOptions` at the same time; I use theirs).
- `pirates.vcxproj`: `src\town\Tavern.cpp`.
- buildcheck town/Tavern.h, town/TownScene.h: the failures (GameState, MonthlyUpdate, SaveGame, TownGossip ...)
  are the consolidation's in-flight renames (`struct1_setF`, `stringp::pssStr`, `UnkCameraController` now in
  render/Wake.h); none names a declaration of mine.

**For the consolidation (blocks in town/Tavern.h):**
- `FUN_00406f60()` stays declared for game/GameState.cpp, which calls the tavern without the city; it must call
  `VisitTavern(cityIndex)` (54a0 pushes ESI, the city). TODO(handoff) on the line.
- `FUN_00444e10(const char* caption, int shipIndex, int mode)`: u029's StatusScreen.h dropped it; it is the ship
  card (text EAX, ship ECX, one stack argument).
- `SortTopPirates()`: scene/PirateCaptainEncounter.h and quest/VillainQuests.h both declare `g_topPiratePortraits`
  (4d4658 `SceneModel[10]` vs 325574 `const char*[10]`) and cannot be included together; one must be renamed.
- Globals for game/GameGlobals.h: the screen stack, the tavern cursor and recruit result, the town scene's text /
  animation / camera model, three sound handles, `g_unkTownSceneArg`, `g_unkSceneWaitMode`,
  `g_unkMessageBoxAnchor`, `g_bUnkAudioDisabled`.
- File statics that duplicate helpers elsewhere: `TavernRandomBelow` (GameState `RandomBelow`, CityEconomy
  `CityRandomBelow`), `TavernPushScreen` / `TavernPopScreen` (menu/IntroScene.h `PushScreenState`, CityQueries,
  GameState; mine also sets the camera controller's mode 10, which every pop here does), `DuelSceneModel`
  (TownGossip's `TavernSceneModel`).
- Casts left because changing the provisional header would break written files: `UnkPlaySound1`'s first argument
  is a sound handle pointer (passed as `(int)&g_unkDialogSound1`; CityQueries passes `(int)` too); the message
  box's idle callback is `void*` (`(void*)FUN_00484bd0`, as everywhere).
- `DuelOptions` (duel/Duel.h, u010 / u012): from the tavern, +0x0C (`villain`) holds the mission type
  (MT_ApprehendCriminal / MT_DefeatRaymondo / MT_DefeatMontalban), +0x10 (`unk10`) the special item the criminal
  offers, +0x14 (`unk14`) is read back after a won duel (1: the bribe was taken), +0x18 (`unk18`) the city.

**Engine / library code in the range:** none.

**Bugs fixed:** none. **Oddities left alone:**
- A criminal's initial: the text's `@CHAR` is `missionIndex % 26 + 'A'`, the "on his way here" log event's arg3
  is `villainShip % 26 + 'A'`, the other two log events (and TownGossip's) pass 0. The log shows a different
  letter (or none) than the bartender said. Not clearly one intent, so not fixed.
- The barmaid's pirate-hideout rumour sets the ship to describe back to -1.
- The traveler's news picks up to 100 random cities; if all are known or invisible it tells about the last one.
- The trinket price `(GetCityProsperity / 10 + 5) * (difficulty + 2) * 50`, x3 for the second level.
- "a eager band" is in the shipped text.

**Names unsure:** the animation and picture enums, and every `g_unk*` above (checks/provisional_names.tsv).

**Next in this lane:** u005 `town/TownLeaders` starts with a610, which is `~DuelOptions` (compiler-generated: give
it a names row, do not transcribe it). TownGossip.cpp must move to `g_struct1.SetText` / `AppendText` (it calls
the removed `struct1_setF` / `struct1_appendF`).

## u005 `src/town/TownLeaders` (2026-11-13, wave 3)

**State:** 6 claimed: 0 identical / 2 match / 2 inlined / 2 open / 1 not written (`SpeakToLeader`). a610 is
`~DuelOptions` (u004's names row; not transcribed).

- `ReceiveGiftFromDaughter` (be00): open, 670/670 instructions, only inlining: the original inlines
  `GetClosestCityMission(-1, ...)` (the `-g_cityLocations` is its loop end) and, once, `StopTownDialogSounds` (the
  three FUN_00489130 and their handles).
- `SpeakToPirateCaptain` (a670): open, only inlining: the original inlines `FUN_004a2080` (the music start: the
  AudioCommand copy and post, `-0xbf800000`, `INT_008ed510`, `g_bUnkAudioDisabled`) and `GetRoughDistanceBetweenCities`;
  cl unrolls the 9-pirate loop (the `g_topPirates+..` items; `-g_oldEventLog` is its end address).
- `SpeakToLeader` (c730): **not written.** It does not end at d3f5: Ghidra cut it into u006's 13 "functions"
  (d400..fde5 are its continuation, reached by jumps; dd82 calls `ReceiveGiftFromDaughter`). After dispatching to the
  four leaders here (city type 4 / 7, nation 6 / 5, nothing for other nations above 3) the whole of c730..fde5 (about
  14 KB) is the governor's visit: the daughter's return from Mendoza, the wars and treaties, the nearest enemy city,
  letters of marque, promotions, the daughter. It is unit u006 (`town/Governor`) plus d3f5 bytes of mine; the
  declaration stays in town/TownLeaders.h with a TODO. Write it as one unit with `build/prep/u005` (c730..d3f5) and
  `build/prep/u006`.

**What it is:** each leader is seen once until CF_VisitedRecently is cleared; an offer picks among the nearest
colony of each colonial nation within 154 that has a port (`ListNearbyColonies`). The pirate captain (the haven's
top pirate, or the first mate): a raid (`MT_PiratesAttackTown`) or the rank taunt. The mayor: a new governor for the
poorest city of the nation among the 44 major ones (escorted through an enemy's waters), or seedlings. The abbot:
the Raymondo news, refugees, or amnesty where the nearest city's nation has a price on the player's head. The chief:
a war-canoe raid. The daughter: relative news, Montalban or a lost-city map (beauty 2), scoreLevel + 1 special items
(beauty 1, or 2 falling through), or a criminal and his reward (beauty 0, or when items run out).

**Header changes outside town/TownLeaders.h:**
- `town/TownScene.h`: `FUN_004890c0(int* sound)` (posts command 0x1e; no .cpp called it); the `UnkPlaySound1` int
  forwarder's TODO now names CityQueries.cpp (Tavern.cpp passes pointers).
- `scene/PirateCaptainEncounter.h`: `PIRATE_CAPTAIN_ANIM_SPEAK = 1`; `TOP_PIRATE_COUNT` moved here from
  PirateCaptainEncounter.cpp and Tavern.cpp (both defined it: a unity-build clash).
- `ui/MessageBox.h`: `eMessagePicture` (`PIC_*`, was Tavern.cpp's `eTavernPicture`; + `PIC_MONTALBAN` 657);
  `FUN_0042f7d0(int picture, int a2)`.
- `quest/TreasureMaps.h`: `MAP_QUEST_MISSING_PIECES` (was Tavern.cpp's).
- `quest/DeliveryMissions.h`: `FUN_0044ea50` returns `eNation` (a random nation at war with the argument).
- `ui/MapScreen.h`: dropped its `MAP_HEIGHT` (game/GameState.h has it now; Tavern.cpp includes both), includes
  game/GameState.h.
- `town/Tavern.h` / `Tavern.cpp`: the screen push / pop use GameState.h's `PushScreenState` / `PopScreenState`
  (`TavernPopScreen` keeps the camera mode); dropped the `SortTopPirates` and `g_screen*` stand-ins (it includes
  scene/PirateCaptainEncounter.h now that the portrait names no longer clash); `UnkPlaySound1(&g_unkDialogSound1, ...)`.
  Gate unchanged (the same open list as u004's).
- `pirates.vcxproj`: `src\town\TownLeaders.cpp`.
- buildcheck: town/TownLeaders.h, town/Tavern.h, scene/PirateCaptainEncounter.h, quest/TreasureMaps.h,
  quest/DeliveryMissions.h, ui/MapScreen.h pass; town/TownScene.h and ui/MessageBox.h fail only in
  game/SaveGame.cpp (consolidation in flight) and sailing/MoveShip.cpp (`FUN_00466f00` etc., in progress).

**For the consolidation (block in town/TownLeaders.h):** `g_leaderSceneAnimation` (322734), `g_unkDialogSound3`
(4c733c), `g_unkDialogSound4` (4c7340) for GameGlobals.h; `StopTownDialogSounds()` (a8020; Ghidra calls it a folded
EARS symbol) for audio/TimeOfDayAudio.h. Still from town/Tavern.h's block: `g_unkMessageBoxAnchor`,
`g_unkSceneWaitMode`, `FUN_00444e10`. The boxes' callbacks are still passed as `(void*)` (MessageBox.h's type).

**Engine / library code in the range:** none (a610 is compiler-generated).

**Bugs fixed:** none. **Oddities left alone:**
- Pirate captain: with no colony in reach the "My men have gambled away..." text is set and never shown; the scene
  opens and closes.
- Pirate captain: the stolen-treasure line replaces the rank line (SetText), the next line is appended to it.
- Daughter: scoreLevel is clamped to 9 for the item count, so 10 different items are wanted from 8 kinds; from
  scoreLevel 8 (and whenever fewer kinds are left below level 2) the item offer always gives way to the criminal.
- Daughter: anything but "What else have you got?" (Escape too) takes the item shown.
- Mayor: `DescribeNearbyDeliveryMission`'s text is overwritten unread.

**Names unsure:** `DrawLeaderScene`, `g_leaderSceneAnimation`, the leader and daughter animation enums,
`g_unkDialogSound3/4`, `StopTownDialogSounds`, `PIRATE_CAPTAIN_ANIM_SPEAK`, `PIC_MONTALBAN`
(checks/provisional_names.tsv). FUN_00486990 / FUN_00487850 (begin / end of the leader's scene) and FUN_004874e0
(draw it) are u060's and left as FUN.

**Next in this lane:** `SpeakToLeader` + u006 as one unit (above). `build/prep/u005/disasm_u005.py rva:len` is a
capstone dump of the GOG exe for callees outside the corpus.

## u005 c730 + u006 `src/town/Governor` (2026-11-13, wave 3)

**State:** 1 function claimed (`SpeakToLeader`, c730), written whole (c730..fde5, nothing left out); gate verdict open
and meaningless for now: Ghidra's c730 is only the first 3270 bytes (915 instructions vs our ~3300), so the gate
compares against a fragment. Fix the function's bounds in the Ghidra project (c730 ends at fde5) and re-run.

**Edges:** c730..fde5 is one function. u006's 13 "functions" are its code: d400 / d408 (letter of marque), d5f1
(promotion), d7b5 (estate), d876 (nearest enemy city, brig / trader), dd82 (fencing master, the daughter, the ball,
jewelry, fiance, Mendoza, gifts, proposal), f4ff (Mendoza rescue, reached from c853), f75a / f78d (the nation's
errand), fc32 / fc36 (two 4-byte loads of the farewell mode and the city offset, not stubs), fc3a (farewell), fdda
(epilogue). fde8 is the war list's jump table. u006 is not a unit. It is in its own file because the governor is
the bulk; `ReceiveGiftFromDaughter` stays in TownLeaders.cpp (written, in a670..c730).

**Header and tree changes outside town/Governor.h:**
- `town/TownLeaders.h`: `SpeakToLeader` moved to Governor.h (void: callers ignore EAX); `eDaughterAnimation` moved
  here from TownLeaders.cpp and extended (Governor.cpp uses it; a unity build cannot have it twice).
- `game/GameTypes.h`: `CF_UnkDeclinedMarriage` (0x4000); `CF_UnkDaughterDanceSomething` renamed `CF_MarriedDaughter`
  everywhere (set with GF_Married; GameState's sack tests it).
- `game/GameGlobals.h`: the town lane's after-consolidation globals moved in (g_tavernRecruitResult,
  g_leaderSceneAnimation, g_unkTownSceneText(Set), g_townSceneAnimation, g_unkTownCameraModel, g_bUnkWeddingSeen,
  g_unkAmbientSound, g_unkDialogSound1..4, g_unkSceneWaitMode, g_bUnkAudioDisabled). The blocks in Tavern.h,
  TownLeaders.h and Governor.h are gone.
- `audio/TimeOfDayAudio.h`: `StopTownDialogSounds()` (a8020) replaces the provisional EARS comment line.
- `town/Tavern.h`: `FUN_00406f60` and `FUN_00444e10` dropped. game/GameState.cpp now calls `VisitTavern(cityIndex)`
  and includes town/Governor.h; Tavern.cpp / TownLeaders.cpp call `ShowShipRouteOnMap` (ui/MapScreen.h, the same
  44e10) with SRK_* for the old 0 / 1 / 3. Tavern.cpp: `TavernRandomBelow` -> `rand1`, model casts dropped.
- `quest/DeliveryMissions.h`: the `FUN_0044ea50` forwarder dropped (TownLeaders.cpp, MonthlyUpdate.cpp call
  `PickNationAtWarWith`). `scene/PlunderScene.h`: `FUN_004842d0(const char*, int)`. `ui/MessageBox.h`: `PIC_MENDOZA`.
- `pirates.vcxproj`: `src\town\Governor.cpp`.
- Governor.cpp uses the scene lane's new scene/TownInterior.h names (`BeginTownScene`, `EndTownScene`,
  `RedressTownScenePlayer` = 83b70, which replaced `UnkShowPromotion` while I worked); the gate shows
  `-FUN_00482e60` until those names get their names rows.
- Left: town/TownScene.h's int `UnkPlaySound1` forwarder (CityQueries passes `g_unkHunterGoneCue`, a char array,
  as the handle: its type needs looking at first).

**Engine / library code in the range:** none.

**Bugs fixed:** the blockade brig's fields written to `g_ships[-1]` when SpawnShip finds no slot (NOTES). **Left
alone** (NOTES has the evidence): an unaffordable letter of marque is never shown; promotion box skipped on negative
gold; rank 0 with favor >= 3 goes to rank 2 in one visit; one slot shared by "praised" and the gift's result gates
the nation's errand; DescribeNearbyDeliveryMission's text overwritten (also the mayor's). The previous worker's
daughter item clamp is unreachable (levels are 0..5), and the pirate captain's silence matches every leader's.

**Names unsure:** the governor and daughter animation names, g_bUnkWeddingSeen, CF_UnkDeclinedMarriage, PIC_MENDOZA
(checks/provisional_names.tsv; checks/names/u006.tsv).

**Next in this lane:** fix c730's bounds in Ghidra and gate SpeakToLeader for real; then the merchant / shipwright
units (town/MerchantAndLoot, town/Shipwright are still provisional). TownGossip.cpp is now the lane's to move to the
current core calls if anything there still uses the old ones.

## Governor gated whole; u007 `src/town/TownMenu` (2026-11-13, wave 3)

**SpeakToLeader (c730):** open, sim 0.363, 3303 / 3712 instructions, now against the whole function. Every
difference read (NOTES 2026-11-13 "town/Governor gated whole"): all callees accounted for by name and count. The
-409 is inlining: StopTownDialogSounds at 34 of 36 sites (FUN_00489130 inside it inlined in turn at four: that is
-OutputSoundRemarksF -FUN_004985e0 -FUN_004a14b0 -g_emptyStr -DAT_008e67b4 -INT_008ecd78), the wedding's
FUN_00488d90 (-CHAR_00h_008e8eff), GetRoughDistanceBetweenCities twice; ours has two more boxes because cl
cross-jumped two identical box tails. `+0xffffff06`: the letter's `cost -= favor * 250` compiled as `* -250`;
`+0xfffdffff +0xfffeffff` are memory-operand immediates in the original. Nothing untranscribed.

**Governor candidates settled:** estate box without the sound stop: fixed under PIRATES_BUGFIX. Unaffordable letter
never shown: an explicit guard, left. Promotion box skipped on negative gold: the same guard with cost 0, left (no
written spend makes gold negative). Rank 0 with favour >= 3 promoted to 2 in one visit: a rule, left.

**u007 state:** 11 claimed: 0 identical / 4 match / 2 inlined / 5 open / 0 not written. The unit is the town menu,
so the file is town/TownMenu (units.tsv updated); town/MerchantAndLoot.h is now a forwarding header.
- `VisitTown` (10d30, 6.5 KB): open, 1260 / 1522; inlining only: FUN_00488d90 at nine music sites (with its
  OutputSoundRemarksF / ready test / AudioCommand post), PlayTownAmbience / StopTownAmbience; `-g_oldEventLog` is the
  top-pirate loop's end address; `+0x20000 +0x80000 +0x2000 +0xfffffffa` are memory-operand immediates there.
- `DivideLoot` (102a0): open only on `-0xae147ae1`: the original computes `gold - share * gold / 100` as
  `gold + share * gold / -100`'s magic; same value.
- `BuildTownCardScene` (108a0): open: SceneModel's inline constructor (the original inlines it into bdca0 =
  SceneModel::Load; ours calls the out-of-line one, baa30) and NiRefObject's object count.
- `DrawTownCardScene` (10a90): open: the original inlines SceneModel::FUN_004bc950 (the bf9c0 call).
- `ShowTownCard` (10c50): open only on `+0xfffffff8` (the String header, an LEA displacement in the original).
- match: WillCityTradeWithPlayer, CanCityBuyPlayerGoods, PrepareTownCard, PushTownScreenState. inlined:
  VisitMerchant, VisitShipwright (the ambience posts).

**Edges:** fe00..12766 is all town menu; 12770.. is u008's. The shipwright's object (VisitShipwrightCore d5a50,
FUN_004d5b90) is in render/ShipShaders (u095's range) and the trade screen (FUN_004dcf20 / dd090) in town/TradeScreen.

**Header and tree changes outside town/TownMenu.h:**
- `town/TownScene.h`: PlayTownAmbience / StopTownAmbience (+ eTownAmbience; defined in TownMenu.cpp), includes
  audio/AudioManager.h and game/GameGlobals.h (another worker's QueueMusicIfIdle there needs them too);
  `FUN_00488fc0(int* sound, int, float)`.
- `audio/SoundStreams.h`: `#undef YES / NO` after <mss.h> (Miles's macros broke NiTexture.h for every file that
  included AudioManager.h first: ShipBattleCore, CityQueries, Duel, AudioManager.cpp).
- `game/GameGlobals.h`: g_unkAmbientSound -> `SoundGroup* g_townAmbience`; added g_unkMerchantSound,
  g_unkLeaderSceneAnim / PrevAnim, g_unkTradeSceneFloat, g_pFlagModel; g_bUnkWeddingSeen -> g_bWeddingMusicPlaying
  (also Governor.cpp, names u006, provisional_names).
- `render/ShipShaders.h`: VisitShipwrightCore returns shipwright*.
- `scene/PlunderScene.h` / `scene/TownInterior.h`: the old FUN_004841b0 / 842d0 / 84bd0 declarations and the scene
  lane's forwarders removed; Governor, Tavern, TownLeaders, TownGossip call PlayTownSceneAnimation / SetTownSceneText
  / DrawTownScene (and Tavern SetTavernLighting) and include scene/TownInterior.h.
- `town/Tavern.cpp`: PostTavernMusic -> StopTownAmbience / PlayTownAmbience. FUN_00412710 -> PushTownScreenState in
  Tavern.cpp, Governor.cpp, game/GameState.cpp (which include town/TownMenu.h now).
- `pirates.vcxproj`: `src\town\TownMenu.cpp`. checks/claims/TownMenu.tsv, checks/names/u007.tsv.
- buildcheck: town/TownMenu.h, scene/TownInterior.h, town/MerchantAndLoot.h pass; town/TownScene.h,
  audio/SoundStreams.h, game/GameGlobals.h fail only in others' in-flight renames (g_unkHudModelVariant in
  LoadSaveMenu / PauseMenu / WinMain, FUN_004bb2d0 / bb3e0 in WinMain / MovieAndGamepad).

**Forwarders left:** town/MerchantAndLoot.h `FUN_00410d30` -> VisitTown, for sailing/FleetAndLandmarks.cpp (in
progress); drop the header when it includes town/TownMenu.h.

**Engine / library code in the range:** none.

**Bugs fixed (NOTES):** Governor's estate box now stops the dialog sounds; VisitTown restores the sea detail and
the landscape root before Divide the Plunder's jump back to restock. **Left alone:** the merchant's refusal and
WillCityTradeWithPlayer as they are (a disguise of level n only lifts the "no Spanish rank" test); VisitMerchant's
dead `g_windowHeight2 / 8` local (not transcribed).

**Names unsure:** g_unkMerchantSound, g_unkLeaderSceneAnim / PrevAnim, g_unkTradeSceneFloat, g_bWeddingMusicPlaying,
ShowTownCard's timeout values (TOWN_CARD_POLLED = 10 is pemf's "polled form" reading). g_bUnkAudioDisabled is
probably AudioManager::m_queueDisabled (NOTES).

**Next in this lane:** u096 `town/Shipwright`, not started: InteractWithShipwright (d6600, 6.7 KB) and 15 helpers
d8090..d93f0 (GetShipRepairCost, GetShipSalePrice, GetShipUpgradeCost, ...), about 11 KB; the shipwright object's
constructor / destructor (d5a50 VisitShipwrightCore, d5b90) sit in u095's range and belong with it. Seven files
each define their own 2^32 / 360 constant (ShipBattleCore, Input, FleetAndLandmarks, MoveShip, TownInterior,
MapScreen, TownMenu): one shared definition is due.

## u060 `town/TownScene` -> audio/GameAudio, core/TextWrap, render/HudPanel, game/EventLog (2026-11-13, wave 3)

**State:** 28 of the 34 written (89300 was already core/String's), plus u074's a8020: 1 identical / 16 match /
0 inlined / 12 open / 5 not written.
- audio/GameAudio (88840..89210, and u074's a8020): identical StopTownDialogSounds; match PlaySoundAtObject,
  QueuePlaySound3D, QueuePlayOrResume3D, QueuePlaySound3DAtModel, QueuePlayOrResume3DAtModel, QueuePlaySound3DAtNode,
  QueuePlayMusic, QueuePlayMusicIfIdle, QueueStopAllMusic, ForgetSound2D / 3D, ReleaseSound2D / 3D. Open, on
  inlining only: QueuePlaySound2D, QueuePlayOrResume2D, QueueStopMusic, QueueSetMusicVolume, QueueStopSound2D,
  QueueStopSound3D (the original inlines the AudioManager member's queued branch, the command and Post; ours calls
  the member: they become matches if those members go inline in AudioManager.h); OutputSoundRemarksF (only its group
  pointer 326088, s_gameAudioRemarkGroup, a file static the gate does not map).
- core/TextWrap: match TruncateTextToLine; open WordWrap (the original inlines one String::operator=, ours calls
  it), WordWrapToThreeLines (-alloca_probe +chkstk: the same stack probe under the other CRT name),
  TruncateTextToWidth (the original inlines string_trimEndChar and String::Delete; +0xffffff85 is the ellipsis
  pushed as a signed char).
- render/HudPanel: DrawDialogFrame, DrawHudPanel open: the original inlines DrawHudImage at all nine pieces.
- game/EventLog: AddOrUpdateOldEventLog match. core/String: `String(char c, int count)` (89280) match.
- **Not written:** the leader's scene: 86990 (begin: backdrop texture, floor and lights, the person's model by the
  city's kind, world lights, screen push), 87200 (draw), 874e0 (the animation state machine, then draw), 87850
  (end). Their FUN_ declarations stay in town/TownScene.h under a TODO; callers TownLeaders, TownMenu, TradeScreen.
  87990 is the deleting destructor of a class nothing constructs (vtable 308c68, one slot; clears +0x10; no code
  stores the vtable): not transcribed.

**Edges:** u060 is four things: the leader's scene (86990..879ef, stays town/TownScene), text wrapping
(879f0..881af), the nine-piece frames (881b0..887cf), the game's audio calls (88840..8927f). 89280 is a String
constructor, 89300 String::operator+= (already claimed in core/String).

**The audio calls (audio/GameAudio.h), read from the listing.** Each tests the audio system (virtual slot 6),
remarks "The audio manager has not been properly initialized yet" (with a stray 0 vararg) when it is down, and
queues. Old name -> new, and what changed:
- UnkPlaySound1(handle, unk4, unk5, script, volume, pan, fade) -> QueuePlaySound2D(script, volume, pan, unk4, handle,
  fadeIn, unk5): the old order put the register arguments first; the new one is the order its own remark prints.
  Every caller reordered; the int forwarder is gone.
- FUN_004889c0 -> QueuePlayOrResume2D; UnkAudio1 -> QueuePlaySound3D; FUN_00488b00 -> QueuePlayOrResume3D (orders were
  right). 88b80 / 88c30 / 88ce0 -> QueuePlaySound3DAtModel / QueuePlayOrResume3DAtModel (model in EDI) /
  QueuePlaySound3DAtNode (node in ESI); no callers in src yet.
- FUN_00488d90 / 88df0 -> QueuePlayMusic / QueuePlayMusicIfIdle(script, unk5, fadeTime, unk7, volume, pan, unk4, unk8,
  unk9). The old inline QueueMusicIfIdle(script) is QueuePlayMusicIfIdle(script, false, 1.0f, false, -1, -1, -1,
  NULL, -1) at its call sites.
- 88e50 QueueStopMusic(script, fade); 88ed0 QueueStopAllMusic(fade) (command 0x15); 88f40 QueueSetMusicVolume(handle,
  script, volume) (the old declaration had one int); 88fc0 / 89040 QueueStopSound2D / QueueStopSound3D(handle, script,
  fade). The battle passed the cannonball record as the handle and its script as the script: CannonBallSound is
  {Sound3D* sound, int script, int unk8} now and the calls pass &record.sound.
- 890c0 / 89130 / 891a0 / 89210 -> ForgetSound2D / ReleaseSound2D / ForgetSound3D / ReleaseSound3D (commands 0x1e..0x21;
  the 2D / 3D split is from the handles the callers pass, the dispatcher's cases are the same code).
- FUN_00488880 -> PlaySoundAtObject(name, object) (name in EDI): AudioManager::PlaySoundByName at the object's world
  translation.

**Inlining, measured:** 89130 is not inlined at most sites: 225 call sites in 41 functions, at most 9 inline copies
in the image. The "34 of 36" is StopTownDialogSounds in SpeakToLeader, and inside those copies 89130 stays a call at
32. So StopTownDialogSounds, QueuePlayMusic and QueuePlayMusicIfIdle are inline in GameAudio.h (claims kept; the gate
emits the copies), ReleaseSound2D is out of line. 88d90: 14 call sites in 8 functions, inline at VisitTown's nine.
Town lane, before -> after:
- SpeakToLeader open 0.363 3303/3712 -> open 0.484 3657/3712. Left: the wedding's QueuePlayMusic is a call in the
  original there (-FUN_00488d90; ours inlines it, +PlayMusic a0560) and the four inline ReleaseSound2D copies.
- ReceiveGiftFromDaughter open -> inlined (701/670).
- SpeakToPirateCaptain unchanged: needs audio/AudioControl's FUN_004a2080 inline (not in my range).
- SpeakToAbbot inlined -> open (-GetRoughDistanceBetweenCities) and SpeakToIndianChief inlined -> match: not from my
  headers (GetRoughDistanceBetweenCities' inlining changed meanwhile).
- VisitTavern, VisitTown not re-gated: audio/SoundStreams.h / SharedSoundData.h were mid-edit (type redefinitions)
  at the end of my run, and TownMenu.cpp already failed before I started (town/TradeScreen.h's shopData). Re-gate.

**Header and tree changes outside my files:**
- audio/AudioQueue.h: AC_ForgetSound / AC_ReleaseSound / AC_ForgetSoundB / AC_ReleaseSoundB -> AC_ForgetSound2D /
  AC_ReleaseSound2D / AC_ForgetSound3D / AC_ReleaseSound3D (textual in AudioQueue.cpp and AudioManager.cpp, whose
  PostSessionSoundCommand takes Sound2D** now). AudioManager.h: one comment's name.
- audio/TimeOfDayAudio.h: StopTownDialogSounds moved to audio/GameAudio.h.
- game/GameGlobals.h: `class Sound3D;`; Sound2D* for g_menuSelectSound, g_menuUnkSound, g_menuHighlightSound,
  g_unkMerchantSound, g_unkDialogSound1..4, g_unkTradeCoinSound and g_unkHunterGoneCue (was a char array; CityQueries
  passed `(int)g_unkHunterGoneCue` as the handle: it is a handle); Sound3D* g_unkReefSound. input/Input.h's
  duplicates the same; audio/AudioControl.h: g_musicSound, g_music2Sound, g_unkSound6 are Sound2D*.
- battle/ShipBattleCore.h: CannonBallSound's fields; battle/BattleShipMotion.h: BattleDebris::splashSound is Sound3D*.
- game/EventLog.h: AddOrUpdateOldEventLog (bool). core/String.h / .cpp: `BasicString(T c, int count)`.
- core/MathUtil.h: ANGLE_UNITS_PER_DEGREE (2^32 / 360), used in town/TownMenu.cpp, input/Input.cpp (its own
  definition removed), scene/TownInterior.cpp. Still with their own: battle/ShipBattleCore.cpp, duel/Duel.cpp,
  sailing/FleetAndLandmarks.cpp, sailing/MapCells.cpp, sailing/MoveShip.cpp, sailing/SailingRender.cpp,
  ui/MapScreen.cpp (lanes in progress).
- Calls renamed and reordered by script in about 45 files of every lane (exact textual changes; the scripts and their
  logs are in build/u060/: refactor_audio.py, fix_includes.py); audio/GameAudio.h, core/TextWrap.h,
  render/HudPanel.h, game/EventLog.h included where used, town/TownScene.h dropped where nothing of it is used.
  UnkDisplayMessage1 -> WordWrapToThreeLines, FUN_00487ce0 -> TruncateTextToLine, kHudPanel -> DrawHudPanel.
- game/CityQueries.cpp: QueueStopMusic(41, 0x3f800000) -> 1.0f (our transcription passed the float's bits as an int
  to a float parameter: a fade of 1065353216 seconds).
- pirates.vcxproj: src\audio\GameAudio.cpp, src\core\TextWrap.cpp, src\render\HudPanel.cpp. checks/units.tsv note.
- buildcheck at the end: the failures are the audio lane's headers mid-edit (SoundStreams.h(101)), CityQueries /
  MonthlyUpdate (FUN_004a2c20 / 4a2d50 renamed in audio/AudioControl.h by its worker), SceneModel.cpp,
  ShipShaders.cpp, FLandscape.cpp: none from my changes.

**Forwarders left:** none.

**Engine / library code in the range:** none.

**Bugs fixed:** none in the original. **Oddities left alone:** TruncateTextToWidth passes its width, in interface
units, to TruncateTextToLine, which takes characters (the first cut is by character count).

**Names unsure:** checks/provisional_names.tsv (the Queue* unk parameters and the 2D / 3D split, QueueStopAllMusic,
TruncateTextToLine, WordWrapToThreeLines, DrawHudPanel, s_gameAudioRemarkGroup, CannonBallSound.script);
checks/names/u060.tsv.

**Next in this lane:** the leader's scene (86990..87850) into town/TownScene.cpp: the flags at 4be9cc..4be9cf
(merchant, settlement, mission, village; GameGlobals has the last two), 4caae4 (g_sceneBackdrop), 4caae8 / 4caaec
(the person's models), 4e66ec (the backdrop texture, a NiPointer), g_unkSceneTriple / g_sceneSavedShadow, the world
lights stack 326814 / 326820 / 325d98 (TurnOnWorldLights / TurnOffWorldLights). Then re-gate VisitTavern, VisitTown.

## u060 the leader's scene `src/town/TownScene`; the sound-call audit (2026-11-13, wave 3)

**State:** 4 claimed: 0 identical / 2 match (UpdateLeaderScene, EndLeaderScene) / 0 inlined / 2 open / 0 not
written. 87990 (deleting destructor of a class nothing constructs, vtable 308c68) not transcribed, names row.
- `BeginLeaderScene` (86990): open, 634/672: `-string_delete +FUN_00412c90` (the settlement's String is destroyed
  out of line in the original, inline in ours; the merchant's the other way round), `+0xfffffff8` the String header
  as an LEA displacement. Behaviour read in full against the listing (the decompiler has the village / mission /
  settlement names and the settlement's register arguments wrong).
- `DrawLeaderSceneFrame` (87200): open: the original inlines OrbitCamera in the non-merchant branch (its
  SafeGetAxisAlignedDistance / GetAxisAlignedDistance / PlaceCamera and constants); ours calls it.

**The message-box callbacks (lead's question, settled from the listings):** ff9a (VisitMerchant) pushes 0 as drawScene
and 0x4874e0 as **onFrame**, so UpdateLeaderScene really takes the highlighted option (-1 none, 0 / 1 = sold /
bought, as the trade screen's own calls): TownMenu.cpp passed it as drawScene (stack garbage); now
`ShowMessageBox(..., NULL, UpdateLeaderScene, -1, 0, 0)`. The leaders' boxes push ae00 (DrawLeaderScene, no
argument) as drawScene: right; DrawLeaderScene is void now (its EAX was PlaceCamera's) and the cast is gone.
DrawTownScene / DrawTownSceneCharacters (scene/TownInterior, the scene lane's file, in progress) still return
unsigned int (g_sceneTimeMs) and are cast at Governor, Tavern, TownLeaders, CareerScreen, RetirementScreen: no
caller uses the value; the scene lane should make them void and the casts can go.

**Audit of u060's scripted sound-call change: every site, not a sample** (NOTES 2026-11-13 "audit of the game-side
sound calls"; tools `build/u060/audit_audio.py`, `cmdsites.py`; output `build/u060/audit_all.txt`). 223 source calls
in 41 files of every lane with sound calls, 187 paired automatically with the original's call and its resolved
arguments, the rest (inlined music commands, second Ghidra chunks, helpers) read by hand. The reorder itself:
**0 errors** (every non-default handle, volume, unk4 / unk5 checked: AudioControl's sea / land / hunter sounds,
LandingParty, ShipBattleCore's wreck / sinking (volume 80, unk5 the hull variant), Dance and SceneSounds' daughter
(unk5 in ESI), CityQueries' hunter cue, SailingRender, MaroonAndPrison, Tavern x4, the storm's 0.5 fade). The six
expanded `QueueMusicIfIdle(script)` sites (PlunderScene, MaroonAndPrison x3, MessageBox) match the inlined commands
field by field. The previous worker's two fixes are right. **Two transcription errors found (not the script's),
fixed:** TownMenu.cpp VisitTown arrival music `QueuePlayMusic(s_townMusic, 0, fade, 1, ...)` ->
`(s_townMusic, 1, fade, 0, ...)` (10f21: unk5 = 1, unk7 = 0); duel/DuelIntro.cpp ResumeDuelMusic's fade 1.0f -> 0.0f
(a6d9b pushes 0; SceneSounds' UpdateDuelSounds already had 0.0f).

Sample table (file, function, call rva, verdict; the full list is the output file):

| file | function | call | verdict |
|---|---|---|---|
| audio/AudioControl | StartSailingSounds | a26bf, a2731, a2998 | ok (ESI = -1) |
| audio/AudioControl | StopSeaAmbience | a2cea..a2d3f (6) | ok |
| audio/AudioControl | UpdateStormSounds | a3a24, a3a7b | ok |
| audio/AudioControl | StartPirateHunterMusic | a3b32; inline a3bd3 | ok |
| audio/AudioControl | StartSneakSounds | inline a4293 | ok |
| audio/AudioControl | UpdateSneakMusic | a47eb, a4854, a4803 | ok |
| audio/SceneSounds | UpdateDuelMusic | a743f, a7476, a74b2 | ok |
| audio/SceneSounds | PlayDuelPhaseMusic / UpdateDuelSounds | a6d31 / a6d9b | ok |
| audio/SceneSounds | StopShipBattleSounds | a52b1, a52d0, a53b7 | ok |
| battle/ShipBattleCore | DoShipBattleCore | 7c212, 7c3b3, 7d903, 7e240 | ok |
| battle/BattleCannon | MoveBattleShip / RunBattleShipAI | 77c6b / 78fa5, 7973b | ok |
| dance/Dance | Dance | 163ca, 17394 | ok |
| duel/Duel | Duel | 1f17a, 1f203, 220f1, 24724 | ok |
| duel/DuelIntro | ResumeDuelMusic | (a6d9b's copy) | **fade wrong, fixed** |
| game/CityQueries | DoShipBattle | 5e987, 5fa05, 5fa2c | ok |
| game/GameState | ApproachTown | 5adc, 5c49, 5cb0 | ok |
| game/MonthlyUpdate | OnNewMonth | 605df, 6093b | ok |
| input/Input | PlayMenuSound | 2e754..2e8b4 (13) | ok |
| land/LandBattleSetup | PlaceLandTroops | 32564..326d2 (4) | ok |
| land/LandBattleLoop, LandBattleScene | RunLandBattle, OrderLandUnit | 39218, 3978e, 39821, 32d3a, 32f43 | ok |
| menu/NewGame | ChooseSignupOptions | 6eb89, 6ecef, 6ed06, 6ed82 | ok |
| menu/OptionsMenu | RunOptionsPage | b4d3d, b4ed9, b5150, b5183, b55db, b5633 | ok |
| menu/PauseMenu | OnEvent, HandleKey | b13c6, b145a, b1525, b153c, b15c0, b28e7, b29cd, b29eb | ok |
| quest/VillainQuests | ShowVillainQuestSummary | 4b57d, 4b6b3 | ok |
| sailing/SailingRender | SailingRender | 6371b, inline 63a28, 63b65, 63bdb, 63c75 | ok |
| sailing/LandingParty | StartLandingParty | 5ca8a | ok |
| scene/MaroonAndPrison | Maroon..., Prison... | 50b97, inline 506e1, 51101, 51258, inline 51353, 5152f | ok |
| scene/PlunderScene | DrawPlunderScene | inline 863ee | ok |
| town/Tavern | VisitTavern | a2e6, a4a6, 9204, 92d4, 931e, 93e6 | ok |
| town/Governor | SpeakToLeader | eeb0, f3f5, inline e099 | ok |
| town/TownMenu | VisitTown | inline 10f21 | **unk5 / unk7 swapped, fixed**; 11a6a..12480 ok |
| town/TradeScreen | Close, Draw, Sell, Buy, ... | dd748, df484, df4a1, df4b9, e0006, dffc0, ... | ok |
| ui/CareerScreen | ShowCareerScreen | 42489, 438db | ok |
| ui/MessageBox | ShowMessageBox | inline 30702 | ok |
| ui/RetirementScreen | ShowRetirementScreen | 583bd, 58847, 58ac9 | ok |

**Header and tree changes outside town/TownScene:** game/GameGlobals.h (g_bLeaderSceneIsMerchant /
IsSettlement added, comments on the leader-scene globals); town/TownLeaders.h / .cpp (DrawLeaderScene void, the
eLeaderAnimation enum moved to TownScene.h, BeginLeaderScene / EndLeaderScene / UpdateLeaderScene called);
town/TownMenu.cpp, town/TradeScreen.cpp (the same renames; the onFrame fix; the music fix); duel/DuelIntro.cpp (the
fade); checks/claims/TownLeaders.tsv (DrawLeaderScene's symbol); pirates.vcxproj (src\town\TownScene.cpp). The
leader-scene globals declared in GameGlobals.h had no definition anywhere: TownScene.cpp defines them (and
g_unkTradeSceneFloat, g_leaderSceneAnimation = -2). buildcheck town/TownScene.h: TownLeaders, TradeScreen, TownScene
pass; Tavern / TownMenu fail only on the terrain lane's in-flight FLandscape / Terrain headers.

**Bugs fixed:** none in the original (two of ours, above). **Oddities left alone:** NOTES (the merchant branch reads
g_cityStats[cityIndex] without the -1 test; dead music conditions for animations 101 / 60 under the merchant flag).

**Names unsure:** provisional_names.tsv rows (LEADER_ANIM_MERCHANT_* / TRADER_* / MAYOR_IDLE, LEADER_REQUEST_*,
s_bLeaderScenePirateMayor / Merchant, 87990).
