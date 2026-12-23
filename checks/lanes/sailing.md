# Lane: sailing (handoff)

The world map: ships moving and turning, their AI, the fleet, the flagship's landfall, the overworld HUD.

## u047 sailing/MoveShip, 2026-11-13

State: 1 function, open (behaviour read against the asm end to end). No function left unwritten.

- `MoveShip` (67f90): every callee and global matches. Open on constants only, all read and explained: the original
  tests `GF_Unknown28` with `test ebx, 0x10000000` where cl 13.10 alone shifts; it stores the joystick rudder as
  16-bit immediates (`0xffff`, `0xfffe`) where ours keeps -2 in a register; `0x4c4b40` (5000000, the chase range) is
  read by the gate as an address on the original's side (`-c4b40`); `DAT_008610ec` is our city loop's end pointer
  (`&g_cityStats[44].yPosLo`) where the original counts. The original is one body with gotos to a shared clock
  tail; ours has the clock in `AdvanceWorldTime` (forceinline, two call sites) and the flagship's land check as a
  `blocked` flag: same paths, same order of calls.

Edges: the unit is exactly the one function; nothing of another subsystem in the range, no engine code.

Header changes outside the unit (buildcheck run; every failure it shows is the core consolidation in flight, none
from these):
- `game/CrewAllocation.h`: `FUN_0045b740` -> `void SendShipToNearestPort(int shipIndex)` (body: returning flag, start
  city = GetCityNearShip; MoveShip calls it three times and inlines it three more); `FUN_0045cab0()` takes a `char` (MoveShip pushes 1,
  the body reads it).
- `sailing/OverworldHud.h`: `FUN_004750c0` -> `ChooseSailingDirection(heading, shipIndex, destXLo, destYLo, xLo, yLo)`
  (heading in EAX).
- `render/HudDraw.h`: `DrawWorldText(const char* text, unsigned colour, x, y, height, unk4, tilt, camera, fade, unk8,
  void* labelManager)`: text in ECX, colour in EAX, nine stack arguments (was ten ints, fastcall).
- `ui/MessageBox.h`: the two `stringint_map*` parameters are `void*` (the type is gone from GameTypes.h; they are
  NiTMap template code, not called from game code).
- `input/Input.h`: I renamed FUN_0042d460 to `IsInputActive`; the input worker rewrote the header meanwhile with the
  same name, and `UnkGetGamepadInput` became `GetInputAxis`. MoveShip calls `GetInputAxis` directly, so the
  `UnkGetGamepadInput` forwarder there is no longer needed by this unit.

For the lead (after consolidation), in `sailing/MoveShip.h`:
- "For game/GameGlobals.h" block: `kTick`, `g_distFromLandMap`, `g_landCountMap` (signed char: the code compares it
  signed; ShipSpawn.cpp declares it `unsigned char` locally), `g_baseWorldRate`, `g_unkPlayerLandDistance`,
  `g_worldRate`, `g_joystickEnabled`, `g_unkBadBattleOutcomeTimer`, `g_fleetStragglerFlags`,
  `g_unkFlagshipMoveFlag`, `g_nearestShipDistance`, `g_unkShipSighted`, `g_worldTextCamera`,
  `g_unkSailSurfaceTypes`, with rvas.
- "For game/GameTypes.h": what ship.field_50 / 52 / 54 / 5E, SF_Unknown5 / SF_Unkown6 and unkBattlingShip are.
- `g_pUnkCameraController` (32cd78) is declared `LandscapeManager*` in battle/BattleShipMotion.h (what MoveShip uses:
  it calls `GetGroundHeight` / `IsSurfaceTypeAt` on it) but `UnkCameraController*` in land/LandBattle.h,
  render/Wake.h, town/Tavern.h: one of them has to win.
- names rows in `checks/names/u047.tsv` for e7510 `GetGroundHeight`, e7760 `IsSurfaceTypeAt` and 2d500
  `GetInputAxis` use the names other workers' headers already give; added so the gate resolves them.
- ship stock: `town.shopGoods[1..5] += food, goods, luxuries, spice, sugar` in that field order; ShipSpawn indexes
  the stock by eGoodType (Luxuries = 2, Goods = 3), so normalShipStock's `goods` / `luxuries` names look swapped
  against the enum.

No PIRATES_BUGFIX. Oddities left alone:
- The fleeing trader passes the compass direction (0-7) it flees in as ChooseSailingDirection's heading argument,
  which wants a binary angle (it becomes direction 0). Looks like a bug, but the argument is only a preference.
- A top pirate that sails off the map rolls `rand() % 44` until it equals the city GetClosestCity gives for the
  player's cell; if that city is 44 or above the loop never ends.
- The nearest-city scan covers cities 0..43 and adds the destination only when it is above 44 (city 44 is never a
  candidate); the raider's settlement capture also uses `> 44`. Consistent, so left.
- `if (direction == DIR_E) targetHeading = direction` (a no-op), createdTime stored twice, a fleet max-handling loop
  whose result is never used, privateer returns home on `hull >= 50 || sail > 50`, a pirate hunter is called off by
  the player's flagship's hull damage (pemf noted this too), a raider's bombardment adds 50 to the city's anger at
  the player.

Names I am unsure of (in checks/provisional_names.tsv): `ChooseSailingDirection`, `SendShipToNearestPort`,
`g_worldRate`, `g_baseWorldRate`, `g_unkPlayerLandDistance`, `g_fleetStragglerFlags`, `g_nearestShipDistance`,
`g_joystickEnabled`, `g_unkSailSurfaceTypes`, DrawWorldText's parameter names.

Next in this lane: u046 sailing/FleetAndLandmarks (FUN_00467430 runs right after every move, FUN_00467db0 picks the
HUD's nearest ship, FUN_00466f00 enters a port) and u052 sailing/OverworldHud (ChooseSailingDirection, the pathing
every AI ship uses; FUN_00475850 decides whether the flagship can land).

## u046 sailing/FleetAndLandmarks, 2026-11-13

State: 6 functions: 1 match, 1 inlined, 4 open (all read against the asm end to end; calls, order and arguments
match). None unwritten.

- `RemoveShipAndCargoFromFleet` (67df0): match.
- `CheckShipsOnReef` (65b40): inlined (GetRoughDistanceFromComponents).
- `DrawMapCellFeatures` (65db0): open on GetRoughDistanceFromComponents (inlined in the original) and the switch's
  `-16` base (the original's jump table is laid out differently). Every call and its arguments match in order.
- `EnterPort` (66f00): open: FindActivePirateHunter and GetRoughDistanceFromComponents inlined in the original; our
  AudioCommand's String destructor (operator delete) that the original optimised away; constants differ only in
  addressing (`and [mem], imm` against `and reg, imm`).
- `DrawMapShip` (67430): open: Sign and GetRoughDistanceFromComponents inlined in the original; the rest is the
  gate reading `test [ebp + 0x814350], imm` (global plus offset) against our register-based field accesses, and
  `test ebx, 0x10000000` against our shift.
- `IsShipApproachable` (67db0): open on `cmp word, -1` against our 32-bit -1 compare only.

Edges: the range is exactly the unit (the flagship's ship model, port entry and the map cell drawing that u045
SailingHudText calls; no engine code). In other units: cce40 (u091, pedia/PediaScreen.h's `SetViewFrustum`) is
NiCamera::SetViewFrustum, an engine inline the image has out of line; EnterPort calls the SDK member.

Header changes outside the unit (buildcheck run on each; the only failure, `FUN_004d3c60` in
platform/MovieAndGamepad.cpp, comes from another lane's header change, not these):
- `render/EffectManager.h`: `FUN_004bbc10` returns the `SceneModel*` it placed; new SceneModel members
  `SetCottonSails` (bc790), `SetPennant` (bc250), `SetSailSpread` (bcb60); `SetZRotation` (bcd30) and `SetOpacity`
  (c2200) are the scene lane's names, written at the same time (we raced on the file; check it reads right).
  `render/ShipModelSetup.h`: the free bc790 / bcb60 / bcd30 declarations replaced by the member note.
- `render/HudDraw.h`: `class Font` (+0x10 `m_scale`), WorldLabelManager's type; `RefreshPlayerSkin(SceneModel*)`
  (the model in EDI).
- `battle/BattleReset.h`: `FUN_0045a120(int shipIndex)`; 5a940 `UpdateShipWake(SceneModel*, a2, shipIndex,
  timeMs)`; 5aa10 `SceneModel* GetShipModel(shipType, shipIndex, assign)` (type in EAX).
- `game/CrewAllocation.h`: `FUN_0045b770(shipIndex, shipKind (type % 9), windFromHeading, heading, a5)`, returns
  the new field_4E.
- `town/TownScene.h`: `OutputSoundRemarksF(int level, const char* format, ...)` (the level is in EAX, like
  OutputMainRemarksF).
- `sailing/MoveShip.cpp`: FUN_00466f00 / 67430 / 67db0 renamed to EnterPort / DrawMapShip / IsShipApproachable.

For the lead (after consolidation), in `sailing/FleetAndLandmarks.h`:
- "For game/GameGlobals.h": `g_shipSightRange` 325610, `g_mapLegends` 325620 (type `MapLegend`, for GameTypes.h),
  `kDue` 4b98d4, `g_unkQuestSiteCountdown` 4b9978, `g_bUnkInShipBattle` 4b9990, `g_unkReefSound` 4c824c,
  `g_broadsideSmokeModel` 4cc6d8, `g_shipDamageSmokeModel` 4cd5d8, `g_landmarkModels[31]` 4dc980,
  `g_unkPortEntryTable[288]` 477060, `g_bUnkAudioDisabled` 4e8eff (as town/Tavern.h has it).
- `WorldLabelManager` (4c9dd8) should be `Font*`: DrawMapCellFeatures sets its scale through a `static_cast` marked
  `TODO(u046)` until GameGlobals.h changes.
- "For game/GameTypes.h": SF_UnkMission2 is "in view of the player", SF_Unknown16 "beyond 1.5 sight ranges",
  ship.field_50 the fade (-100 fading in .. 0 shown .. 100 fading out; MoveShip's arrival code starts the fade-out),
  field_4E the sailing-animation time; g_mapFlags bit 2 (MF_UnkKnownShipwreck) is "a reef is drawn here".
- 4cac38 is now GameGlobals' `g_framesToSkip`; EnterPort increments it when the town menu returns false.

Bugs fixed under PIRATES_BUGFIX (both in MoveShip.cpp; NOTES.md 2026-11-13):
- the top pirate off the map: the `rand() % 44` loop ends: the original rolls when the nearest port is 0..43, the
  port itself when it is 44 or above, one roll of any major city when GetClosestCity finds none (-1, which is the
  only hanging case reachable with the all-nations mask, as GetClosestCity then scans 0..43 only).
- the fleeing trader passes `direction << 29` to ChooseSailingDirection (750c0 converts its first argument as a
  heading, so the 0-7 direction always read as north).
Left alone: the `> 44` city tests (the same `> MAJOR_CITY_COUNT` is in ShipSpawn and CityEconomy; may be a
convention); the land scenery placed by position draws `g_landmarkModels[g_featureMap[cell]]` (model 0) for features
19/20/21/24/26/27 while the trees and geysers use fixed models; the 8-neighbour land-count minimum computed and never
used in the named-landmark case; `g_cities[0].daughterBeauty` as the reef layout seed (a random int per game, so it
works as one); `@NUM` set then overwritten by the `@TREASURE` text; WorldPtToScreenPt's result unused.

Names I am unsure of: in checks/provisional_names.tsv (DrawMapShip, IsShipApproachable, CheckShipsOnReef,
DrawMapCellFeatures, GetShipModel, UpdateShipWake, SetPennant, SetSailSpread, and the globals above).

Next in this lane: u052 sailing/OverworldHud (ChooseSailingDirection, FindActivePirateHunter, FUN_00475850) and
u045 sailing/SailingHudText (63cd0, the caller of DrawMapCellFeatures and EnterPort; its cell loop passes the
cell and size by pointer).

## u052 sailing/OverworldHud (+ ShipNavigation, LandingParty), 2026-11-13

State: 10 functions written, none left: 4 match, 1 inlined, 5 open. Match: IsLandingPartyOnLand (75b00),
LeaveSailingScreen (757c0), ReturnToSailingScreen (75760), FindActivePirateHunter (75810). Inlined:
ChooseSailingDirection (750c0, GetRoughDistanceFromComponents). Open, all read against the asm end to end with calls,
order and arguments matching:
- OverworldHudDraw (741b0): MeasureTextScaled (aef70) inlined three times in the original (-MeasureText,
  -g_windowWidth3, -0x3ff), and String::operator= inlined with SetLength / Reallocate inside it (-string_resize,
  -0xffffffe0) where ours calls SetLength / Clear.
- RecordShipPath (74f10): addressing only (the original indexes the ship's shorts by shipIndex * 0x22e).
- PlaceLandingParty (75850): the original inlines SafeGetAxisAlignedDistance in the step-back loop.
- HideSceneryNearLandmark (75bd0), IsNearLandmark (75db0): the switch tables' base (-18 / -19) and the quest loop's
  pointer stride / end (-0x148, -g_landingParty).

Edges: the range is four things, now in four files: the HUD (741b0) in OverworldHud.cpp; the AI ships' route search
(74f10, 750c0) in new sailing/ShipNavigation; the sailing screen's leave / return pair (757c0, 75760) in
SailingLoop.cpp; FindActivePirateHunter (75810) in MoveShip.cpp; the landing party's placement and the landmark
radius tests (75850, 75b00, 75bd0, 75db0) in new sailing/LandingParty. For checks/units.tsv: u052 ->
sailing/OverworldHud + sailing/ShipNavigation + sailing/LandingParty (+ 757c0 / 75760 -> SailingLoop, 75810 ->
MoveShip). No engine code in the range.

After the core consolidation (moved, blocks deleted):
- game/GameGlobals.h, new "Sailing" section: everything MoveShip.h's and FleetAndLandmarks.h's blocks had (minus the
  ones already there), and this unit's globals (route search g_pathCost / g_pathQueueX / Y / g_bUnkStopPathSearch, the
  HUD's g_hudQuestIconCount / g_hudTooltipFrames / g_hudHoverId / g_hudPrevHoverId, g_compassFrame,
  g_compassFrameLocalized, g_compassRose, g_windArrow, g_moraleIcons, g_questIcons, g_unkLandingSurfaceTypes,
  g_landScenery and its origin). 4cc6d8 is ShipWakeFx.h's g_smokeExplosionModel (its file name); u046's
  g_broadsideSmokeModel is gone. 4d2558 / 4d2618 renamed g_battleCompassRose / g_battleWindArrow -> g_compassRose /
  g_windArrow (compass.nif, arrow.nif; both HUDs draw them), in battle/BattleShipMotion.h/.cpp and u053's names.
- game/GameTypes.h: ship.pathX / pathY / pathDirection (+0x68, out of unkPadding); the ship field and flag notes of
  the two blocks; landingParty.field_0 -> memberKind, field_80 -> heading (MonthlyUpdate.cpp updated); MapLegend and
  the new LandScenery struct; MF_UnkKnownShipwreck -> MF_Reef; eQuestIcon (g_questIcons' indexes).
- ui/StatusScreenSmall.h: FUN_0043fd70 -> GetFamePoints. game/CityQueries.cpp: its inlined copy of the leave /
  return pair and the two FUN_004757c0 / FUN_00475760 calls now call LeaveSailingScreen / ReturnToSailingScreen.
- buildcheck on the whole tree: 73 files, 0 fail.

Forwarders left: sailing/OverworldHud.h's FUN_00475760 / FUN_004757c0 for quest/Missions.cpp (in progress).
Not done: WorldLabelManager is still void*: render/HudDraw.h's Font (u046, m_scale at +0x10) and platform/WinMain's
FFont* (WinMain in progress) have to be settled into one type first; FleetAndLandmarks.cpp keeps its TODO(u046) casts.
scene/PirateCaptainEncounter.h's g_topPiratePortraits[10] (4d4658) is g_questIcons + QI_FirstTopPirate: drop it for
`&g_questIcons[QI_FirstTopPirate + i]` when the scene lane's .cpp is free (two objects in the modern build until then).
town/Tavern.h still declares g_bUnkAudioDisabled beside GameGlobals.h (legal duplicate).

PIRATES_BUGFIX (NOTES.md 2026-11-13): ChooseSailingDirection's preferred-direction test bounds y against the map's
width and never x, so a ship in the last column reads past the maps; fixed to test x.
Oddities left alone: PlaceLandingParty fails after any step back (one step is 15, the test `>= 15`), so its back-up
loop only moves member 0; the HUD's highlight sound fires for hover ids 8..15, which only kKeypad sets; the north-up
compass rose turned by 1 unit (as in battle). The lane's earlier candidates: the `> 44` city scans: nothing here bears
on them (left as convention); landmark model 0 for scenery: not touched by this unit.

Names I am unsure of: rows in checks/provisional_names.tsv (RecordShipPath, the sailing-screen pair,
PlaceLandingParty, IsLandingPartyOnLand, HideSceneryNearLandmark, IsNearLandmark, GetFamePoints, the HUD globals,
g_bUnkStopPathSearch, LandScenery, memberKind).

Next in this lane: u045 sailing/SailingHudText (63cd0: calls DrawMapCellFeatures, EnterPort and IsLandingPartyOnLand;
not started). The landing party's other functions (5c270 in u040 "CrewAllocation", 5cc70 / 5d2b0 in u041
"RescueAndRewards") look like sailing/LandingParty material: their unit names are probably wrong.

## u045 sailing/MapCells (the plan's "SailingHudText"), 2026-11-13

State: 1 function, open (read against the asm end to end; every call in the same order with the same arguments).
- `DrawMapCells` (63cd0): open only on two calls the original inlined: SafeGetAxisAlignedDistance at the end (the
  landing party's walk out of the town, constant distance 62500: -GetAxisAlignedDistance, -0x7d00, -0x7fffffff,
  -0xffff0bdc) and SetFlagTexture in the grid's (dead) flag branch (-FUN_004bf9c0). The rest is addressing (`~`).

Edges: the plan range 63cd0..65b40 is exactly this function plus its two jump tables (65b00, 65b20). No engine code.
checks/units.tsv: u045 -> sailing/MapCells, and the u052 split recorded at the top. sailing/SailingHudText.h is now a
forwarding header only (see below).

What it is: the cells of a square around the player (gc_unkDistDivisor * 16, 10 in a sea battle; shifted 8 along y
unless GF_Unknown6 / the landing party); each non-city cell goes to DrawMapCellFeatures; a city cell draws the town
(cities: model by CF_HasPort, flag, fort corners by garrison, a 5 x 5 grid of buildings by population with the ground
height cached in city.townHeights; havens / villages / missions: g_landmarkModels[3 / 1 / 2]; settlements: the "set"
model and a flag), the off-screen name arrow, the name / economy labels, the fort firing on a hostile flagship
(FUN_0045ac90, "They're firing on us!"), the pirate hunter of an angry city (SpawnShip, LE_PirateHunterFromCity), and
the town ambience outputs SailingRender reads (a1 audible, a2 near, a3 the fade it starts at 1000; g_unkTownSceneArg
is the ambience: nation, + 11 when poor, + 7 for a settlement). With the landing party in a town: EnterPort, then the
party is turned round and walked out of the town.

Header changes outside the unit (buildcheck: every failure is render/Renderer.h's missing render/SceneGraph.h or
g_unkHudModelVariant / FUN_004bb2d0 / FUN_004bb3e0 / GameCamera, other lanes' work in flight):
- game/GameTypes.h: `cityLocation.pierDirection16 / fortDirection16` (byte arrays) -> `int pierHeading, fortHeading`;
  `city.field_54 + gap56[48]` -> `short townHeights[25]`; new `eCityModel` (CM_Small, CM_Settlement, CM_Scattered,
  CM_Port). game/GameState.cpp (InitializeGameData) updated: its -0xf000001 / -0xff000000 constant differences are gone.
- game/GameGlobals.h, Sailing section: g_fortCornerModel 460978, g_cityFlagModel 46097c, g_cityModels[5][4] 460980,
  g_cityWealthModelTimes 325730, g_townSizeStep 4b9974, g_unkNumberText 476bec.
- render/SceneModel.h: the FUN_004bc950 forwarder's TODO no longer lists sailing/FleetAndLandmarks.cpp (it calls
  SetFlagTexture now).
- sailing/OverworldHud.h: the FUN_00475760 / FUN_004757c0 forwarders are gone; quest/Missions.cpp calls
  LeaveSailingScreen / ReturnToSailingScreen and includes sailing/SailingLoop.h.

Forwarders left: sailing/SailingHudText.h's `FUN_00463cd0(char*, char*, int*, char)` for battle/ShipBattleCore.cpp
(battle lane): switch it to `#include "sailing/MapCells.h"` and `DrawMapCells(&a, &b, &c, true)` with bool a, b, then
delete the header.

PIRATES_BUGFIX (NOTES.md 2026-11-13): PlaceLandingParty (u052's candidate) failed after any step back (`>= 15`, the
step count) so its others-follow loop always moved them by 0; now fails only at the 2000 limit.
Oddities left alone (NOTES.md): the grid's flag at (0, 0) is inside the skipped square (dead); the harbour-ship branch
never runs (its counter is never counted up; its model 4609c8 is never loaded); the fort fire's random lead uses the
heading's x component on both axes; `if (type == CT_Settlement) populationLevel = 5` inside the cities' case (dead);
CF_HasPort cities get the "small" model and the others "puerto" (names may be swapped, the code is as it is).

Names I am unsure of (checks/provisional_names.tsv): DrawMapCells, g_townSizeStep, g_unkNumberText,
city.townHeights, CM_Small / CM_Port.

## u041 (scene lane worker, 2026-11-13): 5cc70, 5d2b0 -> sailing/LandingParty

The plan called the unit scene/RescueAndRewards; both functions are the landing party's, so they are in
sailing/LandingParty (units.tsv row and comment updated; scene/RescueAndRewards.h is now a forwarding header for
MoveShip.cpp's FUN_0045d2b0).

- 5cc70 UpdateLandScenery: written and claimed (checks/claims/LandingParty.tsv). Moves the 41 x 41 scenery grid to the
  party once it is more than one place (300000) from the origin, keeps what stays, fills the new places. The gate
  could not be run at hand-off: terrain/LandscapeTypes.h and render/Renderer.h were mid-edit by other workers (cl
  failed in their headers); run it first.
- 5d2b0 MoveLandingParty (provisional name): NOT written (5104 bytes; out of room). Declared in LandingParty.h, no
  body, no claim. Corpus build/prep/u041/ (asm.txt from line 453; one block after it is outside the decompiler's
  body).
- game/GameTypes.h: LandScenery::heading is an int binary angle (rand() % 360 * 0xb60b60), was float.

## u051 sailing/SailingLoop (partial), 2026-11-13

Written: SplitKeyHelp (73aa0) and kKeypad (73b70) in SailingLoop.cpp (gate results below). Not written: 71e00, the
sailing loop itself (6812 bytes, 74 callees, most unnamed): no claim, nothing in the file for it.
- kKeypad: the expanded keypad's per-key "add the region unless present" is an inline search in the original
  (file-static AddKeypadRegion here); the minimised keypad calls HasClickRegion out of line, as the original does.
  The original returns no meaningful value; ours returns 0 (duel/DuelSetup's DrawDuelKeypad returns it on, and
  Duel.cpp ignores it: DrawDuelKeypad can become void when the duel lane is free, then kKeypad too).
- New in sailing/SailingLoop.h: eKeypadMode (KPM_*: 0 sailing, 1 on land, 2 sea battle, 3 duel, 4 dance, 5 / 6 / 7
  land battle A / C(S) / B(turn), from the two jump tables 474168 / 474188), eKeypadButton, the keypad region ids
  (210 minimise, 211 minimised, 212 area, 200 + key); callers still pass literals (BattleShipMotion 2, DuelSetup 3,
  Dance 4, LandBattleDraw): use the enum when those files are free. The stale `char FUN_00473aa0()` prototype is gone.
- game/GameGlobals.h: the keypad models (g_keypadMinimized 4cd818, g_keypadButtons[3] 4d2b58, the eight faces),
  names from u016's loader strings.
- g_bKeypadSomething (3263bb) is "the keypad is shown expanded" (toggled by the battle and dance keys): rename it when
  battle/ShipBattleCore and dance/Dance are free.

Not done in this lane, for the next worker:
- 71e00 (the sailing loop): start from build/prep/u051; its callees include MoveShip, SailingRender, OverworldHudDraw,
  DrawMapShip, OnNewMonth, the save / load and the key dispatch (a raw-key jump table).
- u040 5c270 (the plan's game/CrewAllocation; a landing-party function): not started. Another worker was writing
  u041's UpdateLandScenery (5cc70 ...) into sailing/LandingParty.cpp while I worked, so I left that file alone after
  the PlaceLandingParty fix.

## u051 PlayCareer (71e00), u041 MoveLandingParty (5d2b0), u040, 2026-11-13

State: 14 functions written, none left. Identical 1, match 9, inlined 1, open 4 (every open one read against the
asm end to end: calls in the same order with the same arguments).
- PlayCareer (71e00, was FUN_00471e00), open: GetInput's NiTStringMap::GetAt inlined in the original (+map_strint_lookup;
  GetInput itself is now inline in input/Input.h), the AudioManager::Resume command's NiPoint3 vector constructor
  and String destructor out of line in the original (engine / audio header), and the key switch's case bases (the
  original's jump tables are laid out differently).
- MoveLandingParty (5d2b0), open: SafeGetAxisAlignedDistance inlined in the just-landed step-back loop (as in
  PlaceLandingParty), and ShowMessageBox's names row (the message box lane's, not on record yet: -UnkShowMsgOrAskPlayer).
- StartLandingParty (5c270), open: SetFogDepthPercent and the flagship's 60000 step back (SafeGetAxisAlignedDistance)
  inlined in the original; the scenery grid's loop bounds.
- GetSailTrimTime (5b770), open on `and eax, 0xffff` only (ours zero-extends).
- EndLandingParty (5cab0): inlined (SetFogDepthPercent). Match: OfferCourseToNearestPorts (5b890), GetCityNearShip
  (5b5d0), SendShipToNearestPort (5b740), CalculateCrewRequirement (5ba40), UpdateCrewAndCargoAllocation (5bbf0),
  ReturnToMapAtCity (5c070), PrepareSailing / Return / LeaveSailingScreen unchanged; GetCrewSpaceAvailable (5bac0)
  identical.

### The sailing frame (PlayCareer's loop; the modern build's first playable state)

Before the first frame: wait cursor; ReturnToSailingScreen (screen state, StartSailingSounds, keypad models);
FlushInput; streaming forced; ship-model slots and map shots cleared; the career start (InitializeGameData,
OnNewMonth, start city, starting table, OnNewMonth, war with Spain, flagship off the harbour, ResetStormPositions,
warm-up: SpawnCareerShip x2 + UpdateWorldShips per tick); g_pWater->Show(); the /FXSLOAD save (LoadSavedGame +
PrepareSailing). Each frame, while !g_bQuitting:
1. frameStart = GetElapsedTimeMs(); kRegionN = 0; OverworldHudDraw() (the HUD and keypad, which register this frame's
   click regions).
2. g_sailingSettleFrames ? DrawMapShip(each other ship), count down : MoveShip(0) (break on quit), UpdateWorldShips(),
   UpdateDolphins() unless g_bUnkInShipBattle.
3. Paused: DrawMapShip(each other ship) and "Paused"; else UpdateMapShots(). GF_Unknown5: "time: @NUM ms".
4. UpdateSeaLife(&g_unkSeaLifeArg); FUN_004d0cd0(0, 0, NULL) (the frame render: scene update and draw).
5. SailingRender(landing party or flagship position / 1000, NULL, true).
6. Countdowns: the top pirate's defeat animation, the pending message box (g_pendingMessageDelay), the first-fame-point
   hint (Apprentice).
7. g_unkTimeMs = g_elapsedScaledInputLogTimeMs; Sleep(2) until 31 ms since frameStart.
8. key = GetInput("Sail"); keypad region clicks (200..208) and hovered keypad keys map to numpad virtual keys; a
   left click on the map steers the flagship (or walks the landing party) via ScreenToWorld; HUD buttons -> F2 / F3 /
   F8, quest icons -> GiveMapPiece / ShowVillainQuestSummary; right click toggles GF_Unknown15; no key and
   g_attackPromptDelay run out -> 'a'.
9. The key: Tab next ship flagship, Esc options, Space fire on the town (or stop the party), +/- zoom, A/L load,
   S save, P / Pause / Home pause (audio paused), numpad 5 / 'a' attack prompt (DoShipBattle), 'r' / numpad 5 ashore
   back to ship, 'h' keypad, 's' GF_Unknown15, 't' / End / PgDn pause menu pages, 'v' / PgUp the close view, Up / Down
   sails, F1..F10 pause menu, keypad (min)imise.
10. Tail: counters; kTick++ unless paused; the sailing master's card when kTick passes (difficulty + 1) * 500 + kDue;
   flagship lost: next ship becomes flagship, or the last ship -> MaroonOnDesertIsland and noon.
After the loop: g_pWater->Hide(); NextShipModelFrame(); LeaveSailingScreen(false).

### Edges, files

- u051 is 71e00 plus 73aa0 / 73b70 (earlier). u041's 5d2b0 is in sailing/LandingParty. u040 split (units.tsv
  comment): crew in game/CrewAllocation (new .cpp, in pirates.vcxproj); 5b5d0 / 5b740 in sailing/ShipNavigation;
  5b770 in sailing/FleetAndLandmarks; 5b890 in sailing/SailingLoop; 5c070 / 5c270 / 5cab0 in sailing/LandingParty.
  game/CrewAllocation.h is the real header now with forwarders FUN_0045b770 (battle/ShipBattleCore.cpp,
  sailing/SailingRender.cpp) and FUN_0045c070 (scene/MaroonAndPrison.cpp).
- No engine or library code in these ranges.

### Header changes outside the lane

- game/GameGlobals.h: renamed g_unkSailingState -> g_sailingSettleFrames, g_unkShipSighted -> g_attackPromptDelay,
  g_unkPendingMessageKind -> g_pendingMessageDelay (game/CityQueries.cpp, sailing/MoveShip.cpp updated),
  g_unkLandingPartyObjects -> g_landingPartyModels[4] (game/MonthlyUpdate.cpp); new g_bombardCooldown,
  g_unkHudClickAction, g_unkHudClickShip, g_landingPartyDestDistance, g_unkSeaLifeArg, g_landSceneryModels[10][21],
  g_bHideSceneryNearLandmarks, g_landingPartyStep, g_landingPartyMoveFlags, g_bLandingPartyJustLanded.
- game/GameTypes.h: landingParty.field_E0 / field_100 -> destXPosHi / destYPosHi; field_60 / A0 / C0 commented (ground
  height, animation, its time; not renamed: audio/AudioControl.cpp and sailing/SailingRender.cpp use them).
- input/Input.h: GetInput's body moved in (inline; Input.cpp keeps the claim as the out-of-line copy); Input.h now
  includes <stdio.h> and NiTStringMap.h.
- render/SceneLighting.h: FUN_004add70 -> SetTimeOfDay (forwarder for the other lanes' callers; game/CityEconomy.cpp,
  game/CityQueries.cpp updated). sailing/SeaLife.h: UpdateSeaLife(int*) (the sea-life worker kept it).
- render/HudDraw.h: dropped the FUN_004ae7d0 / FUN_004ae850 forwarders and the Font typedef (their only users were
  this lane's files; FleetAndLandmarks uses WorldLabelManager->m_scale directly). audio/AudioControl.h: dropped
  UnkHandleTurnRateChange / FUN_004a3c40, SailingLoop off the FUN_004a24b0 / a29c0 lists. battle/BattleReset.h:
  this lane's files no longer use it. terrain/LandscapeShader.h deleted (no users).
- ui/Fonts.h: I renamed d0cd0 to RenderFrame; the fonts worker rewrote the header meanwhile without it, so the loop
  calls FUN_004d0cd0 again. Its name is theirs to give (it is the per-frame render; 45 callers).

### Bugs (PIRATES_BUGFIX, NOTES.md 2026-11-13)

- PlayCareer: the attack prompt's candidate list int[32] had no bound; capped at 32.
- UpdateCrewAndCargoAllocation: the capacity pass replaced the overflow carried from earlier ships instead of
  adding to it (men lost). CHANGES PLAY slightly (only with more than one ship over capacity).
- ReturnToMapAtCity: reads 24 directions past the 8-entry g_dirToXOffset into g_dir16ToXOffset; made explicit.
Left alone (NOTES.md): the dropped rand() calls, the just-landed step-back's test, g_unkHudClickAction /
g_unkHudClickShip without writers.

### Loose ends

- SailingHudText.h's FUN_00463cd0 forwarder: already gone (the battle lane updated ShipBattleCore).
- kKeypad stays `unsigned int` returning 0: duel/DuelSetup.cpp (DrawDuelKeypad returns it) is the duel lane's, in
  progress.
- FUN_004ed490 / terrain/LandscapeShader.h: gone; PrepareSailing calls PrepareTerrains.
- scene/RescueAndRewards.h (the FUN_0045d2b0 forwarder) deleted; MoveShip calls MoveLandingParty. The lane's files no
  longer use the BattleReset.h, HudDraw.h (FUN_004ae7d0 / 850) or AudioControl.h forwarders.
- Not compiled at hand-off if the note below says so: terrain/FLandscape.h includes render/ShadowProjector.h, which
  does not exist yet (the terrain lane's work in flight), and every file including the landscape headers fails.

Next in this lane: none of the lane's units is left unwritten that I know of; the open functions above are
explained. Names I am unsure of are in checks/provisional_names.tsv.
