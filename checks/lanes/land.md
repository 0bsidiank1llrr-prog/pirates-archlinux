# Lane: land (handoff)

The land battle: setup and troop placement (u019), the scene (u020), the turn loop and HUD (u021), combat and
figure movement (u022), input (u023), the grid helpers in u075.

## u022 land/LandBattleCombat, 2026-11-13

State: 2 functions written, 0 identical / 0 match / 0 inlined / 2 open / 0 not written. Both open only for
reasons read and explained:

- 36ac0 `FindNearestLandUnit`: the original unrolls the 16-unit loop by four (-0x530 / +0x14c) and inlines the
  rough distance.
- 36c30 `UpdateLandBattleSide`: inlining only. The original inlines SafeGetAxisAlignedDistance (the -0x7d00 /
  -0x7fffffff / GetAxisAlignedDistance), GetLandTerrain / GetLandTerrainAtCell (-0x2134, g_landTerrain),
  DrawHudTextCentred, rand1, Sign and the rough distance; the + mask constants are AND / OR immediates the gate
  filters on the original's side only. Flank test: ours computes (facing - enemy.facing - 4) & 7, the original
  (facing ^ ~3) - enemy.facing & 7: equal in the three bits kept. Ground height goes through
  `g_pUnkCameraController->GetGroundHeight` (e7510, LandscapeManager, the terrain lane's).

Edges: 36ac0..38e0d, exactly the dispatch range; u021 ends before it, u023 (38e30) after.

### Shared structures (build on these)

`land/LandBattle.h` is the lane header: `LandUnit` (0x14c bytes, all fields placed; size checked),
`LandUnitType` (7-byte rows of 325418), `g_landUnits[2][16]`, `g_landTerrain[16][16]` ([gridX][gridY]),
`g_landUnitModels[][5]` (SceneModel*), the lane's globals (4ca95c..4ca981, 46c57c..46c5dc, 325520..325534,
46c36c, 46c460, 4c7190), and the enums `eLandUnitFlags` (LUF_), `eLandFigureAnim` (LFA_, the one-character
animation codes), `eLandTerrain`, `LUT_Cavalry`, LAND_* constants. Globals are declared there, not in
GameGlobals.h: they are this lane's. Field and global meanings, with evidence, in checks/names/u022.tsv.

### Header changes outside my unit

- land/LandBattleSetup.h (u019, provisional): real prototypes for the helpers u022 calls: `LandGridX`,
  `LandGridY` (31930 / 31970), `GetLandTerrain` (319b0), `GetLandTerrainAtCell` (31a30), `HasLineOfSight`
  (31a60), `GetFormationPosition` (31bc0), `FindLandUnitAt` (31e50; side in EDI). Read from u019's bodies and
  u022's call sites; register order in names rows.
- audio/TimeOfDayAudio.h (u074, provisional): a90a0 / a91e0 / a9270 / a93b0 renamed PlayLandUnitFireSound,
  PlayLandFigureDeathSound, PlayLandUnitRoutSound, PlayLandEnemySightedSound (unit in EAX). Nothing else
  called them.
- buildcheck: LandBattleCombat, menu/IntroScene, town/Tavern pass; game/GameState.cpp fails on consolidation
  errors (UnkCameraController redefinition, g_shipWakes, stringp) not related to these headers.

For game/GameGlobals.h (after consolidation), declared in land/LandBattle.h: `g_cameraTargetX` / `Y` (45a128 /
45a124), `g_pUnkCameraController` as LandscapeManager* (32cd78; battle lane: rename g_pLandscape). Also there,
for the core timer: `GetElapsedMs()`, the inline whose local static is g_lastSystemTicksMs and whose guard is
g_bLastSystemTicksMsInitialized (the same expansion is in u020 / u023).

No forwarders left. No engine or library code in the range.

### Bugs and oddities

No PIRATES_BUGFIX. Left alone (could be tuning):
- "Forest: /3" for a cavalry defender in forest divides Defend by 2; for the attacker it divides by 3.
- "Morale +@NUM" shows the panic difference / 25 and adds / 20, on both sides.
- the nearest-friendly-unit distance is computed every targeting pass and never used (the original computes it
  too).
- on difficulty 0 a charge the attacker loses the dice on still succeeds unless attack < defend.

### Unsure names

All in checks/provisional_names.tsv; the weakest: LandUnit::unk08, lastSeenX/Y (may be a marker position),
figureGone, stepCounter, LUF_StayVisible, LUT_Cavalry (no string names type 3), g_landNewTurn, g_landUnk97C.

### Next in this lane

Start with u019 (LandBattleSetup): it owns the helpers whose prototypes are now in its header and fills
LandUnit (31c80); confirm LandUnit's field names against it. u020 loads g_landUnitModels and the landscape;
u021 / u023 read the same globals.

## u019 land/LandBattleSetup, 2026-11-13

State: 14 functions written, 0 identical / 10 match / 1 inlined / 3 open / 0 not written. The open ones, read and
explained:

- 31840 `StartLandTurn`: ours unrolls the 16-unit loop by four (+0x530); the original walks one pointer per side.
  Same stores.
- 31c80 `AddLandUnit`: ours unrolls the free-slot search by four; the original's last copy (destX / destY from figure
  0) indexes by the slot alone because it is under side == 0. Same stores.
- 31ed0 `PlaceLandTroops`: inlining only: the original inlines `GetInput("menu")` (GetRawInput, sprintf, the
  g_inputMap1 lookup) and the rough distance; the call sequence otherwise matches one for one.

Edges: 31510..32a53, exactly the dispatch range; u018 (ui/MessageBox) ends before, u020 (32a60) after. All of it is
land code. No engine or library code in the range.

What the unit showed about the shared structures (land/LandBattle.h):

- LandUnit's layout as u022 placed it holds; no field moved. `figures == 0` is what marks a free slot for
  AddLandUnit and FindLandUnitAt (not type -1; PlaceLandTroops memsets the whole array to 0). AddLandUnit sets
  liveFigures = figures, target -1, targetDistance 0x7fff, heading = facing << 29, x / y the cell's middle, and a
  player unit's destX / destY to its figure 0 (so the goal hint shows when the placed party "arrives").
- `LUT_Cavalry` gets two thirds of the figures (figures -= figures / 3), not a third.
- New: `LUF_Unk80` (the looker sees all within 1500 instead of 500 in HasLineOfSight), `LUT_Captain` = 9
  (g_landUnits[0][0] after placement), `LandFormationSlot` / `g_landFormation[2][12]` (325460, [playerSide][figure]:
  +0 across to the right, +4 ahead, times 1000 / spacing; spacing 24, cavalry 18, type 4 12, each less a third),
  `g_landCameraX` / `Y` (46c578 / 46c574, u023 scrolls and clamps them), `g_landCameraDistance` (46c570),
  `g_landNextUnit` (46c5d0, u023's unit cycle).
- Renamed across the lane: `g_landUnk97C` -> `g_landPlacingTroops` (1 while the placement screen is up);
  LandBattleCombat.cpp and names/u022.tsv updated.

Header changes outside my own: land/LandBattle.h only (above). buildcheck on land/LandBattle.h and
land/LandBattleSetup.h: 2 files, 0 fail. LandBattleSetup.cpp added to pirates.vcxproj.

For game/GameGlobals.h (after consolidation), declared in land/LandBattleSetup.h: `g_menuBulletModel` (4d1418), the
SceneModel u016 loads "bullet_up.nif" into; kHudModel draws it before each menu line.

No forwarders left.

### Bugs and oddities

PIRATES_BUGFIX (NOTES 2026-11-13):
- `GetDirectionOfOffset`: the loop runs to index 8 of the eight-entry direction tables; the fix stops at 8 entries.
- `PlaceLandTroops`: the candidate cell's terrain is read before the range test, up to ~250 bytes outside
  g_landTerrain; the fix tests the range first.

Left alone:
- `GetLandTerrainAtCell` takes `% 16` of signed coordinates, so a negative cell indexes before the grid. Its callers
  pass a unit's own cell.
- PlaceLandTroops re-places the whole party after every key that is not start / quit (the arrow keys too); the
  placement is deterministic for a start location, so nothing visible changes.
- Enter with nothing highlighted gives 0x1ff, which nothing handles; Esc starts the battle like "Start the battle!".
- `GetNearestLandUnitDistance` rounds with the same modf expansion as VillainQuests.cpp's file-static
  `RoundHalfTowardZero`; written out inline here (a second file static of that name would collide in the unity
  build). One shared helper once quest/VillainQuests is free.

### Unsure names

LUF_Unk80, LUT_Captain, g_landCameraDistance, g_landNextUnit, g_menuBulletModel (provisional_names.tsv);
DrawLandModifierKeys (gated by g_bKeypadSomething, read as the on-screen keypad); type 4's wider formation is
unnamed.

### Next in this lane

u020 (LandBattleScene, 32a60..): it builds g_landTerrain (values 1, 2 and 5 appear there: eLandTerrain needs 5), loads
g_landUnitModels, calls AddLandUnit for the defenders (side 1, facing 6), PlaceLandTroops(g_landMenPerFigure) and
StartLandTurn. Then u021 / u023, which use GetNearestLandUnitDistance, DrawLandModifierKeys, GetDirectionOfOffset,
LandGridX / Y and the camera globals.

## u020 land/LandBattleScene, 2026-11-13

State: 8 functions written, 0 identical / 2 match / 1 inlined / 5 open / 0 not written. The open ones, read and
explained (the gate also lists AND / OR / short-MOV immediates on our side only, which it filters on the original's):

- 32a60 `OrderLandUnit`: rand1 inlined in the original; the rest is relocation form (absolute field addresses there,
  base + offset here) and register arguments. Same calls, stores and branches.
- 33010 `RunLandUnitAI`: the original unrolls the unused nearest-friend loop by four (-0x530) and inlines the rough
  distance; GetLandPathDirection's arguments go in EAX / EBX there.
- 337c0 `SelectNextLandUnit`: identical apart from relocation form; StartLandTurn's side in ECX here, EAX there.
- 33930 `DrawLandGamepadArrow`: s_landStickThreshold (0.35f) is a named static here, a float constant there.
- 33cf0 `SetUpLandBattle`: inlining only (rand1, FindLandUnitAt in the defenders' loop; AddHead inside
  AttachProperty); loop-end constants differ by the loop form.

Edges: 32a60..3525b, exactly the dispatch range; u019 ends before, u021 (35260) after. All land code.

Header changes outside my own:
- land/LandBattle.h: eLandTerrain gets LT_BlockedBare (5); LUT_Swordsmen / Gunmen / Soldiers / Artillery /
  NativeArchers / NativeScouts / Officers / LUT_COUNT (from the .kfm names and g_landUnitTypes); g_landUnitModels is
  [LUT_COUNT][LAND_MODEL_VARIANTS]; g_landTownX / Y (325528 / 32552c), g_landNativeVillage (4ca958), g_landShowGrid
  (325538), g_landPlayerSide (4ca970). The scene's model / scenery globals are in LandBattleScene.h.
- land/LandBattleGrid.h (u075): class LandGroundDecals (0x4c80, layout from aa340 / aa560 / aa7b0), eLandGroundLayer,
  SetCell (aa340, object ESI, layer EDI), g_pLandGround (4ca984).
- land/LandBattleInput.h (u023): GetLandPathDirection (39fe0; fromX EAX, toX EBX, toY then fromY on the stack);
  void FUN_0043a240 / FUN_0043a350, FUN_0043a800(bool).
- render/BackgroundObjects.h: FUN_004c1ac0(SceneModel*, x, y, heading, size, texture, bool in AL).
- render/EffectManager.h: SceneModel::m_pLoading at +0x50.
- terrain/LandscapeConfig.h: LandscapeManager::AddFeature (ed370); LandscapeShader.h's placeholder replaced by a note.
- game/GameGlobals.h: GetElapsedMs (the inline timer) next to its two globals, with mmsystem.h; g_cameraAimX / Y
  (45a128 / 45a124), g_mainThreadId (4e8fdc), g_menuBulletModel (4d1418). This empties the lane's "after
  consolidation" blocks (LandBattle.h, LandBattleSetup.h, mine).
- Renamed across the lane: g_cameraTargetX / Y (45a128 / 45a124) -> g_cameraAimX / Y, because GameGlobals.h (u063,
  battle) gives g_cameraTargetX / Y to 45a138 / 45a134. duel/Duel.h's after-consolidation block still calls 45a128
  g_cameraTargetX (duel in progress: for the duel worker).
- buildcheck: land headers 0 fail. GameGlobals.h / LandscapeConfig.h fail elsewhere on MAP_WIDTH defined twice in
  game/GameState.h and other workers' in-flight names, none from these changes.

No forwarders left. No engine or library code in the range (NiZBufferProperty's constructor and
NiAVObject::AttachProperty are inlined by the original).

### Bugs and oddities (NOTES 2026-11-13)

PIRATES_BUGFIX in SetUpLandBattle: the defenders' officer test reads g_landUnits[1][placed] past 16 units (garrison
level above ~100 with a small crew; it can store 8 into g_landTreeModels); the blocked-cell walk reads column -1.
Left alone: OrderLandUnit puts unit.x / y into a rock cell before it finds it blocked; a player unit is shown once
gridX >= g_landTownY - 4 (column vs row); FindLandUnitAt's result used as a truth value in the defenders' walk; the
last two defender units turn native in every battle. GetLandTerrainAtCell: no caller here passes a negative cell.

### Next in this lane

u021 (LandBattleTurn, 35260): draws with g_landFigureModels, g_landTreeModels and the g_landScenery* arrays,
g_landProjectedModel (FUN_004c1ac0), g_pLandGround's SetCell, and calls DrawLandGamepadArrow; compare its
`g_landSceneryX == g_landTownX` test (a world x against a cell). Then u023 (the battle loop: SetUpLandBattle,
OrderLandUnit, SelectNextLandUnit, EndLandBattle, GetLandPathDirection), and u075 for LandGroundDecals.

## u021 land/LandBattleDraw, 2026-11-13

State: 1 function written, 0 identical / 0 match / 0 inlined / 1 open / 0 not written.

- 35260 `DrawLandBattle` (was FUN_00435260; the plan's `LandBattleTurn` renamed in checks/units.tsv): open for
  inlining and layout only. The original inlines GetLandTerrain (the -0x2134 / 0x10624dd3 / 0x8000000f constants),
  SetFlagTexture (its low-detail recursion and bf9c0), rand1 and GetRoughDistanceFromComponents; the globals listed
  (figureAnim / figureAnimTime of side 0 there, side 1's figureY and g_landTreeModels + 0xa4 here) are relocation
  bases of the same arrays; its stack holds a separate NiMatrix3 per Draw (0x1ac vs 0x12c). Read the diff through:
  same calls, arguments and branches. Shift-key keypad and the outcome texts are laid out differently, same order.

Edges: 35260..36aa2, one function, exactly the dispatch range. No engine or library code; no +0x4c scene-object
virtual call.

What the unit showed (land/LandBattle.h unless said):
- `LandUnit::unk08` -> `shownFigures` (a hidden defender's drawn figures, down / up by one at random a frame, 0..12),
  `figureGone` -> `figureFadeOut` (frames since the figure fell; opacity 100 - n * 2.5 on its own clone in
  g_landFigureModels, freed at 0), `LandUnitType::unk6` -> `modelSize` (Draw size = modelSize * 50 percent).
  LandBattleCombat.cpp updated.
- `LFA_Run` ('e'), `LFA_WalkInForest` / `LFA_StandInForest` (200 / 210): animations the drawing substitutes.
- New globals: g_landFrame (4ca96c), g_landCity (46c5d4), g_landCameraMayRecentre (4ca980), g_landCameraSpeed
  (46c56c), g_landCameraUnk (46c568, never written in the corpora), g_landCameraZoomRate (46c564),
  g_landFireTargetCount (46c58c).
- g_landTownX / Y are 15 / 8 (initialised data).

Header changes outside my own: land/LandBattleGrid.h (`m_bGridHidden` at +9), land/LandBattleScene.h
(g_landSceneryVariant unsigned short: MOVZX), land/LandBattleInput.h (`ShowLandUnitHint(int type, bool always)`,
3a0c0, replaces FUN_0043a0c0), render/EffectManager.h (Draw's comment: it returns the pool copy drawn, NULL while
not loaded; `FUN_004bc950` -> `SetFlagTexture`), render/ShipModelSetup.h (comment), quest/VillainQuests.cpp (call
renamed). names rows: u010's bbc80 now carries Draw's new decoration (`QAEPAV1@...`), u032's bc950 SetFlagTexture.
land/LandBattleTurn.h deleted (LandBattleSetup.cpp includes LandBattleDraw.h). buildcheck: land/LandBattle.h,
LandBattleGrid.h, LandBattleScene.h, LandBattleInput.h, render/EffectManager.h (46 files): 0 fail. Gate on
LandBattleScene / Combat / Setup: verdicts unchanged.

Forwarder left: `SceneModel::FUN_004bc950` in render/EffectManager.h, for battle/ShipBattleCore.cpp,
sailing/FleetAndLandmarks.cpp, scene/MaroonAndPrison.cpp (in progress).

### Bugs and oddities (NOTES 2026-11-13, land u021)

PIRATES_BUGFIX:
- DrawLandBattle: the keypad's neighbour cells read g_landTerrain before the range test (off the grid at the edges).
- OrderLandUnit (LandBattleScene.cpp): `gridX >= g_landTownY - 4` is a column against the row (8): the party is seen
  from column 4 on; fixed to g_landTownX (11). This one changes play (defenders see the party later): flagged in
  NOTES for the lead.
- OrderLandUnit: a step into rocks left unit.x / y in the rock cell (read for the melee high-ground edge); the fix
  puts them back to the unit's cell.

Settled, left alone: the scenery-vs-g_landTownX test (dead: world against cell, and the town's cells have no
scenery either way); the last two defender units turning native at every town (deliberate mix, guarded by
placed > 3 and chance). Oddity listed, not fixed: the selected unit's label and keypad read side 0 at
g_landSelectedUnit, which indexes side 1 during the defenders' turn (a label over the wrong unit; the fix needs a
design choice). duel/Duel.h still names 45a128 g_cameraTargetX (GameGlobals: g_cameraAimX): duel lane's.

### Unsure names

g_landCameraUnk, g_landCameraMayRecentre, LandGroundDecals::m_bGridHidden, LFA_Run (provisional_names.tsv).

### Next in this lane

u023 (LandBattleInput: the battle loop 38e30, GetLandPathDirection 39fe0, ShowLandUnitHint 3a0c0, the ground
decals' setup 3a240 / 3a350 / 3a800). Then u075 (LandGroundDecals: confirm m_bGridHidden at +9).

## u023 land/LandBattleInput (partly), 2026-11-13

State: 5 of 11 functions written: 0 identical / 4 match / 0 inlined / 1 open / 6 not written.

- 39f50 `LandPathStepCost`: open only for a constant form (+0xffffffff, the target != -1 test); same branches.
- Not written (prototypes on record in land/LandBattleInput.h, `TODO(u023)` marker in LandBattleInput.cpp):
  38e30 `FUN_00438e30` (3886 bytes: the battle loop: StartLandTurn(0), g_landFrame = 0, g_landCity = city,
  SetUpLandBattle, then per frame UpdateLandBattleSide x2, SelectNextLandUnit, DrawLandBattle, the keys / gamepad /
  mouse (edge scrolling sets g_landCameraMayRecentre, clamps g_landCameraX / Y to the grid +- 8 cells), the
  "Square (@NUM, @NUM)" debug label, g_landFrame++, the 30 ms frame wait with GetElapsedMs, ends on outcome
  > 1000 / < -1000; two switches, a part not in the decompiler's body at its end); 3a240 (262: makes g_pLandGround,
  pushes a screen; calls a86a0, a96a0, af990, 985e0, a14b0), 3a350 (95: deletes it), 3a3b0 (36), 3a420 (989, called
  by 3a800 only), 3a800 (313, `FUN_0043a800(bool)`, from SetUpLandBattle).

Written: 39f10 `CanLandPathStep`, 39f50 `LandPathStepCost`, 3a3e0 `EstimateLandPath` (the PathFinder callbacks,
file statics), 39fe0 `GetLandPathDirection` (a local PathFinder; register order in names/u023.tsv: from (EAX, stack 2),
to (EBX, stack 1)), 3a0c0 `ShowLandUnitHint` (type in ECX, always in AL; u021 calls it; replaces FUN_0043a0c0).

Header: land/LandBattleInput.h rewritten for what is written (FUN_00439f10 / 39f50 / 3a3e0 declarations dropped:
no caller); land/LandBattle.h gets LAND_HINT_GOAL_INDEX (15), LAND_HINT_GOAL is its bit. LandBattleInput.cpp added to
pirates.vcxproj; it includes <NiAnimation.h> first (ui/FxWidgets.h pulls a NiPointer<NiKFMTool>).

PIRATES_BUGFIX (NOTES 2026-11-13, land u021): LandPathStepCost tests g_featureMap (the world map) at the grid cell
for the forest cost; the fix tests g_landTerrain == LT_Forest. Changes the defenders' paths: flagged for the lead.
Oddity left: ShowLandUnitHint with a type that has no text (6, 10..14, > 15) word-wraps whatever g_strBuffer holds
and shows it; no unit has those types.

Next: the rest of u023, 38e30 first (it is the caller of DrawLandBattle and of most of the lane), then 3a240 /
3a350 / 3a800 / 3a420 / 3a3b0 with u075 (LandGroundDecals) beside them.

## u023 land/LandBattleLoop (finished; was LandBattleInput) and u075 land/LandBattleGrid, 2026-11-13

State: u023 11 functions: 1 identical / 7 match / 0 inlined / 3 open / 0 not written. u075 7 game functions plus
LandGroundDecals' constructor and destructor (a96a0 / a9770, in u074's range): 0 identical / 9 match / 0 open / 0 not
written; 8 engine functions in the range not transcribed (below).

Open, read and explained:
- 38e30 `RunLandBattle`: inlining only: GetInput("Fight") (GetRawInput, sprintf, the g_inputMap1 lookup),
  AudioManager::Resume's queued command (985e0 / a14b0), LandGridX in the click code (-0x2134); 888e0 shows as
  -UnkPlaySound1 +QueuePlaySound2D because another worker is renaming it (its names row is theirs). Also the keypad
  remap's switch base (LEA vs ADD) and Space's two flag ORs merged into one (+0x1080): same stores.
- 3a240 `OpenLandBattleScene`: the original inlines AudioManager::PlayMusic(true, ...) (the AudioCommand copy and
  Post, m_queueDisabled at 4e8eff); ours calls it.
- 3a420 `FindLandRockToClear`: loop form only (the original unrolls the inner loop by four: -13 / -8 induction
  constants).

Names: u023's 3a240 / 3a350 / 3a3b0 / 3a420 / 3a800 / 38e30 are OpenLandBattleScene, CloseLandBattleScene,
IsLandStepOpen, FindLandRockToClear, CheckLandPathsToGate, RunLandBattle (returns duelOutcome by value: wonLost
1 / 0, playerCrew; enemyCrew is never set, as in the original). u075: LandGroundDecals (Build, ShowLayers, SetCell,
SetLayerTexture, MakeCellPositions, MakeCellUVs, inline HideLayers / SetCellOffset / SetCellTile / CellLocks) and the
free SetUpLandGround (aa950). m_bGridHidden at +9 is confirmed as m_layerHidden[LGL_Grid] (+5..+0xa, one per layer);
u020's m_cellMirror / m_textureRepeat are m_cellTile / m_textureTiles (which tile of a tiles x tiles texture a cell
shows), m_unk3024 is m_cellLocks (a layer bit: the cell gets none of that layer), m_unk3424 / 3430 / 343c are
m_layerSize / m_textureSpan / m_resolution, m_cellVertices is m_cellRange (strip index range), m_layers are the
NiTriStrips meshes. LUF_Unk80 -> LUF_Holding (Space: the unit holds; HasLineOfSight widens with it); LUT_Unused (6).

Edges: u023 38e30..3a939 as dispatched; u075 a97f0..aaef2, plus a96a0 / a9770 (LandGroundDecals') from u074, whose
a86a0 / a88d0 (the battle's sounds, 530 / 412 bytes) stay audio's.

Header changes outside my own: land/LandBattle.h (LUF_Holding, LUT_Unused); render/FShadowManager.h (u118's QuadMeshBuilder: class with the inline
constructor / destructor, AddQuad, virtual Create, replacing FUN_0050be00 / bef0 / bf50 / c1d0); render/Renderer.h
(JoinTriStrips, 1017e0: the u113 worker was rewriting Renderer.h at the time, check it survived); audio/
TimeOfDayAudio.h (FUN_004a96a0 / a9770 dropped). Callers updated: game/GameState.cpp (RunLandBattle), land/
LandBattleScene.cpp, LandBattleDraw.cpp, LandBattleSetup.cpp. buildcheck on the land headers, HudDraw.h,
FShadowManager.h, TimeOfDayAudio.h: 62 files, 2 fail, both on other workers' in-flight names (CityEconomy.cpp
FUN_004afaa0 / af8c0, CityQueries.cpp FUN_004a2c20), not these changes. Gate on Scene / Draw: verdicts unchanged.

Forwarders: none. Engine code in u075's range: aad20 (NiTexturingProperty::SetBaseFilterMode), aae40 / aae80 /
aaee0 (GetRTTI), aae50 / aae90 (Type), aaec0 (a shared scalar deleting destructor), aaef0 (return 0). No +0x4c
scene-object virtual; AttachChild / DetachChild at +0x70 / +0x74 (SDK +0x6c / +0x70).

PIRATES_BUGFIX (NOTES 2026-11-13, land lane u023 / u075), none changes play: 'a' read g_landUnits[0][-1] with nothing
selected; Build cleared the diagonal cell's layer bit instead of [x][y]; Build freed new[] arrays with scalar delete.

Still waiting on the user (not touched): u021's party-sighting column and the defenders' forest path cost; the
selected unit's label during the defenders' turn (design call).

Unsure names (provisional_names.tsv): m_textureSpan, m_layerSize, QuadMeshBuilder, JoinTriStrips, LUT_Unused,
OpenLandBattleScene (a86a0 / a88d0 / af990 not read).

The land battle is complete: every unit of the lane (u019..u023, u075) is written; nothing is "not written". Open
functions are inlining / loop-form only. What it still calls that is not written: a86a0 / a88d0 (audio u074),
the QuadMeshBuilder / JoinTriStrips bodies (u118 / u113).
