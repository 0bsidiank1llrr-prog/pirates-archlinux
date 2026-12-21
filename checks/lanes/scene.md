# Lane: scene (handoff)

The game's set pieces outside the town menus: the pirate haven captain's room, the promotion and marriage scenes,
the desert island and prison, the town scenery. They are drawn with SceneModel (render/EffectManager.h): models and
quads loaded from .nif / .kfm / .dds, placed with Draw or drawn on the HUD with kHudModel.

## u036 scene/PirateCaptainEncounter (2026-11-13)

State: 5 functions written and claimed: 0 identical, 3 match, 1 inlined, 1 open; 2 functions in the range not
written (they are not this unit's).

- 53030 `BeginPirateCaptainScene`: open only because the original inlines WaitCursor (game/ShipSpawn, 12db0 / 12da0)
  and ours calls it; the calls and stores are otherwise in the original's order (checked with --diff).
- 534b0 `DrawPirateCaptainScene` (match): the original subtracts `(int)(elapsed * -1000.0f)` where ours adds
  `(int)(elapsed * 1000.0f)`; the same value, as truncation is symmetric. SpeakToPirateCaptain (u005) does the same
  with an animation's duration.
- 53a20 `ShowTopTenPirates` (inlined): `DrawTopTenNumber` is a file helper the original has written out six times.

Edges: 53030..538cf is the captain's scene, 538d0..544c3 the top ten (SortTopPirates and the pause menu's list page).
Both are about the top-pirate table, so they stay in one file; the top-ten half could move to a ui/ file if the
pause menu pages get one each. Not written, not mine:
- 53810: a member of the overworld camera (g_pOverworldCamera, 32cd74; `this` in EBX): swaps the NiCamera smart
  pointer at +0xcc for the one passed by value and returns the old one. Its class is declared only inside
  game/CityEconomy.cpp (OverworldCamera); it belongs with render/Water's camera code (FUN_004e24b0's class).
- 53890: `GetCameraNearFar(NiCamera* camera /*EAX*/, float* nearPlane, float* farPlane)`: copies the view frustum
  (+0x128, 7 dwords) and returns its near and far. The pair of SetCameraNearFar in game/ShipSpawn (off limits);
  caller u058 (scene/Promotion).

Header changes outside my own header (all provisional headers; buildcheck shows no error from them in any file):
- render/EffectManager.h: `SceneModelAnimation` (what GetAnimation returns; float seconds at +0xc); SceneModel gains
  `ClearLitNode` (bef50), `GetAnimation` (bc0d0), `GetAnimationDuration` (inline, as the original inlines it in
  u005, u035 and here), `Draw` (bbc80, was draw_call); `m_unk2c` renamed `m_duration`. Forwarder:
  `FUN_004bc0d0(char, int)` for game/CityEconomy.cpp.
- render/ShipModelParts.h: c1150 typed `FUN_004c1150(model, dummyName, effect)` (effect in EAX); the old
  `FUN_004bef50(int, int)` removed (now SceneModel::ClearLitNode; CityEconomy.cpp declares its own copy locally).
- render/ShipModelSetup.h: `UnkSetUpPlayerNicelyDressedModel` renamed `DressPlayerModel(SceneModel*, eRank, eNation,
  int aging)` (model in EBX). No other caller in src.
- render/Sky.h: dadc0 `NiMatrix3 MakeEulerRotation(float, float, float)` (result through EAX).
- battle/BattleSetup.h: 81100 / 81140 `TurnOffWorldLights` / `TurnOnWorldLights`, the world-lights stack
  (`g_bWorldLightsOn` 325d98, `g_worldLightsStack` 326814, `g_worldLightsDepth` 326820) and the inline
  `PushWorldLightsOff` / `PopWorldLights` the scenes inline (16 units use the stack). Another worker has since added
  `PushWorldLightsOn` beside them.
- audio/AudioControl.h: `g_bMusic2Playing` (4c827e) and `g_music2Sound` (4c8284) beside another worker's
  `g_bMusicPlaying` / `g_musicSound`.
- town/TownScene.h: 87fd0 `TruncateTextToWidth(int maxWidth, void* font)`.
- menu/PauseMenu.h: b24a0 / b2760 named `DrawPauseMenuBackdrop` / `GetPauseMenuInput` with forwarders for
  game/EventLog.cpp (another worker has since typed them with PauseMenu*).

For off-limits files (in my header, `// For ... (after consolidation)` blocks): g_screenId / g_screenDepth /
g_screenStack with inline `PushScreenId` / `PopScreenId` (the screen-state push / pop the original inlines everywhere;
GameState.cpp and CityQueries.cpp have file-static copies), `g_pPauseMenu` (PauseMenu*), `g_topPiratePortraits`
(4d4658, SceneModel[10]); u015's g_pCamera, g_pUnkSceneNode2 / 3, g_bUnkSceneLightsAttached and u049's
g_pUnkOverlayNode.

Forwarders left: `FUN_004bc0d0` (EffectManager.h, for CityEconomy.cpp); `FUN_004b24a0` / `FUN_004b2760`
(PauseMenu.h, for EventLog.cpp).

Engine / library code in the range: none. NiRefObject's inline constructor increments `ms_uiObjects` (327444, the
database's LiveSceneObjects); names row in u036.

Bugs fixed: none. Oddities left alone:
- BeginPirateCaptainScene pops a camera when the room model is NULL (it never pushed one), and FUN_004ae5b0 pushes
  nothing when the model has no "cam_myster", while EndPirateCaptainScene always pops: unbalanced in both failure
  cases. The room is used unguarded before that anyway.
- ShowTopTenPirates draws the column label for a hovered region id up to 6; there are six columns (0..5).
- SortTopPirates breaks ties by index (strict >), so the player (index 0) ranks above a pirate with equal gold.

Names unsure of (also in checks/provisional_names.tsv): SceneModelAnimation, SceneModel::m_duration, the captain's
animations 2 / 3 (`PIRATE_CAPTAIN_ANIM_UNK2/3`) and the music played with them (0x16 / 0x17), the screen id bits
0x80000020 and 0x1000, `g_bWorldLightsOn`, `TruncateTextToWidth`, `g_topPiratePortraits`. FUN_004c1000 returns the
node's position by value (result pointer in EBX); its header has it as an out parameter, which behaves the same.

Next in this lane: u035 (scene/MaroonAndPrison) uses the same pattern (wait cursor, SceneModel globals at 4dc960..,
GetAnimationDuration inlined, world lights pushed) and calls 53810 above; write 53810 with the overworld camera's
class when render/Water is written. u058 (scene/Promotion) calls 53890.

## u035 scene/MaroonAndPrison (2026-11-13)

State: 8 functions written and claimed: 0 identical, 0 match, 2 inlined, 6 open (all six open only through
inlining, read with --diff); none unwritten. The range is the four "player is away" scenes: the desert island, the
prison, the reunion with a lost relative (or the rescued daughter) and the treasure dig. They share one pattern and
one set of helpers, so they stay in one file; the last two could move to a scene/Rewards file if the lane wants one.

- 50110 `MaroonOnDesertIsland` (was UnkOnDesertIsland; forwarder in the header for CityQueries.cpp): open: the
  original inlines SceneModel::SetUnk8000 and SetCopperPlating (-0x8000, -FUN_004bc5c0); -INT_008cabd4 is
  g_timeOfDay, read by ours: u042.tsv still maps the name g_timeOfDay to 3253b8 (core.tsv renamed that one
  g_unkBattleTimeOfDay), so the gate resolves ours to the wrong address. Strike u042.tsv's row.
- 50cf0 `BeginPrisonScene`, 51110 `EndPrisonScene`: inlined (SetBackgroundColor inline in the original).
- 51270 `PlayPrisonIntro`, 514c0 `DrawPrisonScene`: open only by the AudioCommand's String destructor: the original
  (LTCG) knows the string is still empty and only resets it; ours keeps the delete[] (+operator_delete, +-8).
- 517b0 `SpendTimeInPrison`: open by the same String destructor (DressPrisonerInRags' path string; +0xfffffff8).
- 51e50 `PlayFoundPersonAnimationAndUpdateState`, 52890 `PlayTreasureDigScene`: open: the original inlines
  TurnOn/TurnOffWorldLights into PopWorldLights (-AttachAffectedNode -DetachAffectedNode, +FUN_00481140) and
  SetUnk8000 (-0x8000); "+0SceneModel" is our compiler not inlining SceneModel's inline constructor once.

Helpers (file statics, inline in the original): PostSceneSound (audio command 0x13 for a sound id, posted each frame;
the same block is inlined in ui/MessageBox (0x29), land/RampartScene, ui/RetirementScreen, sailing/SailingRender,
scene/PlunderScene, quest/TreasureMaps, ...: once the audio lane names command 0x13 it belongs in audio/ as an
inline; it needs g_bUnkAudioDisabled, now in town/Tavern.h), PoseSceneCamera (camera Draw / SetAnimationTime /
Animate / m_bDrawn = false, also written out in dance/DanceSupport), FindMission (the first mission of a basic and
detailed type), ShowPrisonMessage, PassPrisonMonth, DressPrisonerInRags. Several are __forceinline so the gate
compares the original's calls.

53810 is `Water::SetCamera` (render/Water.h, the class another worker declared at 32cd74 as g_pWater; GameGlobals.h
still has the same object as g_pOverworldCamera / OverworldCamera): declared, not written (u036's range; it belongs
in render/Water.cpp). Names row in u035.tsv.

Header changes outside my own (buildcheck: no error from them; the files failing at the moment fail on
terrain/LandscapeConfig.h, game/GameGlobals.h and audio/AudioControl.h edits in flight):
- render/Water.h: `NiCameraPtr SetCamera(NiCameraPtr)` member, `<NiCamera.h>`.
- render/HudDraw.h: aff70 `void DrawLetterboxCaption(const char* text)` (was FUN_004aff70; no other caller).
- render/ShipModelParts.h: bf760 typed `void FUN_004bf760(NiAVObject*, int, const char* oldTexture, const char*)`.
- render/EffectManager.h: SceneModel::SetZRotation (bcd30) and SetOpacity (c2200). Another worker added the same two
  at the same time as SetWindAngle / SetOpacity; we raced on the file and it now holds SetZRotation / SetOpacity
  once each (FleetAndLandmarks.cpp uses SetZRotation). ShipModelSetup.h / BackgroundObjects.h point there.
- battle/BattleReset.h: 5a7c0 `void FUN_0045a7c0(SceneModel* shipModel, int shipIndex)`.
- battle/BattleSetup.h: 81180 `void RestoreWorldLights()` (PopWorldLights + g_bUnkSceneLightsAttached = 1, out of
  line; EndPrisonScene calls it).
- scene/CrewModels.h: 81560 given its two register arguments (the duel lane has since typed the rest).
- scene/Promotion.h: 82ca0 `SceneModel* FUN_00482ca0(int cityIndex, int variant, int beauty, int a4)`.
- town/TownScene.h: UnkPlaySound1's first argument is `int* sound` (Tavern's `(int)&handle` would truncate on
  x64), with an int forwarder; 88e50 `void FUN_00488e50(int soundId, float a2)` (command 0x14).

Forwarders left: `UnkOnDesertIsland` (scene/MaroonAndPrison.h, for game/CityQueries.cpp); `UnkPlaySound1(int, ...)`
(town/TownScene.h, for the int callers; the other worker's edit names CityQueries.cpp in its TODO).

For off-limits files (my header, "after consolidation"): g_timeOfDay (4cabd4, as duel/Duel.h has it),
g_tavernBackgroundColor (327424: also the prison's colour, so the name is too narrow), and g_battleModelParent
(4e9ff0) as `NiNode*`: battle/BattleShipMotion.h has it as void*; the scenes load their rooms under it (the island,
the cell, the relative's room, the dig background), so a scene-node name fits better than u053's.

Data defined here (statics): the prison scene's state 4ca998..4ca9a8, the rat's animation 32559c (-1), the saved
background colour 4cad8c, the five prison models 4dc958..968, the relatives' model table 3255a0, the age codes 3270dc.

Engine / library code in the range: none.

Bugs fixed: none. Oddities left alone:
- The island formats "@MONTH @NUM" for each month that passes but never shows it (the prison shows it in a box).
- The daughter's looks index a three-name table with `daughterBeauty & 3`: 3 would read past it (daughterBeauty is
  0..2 everywhere it is set, as far as is read).
- The lost city's map piece is given at g_mapQuests[MQ_LostRelative]'s position, with type MQ_LostCity.
- MaroonOnDesertIsland uses the camera model unguarded after testing it for NULL (as u036's scene does).

Names unsure of: in checks/provisional_names.tsv (PlayPrisonIntro, PostSceneSound, SOUND_SCENE_AMBIENT, MESSAGE_WIDTH,
DrawLetterboxCaption, RestoreWorldLights, Water::SetCamera).

Next in this lane: u058 scene/Promotion (82ca0 is the daughter's model the reunion uses; 53890 GetCameraNearFar is
its callee) or u041 scene/RescueAndRewards (calls PlayFoundPersonAnimationAndUpdateState and PlayTreasureDigScene).

## u058 scene/TownInterior (2026-11-13; the plan's scene/Promotion)

State: 4 functions written and claimed, plus 53890: 0 identical, 2 match (RedressTownScenePlayer, and
GetCameraNearFar in game/ShipSpawn.cpp next to SetCameraNearFar), 1 inlined (BeginTownScene), 2 open:
- 82ca0 `CreateDaughterModel`: open only on +0xfffffff8, the String destructor's header offset; the calls, tables
  and globals agree.
- 83ca0 `EndTownScene`: open only by inlining: the original inlines SetBackgroundColor, SetFogColor (the fog
  property's +0x28 and ad820), PopWorldLights (attach / detach), Reflection::Release (three smart pointers),
  SceneModel::Unload's refcount release and RemoveTimedEffectsPlaying (the ab3c0 loop, three times).

The range is the tavern and governor's-study scene (the plan's "Promotion" was UnkShowPromotion, which reloads the
player's model after a promotion): BeginTownScene(place, city) / EndTownScene, RedressTownScenePlayer(city, nation),
and CreateDaughterModel (also the reunion's and the dance's). The scene's drawing and dialog (u059, plan name
scene/PlunderScene: 840f0..86980, FUN_004841b0 etc.) is the other half of the same state; it belongs in this file
or a town/ file beside it. units.tsv still says scene/Promotion; scene/Promotion.h is now a forwarding header.

Data defined here: g_townSceneCharacters (325858, 21 x 0x40: name, six animation ids, flag, place mask; [0] empty),
g_townSceneModels (4bebc8, by character; 4bebcc is town/Tavern.h's and GameGlobals.h's g_unkTownCameraModel: merge
when the town lane is free), g_townSceneCues (4bf0c8), g_townSceneRomance, g_townSceneAssetDir, g_unkStudyState,
g_tavernFarPlane, g_spTownSceneLetterbox (4e66cc), g_studyFloorReflection (4e66d0, a Reflection), the tavern's
fog / far-plane tables, the daughter's face table, and the saved camera / fog / background / shadow statics.

Header changes outside my own (buildcheck: no new errors; failures seen are WinMain / Application / Duel / Input
edits in flight):
- render/SceneLighting.h: ad760 / ad790 / ad7f0 named GetFogColor / SetFogDepthPercent / GetFogDepthPercent
  (CityEconomy.cpp updated); g_cameraDepth (4cabe0); inline PushSceneCamera (the bug fix below).
- render/EffectManager.h: SceneModel::Unload (baf50, this in EAX); the free FUN_004baf50 removed (no caller).
- render/TimedEffects.h: inline RemoveTimedEffectsPlaying(model) (inlined in Unload and here); includes GameGlobals.h.
- scene/CrewModels.h: 813f0 LightTavernCharacter(room, character, model), 820e0 CreateGovernorPropsModel(city),
  82830 CreateBartenderModel(city, nation); CREW_MODEL_BARMAID / BARTENDER / FOREIGNER / ANNOYING_CAPTAIN.
- battle/BattleSetup.h: 811d0 SetUpStudyFloorReflection().
- game/ShipSpawn.h: GetCameraNearFar. game/GameGlobals.h: g_fxFireplaceTemplate (4caac0), g_topPiratePortraits
  (moved from PirateCaptainEncounter.h).
- The lane's "after consolidation" blocks are gone: PirateCaptainEncounter.h's (PushScreenId / PopScreenId replaced
  by PushScreenState / PopScreenState, g_pUnkOverlayNode by GameGlobals' g_pInterfaceRoot, the rest already in
  GameGlobals.h) and MaroonAndPrison.h's (g_timeOfDay, g_tavernBackgroundColor in GameGlobals.h; g_battleModelParent
  in battle/BattleShipMotion.h, now included).

Forwarders left: scene/Promotion.h (FUN_00482e60 / FUN_00483ca0 for town/Tavern.cpp); FUN_00482ca0 in
scene/TownInterior.h (for dance/Dance.cpp).

Bugs fixed under PIRATES_BUGFIX: the scene camera push (render/SceneLighting.h PushSceneCamera; NOTES 2026-11-13):
with no camera model the scenes popped a camera they never pushed, and without the named camera node ae5b0 pushes
nothing while the end pops: the camera stack ran below its bottom. Applied in this file, PirateCaptainEncounter and
MaroonAndPrison (four sites); menu/IntroScene, town/Governor and town/Tavern have the same pattern (lanes in progress).
Settled, not bugs: the camera model used after its NULL test (a failed new); `daughterBeauty & 3` (the only writer
is rand() % 3). Left: the island's unshown "@MONTH @NUM".

Engine code: none in the range. Engine-change note: none of this calls the added scene-object virtual.

Names unsure of: in checks/provisional_names.tsv (the character table's fields, the cues, the study state, the
letterbox, the crew-model helpers, the fog-depth pair). UnkSceneTriple (326ae8) is three floats, a shadow direction;
retype it when duel/Duel.cpp (which writes it as ints) is free.

Next in this lane: u041 scene/RescueAndRewards (5cc70, 5d2b0: untouched; 5d2b0 is 5104 bytes); u059 (the town
scene's drawing) belongs with this file's state.

## u059 scene/TownInterior (drawing) + scene/PlunderScene (2026-11-13)

State: 8 functions written and claimed: 0 identical, 4 match, 0 inlined, 4 open (all explained below); none
unwritten. The range is two things: 840f0..8537f is the town scene's drawing and dialog (written into
scene/TownInterior.cpp, beside BeginTownScene, whose state it uses); 85380..86980 is the plunder scene (the crew round
the loot, the specialist or crew who join, the surrendering captain, the division of the plunder), now
scene/PlunderScene. units.tsv: comment block and rows updated (u059 stays scene/PlunderScene).

- 840f0 `SetTavernLighting` (open): only the String destructor's header offset (+0xfffffff8), as CreateDaughterModel.
- 841b0 `PlayTownSceneAnimation` (match). It builds an AssetStream and destroys it unused (`unusedStream`): the
  original does.
- 842d0 `SetTownSceneText` (match).
- 842f0 `DrawTownSceneCharacters` (match). The tavern patrons' highlight block is one __forceinline helper
  (HighlightPatron) written out four times in the original.
- 84bd0 `DrawTownScene` (open): -0xfffffffd is the original's dead `flags & ~2` on its local walked flag, +0x24c our
  loop's end pointer over the cues; calls, globals and the other constants agree.
- 85380 `BeginPlunderScene` (open): only the String destructor's header offset.
- 862a0 `DrawPlunderScene` (open, inlining only): the original inlines QueueMusicIfIdle's
  AudioManager::PlayMusicIfIdle (-AudioCommand copy, -Post, +a08b0) and SetCameraNearFar (-SetViewFrustum, -ad820,
  +12840).
- 867b0 `EndPlunderScene` (match).

Header changes outside my own (buildcheck: TownInterior.h, PlunderScene.h, BattleSetup.h, ShipModelParts.h clean;
SceneLighting.h / TownScene.h show only WinMain.cpp / PauseMenu.cpp failing on g_unkHudModelVariant and
FUN_004bb2d0, which the render lane's SceneModel.h move took away, not these edits):
- game/GameGlobals.h: g_unkTownCameraModel (4bebcc) removed: it is g_townSceneModels[TSC_CAMERA]; renamed textually in
  town/Governor.cpp and town/Tavern.cpp (in progress, exact rename only). Added g_sceneTimeMs (4caac8),
  g_sceneSavedShadow (4e66c0, was TownInterior's static: the plunder scene saves into the same slot),
  g_sceneBackdrop (4caae4), g_unkSceneDialogState / Line / Ticks (4be9d8 / 4be9e0 / 4be9e4: town/TownScene's state,
  reset or counted here), g_messageBoxStartMs (46bb48, u018's).
- render/SceneLighting.h: PoseSceneCamera (inline; was a static in MaroonAndPrison.cpp, also inline in dance/Dance:
  replace its copy when the dance lane is free); includes render/SceneModel.h and render/Sky.h now.
- town/TownScene.h: QueueMusicIfIdle(script), the inline the scenes post each frame (AudioManager::PlayMusicIfIdle,
  queued; command 0x13 is AC_PlayMusicIfIdle). It replaces MaroonAndPrison.cpp's PostSceneSound; the same block is
  inlined in ui/MessageBox, land/RampartScene, ui/RetirementScreen, sailing/SailingRender, quest/TreasureMaps.
  g_bUnkAudioDisabled (4e8eff) is g_audioManager.m_queueDisabled (8e67b0 + 0x274f): merge when convenient.
- render/SceneModel.h: SceneModel::SetZBuffer (c0980; the free FUN_004c0980 in ShipModelParts.h removed, no caller).
- battle/BattleSetup.h: 81280 named DrawStudyFloorReflection (void; only caller here).
- game/CityQueries.cpp, game/GameState.cpp: call BeginPlunderScene / DrawPlunderScene / EndPlunderScene.

Forwarders left: scene/TownInterior.h FUN_004841b0 / FUN_004842d0 / FUN_00484bd0 (town/Governor.cpp, town/Tavern.cpp);
scene/PlunderScene.h FUN_00485380 / FUN_004862a0 / FUN_004867b0 (battle/ShipBattleCore.cpp).

Data: TownSceneCue is {character, x, y, heading, animation, timeMs, startMs}; g_townSceneCueTargets (4bee78) beside
it; slot 0 is the camera's (animation its distance, timeMs its height step). g_townSceneCharacters' flag bit 0 is
TSCF_WALK_MOVES_MODEL. The plunder backdrops are one 16-entry table by scene (326028; the "02" names are entries 3..5).
Names rows: checks/names/u059.tsv, including the folded NiPointer<T>::operator= (11ac30) and GetElapsedTimeMs's guard
under the name `??_B?1??GetElapsedTimeMs@@YAIXZ@51` (u017.tsv has it as ?$S3; cl names it either way).

Engine / library code: none in the range. Engine-change note: none of this calls the added scene-object virtual.

Bugs fixed: none new; BeginPlunderScene uses PushSceneCamera (the PIRATES_BUGFIX camera push). Oddities left alone:
- DrawTownScene zeroes g_townSceneCharacters[ch].animations[0] (a static table) when the step's animation has no
  length.
- DrawTownScene calls SetAnimationTime on what Draw returned, NULL for a model that failed to load; the candle of the
  divide-plunder scene is used unguarded after its new.
- The surrender scene indexes "sefd" by the captain's nation; a native (5) would read past it (callers pass 0..4 as
  far as read).
- DrawPlunderScene leaves the camera at near 50 / far 666 every frame (the frame after sets it back).

Names unsure of (checks/provisional_names.tsv): the TownSceneAnimation values other than the tavern's, TSCF_ /
TOWN_STEP_WALK, g_bTownSceneCuesWalk, g_townSceneActiveAnimation, the ePlunderScene names (from the backdrops and the
callers' arithmetic), PM_* slots, g_unkScene* trio, QueueMusicIfIdle, DrawStudyFloorReflection, SetZBuffer.

Next in this lane: 4f150 / 4fa40 (the wedding and the lost city cutscenes in u034's range, declared in
quest/DeliveryMissions.h); u041 went to sailing/LandingParty (see the sailing lane).

## u034's 4f150 / 4fa40 scene/WeddingAndLostCity, u057 scene/CrewModels, u092 (part) (2026-11-13)

State: 12 functions written and claimed: 0 identical, 2 match, 0 inlined, 10 open (all explained); u092 is not
written past ce080 (below).

scene/WeddingAndLostCity (new): `PlayWeddingScene(cityIndex, player, bride)` (4f150), `PlayLostCityScene(player)`
(4fa40). Both open by inlining only (checked with --diff): the original inlines PopWorldLights' Turn On / Off (Attach /
DetachAffectedNode), and in the wedding GetCameraNearFar and the closing SetCameraNearFar (-0x128, -FUN_004ff590,
-FUN_004ad820); -0xbbd / ~-0x66 are the loop bound written `<=` by the original's compiler. -FUN_004ae5b0
+PushModelCamera is another worker's rename with no names row yet. quest/DeliveryMissions.h includes the new header for
the forwarders `FUN_0044f150` / `FUN_0044fa40` (TODO(handoff): town/Governor.cpp and ui/CareerScreen.cpp, both in
progress). The lost city deletes its models without the NULL tests the original leaves out (it dereferences them
first); the wedding's skip also sets 4c827d (g_bUnkHunterGoneCueFlag: the name is wrong, what it is is not read).

scene/CrewModels (u057; the plan's name is right): 1 match, 8 open.
- 813f0 `LightTavernCharacter` (match).
- 81560 `CreateCrewmanModel(kind, index, seed, crew2a*, crew6a*, crew6b*, nation, parent)` (was FUN_00481560; nation
  in ECX, parent in EDX): the eleven scenes' crewman tables (CrewmanScene, CREWMAN_*), all 16 tables named (u057.tsv).
- 820e0 `CreateGovernorPropsModel`, 82200 `CreateGovernorModel(city, nation, texture)` (nation in EAX, city in ECX),
  823f0 `CreateMayorModel(city, nation)`, 82560 `CreateShipwrightModel(city, nation)`, 826a0
  `CreateButlerModel(nation)`, 82830 `CreateBartenderModel`, 82a00 `CreateCrewModel(nation, kind, city)` (nation in
  EAX; CREW_MODEL_BARMAID_DUEL / SHIPWRIGHT / MAYOR / MERCHANT added).
- All eight open only on -FUN_004bf760 +ReplaceTexture (the render lane's rename of bf760 has no names row yet: one row
  fixes them), the String destructor's header offset (+0xfffffff8: 820e0, 82560), and in 82830 our compiler calling
  SceneModel's inline constructor once (+FUN_004baa30) where the original inlines it. CreateCrewmanModel calls
  GetElapsedTimeMs out of line in the original and inline in ours (game/GameGlobals.h).
- GetCrewModelNation stays inline in the header for TownInterior's inlined copies.
Callers updated (scene lane): TownInterior, MaroonAndPrison, PlunderScene (its PLUNDER_CREW_* enum is gone),
WeddingAndLostCity; also LoadCharacterModel / ReplaceTexture for the FUN_004af680 / FUN_004bf760 forwarders in all
scene files. Forwarders left in scene/CrewModels.h: `FUN_00481560` (duel/Duel.cpp, sneak/SneakAroundTown.cpp),
`FUN_00482200` / `FUN_004826a0` (dance/Dance.cpp). Removed: scene/PlunderScene.h's three (ShipBattleCore and
BattleCannon call the names). scene/Promotion.h stays (town/Tavern.cpp still calls FUN_00482e60 / FUN_00483ca0);
scene/TownInterior.h's FUN_00482ca0 stays (dance/Dance.cpp).

u092 (scene/TownScenery, the plan's name is wrong; units.tsv comment block says where its parts go):
- ce080 `TextFormatter::GetLanguageFileSuffix` written in core/TextFormat.cpp (match; claim in TextFormat.tsv).
  input/Input.cpp calls the member now; scene/TownScenery.h keeps the free forwarder for platform/MovieAndGamepad.cpp.
- Not written: cd340..cddf0 (a PCX decoder cd340 into the statics 4c95e0..4c95f8, its file loader cd5d0, four texture
  makers cd6d0 / cd860 / cda50 / cdc50 padding to powers of two into NiPixelData, and cddf0 the interface texture by
  name, which many units call): one render/ file. ce190..ce700: the game's TextFormatter subclass (vtable 70db70; g_struct1
  is one): ce5c0 its SelectDefaultLanguage (calls the base's, then on 19 September, Talk Like a Pirate Day, sets
  4cac15 and clears g_bCanadian; switches 9 <-> 6 by g_bCanadian), ce640 GetStringTableName (none for language 6),
  ce670 its destructor, ce700 NiTArray<int>'s deleting destructor (engine template: identify, do not transcribe),
  ce190 the name-line reader NameTables calls, ce3d0 not read. Introducing the subclass changes core/TextFormat.h
  (g_struct1's type), so it wants the core owner's eye. ce730 BenchmarkSystem (6.1 KB, WinMain's) -> platform/.

Bugs fixed under PIRATES_BUGFIX (NOTES 2026-11-13, scene lane): CreateCrewModel's read past
g_bCrewModelHasPirateNation for kinds 8 and 9; DrawTownScene's store to animations[0] instead of the cue's step (the
previous worker's candidate: not a deliberate reset). Settled, not bugs: the surrender scene's "sefd"[nation] (callers
pass nations below NAT_Pirate), the divide-plunder candle's unchecked new (allocation failure only). Left alone: the
"crew_N_dds" spellings in the tavern texture tables, the crew_3a variant the generic path never applies, the missing
crew_2a_var3_tav.dds, myster_stran_0.kfm for city -1 (all in NOTES).

Header changes outside my own: quest/DeliveryMissions.h (the two declarations replaced by the include),
core/TextFormat.h (comment), scene/TownScenery.h (comment). buildcheck: CrewModels.h, WeddingAndLostCity.h,
DeliveryMissions.h, TownScenery.h clean; PlunderScene.h and TextFormat.h fail only in town/Tavern.cpp
(FUN_004ae210) and sailing/SailingRender.cpp (SpyGlass members), other lanes' edits in flight.

Engine code: ce700 (NiTArray<int> deleting destructor). Engine-change note: nothing here calls the added scene-object
virtual.

Next in this lane: the rest of u092 (above), or town/TownScene's 86990 (calls CreateMayorModel) when the town lane
is free.

## u092 rest (core/TextFormat, render/InterfaceTexture, platform/Benchmark) and u056's study floor reflection (2026-11-13)

State: 15 functions claimed: 1 identical, 10 match, 2 inlined, 2 open; ce700 engine (not transcribed). u092 is
finished; scene/TownScenery.h only forwards (TODO(handoff) for the files still calling FUN_004cddf0 /
GetLanguageFileSuffix).

core/TextFormat: **`PiratesTextFormatter : TextFormatter`** (vtable 70db80, four overrides; `g_struct1` is one,
defined in TextFormat.cpp with the two word tables before it, as the image has them): ce080 GetLanguageCode (was
TextFormatter::GetLanguageFileSuffix: it is the override of the base's slot 0; match), ce3d0 OnTextFormatted (Talk
Like a Pirate Day and the Canadian ", eh?", NOTES; inlined: the original inlines String::Delete), ce5c0
SelectDefaultLanguage (match), ce640 GetStringTableName (identical), ce670 = `~TextFormatter` (non-virtual; match),
ce190 `ParseNameRecord(const String*, stringp*)` (open: the original inlines the second String assignment, ours calls
operator=; same behaviour). ce700 is NiTArray<int>'s deleting destructor (names row). The member forwarder
`PiratesTextFormatter::GetLanguageFileSuffix` stays for pedia/PediaPages.cpp, input/Input.cpp, pedia/PediaIndex.cpp
(being edited; NameTables calls GetLanguageCode).

render/InterfaceTexture (new): DecodePcx cd340, LoadPcx cd5d0 (inlined: AssetStream GetLength / Read inline in the
original), CreatePcxTexture cd6d0, CreateTgaTexture cd860, CreateSnapshotTexture cda50, CreateScreenShotTexture
cdc50, `LoadInterfaceTexture(name, x, y, int* width, int* height)` cddf0 (was FUN_004cddf0): all match. Callers
updated: game/EventLog, scene/PirateCaptainEncounter, scene/PlunderScene; the other ~20 (battle, duel, land, menu,
quest, render, sailing, town, ui, platform files, all in progress) still call FUN_004cddf0 through
scene/TownScenery.h. The snapshot reads the render target's colour surface through a derived accessor
(RenderTargetSurface: the engine keeps NiDX9RenderTarget::m_pkRenderTarget protected); every vtable offset checked
against the original.

platform/Benchmark (new): `void BenchmarkSystem()` ce730, open only by inlining (the original inlines
SceneModel::GetRoot's background-load wait at every use, SetCameraNearFar and ~FFontText; the frustum constants and
the camera's +0x214 / +0x154 agree). **What it does**: pixel shaders below 1.0: g_bIsSlowMachine = true,
g_waterDetail = 0, g_objectDetail = 0, done. Otherwise it loads the four governors' studies (ts_f/e/s/d_gov.nif) and
ground.nif, gives the studies the TownSneakZPass shader and precaches them, makes 16 copies, sets the town sneak's
eight-light constants, shows "Performing profile...", then times 32 frames: 16 that each add one more copy (4 x 4
grid at a tenth of size), drawn with the TownSneakZPass and TownSneakEightLight passes plus the shadow manager, then
16 of two passes each from a low slanting camera. It shows the time in ms; over 5000 ms: g_bIsSlowMachine = true,
g_waterDetail = 1, g_objectDetail = 0. Under 5000 ms nothing is changed. AttachChild / DetachChild / Click are at
+0x70 / +0x74 / +0x70 in the original (the added scene-object slot); the added virtual itself is not called.

scene/TownInterior: SetUpStudyFloorReflection 811d0 and DrawStudyFloorReflection 81280 (match both; ~0xb / 0xa is
`> 10` against the original's `>= 11`). Declarations moved from battle/BattleSetup.h to scene/TownInterior.h; the
TODO in battle/BattleSetup.cpp removed.

Header changes outside my own: core/TextFormat.h (subclass, ~TextFormatter, LANGUAGE_ENGLISH_LAST, ParseNameRecord;
GetLanguageFileSuffix gone from the base), core/String.h (`IsAlnumChar` inline, `<ctype.h>`; String.cpp's static
copy removed), game/GameGlobals.h (`extern PiratesTextFormatter g_struct1`; 4cac15 renamed g_bTalkLikeAPirateDay with
a TODO(handoff) reference alias `g_bUnkFencingSword` for duel/Duel.cpp; `g_bUnkSnapshotTaken` 4ca9b8),
render/SneakLighting.h (FUN_004db3d0 takes (const char*, int, NiAVObject*)), battle/BattleSetup.h,
scene/TownScenery.h. buildcheck of all of them: no error from these; the failures are other lanes' in flight
(AudioManager.h AC_SetUnk40, Sound.h MusicCue, ShipShaders.cpp SetCameraNearFar).

**g_struct1 is not renamed**: the tree was being edited in bulk the whole time (a dozen of the 60 files changed within
the minute when I checked twice). Proposed name `g_textFormatter`; do it in a quiet moment (exact textual rename,
plus a names row for 4e9f58).

Bugs: fixed under PIRATES_BUGFIX (NOTES): the crew tavern textures' "crew_N_dds" (image bytes checked; the models'
.nif files name crew_N.dds and the _tav files exist): **changes looks**, half the tavern / plunder-division crewmen
get their tavern-lit textures. Left alone (NOTES): DecodePcx's dead bounds computed from uninitialised rows,
CreatePcxTexture ignoring a failed load (no shipped trigger), CreateTgaTexture's unchecked strcpy, the snapshot's
leak on failure, BenchmarkSystem's fov of 1.047 degrees (frames the grid).

Names unsure (provisional): PiratesTextFormatter, ParseNameRecord, LANGUAGE_ENGLISH_LAST, g_bUnkSnapshotTaken,
SNAP_ALL_BITS / SNAP_HIDDEN_BITS, the Benchmark helpers.

Next in this lane: town/TownScene's 86990 when the town lane is free; the g_struct1 rename.
