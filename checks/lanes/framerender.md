# Lane: frame render (handoff)

The frame every screen of the game goes through: render/FrameRender (u093's d0650..d1240, and dae80 from u097's
range), with u093's other pieces written into render/SceneLighting and render/Renderer.

## u093, 2026-11-13: render/FrameRender (wave 3)

**State**: 11 functions written and claimed, 0 not written.
- render/FrameRender.cpp (`checks/claims/FrameRender.tsv`): 3 match (ClearHudNodes d1130, UpdateWaterReflections
  d08a0, FDecalTextureAccumulator::RegisterObject dae80), 5 open, none a behaviour difference:
  - RenderFrame (d0cd0): ours calls CursorHider::Hide, which the original inlines (the gate keys it to Water::Hide,
    e2e40, by its short name), and `-FUN_006bf3d0 +FUN_006bf0d0`: cl names the static's atexit destructor `_$E<n>`
    per file, now `_$E2`, which WinMain.tsv's row gives to g_app's (2bf0d0); no names row can tell them apart. The
    guard's number moves the same way (`?$S1` now; the u093.tsv row follows it).
  - SwitchNearestLights (d0650) and the list's deleting destructor (d0880): the original calls the list destructor
    d4580, ours inlines it.
  - DrawSceneModelLayer (d0ab0): the original inlines NiTPointerMap::GetAt and SceneModel::ShowRopes (hence its
    ShowRopeGeometry call); our two float constants are file statics (`+?s_ropeDistanceSq`). Same logic.
  - DrawScene (d1240): only `-FUN_004dc390 +FUN_00501040`: SneakShadows::Render (u098, being written by another
    worker while I worked) has no names row yet. 677 / 677 instructions; every pass in the same order.
- render/SceneLighting.cpp: CreateSceneLights (d0080) match, LoadNavLights (d0340) match.
- render/Renderer.cpp: SetTrilinearFiltering (d05f0) open, expected: the engine's setter (1bf9e0) is reached through
  render/EngineExtras.h (below), so ours stores into the table where the original calls.
- Earlier in this unit (fonts lane): cff30 CreateFontFiles (ui/FFont), d02e0 ParseColorText (core/IniFile).
- Gates: `python tools/gate/tucheck.py src/render/FrameRender.cpp` (and SceneLighting.cpp, Renderer.cpp).

### The frame

**RenderFrame(keepHud, flashDuration, lightCentre)** (d0cd0; 45 callers: every screen's loop):

1. The cursor: hidden (a function-static CursorHider, ShowCursor(FALSE) until it is hidden) while game flag 0x8000
   (GF_Unknown15) is set and the pause menu is not open; otherwise shown again. Its atexit destructor (2bf3d0) shows
   it at exit.
2. UpdateInputLogTime(paused), UpdateGamepads(false), UpdateGamepadRumble. Then: if quitting, return; while a Bink
   movie has frames left (g_bMovieHasMoreFrames), Sleep(20) and return (nothing is drawn or presented).
3. Debug text ("Lost %d" at (100, 420) with the watchdog on; DrawDebugStats), UpdateScreenFlash.
4. Updates: the sea's reflections (UpdateWaterReflections, when the sea is shown), the terrains' models, the world
   camera (GameCamera::Animate when the camera stack is empty, else NiAVObject::Update), g_spUnkSceneNode4, then
   g_spUnkSceneNode5 and the interface root (Update, UpdateEffects, UpdateProperties), the timed effects (screen bit
   0x40000), the spyglass (SpyGlass::Render renders its lens texture here, before the world), UpdateSceneModels
   (unless this and the last frame both kept the HUD), AnimateTimedEffects, UpdateWorldBound on five world nodes,
   PurgeTextCache, SwitchNearestLights(lightCentre) when given, the scene root's update when g_bUpdate, its
   UpdateEffects when g_bUpdateEffects (cleared), the node list (FUN_00513fe0), the advanced lighting (made on first
   use; RenderWorldGlow on screens with bit 31 when enabled, else RenderReflectiveGlow while sails are listed: both
   render into their own textures before the frame), FInterface::Update.
5. Unless g_framesToSkip > 0: **DrawScene**, then **g_spCamera->SwapBuffers()** (NiDX9Renderer::SwapBuffers: the
   present). Print Screen: PiratesScreenShot::Take after the present.
6. A screen flash (flashDuration, or g_unkMessageBoxAnchor when > 0, which is zeroed) starts after the present
   (StartScreenFlash captures the scene with DrawScene into its texture).
7. Unless keepHud: **ClearHudNodes(false)**: the interface root's child 0 (the node kHudQuad / DrawHudText put this
   frame's quads and texts under) is detached and a new empty NiNode attached; every child of g_spUnkSceneNode4
   (DrawWorldText's) and g_spUnkSceneNode5 (kHudQuad's flag 0x200) is detached. So the HUD is rebuilt every frame by
   the screen's own code before it calls RenderFrame.
8. g_framesToSkip counts down.

**DrawScene** (d1240; also the draw function of the screen flash's capture and the screenshot's second frame), by
g_screenId bits (`eScreenDrawFlags` in render/FrameRender.h):

1. g_spCamera->Clear(back buffer | stencil | z). This is the engine's lost-device point (below).
2. 0x1000 (capture, once): the interface camera draws g_spUnkSceneNode5 (Click), clears stencil and z, gets the
   interface root back; the bit is cleared.
3. 0x1: SkyDome::MoveClouds, its view camera set to g_spCamera, SkyDome::Render (its own camera and paint).
4. renderer->SetCameraData(the world camera), **renderer->BeginPaint()**. The sorter is the renderer's own
   (g_spAlphaSorter, a NiAlphaAccumulator); two more are made each frame: a plain NiTextureAccumulator and an
   FDecalTextureAccumulator (the game's subclass: everything, blended or not, grouped by base + decal texture).
5. The sneaking town (g_pSneakShadows enabled and the pause menu closed): only SneakShadows::Render, with the sorter.
   Otherwise, each with Start / FinishAccumulating around it:
   1. 0x4 and the sea shown: the sea basin (Display, no culling), sorter.
   2. PollBackgroundLoads; Sleep(20) when a load finished.
   3. 0x10: the scene models' layer 0, opaque ones (opacity >= 0.35), with the decal accumulator as the renderer's
      sorter.
   4. 0x20000: g_spBattleModelParent (CullShow). 0x4: g_spUnkLitNode (Display). 0x2: the terrains
      (LandscapeManager::DrawShaderTerrains), g_spUnkWorldRoot (CullShow); then the terrain models. 0x8: each
      terrain's canopy.
   5. 0x10 again: layer 0's translucent models (opacity < 0.35), decal accumulator. 0x2000 / 0x4000 / 0x8000:
      layers 1..3 (all models), sorter. The renderer's sorter is set back.
   6. 0x800: the wakes updated this frame (age 0; world detail > 0); wakes 6 frames stale are deleted.
   7. 0x20 with shadows on: FShadowManager::Render(true) (stencil shadows, inside the paint).
   8. 0x10000: g_spUnkSceneNode2. 0x40: g_spUnkSceneNode3 with the plain texture accumulator as sorter. 0x80:
      g_pUnkNodeList's node.
6. 0x100: g_spUnkSceneNode4 (the world texts). The camera's scene is set to the scene root; 0x200: the world camera's
   screen polygons and screen textures. **renderer->EndPaint()**.
7. 0x400: the interface camera clears stencil and z and Clicks: **the HUD** (g_spInterfaceRoot: this frame's quads
   and texts) is drawn here, by NiCamera::Click's own SetCameraData / BeginPaint / EndPaint, after the world and
   before the present.
8. The shadow manager's queue is emptied (unless game flag 0x8000 without screen bit 0x20).
9. 0x80000: **FInterface::Render(0)**, the widget interface (FxWidgets), last.

Nothing in the frame calls BeginFrame / EndFrame / DisplayFrame (1.1.2 has none: BeginPaint / EndPaint pair each
camera's drawing; the present is NiCamera::SwapBuffers).

### Engine layout dependencies

None of the five places docs/engine_changes.md asked about is touched by u093:
- NiDX9Renderer's white texture (0x608), the texture manager's "white" flag (0x10), NiGeometryBufferData +0x30, the
  renderer members from m_kD3dMat (+0x140 on): not read or written. The renderer is reached only through NiRenderer
  virtuals at the SDK slots (+0xbc BeginPaint, +0xc0 EndPaint, +0xc4 SetCameraData: the renderer is not a scene
  object) and m_spAccum (+0xc, GetSorter / SetSorter). Not the flag's setter: FPropertyOverrideAccumulator (vtable
  3117c8) is not made here; I looked at its FinishAccumulating (125010) only: it swaps each object's property state
  (+0xb4) and effect state (+0xb8) around the draw, with no texture-manager access in it.
- The added scene-object virtual (slot 19, +0x4c): not called. The scene-object virtuals the unit calls sit one slot
  later in the image than in the SDK (Display +0x60, UpdateWorldBound +0x68, AttachChild +0x70, DetachChild +0x74,
  DetachChildAt +0x78, NiCamera::Click +0x70): all called by name, right with the patched engine.
- **One engine addition found: a static setter of NiDX9Renderer's filter mapping (1bf9e0)**, called by
  SetTrilinearFiltering (d05f0, from LoadConfigFile): `ms_akD3DFilterMapping[mode] = settings` (the table is at rva
  328d08, 12 bytes per FilterMode; GetD3DFilterMode 1bf9b0 reads it). render/EngineExtras.h `SetD3DFilterMode`
  (NiDX9RendererAccess writes the protected table; the modern branch, added by someone else while I worked, calls the
  patched engine's static). NOTES.md 2026-11-13.
- NiCamera members (world location / direction / up / right, frustum, port, scene) through the SDK's accessors: the
  gate's DrawScene has no offset difference, so the camera's layout is the SDK's.
- NiTextureAccumulator's protected members (hash table +0x38, slots +0x3c, grow-by +0x40, free list +0x44, free
  blocks +0x48, current slot +0x58; sizeof 0x5c) are used by FDecalTextureAccumulator as the SDK declares them; the
  hash key multiplies by sizeof(NiTexture) (0x38 in both).

### Widescreen / lost device

- Nothing in u093 sizes anything: the world camera's frustum and port are drawn as they are (GameCamera / PlaceCamera
  set them: 4:3 unless g_bWidescreen, see the render and hud lanes), the HUD is the interface camera's (640 x 480
  width-fit, platform lane). The only fixed screen position is the watchdog's "Lost %d" at interface (100, 420),
  which a 16:9 crop (rows 60..420) cuts off. The flash capture is a 1024 x 1024 texture drawn by DrawScene with the
  world camera, so it holds the window's aspect squeezed into a square and is shown on a full-interface quad
  (render/TimedEffects).
- **Lost device**: the frame never tests for it. The engine does, at the first thing DrawScene does: g_spCamera->Clear
  calls NiDX9Renderer::ClearBuffer (1c6a80), which starts with TestCooperativeLevel and on D3DERR_DEVICENOTRESET
  calls Recreate (1c64b0); I did not read what it does on D3DERR_DEVICELOST beyond the compare, nor whether Recreate
  rebuilds the game's D3DPOOL_DEFAULT render textures (the flash capture, the water reflection, the spyglass lens,
  the advanced lighting's, the shadow manager's). The game's own textures made by RenderTexture::Create are not
  re-created by any game code I have seen. SwapBuffers (1bf7b0) just presents through the render target.

### Outside my files

- **render/FrameRender.h / .cpp: new** (in pirates.vcxproj). `eScreenDrawFlags` names g_screenId's bits;
  render/ShipShaders.h (SCREEN_ID_UNK400 = the interface pass), render/TimedEffects.h (SCREEN_ID_CAPTURING) and
  render/Water.cpp / render/SceneModelSetup.cpp (file statics for 0x4 / 0x20) still use their own names.
- ui/Fonts.h: now only includes core/IniFile.h, game/GameTypes.h, render/FrameRender.h, ui/FFont.h for its ~40
  includers (TODO(handoff): delete it when none includes it). The FUN_004d0cd0 forwarder was removed by someone else
  while I worked, with every caller renamed to RenderFrame.
- render/SceneLighting.h / .cpp: CreateSceneLights, LoadNavLights; ShowSnapPicture calls RenderFrame.
- render/Renderer.h / .cpp: SetTrilinearFiltering. render/EngineExtras.h: SetD3DFilterMode, NiDX9RendererAccess.
- platform/MovieAndGamepad.h / .cpp: `g_bMovieHasMoreFrames` (was the file static s_bMovieHasMoreFrames, 4cab6d;
  names row in u076.tsv updated); CursorHider gains Hide / Show and a `DEFERRED` constructor (RenderFrame's static);
  MovieSubtitles::Draw calls ClearHudNodes; includes render/FrameRender.h instead of ui/Fonts.h.
- render/Wake.h: `ShipWake::GetGeometry()`. game/GameGlobals.h: g_shipWakeAges is `unsigned short` (the age test is
  unsigned, `jbe`), g_unkMessageBoxAnchor's comment (a pending flash duration). terrain/FLandscapeCells.h:
  `FUN_00513fe0(UnkNodeList*, float)`. render/SneakLighting.h: I added SneakShadows::Render; the sneak lane's worker
  rewrote the header at the same time with the same member.
- Callers renamed: platform/WinMain.cpp (CreateSceneLights, SetTrilinearFiltering, CreateFontFiles, RenderFrame),
  game/CityEconomy.cpp (LoadNavLights), render/InterfaceTexture.cpp, ShipShaders.cpp, Sky.cpp, TimedEffects.cpp
  (DrawScene); each now includes the headers it uses instead of ui/Fonts.h. render/ShipShaders.cpp includes
  game/ShipSpawn.h (SetCameraNearFar: its standing compile error).
- core/IniFile.cpp: ParseColorText's fix (below). checks/names/u002.tsv: 32cd78 is g_pLandscapeManager (someone renamed
  g_pUnkCameraController across the tree, my file included, while I worked; the row had the old name).
- checks/units.tsv: u093 -> render/FrameRender, with a note on where its other functions went.
- buildcheck: render/FrameRender.h, platform/MovieAndGamepad.h, render/Wake.h, terrain/FLandscapeCells.h,
  render/SceneLighting.h, render/EngineExtras.h, ui/Fonts.h, render/Renderer.h, game/GameGlobals.h: 0 failures
  (two runs, 79 and 155 files).

Forwarders left (TODO(handoff) in render/FrameRender.h): `FUN_004d1130` (ui/FleetStatusScreen.cpp),
`FUN_004d1240` (render/AdvancedLighting.cpp, which appeared while I worked; it passes it as a draw function).

### Engine / library code in the range

d0880 (claimed: the compiler emits it for SwitchNearestLights' NiTPointerList<LightDistance*>) and d4580 (its
destructor, in u094's range: names row only). 1bf9e0 (the filter setter), 14b8c0 / 144d00 / 144ba0 (the
NiTextureAccumulator, NiAmbientLight, NiDirectionalLight constructors): names rows in checks/names/u093.tsv.

### Bugs fixed under PIRATES_BUGFIX (NOTES.md 2026-11-13, "the frame render")

- SwitchNearestLights: the 64-entry light table had no bound (stack overrun past 64 lights).
- DrawSceneModelLayer: a child of g_spUnkSceneNode1 that is not a listed model's root was drawn as the previous
  child's model (the first: an uninitialised pointer).
- ParseColorText (the fonts lane's candidate): the comma scans had no end test.
- Left alone: RenderFrame and DrawScene read g_pPauseMenu without a NULL test (it exists from start-up);
  UpdateWaterReflections and DrawScene use g_pLandscapeManager / g_pWater / g_pShadowManager unchecked where the
  screen bits imply them.

### Names I am unsure of (checks/provisional_names.tsv)

FDecalTextureAccumulator (the class has no RTTI name of its own: it keeps NiTextureAccumulator's; the image's two
named game accumulators, FInterfaceAccumulator 312bf8 and FPropertyOverrideAccumulator 3117c8, are other classes),
ClearHudNodes / keepHud, UpdateWaterReflections, DrawSceneModelLayer, SwitchNearestLights, the SCREEN_DRAW_NODE* /
CAPTURE / BATTLE_MODELS bit names, LoadNavLights, CreateSceneLights. g_unkMessageBoxAnchor keeps its name (users in
lanes in progress) though it is a pending flash duration.

### Next

Whoever brings the modern build up: the frame needs nothing from the engine port beyond the slot-shifted virtuals
and SetD3DFilterMode; check lost-device recovery of the game's render textures (above) on a fullscreen alt-tab
first. Then: rename g_unkMessageBoxAnchor (battle, duel, game, quest users) and the other lanes' private names for
the g_screenId bits to `eScreenDrawFlags`; drop ui/Fonts.h.
