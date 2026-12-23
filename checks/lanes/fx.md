# Lane: fx (handoff)

Firaxis's own engine-level classes (the `F*` family) between the game and Gamebryo: FEntity, FAnimation, FTrail,
the animation tag handler. Engine is a modified Gamebryo 1.1.2 (docs/engine_changes.md).

## u126 render/FEntity, 2026-11-13 (wave 3)

State: 31 functions written: 8 identical, 16 match, 4 inlined, 3 open (27 in render/FEntity.cpp, 4 in the new
core/Profiler.cpp). 13 engine template instantiations given names rows, not transcribed. 15 functions in the range
not written (terrain, see edges).

Open (all read through; same calls and stores):
- 1203b0 `~FEntity`: the original calls the light list's destructor out of line (120e90), ours inlines it (the
  template's body is in the SDK header) and calls NiTListBase::RemoveAll. Same behaviour.
- 11e7d0 `FMesh::Acquire`: the same, for NiTStringMap's constructor (11ef70).
- 11e870 `FMesh::ComputeBounds`: a gate quirk: both call through NiProcessorSpecificCode::ms_pPointsTransform
  (317a3c); the original's call is keyed `TransformPointsBasic`, ours as the global. 390/390 instructions, 0.997.
- `FMesh::Release` (11e5e0) is `inlined` only because ours calls NiTMapBase::GetNext out of line.

Classes (sizes checked in checks/layout/FEntity.cpp):
- `FEntity` (0x80; the image's name, from "FEntity::Update"): `NiRefObject` + a second base `UnkEntityBase` at +8
  (0x20 bytes, vtable 3129fc: destructor and two abstract one-argument functions, FEntity's return 0; seven ints, one
  of them 16, read by nobody so far). Vtable 312a2c: 0 dtor, 1 `Init(FMesh*, bool showSelection)`, 2
  `Load(path, showSelection, animated)`, 3 `Update(float)`, 4 `SetPosition(x, y, z)`, 5 `SetScale(float, int unused)`,
  6 `SetUnk30(bool)`. Members: time, dirty / animated flags, a NiColorA (BLACK), the root clone (+0x44), the mesh,
  an NiAlphaProperty for fading (`SetAlpha`), the selection brackets, the lights and materials of the clone, the saved
  material colours. Not a scene object: no slot-19 override.
- `FMesh` (0x48, our name; NiRefObject, vtable 31291c with only the destructor): one loaded .nif shared by path
  (`FMesh::Acquire` / `Release` / `ReleaseAll`, a NiTStringMap<MeshEntry*> at 4cad60), its world bounding box, its
  tri-shapes' geometry registered with the meshes' NiGeometryGroup (4cad5c), the animation length when animated.
- `SelectionCursor` (8 bytes, our name): eight clones of Art\Models\SelectionCursor.NIF at the corners of the mesh's
  box, 3 units out.
- `Profiler` (0x70) / `ProfileRecord` (0x130), core/Profiler: the section timer every F* class and the widgets use
  (function-local static record named after the function; `Profiler::Get()->Begin(&s_profile)` ... `End`). The
  callers in u113, u114, u115, u118, u121 can now use it (core/Profiler.h).

Edges: the dispatch range 11dd80..120ecf holds three things. 11dd80..11f06f and 1202b0..120ecf are this file.
11ffd0..1201af is the profiler (core/Profiler, new file). 11f090..11ffcf (13 functions: constructor 11f090,
destructor 11f140/11f160, 11f2f0..11fd80 virtuals of vtable 312970, 11ff70/11ffa0 NiTArray destructors) is a terrain
cell class with the blend textures ("./art/Terrain/Blends/TerrainAlpha%02d.tga", "TTerrain_BlendTex"), derived from
the class of vtable 312790; not written (the terrain lane's directory), its prototypes moved to
terrain/FLandscapeCells.h. 120ed0 (UnkEntityBase's deleting destructor) is the first function of u127's range; it
has a names row here and no claim (the compiler makes ours). checks/units.tsv has a note.

Header changes outside my own (render/FEntity.h, core/Profiler.h):
- terrain/FLandscape.h: `FUN_00511810` -> `void FUN_00511810(NiAVObject* object)` (object in EDI; detaches the node's
  dynamic-effect children), called by SelectionCursor.
- terrain/FLandscapeCells.h: the terrain cell prototypes above.
- terrain/LandscapeTypes.h: `FLandscapeStreamController : public BackgroundLoader` -> `FFileBackgroundLoader` (the
  class was renamed in core/BackgroundLoader.h and this was the last use; every includer failed).
- ui/FxInputWidgets.h: the `FUN_00520ed0` prototype replaced by a comment (UnkEntityBase's destructor).
- buildcheck render/FEntity.h, terrain/FLandscape.h, terrain/FLandscapeCells.h: the failures are other workers'
  (ShipSpawn / MapScreen / WinMain fonts and HUD text, LandscapeConfig's render-mode classes), none from these edits.

Engine / library code in the range (names rows in checks/names/u126.tsv): 11eec0, 11f060, 120cf0 (NiTArray deleting
destructors), 11eef0 / 11ef70 / 11efc0 / 11f000 / 11f040 (NiTStringMap<MeshEntry*>), 120d20 / 120e70 / 120e90
(NiTPointerList<NiLight*>); called: NiTMapBase GetAt / SetAt / RemoveAt (11bfc0, 124e90, ed8f0), NiTArray SetSize /
AddFirstEmpty (f5670, fd880), std::vector reserve / push_back (12a720, 12c640). Engine data: NiColorA::BLACK
31778c, NiGeometryGroupManager::ms_pkManager 327b28 (u050's g_pUnkFontSource: see NOTES), ms_pPointsTransform
317a3c, NiParticles / NiTriShape RTTI.

Bugs fixed under PIRATES_BUGFIX (NOTES.md, 2026-11-13 fx lane): FEntity's saved materials freed with scalar delete
(Init, destructor); Profiler::Destroy leaves the deleted instance in ms_pInstance. Left alone (NOTES): Init does not
empty the light list (stale light pointers after a re-Init; nobody read reads the list yet); the destructor needs a
root.

Calls to the nine engine functions 1.2.2 lacks: none in this unit.

Names unsure (checks/provisional_names.tsv): FMesh, MeshEntry, SelectionCursor, UnkEntityBase, the FEntity
unknowns, the profiler's members.

## u115 render/FAnimation, 2026-11-13 (wave 3)

State: 26 functions written: 0 identical, 21 match, 2 inlined, 3 open. The other 23 functions of the range are
engine template instantiations, given names rows (checks/names/u115.tsv). The range is exactly the class.

Open (read through; same behaviour):
- 104990 constructor: the original calls the two NiTStringMap constructors (106730, 106800) out of line; ours
  inlines them (template bodies in the SDK header).
- 104b10 destructor: the original inlines FAnimTagHandler::Invalidate (u129's 124d90) into its loop over the active
  list and calls the two NiTPointerList destructors (106bb0, 106bf0) out of line; ours the other way round. Invalidate
  is out of line at Stop and Update, so it stays out of line here.
- 104c40 ReleaseCaches: the original calls the sequence cache's GetFirstPos out of line (1065b0) and inlines the .kfm
  cache's GetNext; ours the reverse.
- Inlined: 104e80 ClearSequences (ours calls NiTListBase::RemoveAll, 106520, where the original inlines it), 106af0
  GetSequenceTime (the original reads the reference controller's last time inline; the SDK's
  NiControllerSequence::GetLastTime is out of line).

Classes (checks/layout/FAnimation.cpp):
- `FAnimation` (0x8c; the image's name, "FAnimation::Update"), no vtable. A model's .kfm player: an
  NiControllerManager on the model root, the .kfm's sequences by event code (NiTPointerMap, +0x5c), four lists (queue
  +0x14, pending +0x24, active +0x34, morphs +0x44), the last finished sequence, the shared NiKFMTool, the paths.
  Two static caches shared by every FAnimation: .kf sequences by path (4cad14) and NiKFMTools by path (4cad18).
  Entry points the rest of the game uses: `Load`, `SetTarget`, `Update(time, absolute)`, `Play` (was FUN_00506040),
  `Queue` (FUN_00505fc0), `Stop`, `StopAll`, `ClearQueue(layer)`, `GetActiveSequence(layer)`, `ReleaseCaches`
  (renderer shutdown). Layers are NiControllerManager priorities; 1000 and up are overlays (blended in).
- `FAnimSequence` (0x28) and `FAnimMorph` (0x14), our names: a sequence's play state, a transition in progress.
- `FAnimTagHandler` (render/AnimTagHandler.h, provisional, u129's): only ProcessTags (124b10) and Invalidate (124d90)
  and the global g_pAnimTagHandler (4cad1c).
Not a scene object: no slot-19 override, no +0x4c call.

Calls to engine functions Gamebryo 1.2.2 lacks (12 sites; NOTES 2026-11-13 fx lane u115):
- `NiKFMTool::GetEventCodes`: 104fcb in ReleaseCachedSequences (which sequences to drop from the cache), 1054be in
  LoadSequences (which .kf files to load), 105945 in StopAll (how many to stop).
- `NiKFMTool::StreamFile(false, path, false)`: 1053fe in GetKFMTool (reads the .kfm).
- `NiKFMTool::GetTransType`, `GetTransDuration`: 106282, 106297 in StartMorph (morph or blend, and how long).
- `NiKFMTool::GetNumTransTextKeyPairs`, `GetTransTextKeyPair`: 1062b0 / 1062d1 in StartMorph and 1057c4 / 1057ed in
  FinishOverlayMorph (the target text key a blend lands on; only the first pair is read).
- `NiControllerManager::SetGlobalTransform(NiMatrix3::IDENTITY, NiPoint3::ZERO)`: 10548d in SetTarget.
- `NiTimeController::FindHighestPriority(target)`: 106b4b in GetSequenceTime (which controller's time is the
  sequence's current time).
1.2.2 has NiKFMTool::GetTransition (a Transition with the type, duration and text keys) and LoadFile; the lead ports
from that.

Header changes outside my own:
- render/AnimTagHandler.h: `FAnimTagHandler` (ProcessTags, Invalidate, m_entries) and `g_pAnimTagHandler`;
  `OutputAnimTagHandlerRemarksF(int level, const char* format, ...)` (level in EAX); FUN_00524b10 / FUN_00524d90
  removed. buildcheck: no includers fail.
- render/FAnimation.h rewritten: the old members kept their names (m_kfmPath, m_modelPath, m_queue, m_pKFMTool,
  StopAll, Load, SetTarget, Update); `Load`'s second parameter is now bool. buildcheck: the failures are other lanes'
  (audio/SoundStreams.h redefines SharedSoundData; sailing/SailingLoop), none from FAnimation.

Forwarders left (render/FAnimation.h, `TODO(handoff)`): `FUN_00505fc0` -> `FAnimation::Queue`, `FUN_00506040` ->
`FAnimation::Play`, `GetActiveSequence(FAnimation*, int)` -> the member. Their callers are in ui, menu, quest,
town, pedia files that were in progress (FxWidgetBase, FxCheckBox, MapScreen, FleetStatusScreen, NewGame,
PauseMenu, OptionsMenu, TreasureMaps, TradeScreen, PediaNavigation). Note for the callers: Play's and Queue's
arguments are (event code, frequency, layer, start fraction, end fraction).

Bugs fixed under PIRATES_BUGFIX (NOTES): StopAll stops event codes 0..n-1 instead of the .kfm's codes;
ReleaseCaches deletes leaked sequences that its own smart pointers still hold. Left alone (NOTES):
ReleaseCachedSequences' extra DecRefCount when other animations share a .kf (needs the reference accounting traced).

Next in the lane: u120 render/FTrail (10 functions) and u129 render/AnimTagHandler (32 functions; FAnimation already
calls its ProcessTags and Invalidate, which fixes their signatures; 124e90 in its range is NiTMapBase::SetAt, engine
code). Also open from u126: whoever writes u127 should look at what reads FEntity's light list and m_unk30.

## u120 render/FTrail, 2026-11-13 (wave 3)

State: 10 functions, all written: 1 identical, 7 match, 2 open. The range is exactly the class (110cd0 is the
compiler-generated constructor of the colour array's element).

Open (read through; same behaviour):
- 10ee00 constructor: our compiler keeps NiTexturingProperty::SetBaseFilterMode / SetBaseTextureIndex out of line
  (SDK inlines; the image has SetBaseFilterMode out of line at aad20 too), the original inlines both.
- 10f5b0 AddSegment: our compiler unrolls the five-step lerp of the previous segment's pairs (constant fractions);
  the original keeps it a loop (FILD k). Same stores, same order; the constants listed are its pointer offsets.

Class (checks/layout/FTrail.cpp): `FTrail` (0x60; was SwordTrail; the image names the geometry "FTrail"): the
NiTriStrips, five properties (stencil off / both sides, alpha blend src-alpha / inv-src-alpha no sorter, z test
without write, vertex colours emissive, texturing: the texture (DDS, mipmapped, smooth alpha) clamped, trilinear,
apply mode 3), on flag (+0x18), the two nodes, the per-pair ages, the texture, start / end colours (white, white with
alpha 0), last time, lifetime (0.1 s), vertex and triangle budgets ((int)(lifetime + 1) + 1) * 720 triangles).
Entry points: constructor, destructor, SetLifetime, CreateGeometry (c2f70 calls it to switch the trail on), Update
(u122's 513fe0; true once the newest segment has faded). Not a scene object: no slot-19 override, no +0x4c call;
NiGeometryBufferData and the renderer's moved members are not touched (but see NOTES: the strips object without
strips and its triangle count). Calls to engine functions 1.2.2 lacks: none.

Header changes outside my own: render/SceneModel.h and render/BackgroundObjects.h say FTrail (forward declaration,
m_pTrail, c2f00 / c2f70 / c3000). Forwarder: `typedef FTrail SwordTrail` in render/FTrail.h, TODO(handoff) for
duel/Duel.cpp and render/SceneModelSetup.cpp (`new SwordTrail`), which were in progress.

Bug fixed under PIRATES_BUGFIX: the ages array freed with scalar delete (ReleaseGeometry). Oddities (NOTES): the
triangle count is 2 per segment for 12 vertices per segment; apply mode APPLY_HILIGHT; arrays 12 times too large.

## u129 render/AnimTagHandler (and render/FInterfaceAccumulator), 2026-11-13 (wave 3)

The range holds four things (checks/units.tsv note): FInterfaceAccumulator (124540..124aa0), the anim tag handler
(124ad0..124e90), FPropertyOverrideAccumulator (124f10..1251b0) and terrain cell code (1252c0..126ff0).

State (32 in the corpus, plus 124770 which the corpus lacks): 9 written and claimed, 124770 written without a claim,
2 engine templates, 21 not written:
- render/AnimTagHandler.cpp: 124ad0 remarks match, 124d90 Invalidate match, 124de0 CreateCache inlined (ours calls
  NiTListBase::RemoveAll), 124b10 ProcessTags open: the original inlines String(const char*) (strlen, resize,
  memmove) for the tag it passes and the cache map's GetAt; ours calls them. Same calls otherwise.
- render/FInterfaceAccumulator.cpp: 124540 deleting destructor identical, 124a90 GetRTTI identical, 1249c0
  RegisterObject match, 124890 SortObjectsByDepth open only on the gate's naming (106/106 instructions, the same
  calls: ChoosePivot and the recursion), 124590 FinishAccumulating open because Ghidra's function runs on into Sort's
  code (the gate compares ours against both). 124770 Sort is written but cannot be claimed: no function there in the
  Ghidra project (names row in u129.tsv).
- Engine: 124aa0 NiTArray<RECT*> deleting destructor, 124e90 NiTMapBase::SetAt (names rows).
- Not written, 21 functions: FPropertyOverrideAccumulator 124f10 (destructor body), 124fc0 (RegisterObject), 125010
  (FinishAccumulating), 125140 (CreateClone), 1251b0 (a property-list helper): its constructor 110ed0 and deleting
  destructor 111740 are in u121 terrain/FLandscape, so it belongs with the terrain lane (in progress). Terrain cells
  1252c0..126ff0 (16 functions: the cell class of vtable 712d20 with its constructor 1252c0, 1253c0, 125410,
  1254f0 (declared in terrain/FLandscapeCells.h for DestroyLandscapeCellGlobals), 125590, 125bf0, 125ce0, 125f50,
  1265a0, 126940, 126c40, 126e00, 126e30, FTerrainTriShape 126e60 / 126f70 (its RenderImmediate, slot 28) / 126ff0):
  the terrain lane's directory, in progress.

The tags: none. g_pAnimTagHandler is never written (no store and no address-of anywhere in the image; NOTES), and
FAnimTagHandler is an interface with no implementation linked in: slot 0 HandleTag(FAnimation*, FAnimSequence*,
float sequence time, String tag), slot 1 NewCache, slot 2 DeleteCache. ProcessTags hands each active sequence's text
keys to HandleTag once its time passes them (a cache per sequence: time, list of NiTextKey*, "new" flag; "Attempt to
reverse animation!" and the cache dropped when time goes backwards). The tags the game acts on are
SceneModel::PlayTextKeyEffect's; this code says nothing about the angles question.

Classes: FAnimTagCache (0x18), FAnimTagHandler (vtable + the cache map at +4), FInterfaceAccumulator (0x54; members
renamed m_clipRects (NiTArray<RECT*> +0x38) and m_pClipRects (RECT[] +0x50); checks/layout/AnimTagHandler.cpp).
FInterfaceAccumulator draws each object with its RECT as the D3D scissor rectangle; g_interfaceClipRect is that RECT
(comment updated in game/GameGlobals.h). Not scene objects: no slot-19 override. RenderImmediate is called at +0x70
(SDK +0x6c: past the added slot). Engine functions 1.2.2 lacks: none called.

Header changes outside my own: ui/FxWidgets.h (FInterfaceAccumulator's members declared; the eFxButtonSequence
comment), render/Renderer.h (Renderer::GetDevice), terrain/FLandscapeCells.h (FUN_005254f0 moved there from
AnimTagHandler.h, with a note on the rest of the terrain code), game/GameGlobals.h (g_interfaceClipRect's comment).

Loose ends settled:
- The forwarders in render/FAnimation.h are gone: every caller (menu/NewGame, OptionsMenu, PauseMenu,
  pedia/PediaNavigation, quest/TreasureMaps; and as exact textual replacements town/TradeScreen, ui/FleetStatusScreen,
  ui/FxWidgetBase, ui/MapScreen, ui/FxCheckBox.h) calls Play / Queue / GetActiveSequence on the animation.
  buildcheck could not finish menu/OptionsMenu.cpp and town/TownMenu.cpp (terrain/Terrain.h mid-edit by its lane).
- ReleaseCachedSequences' extra DecRefCount: unreachable (NOTES): animations hold clones, the cache alone holds the
  cached sequence.
- FEntity::Init's light list: not settled; nothing in u120 / u129 reads it (u127's range is the next place to look).

Next in the lane: nothing left of u120. Of u129, FPropertyOverrideAccumulator goes to the terrain lane with its
constructor (u121), the terrain cells to terrain/FLandscapeCells. Drop the SwordTrail typedef once duel/Duel.cpp and
render/SceneModelSetup.cpp say FTrail.
