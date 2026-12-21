# Lane: battle (handoff)

The ship battle: the table of battle ships (`g_battleShips`, two sides of four, 0x4a8 bytes each, index
side * 4 + slot), its loop (DoShipBattleCore, u055), movement, firing, effects and HUD.

## u053, battle/BattleShipMotion, 2026-11-13 (wave 3)

State: 7 functions written: 0 identical, 5 match (IsLandAt, DrawBowFroth, DrawShipWake, SpawnBattleEffect,
BlastOverboard), 2 inlined (DrawBattleButtons: GetRoughDistanceFromComponents; GetPointOfSailSpeed: Sign), 0 open.
2 not written (core's String members, below). DrawShipWake's FUN_004be9c0 arguments (12 corner coordinates in one
call) are taken from the decompiler's order; the gate does not check argument order.

### What the unit is

76130..774f4 less the two String members at its start. Not ship motion as such: the battle's land test, its HUD
buttons and compass, the bow froth and wake of each ship, two effect pools (debris thrown overboard, and the
20-entry effect pool spawned on a ram) and the point-of-sail speed table lookup. The file name is kept; a better
one would be BattleEffects.

- 75ff0 `String::AppendChar` and 76050 `String::Left(count)` (result in ESI, source EDI, count ECX) are core's
  (u108 / the consolidation worker); not written. `string_appendChar` stays declared in BattleShipMotion.h only for
  core/Remarks.cpp (TODO(handoff)); `FUN_00476050` is gone from the header (the core files declare their own).

### Names

IsLandAt (76130), DrawBattleButtons (76190), DrawBowFroth (76630), DrawShipWake (76790), SpawnBattleEffect (76ea0),
BlastOverboard (76f10, Adam's), GetPointOfSailSpeed (77450, was UnkSpeedVsWind; a forwarder under the old name
stays in the header for sailing/MoveShip.cpp). Globals and the new types (BattleDebris, BattleEffect,
BattleButton, eDebrisType, eShotType, eBattleButton) are in BattleShipMotion.h; rows in checks/names/u053.tsv.
Unsure: SpawnBattleEffect / g_battleEffects (what the effect is), g_wakeMaterial / g_wakeFoamMaterial,
g_bowWaveModels vs g_bowFrothModel (which is which), g_battleCompassFrame, g_battleModelParent,
g_unkDebrisThrownCount.

### Header changes outside the unit

- render/EffectManager.h: `class SceneModel` (0xc0 bytes, virtual dtor, ctor at baa30, width / height at
  +0x34 / +0x38) replaces the free `FUN_004baa30`; the same class is game/ShipSpawn.cpp's local `HudModel` and
  the 0xc0-stride HUD / prefab arrays. `kHudModel(SceneModel*, x, y, scale %, rotation deg)` with an int forwarder
  for ShipSpawn / GameState; `FUN_004bbc10(model, x, y, z, angleX, angleY, angleZ, a8, timeMs, size)` (size was
  in EDX); `DrawSceneModelScaled` (the inlined helper; ShipSpawn.cpp's static `DrawHudModelScaled` is the same).
  Another worker is on this header at the same time (SceneModel::GetRoot = baaa0).
- render/ShipModelParts.h: `FUN_004be9c0(material (ECX), 4 x {x, y, z}, 4 x {u, v}, 4 colours)`;
  `FUN_004c1000(model (EAX), name, NiPoint3* out (EBX))` re-added (it had been dropped from the header).
- render/ShipModelSetup.h: `FUN_004bc9c0(SceneModel* (ECX), const char* nationCode)`.
- town/TownScene.h: `FUN_00488b00(int* sound, int soundId, NiPoint3 position, ...)` (plays a positioned sound).
- terrain/LandscapeConfig.h was rewritten by its own worker meanwhile: e7510 / e7760 are
  `LandscapeManager::GetGroundHeight` / `IsSurfaceTypeAt`, `this` = g_pUnkCameraController (32cd78). So
  `UnkCameraController` (game/CityEconomy.cpp, GameState.cpp) **is LandscapeManager**; the global should be
  renamed g_pLandscape at consolidation.

For off-limits files (after consolidation), declared in BattleShipMotion.h:
- game/GameGlobals.h: kCursorX / kCursorY (4dc30c / 4dc310), g_pointsOfSail [9][16] (324238), g_nationCodes[8]
  (325694), g_pUnkCameraController as LandscapeManager* (32cd78).
- game/GameTypes.h: battleShip +0x52 is a short of its own (read here as HIWORD(field_50); nonzero turns the sail
  keypad lights off); field_70 / field_1D8 / field_340 are the wake history x / y / heading, 90 samples newest
  first; GF_Unknown6 (0x40) is "the compass rose turns with the ship"; the BattleDebris / BattleEffect structs,
  if they are to live there.

### Oddities left alone

- DrawBattleButtons: with the rose fixed (GF_Unknown6 clear) it is drawn turned by one angle unit (the constant is
  360 / 2^32 degrees, not 0).
- g_battleButtons in the image holds only the compass (id 7) before the -1; the sails (10) and status (15)
  branches are unreachable unless the table is rewritten at run time.
- BlastOverboard tests the slot as busy by x != 0, decides the splash by `type == 0 || debris.type == 1` (one
  argument, one stored field: as the instructions have it).
- DrawBowFroth reads the root node's scale at +0x68; stock 1.1.2 has m_kLocal.m_fScale at +0x64 (the engine's
  4-byte shift, NOTES 2026-11-12 night). Written as GetScale(); the gate does not see the offset.

### Next in this lane

Read the debris / effect pool updaters in DoShipBattleCore (u055) against BattleDebris / BattleEffect; the
velocity / rotation / spin field names are placeholders until then. (Done by u055, below.)

## u055, battle/ShipBattleCore, 2026-11-13 (wave 3)

State: 1 function, written whole (7a040..7fd1c, nothing left unwritten): DoShipBattleCore, **open** (sim 0.34,
6804 / 6890 instructions). Every callee difference is a helper the original inlined (MeasureTextScaled,
GetElapsedTimeMs, GetAnimationKeyTimeMs, SetCopperPlating, SceneModel::FUN_004bc950, the inline SceneModel
constructor, AudioManager::Pause / Resume, FUN_0045a120, rand1, Sign, GetRoughDistanceFromComponents,
NiPointer::operator=) plus PauseMenu::Run, which menu/PauseMenu.h gives inline while the original calls b21a0;
the constant differences are cl's folding of one angle expression and struct-relative operands. Details and the
oddities in NOTES.md (2026-11-13, u055). Claim open in checks/claims/ShipBattleCore.tsv.

### Structure (one function, as the original)

Setup (simulator intro and ships when forReal is 0; pools cleared; wakes seeded; models cloned per side / slot:
g_battleHullModels from g_shipTypeModels, g_battleDeckModels from g_shipBattleModels (*-battle.kfm), smoke);
then the frame loop: camera (boarding fade + orbit / GF_Unknown11 orbit of the enemy / GF_Unknown6 chase camera /
overview), cloud and water, per ship (panel, AI turn, motion, heel and swell, hull + deck placement and their
animations, wreck and sinking, wake, smoke, burning down, **the effect pool**, salvo smoke, its 24 cannonballs:
muzzle, flight, splash / hit, hit test and damage table, sails and reload, the salvo), boarding, **the debris
pool**, wind, input, frame end. Restart (simulator "play again") and the exits (leave / surrender / melee) are
labels in the outer loop.

### Names

DoShipBattleCore(int forReal); ShowCrewOnDeck (78690), ModelsCollide (c1a50). The battle's globals are in
ShipBattleCore.h (rows in checks/names/u055.tsv), u016's prefab models in sailing/ShipWakeFx.h. BattleDebris fields
settled: velocity (x, y, up), rotation / spin, animationTimeMs, ticksInWater; BattleEffect.kind is eBattleEffectKind
(0 explosion, 1 the cannon-hit impact a ram spawns). battleShip fields named in GameTypes.h (burnFrames,
sailChangeLeft / Length, wreckTimeMs, sinkTimeMs, listTarget, list, steerHeading, sailTrimTimeMs, wakeX / Y /
Heading) and BSF_InBattle / BSF_Sinking; shipType's collision box fields. Unsure: see checks/provisional_names.tsv.

### Header changes outside the unit

game/GameTypes.h (above), game/GameGlobals.h (g_unkCameraDistance 45a120, g_pointsOfSail; g_unkSpecialistChanceScale
renamed g_crewRescued, also in game/CityQueries.cpp and u042's names row), battle/BattleCannon.h (FUN_00477500,
ShowCrewOnDeck, FUN_00478730), battle/BattleSetup.h (80a80, 80cd0, 80f90), render/EffectManager.h (m_bUnk25,
SceneModel::FUN_004bcc10 member), render/ShipModelSetup.h, render/ShipModelParts.h (bf070, c0be0, c1360),
render/BackgroundObjects.h (ModelsCollide), render/HudDraw.h (FUN_004ae900), town/TownScene.h (kHudPanel,
FUN_00489040), sailing/SailingHudText.h (FUN_00463cd0), sailing/ShipWakeFx.h (prefab externs). The camera globals
use GameGlobals' names: 45a138 / 45a134 g_cameraTargetX / Y, 45a128 / 45a124 g_cameraAimX / Y (duel/Duel.h still
calls 45a128 g_cameraTargetX: the duel lane's to fix). The after-consolidation blocks of this lane (u053's in
BattleShipMotion.h, u055's) are moved and deleted; u053's dead forwarders (UnkSpeedVsWind, string_appendChar) removed.

Still in ShipBattleCore.h for an in-progress lane: corrected FUN_004a5740 / FUN_004a60e0 / FUN_004a6680 (audio
lane, audio/AudioEmitters.h); move them there when the audio lane finishes.

### Bugs

Fixed (PIRATES_BUGFIX): "Broadside Ready" is overwritten at once by "@NUM guns loaded". u053's BlastOverboard
splash test is not a bug (debris.type equals type there). Left alone, listed in NOTES: the effect pool aged once per
ship per frame, the muzzle effects turning with the ship's first ball's heading, a crew hit updating the hull model's
crew, the never-reached out-of-range model read for target slots 2 / 3.

### Next in this lane

u054 (battle/BattleCannon: FUN_00477500 ship motion, FireCannon, FUN_00478730 the enemy's turn) and u056
(battle/BattleSetup: CreateBattleShipsAndDoBattle, which owns the model arrays' creation and release).

## u054, battle/BattleCannon, 2026-11-13 (wave 3)

State: 5 functions, all written: 0 identical, 2 match (CheckBattleShipsOnReef, ShowCrewOnDeck), 3 open by codegen
only, read and explained:
- MoveBattleShip (77500): the original inlines SetCottonSails (bc790 on the low-detail model, then bc5c0); the
  constants are cl's other shapes for `sail >= 100 ? 5 : 2` and `upgrades >> 1 & 1` (SAR for SHR on the signed enum).
- FireCannon (77cb0): constants only (`specialists & SP_Gunner ? 75 : 100` built with NEG / AND -25).
- RunBattleShipAI (78730): Sign inlined in the original; constants from other shapes of the same expressions
  (`bearing >= 0 ? -45 : 45 degrees`, the escape range's ternary, `SF_HasTopPirate` tested as a byte). The call
  sequence matches the original's one for one.

### What the unit is

77500..79ffc, exactly the dispatch's range: the battle ship's frame (helm, turn, speed, move, reef damage), one
gun of a broadside, the reef check during a battle (called from sailing/FleetAndLandmarks' DrawMapCellFeatures),
the crew shown on deck, and the enemy captain's AI. No engine code.

### Names

MoveBattleShip, FireCannon (kept), CheckBattleShipsOnReef, RunBattleShipAI (returns eBattleTactic, -1 / -2),
g_battleTactics (32582c, [sails][crew][guns]), g_framesSinceCannonFire (4b99a8, was g_unkBattleTicks),
g_shotModels (4cc198, sailing/ShipWakeFx.h, was GameGlobals' g_unkCannonBallArr). battleShip fields: tilt ->
turnRate, listTarget -> helm, list -> helmShown; sailChangeLeft is the enemy's sail spread (50..100) too;
BSF_Astern (4). Named from bodies read in other corpora: PlayHelmSound (a62f0), PlayCannonBallSound (a6490),
PlayBroadsideSound (a6500), IsRichPrize (afe00), ShowNumberedNodes (dad10). Rows in checks/names/u054.tsv.
Unsure: eBattleTactic's BT_Board (the AI also uses it to close the range), g_framesSinceCannonFire.

### Header changes outside the unit

- game/GameTypes.h: the battleShip fields above, BSF_Astern; game/GameGlobals.h: g_unkCannonBallArr removed.
- audio/AudioEmitters.h: u055's block moved in (FUN_004a5740 / FUN_004a60e0 / FUN_004a6680 corrected), and
  PlayHelmSound / PlayCannonBallSound / PlayBroadsideSound replace a62f0 / a6490 / a6500.
- render/Sky.h: ShowNumberedNodes(NiAVObject*, prefix, prefixLength, first, last) replaces FUN_004dad10.
- render/HudDraw.h: bool IsRichPrize(int shipIndex) replaces FUN_004afe00.
- sailing/ShipWakeFx.h: g_shotModels.
- battle/BattleShipMotion.h: SceneX / SceneY and GetShotRange (moved from ShipBattleCore.cpp's statics);
  battle/ShipBattleCore.h: eBattleSound (BSND_*, moved from the .cpp, + BSND_Reef) and PlunderSceneLight (moved:
  scene/PlunderScene.h was rewritten by its own worker meanwhile and has no room for it).
- battle/ShipBattleCore.cpp: the renames, SetFlagTexture, the plunder scene's new names (BeginPlunderScene /
  DrawPlunderScene / EndPlunderScene, ePlunderScene), IsRichPrize instead of its inlined copy, GetShotRange, the
  crew-hit fix. battle/BattleShipMotion.cpp: HeadingToDegrees (render/Sky.h) instead of its AngleToDegrees.
- Forwarder left: `FUN_00478410` in BattleCannon.h for sailing/FleetAndLandmarks.cpp (in progress).
- render/SceneModel.h's Clone is now `Clone(bool)`: u032's names row for bb500 still has the int signature, so the
  gate shows -FUN_004bb500 +Clone (the SceneModel worker's to update).

### Bugs

Fixed (PIRATES_BUGFIX; NOTES 2026-11-13, u054): the merchant flagship's cover test reads the player's empty slot 2
for the escort's type (`side + 1` for `side * 4 + 1`); the crew hit's ShowCrewOnDeck goes to the hull model (u055's
candidate; ShipBattleCore.cpp). u055's other two candidates (effect pool ageing, ball 0's heading) settled as left
alone; reasons and the oddities in NOTES.

### Next in this lane

u056 (battle/BattleSetup).

## u056, battle/BattleSetup, 2026-11-13 (wave 3)

State: 9 functions in the range, 7 written: 0 identical, 4 match (GetSinkingShipOpacity, TurnOffWorldLights,
TurnOnWorldLights, RestoreWorldLights), 3 open by inlining only:
- CreateBattleShipsAndDoBattle (7ff00): the original inlines IsLandAt (e7510 + e7760) except at the own escort's
  check; the call order otherwise matches.
- BeginBattleScene (80a80) / EndBattleScene (80cd0): the original inlines SetWaterTexScale and
  Water::SetShipBattle (ours calls e4370 / e4530).
2 not written: 811d0 SetUpStudyFloorReflection and 81280 DrawStudyFloorReflection (the governor's study floor
reflection: scene lane, g_studyFloorReflection's class d4eb0 / d4fe0, u095); the cut is marked in BattleSetup.cpp.

### Names

BeginBattleScene (80a80), EndBattleScene (80cd0), GetSinkingShipOpacity (80f90); g_bKeepBattleModels (4b99ac, was
g_unkBattle99ac), g_f4DepthsSea / g_f4DepthsBattle (3270e8 / 3270f8, game/GameGlobals.h). Rows in
checks/names/u056.tsv.

### Header changes outside the unit

game/GameGlobals.h (the two depth vectors). BattleSetup.h: PushWorldLightsOff and PushWorldLightsOn now make the
g_bUnkSceneLightsAttached store (NOTES 2026-11-13, u056); PopWorldLights does not. The explicit stores right after a
push in menu/IntroScene, dance/Dance, duel/Duel, scene/PlunderScene, scene/MaroonAndPrison, scene/TownInterior,
scene/PirateCaptainEncounter and quest/VillainQuests are now redundant: drop them when those files are free.
ShipBattleCore.cpp and BattleCannon.cpp call the new names (no forwarders).

### Next in this lane

The lane's ranges are written except 811d0 / 81280 (above). Open questions in NOTES (u054, u056): the sinking
opacity by raw type, the escort's copied damage, the hunter reset on the escort.

## u039 (the plan's battle/BattleReset), 2026-11-13 (wave 3)

State: 12 functions in the range, 9 written: 1 identical (ReleaseShipModels), 6 match (FliesCaptainsFlag,
DrawMapBowFroth, UpdateShipWake, GetShipModel, FireMapShot, UpdateMapShots), 2 open, read and explained:
- UpdateDolphins (5a160): the original ends the dolphin loop on the depth counter (-0xffffff3d, -195) where ours ends
  on a pointer into g_dolphins (+INT_008b998c); 6000000 and 8000000 are named as a function / g_landDirsMap+ on the
  original's side (+0x5b8d80, +0x7a1200). Calls and their order match; Sign is inlined at its first use only, as in
  the original.
- ReadTextAssetLines (59f80, core/TextFile.cpp): ours inlines TextFileStream::Close (defined in the same file); the
  original, in another object, calls it (12970). Same calls otherwise.
3 not transcribed (engine template): 5a050 / 5a0b0 / 5a100, NiTArray<String>'s destructor, constructor (this in ESI,
size in EDI, grow in EAX) and deleting destructor.

### What the unit is

Not battle code. 59f80 a text helper (-> core/TextFile, next to ReadTextLines). The rest is the world map's: the ship
models (20 clones of the hull kinds' models handed to ships by frame), the bow froth and wake, the "captain's own flag"
test, the dolphins and the cannon shots. New files: **sailing/MapShips** (5a120, 5a7c0, 5a940, 5aa10, 5ac10),
**sailing/Dolphins** (5a160), **sailing/MapShots** (5ac90, 5ae30); checks/units.tsv: u039 -> sailing/MapShips with a
note for the split. battle/BattleReset.h is a forwarding header now (below).

### Names

FliesCaptainsFlag (5a120: villain, or top pirate 1..9; never the fleet), DrawMapBowFroth (5a7c0), UpdateShipWake
(5a940, now `void (SceneModel*, bool keep, shipIndex, timeMs)`: the original returns garbage in AL, no caller reads it),
GetShipModel (5aa10, `bool assign`), ReleaseShipModels (5ac10, was UnkResetDataBeforeShipBattle), UpdateDolphins,
FireMapShot (5ac90: height in ECX), UpdateMapShots. Globals: g_shipModelKinds / Owners / LastOwners / UsedTicks /
g_shipModels (were g_unkShipClasses / g_unkShipIndexes / g_unkShipIndexes2, moved from GameGlobals.h to MapShips.h),
g_dolphins / g_dolphinModel / g_dolphinSplashModel, g_mapShots (477060, was GameGlobals' int g_unkPortEntryTable[288]:
it is 32 MapShot records), g_dustImpactModel (sailing/ShipWakeFx.h), g_bowWaveDepths (battle/BattleShipMotion.h).
`NextShipModelFrame()` (MapShips.h, forceinline) is the owners -> last owners copy the original inlines in
ReleaseShipModels, the sailing loop (71e00) and 6b790 / 6b8d0 (u048): use it there. Rows in checks/names/u039.tsv;
unsure ones in checks/provisional_names.tsv.

### Header changes outside the unit

- game/GameGlobals.h: g_unkShipIndexes2 / g_unkShipIndexes / g_unkShipClasses and g_unkPortEntryTable removed.
- core/TextFile.h: ReadTextAssetLines. sailing/ShipWakeFx.h: g_dustImpactModel. battle/BattleShipMotion.h:
  g_bowWaveDepths.
- battle/ShipBattleCore.cpp: FliesCaptainsFlag, DrawMapCells (sailing/MapCells.h) instead of SailingHudText's
  forwarder; sailing/SailingHudText.h deleted (it had no other includer). game/CityQueries.cpp: ReleaseShipModels.
- buildcheck: battle/BattleReset.h, sailing/ShipWakeFx.h clean; game/GameGlobals.h: 7 failures, all other lanes'
  work in flight (audio renames, SceneModel::HideNode, SetCameraNearFar, core/Angles.cpp), none from these names.

### Forwarders left (battle/BattleReset.h, for in-progress files)

FUN_0045a120, FUN_0045a7c0, UnkResetDataBeforeShipBattle, FUN_0045ac90 and `#define g_unkPortEntryTable g_mapShots`,
plus the includes, for platform/MovieAndGamepad.cpp (ReadTextAssetLines: only the include), quest/VillainQuests.cpp,
sailing/FleetAndLandmarks.cpp, MapCells.cpp, MoveShip.cpp, SailingLoop.cpp, scene/MaroonAndPrison.cpp,
town/TradeScreen.cpp. Each of those should include the new header it uses and call the new name; then delete
BattleReset.h.

### Bugs / oddities

None fixed. Left alone:
- GetShipModel returns &g_shotModels[0] (the round shot) when all 20 slots are held this frame: the ship is drawn
  with the cannonball model (and its flag / pennant calls go to that model). A fallback, not a crash.
- UpdateMapShots: a shot that hit and then lands in water near no town draws the splash at `frame * 50` ms where every
  other effect uses the time since landing; and it checks the impact model's duration for it. Visual only.
- Map shots are tested against g_ships[0..3] only (the first four fleet ships); a hit damages a fleet ship more often
  the further down the fleet it is (`rand1(5 - difficulty) <= index`); a wrecked flagship is left at 90 hull.
- The dolphin leap 21 moves at two thirds of the speed (`speed / -3` in the original's arithmetic).

### Next in this lane

The battle lane's ranges are written except 811d0 / 81280 (u056's, the study floor reflection; scene lane material).
