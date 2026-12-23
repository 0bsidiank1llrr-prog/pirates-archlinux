# Lane: lighting (handoff)

The game's sky, lighting and shadow code on the engine: render/Sky (u097), the advanced lighting (u066's tail),
render/SneakLighting (u098), render/FShadowManager (u118). The engine is a modified Gamebryo 1.1.2
(`docs/engine_changes.md`).

## u097 render/Sky, 2026-11-13 (wave 3)

State: u097's 27 functions: 17 in render/Sky.cpp (15 match, 2 open), 5 written elsewhere (core/Angles 4 match,
render/SceneGraph 1 inlined), 4 engine functions given names rows, 1 left to its owner (dae80). Plus 2 of u066's in
core/Angles (CreateSinTable identical, GetAxisAlignedDistance match).

- render/Sky.cpp (checks/claims/Sky.tsv): 15 match; open:
  - d94f0 `SkyDome::SkyDome` and daa70 `SpyGlass::RenderViewedModel`: only `-NiLight +NiPointLight ctor`. The
    image's engine has NiPointLight's constructor inline (NiLight::NiLight, vtable store, three attenuations); the
    SDK's is out of line. Same calls and stores otherwise.
- core/Angles.cpp (checks/claims/Angles.tsv): CreateSinTable 95390 identical; GetAxisAlignedDistance 953d0,
  SafeGetAxisAlignedDistance db210, GetHeadingFromVector db270, GetDirectionFromVector db150, MakeEulerRotation
  dadc0 match.
- render/SceneGraph.cpp: ShowNumberedNodes dad10 inlined (its own recursion, the gate's naming).

Classes (layout: checks/layout/Sky.cpp, compiles):
- `SkyDome` (was UnkSkyDome; 0x28, `g_pSkyDome` 4c9dec): SkyBox (0x18) + far plane, cloud node, cloud light, cloud
  time. The clouds' turning speeds are their node names (NOTES.md, this date).
- `SpyGlass` (was UnkSkyObject; 0x5c, `g_pSpyGlass` 4c9de8): the telescope, "SpyGlass.nif" with a stencilled lens
  showing a 256 x 256 rendered texture of the world (the world render d1240 with the glass's camera) or of a copy
  of a model (the message box's ship). PlaceCamera d9d40, Show d9f50 (SailingRender inlines it at one site and the
  sailing worker already calls it by name), SetViewedModel daa10, Render d9f90 (called by u093's d0cd0).

Edges: render/Sky is d94f0..daaff. dad10, dadc0, db150..db3c6 are not sky code (core/Angles, render/SceneGraph);
dae80 is slot 15 of the game's NiTextureAccumulator subclass (vtable 30dfa0, made in u093's d1240): a hash-map insert
keyed on the geometry's texture (+0xb4 -> +0x28 -> +0x2c), the pool at +0x40..+0x48: for whoever writes u093
(ui/Fonts is the plan's guess for that unit; d1240 is the world render). checks/units.tsv has a comment row.

Engine code in the range (names rows in checks/names/u097.tsv, not transcribed): d9bc0 NiPointLight's scalar
deleting destructor (ICF-shared with NiDirectionalLight / NiAmbientLight), d9be0 NiPointLight::GetRTTI, dafc0 the
rotation product of NiAVObject::UpdateWorldData (name ours), db0a0 NiAVObject::UpdateWorldData. Also named: 282e0
NiAVObject::DetachProperty (out of line), 3179f4 NiRenderedTexture::ms_kDefaultPrefs.

Engine layout dependencies: none. The unit touches no NiDX9Renderer member past 0x604, not the texture manager's
flag, not NiGeometryBufferData. Camera members it uses (scene +0x154, renderer +0x188, frustum +0x128) and the
renderer's device (+0x60) are SDK offsets; virtual calls on nodes and cameras (AttachChild +0x70, DetachChild +0x74,
Click +0x70) are the shifted slots, made by name.
Slot 19 (+0x4c, UpdateDownwardPassVisible): neither called nor overridden here.

Header changes outside render/Sky.h:
- core/Angles.h (new): the heading helpers (from Sky.h and quest/TreasureMaps.h), HeadingToDegrees /
  HeadingToRadians, MakeEulerRotation. render/Sky.h and quest/TreasureMaps.h include it (TODO(handoff) comments:
  drop when their users include core/Angles.h).
- render/SceneGraph.h: ShowNumberedNodes (Sky.h includes SceneGraph.h for its users, same TODO).
- game/GameGlobals.h: `class SkyDome; class SpyGlass;`, g_pSkyDome / g_pSpyGlass (were g_pUnkSkyDome /
  g_pUnkSkyObject), SIN_TABLE_SIZE and g_sinTable (4c6cb0).
- game/CityEconomy.cpp: builds and frees SkyDome / SpyGlass by the new names.
- Buildcheck render/Sky.h and quest/TreasureMaps.h: no failure from these changes; the failures listed are other
  lanes' work in flight (ui/FxWidgets.h line 117/121, UnkShowMsgOrAskPlayer's MessageBoxSceneFn, FTrail's SwordTrail,
  Input's isdigit2, CityEconomy's undeclared FUN_00496370).

Forwarders left in render/Sky.h (TODO(handoff)): `#define g_pUnkSkyDome g_pSkyDome`, FUN_004d96a0 (SetModel),
FUN_004d9af0 (MoveClouds), for duel/Duel.cpp, ui/CareerScreen.cpp and render/Water.cpp (155-156).

Bugs fixed under PIRATES_BUGFIX (NOTES.md, 2026-11-13 lighting lane):
- SpyGlass::RenderViewedModel (daa70): a new point light on the model's copy every frame the message shows, never
  removed. Now one light, moved.
- GetAxisAlignedDistance (953d0): read the int after the 256-entry sine table in the last 1/256 of a quarter turn.
Left alone (NOTES.md): GetAxisAlignedDistance's second-quarter branch uses one minus the sine (SafeGet... never
reaches it); SpyGlass's initial m_fov of 45 in heading units.

Names I am unsure of: checks/provisional_names.tsv (SkyDome and its members, SpyGlass's m_depth / m_size / frame and
the lens function names, the 0xfa0 screen bits, dafc0's name, the direction eighths).

## Not done after u097 (superseded: see the sections below)

The advanced lighting, u118 and u098 were left; the second worker of the wave took them in that order.

## u118 render/FShadowManager and the advanced lighting (u066's tail), 2026-11-13 (wave 3)

State: render/FShadowManager.cpp (checks/claims/FShadowManager.tsv): 11 claims, 1 identical (SetShadowColor), 10
match. render/AdvancedLighting.cpp (checks/claims/AdvancedLighting.tsv): 9 claims, 9 match. Nothing open, nothing
not written. Layout: checks/layout/FShadowManager.cpp (all five classes; compiles).

- Not claimed: 10be00 / 10bef0, the out-of-line copies of QuadMeshBuilder's inline constructor and destructor (in the
  header, read against the listing: same stores and order); the gate cannot emit out-of-line copies of a
  constructor or destructor. Names rows say what they are.
- u118's real range is 10b1d0..10c49f. 10c4a0..10c7ff (10c4a0, 10c4d0 SetDragRange, 10c550 / 10c5d0 SetStepX / Y,
  10c650 / 10c680 / 10c6b0 / 10c6d0 / 10c740) are FxDragWidget's: the ui lane's, left; their placeholders are gone
  from render/FShadowManager.h (nobody called them). u119 (the plan's ui/FxDragAndDrop) from 10d070 to 10ee00 is the
  shadow volume code (SceneModelShadow's constructor / destructor 10d070 / 10d2f0, Render 10d3e0 and its builders
  10d520..10e4d0): it belongs in render/FShadowManager and is not written (checks/units.tsv says so).

Classes (real names where the image gives them):
- `FShadowManager` (0x24, the image's name: "FShadowManager::Render"): disabled flag, camera-changed flag, cos(1
  degree), the world camera, the screen polygon, the shadow colour, the queue NiTArray<SceneModelShadow*> (100, 100).
- `RenderTexture` (0x14, ours): texture, scene, camera, draw function, time. `typedef void (*DrawFunction)()`
  (ui/Fonts.h's FUN_004d1240 now returns void: it returns nothing).
- `QuadMeshBuilder` (0x34, the land lane's name; vtable 31169c, one slot: Create). Create's sixth parameter is the
  landscape lane's `NiTexturingPropertyPtr*` (unused here).
- `SceneModelShadow` (0x68): fields filled in to +0x58 (volume) and the three property pointers; not written.
- `AdvancedLighting` (0x18, the ini file's name): two RenderTextures (world, blur), the reflective lists
  (NiTArray<NiTArray<NiAVObject*>*>, vtable 30aaec), DarkAmount, AddAmount, ShadowDarkness. Its declarations moved
  out of quest/TreasureMaps.h into render/AdvancedLighting.h.

NiRenderer slots (the image's NiDX9Renderer vtable 2c7430; the renderer gained no slots): +0x40 SetRenderTarget,
+0x74 SetBackgroundColor(const NiColor&), +0xbc BeginPaint, +0xc0 EndPaint, +0xc4 SetCameraData; on the renderer's
sorter +0x34 StartAccumulating, +0x38 FinishAccumulating; IDirect3DDevice9 +0x14 EvictManagedResources, +0x88
StretchRect. All called by name. Slot 19 (+0x4c) is neither called nor overridden here; Display (+0x60 in the image)
and DetachChild (+0x74 on NiNode) are the shifted scene-object slots, called by name.

Engine layout dependencies: none. Nothing here touches NiDX9Renderer past 0x604, the texture manager's flag at 0x10
(not set by this code: the shadow pass is untextured by construction, stencil plus material) or
NiGeometryBufferData. One SDK access added to render/EngineExtras.h: `GetRenderedTextureSurface`
(NiDX9RenderTarget::m_pkRenderTarget, +0xc, protected in the SDK; same offset in the image), with a TODO(engine).

Header changes outside my own: render/EngineExtras.h (above); game/GameGlobals.h (`class AdvancedLighting;`,
`class FShadowManager;`, g_pShadowManager 4c97d0 and g_pAdvancedLighting 4cab30, moved from render/FShadowManager.h
and input/Input.h); ui/Fonts.h (FUN_004d1240 returns void); quest/TreasureMaps.h (the AdvancedLighting
declarations replaced by an include of render/AdvancedLighting.h, TODO(handoff) until render/SceneModel.cpp and
platform/WinMain.cpp include it); input/Input.cpp (Ctrl+A calls g_pAdvancedLighting->LoadSettings). Buildcheck of
render/FShadowManager.h, render/EngineExtras.h, ui/Fonts.h, quest/TreasureMaps.h, input/Input.h: no failure from these
changes (the failures are other lanes' in flight: terrain/Terrain.h's OnContextLoaded, render/SceneModel.cpp's
ShadowProjector, ShipShaders' SetCameraNearFar, LandscapeConfig / Terrain.cpp).

Bugs fixed under PIRATES_BUGFIX (NOTES.md 2026-11-13, lighting lane, u118):
- AdvancedLighting::DrawWorldBlur (95a10): the second and third quads set up and drawn through the first one's
  variable. No visible change: the function is set as a draw function for a texture that is never rendered.
- QuadMeshBuilder::Create (10c1d0): returned an unset pointer for a type-2 builder; now NULL.
Left alone: Create's arrays leak for a type-2 builder.

Engine code given names rows (checks/names/u118.tsv, u066.tsv): NiScreenPolygon's constructor 1539e0 and Draw
1538c0, NiTriShape's constructor 151810, the NiTArray<SceneModelShadow*> vtable 311680, the list array's vtable
30aaec and deleting destructor 96340.

## What is left in the lane (exactly), after the second worker of wave 3

1. **The shadow volumes, u119's 10d070..10ee00** (corpus build/prep/u119/; the lead's priority, on the path to the
   first main-menu frame): `SceneModelShadow` (0x68, declared in render/FShadowManager.h with the fields read so far)
   into render/FShadowManager.cpp. Not started. What I read: the constructor 10d070 (this in ESI, node pushed) keeps
   the node only if it is a NiTriBasedGeom (+8), makes a stencil property (+0x5c: on, func 7 ALWAYS, pass 3
   INCREMENT, fail / zfail KEEP, ref 1, draw mode 1), an alpha property (+0x60: blending on, src 1 ZERO, dest 0 ONE,
   no test, no sorter), a z-buffer property (+0x64: test on, write off), +4 = 2.0, +1 = is NiTriStrips, +2 = geometry
   +0xc0 non-zero (skinned), +0x14 = unit (0, 0, -1), +0 dirty, zeroes +0x48 / +0x4c / +0x2c / +0x30 / +0x54, builds
   with 10df50 (list) or 10e4d0 (strips) unless skinned, and releases +0x58. 10d2f0 is the destructor (releases
   +0x58..+0x64, operator delete of +0x48 / +0x4c / +0x2c / +0x30). 10d3e0 `Render(camera)`: world direction
   (+0x20) = local direction * world rotate; if not dirty, moves the volume (+0x58) to the geometry's world
   translate / |scale| and updates it; else rebuilds (10d520 / 10d630 by +2, then 10d9c0) and clears dirty;
   10d880 / 10dec0 are helpers of those. Rename `m_unk04` (SceneModelSetup.cpp sets it to 0.5; the constructor to
   2.0: probably the volume's extrusion length) and the m_unk0c / m_unk2c gaps when written (no placeholder names).
2. **u098 render/SneakLighting**: the header is written (render/SneakLighting.h, the full 0x2f4 layout: lanterns,
   rotations, light levels, the four frame lists, ground, player, the shader list, enabled, the ground fog), no
   provisional line, buildcheck clean; **render/SneakLighting.cpp is not written** (no claims). Every function is
   read and described in the header; notes for the transcription: db3d0 AttachSneakShader (cdecl; loads
   "AttenuationXY.dds" with LoadTexture(path, NULL) into `new ShaderMap(tex, 1, CLAMP_S_CLAMP_T, FILTER_BILERP, 0)`
   when GetShaderMapCount() < 2; skips culled objects and "window", "glow*", "plane*", "Object02"; attaches with
   NiShaderFactory::AttachShader to a geometry, recurses into a node and-ing the results); db570 the shader name
   switch (0 and 1 one light); db5d0 constructor (fLightRange 0x39aec33e, +4 9e6, lanterns (0, 0, 100) with
   identity rotations, f3DirLight (1e7, -5e6, -1e7), background (0, 0, 1), LoadGroundFog); db7e0 destructor;
   db8b0 LoadGroundFog ("fx_groundfog01.nif" via LoadNif, 19 clones, GetLatestKeyTime, per copy UpdateEffects /
   UpdateProperties / Update(0, true), times i * length * 0.05); db9a0 SetLightLevels; dba00 SetLightConstants
   (NiShaderFactory::GetInstance() evaluated, then the static UpdateGlobalShaderConstant); dbba0 UpdateLanterns
   ("object0" of each of the first 8 guards, SetModelLightDirection(guard, root - lantern), rotation columns
   (dir x up, dir, up) with dir = unitised XY offset, then (MakeZRotation(-15 degrees) * it).Transpose());
   dbda0 SetModelLights (pow(d, 2) via the float _Pow_int: lanterns whose XY distance is below bound radius + 3000);
   dbec0 SetShaderConstants (names in the decomp; f3ViewPos is g_spCamera's world translate); dc090
   AttachShaderTree (first geometry, shader kept with m_shaders.AddHead); dc190 AddStaticModel; dc390 Render;
   dc3f0 / dc5a0 the two passes (dc5a0 ends with g_spUnkSceneNode3->CullShow(g_spCamera); its props / crew loops
   have SceneModel::GetRoot inlined). dcd30 / dcd50 / dcd70 are NiTPointerList<NiShaderPtr> template code (not to
   transcribe; name rows). platform/Benchmark.cpp still calls FUN_004db3d0 (forwarder in SneakLighting.h,
   TODO(handoff)).
3. dae80 (slot 15 of the game's NiTextureAccumulator subclass, vtable 30dfa0): ui/Fonts (u093) has not declared the
   class; left.

## u119 (the shadow volumes) and u098 render/SneakLighting, 2026-11-13 (wave 3, third worker)

State: render/FShadowManager.cpp gained 10 claims (u119's 10d070..10edf3): 9 match, 1 open (BuildStripFaces: inlining
only: FaceNormal out of line in ours, the original's loop unrolled 4x). render/SneakLighting.cpp (new, in
pirates.vcxproj; checks/claims/SneakLighting.tsv): 17 claims, 13 match, 4 open, all inlining only (destructor: the
list's RemoveAll out of line in ours; AttachShaderTree: the AddHead name is the NiAVObject list's ICF twin, the
recursion shows as "unexplained"; AttachSneakShader: ShaderMap's constructor out of line in ours; RenderLitPass: the
original inlines SceneModel::GetRoot with its background-load wait at every props / crew use). Nothing not written.
Layout: checks/layout/FShadowManager.cpp (every SceneModelShadow field) and checks/layout/SneakLighting.cpp (new), both
compile.

- SceneModelShadow (render/FShadowManager.h, 0x68): every field named (no m_unk left): edges (+0x0c / +0x10, ShadowEdge
  pairs), m_direction (world light, +0x14), m_modelDirection (+0x20: was m_worldDirection, which had the meaning
  backwards: it is the light in the geometry's model space, times 1e9 once built), deformed vertices / normals (skinned),
  the volume's counts and arrays (+0x34..+0x40), the strip faces (+0x44..+0x4c), the cap (+0x50 / +0x54), the volume
  NiTriShapePtr and the three typed property pointers. m_unk04 is m_unused04 (nothing reads it; NOTES). m_pNode is now
  NiTriBasedGeom*. How the volume works: NOTES.md 2026-11-13 "lighting lane, the shadow volumes".
- Methods: Render 10d3e0, FindSilhouette 10d520 / FindSkinnedSilhouette 10d630 / FindStripSilhouette 10d880, BuildVolume
  10d9c0, ToggleEdge 10dec0, BuildFaceNormals 10df50, BuildStripFaces 10e4d0; constructor 10d070, destructor 10d2f0.
- SneakShadows: every function of the handoff written as read there, with these corrections from the listing:
  f3ViewPos is the camera's local translate (+0x5c); SetModelLights compares with <= ; RenderLitPass's order is player,
  guards, ground, buildings (the glow drawn first with Display, outside the shaders), props, crew, then
  g_spUnkSceneNode3; UpdateLanterns' rotation columns are (dir x up, dir, up) then (MakeZRotation(-15 deg) * it)^T.
  g_pSneakShadows is defined in SneakLighting.cpp.

Header changes outside my files: render/FShadowManager.h (SceneModelShadow, ShadowVertexIndex / ShadowEdge; includes
the property and NiTriShape headers); render/SceneModelSetup.cpp (m_unk04 -> m_unused04, one line). Buildcheck
render/FShadowManager.h: 33 files, 0 fail. No forwarders left.

Engine layout dependencies: none. BuildVolume makes and reuses a NiTriShapeDynamicData (SetActiveVertexCount /
SetActiveTriangleCount, MarkAsChanged) but never touches NiGeometryBufferData (so not its added dword at 0x30), nor the
texture manager's flag, nor NiDX9Renderer past 0x604. Display (+0x60 in the image) is called by name on the volume and
on SneakShadows' glows; slot 19 is neither called nor overridden.

Bugs fixed under PIRATES_BUGFIX (NOTES.md): SceneModelShadow frees new[]'d arrays with the scalar delete
(FreeShadowArray); the silhouette's vertex indices are signed shorts (ShadowVertexIndex). Neither is visible.
Left alone (NOTES.md): the constructor's unchecked m_pNode, first strip only, skinned strips, m_edgeCount
uninitialised, AttachSneakShader's "plane" over 4 characters, the dropped GetRoot in RenderLitPass, AddStaticModel's
NULL root, SneakShadows +0x04 unread.

Engine code given names rows (checks/names/u098.tsv): dcd30 / dcd50 / dcd70, NiTPointerList<NiShaderPtr>'s deleting
destructors and destructor.

Not mine and still placeholder: g_spUnkSceneNode3 (4ea000, drawn last by RenderLitPass): 32 files use it, several in
progress; u098 alone does not show what the node holds.

## What is left in the lane (exactly), after the third worker of wave 3

1. dae80: render/FrameRender.h now declares FDecalTextureAccumulator::RegisterObject (the frame-render worker's file,
   in progress when I finished): theirs.
Nothing else: render/Sky, AdvancedLighting, FShadowManager (with the shadow volumes) and SneakLighting are written.
