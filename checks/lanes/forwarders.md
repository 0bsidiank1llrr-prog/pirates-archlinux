# Forwarder cleanup (2026-11-13)

Every forwarder in `src/` removed: inline functions, members, macros, typedefs, union aliases and forwarding
headers that kept an old name alive. `TODO(handoff)` markers: 83 at the start (more were added by the running lanes
while this ran: FrameRender.h x3, SneakLighting.h, audio/SoundStreams.h, audio/TimeOfDayAudio.h; all handled), 0 at
the end. `python tools/gate/buildcheck.py`: 164 files, 0 fail after the last of my edits; the run after that failed
only terrain/FLandscapeCells.cpp, on a line another worker had just written (see the end of this file).

## Removed: old name -> real name (files changed)

render/SceneLighting.h
- `FUN_004ad0c0` -> `PlaceCamera` (sailing/SailingRender, scene/TownInterior, town/Shipwright)
- `FUN_004ae5b0` -> `PushModelCamera` (town/Governor, town/Tavern, town/TownMenu)
- `FUN_004ad820` -> `UpdateFogShaderConstants` (render/Sky, terrain/Terrain)
- `FUN_004add70` -> `SetTimeOfDay` (duel/DuelSetup, sailing/SailingRender, scene/MaroonAndPrison, terrain/Terrain,
  town/Shipwright)
- `FUN_004ae210` -> `ShowSnapPicture` (town/Tavern)

render/SceneModel.h
- `SceneModel::SetUnk4000` -> `SetLocalParticles` (ui/RetirementScreen)
- `SceneModel::FUN_004bc950` -> `SetFlagTexture` (scene/MaroonAndPrison, town/TownMenu)
- `SceneModel::SetUnk4c` -> `SetHullShader` (sailing/FleetAndLandmarks, scene/MaroonAndPrison, town/TradeScreen)
- `FUN_004beee0(node, model)` -> `model->SetLitNode(node)`, `FUN_004bef50(node, model)` -> `model->ClearLitNode(node)`
  (game/CityEconomy)
- `FUN_004bed70(model, set)` -> `model->SetLightSet(set)` (scene/MaroonAndPrison, scene/TownInterior)
- `FUN_004baaa0(model)` -> `model->GetRoot()` (town/TownGossip)

render/ModelNodes.h
- `FUN_004c1000(model, name, &p)` -> `p = GetNodePosition(model, name)` (duel/DuelSetup, sailing/MapShips,
  scene/CrewModels, scene/MaroonAndPrison, scene/PirateCaptainEncounter, scene/PlunderScene, scene/TownInterior,
  scene/WeddingAndLostCity)
- `FUN_004c1080` -> `AttachEffectToDummies`, `FUN_004c1150` -> `RemoveEffectFromDummies`, `FUN_004c12a0` ->
  `SetDummyEffectsState` (scene/PirateCaptainEncounter, scene/PlunderScene, scene/TownInterior,
  scene/WeddingAndLostCity)
- `FUN_004c1210` (void* in/out) -> `FindDummyEffect`; town/TownGossip's `void* fx` is now `TimedEffect* fx`

render/TimedEffects.h
- `FUN_004ab0d0(void*, ...)` -> `QueueTimedEffectState(TimedEffect*, ...)` (town/TownGossip; menu/IntroScene, whose
  `void* candle` is now `TimedEffect* candle`)

render/SceneModelSetup.h
- `FUN_004bd520` -> `DressPlayerInRags` (render/HudDraw)
- `FUN_004bd600` -> `SetQuadColour`, `FUN_004bd640` -> `SetQuadTexture` (render/TimedEffects)
- `FUN_004bc7e0(model, code, char, char)` -> `model->SetShipNation(code, bool, bool)` (battle/ShipBattleCore,
  quest/VillainQuests, sailing/FleetAndLandmarks, scene/MaroonAndPrison, town/Shipwright, town/TradeScreen,
  ui/MessageBox)

render/ShipModelParts.h: `FUN_004bf760` -> `ReplaceTexture` (town/TownMenu)

render/SceneGraph.h: `FUN_00501e50` -> `DetachEnvironmentMaps`, `FUN_00501f40` -> `RemoveTextureMap` (duel/Duel)

render/HudDraw.h
- `DrawHudText(int, int, ...)` overload -> `DrawHudText(FFont*, const char*, ...)` (town/TownGossip:
  `DrawHudText(0, (int)g_strBuffer, ...)` -> `DrawHudText(NULL, g_strBuffer, ...)`)
- `FUN_004b0a90` -> `SetNoSorterAll`, `FUN_004afae0` -> `ApplyEnvironmentMapShader` (render/SceneModel)

render/Renderer.h
- `FUN_00500600` -> `LoadNif` (land/LandBattleScene, terrain/LandscapeConfig)
- `FUN_005007e0`, `FUN_00500b50`: dead
- forwarding includes of render/GameCamera.h, render/SceneGraph.h, render/SkyBox.h: dropped; direct includes added to
  duel/Duel, game/CityEconomy, game/ShipSpawn, pedia/PediaPages, platform/WinMain, render/Water.h, sneak/SneakDraw,
  terrain/Terrain, terrain/TerrainShader

render/GameCamera.h: `FUN_004ff6b0` -> `AnimateCamera` (pedia/PediaPages, platform/WinMain, render/SceneLighting);
platform/Benchmark (a `GameCamera*` already) calls `camera->Animate` directly

render/Sky.h
- `#define g_pUnkSkyDome g_pSkyDome` -> `g_pSkyDome` (duel/Duel, duel/DuelIntro, render/Water)
- `FUN_004d96a0(sky, path, scale)` -> `sky->SetModel(path, scale)` (duel/Duel); `FUN_004d9af0`: dead
- forwarding includes of core/Angles.h and render/SceneGraph.h: dropped; direct includes added to the ~50 files
  that use them (render/SceneLighting.h gets core/Angles.h for its own inline)

render/Water.h: `Water::SetUnk68` -> `SetShipBattle` (duel/Duel)
render/FTrail.h: `typedef FTrail SwordTrail` -> `FTrail` (duel/Duel, duel/DuelIntro, render/SceneModelSetup)
render/FrameRender.h
- `FUN_004d0cd0(char, float, ptr)` -> `RenderFrame(bool, float, ptr)` (38 sites in 23 files; `0` -> `false`, a
  null light pointer `0` -> `NULL`)
- `FUN_004d1130(1)` -> `ClearHudNodes(true)` (ui/FleetStatusScreen)
- `FUN_004d1240` -> `DrawScene` (render/AdvancedLighting, as a function pointer)
render/SneakLighting.h: `FUN_004db3d0(name, -1, node)` -> `AttachSneakShader(name,
NiShader::DEFAULT_IMPLEMENTATION, node)` (platform/Benchmark)
platform/MovieAndGamepad.h: one-argument `PlayBikMovie(path)` (dead); forwarding include of render/TimedEffects.h
(dropped; menu/IntroScene and town/TownGossip include it)

ui/FFont.h
- union `m_spacing` / `m_scale` -> `m_spacing` (sailing/FleetAndLandmarks)
- union `m_pkGeometryGroup` / `m_unk64`, `UnkFontSource::Unk1`, `g_pUnkFontSource`:
  `font->m_unk64 = g_pUnkFontSource->Unk1(2, 0)` -> `font->CreateGeometryGroup()` (menu/NewGame, menu/PauseMenu,
  platform/WinMain, town/TradeScreen); render/Renderer's `Unk1(0, 0)` -> `NiGeometryGroupManager::GetManager()->
  CreateGroup(NiGeometryGroupManager::STATIC)` (into the still-`void*` `g_pUnkFontSourceData`; its comment updated)
- `FUN_00508670(font, path)` -> `font->Load(path)` (the same four files)
- `MeasureText(T*, ...)` template: dead (every caller passes an `FFont*`)
- `FUN_005096b0(char*, int)` -> `MeasureTextHeight(const char*, FFont*)` (town/TownGossip, `(int)WorldLabelManager`
  cast dropped)
- platform/WinMain: `static_cast<FFont*>(WorldLabelManager)` cast dropped (it is an `FFont*`)

Forwarding headers deleted (includers switched to what they use)
- battle/BattleReset.h (+ `FUN_0045a120` -> `FliesCaptainsFlag`, `FUN_0045a7c0` -> `DrawMapBowFroth`,
  `FUN_0045ac90` -> `FireMapShot`, `UnkResetDataBeforeShipBattle`, `g_unkPortEntryTable`: dead): core/TextFile.h,
  sailing/MapShips.h, sailing/MapShots.h
- ui/Fonts.h (+ `FUN_004cff30` -> `CreateFontFiles`, already gone): render/FrameRender.h
- scene/TownScenery.h (+ `FUN_004cddf0` -> `LoadInterfaceTexture`, 48 sites; free `GetLanguageFileSuffix(fmt)` ->
  `fmt->GetLanguageCode()`): render/InterfaceTexture.h, core/TextFormat.h, core/String.h, platform/Benchmark.h
- scene/Promotion.h (`FUN_00482e60` -> `BeginTownScene`, `FUN_00483ca0` -> `EndTownScene`): scene/TownInterior.h
- town/MerchantAndLoot.h (`FUN_00410d30` -> `VisitTown`): town/TownMenu.h
- ui/StatusScreenSmall.h: ui/CareerScreen.h
- sailing/ShipWakeFx.h: sailing/GameModels.h
- audio/SoundStreams.h: audio/AudioDriver.h; audio/TimeOfDayAudio.h: core/MathUtil.h
- unmarked: render/EffectManager.h -> render/SceneModel.h (38 includers), render/ShipModelSetup.h ->
  render/SceneModelSetup.h (18), pedia/PediaIndex.h -> pedia/Pedia.h (pedia/PediaIndex.cpp now includes Pedia.h
  first as its own header)

Other headers
- audio/AudioManager.h: `FUN_00497fd0(&g_audioManager)` -> `g_audioManager.Init()`, `FUN_00498260` -> `Shutdown()`
  (platform/WinMain, sailing/SailingLoop)
- battle/BattleCannon.h: `FUN_00478410` -> `CheckBattleShipsOnReef` (sailing/FleetAndLandmarks)
- core/TextFile.h: `TextFile_ReadLineNarrow(file, &l)` -> `file->ReadLineNarrow(&l)` (pedia/PediaIndex)
- core/TextFormat.h: `PiratesTextFormatter::GetLanguageFileSuffix` -> `GetLanguageCode` (input/Input,
  pedia/PediaIndex, pedia/PediaPages; platform/MovieAndGamepad via the TownScenery.h one)
- game/CrewAllocation.h: `FUN_0045b770` -> `GetSailTrimTime`, `FUN_0045c070` -> `ReturnToMapAtCity`; its
  (unmarked) forwarding includes of sailing/FleetAndLandmarks.h, LandingParty.h, ShipNavigation.h dropped, direct
  includes added where used
- game/GameGlobals.h: `GetElapsedMs` -> `GetElapsedTimeMs` (see below); `static bool& g_bUnkFencingSword` ->
  `g_bTalkLikeAPirateDay` (duel/Duel); the `g_pInterfaceRoot` comment no longer names `g_pUnkOverlayNode`
- input/Input.h: `FUN_0042c6f0` -> `HitTestClickRegions` (town/TownGossip), `FUN_0042dd40` -> `LoadKeyMaps`
  (game/CityEconomy), `GetInputWithMap1` -> `GetInput` (quest/VillainQuests, town/TownGossip),
  `UnkGetGamepadInput`: dead
- menu/IntroScene.h: `extern g_pUnkOverlayNode` -> `g_pInterfaceRoot` (duel/Duel, 12 sites)
- menu/PauseMenu.h: `FUN_004b21a0(menu, page, 0, 0, 1)` -> `menu->Run(page, false, false, true)`
  (sneak/SneakAroundTown); `GetPauseMenuInput`'s parameter `unk2` renamed `keepHud` (it goes straight to RenderFrame)
- quest/MapFeatures.h: `FUN_004917a0` -> `RefreshMapQuestFeatures` (sailing/SailingLoop)
- quest/TreasureMaps.h: `FUN_00494e80` -> `ShowTreasureMapsPage` (menu/PauseMenu); forwarding includes of
  render/AdvancedLighting.h and core/Angles.h dropped (platform/WinMain, render/SceneModel include AdvancedLighting)
- quest/DeliveryMissions.h: forwarding include of scene/WeddingAndLostCity.h dropped (town/Governor includes it)
- scene/CrewModels.h: `FUN_00481560` -> `CreateCrewmanModel` (duel/Duel, sneak/SneakAroundTown), `FUN_00482200` ->
  `CreateGovernorModel`, `FUN_004826a0` -> `CreateButlerModel` (dance/Dance)
- scene/TownInterior.h: `FUN_00482ca0` -> `CreateDaughterModel` (dance/Dance)
- scene/MaroonAndPrison.h: `UnkOnDesertIsland` -> `MaroonOnDesertIsland` (game/CityQueries)
- scene/WeddingAndLostCity.h: `FUN_0044f150` -> `PlayWeddingScene` (town/Governor), `FUN_0044fa40`: dead
- terrain/FLandscape.h: `FUN_00511eb0` -> `InitLandscapes`, `FUN_00511e50` -> `ShutdownLandscapes` (render/Renderer)
- terrain/LandscapeTypes.h: union `m_bFullPassPending` / `m_bUnkCD` -> `m_bFullPassPending`
  (terrain/LandscapeConfig, terrain/LandscapeStreaming)
- sailing/GameModels.h: `#define g_shipDamageSmokeModel g_burningSmokeModels[1]` (sailing/FleetAndLandmarks)
- sailing/WorldLocations.h: `FUN_0046b790` -> `PassTime` (scene/MaroonAndPrison, town/TownMenu)
- ui/RetirementScreen.h: `FUN_00457190` -> `ShowRetirementScreen` (town/TownMenu)

checks: claims/SceneModelSetup.tsv's bcd00 row said `?SetUnk4c@SceneModel@@QAEX_N@Z` (the forwarder); now
`?SetHullShader@SceneModel@@QAEX_N@Z`. names/u011 (`SetUnk68`, `SetUnk4000`), u032 and u084 (`SetUnk4c`) rows point at
the real symbols.

## Call sites where the mapping is not one-to-one (to double-check)

- `GetElapsedMs()` (int) -> `GetElapsedTimeMs()` (unsigned): duel/Duel (`GetElapsedTimeMs() >
  g_duelEnemyFallStartMs + 1500`, `GetElapsedTimeMs() < elapsedMs + ...`) and land/LandBattleCombat
  (`GetElapsedTimeMs() > g_landCombatResolveTime`) now compare unsigned with int. Same result while both sides are in
  0..2^31 (they are: the times are set from the clock or to 0, the -1 of g_duelEnemyFallStartMs is tested first), but
  the original's compare (jg / ja) was not checked.
- `FUN_004beee0(node, model)` / `FUN_004bef50` / `FUN_004bed70`: the model argument becomes the object (game/CityEconomy,
  scene/MaroonAndPrison, scene/TownInterior).
- `FUN_004c1000(model, name, &p)` -> `p = GetNodePosition(model, name)` (11 sites).
- `FUN_004bc7e0(model, code, (char)flag, x)` -> `model->SetShipNation(code, flag, x)`: the `(char)` truncation of a
  `bool` is dropped, literal `0` written `false` (battle/ShipBattleCore x2, ui/MessageBox, town/Shipwright).
- `FUN_004d0cd0(0, f, 0)` -> `RenderFrame(false, f, NULL)`; menu/PauseMenu passes its `bool keepHud` through.
- `FUN_004db3d0(name, -1, node)` -> `AttachSneakShader(name, NiShader::DEFAULT_IMPLEMENTATION, node)` (0xffffffff,
  as the int -1 converted).
- `g_pUnkFontSource->Unk1(2, 0)` -> `CreateGeometryGroup()` (DYNAMIC, flags 0) and `Unk1(0, 0)` -> `CreateGroup(STATIC)`.

## Not removed

- `AnimateCamera(NiCamera*, float)` (render/GameCamera.h): kept, TODO marker replaced by the reason. The world camera
  cannot be declared a `GameCamera`: PushModelCamera makes a model's own NiCamera `g_pCamera` / `g_spCamera` too, and
  render/SceneLighting, render/FrameRender, game/CityEconomy animate whichever it holds. pedia/Pedia.h's and
  render/ShipShaders.h's `m_spCamera` are built as GameCameras and could become `GameCameraPtr`, but `PushCamera`
  takes an `NiCameraPtr` and NiPointer does not convert between pointee types, so they stay on AnimateCamera too.
- Overloads that are not old names: `BackgroundLoader::CopyBuffer<T>(..., T**)` (a typed out-pointer over the
  `void**` one), `RegisterPackingFunction` under `PIRATES_MODERN` (the engine-patch adapter), `AddTimedEffect`
  without the node (passes NULL).
- terrain/LandscapeConfig.h `FindTerrainAt(int first, int x, int y)` (unmarked, appeared during the run): an
  overload that casts to the float one, for render/SceneModelParts's int call. I removed it (the ints convert
  implicitly to the same floats; the build passed), and the terrain worker, editing that header, put it back
  minutes later. Left for the lead to settle with the terrain lane.
- `g_pUnkFontSourceData` keeps its name and `void*` type (renaming means new names / provisional rows; nothing reads
  it).
- Stale rows naming deleted aliases, left for the lead (the tables are not mine): provisional_names.tsv
  `g_pUnkOverlayNode`, `g_bUnkFencingSword`, `g_unkPortEntryTable`; names/u011 `g_bUnkFencingSword`, u015
  `g_pUnkSkyDome` / `FUN_004ff6b0` / `FUN_00500600` / `FUN_00501f40`, u024 `FUN_004cddf0`, u046
  `g_shipDamageSmokeModel` / `g_unkPortEntryTable`, u049 `g_pUnkOverlayNode`, u076 / u087 `GetLanguageFileSuffix`.
  Every one of those rvas also has a row with the real name.
- Placeholder-named declarations that are not forwarders were left alone (e.g. render/SceneModel.h `FUN_004bbc10`,
  quest/MapFeatures.h `FUN_004914e0` / `FUN_004915a0`).

## Build failures seen during the run, not mine

render/ShipShaders.cpp `SetCameraNearFar` (also in the baseline), audio/AudioManager.cpp + audio/AudioSystem.cpp
(`AudioDriver::Unk18` / `Unk6`, baseline), render/FrameRender.cpp (`Water::AddReflectedObject`, mid-edit),
render/SceneModelSetup.cpp (`SceneModelShadow::m_unk04`, mid-edit). All had cleared by the last run, which (164
files) failed only terrain/FLandscapeCells.cpp: `NiTexturingProperty::SetMultiTexture` is protected, on a line the
terrain worker had just written.
