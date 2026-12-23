# Lane: terrain (handoff)

The world's landscape: Landscape.ini, the terrains made from it (FLandscape, the one class the image names by
source file, `.\FLandscape.cpp`, and the game's Terrain on it), their cells, textures, shaders, canopy and surf,
and the thread that streams their maps and cells in. Units u103..u106, u121..u123; the background loader (u124,
core/BackgroundLoader) is the stream controller's base class.

## u103 terrain/LandscapeConfig, 2026-11-13

**State**: 14 claimed: 1 identical, 9 match, 4 open, 0 not written. Gate: `python tools/gate/tucheck.py
src/terrain/LandscapeConfig.cpp`. Layout: `checks/layout/Terrain.cpp` (compiles; every offset the code uses).

Open, all explained, none a behaviour difference I know of:
- e6770 `~LandscapeManager`: our NiTPointerList<void*> destructor (canopy +8) is inlined to RemoveAll; the original
  calls its out-of-line copy ee250.
- e6ac0 `LoadLandscape`: `-CIfmod +CIfmod`, the same function under two symbol forms (import thunk vs `__CIfmod`).
- e7510 `GetGroundHeight`: the original inlines FLandscapeStreamController::SetControlMode (ee310: Mutex lock, store,
  ReleaseMutex); ours calls it.
- e7060 `ProbeLand`: in the first of its two wait loops the original inlines BackgroundLoader::IsContextLoaded
  (119880, the context map lookup, the two remarks, the mutex); the second loop calls it. Ours calls it in both.

**Real edges**: the unit is one class, `LandscapeManager` (no vtable, 0xcc bytes): constructor e65a0 and destructor
e6770 sit in u102's range (render/WaterSparkle) and are written here; e6ac0..e7f00 as dispatched; its
LoadLPTextureNames e7fe0 and LoadLandscapeGlobals e80c0 continue into u104 (declared in my header, not written).
e6fe0 is the compiler's vector deleting destructor of Terrain (`??_ETerrain@@UAEPAXI@Z`), emitted here for
`delete[] m_terrains`; claimed, identical. Add e65a0 / e6770 to terrain/LandscapeConfig in `checks/units.tsv`.

**The manager is game/CityEconomy's `UnkCameraController`** (`g_pUnkCameraController`, rva 32cd78; also declared in
GameState.cpp and CityQueries.cpp). After consolidation: replace that struct with `LandscapeManager`
(terrain/LandscapeConfig.h) and rename the global (`g_pLandscapeManager`); CityEconomy's local declarations of
FUN_004e65a0 / FUN_004e6770 become `new LandscapeManager(...)` / `delete`; its `landscape` field (+0x88) is
`m_pStreamController`, its `unkMode` (+0x5c) `m_framesSinceStreaming`, `bUnkActive` (+0x78) `m_bActive`.

**Lane header**: `src/terrain/LandscapeTypes.h` holds what the lane shares: FLandscape (0xac; base vtable 311868, 11
slots, the ones not read are `UnkVirtualN`), Terrain (0x124, vtable 30fe2c), LandscapeRenderMode and its two fading
kinds, the texture table `g_landscapeTextures[256]` (LandscapeTexture is a bare NiRefObject: its 0x48-byte layout is
u121's 111f90 to read), the sand colours, FLandscapeStreamController (0x180) and, in a `// For
core/BackgroundLoader.h (after consolidation):` block, `BackgroundLoader : Thread` with its three context
functions and `g_pBackgroundLoader` (4cad2c). The boundary between BackgroundLoader and the stream controller (I put
it at 0x70) is a guess; the controller's own fields are placed by offset only.
`UnkLandscapeCanopy` (0x18: model NiPointer, int, NiTPointerList) is in terrain/TerrainShader.h, next to its
functions. TerrainConfig and LandscapeManager are in terrain/LandscapeConfig.h.

**Header changes outside my own header** (all provisional, all compile; `buildcheck` fails now only in core files
of the consolidation in flight):
- terrain/FLandscape.h, LandscapeTextures.h, LandscapeShader.h, TerrainShader.h, LandscapeStreaming.h: placeholders
  that are now members or named functions removed (each header says where they went); the rest that I call kept as
  FUN_ with real prototypes: e8500 / e8560 (LandscapeManager*), ea9a0 / eb5b0 / ec000 (Terrain*), ebf70, ee510,
  eeff0, eee00 (no arguments), ee4d0 (canopy), 511c80 (FLandscape*). These include terrain/LandscapeTypes.h now.
- ui/Fonts.h: d02e0 is `ParseColorText(char* text, NiColor* color)` (text in EAX, colour in EDI).
- render/WaterSparkle.h: e65a0 / e6770 removed (they are the manager's constructor and destructor).
- render/Renderer.h already had `GetSupportedShaderVersions(unsigned int*, unsigned int*)` (the compares are
  unsigned).

**Forwarders left**: terrain/TerrainShader.h keeps `unsigned int FUN_004ee310(unsigned int)` for
game/CityEconomy.cpp (`// TODO(handoff)`); the real one is `FLandscapeStreamController::SetControlMode(int)` and needs
the controller (EDI in the original; CityEconomy passes none). In LandscapeConfig.cpp `ProbeLand` reads
g_heightMap through `(short)` casts (`TODO(handoff)`): the original reads it with MOVSX; game/GameGlobals.h should
have it as `short g_heightMap[135366]`.

**For the lead (off-limits files)**: game/GameGlobals.h `short g_heightMap` (above); the UnkCameraController
replacement (above). core/BackgroundLoader.h: take the block from LandscapeTypes.h. IniFile: I use the
consolidated core/IniFile.h (`IniFile ini;` with its constructor and destructor; the original's e6ac0 builds the
NiTArray inline and calls f8f50 at the end).

**Engine / library code**: effc0 `NiTMapBase<unsigned char, String*>::SetAt`, e6420 `NiTMapBase::RemoveAll` (core's
stringint_map_clear), ee250 `NiTPointerList::~NiTPointerList` (vtable 70fce8), 13bb30 NiNode::NiNode, 127b0 the
vector constructor iterator: names rows in checks/names/u103.tsv with the decorated symbols so the gate resolves
them. NiNode::AttachChild is called at vtable +0x70 in the original (the Firaxis slot db0a0 before it); ours goes
through the SDK header (+0x6c), same function (NiNode slot 28 = 13c280).

**Bugs / oddities left alone**:
- e6770: after deleting the LP texture names' strings it empties the LB map a second time instead of the LP map;
  harmless (the LP map's destructor empties it right after).
- e6ac0: passes TerrainConfig.cellHeight (CellHeight) where FLandscape::InitLandscape stores its cell width (+0x7c,
  divided into m_width) and cellWidth where it stores the cell height; equal in the shipped data or deliberate,
  not known.
- e6ac0: ZPos is scaled and then overwritten by `(127.5 - WaterLevel) * unitsZ - ZScale * 127.5` (ZPos from the ini
  ends up unused except as iniZPos).
- e7db0 (LoadTerrainTextures, not reloading) loads each texture once per terrain; LoadLandscapeTexture returns at
  once when the slot is filled, so only the first counts.
- e7db0 reads "Color" twice per group, once per sand texture id.
- e7760 passes the world position (not the divided one) to Terrain::IsSurfaceType; e7850 passes the divided one to
  GetCanopyDensity. The caller passes divisors of 1, so nothing differs today.
- u104's e80c0 (not mine) sets m_bFadingEnabled from the last int it read, which is NumCausticImages when
  CausticImages is present: a reused local in the original. The next worker: check, and fix under PIRATES_BUGFIX
  if that reading holds.

**Names I am unsure of** are in checks/provisional_names.tsv (25 rows: the class names LandscapeManager and
Terrain, the render modes, ProbeLand, several fields). Names rows: checks/names/u103.tsv; members and engine
templates are written as decorated symbols there, because the gate's resolver does not match `Class::Method` rows.

**Next worker in this lane (u104, terrain/LandscapeTextures)**: start from LandscapeTypes.h's Terrain: its
constructor e8ff0 and destructor e9170 give the fields 0xac..0x124 (+0xac NiPointer, +0xb8 / +0xcc the canopy map,
+0xe8..+0xf4 four NiPointers, +0xf8 an array with vtable 70fe10, +0x114 a NiTMap); the 0x124 total is pinned by the
layout check. Write LoadLandscapeGlobals (e80c0) and LoadLPTextureNames (e7fe0) as LandscapeManager members (the
field names are in my header, from e80c0's keys), and FUN_004e8500 / e8560 as members too (they delete the elements
of m_unkListAC / m_unkListBC: name the lists' element types from what fills them). Then u121 (FLandscape): the
virtuals of slots 1..9 still have placeholder names and guessed signatures.

## u104 terrain/Terrain (+ LandscapeManager members in terrain/LandscapeConfig), 2026-11-13

**State**: 25 claimed: 1 identical, 14 match, 4 inlined, 6 open, 0 not written. `src/terrain/Terrain.cpp` (15: 1 identical, 10 match, 2 inlined,
2 open); `src/terrain/LandscapeConfig.cpp` gained 10 (4 match, 2 inlined, 4 open). Gates:
`python tools/gate/tucheck.py src/terrain/Terrain.cpp`, `... LandscapeConfig.cpp`. Layout: `checks/layout/Terrain.cpp`
now pins Terrain 0xac..0x124, the stream controller's +0x74 / +0xa4, the canopy's pool, the feature item.

Open, all explained:
- e9480 `Terrain::DrawCanopy`: ours inlines NiBound::WhichSide (ee070) where the original calls it.
- e9920 `Terrain::UpdateModels`: `-CIfmod +CIfmod`, two symbol forms of one function (as LoadLandscape).
- e8860 `UseLBTextures`, e8b60 `UseLPTextures`: CIfmod forms, and ours calls NiTMap::GetNext out of line. e8b60 also:
  the original's feature switch table starts at 0x12 (a dead `case 0x12` in the source?) and its map loop ends on
  a pointer; same behaviour.
- e8a10 `UseNavTextures`: written as RestoreNavTextures() + the store; the original inlines e8ea0 into it.
- e8ea0 `RestoreNavTextures`: ours inlines DeleteFeatures (e8560).
- Inlined: e9170 (~FLandscape inlined in the original), ea360 (ours calls NiTPointerList::AddHead), e8500 / e8560
  (ours calls NiTListBase::RemoveAll). e6770 `~LandscapeManager` is still open (now also inlines e8500 / e8560).

**Real edges**: u104 is two things. e7fe0..e8ea0 are LandscapeManager members (in LandscapeConfig.cpp, as u103
said); e8ff0..ea360 are Terrain's (constructor, destructor, canopy, models, slots 6, 7, 10) plus `InitCanopy`
(e93b0, a free function over the canopy globals). The file is **terrain/Terrain** (units.tsv says
terrain/LandscapeTextures: please change the row); terrain/LandscapeTextures.h is gone (its declarations are
members now). Terrain's class moved from LandscapeTypes.h to the new terrain/Terrain.h, with the canopy and
caustic globals (defined in Terrain.cpp).

**Header changes outside my own**: LandscapeTypes.h (Terrain out; FLandscape slots 6 / 7 are AttachModels /
DetachModels, OnContextLoaded returns bool; FLandscapeStreamController: `m_landscapes` NiTArray at +0x74,
`m_pagingParams[TP_COUNT][TPP_COUNT]` at +0xa4, `RefreshLandscape` (116e10); eTerrainPaging; g_landscapeMutex
(327058)); LandscapeConfig.h (new members, `m_straddleHeight` is int, lists `m_unkListA` / `m_features` with item
types); TerrainShader.h (UnkLandscapeCanopy: constructor ee1c0, FillPool ee100, GetModel, inline ReturnInstance,
`m_maxPoolSize`, `m_pool` is NiTPointerList<NiAVObjectPtr>; u103's ee250 names row changed to match);
LandscapeShader.h (LoadCausticImages = ebe80; ec0a0 / ec270 / ec790 / ece40 take the Terrain, ed130 the extra
data); FLandscape.h (511f10 takes the landscape); LandscapeStreaming.h (516e10 is the member); FLandscapeCells.h
(114da0 = DistanceToSegment2D(NiPoint2 x3)); core/BackgroundLoader.h (u103's block moved in, with AddFile 119610,
GetFile 119580, CopyBuffer 1198f0, DestroyBuffer 119a90, MakeIndexedFilePath 11a700; their FUN_ lines removed);
game/GameGlobals.h (g_timeOfDay 4cabd4, g_bUnkLightingDirty 3264bd). game/CityEconomy.cpp calls
`m_pStreamController->SetControlMode(0)`; the FUN_004ee310 forwarder is gone. buildcheck: terrain, core
BackgroundLoader and CityEconomy compile; the failures it shows are other lanes' files in flight.

**Left**: the g_heightMap `(short)` casts (TODO(handoff) in ProbeLand and UseLPTextures): GameGlobals.h has it
unsigned, and sailing/FleetAndLandmarks.cpp (in progress) compares it with an unsigned 0xffff, so the type cannot
change until that file does. g_landscapeMutex has no definition yet (its initializer is not in u103 / u104).

**Bugs** (NOTES.md 2026-11-13, u104): fixed e80c0 FadingEnabled overwritten by NumCausticImages (**the shipped ini
hits it: the fix turns fading off in the modern build**); fixed ea360 surf model detached through the tree model's
parent. Left: ~Terrain passes canopy buffers where their addresses belong; the caustics error message is never
shown; LM_SHADER gets four uninitialised ints; CellWidth / CellHeight swap is moot in the shipped data.

**Engine**: no u104 class is a scene object; calls at +0x48 (UpdateDownwardPass), +0x60 (Display), +0x70 / +0x74;
none at +0x4c.

**Next in the lane**: u105 (terrain/LandscapeShader): ea8b0 / ea8f0 (Terrain slots 8, 9), ec140 / ec170 / ec1a0
(slots 4, 5, 1), ea9a0, eb5b0, ec000 / ec0a0 (they fill Terrain's m_textures), ed490 (fills m_unkListA: name its
item type), ebe80 LoadCausticImages; and whoever sets Terrain's m_canopyWidth / Height, m_canopyCells and m_spUnkF0.

## u105 Terrain's canopy, flattening, shader constants (in terrain/Terrain + terrain/LandscapeConfig), 2026-11-13

**State**: 25 claimed: 1 identical, 21 match, 0 inlined, 3 open, 0 not written. There is no LandscapeShader class:
ea8b0..ed270 are Terrain members (and three free functions over Terrain's globals), written into
`src/terrain/Terrain.cpp` (21); ed1a0..ed490 are LandscapeManager members, in `src/terrain/LandscapeConfig.cpp` (4).
units.tsv u105 is now terrain/Terrain (ed1a0, ed240, ed370, ed490 went to terrain/LandscapeConfig).
`terrain/LandscapeShader.h` holds only a forwarder (below). Gates: `python tools/gate/tucheck.py src/terrain/Terrain.cpp`,
`... LandscapeConfig.cpp`. Layout: `checks/layout/Terrain.cpp` gained the canopy grid, CanopyCellData, the cell,
the feature / flat spot and manager offsets used here.

Open, all explained, none a behaviour difference:
- ec000 `SaveTextures`, ec0a0 `RestoreTextures`: `-0x114` only: the original makes the map's address with
  `add esi, 0x114` for the register-convention template call, ours with `lea edi, [ecx + 0x114]` (masked).
- ed490 `PrepareTerrains`: our compile folds the dead radius switch (only `MFE_TreasureTemple` reaches it, so only
  500 is taken; the original keeps the table) and inlines DeleteFlatSpots (e8500).

**What the range is**: slots 8 / 9 `OnCellLoaded` / `OnCellUnloading(FLandscapeCell*)` (a streamed-in cell counts
uses of the canopy cells over it, making them on first use; an unloading cell releases them and leaves the packer
map); `UpdateShaderConstants` (LM_SHADER / LM_SHADER2 extra data + f4LandscapeParams / Values), slots 4 / 5 / 1
(`SetTextureOffsetX / Y`, `SetScaleZ`, each then UpdateShaderConstants); the canopy (`AddCanopyCells`,
`ReleaseCanopyCells`, `CreateCanopyCell`, `UpdateCanopyHeights`, `SetCanopyShaderConstants`; the "CXD" extra data is
`CanopyCellData`, vtable 30fe5c, 8x8 `CanopySample`s); `SaveTextures` / `RestoreTextures` (the texture table <->
m_textures); `DrawModels`; the heightmap levelling (`FlattenSpots` over the manager's +0xac list, now
`m_flatSpots` of `LandscapeFlatSpot`; `FlattenFeatures` / `RestoreFeatures` over `m_features`, whose items are now
`LandscapeFeature` with the levelled rectangle and saved heights / normals); `IsSurfaceType`; `LoadCausticImages`,
`DeleteCausticImages`; manager: `DrawShaderTerrains`, `DrawTerrainModels`, `AddFeature`, `PrepareTerrains`
(PrepareSailing's ed490). **Who sets the canopy size and grids**: `AddCanopyCells` on the first loaded cell.
**m_spUnkF0** (and m_unkModelE0): nothing in u103..u106 or u121..u124 stores a non-null value; they look unused.

**Header changes outside the lane's Terrain.h**:
- terrain/LandscapeTypes.h: `g_landscapeTextures` is `NiTexturingPropertyPtr[256]` (1120c0 makes a
  NiTexturingProperty per slot and sets its base texture; `LandscapeTexture` is gone), `GetLandscapeTexture(id)`
  inline, `SetLandscapeTexture` (1120c0); FLandscape slot 1 is `SetScaleZ(float)` (base edf00 stores +0x8c), slots
  8 / 9 `OnCellLoaded` / `OnCellUnloading(FLandscapeCell*)`, +0x8 `FLandscapeCell*** m_cells`, +0x5c `m_normals`,
  +0x64 `NiTPointerMap<unsigned int, LandscapeSurfaceTypes*>* m_pSurfaceTypes`, `GetTerrainCode` (113540);
  provisional `FLandscapeCell` and `LandscapeSurfaceTypes`.
- terrain/Terrain.h: `CANOPY_CELL_EMPTY`, `CanopySample`, `CanopyCellData`; `m_canopyCells` is `NiGeometryPtr**`,
  `m_canopyCellFlags` -> `signed char** m_canopyCellUses`, `m_unkC4` -> `unsigned int m_loadedCells`; the members
  above; LoadCausticImages returns bool and takes an unsigned count.
- terrain/LandscapeConfig.h: `UnkLandscapeListItemA` -> `LandscapeFlatSpot`, `UnkLandscapeFeature` ->
  `LandscapeFeature` (fields at +0x10..+0x20), `m_unkListA` -> `m_flatSpots`, `DeleteUnkListA` -> `DeleteFlatSpots`
  (claims and u104 names row renamed), AddFeature's bool is `flatSpot`.
- terrain/TerrainShader.h: `UnkLandscapeCanopy::TakeInstance()` inline; `g_pLandscapeByNormals` (4cacb8) replaces
  the FUN_004ed8f0 declaration (ed8f0 is NiTMapBase::RemoveAt). terrain/FLandscape.h: FUN_005120c0 / FUN_00513540
  removed (named above).
- core/MathUtil.h (new): `RoundHalfTowardZero`. quest/VillainQuests.cpp and land/LandBattleSetup.cpp have file-static
  copies of it (both lanes in progress: not touched); replace them when those files are free.
- LandscapeConfig.cpp: the u104 `(short)` casts on g_heightMap are gone (GameGlobals has it as short now); the map
  feature values in UseLPTextures are `MFE_` names.
- buildcheck: the terrain headers' includers compile; the failures it reports (battle/ShipBattleCore, town/Governor,
  town/Tavern) are those files' own in-flight errors.

**Forwarders left**: `terrain/LandscapeShader.h` keeps `FUN_004ed490(LandscapeManager*, bool)` ->
`PrepareTerrains` for sailing/SailingLoop.cpp (in progress). When it is free: call
`g_pUnkCameraController->PrepareTerrains(...)`, include terrain/LandscapeConfig.h, and delete LandscapeShader.h.

**Engine / library code**: ed7b0 `NiTMapBase<..., unsigned char, NiTexturePtr>::SetAt` and ed860 `GetNext`
(m_textures), with names rows; also named for the gate: ed8f0 RemoveAt, edf70 / ee010
`NiTPointerList<NiAVObjectPtr>::RemoveHead` / `AddHead` (u106's range), 133e70 `NiAVObject::CullShow`, 147ca0 /
147d10 NiExtraData ctor / dtor, 11bfc0 GetAt for the surface map. **Engine layout changes: none in u105.** No
renderer members, no NiGeometryBufferData, no packing parameters, no +0x4c call. Virtual calls at image +0x70 / +0x74
on nodes (AttachChild / DetachChild, the change-1 shift; ours through the SDK header, same functions). Related to
change 8: `g_pLandscapeByNormals` is the map the game's normal packer ef100 (u106) reads; OnCellUnloading removes a
cell geometry's normal array from it.

**Bugs** (NOTES.md 2026-11-13, terrain u105): fixed `ReleaseCanopyCells` releases only the first canopy row (the
counts of the others only grow and wrap); `UpdateCanopyHeights` reads one byte past canopy map 0; `DeleteCausticImages`
empties 32 entries regardless of the count (and through NULL without caustics); `~Terrain`'s canopy CopyBuffer calls
(u104's candidate) pass the buffers where their addresses belong. Settled, left: the LM_SHADER of four uninitialised
ints is never reached (UpdateShaderConstants makes it first); the caustics error text is never shown (harmless);
UpdateCanopyHeights reads the next row past the right edge (density stays 0); PrepareTerrains' dead radius switch.

**Names I am unsure of**: rows in checks/provisional_names.tsv (FLandscapeCell and its m_width, OnCellLoaded /
OnCellUnloading, GetTerrainCode, m_pSurfaceTypes, LandscapeSurfaceTypes, CanopySample.unk8, PrepareTerrains,
DrawShaderTerrains, LandscapeFlatSpot, LandscapeFeature, g_pLandscapeByNormals). Names: checks/names/u105.tsv.

**Next in the lane (u106, terrain/TerrainShader)**: not started. Its range: ed8f0 / edf70 / ee010 / ee250 / effc0 and
more are engine template copies (name them, do not transcribe); FLandscape's slots 2 / 3 (edea0 / ede40: texture
scale X / Y with a bool) and 4 / 5 (edf40 / edf10) and slot 1 (edf00) are FLandscape's (u121's class: write them in
terrain/FLandscape when it exists, or here); the canopy pool (ee100 FillPool, ee1c0 ctor, ee4d0 dtor body); the
render modes and their shaders (ee650, ee9c0, eee00 makes g_pLandscapeByNormals and registers the four vertex packers
with `RegisterPackingFunction(5, 1..4, ef750 / ef850 / ef100 / ef9d0)`: **engine change 8, ef100 reads the added
PackingParameters member**, so the lead needs that function described exactly); eeff0 / ee510 (manager teardown).

## u106 terrain/TerrainShader (+ terrain/FLandscape, terrain/LandscapeStreaming), 2026-11-13

**State**: 71 functions: 39 claimed (12 identical, 24 match, 2 inlined, 1 open), 32 engine / template code not
transcribed, 0 not written. Gates: `python tools/gate/tucheck.py src/terrain/TerrainShader.cpp` (30: 9 identical,
19 match, 2 inlined), `... FLandscape.cpp` (5: 3 identical, 2 match), `... LandscapeStreaming.cpp` (4: 3 match, 1 open).
Layout: `checks/layout/Terrain.cpp` gained the cells, the shader choice and PackingParameters (compiles).

Open / inlined, all explained:
- ee510 `StopLandscapeStreaming` (open): the original inlines Thread::ExitIfCurrent (calls Exit); ours calls it.
  ExitIfCurrent is out of line at its other callers, so it stays in Thread.cpp.
- ee9c0 `FadingShaderCell::BuildLayers` (inlined): ours calls the map's GetAt (f0040) where the original inlines it.
- eee00 `CreateTerrainShaders` (inlined): ours calls NiTPointerMap's constructor out of line.

**What the range is** (files: TerrainShader unless said):
- The render modes (terrain/LandscapeTypes.h): `LandscapeRenderMode` has one virtual, `CreateCell(landscape, width,
  height, x, y)`. Render mode 0 is `FixedFunctionRenderMode` (vtable 70fdd0, shared `g_pFixedFunctionRenderMode`
  4cad40, ee430 / ee460), mode 2 `ShaderRenderMode` (70fd44, `g_pShaderRenderMode` 4cad48, ee3c0 / ee3f0); with
  FadingEnabled LoadLandscape makes its own `FadingFixedFunctionRenderMode` (70fe90, edb50) / `FadingShaderRenderMode`
  (70fe58, edac0), which copy the Terrain's m_fadeStart / m_fadeEnd into the cell (u103's Unk names, now dropped).
- The cells: `FLandscapeCell` (LandscapeTypes.h, now polymorphic: base vtable 711fbc, ctor 118960, 0x54) with
  `FixedFunctionCell` (712790, 0x70) and `ShaderCell` (712860, ctor 11ccf0, 0x90) declared provisionally in
  terrain/FLandscapeCells.h; `FadingFixedFunctionCell` (70fd80: slot 14 `AddQuad` ee650) and `FadingShaderCell`
  (70fdd4: slot 9 `CreateGeometry` efcf0, slot 13 `BuildLayers` ee9c0, slot 14 `OnGeometryCreated` efcc0) in
  TerrainShader.h; edb20 / edbe0 are their deleting destructors. Fading = per corner / sample, the surface weights
  are kept above m_fadeStart and scaled linearly to 0 at m_fadeEnd (heightmap values); fixed-function: the lowest
  surface type is forced to weight 1 above the start. The shader cell's geometry has one vertex per sample; its blend
  layers carry four surface-type weights each (layer 0: types '0' and '1'), and the shader is `TTerrain_<n>B` with n
  = the texturing property's shader map count.
- The terrain shaders: `CreateTerrainShaders` (eee00, LoadLandscape's, fading shader mode only) makes
  `g_pLandscapeByVertices` (4cacb8), registers the packers, makes `TerrainShaderChoiceUC` into
  `g_pTerrainShaderChoice` (4cad50), loads TTerrain_2B..10B (_UC when the device lacks D3DDTCAPS_UBYTE4) from
  NSBShaderLib into `g_pTerrainShaders` (4cacbc), then `UpdateSandColorConstants` (ef080). `DeleteTerrainShaders`
  (eeff0, ~LandscapeManager's). `TerrainShaderChoice` (310344) / `TerrainShaderChoiceUC` (310328) derive from
  render/ShipShaders.h's `ShaderChoice` (slot 3 is ShaderChoice::DetachAll, d4870); f0130..f0230, efc50, efca0.
- The canopy pool: `UnkLandscapeCanopy` is now **`CanopyPool`** (renamed across the tree, claims and names);
  FillPool ee100, ctor ee1c0; its destructor is implicit (ee4d0 is NiTListBase::RemoveAll).
- terrain/FLandscape.cpp (new, u121's file): FLandscape slots 1..5 `SetScaleZ` edf00, `SetTextureScaleX / Y` edea0 /
  ede40 (bool argument into m_bUnkA4; return "no cells yet"), `SetTextureOffsetX / Y` edf40 / edf10.
- terrain/LandscapeStreaming.cpp (new, u123's file): `GetControlMode` ee2b0, `SetControlMode` ee310 (under
  m_mutex), `AddLandscape` ee360 (under g_landscapeMutex), `StopLandscapeStreaming` ee510.

**Real edges**: the dispatch range is right; the classes continue outside it: the cells' own functions are in
u124 / u125 (118960.., 11aef0.., 11ccf0..11dd80), FLandscape in u121, the controller in u123. units.tsv u106 stays
terrain/TerrainShader; edf00..edf40 went to terrain/FLandscape and ee2b0..ee510 to terrain/LandscapeStreaming.

### Engine change 8: the game's vertex packers (for the lead)

**The struct** (src/render/EngineExtras.h `PackingParameters`, offsets pinned in checks/layout/Terrain.cpp): the
image's `NiD3DShaderDeclaration::PackingParameters` is 0x2c bytes: 0x00 `m_eInput` (added: ShaderParameter, copied by
PackEntry 1c7e30 from `ShaderRegisterEntry::m_eInput`, entry+8), 0x04 m_ePackType, 0x08 m_uiDataType (RED_NITYPE_*),
0x0c m_usCount, 0x10 m_pusVertexMap, 0x14 m_pvInData, 0x18 m_uiInSize, 0x1c m_uiInStride, 0x20 m_uiOutSize, 0x24
m_uiOutStride, 0x28 m_pvOutData. The SDK's (and 1.2.2's) start at m_ePackType (0x28 bytes).

**The registration** (eee00): `RegisterPackingFunction(SPTYPE_UBYTE4 = 5, RED_NITYPE_FLOAT1..4 = 1..4, packer)`, i.e.
the game replaces the engine's float -> UBYTE4 packers: FLOAT1 ef750, FLOAT2 ef850, FLOAT3 ef100, FLOAT4 ef9d0.
EngineExtras.h's `RegisterPackingFunction` wraps the engine's (TODO(engine)).

**The packers**, each `unsigned int (PackingParameters&)` (cdecl), all returning m_usCount * m_uiOutSize (the sum of
m_uiOutSize per vertex), all reading m_usCount (+0xc, unsigned short loop), m_pvInData (+0x14, floats),
m_uiInStride (+0x1c, bytes, used as stride / 4 floats), m_uiOutSize (+0x20), m_uiOutStride (+0x24), m_pvOutData
(+0x28); none reads m_ePackType, m_uiDataType, m_pusVertexMap or m_uiInSize. Output: 4 bytes per vertex (UBYTE4) at
m_pvOutData + i * m_uiOutStride. "round" = modf, +1 when the fraction is > 0.5 (-1 when < -0.5), then __ftol2 to a
byte (core/MathUtil.h RoundHalfTowardZero).
- `PackFloat1ToUByte4` ef750: (round(f0 * 255), 0, 0, 0).
- `PackFloat2ToUByte4` ef850: (round(f0 * 255), round(f1 * 255), 0, 0).
- `PackFloat4ToUByte4` ef9d0: (round(f0 * 255), round(f1 * 255), round(f2 * 255), round(f3 * 255)).
- `PackFloat3ToUByte4` ef100, **the one that reads the added member** (+0x0):
  - `m_eInput == SHADERPARAM_NI_POSITION` (0): looks the landscape up in `g_pLandscapeByVertices` with m_pvInData as
    the key (the geometry data's vertex array: the map holds each fading shader cell's geometry, added by efcc0,
    removed by Terrain::OnCellUnloading ea8f0); not found: returns 0 and writes nothing. Found: (round(x / scaleY),
    round(-(y / scaleX)), round(z / scaleZ), 0) with the landscape's m_scaleX +0x84, m_scaleY +0x88, m_scaleZ +0x8c
    (x by the Y scale and y by the X scale, as the image has it): the vertex as heightmap sample coordinates, 0..255.
  - `m_eInput == SHADERPARAM_NI_NORMAL` (3): (round((n + 1) * 0.5 * 255) for x, y, z, 0).
  - anything else (binormal, tangent, extra data with 3 floats): (round(f * 255) for 3, 0).
  Without m_eInput a FLOAT3 -> UBYTE4 packer cannot tell positions from normals: that is what the member is for.

**What 1.2.2 has** (artifacts/extracted/gamebryo_1.2_source/CoreLibs/NiDX9Renderer/NiD3DShaderDeclaration.cpp, our
copy build/gamebryo/src/CoreLibs/NiDX9Renderer): `static Packer RegisterPackingFunction(ShaderParameterType eType,
unsigned int uiREDType, Packer pfnPack)` (asserts pfnPack and uiREDType < RED_NITYPE_COUNT; replaces
`ms_pkPackFunctions->GetAt(eType)->m_kPackFunctions[uiREDType]` with SetAtGrow, or SetDefaultPackingFunction for NULL;
returns the old one). It does not call InitializePackingFunctions first, but _SDMInit does, so the table exists by the
time the game registers. `PackingParameters` there is the SDK's 0x28-byte layout (no m_eInput; our ported copy has
m_eInput only in ShaderRegisterEntry). **So the port needs**: m_eInput as the first member of PackingParameters,
`kPackParams.m_eInput = pkEntry->m_eInput;` in PackEntry, and then EngineExtras.h's struct can become a typedef of the
engine's. Note: RegisterPackingFunction is also in the 1.1.2 eval SDK's header and NiDX9Renderer.lib (NOTES.md
2026-11-13 u106), contrary to engine_changes.md.

**Header changes outside my own**: terrain/LandscapeTypes.h (render mode classes and globals, FLandscapeCell made
polymorphic with GetSampleBlend / GetNode / GetHeightClamped and the fields the base ctor sets, FLandscape slots 2 / 3
named, StopLandscapeStreaming); terrain/FLandscapeCells.h (FixedFunctionCell, ShaderCell, UnkCellGeometryMaker,
SurfaceTypeChannels; includes LandscapeTypes.h); render/EngineExtras.h (PackingParameters, PackingFunction,
RegisterPackingFunction); render/Renderer.h (g_pUnkLandscapeObject40 / 48 removed: they are the render modes);
core/Thread.h (`Thread::RequestStop` inline); terrain/LandscapeConfig.cpp (calls renamed); terrain/Terrain.cpp
(GetVertices, CanopyPool); checks/names/u104.tsv and u105.tsv (CanopyPool, g_pLandscapeByVertices rows). buildcheck:
the terrain headers' includers compile; the failures it reports (audio/Sound.h's Sound2D, CityQueries,
SceneModel, ShipShaders' SetCameraNearFar, MapShots) are other lanes' work in flight. The modern build was not run.

**Engine / library code in the range** (identified, not transcribed): ed8f0 NiTMapBase::RemoveAt; ed9a0 / eda50
NiTArray<float>::SetSize / SetAt (Terrain's m_surfLines); edb40 NiExtraData::GetRTTI; ede10
NiTPointerList<NiAVObjectPtr>::DeleteItem; edf70 / ee010 its RemoveHead / AddHead; ee250 its destructor; ee4d0
NiTListBase<..., NiAVObjectPtr>::RemoveAll; ee5d0 / ee610 ~NiTPointerList<LandscapeFeature*> / <LandscapeFlatSpot*>
(the manager's lists); f0090 ~NiTPointerList<NiShader*>; effc0 / f0040 NiTMapBase SetAt / GetAt (byte keys); edc80 /
edd00 IsKeysEqual / KeyToHashIndex (byte keys), edca0 / edd10 SetValue (String*, NiTexturePtr); deleting destructors
edc00, edc20, edc40, edcc0, edd60, edd90, eddd0, ee230, ee290, eefd0, eff80, f00d0, f0110. edfd0 is game code,
`FLandscapeCell::GetNode` (inline; out-of-line copy for six callers). Names rows: checks/names/u106.tsv (and u103 /
u105's). **No scene-object class here**: FLandscape, Terrain and the cells are not NiAVObjects, so nothing overrides
or calls slot 19; the only shifted call is NiNode::AttachChild at +0x70 (change 1, through the SDK header). No
renderer member past 0x604 (f0230 reads the device through GetD3DDevice, renderer +0x60), no NiGeometryBufferData.

**Bugs** (NOTES.md 2026-11-13, terrain u106): fixed efcf0 frees the layers (array new) with scalar delete; fixed ee650
writes a sixth surface type's weight into the last type's slot. Left: ef100's X/Y scale swap; efcf0's NULL / base
class read of the _UC flag (unreachable in the fading path); unbounded blend layers (no shader past 10).
**Transcription fix**: the packer map is keyed by vertex arrays (NiGeometryData +0x20 is m_pkVertex), not normals:
u105's ea8f0 now calls GetVertices().

**Names I am unsure of**: rows in checks/provisional_names.tsv (render modes, cells and their virtuals, the shader
choice, SetTextureScaleX / Y, StopLandscapeStreaming, g_pLandscapeByVertices). m_bUnkA4 (FLandscape) is set by
SetTextureScale's bool; what it means is u121's to find.

**Next in the lane**: u121 terrain/FLandscape (FLandscape itself: ctor 111900, dtor, the remaining slots 6..10 are
named; InitLandscape fills the fields the cells copy). FLandscape.cpp exists now with slots 1..5; its header
terrain/FLandscape.h is still the provisional one. Then u122 (FLandscapeCells.h's provisional classes) and u123
(LandscapeStreaming.cpp exists with four functions).

## u121 terrain/FLandscape (+ render/ShadowProjector, render/FPropertyOverrideAccumulator), 2026-11-13

**State**: the 52 corpus functions: 43 claimed, 9 engine code (names rows, not transcribed); plus 5 of
FPropertyOverrideAccumulator in u129's range and SetName (113e20, u122's range), FLandscape's own. By file:
- `src/terrain/FLandscape.cpp` (gate `python tools/gate/tucheck.py src/terrain/FLandscape.cpp`): 40 claimed (u106's
  five slots included): 3 identical, 34 match, 1 inlined, 2 open.
- `src/render/ShadowProjector.cpp` (new): 6: 5 match, 1 open. `src/render/FPropertyOverrideAccumulator.cpp` (new, the
  lead's request; the class's ctor / deleting dtor are in u121, the rest 124f10..1251b0 in u129): 7: 5 identical,
  2 match. `src/core/BackgroundLoader.cpp`: `FBMPLoader::GetPalette` (113d20) match.

Open, none a behaviour difference:
- 1122b0 ReadMapInfo: the original calls NiPixelFormat's constructor out of line (113dc0); ours inlines it.
- 111c80 Shutdown: ours deletes the surface type table through its virtual destructor; the original inlines it
  (DeleteTypes 11ab30, then the two base destructors' RemoveAll).
- 110ed0 ShadowProjector::Init: only a name-resolution artifact (our call to NiTextureEffect::UpdateProjection is
  taken for ShadowProjector::UpdateProjection by its short name); same calls.

**The class** (0xac, vtable 311868, 11 slots: 0 dtor, 1..5 u106's, 6 / 7 AttachModels / DetachModels and 8 / 9
OnCellLoaded / OnCellUnloading empty in the base (97420, 113ce0), 10 OnContextLoaded 112780, which now returns int):
+4 m_spNode, +8 m_cells, +c m_renderModeId, +10 m_unk10, +14 m_name[0x40], +54 heights, +58 terrain map (direct
loading only), +5c normals, +60 blend map (a dword per sample: the terrain code), +64 LandscapeSurfaceTypeMap* (the
blend map's ".BHI"), +68 LandscapeShadowMap*, +6c..+80 width, height, cellsX/Y, cellWidth/Height, +84..+9c scales,
texture scales and offsets, +a0 m_bLoaded, +a1 **m_bDirect** (u103's "streamed" was backwards: set = maps read now,
cells attached by LoadCell, delete[] instead of DestroyBuffer), +a3 m_bShadowsEnabled, +a8 m_pRenderMode. Error codes
eLandscapeError (5, 9, 13, 14). The background loader gets files 0 height, 1 normal, 2 blend, 4 shadow (no 3).
`LandscapeShadowMap` (0x14: landscape, pixels, per-cell NiSourceTexturePtr grid, palette, resolution) is in my header.

**Header moves / changes outside my own**:
- FLandscape moved from terrain/LandscapeTypes.h to terrain/FLandscape.h; LandscapeTypes.h includes FLandscape.h at
  its end (its includers use the members). LandscapeTypes.h also: `LandscapeSurfaceTypeMap` (11a830 ctor, 11ab30
  DeleteTypes: u124's terrain cluster, the other terrain worker's), `GetUnk1RenderMode` / `GetUnk3RenderMode`
  (113ed0 / 113e60, u122), FLandscapeCell slots 1 / 2 / 6 named `Build` / `SetShadow` / `SetTexture` (with their
  signatures; the same rename in terrain/FLandscapeCells.h's FixedFunctionCell / ShaderCell, whose FUN_00513e20 /
  e60 / ed0 lines are gone), Load/SetLandscapeTexture return int (comment on LoadLandscapeTexture corrected).
- core/BackgroundLoader.h: `FBMPLoader::GetPalette`, a typed `CopyBuffer(T**)` template; the `GetFile` /
  `BackgroundFile` forwarder is gone. core/TextFile.h: `TextFile_ReadLine` / `TextFile_ReadLineWide` gone
  (`TextFile_ReadLineNarrow` stays for pedia/PediaIndex.cpp).
- terrain/Terrain.h / .cpp: `int OnContextLoaded`; Terrain.cpp reads the canopy maps' FBMPLoader m_pInfo and calls
  the TextFileStream members and `UpdateCellTextures`. LandscapeConfig.cpp: `Shutdown()` / `UpdateCellTextures()`.
- render/SceneModel.cpp (Clone: `m_spCamera->SetScene`, `m_spEffect`), render/FEntity.cpp (`DetachDynamicEffects`),
  both including render/ShadowProjector.h; checks/layout/SceneModel.cpp likewise. pirates.vcxproj: the two new files.
- docs/engine_changes.md: the RegisterPackingFunction correction at the top of section 8.
buildcheck of all these headers: clean except render/FrameRender.cpp (Water's reflected objects, g_cameraDepth) and
town/TownMenu.cpp (RandomBelow defined twice in core/MathUtil.h): other lanes' work in flight.

**Forwarders left**: terrain/FLandscape.h `FUN_00511eb0` / `FUN_00511e50` -> InitLandscapes / ShutdownLandscapes for
render/Renderer.cpp (render lane in progress). Note DestroyRenderer calls DestroyLandscapeCellGlobals and
FreeLandscapeObjects itself as well as through ShutdownLandscapes: the image does both.

**Engine / library code in the range** (names rows in checks/names/u121.tsv): 1116e0 / 1116f0 NiShadeProperty
GetRTTI / Type, 111700 / 111730 NiAccumulator deleting dtor / GetRTTI, 111770 / 1117c0 / 1117e0 list template
deleting dtors (the accumulator's lists), 113ce0 the shared `ret 4`, 113dc0 NiPixelFormat's ctor. **Engine layout**:
no scene-object class here overrides slot 19; FLandscape is not an NiAVObject. Shifted calls (change 1, through the
SDK headers): NiNode AttachChild +0x70, DetachChild +0x74, DetachChildAt +0x78, NiCamera::Click +0x70,
NiGeometry::RenderImmediate +0x70 (accumulator). **NiGeometryBufferData's added dword (change 7) is not written by
FLandscape**: it builds no geometry; the cells' Build (slot 1) does: look there. No renderer member past 0x604, no
packing parameters. NiAccumulator is 0x10 in the SDK too (the accumulator's lists at 0x10 / 0x20 agree).

**Bugs** (NOTES.md 2026-11-13, terrain u121): fixed LoadFileData's NULL dereference when the blend map fails;
fixed LandscapeShadowMap::CreateCellTexture's cell offset (resolution applied twice; shadows are off in the shipped
ini). Left: InterpolateHeight's one-sample overread at the exact far corner, the swapped message box text/caption.

**Names**: checks/names/u121.tsv; provisional rows added (Shutdown etc., m_bDirect, the shadow map, the surface type
map, the render mode getters, the cell slots). units.tsv notes for the lead: 110e60..111810 -> render/ShadowProjector;
111740 / 111760 and 124f10..1251b0 -> render/FPropertyOverrideAccumulator; 113d20 -> core/BackgroundLoader; 113e20 ->
terrain/FLandscape.

**Lane files free**: terrain/FLandscape.cpp, Terrain.cpp, TerrainShader.cpp, LandscapeConfig.cpp are free once this
lands (LandscapeStreaming.cpp is the other terrain worker's); the core lane's IniFile_* members conversion
(LandscapeConfig.cpp, 59 uses) can go ahead.

**Next**: the other terrain worker (u122..u126): write 11a830 / 11ab30 (LandscapeSurfaceTypeMap), the render modes
1 / 3 (113e60 / 113ed0 and their cell classes), and the cells' Build / SetShadow / SetTexture (where change 7's
start index may be set).
