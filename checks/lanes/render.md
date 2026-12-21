# Lane: render (handoff)

The game's own rendering code on the engine: wakes, water, sparkle, sky, lighting, ship models and shaders, HUD
drawing. The engine is a modified Gamebryo 1.1.2 (NOTES.md, 2026-11-12/13).

## First real run of the x64 build: the user's sailing / tavern / shipwright symptoms, 2026-11-13 (render fix lane)

**How to look at a frame headless**: `/script=` action `<ms> shot <file>` (platform/HeadlessScript, PIRATES_MODERN)
saves the next RenderFrame's back buffer before Present as a 24-bit .bmp in the working directory (it also logs the
back-buffer format: X8R8G8B8 here). Harness copy with its own run folder: `build/run64_render/run.ps1 -GameConfig
(Get-Content build/run64_render/cfg_user.txt)` (the user's detail settings: WorldDetail 5, WaterDetail 3,
AdvancedLighting 1, DisplayShadows 1, windowed 1280 x 720); scripts there: `sail.txt` (new career -> town menu -> Sail
away -> sailing), `wright.txt` (-> shipwright), `tavern.txt` (-> town tavern). Shots: build/tmp_render/before, after.

| Symptom | Cause | Fix | Pictures |
|---|---|---|---|
| no ground on islands, only floating canopies | (1) every NSB shader ran without its vertex / pixel shader: engine change 12 (1.2.2's "as given" shader file lookup against the game's name-only asset index); (2) a PIRATES_BUGFIX in LoadLandscapeGlobals turned terrain fading off, which takes the shader path the original never runs (no packers registered, no TTerrain shaders loaded) | port.patch (NiD3DShaderProgramFactory.cpp); LandscapeConfig.cpp back to the original | before/sailing_island.png, after/a128.png, after/island_crop.png |
| red / black canopies | the same: TCanopy without its shaders | (engine fix) | same |
| white speckle over the sea | the same: TOceanWaterSparkle_11 without its shaders | (engine fix) | before/water_zoom.png, after/water_zoom.png |
| ghosts (tavern, shipwright), seam a fifth in from the left | AdvancedLighting's darken / glow quads covered the 4:3 interface only; the render texture holds the whole Hor+ screen, so the glow was the wide view squeezed into the box (a shifted copy) and the darkening stopped at the box | AdvancedLightingQuad covers GetHudScreenRect under PIRATES_MODERN | before/shipwright_ghost.png, after/shipwright.png, after/tavern.png |

Second round (render oracle diffs; NOTES.md 2026-11-13 "first real run's render faults", second round):

| Difference | Cause | Fix | Verified |
|---|---|---|---|
| fog / sky colour (0xFF677AB9 vs 0xFF75B1D9) | SetSkyColors parameters named the wrong way round | SceneLighting.h/.cpp, CityEconomy.cpp | f4FogColor equal (cdb) |
| player's clothes (stage 1..3 textures swapped) | DressPlayerModel shader maps 1 / 2 swapped | SceneModelSetup.cpp | tavern diff |
| stage 0 POINT | D3DX state blocks vs render-state cache (engine_changes 14) | port.patch ReapplyCachedStates | tavern, townmenu; original POINT in sailing / land battle: user's decision |
| governor stage 3 PROJECTED | 1.2.2 resets texture-transform flags (engine_changes 13) | port.patch | governor diff |

Open from the oracle: governor: one character (256x128 DXT1 texture, 7 parts) missing from all three passes on
ours (probably different game state between the runs: check the scene's cast); tavern NPCs' 256x128 vs 512x512
textures and strip counts (a level-of-detail difference?); main menu: a text batch with twice the triangles;
open_sea: CULLMODE / alpha / specular on a few draws; land battle: samplers 2 / 3 CLAMP vs WRAP, missing meshes;
shipwright clouds (rand() layout); the ship card's model; the clock difference in the shipwright run.

Third round (2026-11-13 morning; NOTES.md "render lane, third round"): ship card, shipwright clock: closed by the
pinned clock. Main menu version line, tavern _tav textures (PIRATES_BUGFIX), particle quads: not faults. D3DX
leftovers (CLAMP, POINT, stage-1 PROJECTED, fog on) proven with `PIRATES_D3DX_RESYNC=0`; Map's default filter ported
(engine_changes 15).

**Hand-over (render lane, next worker)**
- Private build: `MSBuild pirates.vcxproj /m /p:Configuration=Release;Platform=x64;OutDir=<repo>\build\devbuild_render\x64\;IntDir=<repo>\build\devbuild_render\x64\obj\`
  (MSBuild at D:\dev\ide\vsi\MSBuild\Current\Bin\amd64). Engine: edit build/gamebryo/src, `port.py build`, then
  `port.py diff` (check `find build/gamebryo/src -newer port.patch` is empty before you start).
- Captures of ours without disturbing the oracle worker: `python build/tmp_render/cap_resync.py <0|1> <view...>`
  (run folder RenderOracleOurs_resync, sides ours_dxvk_resync0 / 1; the env var sets the resync switch).
  `bash build/tmp_render/families.sh <side> <view...>` = diff.py's sampler / stage / fog rows.
- Live headless runs with cdb breakpoints: build/run64_render (bpTOD.txt: SetTimeOfDay log; bpGOV.txt: governor scene
  dump; bpDANCE.txt + dance_menu.txt: dance with the boxes answered; menu.txt: quick start). ShowTownCard answered by
  `r rax` as capture.py does.
- Texture identity: `python build/tmp_render/ddshash.py <hash8...>` (index of unpacked DDS level 0).
- **Closed: the governor's "missing" player is oracle timing, not a bug.** The town-scene cues run on
  GetElapsedTimeMs (timeGetTime, GameGlobals.h), which the oracle does not pin (only QueryPerformanceCounter). The
  player's cue 1000 is pc_govm_pc_enter_ec1000.kf: he walks in from off-screen. At oracle frame 120 ours is 3.57 s
  into it (our frames are short), and the original is further along. Live headless shots (build/tmp_render/gov_a.png at
  ~1.7 s: absent; gov_c.png at ~14 s: standing at the right edge, as in the original) show him arriving. All 57 bones of
  every pc_govm KF bind (build/tmp/engine/bind_x64.tsv). To compare town scenes frame for frame, the oracle should pin
  timeGetTime as well.
- Closed (fourth round, inert): MIPFILTER LINEAR -> NONE on about 40 draws per view, whether the switch is on or off (interface sheet
  #6a7290c0, particles, crew textures). Probably textures with one level, where 1.2.2 chooses NONE; check in
  NiD3DTextureStage / the filter-mode table against the image before calling it inert.
- Open 3: the four leftovers in normal play (which survive the first town visit) are not measured yet: the oracle
  says sailing is LINEAR after a town visit.
- HeadlessScript.cpp reads PIRATES_D3DX_RESYNC (test runs only, not an option).
- Fourth round (NOTES 2026-11-13 "render lane, fourth round"): sneak shadows / sidewalk closed (an off-screen cell
  row from the Angles out-of-table value, fixed in 67139f7); Open 2 (MIPFILTER) closed as inert (one level on both
  sides everywhere); the particle rand() divergence is the harness clock (fix in capture.py, oracle worker).
  Still open: the sneak_warm clear colour (black vs 0c0c59), which comes from the warm-up's quit / main-menu path.
- Private oracle runs: build/tmp_render/cap_probe.py (player / camera probe), cap_rand.py (particle update owners),
  cap_clock.py (ours with the clock reset at the gate), all in build/render_oracle/ProbeOursRender (never a folder
  named RenderOracleOurs_*: the oracle worker's cleanup kills those). Analysis: stencil_draws.py / stencil_rt.py,
  world_at.py, sidewalk_vis.py, mip_pairs.py, clears.py, tex_frames.py; xref_va.py (absolute-address references in
  the gog exe, e.g. writes to a global).

**Watch list**
- Dithering: not reproduced. The back buffer is X8R8G8B8 (logged by `shot`), and no ordered pattern shows in shots of
  the same views. The user's pictures may come from his capture tool (OBS's graphics hook loads into pirates64.exe).
- Shipwright: the colour streaks on the horizon were not reproduced, before or after the fixes (the set is
  uncapped, so its sides show the dock). If they come back, suspect the glow render texture (512 x 512, cleared only
  through the camera's viewport).
- Water at WaterDetail 3: TOceanWaterEMBM_11 (effect) and TOceanWaterSparkle_11 attach (cdb: AttachShader returns
  true for all of them). No comparison with the original has been made yet: the render oracle worker's capture decides.
  engine_changes.md 10 (texture-transform flags) is the first suspect if the reflection looks wrong.
- The non-fading terrain shader path (ShaderRenderMode) is dead in the original and broken in the same way there:
  never select it.

## u100 render/Wake, 2026-11-13 (wave 3)

State: 10 functions written: 1 identical, 7 match, 2 open, 0 inlined. 12 functions in the range not written (not
wakes, see edges).

Open:
- e0a80 `WakeFunction::Sample`: open only on `-CIfmod +CIfmod`. A gate quirk: the original calls the CRT thunk
  named `MSVCR71.DLL::_CIfmod`, which the gate keys by name; ours resolves `__CIfmod` to an address. Same function.
- e1510 `ShipWake::Update`: our compile does not inline `ClearPoints`, `NiPoint3::operator-` and `Length` (one path),
  and the original's `lea ecx, [eax - 0x1e]` is our `add ecx, -0x1e` (the `+0xffffffe2`). Read through: same calls,
  branches and stores.

Edges: the dispatch range starts at dfec0, but dfec0..e0880 (12 functions) are the trade screen's: fragments of
u099's FUN_004dd8f0 / FUN_004de1e0 taking the shopData in a register (buy / sell one unit, the two checkboxes, the
cursor, the cargo value, dumping cargo until it fits, the crew check), plus e0390, which quest/VillainQuests.h reads
as `GetShipHudModelPose` (also called by the shipwright). Not written: they need u099's shopData layout (GameTypes.h
is frozen this wave) and the context of dd8f0; their declarations moved from render/Wake.h to town/TradeScreen.h.
checks/units.tsv: dfec0..e08cf should be town/TradeScreen; render/Wake starts at e08d0 (OutputPirateGraphicsRemarksF)
and ends at e2487 (after ShipWake::Update).

What the unit is:
- `WakeFunction` (12 bytes: NiPixelDataPtr, scale, offset): a curve read from row 0 of an 8-bit image, `Load`,
  `SampleNearest`, `Sample` (linear). Two in `g_wakeFunctions` (WakeSpreadFunc, WakeAlphaFunc); render/WaterSparkle
  (u102) has three more at 726bc8 / 726bd4 / 726be0 (SparkleAlphaFunction, SparkleRotationFunction,
  SparkleScaleFunction) and calls Load, Sample and SampleNearest. A neutral name (`FunctionImage`) would fit both;
  kept the wake one because the strings say "wake function image".
- `ShipWake` (0x36c bytes, `g_shipWakes[256]` per ship slot): a 30-point ring of `WakePoint` (0x1c), a 60-vertex
  NiTriStrips on the scene root. Created by battle/BattleReset (5a940) as `new ShipWake(ship, ship->GetScale())`,
  then `Update(ship, time, flag)` every frame.
- `LoadWakeSettings(iniPath)`: the ini group WAKE (also sets `g_bRenderWaypointLines`), called from InitEngine.
- `OutputPirateGraphicsRemarksF(level, format, ...)`: the remark wrapper for the group "PiratesGraphics"
  (`g_pirateGraphicsRemarkGroup`, 32648c), the same shape as core's `OutputMainRemarksF`.

Header changes outside render/Wake.h:
- terrain/FLandscapeCells.h: FUN_00514ae0 -> `bool IntersectSegments2D(NiPoint2 a0, NiPoint2 a1, NiPoint2 b0,
  NiPoint2 b1, NiPoint2* hit)` (four points by value, 8 dwords; the hit point comes back through ECX). Only caller
  is ShipWake::Update. Build-checked: no includers.
- town/TradeScreen.h: the 12 trade-screen declarations above. Build-checked: only game/GameState.cpp fails, as it did.

For off-limits files (in render/Wake.h, "For game/GameTypes.h and game/GameGlobals.h (after consolidation)"):
- `UnkCameraController` with `worldDetail` at +0xc (CityEconomy.cpp's struct, copied whole; Update draws no wake at
  world detail 0; u101 and u105 test the same field). `g_pUnkCameraController` (32cd78).
- `NiNodePtr g_spSceneRoot` (4e9fe8): set in InitEngine, nodes all over the game attach to it; u015's names row calls it
  `g_pUnkWaterArg`.
- game/GameState.cpp has to drop its local `extern void* g_shipWakes[256]` and its local `UnkCameraController`
  (both now clash with render/Wake.h: two of its current errors), and free a wake with `delete g_shipWakes[i]`.

Forwarder left: `FUN_004e1470(int)` in render/Wake.h (calls `~ShipWake`) for game/GameState.cpp's ResetShipWake.

Engine code: none in the range. Engine functions the unit calls, given names rows in checks/names/u100.tsv:
NiAVObject::UpdateProperties 134130 and UpdateEffects 134350 (in u135's range), NiImageConverter::GetImageConverter
14aad0, NiPoint3::operator== 284c0 (out of line; Ghidra calls it D3DXVECTOR3::operator==), the NiTriStrips /
NiTexturingProperty / Map / NiObjectNET constructors, NiColorA::WHITE 31779c, NiPoint3::ZERO 327430,
NiMessageBox::ms_pfnMessageBox 317a84.

What the render-side classes showed (for u101, u102, u097):
- The added scene-object virtual: `NiNode::AttachChild` is at vtable +0x70 and `DetachChild` at +0x74 in the image
  (SDK: +0x6c / +0x70). Neither this unit nor anything it calls overrides or calls db0a0 itself.
- `NiGeometryData` vtable +0x34 / +0x38 are `SetActiveVertexCount` / `GetActiveVertexCount` as in the SDK (no shift:
  not a scene object). +0x32 is `m_usDirtyFlags` (consistency in the top bits), +0x3c `NiTriBasedGeomData::m_usTriangles`.
- The game's `NiTexturingProperty::SetBaseMap` is a bare `m_kMaps.SetAt(BASE_INDEX, map)`; the SDK's also deletes the
  old map when it differs. Harmless here (only called when there is no base map), but it is another place where
  the image's engine headers are not the evaluation SDK's.
- NiVertexColorProperty / NiAlphaProperty / NiZBufferProperty constructors are inlined (NiObjectNET ctor + vtable
  store); `new` of engine objects is `operator new` 133c78, arrays `operator new[]` 133c9d.

Bugs fixed under PIRATES_BUGFIX:
- ShipWake::ShipWake (e0d80): `m_lastTime` was never initialised and Update returns while `time < m_lastTime`;
  starts at 0 now. Evidence in NOTES.md (2026-11-13).

Oddities left alone:
- Update overwrites `g_wakeFunctions[WF_Spread].m_scale` (the configured WakeSpreadFuncScale) with
  `distanceAlong * 0.0025 * 250` for every point, then samples it.
- Update samples the spread function a second time with `1 - age` and throws the result away; the alpha function
  (WakeAlphaFunc) is loaded but never sampled. Looks like the second call was meant for WF_Alpha, but nothing says
  what it would have fed.
- The fold pass passes the same point twice as the first segment (`vertices[first - 2]` for both ends), so it tests
  a degenerate segment against the next three cross-sections. Probably meant `first - 1`; visual only, left.
- `SetActiveVertexCount` (slot 13) on NiTriStripsData looks like the engine's empty base implementation (113ce0,
  shared by many slots), so the clamp to 2..58 probably does nothing; the triangle count stays 58.
- `WakeFunction::Sample` reads one past the row at t = 1 (`floor(x) + 1`), and neither sampler clamps t.
- `MarkAsChanged` gets vertex | colour, not texture, though Update rewrites the texture coordinates.

Names I am unsure of (checks/provisional_names.tsv): `m_spUnk` (+0x358, only ever cleared), `m_unkFlag` (+0x364),
`g_wakeTexture`'s size (512), `IntersectSegments2D`'s argument order.

Next worker in this lane: u101 render/Water is the scene root's main user next to this; read the WaterSparkle
(u102) calls into WakeFunction before naming its three curves, and keep `OutputPirateGraphicsRemarksF` as the
logging entry point.

## u101 render/Water (+ u102 started), 2026-11-13 (wave 3)

State: 27 functions written in render/Water.cpp: 1 identical, 22 match, 1 inlined, 3 open. u102 render/WaterSparkle:
1 of its functions written (match), the rest not written (list below).

Open:
- e2ec0 `Water::Update`: only `-CIfmod +CIfmod`, the gate's name quirk for the CRT fmod thunk (as WakeFunction::Sample).
- e3ee0 `Water::CreateReflectiveWater`: the original inlines `NiTexturingProperty::ShaderMap`'s constructor (Map
  constructor + vtable store); ours calls it. Same calls and stores otherwise.
- e3800 `Water::GetReflectionTexture`: the original inlines GetD3DDevice (1002d0); and the gate resolves our
  `NiRenderedTexture::Create` to another "Create" (4fcaa0). Read through: same calls.

Edges: the class continues outside the range. e45e0 (in u102's range) is `Water::SetRotation` and 53810 (in u036's,
left by the scene lane) is `Water::SetCamera`; both written and claimed in Water.tsv. e24b0..e45df is all Water.

What the unit is: `Water` (0x108 bytes, `g_pWater` 32cd74; GameTypes.h's `OverworldCamera`): the sea as a 3 x 3 grid
of tiles that follows the camera's sea point snapped to whole tiles (100000 * scale), Water.nif at detail 0,
ReflectiveWater.nif with the TOceanWaterEMBM shaders above it, a WaterBasin.nif grid 161 below on the scene root, two
`WaterSparkle`s, and from detail 2 a reflection: `AddReflectedObject` nodes and a sky box (SkyBoxMidDayREF_FLAT.nif,
textured from the sky dome each frame) drawn mirrored with a `GameCamera` into a 512x512 NiRenderedTexture, and the
"mtxReflect" / "fBumpOffset" / "f4Depths" / "fWaterTexScale" shader constants.

Header changes outside render/Water.h:
- render/WaterSparkle.h (u102): `WaterSparkle` (0x3c; constructor inline, it is inlined in ~Water's owner),
  g_sparkleBattleScale / g_bSwirlDisableShipBattle (3264b8 / 3264bc); removed the FUN_ lines of the methods.
- render/Renderer.h (u113, another worker edits it too): `SkyBox` (100ce0 ctor, 100ea0 dtor, 101040 Render),
  `GetCameraFov` ff4c0, `SetCameraFov` ff510, `GetCameraSeaPoint` ff890, `GetCameraViewMatrix` ff930,
  `GetCameraProjectionMatrix` ff9a0, `FindObjectOfType` 101140 (names in checks/names/u101.tsv).
- render/FEntity.h (u126): `FEntity` with its seven virtual slots (vtable 312a2c) and `m_spRoot` (+0x44); slots 1,
  5, 6 named from their bodies only.
- render/Sky.h (u097): `UnkSkyDome` derives from `SkyBox` (d94f0 builds the SkyBox part first) and has the inline
  `GetRoot()` that e2ec0 inlines.
- render/Wake.cpp: two PIRATES_BUGFIX fixes (below).
Buildcheck of those headers: clean except files failing for their own reasons (platform/MovieAndGamepad.cpp
FUN_004d3c60 undeclared, sneak/SneakAroundTown.cpp missing sneak/SneakDraw.h).

Forwarder left: `Water::SetUnk68` -> SetShipBattle, for duel/Duel.cpp.

For the lead (after consolidation):
- game/CityEconomy.cpp lines 132..159 now read `g_pWater->m_spLitNode` (+0xc) where the original reads +0x1c, which
  is `m_spBasin` (the old OverworldCamera::pLitNode was at +0x1c): the scene lights must attach `m_spBasin`.
- GameTypes.h `OverworldCamera` / GameGlobals.h `g_pOverworldCamera` are `Water` / `g_pWater`;
  `g_bWidescreen` (4cac36) is declared in render/Water.h.

Engine / library code found: none in the range. Named: NiShaderFactory::GetInstance 147720, NiShader::GetName 1dbd60,
NiMatrix3::IDENTITY 3179b0, NiNode / NiGeometry m_RTTI, the D3DXMatrixMultiply / D3DXMatrixTranslation thunks.
The added scene-object vtable slot is before +0x4c, not at +0x6c (NOTES.md, this date): db0a0 is most likely
NiAVObject::UpdateWorldData. Water calls UpdateDownwardPass (+0x4c), PurgeRendererData (+0x64), UpdateUpwardPass
(+0x80), all by name.

Bugs fixed under PIRATES_BUGFIX (NOTES.md):
- WakeFunction::Sample (e0a80): read one past the row at t = 1; index clamped.
- ShipWake::Update (e1510): the fold pass's segment had the same vertex at both ends; now left to right vertex.
- Water::RenderReflection (e3490): new[] freed with scalar delete; delete[].
Left alone: Water::SetRotation resets m_spSimpleWater at detail 0 though Update turns m_spRoot.

u102 not written: e4660 (the WATERSPARKLE ini group, 1687 bytes), e4d30 (frees the sparkle textures and the three
Sparkle*Function images 726bc8 / 726bd4 / 726be0), e4f70 (spawn: wind direction, random scale and speed,
AddReflectedObject), e5240, e52c0 (caller u077), e5440, e54b0, e5530, e55f0 (`WaterSparkle::Update`), e59f0
(`WaterSparkle::Reset`, 1876 bytes), e6150 (caller u086), e62b0, e6320, e6480, and the scalar deleting destructors
e4d00, e6290, e6300, e6360, e63c0, e63e0, e64f0, e6540, e6560, e6580 (identify their classes first; several look
like engine template instantiations). e65a0 / e6770 are LandscapeManager's (terrain lane): not u102's.

Next in this lane: finish u102 from e55f0 / e4f70, then e4660. e55f0 calls Sample (result to e5240, the vertex
alpha), Sample again (to e5440, a z rotation in degrees) and SampleNearest (times m_scale, the node's scale): that
fits SparkleAlphaFunction, SparkleRotationFunction, SparkleScaleFunction, but read which of 726bc8 / 726bd4 / 726be0
each call gets from its register before naming them.

## u102 render/WaterSparkle (finished), 2026-11-13 (wave 3)

State: 23 claimed in WaterSparkle.tsv: 4 identical, 12 match, 1 inlined, 6 open, 0 not written. e65a0 / e6770 are
LandscapeManager's (terrain); e6560 / e6580 are deleting destructors of LandscapeManager's NiTPointerList
instances (vtables 30fd00 / 30fdc4, called from e65a0 / e6770): the terrain lane's file emits them, not claimed here.
e6420 is NiTMapBase::RemoveAll, shared (named, not claimed).

Open:
- e4660 `LoadWaterSparkleSettings`: our frame is 0x10 bigger (0x107c, the three 1 KB buffers and locals laid out
  differently), `__chkstk` vs `_alloca_probe` (same CRT routine), and the original calls NiPointer::operator= (11ac30)
  and the list destructor e6320 out of line where ours inlines them; the list's NewItem is called through the vtable
  constant on its side, through the symbol on ours. Same calls, order and stores otherwise.
- e6300 / e4d00 (list and SceneFunctorList deleting destructors): the original calls the list destructor e6320, ours
  inlines it (RemoveAll).
- e63c0 NiTMap::DeleteItem: the original frees the item through b0650 (u078's range, not identified), ours through
  operator delete.
- e6150 `SetEmittance`: the original calls NiVertexColorProperty's constructor (aae10), ours inlines it.
- e5530 `SetTextureScale`: the original divides by 2 with DIV (i % 2, i / 2 at once) and sets the consistency /
  dirty bits with two byte operations; ours shifts and merges the flags into one word store. Same values.
Also: render/Water's `Water::Update` (e2ec0) is now open on `-FUN_004e59f0 +FUN_004e4f70`: the original inlines
SetActive(false) there (its m_bActive test is the only one, so `Stop()` is gone and Water calls SetActive(false)).

What the unit is: `WaterSparkle` (0x3c, two in Water), the sun-sparkle quad (NiTriStrips, one or two texture sets,
TWaterSparkle_11 shader without the animation) and its swirl (a clone of SwirlModel, a particle effect, attached to
g_spUnkLitNode only while it plays). e59f0 is `CreateGeometry` (it builds once; u101's `Reset` was wrong).
`SetActive(bool)` (e4f70) places a sparkle away from the wind near the flagship (g_ships[0] / 1000) with random
scale and speed; `Update` (e55f0) spawns by SparkleSpawnProbability, moves it, samples the curves, starts a swirl.
`SetColor` (e52c0, called by u077 adc20 with the light colour) and `SetEmittance` (e6150, called by c27a0).
The three curves (evidence: e4660's ESI per Load, e55f0's EDI / ESI per sample): 326bc8 SparkleAlphaFunction
(Sample -> SetAlpha), 326bd4 SparkleRotationFunction (Sample -> SetRotationDegrees), 326be0 SparkleScaleFunction
(SampleNearest -> scale). One array `g_sparkleFunctions[3]`, `eSparkleFunction` SPF_*.

Header changes outside render/WaterSparkle.h (buildcheck clean for each):
- terrain/FLandscapeCells.h (u122, unwritten): the scene functors `SceneFunctor`, `SceneFunctorList`,
  `ParticleSystemFunctor` (115270), `MoveUpFunctor` (115140) and `TraverseScene` (114f80), replacing their FUN_ lines.
- audio/TimeOfDayAudio.h: FUN_004a9600 -> `float RandomUnit(unsigned int* seed)` (u074 defines it; not written).
- render/BackgroundObjects.h: FUN_004c27a0 -> `SetEmittanceRecursive(NiAVObject*, const NiColor*)`.
- render/EngineExtras.h (new): `UpdateDownwardPassVisible`, the added scene-object virtual (below).
- render/Wake.h: dropped the FUN_004e1470 forwarder (GameState.cpp already deletes the wake) and the duplicate
  g_spSceneRoot (GameGlobals.h has it; Wake.h includes GameGlobals.h now).
- render/Water.h: its "after consolidation" block is gone: g_bWidescreen (4cac36) moved to GameGlobals.h;
  OverworldCamera was already gone from the tree.
- game/CityEconomy.cpp: the scene lights attach `g_pWater->m_spBasin` (+0x1c), not m_spLitNode (+0xc), as the
  previous worker reported; calls LoadWaterSparkleSettings / ShutdownWaterSparkles by name.
- render/Water.cpp: the e340e call through UpdateDownwardPassVisible; SetActive(false) instead of Stop().

The added scene-object virtual: e340e (MirrorReflectedScene) is the only +0x4c call on a scene object in the lane's
code (u100..u102 corpora). Corrected. terrain/Terrain.cpp's three UpdateDownwardPass calls are +0x48 in the
original (ea1cb / ea265 / ea33e): right. NOTES.md 2026-11-13 (u102).

Bug fixed under PIRATES_BUGFIX: e4660 tested the texture array instead of the loaded texture (NOTES.md).
Oddities left alone: Update reads m_spSwirl->GetParent() without a NULL test where its first use tests it (the
swirl always exists once the sparkle is created); the spawn and swirl tests compare a fresh random number with
`1 - probability` (so the probabilities are per update, frame-rate dependent).

Names I am unsure of (provisional_names.tsv): the functor family's names, SetColor / SetEmittance(Recursive),
RandomUnit. 327424 (g_tavernBackgroundColor) is most likely NiColor::BLACK (used as a material colour here).

Next in this lane: u113 render/Renderer (the next render unit by address that no lane holds; no .cpp yet). Its
header already has FUN_00500600 (load a NIF, used for SwirlModel and the water tiles) and LoadTexture.

## u113 render/Renderer (+ GameCamera, SkyBox, SceneGraph), 2026-11-13 (wave 3)

State: 53 claimed, 8 not transcribed (engine / template code): 8 identical, 30 match, 13 inlined, 2 open, 0 not
written. Gate: `python tools/gate/tucheck.py src/render/<File>.cpp` for GameCamera, Renderer, SkyBox, SceneGraph.

Open:
- ff930 `GetCameraViewMatrix`: `-0x110`: the original forms &m_kWorldUp with `add esi, 0x110`, ours addresses it
  directly; and ours copies the sea point into a D3DXVECTOR3 where the original passes the NiPoint3. Same calls.
- 100ce0 `SkyBox::SkyBox`: 108 / 172 instructions: the original's FEntity::GetRoot returned a NiNodePtr by value
  (an inc / dec around every use); render/FEntity.h (u126, in progress) has it return NiNode*. Same calls and stores.
Inlined: SceneGraph's recursive walkers show their own self-call as `+FUN_...` (a gate quirk); GetTexture
(UnlockTextureList is a call in ours), BackgroundLoadOnExit (ours calls NiObject::DynamicCast, the original inlines it).

Files (checks/units.tsv has the split): ff360..ffa7f `render/GameCamera` (GameCamera: ctor, AttachScene, Dolly,
TakeStep, Animate; GetCameraFov, SetCameraFov, SetCameraClipPlanes, CenterCameraOn, GetCameraSeaPoint, the D3D view /
projection matrices, IsBoundVisible); ffa80..100cdf `render/Renderer` (CreateRenderer, DestroyRenderer, the stream
GameStream with GameSearchPath and GameTexturePalette, LoadNif, the background loads QueueBackgroundLoad /
PollBackgroundLoads / GameStream::BackgroundLoadOnExit, LoadTexture, ListSourceTextures, GetD3DDevice (inline),
GetSupportedShaderVersions, AreShadersSupported, CreateShaderLibrary, LoadShaderLibrary, SetBackgroundColor, SetGamma,
ChooseDeviceDesc, FreeLandscapeObjects, Renderer::Get, OutputFAxisRemarksF); 100ce0..10113f `render/SkyBox`;
101140..10225f `render/SceneGraph` (FindObjectOfType, Attach/DetachShaderTree (u095's names), SetPropertyTree,
GetLatestKeyTime, PrecacheGeometryTree, MergeTriStrips, BakeWorldTransform, DetachObjectsNamed, SetVisibleByName,
DetachEnvironmentMaps, RemoveTextureMap, StripTangentSpace). The unit ends at 10225f; 102260.. is ui/FxWidgets.

Engine / template code, not transcribed (named in checks/names/u113.tsv where callers need it): 1002b0 / 100b10 /
100ba0 the background-load list's NiTPointerList destructors (vtables 710ac8 -> 710b3c); 100b50
NiTPointerList::Remove; 100bf0 NiD3DShaderProgramFactory::SetProgramDirectory (also called by the engine, 1bdd70);
1021b0 a template array's deleting destructor (vtable 710bf8); 1021e0 / 102220 NiTexturingProperty::SetGlowMap /
SetGlossMap. Outside the range, engine in the game band: 100bc0 NiStream::SaveLinkID.

Engine layouts (the lead's question): no code in u113 reads or writes NiDX9Renderer past 0x604, the texture manager's
flag or NiGeometryBufferData +0x30. Two engine-header dependencies, both in render/EngineExtras.h with TODO(engine):
`GetFormattedSize` (NiDX9SourceTextureData::m_uiFormattedSize, +0x50, protected in the SDK; ListSourceTextures) and
`DropReferenceKeepObject` (LoadNif and BackgroundLoadOnExit decrement a node's count without the delete test). No +0x4c
call in the range; NiNode::DetachChild (+0x74 in the image: 100f02, 101d62, 101ee2) and NiCamera::Click (+0x70: 101130)
are called by name. GetD3DDevice reads NiRenderer::ms_pkRenderer (327c30): u063's names row had put that symbol at
4ea08c (g_spRenderer); corrected.

Widescreen / alt-tab (details in NOTES.md 2026-11-13 u113): CreateRenderer makes the device at the window's size
(any aspect), X8R8G8B8 / D24S8, vsync (PRESENT_INTERVAL_ONE), DISCARD, 2 back buffers, lockable, default refresh,
adapter 0, USE_FULLSCREEN only when full screen. No mode enumeration here (BuildModeList's 4:3 filter, u080, reads the
engine's adapter mode list). GameCamera's frustum is 4:3 whatever the window (fov across the diagonal, aspect fixed);
the 16:9 path of the other SetCameraFov callers hangs on g_bWidescreen (4cac36), which no code stores. No
TestCooperativeLevel / Reset in the range: lost devices are the engine's.

Header changes outside my files (buildcheck: only failures that are not mine: render/SceneModel.h's
SetFlagNodeTexture / SetNationTexture (in progress), ui/ and sailing/ files' own errors):
- render/SceneModel.h (scenemodel lane): SceneModelLoad's +4..+0xf named (m_pfnLoaded, m_spPath, m_pScene).
- render/FEntity.h (u126, in progress): UnkEntitySingleton (4ca53c, constructor 11ffd0), DestroyUnkEntitySingleton
  (120050), g_spUnkEntityModel (4ea52c), appended at the end.
- core/BackgroundLoader.h: ShutdownUnkStringMap (118d30). render/EngineExtras.h: the two accessors above.
- render/Sky.h includes render/SkyBox.h. input/Input.h: g_pBackgroundStream moved to render/Renderer.h.
- game/ShipSpawn.cpp, game/CityEconomy.cpp, input/Input.cpp, render/Water.cpp, render/WaterSparkle.cpp call the new
  names. Water::Update's reflection camera calls GameCamera::Animate.
- checks/names/u063.tsv: ms_pkRenderer's rva.

Forwarders (TODO(handoff)): render/Renderer.h includes GameCamera.h / SceneGraph.h / SkyBox.h for files in progress;
FUN_00500600 (LoadNif: land/LandBattleScene, terrain/LandscapeConfig, render/SceneModel), FUN_005007e0
(PollBackgroundLoads) and FUN_00500b50 (g_pSceneModelLoads->Remove) for render/SceneModel; FUN_004ff6b0 and
AnimateCamera in render/GameCamera.h (pedia/PediaPages, platform/WinMain: their cameras are declared NiCamera though
they are GameCameras, as are game/GameGlobals.h's g_pCamera / g_spCamera / kUiCamera); FUN_00501e50 / FUN_00501f40 in
render/SceneGraph.h for duel/Duel.

For render/ShipShaders.cpp (in progress): it calls SetCameraNearFar without including game/ShipSpawn.h; the original
(d4fc9) calls ShipSpawn's 12840, so the include is the fix. u113's ff590 is SetCameraClipPlanes (renamed to keep
ShipSpawn's name).

Bug fixed under PIRATES_BUGFIX: GetSupportedShaderVersions leaked the IDirect3D9 it made when no device existed
(NOTES.md). Oddities left alone: GetLatestKeyTime tests the object for NULL only around the child loop, then reads its
properties; DestroyRenderer leaves g_pBackgroundStream, g_pSceneModelLoads and Renderer::ms_pInstance dangling;
GetCameraProjectionMatrix gives D3DXMatrixPerspectiveRH the frustum's size at distance 1 as the size at the near plane
(right only for near 1; Water's reflection camera has near 10: worth checking against the shader's use of
"mtxReflect"); GetCameraSeaPoint returns a point above the camera for an upward view.

Names I am unsure of: checks/provisional_names.tsv (GameCamera's pitch / roll, Animate, the Game* stream classes,
the Unk landscape objects and entity singleton, GetLatestKeyTime, StripTangentSpace, SetPropertyTree's flags).

Next in this lane: render/Sky (u097) now has SkyBox to build on (UnkSkyDome's d94f0 builds a SkyBox first); then the
render units by address after ui/FxWidgets.

## Texture filtering setting, 2026-11-13 (0.2.0)

`[Modern] TextureFiltering` (render/Renderer.h `eTextureFiltering`; engine_changes.md 18) defaults to 16: world
samplers that minify a mipmapped source texture with LINEAR become ANISOTROPIC with MAXANISOTROPY 16. **The render
oracle's captures of ours run with `TextureFiltering=1`** (tools/render_oracle/capture.py `config_text`), the
original's filtering, so the sampler-state families still compare draw for draw. Any other capture of ours that is
compared with the original needs the same line. Headless A/B of the setting on one frozen frame:
build/run64_aniso (bps_toggle.txt flips g_textureFiltering 16 <-> 1 after each shot; a shot named z* sets the game
clock's scale to 0 and GF_Paused first).
