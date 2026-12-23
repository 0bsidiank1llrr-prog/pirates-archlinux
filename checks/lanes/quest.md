# Lane: quest (handoff)

Missions, villain quests, treasure maps, delivery missions: the game's quest data (g_missions, g_villainQuests,
g_mapQuests, g_deliveryMissions) and the screens that show it.

## u032 quest/VillainQuests, 2026-11-13 (wave 3)

State: 10 claimed (0 identical, 7 match, 0 inlined, 3 open); 1 function of the range not written (49320, below).

Open:
- `ShowVillainQuestSummary` (4a710): open only on inlining. The original inlines TurnOnWorldLights /
  TurnOffWorldLights in the lights pop (`-AttachAffectedNode -DetachAffectedNode -INT_008c97c0/4`); ours calls them
  through battle/BattleSetup.h's PopWorldLights (`+FUN_00481100` is TurnOffWorldLights, unnamed in the names files).
- `ShowDefeatedTopPirateAnimation` (4b8a0): open only on inlining: the original inlines GetInputWithMap1("Duel")
  (sprintf "%s_%03X" + g_inputMap1 lookup, with NiTMap::GetAt inlined too); ours calls it.
- `SummarizeVillainQuest` (4a3b0): same code; the `+0x...0505` "constants" are our jump table's index bytes, which
  the gate reads as constants. The cases are in the original's layout order (41 before 40).

Edges: the dispatch range 49320..4bf2f. 49320 (FUN_00449320, 110 bytes) is ShowMap's cleanup (u031): it resets a
smart pointer at 4dc920, the first field of three 16-byte records at 4dc924, and deletes the object at 472bc4
without a reference count. It belongs in ui/MapScreen.cpp, which u029 is writing now: not written. 497d0..4a3b0
is one function (GetVillainQuestInfo, 3050 bytes); the corpus cut it at 49970 / 49b60 and had only the start of
its switch: the rest was disassembled from the image with capstone (build/scratch/u032_dis.py).
ShowDefeatedTopPirateAnimation (4b8a0) is a top-pirate screen rather than a villain quest one; kept here.

Header changes outside quest/VillainQuests.h (all provisional headers, no unit writing them):
- render/EffectManager.h: SceneModel gets `m_pParent` (+0x18), `m_shipOptions` (+0x3c), `m_bUnk4c` (+0x4c),
  members Clone (bb500), SetHullDamage (bcac0), SetSailDamage (bca60), SetCopperPlating (bc740), FUN_004bc950,
  inline SetUnk4c (bcd00); the free FUN_004bb500 is gone; FUN_004bbb80 typed (z, x, y, SceneModel*, three angles,
  size, animation, timeMs) and returns the model (callers chain ->SetAnimationTime).
- render/ShipModelSetup.h: bc740 bc950 bca60 bcac0 bcd00 removed (now SceneModel members); FUN_004bc7e0 typed
  (model, nation code, char, char).
- render/BackgroundObjects.h: FUN_004c2810 -> SetAlphaTestReference(NiAVObject*, unsigned char).
- render/HudDraw.h: `eHudTextAlign` (HUD_ALIGN_LEFT 1, RIGHT 2, CENTRED 4); the written files' file-static
  HUD_TEXT_* copies should become these.
- battle/BattleSetup.h: inline PushWorldLightsOn beside PushWorldLightsOff.
buildcheck: no failure involves these; the failing files fail on the core consolidation (struct1_*,
string_setLength) and on input/Input.cpp in progress.

For the lead (after consolidation), in quest/VillainQuests.h's block: g_screenId / g_screenDepth / g_screenStack,
WorldLabelManager, g_pCurrentFont, g_menuSelectSound / g_menuHighlightSound, g_bUnkSceneLightsAttached,
g_nationCodes (also in battle/BattleShipMotion.h), g_topPiratePortraitNames (325574, char*[10] of
"Portrait_*.dds" names: renamed from g_topPiratePortraits so scene/PirateCaptainEncounter.h's 4d4658 keeps its
name), g_f4DepthsDefault / g_f4DepthsOverlay, g_shipTypeModels[9] (4cba18), g_upgradeIconModels[8] (4d74d8). Also
GetShipHudModelPose (e0390, u100's; render/Wake.h no longer declares it) is declared there.

Forwarder: `FUN_0044a670` -> ScaleToRange in quest/VillainQuests.h, `TODO(handoff): remove when
ui/StatusScreen.cpp is updated`. Signatures changed: GetRoundedDistance returns int; SummarizeVillainQuest and
ShowVillainQuestSummary return void (the original leaves EAX as garbage); FUN_0044a4e0 -> CreateVillainModel.

Bugs fixed under PIRATES_BUGFIX (NOTES.md, 2026-11-13): GetClosestVillainQuestInfo divides a city's lo position by
a million (distance from the map corner); ShowVillainQuestSummary reads g_cityStats[-1] when no city is known.
Left alone: AddVillainQuest fills the new slot with -1 by memset first; UpdateVillainQuestInfo tests targetShip > 0
twice; GetVillainQuestInfo's ShipUpgradeKnown hint reads g_ships[targetShip] without the targetShip > 0 test the
ShipNameKnown hint has (only reached after that hint was given, so harmless in practice).

Names unsure: in checks/provisional_names.tsv (SceneModel's new members, GetShipHudModelPose, the f4Depths pair,
the model arrays). 4ea008 is g_pInterfaceRoot (platform/MovieAndGamepad.h) = menu/IntroScene.h's
g_pUnkOverlayNode; 46c360 has two names (Input.h g_unkMouseInput, MovieAndGamepad.h g_mouseModeAux).

Next in this lane: u033 quest/Missions (CreateRaymondoQuest, GiveMontalbanMission call AddVillainQuest /
UpdateVillainQuestInfo). Text formatter calls: g_struct1.SetText / AppendText with stringp records by value
(g_playerName for @PCNAME, g_cityNames[i], g_evilNames / g_criminalNames / g_topPirateNames); villain ranges
V_Mendoza.. evil, V_Chatterly.. criminal, else top pirate.

## u033 quest/Missions, 2026-11-13 (wave 3)

State: 9 claimed (0 identical, 3 match, 2 inlined, 4 open); nothing of the range left unwritten.

Open:
- `CreateMendozaQuest` (4bfe0, was FUN_0044bfe0), `CreateRaymondoQuest` (4c280), `GiveMontalbanMission` (4c4a0):
  `+0x2400` only: the original ORs the ship flags in memory (`OR [EAX+g_ships.flags],0x2400`), ours loads, ORs and
  stores (the enum needs the `(eShipFlags)(flags | ...)` form). Mendoza also `+GetRandomDuelingSkill`: the original
  inlines GetRandomDuelingSkill(false) (rand() % 6 through the six-entry table).
- `HandleMissionOutcome` (4d2e0): `-UnkOnDesertIsland +MaroonOnDesertIsland` is u035's rename in flight (its names
  row has not landed); `+0x800000` is the TEST of SF_UnkShipDescribedHasDeliveryMission in register vs memory form.
  Ours has one SetText more: the original shares one call site for the three "The evil ... emerges" lines. Same calls
  in the same order otherwise (checked from --diff).

Edges: the range 4bf30..4e9e3 is one group (mission table, villain-quest starters, mission outcome), no foreign
code in it. GetClosestCityMission(-1, ...) is the "find the mission of this type" loop the three villain starters
inline. The fallback start city of a delivery ship is C_Europe2.

Header changes outside quest/Missions.h: none. buildcheck quest/Missions.h: 8 files, the 2 failures (SaveGame,
MoveShip) are the core consolidation and other units' missing names, not this header.

For the lead (after consolidation), in quest/Missions.h's block: cityStats::populationLevel is unsigned char (MOVZX
divisions; HandleMissionOutcome and MonthlyUpdate cast it); mission::field_10 is the mission's start time;
CityQueries' file-static ApplyAttackDiplomacy is the same block HandleMissionOutcome inlines for a governor's ship
sunk (written out in Missions.cpp for now; one shared definition should replace both); duel/Duel.h's DuelOptions
constructor should not store unk18 (HandleMissionOutcome's options get only the strings, villain 0, unk1C false),
and DuelOptions::villain holds the mission's eMissionType, not an eVillain.

Bugs fixed under PIRATES_BUGFIX (NOTES.md, 2026-11-13): HandleMissionOutcome, Mendoza beaten at sea: the "held
hostage in the forecastle" sentence is overwritten by a second SetText; the fix appends (as the tavern's copy does).
Left alone: DescribeNearbyDeliveryMission's invasion news passes the delivery's ship index as @NATIONALITY (needs
SpawnDeliveryMission to know what the fix is); HandleMissionOutcome maps a mission city of -1 to 0 and later tests
it against -1 (dead); a lost duel with a villain returns before the mission is freed (the villain stays at large,
probably deliberate); CreateMendozaQuest starts a second Mendoza mission when the one on is another city's;
AppendShipMissionDescription's criminal branch is only reached for villain mission types 40..42 (criminal missions,
MT_ApprehendCriminal, print "quest"); Duel gets the mission's ship index as its pirateCaptain argument;
FUN_004a3f10 is called with 0 for its second parameter (u042: probably not a parameter; audio/AudioControl.h is the
audio lane's).

Names: CreateMendozaQuest (checks/names/u033.tsv). Constants named in the file only.

Next in this lane: u034 quest/DeliveryMissions (SpawnDeliveryMission 4eb10 and what follows; FUN_0044ea50, used by
MonthlyUpdate to pick an invasion's attacker). Settle there what an invasion's delivery `ship` holds and fix the
@NATIONALITY argument above if it is a bug. GetRoughDistanceFromComponents and GetClosestCityMission are inlined
all over this lane: call them.

## u034 quest/DeliveryMissions, 2026-11-13 (wave 3)

State: 3 claimed (0 identical, 1 match, 0 inlined, 2 open); 2 functions of the range not written (not this unit's).

Open:
- `PickNationAtWarWith` (4ea50, was FUN_0044ea50): open only on inlining: the original inlines rand1 (`-rand
  +rand1`); otherwise instruction for instruction.
- `SpawnDeliveryMission` (4eb10): `+rand1` the same (five inlined rand1s); `+0xfffffffc` is cl folding the hunters'
  `(direction ^ DIR_S) << 29` into `XOR -4` (the same bits after the shift; the original has `XOR 4`); `+0xffff` is
  the nameIndex store, counted on our side only because the original addresses g_ships absolutely. Calls and stores
  in the original's order (checked with --diff).
- `PlaceShipAtSea` (4ea90, was UnkPlaceShipNear): match.

Edges: 4ea50..4f14f is the delivery spawn. The rest of the range is two cutscenes, not quest code:
- 4f150 `FUN_0044f150(cityIndex, model, model)`: the wedding (wed_background.nif, wed_abbott.kfm,
  wed_swords_petals.kfm, fx_fountain_splashes.nif, wed_cam.kfm; when either model is not passed it makes both: the
  player from pc_govm.kfm with DressPlayerModel, the other from FUN_00482ca0(0), and releases them after). Callers: town/Governor (u006), ui/CareerScreen (u028),
  ui/RetirementScreen (u038).
- 4fa40 `FUN_0044fa40(playerModel)`: the lost city (pc_lost_city.kfm, firstmate_lost_city.kfm, lost_city.nif,
  cam_lost_city.kfm, "shadow_01"). Callers: u028, u038, scene/RescueAndRewards (u041).
Both belong in the scene lane (its handoff lists the marriage scene); scene/ was in progress, so not written here.
They are still declared in quest/DeliveryMissions.h for their callers. Note: decomp.c's FUN_0044fa40 tail (four
releases of local_110, `unaff_ESI`) is the decompiler losing track: read it from asm.txt.

Settled (NOTES.md 2026-11-13, u034): **g_deliveryMissions is never filled.** No code in either compile writes a
type other than -1 or any targetCity (scan of the image for the table's addresses: build/scratch/u034_rawscan.py).
SpawnDeliveryMission fills g_missions only. So DescribeNearbyDeliveryMission's invasion @NATIONALITY (`delivery.ship`)
is unreachable, and since nothing stores the invader's nation in the entry (and `ship` may be -1 for an invasion),
the fix would be invented: left alone. Every other reader takes `ship` as a ship index.

Header changes outside quest/DeliveryMissions.h: none. buildcheck quest/DeliveryMissions.h: 4 files, 0 fail.
Forwarder: `FUN_0044ea50` -> PickNationAtWarWith in quest/DeliveryMissions.h, `TODO(handoff): remove when
town/TownLeaders.cpp and game/MonthlyUpdate.cpp are updated`. `targetNation` renamed `hunterNation`: the ships it
spawns are privateers (CAR_Privateer) of that nation whose targetShip is the delivery ship, placed off the target
city facing back along the route, 1 + g_difficulty / 2 of them; none for a peace proposal.

Bugs fixed: none. Left alone: the random upgrades are `+=` rather than `|=` (a bit drawn twice carries; NOTES).
For the lead: nothing for off-limits files. GetDirectionFromVector takes x in ESI, y in EAX: render/Sky.h's order
is right (sneak/SneakSupport.cpp calls it (dy, dx), unchecked).

Names: PickNationAtWarWith, PlaceShipAtSea (checks/names/u034.tsv); constants named in the file.
PickNationAtWarWith's loop has no bound, but it ends: every colonial nation, the pirates and the Indians are set at
war with each other at the start (GameState.cpp), so a pirate draw (after ten) always ends it. Not a bug.

After the core consolidation finished (same day), the lane's "after consolidation" blocks were moved:
- quest/VillainQuests.h: g_screenId / Depth / Stack, WorldLabelManager, g_pCurrentFont, g_menuHighlightSound,
  g_bUnkSceneLightsAttached were already in game/GameGlobals.h; g_menuSelectSound is in input/Input.h (and
  audio/AudioManager.h); g_nationCodes, g_topPiratePortraitNames, g_f4DepthsDefault / Overlay added to GameGlobals.h
  (g_nationCodes removed from battle/BattleShipMotion.h); g_shipTypeModels / g_upgradeIconModels (SceneModel by
  value) went to render/EffectManager.h; GetShipHudModelPose (e0390, u100) to render/Wake.h (the duplicate in
  town/TradeScreen.h removed). VillainQuests.cpp now includes render/Wake.h.
- quest/Missions.h: cityStats::populationLevel is unsigned char; mission::field_10 is `startTime`
  (checks/names/u034.tsv row); ApplyAttackDiplomacy is one inline in game/GameState.h, used by CityQueries.cpp (its
  file-static copy removed) and HandleMissionOutcome (now `+ApplyAttackDiplomacy` there: cl does not inline it);
  duel/Duel.h's DuelOptions::villain comment says eMissionType. **Not done**: DuelOptions' constructor still stores
  unk18 = 0 (the original's HandleMissionOutcome does not); Duel.cpp (duel lane, in progress) reads unk18, so
  dropping the store would read garbage in our build: for the duel lane to settle.
- MonthlyUpdate.cpp calls PickNationAtWarWith; the FUN_0044ea50 forwarder is gone (TownLeaders was updated too).
buildcheck of every header changed: the only failures are other lanes' renames in flight (Duel.cpp
g_pUnkOverlayNode, CityEconomy.cpp FUN_004ad790, MoveShip.cpp FUN_00475850 / ChooseSailingDirection).

## u065 quest/MapFeatures, 2026-11-13 (wave 3)

State: 5 claimed (0 identical, 3 match, 0 inlined, 2 open); 3 functions of the range not written.

Open:
- `RefreshMapQuestFeatures` (917a0, was FUN_004917a0): open only on inlining: the original inlines
  GetCityAtPosition (`+GetCityAtPosition`, `-g_cityStats`; `-0x520` is the quest loop's end offset).
- `ChooseMapQuestSite` (91940): `+0xf00` is the flags store, counted on our side only because the original
  addresses g_mapQuests absolutely; calls in the original's order (--diff). One thing not transcribed, on purpose:
  91d23..91d4e is a 9 x 9 loop around the middle of the X and the landmark whose body is empty (TODO comment in the
  source; no effect).
Match: IsMapQuestFeature (91f80), RemoveMapQuestAt (91fd0), DescribeMapFeature (920a0).

Not written:
- 914e0 / 915a0 (FUN_004914e0 / FUN_004915a0): the sneak scene's set-up and tear-down (operator new 0x2f4 ->
  g_pSneakShadows via db5d0, screen push / pop, camera near/far saved and set to 500, the fog property's bit 0
  cleared / set). Only caller SneakAroundTown: the sneak lane's (in progress), left declared in quest/MapFeatures.h.
- 923b0 (FUN_004923b0, 4045 bytes): loads the treasure map's art once (flag 4cab2c; treasureMapBG.dds and the
  rest into smart-pointer globals from 4e671c). Quest-lane code (callers GiveMapPiece and 94e80, u066); not
  started for lack of room: `TODO(u065)` in quest/MapFeatures.h, no claim. The next worker should write it first.

Edges: 917a0..920a0 + 923b0 are the treasure-map quest sites; 914e0..915a0 are sneak code at the range's start.
g_mapQuests' `field_8[56]` / `field_48[56]` are really the tails of two int[16] arrays (xPosLo, landmarkXPosLo, ...
and yPosLo, landmarkYPosLo, ...): ChooseMapQuestSite stores its landmarks as element 1 + n. Only one landmark is
ever chosen, so the code uses landmarkXPosLo / landmarkYPosLo; the struct is unchanged.
Header changes: quest/MapFeatures.h only. Forwarder: `FUN_004917a0` -> RefreshMapQuestFeatures, `TODO(handoff):
remove when sailing/SailingLoop.cpp is updated` (sailing lane in progress).
Bugs fixed: none. Oddities left alone: RemoveMapQuestAt falls back to quest 0 (the buried treasure) when no quest's
X is at the cell, and then ends that quest; DescribeMapFeature's rock names switch on the cell by an older
numbering (only "Arch rock" is reachable); the scenery never uses palm trees or the second cabin kind.
Names: checks/names/u065.tsv. The icon numbers DescribeMapFeature returns are named in the file (eMapFeatureIcon).

Next in this lane: 923b0 (above), then u066 quest/TreasureMaps (GiveMapPiece calls ChooseMapQuestSite,
RefreshMapQuestFeatures, DescribeMapFeature and 923b0).

## u066 quest/TreasureMaps (+ 923b0 from u065), 2026-11-13 (wave 3)

State: 4 claimed (1 identical, 1 match, 0 inlined, 2 open); the range's tail (95390..96170+) not written: not quest
code (below).

- `ReleaseTreasureMapArt` (93380, was FUN_00493380): identical. `LoadTreasureMapArt` (923b0, was FUN_004923b0,
  u065's range; written here beside its release and its two users, claimed in checks/claims/TreasureMaps.tsv, names
  row in u065.tsv): match.
- `GiveMapPiece` (93440): open only on inlining and constant forms, calls in the original's order otherwise (checked
  call by call from --diff). The original inlines FreeMenuFonts (`-FUN_00508190 -operator_delete +FUN_004b2170`),
  SafeGetAxisAlignedDistance twice (`-GetAxisAlignedDistance -0x7d00`), and the closing SetCameraNearFar with
  FUN_004ff590 (`-SetViewFrustum -FUN_004ad820`); `+GiveMapPiece` is the recursive call, which the gate names on our
  side only. Constants: 0xd00 / 0xfffffe00 vs 0xb00 is the first-pieces choice as SETG/AND (ours branches), -30 the
  label size choice the same, -9 / -8 the map's minX / minY computed from maxX / maxY.
- `ShowTreasureMapsPage` (94e80, was FUN_00494e80): open only on inlining: the original inlines
  RemovePauseMenuButton twice (`-FUN_00504070 +FUN_004b1940`).

**TreasureMaps.cpp does not compile at the moment** (it did at the gate runs above): ui/FxWidgetBase.h's FxWidget
constructor now takes `FxWidget* parent` as its 7th parameter, and ui/FxWidgets.h's inline FxCheckBox constructor
still passes `int unk7` (FxWidgets.h:36). Someone else's change in flight; every file including ui/FxWidgets.h fails
the same way (SneakAroundTown too). Not touched.

Edges: 923b0..94e80 + 93380 is the treasure-map screen (art, GiveMapPiece, the pause menu page). The rest of u066's
range is not quest code, left declared in quest/TreasureMaps.h under a "not this unit's" line: CreateSinTable
(95390) and GetAxisAlignedDistance (953d0: the sine table and the heading-times-distance helper whose safe form is
render/Sky.h's SafeGetAxisAlignedDistance; the math belongs beside it), AdvancedLighting (954c0 destructor, 95510,
955d0, 957c0 the .ini reader, 95850, 959b0, 95a10, 95dc0, 96170: Data\AdvancedLighting.ini, render code). A future
render-lane unit should take both.

Header changes outside quest/TreasureMaps.h: quest/MapFeatures.h gets `eMapFeatureIcon` (moved from MapFeatures.cpp
and completed from 923b0's file names: water, hill, ship, the twelve coast pieces, 30 slots; MFI_None renamed
MFI_Tree: icon 2 is treasure_map_icon_tree.dds, which every feature without a picture gets) and loses FUN_004923b0.
GiveMapPiece's fifth parameter is `bool bPlayMusic` (was char a5); callers pass 0 / 1 unchanged. buildcheck
quest/TreasureMaps.h and quest/MapFeatures.h: every failure is other lanes' changes in flight (the FxWidget
constructor above, SceneModel::SetUnk8000 gone for MaroonAndPrison, NiKFMTool incomplete in NiSmartPointer users,
FUN_004841b0 declared twice with different returns, WinMain's FUN_004bb2d0), none from these headers.

Forwarder: `FUN_00494e80` -> ShowTreasureMapsPage in quest/TreasureMaps.h, `TODO(handoff): remove when
menu/PauseMenu.cpp is updated` (menu lane in progress). The FUN_004917a0 one in MapFeatures.h stays (sailing).

Bugs fixed under PIRATES_BUGFIX (NOTES.md 2026-11-13, u066): SpawnDeliveryMission's random upgrades `|=` instead of
`+=` (u034's candidate; both the carrier and the hunters).
Settled, not bugs: RemoveMapQuestAt's quest-0 fallback is unreachable (its one caller, 5cab0, passes each found
quest's own position). Left alone (NOTES): GiveMapPiece's hint flags (7, + 8 above difficulty 1) are stored and
overwritten at once, so bits 0..4 of mapQuest::flags are never set and their hiding never happens; the feature
loop's 3D path is dead (last position only -1 / 0); the g_oldEventLog search's result is unused; four unused arrays
of 17 smart pointers per round; a quest started with mode 1 / -1 has its site chosen twice.
For the sneak lane: sneak/SneakSupport.cpp passes GetDirectionFromVector (dy, dx) at all five calls; the original
passes dx first (ESI) and dy second (EAX) (NOTES, with the addresses). Not edited (lane in progress).
Duplicated helper: the queued AC_PlayMusicIfIdle post with "audio manager not initialised" remark is written out in
GiveMapPiece, FleetAndLandmarks, scene/MaroonAndPrison (PostSceneSound, file-static) and SneakAroundTown: one inline
in audio/AudioManager.h should replace them once those lanes are free.

Names: checks/names/u066.tsv (ReleaseTreasureMapArt, ShowTreasureMapsPage, the art's statics, the map's area
4 x int at 3260a0 as file statics), u065.tsv (LoadTreasureMapArt). Unsure: mapQuest::flags bits 0..4 keep their
Unknown names (now known as hint-hiding bits: 1 the city nearest the landmark, 2 the odd features, 4 the "Search"
line, 8 the even features, 16 all features; not renamed since they are never set). The music script 0x29 and
s_treasureMapUnkModel are unnamed.

Next in this lane: nothing under quest/ is left in checks/units.tsv. Open ends: the FUN_00494e80 forwarder (menu
lane), the sneak GetDirectionFromVector order, the shared music-cue inline.
