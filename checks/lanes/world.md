# Lane: world (handoff)

The overworld's drawing and its places: the sailing screen's frame, the world step and time passing, the new game's
world (map data, cities, minor places, features), the game's static models. Files in `src/sailing/` beside the
sailing lane's.

## u044 sailing/SailingRender, 2026-11-13

State: 1 function, open (read against the asm end to end; calls, order and arguments match). None unwritten.

- `SailingRender` (612b0): open on inlining only: SceneModel::GetRoot inlined twice in the original (the storm's
  scale and radius: -BackgroundLoad*, -g_objectDetail, the load list); SafeGetAxisAlignedDistance inlined once (the
  storm's respawn: -GetAxisAlignedDistance, -0x7d00, -0x7fffffff); the telescope's SetCameraNearFar (12840, with
  ff590) inlined (-SetViewFrustum, -FUN_004ad820); SpyGlass::Show inlined (+FUN_004d9f50); QueueStopMusic /
  AudioManager::PlayMusicIfIdle inlined (+FUN_00488e50, +FUN_004a0560); our compiler does not inline rand1. The
  constants are codegen (the original stores 0xffff per villain branch, keeps the telescope's far planes as ints,
  tests 0x200 on the flags dword). `-FUN_0045b770 +GetSailTrimTime` is another worker's rename without a names row.

What it is: the camera (overworld zoom, the close orbit camera, the landing party's), the flagship's model (the
animated .kfm ship or the type model; its wake, sail spread, damage, skin, burning smoke from 50 hull damage), the
wind, the labels / hails / warning shots of ships in range or under the cursor, the telescope (GF_Unknown15: the
spyglass at the cursor), the transient notices, the weather (storm slot 0, two fair clouds, drifting with the wind
and coming back ahead of the flagship), DrawMapCells, the sea music once after the sounds restart, the town ambience.
Its one caller passes placeCamera NULL and updateSounds true.

Edges: the range is exactly the function (plus its switch table at 63cb4). No engine code.

## u048 sailing/WorldLocations (+ sailing/WorldClock), 2026-11-13

State: 7 functions: 6 match, 1 open. None unwritten.

- Match: PassTime (6b790), UpdateWorldShips (6b8d0) in sailing/WorldClock; LoadLocationModels (6baa0),
  MarkRandomMission (6c5d0), MarkRandomSettlement (6c720), TakeLocationName (6c870) in sailing/WorldLocations.
- Open: `InitializeWorld` (6c8d0): AssetStream::Read inlined in the original (-FpkArchive::ReadEntry,
  -FileStream::Read), GetRoot inlined (the Pirate flag, two ship models' first nodes), LandscapeManager::AddFeature
  inlined (-operator_new), String's SetLength / Reallocate inlined in the name copies (-0xffffffe0); the rest is
  addressing. Read against the asm end to end.

Edges: 6b790 / 6b8d0 are the world's time and step (sailing/WorldClock, new); the rest is the places. No engine
code. checks/units.tsv records it.

## u016 sailing/GameModels (the plan's "ShipWakeFx"), 2026-11-13

State: 1 function written, open; 5 not written.

- `LoadGameModels` (29610): open on SceneModel::SetUnk4000 (bow froth) and SetHullDamage(0) (the ship models' loop)
  inlined in the original (-FUN_004c08b0, -GetCurrentThreadId, -FUN_004c03c0, -0x4000). The 192 loads were
  generated from the asm (path, flags, parent, rectangle, colour by register and push) and checked by the gate's
  globals: every model's address matches.
- Not written: 2b660 (the intro movie again, between two background colours), 2b6f0 (navCursor.cur as the class
  cursor), 2b7c0 ("Main Menu" title callback), 2b810 (the main menu: its seven entries and the debug ones, the menu
  fonts), 2c000 (waits while the window is inactive). They are the main menu, the menu lane's (menu/MainMenu would be
  the file; the menu lane's directory is in progress). Their provisional prototypes stay in sailing/ShipWakeFx.h,
  which now also forwards to sailing/GameModels.h. Names on record: 71ab0 StartNewCareer, 71e00 PlayCareer, 19370
  DuelTestMenu, 8c0e0 RunSneakDemo, 38e30 RunLandBattle, b6070 RunLoadGamePage, c9930 Pedia::Run, f40f0
  GameApp::GetWebBrowser, b4760 RunOptionsPage, 88fc0 QueueStopSound2D, 889c0 QueuePlayOrResume2D, 30190
  ShowMessageBox; 54af0 / 55ca0 are unnamed.

## Header changes outside the units' own

buildcheck: the failures it shows are audio/Sound.h's MusicCue redefinition and ui/FxWidgets.h, other lanes' work in
flight; none from these.

- game/GameGlobals.h: the frame's globals (g_cameraZoom*, g_cameraTurnRate, g_unkSailingReset16,
  g_bUnkHoldTimeOfDay, g_bReseedStorm, g_stormRadius, g_unkPrevTownSceneArg, g_lastHailTick), the world step's
  (g_unkOnlyShipToMove, g_unkNearLandShipIndex, g_unkColorsMessageDelay), the generator's (g_unkGeneratorLimit0..2),
  g_landDirsMap (38ffd8, signed char); g_nationFlagIcons sized [8]; g_shipDamageSmokeModel removed (it is
  g_burningSmokeModels[1]).
- game/GameTypes.h: CF_Unknown28 (0x10000000, MarkRandomMission).
- render/Sky.h: written meanwhile by its own worker as SpyGlass (my UnkSkyObject fields were replaced); SailingRender
  uses g_pSpyGlass, m_spCamera, PlaceCamera, Show.
- battle/BattleShipMotion.h: g_wakeMaterial / g_wakeFoamMaterial are SceneModel* (new'd Wake3unique.dds).
- sailing/ShipWakeFx.h: the models moved to sailing/GameModels.h (new); FUN_00429610 is LoadGameModels.

Forwarders left (TODO(handoff)):
- sailing/WorldLocations.h: `FUN_0046b790` -> PassTime, for scene/MaroonAndPrison.cpp and town/TownMenu.cpp.
- sailing/GameModels.h: `#define g_shipDamageSmokeModel g_burningSmokeModels[1]`, for sailing/FleetAndLandmarks.cpp.
- sailing/ShipWakeFx.h includes sailing/GameModels.h for its seven includers (listed there).

Not mine, found on the way:
- SetCameraNearFar is two functions with one name: game/ShipSpawn.cpp (12840: compares and calls ff590 +
  FUN_004ad820) and render/GameCamera.cpp (ff590: sets the planes). The unity build will not link both.
- game/MonthlyUpdate.cpp still calls FUN_004a2d50 (now audio/AudioControl.h's UpdateSailingSounds(SceneModel*,
  int)); g_unkLandingPartyObjects (477048) should be SceneModel*. The audio lane was editing that file.
- sailing/Dolphins.h's g_dolphinSplashModel (4dd280) is g_landmarkModels[12] (same file loaded by
  LoadLocationModels).
- 4c8230 / 4c8244 are audio/AudioControl.h's g_unkSailingSound30 (SailingRender: script 0x69 as the storm comes
  back) and g_unkSailingSound44 (the town ambience music on the map): names rows in checks/names/u044.tsv.

No PIRATES_BUGFIX. Oddities left alone (NOTES.md 2026-11-13, world lane): the dead treasure-temple branch of the
feature pass (fixing it changes the generated world), the window-size test in the place generator, the overwritten
keypad-'5' hint, the hunters' mixed aim, the dead telescope branches.

Names I am unsure of: rows in checks/provisional_names.tsv.

Next in this lane: the main menu (u016's 2b660..2c000) belongs to the menu lane once its directory is free; then the
rest of the overworld's drawing: 71e00 PlayCareer's frame order around SailingRender (sailing lane, SailingLoop).
