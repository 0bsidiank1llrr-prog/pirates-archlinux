# Lane: engine (the modern build's Gamebryo 1.2.2: what Firaxis's engine has that it lacks)

The modern build's engine is Gamebryo 1.2.2 from source with `third_party/gamebryo-1.2.2/port.patch`
(`tools/gamebryo/port.py`). The game was written against a modified 1.1.2 (docs/engine_changes.md). This lane adds
to the patch what game code needs to compile and behave as it did. Every addition is marked in the engine source
`// Pirates: <what, image address>`. Addresses are gog RVAs. 2026-11-13.

State: the engine builds for x64 and x86 with the patch (`port.py build`, `build --x86`); `port.py props`
regenerated (it now lists NiOldParticle.lib). `src/render/EngineExtras.h`: every `TODO(engine)` resolved, the
engine's own member used under `PIRATES_MODERN`, the old body kept for the matching build.

## What is ported, and how it maps onto 1.2.2

### 1. The scene-object virtual (engine change 1): done

`virtual void UpdateDownwardPassVisible(float, bool)` declared in `NiAVObject` right after `UpdateDownwardPass`
(the image's slot 19), with these bodies (read in the image):

| Class | Image | 1.2.2 body |
|---|---|---|
| NiAVObject | 0x1340B0 (folded with UpdateDownwardPass) | `NiAVObject::UpdateDownwardPass` (non-virtual call: a class that overrides slot 18 but not 19 gets the base body, as in the image) |
| NiNode | 0x13AEF0 | copy of 1.2.2's `NiNode::UpdateDownwardPass`; a child with `GetAppCulled()` is neither updated nor merged into the bound; the others are updated through the new virtual |
| NiSwitchNode (NiLODNode inherits) | 0x160DA0 | copy of 1.2.2's `UpdateDownwardPass`; an app-culled active child is skipped (its revision id and the node's bound left alone, as the image); all-children mode goes to `NiNode::UpdateDownwardPassVisible` |
| NiBillboardNode | 0x1487D0 | `UpdateDownwardPass` with `NiNode::UpdateDownwardPassVisible` |
| NiParticleSystem, NiMeshParticleSystem, NiParticleMeshes | 0x1AEA60, 0x1BB830, 0x165630 (each folded with the class's UpdateDownwardPass) | calls the class's own `UpdateDownwardPass` |

Mapping onto 1.2.2's update pipeline: it is the same pipeline as 1.1.2's (UpdateDownwardPass / UpdateSelected /
UpdateRigid, selective-update flags, `UpdateWorldData` + `UpdateWorldBound`; the virtual lists differ only in the
order of UpdateWorldData / UpdateWorldBound), and the same set of classes overrides UpdateDownwardPass in both, so
each image body maps 1:1 onto the 1.2.2 copy of its sibling. The bound merge test is the same: the image tests
the child's world radius != 0, 1.2.2's `IsVisualObject()` is exactly that. The selective passes have no visible
twin in the image either; none added. The game's Fx widgets override slot 18 only and inherit NiNode's slot 19 (ui
lane), which the C++ reproduces by itself. `EngineExtras.h`'s `UpdateDownwardPassVisible` calls the virtual under
`PIRATES_MODERN`.

### 2. The animation functions 1.2.2 lacks: KFM done, controller manager partly, FindHighestPriority not

`NiKFMTool` (1.1.2 signatures as members, on 1.2.2's data; 1.1.2 bodies read in the image):

| 1.1.2 member | Image | On 1.2.2 |
|---|---|---|
| `NiKFMTool(bool bDefaultPaths)` | 0x1716A0 | 1.2.2's constructor with no base path, the flag kept |
| `StreamFile(bool write, path, bool convert)` | 0x172020 | `LoadFile(path)` (write: `SaveFile(path, false)`, ASCII as 1.1.2); `bConvert` has no counterpart (the game passes false) |
| `GetEventCodes(codes&, n&)` | 0x171600 | `GetSequenceIDs`: event codes are sequence ids; same map (37 buckets), same order |
| `GetName(code, name&)`, `GetFilename(code, file&, index&)` | 0x171A60, 0x171AA0 | `GetSequence(code)`'s name, file name (relative, as the .kfm has it) and anim index |
| `GetTransType(src, dst, bBlend&)` | 0x171AE0 | `bBlend = GetType() == TYPE_BLEND` (1.2.2 reads a 1.1.2 BLEND/MORPH as TYPE_BLEND/TYPE_MORPH; TYPE_CHAIN when the transition had intermediate animations, whose blend flag 1.2.2 drops) |
| `GetTransDuration` | 0x171B40 | `GetDuration()` |
| `GetNumTransTextKeyPairs`, `GetTransTextKeyPair` | 0x171BA0, 0x171C00 | the transition's blend pairs (1.2.2's reader of old files adds the text key pairs with AddBlendPair). The image accepts index == count (reads past the array); ours rejects it |
| `GetDefaultPaths()` / `SetDefaultPaths` / `GetDefaultNIFPath()` / `GetDefaultKFPath()` (inline field reads) | | the file's DEFAULTPATHS flag (true by default, 1.1.2's default). 1.2.2's reader folds the default paths into the model path and the .kf names, so the path getters return NULL and a caller that prefixes them (FAnimation::Load) composes the same path as with 1.1.2 |

Return codes: 1.2.2's of the same meaning (KFM_ERR_SEQUENCE where 1.1.2 said KFM_ERR_ANIMATION, both 2;
KFM_ERR_TRANSITION 3; the index error is 1.2.2's KFM_ERR_BLEND_PAIR_INDEX, 7, not 1.1.2's 6). No game code tests them.
**All 1,180 shipped .kfm are "Version 1.0" ASCII with DEFAULTPATHS 1, both paths NULL, no TRANSITION and no
LAYERGROUP lines**: every transition query returns "no transition", so the transition mapping is never exercised by
the shipped data.

`NiControllerManager`:
- `SetGlobalTransform(rotation, translation)` (0x173D80; 1.1.2 stored the transform cumulative animation is applied
  on): 1.2.2 has no such members; its counterpart is the accumulation interpolator's accumulated transform, so it
  splits the matrix into scale and rotation and calls `SetAccumulatedTransform`. For the game's only call
  (IDENTITY, ZERO, right after the sequences are added) this is exact either way: with no accumulation interpolator
  yet there is nothing accumulated.
- `SetCumulativeAnimations(bool)` (inline setter in 1.1.2; 1.2.2 takes it in the constructor): a setter. 1.2.2
  reads the flag when a sequence's interpolators are made, so it holds because the game sets it before AddSequence.
- `Blend(...)` x4, `StopBlend(...)` x2: 1.2.2's `BlendFromPose` / `StopBlendFromPose`, which its header calls "the
  equivalent of the old Blend function".

Not ported, and why: **`NiTimeController::FindHighestPriority`** (0x152EC0: the highest `m_iPriority` among a
target's controllers). In 1.2.2 controllers have no priority: priorities belong to the sequences and live in the
blend interpolators (`NiBlendInterpolator`, `char` priorities). The game's only call (FAnimation::GetSequenceTime)
compares it with `controller->GetPriority()` while walking `NiControllerSequence::GetCount / GetControllerAt` and
`GetManagerUpdate`, all of the 1.1.2 controller model. See "What is left".

`NiShaderFactory::SetShaderProgramFileDirectory` (0x147840: the factory's SetProgramDirectory) and
`NiD3DShaderProgramFactory::SetProgramDirectory` / `GetProgramDirectory` (0x100BF0: one static directory string,
replaced by each call): 1.2.2 keeps a list of directories, so Set = remove all, add this one (NULL or "" leaves it
empty, as the image clears the string). The program factory's version creates the factory if need be, because the
1.1.2 string could be set before the renderer existed.

### 3. Vertex packing (change 8): done

`NiD3DShaderDeclaration::PackingParameters` gains `ShaderParameter m_eInput` first; `PackEntry` sets it from the
register entry (image 0x1C7E30); `RegisterPackingFunction` calls `InitializePackingFunctions()` first as the image's
0x1C8680 does (1.2.2's relied on the SDM init). Under `PIRATES_MODERN`, `EngineExtras.h`'s `PackingParameters` and
`PackingFunction` are typedefs of the engine's and `RegisterPackingFunction` forwards without casts. 1.2.2 asserts a
non-NULL packer (the image takes NULL as "put the default back"); release builds have no asserts, and the logic for
NULL is there.

### 4. The shader hook (change 3): not ported, cannot change behaviour

In the image the only call is in `NiDX9Renderer::RenderPoints`, on `m_spDefaultShader`, which is always the
renderer's `NiD3DDefaultShader` (made in the renderer's init, 1.2.2 line 766 the same): its body is the shared empty
`ret` (0x97420). The effect shader's override (CommitChanges) is never reached from there. 1.2.2 also already calls
`ID3DXEffect::CommitChanges` after `BeginPass` in `NiD3DXEffectShader::SetupShaderPrograms`, for every draw path.

### 5. Renderer members (changes 5 to 7): none ported; none can change behaviour

- White texture (0x608) and the texture manager's "replace with white" flag (change 6): the flag is initialised
  false and nothing in the engine or the game (five lanes) sets it; the texture is read only through the flag.
- `D3DCAPS9` (change 5): 1.2.2 has its own `m_kD3DCaps9` filled by `GetDeviceCaps`; no game code reads the
  renderer's members past 0x604 (lanes).
- `NiGeometryBufferData`'s start index (change 7): always 0 (no writer). The image passes it as StartIndex for every
  strip array; 1.2.2 accumulates a running index from 0. The two differ only for strips data with more than one
  strip, and **none of the 5,638 NiTriStripsData in the shipped NIFs has more than one strip** (the NIF test below
  counts them); the game builds its own strips with 0 strips (FTrail, Wake) or 1 (HudDraw, SceneModelSetup,
  SceneGraph, WaterSparkle, FxPane, FShadowManager's clip, whose strip count is only ever set to 1).
- The trail and the wake (question from the lead): both are `NiTriStrips` with no strips and no strip list. The
  image's `DrawPrimitive` (0x1C4270) draws a buffer without an index buffer with `DrawPrimitive(type, base vertex,
  triangle count)`; 1.2.2's packer (`NiDX9Renderer::PackGeometryBuffer`, strips branch) takes the index array from
  `GetStripLists()` (NULL), packs no index buffer, and `DrawPrimitive` takes the same non-indexed branch with
  `GetTriCount()` = `GetActiveTriangleCount()` = `m_usTriangles` (the same in 1.1.2: NiTriStripsData does not
  override it). The trail (2 triangles per segment set with SetTriangleCount) and the wake (fixed triangle count,
  active vertex count changed each frame: only the active vertices are repacked) draw the same triangle strip on
  1.2.2. Inferred for the image's prepack (not read): that a NULL strip list gives no index buffer there too, which is
  what the image's non-indexed branch is for.
- `NiGeometry::RenderImmediate(NiRenderer*)` (FInterfaceAccumulator): in 1.2.2 with the same signature and meaning
  (sets the geometry's property and effect state on the renderer, then the subclass draws: `RenderShape` /
  `RenderTristrips`). 1.2.2 also sets the culling planes (`UseClipPlanes`).

### 6. EngineExtras.h's accessors: done

| Accessor | Engine patch |
|---|---|
| `DropReferenceKeepObject` | `NiRefObject::DropReferenceKeepObject()` (interlocked decrement, no delete). The old body's offset 4 is wrong on x64 (the count is at 8 after the vtable pointer), so the member is needed, not only tidier |
| `GetFormattedSize` | `NiDX9SourceTextureData::GetFormattedSize()` (public getter) |
| `GetRenderedTextureSurface` | none needed: 1.2.2's `NiDX9RenderTarget::GetTargetSurface()` is public |
| `NiCollisionDataAccess::SetPrecacheAttributes` | made public in `NiCollisionData` (the derived-class call still works with both headers) |
| `SetD3DFilterMode` | `NiDX9Renderer::SetD3DFilterMode(mode, settings)`, image 0x1BF9E0 (stores the three filters in `ms_akD3DFilterMapping`) |

### Also: NiObjectNET::SetCopyType

FAnimation and Renderer call `NiObjectNET::SetCopyType(COPY_EXACT)`; 1.2.2 renamed the four statics
(`SetDefaultCopyType`, ...). The 1.1.2 names are added as inline forwards.

### Also: NiOldParticle

The game's effect NIFs (25 files: smoke, fire, splashes, rain, reef, cannon fire) use the pre-NiPSys particle classes
(`NiParticleSystemController`, `NiGravity`, `NiParticleGrowFade`, `NiParticleColorModifier`, `NiParticleRotation`,
`NiParticleMeshModifier`, `NiPlanarCollider`); the image links them (1.1.2's NiOldParticle.lib). 1.2.2 has the
library (`CoreLibs/NiOldParticle`); `tools/gamebryo/port.py` now builds it (LIBS), so `props` lists it for the
modern link and its headers (`NiOldParticle.h`, which build.md found missing) are on the include path. It compiles
without changes. `port.py prepare --force` copies it like the others; the working copy got it by hand.

## The NIF / KF / KFM load test

`tests/engine/nifload.cpp` (driver `tests/engine/nifload.py build|run [--sample N] [--x86]`): initialises the engine
with `NiStaticDataManager::Init()` and no renderer, and per file
- NIF / KF: NiStream's own load sequence (header, type table, groups, blocks, top objects, link, post-link,
  post-process) in a subclass that records where each block starts, over a stream that notices reads past the end;
  reports loaded or not, the top objects' types, the block count, block types with no loader (read from the header
  directly, so they are known even when the load fails), a read past the end (with the block), bytes left after the
  top-object list, an access violation (with the phase and block), and the NiTriStripsData strip counts;
- KFM: `new NiKFMTool` + `StreamFile(false, path, false)` (the game's calls, through the port's members), then for
  every sequence `GetFilename` and `NiControllerSequence::CreateSequenceFromFile(kf, index)` (the .kf looked up in the
  other archive folders when not next to the .kfm, since unpacked archives are separate folders).
Results: `build/tmp/engine/nifload_<sample>.tsv`.

Results, x64, all 11,039 files under `unpacked/Pak*` (1,249 .nif, 8,610 .kf, 1,180 .kfm):

| | x64 | x86 |
|---|---|---|
| .nif ok | 1,249 / 1,249 | 1,249 / 1,249 |
| .kf ok (root NiControllerSequence) | 8,610 / 8,610 | 8,610 / 8,610 |
| .kfm ok (every sequence's .kf found and made into a sequence) | 1,180 / 1,180 | 1,180 / 1,180 |
| read past the end / bytes left over / access violations | 0 / 0 / 0 | 0 / 0 / 0 |

NIF versions: 10.1.0.0 9,652 files, 10.0.1.0 200, 4.2.2.0 5, 4.2.1.0 2 (all load). Roots: NiNode 1,247, NiPixelData
2 (cloud textures); every .kf: NiControllerSequence. NiTriStripsData: 5,638, none with more than one strip.

Before NiOldParticle was added, 25 effect NIFs failed with "no loader" for the old particle classes and one
(columnfire.nif, 4.2.1.0, which has no type table) with "cannot find create function"; with it, all load. The very
first 200-file run, with an earlier build of the test, reported 9 access violations in the link phase
(NiTriStripsData / NiSkinPartition / NiAmbientLight files); none recurred in four more runs of the same sample and
two full runs (x64, x86) with the same engine libraries. Not explained; if crashes appear at run time on these
files (button_return, crew_3b, dancer_f_02, s_gov_study, barbados_s, evil_foreigner_s03, fx_ship_bowfroth), look
for uninitialised engine state first.

**Answer: yes, 1.2.2's NiStream loads the game's NIF 10.1.0.0 files** (and the 200 at 10.0.1.0, the 7 at 4.2.x).
Every block of every loaded file parses to exactly the end of the file (no read past the end, no trailing bytes),
so Firaxis's engine wrote nothing a stock reader does not expect: no block carries an extra field. All .kf files
load and convert to 1.2.2's interpolator NiControllerSequence (1.2.2's old-animation conversion), and every .kfm
loads through `StreamFile` with all its .kf found and turned into sequences.

**What the controllers end up with** (2026-11-13, `nifload.py bind [--x86]` -> `build/tmp/engine/bind_<arch>.tsv`;
`nifload --emit <files>` and `--drive <nif> <kf> [dup]` for detail). All 9,859 .nif / .kf, x64 and x86 identical:
525,599 interpolator controllers, **none without an interpolator** in any channel; 8,610 sequences, 521,938 slots,
no slot with a controller and no interpolator or the reverse. The 10.1 particle emitter controllers
(NiPSysEmitterCtlr + NiPSysEmitterCtlrData: birth-rate float keys, emitter-active NiVisKey step keys, read by 1.2.2
as STEPKEY NiBoolKeys; the image's `NiPSysEmitterCtlrData::LoadBinary` 0x1b81f0 reads the same bytes) are converted
by 1.2.2's own `NiPSysEmitterCtlr::LinkObject` into a NiFloatInterpolator + NiBoolInterpolator: 1,073 of them in 68
files (52 .nif, 16 .kf), all with both interpolators, every one's keys identical to its data block's, and 21 samples
over each one's range equal to the raw keys (linear rate, step active). Two things the old-pair conversion does that
1.1.2's sequence did not: a two-interpolator controller fills **two slots** (179 controllers, 16 .kf, always adjacent),
and because the arrays are sized to the pairs, the sequence grows by 12 for them, leaving **37 empty slots** at the
end of those 16 sequences. Game code that walks the slots as 1.1.2's pairs must skip the empty ones and take each
controller once (engineport.md, SceneModelAnimation).

## What is left (the game needs from the engine, not done here)

1. **The 1.1.2 controller model in game code.** FAnimation (GetSequenceTime, SetSequencePhase) and
   SceneModelAnimation (SceneModel.cpp ~280: takes each controller out of a sequence, its target name, drives it
   itself with APP_TIME / CLAMP) walk `NiControllerSequence::GetCount / GetControllerAt / GetObjectNameAt(i)` and use
   `NiTimeController::GetPriority / FindHighestPriority / GetManagerUpdate / SetPhase`. 1.2.2's sequences hold
   interpolators bound to controllers by IDTag (the .kf files are converted on load), controllers have no priority,
   and `GetObjectNameAt` has another signature. This is not an engine addition: those call sites need a
   `PIRATES_MODERN` port to 1.2.2's sequence model (decision for the lead: build.md class 2). Likely shapes: the
   sequence time from `NiControllerSequence` itself; the per-target name from the IDTag; phase via the sequence's
   offset.
2. `NiStream::GetLastErrorMessage` is static in 1.1.2 and a member in 1.2.2 (ui/FxWidgetBase.cpp:95): C++ cannot have
   both; the call site needs the stream instance under `PIRATES_MODERN`.
3. `GameTexturePalette` (render/Renderer.h) derives from NiTexturePalette, whose pure virtuals differ in 1.2.2: a
   game-side `PIRATES_MODERN` signature.
4. The renderer-side changes 5 to 7 and the shader hook are left out on purpose (above); if game code that sets the
   texture manager's flag or a geometry's start index turns up, they come back.
