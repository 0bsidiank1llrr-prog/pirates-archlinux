# Lane: landscape (handoff)

Firaxis's landscape engine layer under the game's terrain (the terrain lane, checks/lanes/terrain.md): the stream
controller and its thread, the landscape cells and the render modes' cell classes, the blend table. Opened
2026-11-13 next to the terrain lane, whose worker is on u106 (terrain/TerrainShader) and u121 (terrain/FLandscape).

## u123 terrain/LandscapeStreaming (FLandscapeStreamController), 2026-11-13

**State** (`python tools/gate/tucheck.py src/terrain/LandscapeStreaming.cpp`): 21 claimed: 0 identical, 12 match,
4 inlined (115680, 1163c0, 1179b0, 117050: ours calls template members the original inlines), 5 open, 0 not
written. 21 engine template functions given names rows (checks/names/u123.tsv), 1 of
them (1177d0, CellLoadContext's constructor) game code inline in the original's header sense. The file also holds
the terrain worker's GetControlMode / SetControlMode / AddLandscape / StopLandscapeStreaming (u106's range; their
claims are the first rows of checks/claims/LandscapeStreaming.tsv; GetControlMode is now `__declspec(noinline)`:
the original calls it out of line from Recalculate). `g_landscapeMutex` (327058) is defined here.

Open, all explained, no behaviour difference known:
- 115cb0 Update, 116c70 Run, 116e10 RefreshLandscape, 117b80 LoadNextCells (and u106's ee510): the
  original inlines Thread::Wait (WaitForMultipleObjects on the stop event and the mutex) and ExitIfCurrent at some
  lock / try-lock sites; ours calls Thread::Wait / ExitIfCurrent (core/Thread.cpp).
- 117710 GetCellContext: register convention noise only (`-0x170`: the original forms the map's address with `add`).

**Real edges**: 115640..1180f0 as dispatched, plus u124's 118940 (the deleting destructor) and its eleven member
templates 118710..118900. units.tsv u123 stays terrain/LandscapeStreaming.

**Header changes outside my own**: terrain/LandscapeTypes.h: the controller rewritten (every member, the thread's
functions, `RefreshLandscape` returns bool, `RefreshAllLandscapes` 117010, `UnloadAllCells` 117050, LSC_MODE_POSITION);
FLandscape: `m_bUnk14` / `m_unk15` -> `char m_name[0x40]` (the controller prints it), `m_cellWidth` / `m_cellHeight`
unsigned (divided unsigned, compared unsigned in 112a90), and declarations of u121's AllocateTerrainCells 112590,
UnloadMaps 112870, LoadCell 112a90, UnloadCell 1129a0, AttachCell 112d70 (names rows in u123.tsv; their FUN_ lines
left FLandscape.h). game/CityEconomy.cpp: FUN_00517050 / FUN_00517010 -> `UnloadAllCells()` /
`RefreshAllLandscapes()`. checks/layout/Terrain.cpp: every controller member, StreamedCell, CellLoadContext,
FLandscape::m_name. buildcheck terrain/LandscapeTypes.h: the failures are other lanes' (ui/FxWidgets.h,
sailing/LandingParty.cpp, CityEconomy's FUN_00496370).

**Forwarders left**: the controller's `m_bUnkCD` is a union alias of `m_bFullPassPending` (TODO(handoff)) for
terrain/LandscapeConfig.cpp (in progress), which also has a `__forceinline` copy of RefreshAllLandscapes
(`RefreshStreamedLandscapes`): it should call the member (117010 is the out-of-line copy) and use the new name.

**Engine**: no scene-object class here; no slot-19 override, no +0x4c call, no NiGeometryBufferData. Reads
NiAVObject::GetWorldTranslate of the landscape's and the cells' nodes.

**Bugs** (NOTES.md, 2026-11-13 landscape lane): fixed NewStreamedCell's pool that never reuses (grows by one entry per
streamed cell, every free entry lost), Recalculate's leaked entries, Update's slow-update report (missing argument,
wrong interval). Left, harmless: the double ReleaseMutex in Update; the destructor keeps g_landscapeMutex and the
singleton pointer dangles (only at exit); RECALC_RADIUS compared with a squared distance (tuning).

**Names I am unsure of**: Recalculate, RequestCells, QueueCell, LoadNextContext, LoadNextCells, StreamedCell,
CellLoadContext, m_requireMutex / m_bRequiring, m_bFullPassPending, LoadCell / UnloadMaps / UnloadCell
(checks/provisional_names.tsv).

## Unit 2 (u124's terrain cluster + u125) -> terrain/FLandscapeCells, 2026-11-13: started, 1 of ~60 written

**State** (`python tools/gate/tucheck.py src/terrain/FLandscapeCells.cpp`): 1 claimed, inlined: 118d30
`DestroyLandscapeCellGlobals` (was ShutdownUnkStringMap; its declaration moved from core/BackgroundLoader.h to
terrain/FLandscapeCells.h, render/Renderer.cpp updated and includes it). The original inlines the map's GetNext.
Globals defined there: `g_pCellGeometryByType` (4cad3c), `g_spCellAlphaProperty` (4ea524); names rows in
checks/names/u125.tsv. The file is in pirates.vcxproj. **Not written: everything else of the unit**; the file
carries one `TODO(u124/u125)` marker. What I read, for whoever continues (it is all u125's / u124's, no u106 code):

- **FLandscapeCell** (base, vtable 311fbc, 0x54 bytes; its declaration is in terrain/LandscapeTypes.h and must be
  rewritten with the slots below; the derived declarations in FLandscapeCells.h use `UnkVirtualN()` placeholders
  with the wrong signatures: fix base and derived together or the vtables shift). Constructor 118960 (this ESI,
  landscape EAX, width ECX, height EDX, x / y pushed): copies +0xc / +0x10 / m_width / m_height / scales / cell
  sizes from the landscape, `m_spNode = new NiSortAdjustNode` with +0xec = 1 (sorting off), +0x50 = x * y (sic:
  m_x * m_y, not width * height; read the use before calling it a bug). Deleting destructor 1253c0 (u129's range):
  `m_spNode = NULL`. Slots: 0 dtor; 1 `int SetMaps(heights +0x40, typeMap +0x44 (one byte per sample), unk +0x4c,
  blendMap +0x48 only when no typeMap, unused 5th)` 118d00 (RET 0x14); 2 pure (FixedFunctionCell 11b0d0: one
  arg, sets / removes the shadow texture from landscape 113730 as the texturing property's map 1; ShaderCell:
  empty 113ce0); 3 GetSampleBlend 118a40; 4 `unsigned int GetSampleTypes(x, y, char* types, blendMap)` 118b90;
  5 `int` 118c20 (sums over NiGeometry children: GetProperty(TEXTURING)->+0x44->+0x10: not identified); 6 empty
  (1af870, `ret 8`); 7, 8 pure. Non-virtual 118c90 `unsigned char GetSampleType(x EDX, y)` (clamped; typeMap byte
  or GetSampleTypes' first).
- **Bug candidate, 118a40**: the weight loop reads types[count] after the fifth weight (one byte past a 5-byte type
  set; asm 118ae8, the bound test comes after). 11a8d0 is the blend weight: nibble (12 + 4 * i) of the sample's
  dword / 15.
- **The surface type table** 11a830 (this EBX, path pushed; FLandscape 111a00 makes it from "%s.BHI" into
  m_pSurfaceTypes): it *is* a NiTPointerMap<unsigned int, LandscapeSurfaceTypes*> (vtables 312730 / 31274c are the
  template's own: 11abb0 / 11abf0 are their deleting destructors), constructed inline, then a temporary map made by
  11a7e0 (constructor + RemoveAll) is emptied by 11ab30 (delete[] each value, RemoveAll) and destroyed, then 11a960
  loads the file (count, then key dword + 5 type bytes per entry; 9 / 13 error codes). Not a class with a vtable of
  its own: probably free functions over the map. 11ab30 is also called by FLandscape's 111c80.
- **FixedFunctionCell** (vtable 312790; FadingFixedFunctionCell 30fd80 differs only in slot 14 = u106's ee650):
  slots 0 edbe0 (u106's ??_G, body ~ 11aef0), 1 11af70 (SetMaps then slot 9, then on failure frees the layer array
  +0x54 of 0x3c-byte layer objects, vtable 312784 over 31169c), 2 11b0d0, 7 11bd20 / 8 11be10 (add / remove the
  cell's geometry in g_pCellGeometryByType by type), 9 11b2b0 (builds: vertex / texcoord / normal arrays, slots
  10..13, then each layer's maker -> AttachChild), 10 11b780 (positions), 11 11b880 (texcoords, a second set when
  the landscape's texture scale is not ~1), 12 11bc60, 13 11fba0 (u126's range), 14 11ba60 AddQuad, 15 11bcc0
  AddTypeQuad, 16 11b4b0 (collects the sorted surface types of the cell + 2-sample border, makes a 0x3c layer per
  type into +0x54).
- **ShaderCell** (vtable 312860; FadingShaderCell 30fdd4 overrides 9, 13, 14 = u106's): 0 edb20, 1 11ce10,
  2 / 14 empty, 6 11d6c0, 7 11d720, 8 11da20, 9 11cf40 CreateGeometry, 10..13 11d190 / 11d290 / 11d350 / 11d410.
  Constructor 11ccf0, destructor 11cd90.
- 11c250..11cb70: a small game class (vtable 312848: vtable + NiPointer, base dtor 155340; 11c390 / 11c3d0 /
  11c3f0) and 11c490 (1.7 KB, six stack args: makes the shared NiAlphaProperty 4ea524, flags 0xec | 0x2000); not read.
- Engine code in u125 per the core lane: 11bfc0, 11c040 / 11c200 / 11c1e0, 11bf30 / 11bf80 / 11c000, 11c1b0 /
  11dcd0, 11dc70 / 11dd00, 11dcb0 / 11dd40 / 11dd60 (rows to give once the element types are fixed).

## Not started: u122 terrain/FLandscapeCells (31 functions), u126's 11f090..11ffcf (13, the blend-texture cell
class, vtable 312970, derived from 312790)

checks/units.tsv notes where they go (terrain/FLandscapeCells; the scene functors of u122 belong with
render/SceneGraph or wherever WaterSparkle's users are, not terrain). `core/Profiler.h` is available for the
FLandscape profiler records ("FLandscape::CreateCell" etc., u121).

## Unit 2 (u124's terrain cluster + u125) -> terrain/FLandscapeCells, 2026-11-13: piece 1 done, pieces 2 / 3 / u129 not

Supersedes the "started" section above. **State** (`python tools/gate/tucheck.py src/terrain/FLandscapeCells.cpp`):
43 claimed: 5 identical, 28 match, 9 inlined, 1 open (11a960 Load: inlining only; the original inlines AssetStream::Read and calls Seek / GetLength through the vtable). Every u125 game function and u124's 118960..118d30 /
11a7e0..11ab30 is written, plus 1253c0 (~FLandscapeCell, u129's range) and 11fba0 (FixedFunctionCell::FillNormals,
u126's range). Inlined only: the original inlines ~QuadMeshBuilder, AssetStream::Read/Seek, map GetAt, the
SetShaderMapTexture helpers (11d660 / 11dbd0), GetSurfaceBlendWeight (11a8d0): ours calls or inlines differently.
11a8d0, 11d660, 11dbd0 have names rows but no claim (static helpers inlined in our compile).

**The classes** (terrain/LandscapeTypes.h: FLandscapeCell, CellLayerGeometry, LandscapeSurfaceTypeMap;
terrain/FLandscapeCells.h: the rest):
- FLandscapeCell: 9 slots, 0 dtor, 1 Build (stores heights, terrain map, normals, blend map only without a terrain
  map), 2 SetShadow (pure), 3 GetSampleBlend, 4 GetSampleTypes, 5 GetShaderMapCount, 6 SetTexture (empty), 7 / 8
  AddToBatches / RemoveFromBatches (pure; only with FLandscape::m_bUnkA2, which the game never sets). Fields +0x44
  m_terrainMap, +0x4c m_normals, +0x50 m_originProduct (m_x * m_y, unread); m_spNode is NiNodePtr now; m_cellWidth /
  Height unsigned. `FillHeightVertices` is the shared body of both FillVertices (11b780 / 11d190 are the same code).
- FixedFunctionCell (312790): +0x54 `NiTArray<CellLayerBuilder*> m_layers` (one QuadMeshBuilder-derived
  CellLayerBuilder, vtable 312784, per surface type of the cell + 2-sample border, sorted), slots 9 CreateGeometry,
  10 FillVertices, 11 FillTexCoords, 12 AddQuads, 13 FillNormals, 14 AddQuad, 15 AddTypeQuad, 16 CreateLayers. The
  layer type is the cell's m_renderModeId (0 list, 1 strips). The layers are deleted at the end of Build.
- ShaderCell (312860): the builder is ShaderCellBuilder (31289c, 0x48), made per Build; CellRendererData (312848)
  carries the NiRendererExtraData weight streams (one per layer, FLOAT1..4 by the layer's highest channel).
- QuadMeshBuilder::Create's last parameter is `NiTexturingPropertyPtr* textures` (render/FShadowManager.h; the
  FShadowManager worker's definition already follows it). FadingShaderCell::CreateGeometry takes it too
  (terrain/TerrainShader.h/.cpp updated); UnkCellGeometryMaker is gone.

**Header changes outside my own**: terrain/LandscapeTypes.h (FLandscapeCell rewritten as above, LandscapeSurfaceTypeMap
default constructor + Load), render/FShadowManager.h (Create's parameter, NiTexturingProperty.h include),
terrain/TerrainShader.h/.cpp (CreateGeometry parameter, Make -> Create), checks/layout/Terrain.cpp (cells, builders,
m_unk50 -> m_originProduct). checks/units.tsv: u125 -> terrain/FLandscapeCells, notes. buildcheck of the three headers:
the only failures are render/FrameRender.cpp (Water::AddReflectedObject with NiNodePtr globals) and
render/InterfaceTexture.cpp / TimedEffects.cpp (DrawScene undeclared): other lanes' work in flight, not from these
headers.

**Bugs**: NOTES.md 2026-11-13 landscape lane unit 2 (118a40 / 118b90 OOB read; 11be10 wrong index; 11d720 / 11da20
endless loops; 11cf40 scalar delete; 118c90 coordinates; 11ba60 sixth type).

**Engine**: no scene-object class, no slot-19 override, no write to NiGeometryBufferData +0x30 in the cells' Build
(geometry comes from QuadMeshBuilder::Create's NiTriShape / NiTriStrips; only colours are touched). Engine templates
of u125 named in checks/names/u125.tsv (11bf30, 11bf80, 11c000, 11c040, 11c1b0, 11c1e0, 11c200, 11c3d0, 11dc70,
11dcb0, 11dcd0, 11dd00, 11dd40, 11dd60, 11abb0, 11abf0; 11bfc0 / 124e90 / e6420 / f5670 / 181300 decorations).

**Names unsure**: rows in checks/provisional_names.tsv. Left with a placeholder name (not mine): FLandscapeCell::m_unk10
(copy of FLandscape::m_unk10; ShaderCell::Build switches on it, 0 and 1 make the same builder). TerrainShaderChoice(16)
in ShaderCell::CreateGeometry is the literal the image has (u106's fading path passes 12; the field is m_unk8).

**Not written** (next worker, in this order):
1. u126 11f090..11ffcf, the blend-texture cell (vtable 312970, 0x88 bytes, derives from FLandscapeCell directly:
   its destructor 11f160 falls back to 711fbc; its vtable reuses FixedFunctionCell's folded bodies for slots 2..8,
   10, 13). Read so far: ctor 11f090 (this EDI, landscape EAX, width ECX, height pushed..; +0x54 NiTArray vtable
   712964, +0x70 NiTArray of 0x10-byte layer records vtable 712968, loads ./art/Terrain/Blends/TerrainAlpha01..15.tga
   once into a raw NiSourceTexture* table at 4ca4fc, m_bStatic set); 11f2f0 Build (stores maps, slot 9 with
   textures, normals, blend map); 11f580 DominantType(quadrant EAX, this ESI) (bug above: memset 256 bytes of a
   uint[256]); 11f6e0 CreateLayers (per quadrant 0..3 the dominant type, records {type, quadrant mask, 0, builder
   (vtable 7129b4, 0x38, QuadMeshBuilder of type m_unk10 + type byte at +0x34)}, sorted by type, the first's mask
   forced to 0xf); 11fc70 AddQuad (all weights 1, parity), 11fcf0 AddQuads (no blend map), 11fd40 AddTypeQuad (adds
   the quad to every record's builder). Not read: 11f160 dtor body, 11f330 CreateGeometry (shader TTerrain_BlendTex
   via NiShaderFactory::AttachShader, shader map 1 = TerrainAlpha by record mask), 11f880 FillTexCoords (three sets,
   the third rotated by a Z rotation about (0.5, 0.5)), 11fd80 the builder's Create. 11ff70 / 11ffa0 are NiTArray
   deleting destructors.
2. u122 (31 functions, corpus build/prep/u122): the render modes 1 and 3 (113e60 / 113ed0, now GetUnk1RenderMode /
   GetUnk3RenderMode: rename for what they draw; 113e90 makes the blend-texture cell, 0x88), IntersectSegments2D,
   DistanceToSegment2D, the scene functors (to render/SceneGraph). FxText's 114090 / 114260 / 114430 are the ui lane's.
3. u129 1252c0..126ff0 (16 functions, FTerrainTriShape, FUN_005254f0): given to this lane by the lead; not started.

## Unit 3 (u126's blend-texture cell, u122, u129 started), 2026-11-13

**State.** terrain/FLandscapeCells.cpp blend cell: 14 claimed (113e60 / 113e90 + 11f090..11fd80): 5 identical
(GetBlendTextureRenderMode, ~ deleting dtor, Build, AddQuad, BlendLayerBuilder::Create), 5 match, 2 inlined, 2 open
(11f090 ctor and 11f6e0 CreateLayers: `-struct2_resize +SetSize`, the out-of-line NiTArray::SetSize, inlining only).
The five vtable bodies shared with FixedFunctionCell are now FLandscapeCell::SetLayerShadows / AddLayerToBatches /
RemoveLayersFromBatches / FillNormalsFromMap (+ FillHeightVertices); their claims moved to those symbols.
u122: core/MathUtil.cpp (new: IntersectSegments2D inlined, DistanceToSegment2D open: inlining only), render/SceneGraph
(TraverseScene inlined, MoveUpFunctor::Visit inlined, ParticleSystemFunctor::Visit open: inlining only), ui/FxText.cpp
(new: ctor, dtor, SetText match; SetColor open: String header inline). Engine templates of u122 have rows in
checks/names/u122.tsv.

**Not written** (next worker, in this order):
1. u129 1252c0..126ff0 (16 functions): render mode 1's cell (vtable 312d20, 0x64, base FLandscapeCell; ctor 1252c0,
   Build 125410, CreateGeometry 125590 (1.6 KB; shader "%s%dB%s%d" from the free()d strings 4cad34 / 4cad38, which
   nothing in the corpora writes), slots 10 125bf0, 12 125ce0, 13 125f50 (1.6 KB), 14 1265a0, 7 / 8 126940 / 126c40;
   slot 11 is ShaderCell::FillNormals 11d290), FUN_005254f0 (the static index tables at 4ca4f4 / 4cad34 / 4cad38,
   DestroyLandscapeCellGlobals calls it), FTerrainTriShape 126e60 / 126f70 / 126ff0 (read: see NOTES 2026-11-13 the
   blend-texture cell; it is what sets NiGeometryBufferData +0x30), 126e00 / 126e30 NiTArray deleting dtors. Then
   name LRM_Unk1 / GetUnk1RenderMode (113ed0, 4cad44 = Renderer's g_pUnkLandscapeObject44) and write 113f00.
   FLandscape +0xa6 (m_bUnkA6) is read only by 1261b3 (125f50, an index order switch): name it there.
2. FxText 114220 / 114240 (slots 43 / 44: forward OnMouse / SetMouseOver to the parent when the parent's +0x110 is
   the text), 1142c0, 114310, 114520 (slot 52), 114780 (slot 51), 1147a0 (slot 3), 114960 (slot 6), 114a80 (slot 11):
   ui/FxText.h still has Unk51 / Unk52.
3. Placeholders left under src/terrain: m_bUnkA6; LandscapeConfig.h's m_unk10 / m_unk14 / m_unk60 / m_bUnk7F
   (LandscapeManager); `FUN_005254f0`. Named: FLandscape m_meshType / m_bBatchCells / m_bUnscaledTexCoords /
   m_bCloneCellTextures (+ the cell's m_meshType), TerrainShaderChoice::m_unused8, LRM_BlendTexture.

**Outside my files**: render/SceneGraph.h/.cpp (functors), render/EngineExtras.h (NiParticleSystemAccess),
render/WaterSparkle.cpp and render/Wake.cpp (includes), render/Renderer.cpp/.h (FreeLandscapeObjects now frees the
real render-mode globals 4cad40 / 48 / 64 instead of duplicates; Profiler::Get / Destroy; g_spSelectionCursor),
render/FEntity.h/.cpp (UnkEntitySingleton gone; s_spSelectionCursor is g_spSelectionCursor), game/GameGlobals.cpp
(duplicate g_spUnkEntityModel removed), core/String.h (IsPrintChar), core/MathUtil.h, ui/FxText.h, terrain/Terrain.cpp
(g_spWaterRoot), checks/layout/Terrain.cpp (blend cell, renamed fields, stale m_bUnkCD). buildcheck of every changed
header: clean. No forwarders added.

**Engine**: FTerrainTriShape does not override slot 19; its RenderImmediate (126f70) writes NiGeometryBufferData +0x30
(the level's base index). The blend cell's AttachChild is at +0x70 through the SDK header. **Bugs**: NOTES.md
2026-11-13 "the blend-texture cell and u122" (GetDominantType counts, alpha texture references, leaked layers,
DistanceToSegment2D; IntersectSegments2D's collinear branch left alone).

## Unit 4 (u129's terrain cells, mode 1, FxText's rest, terrain quality pass), 2026-11-13

**State.** terrain/FLandscapeCells.cpp, render mode 1 and FTerrainTriShape: 15 claimed: 4 identical (113ed0
GetVertexChannelRenderMode, 1254f0 DestroyVertexChannelCellGlobals, 126f70 FTerrainTriShape::RenderImmediate,
126ff0 GetRTTI), 8 match, 1 inlined (126940 AddToBatches: the map's GetAt out of line), 2 open (125ce0 FillTexCoords,
125f50 FillIndices: `-struct2_resize +SetSize`, the out-of-line NiTArray::SetSize, as the blend cell's). Nothing
of u129's terrain range is unwritten; 126e00 / 126e30 are NiTArray deleting destructors (names rows). Slot 11 of
vtable 312d20 is ShaderCell::FillNormals' body (11d290); VertexChannelCell::FillNormals calls FillNormalsFromMap
(same result) and has no claim. ui/FxText.cpp: the nine members written: 8 match / inlined+, GetTextWidth open only on
the String block's global names (as the ctor / dtor / SetColor, which another worker's String change opened).

**Names**: render mode 1 is LRM_VertexChannels / VertexChannelRenderMode / GetVertexChannelRenderMode /
g_pVertexChannelRenderMode (defined in FLandscapeCells.cpp now; render/Renderer.cpp's g_pUnusedRenderMode removed,
FreeLandscapeObjects frees the new name); FLandscape::m_bDiagonalsByHeight (+0xa6). Terrain directory placeholders:
48 before (grep `\w*[Uu]nk[0-9A-Z_]\w*|FUN_\w+`), 0 after: LandscapeManager m_unused10 / m_unused10Default /
m_unused18 / m_unused1C / m_unused60 / m_bUnused79 (all written, never read anywhere in the image), m_bDrawTrees
(+0x7f); Terrain m_animatedModel / m_spAnimatedModel (never set), m_unkD6 dropped (padding); CanopySample shadow /
unused (VSCanopy.vsh: z is the shadowing value, w unread). Constants: LF_COUNT, LANDSCAPE_SAMPLE_TYPES,
CELL_BATCH_GROW_BY, VCC_*; address comments removed from the terrain headers.

**Outside my files**: render/EngineExtras.h (SetGeometryStartIndex, NiGeometryBufferDataAccess),
render/Renderer.h/.cpp (mode 1 global moved), ui/FxText.h, battle/ShipBattleCore.cpp, land/LandBattleScene.cpp,
sailing/SailingRender.cpp, sailing/LandingParty.cpp, game/CityEconomy.cpp (the LandscapeManager renames),
checks/layout/Terrain.cpp. buildcheck terrain/LandscapeTypes.h, LandscapeConfig.h, Terrain.h, render/EngineExtras.h,
render/Renderer.h, ui/FxText.h: clean. Modern scan Win32 / x64 of the changed .cpp: clean.

**Engine**: FTerrainTriShape overrides slot 1 (GetRTTI) and slot 28 (RenderImmediate, through the SDK's NiTriShape
declaration); no slot-19 override. It is the only writer of NiGeometryBufferData +0x30 and never runs (NOTES).

**Bugs**: NOTES.md 2026-11-13 "landscape lane unit 4". **Left for others**: FLandscape's four profiled functions went
match -> open after core/Profiler.h changed (`+?$S1..4`: the ProfileRecord statics now have guarded construction),
not from this unit. LandscapeConfig.cpp's file-static RefreshStreamedLandscapes duplicates
FLandscapeStreamController::RefreshAllLandscapes (the original inlines it at three sites); left as is.
QMB_ListOversized (render/FShadowManager.h) is the mesh type that makes FTerrainTriShape's levels in these cells; a
better name for the enumerator would follow from that.
