# Lane: engineport (the game's engine-facing code against the patched Gamebryo 1.2.2)

The game was written against a modified Gamebryo 1.1.2; the modern build links 1.2.2 from source with
`third_party/gamebryo-1.2.2/port.patch` (engine.md says what the patch already gave). This lane ports the call sites
the patch does not absorb, under `PIRATES_MODERN`, the original's code in the `#else`. 2026-11-13.

## What is verified

- **Compiles, Win32**: all seven files of build.md's class 2 (render/FAnimation, SceneModel, SceneModelSetup,
  SceneModelParts, Renderer, platform/WinMain, ui/FxWidgetBase) compile with `tools/modern/scan.py -p Win32` and the
  Miles 3D types masked (`--extra /FI<abs path>/build/modern/mask_h3d.h`; a relative /FI path makes every file fail
  with no error lines). Without the mask WinMain and SceneModel fail on audio/AudioDriver.h only (class 1).
- **Compiles, x64**: the only errors left in the seven are `game/GameTypes.h(1021)`'s stringp (now `NameRecord`) size check (class 3,
  the lead's header). C2118 is not fatal, so the compiler went on through each file and reported nothing else (before
  the port the same run reported the FAnimation / SceneModel / Renderer / FxWidgetBase errors after it).
- **Gate unchanged**: `tools/gate/tucheck.py` before and after on each file (build/tmp/engineport/before_*,
  after_*). FAnimation, Renderer, FxWidgetBase: identical output. SceneModel, SceneModelSetup, SceneModelParts: every
  function this port touched has the same verdict; the rows that changed are other lanes' work landing between the
  two runs (Unload / RemoveTrail now `match` after the trail list's rename, DrawProjected c1ac0 newly written).
  WinMain: the "before" run failed to compile (terrain/FLandscapeCells.h, another lane), so there is nothing to
  compare; this port did not touch the file.
- **The engine builds** with the additions: `port.py build` and `build --x86`, all libraries; `port.py diff`
  regenerated the patch.
- **Not run**: nothing links yet. Every behaviour claim below is from reading both engines' code.

## The sites

### FAnimation (render/FAnimation.cpp)

| Site | Asked of 1.1.2 | On 1.2.2 |
|---|---|---|
| Activate: frequency, phase | set on every controller of the sequence (all equal) | `NiControllerSequence::SetFrequency / SetPhase`: 1.2.2's sequence has one of each and scales the time it gives every interpolator with them, as 1.1.2's controllers each did (same `ComputeScaledTime`: weighted time accumulated from deltas times frequency, plus phase; image 0x1528d0 against 1.2.2's sequence) |
| GetSequenceTime | the last time (offset + manager time, unscaled) of a controller that drove its target, else the reference controller's | `GetLastTime()`: 1.2.2's sequence stores exactly that input time on each update. It is 1.1.2's inline `NiControllerSequence::GetLastTime` the original spelled out |
| SetSequencePhase | phase on every controller | `SetPhase` |

Differences that can show: (1) when every controller of a 1.1.2 sequence was outranked by another sequence on its
targets, 1.1.2 returned the reference controller's stale time; 1.2.2 returns the time of the sequence's last update.
(2) CreateSequence's length and cycle type now come from the sequence's own values (1.2.2's loader takes the span
of all controllers and the first controller's cycle type) instead of 1.1.2's "first controller whose keys span
anything". Equal unless a .kf's controllers have different ranges.

### SceneModelAnimation (render/SceneModel.cpp)

It takes the controllers out of a sequence and drives them itself (APP_TIME, CLAMP), never through a manager.
1.2.2's loader of the game's (pre-10.1.0.104) .kf files converts each name / controller pair into one interpolator
slot and keeps the controller in the slot until a manager binds it (`ConvertOldNameControllerPair`, `PostLinkObject`);
these sequences are never bound, so the 1.1.2 code works on 1.2.2's data:
- count: `GetArraySize()`, but the slots are not exactly the pairs: a controller gets one slot per interpolator, and
  NiPSysEmitterCtlr has two (birth rate, emitter active; 179 of them in 16 .kf, the candle / lantern / fireplace /
  geyser effects), so its sequence's arrays (sized to the pairs) grow by 12 and end in empty slots (37). The port
  skips empty slots and a slot whose controller is the previous slot's (the two are always adjacent), packing the rest:
  one entry per pair, as 1.1.2 had. Kept twice, the emitter would be cloned twice by the copy constructor (sequences
  with a particle controller clone theirs) and both clones would emit: double the birth rate (measured,
  `nifload --drive`: the candle's "P SS flame02" at 18.5/s over 1.633 s, 30 particles once, 60 twice). The emitter
  conversion itself is 1.2.2's and complete (engine.md, "What the controllers end up with"). Build.md rows 7 and 8
  were the empty slots;
- the target name: 1.2.2's `GetObjectNameAt(i, char*&)` builds the same `"<node>"` / `"<node>\nPROP\n<class>"`
  string (allocated; freed after the copy);
- SetTime: unchanged (`SetTarget`, `ForceNextUpdate`, `Update(time)`: 1.2.2's interpolator controllers evaluate
  their own interpolator when not manager-controlled);
- Blend: `controller->Blend(time, weight)`, the engine patch's member (below).

Difference: `m_cycleType` (read by scene/TownInterior to wait for a non-looping animation) was the LAST controller's
cycle type; 1.2.2's loader overwrites every controller's with the FIRST one's (REVERSE becoming LOOP). Equal unless a
.kf mixes cycle types; not measured.

### The others

- ui/FxWidgetBase: `NiStream::GetLastErrorMessage()` (1.1.2 static: the last load's error) -> `stream.GetLastErrorMessage()`
  on the stream that just failed.
- render/Renderer.h / .cpp: `GameTexturePalette::GetTexture` is `const` under PIRATES_MODERN (1.2.2's pure virtual is
  const; the only difference between the two NiTexturePalette interfaces).
- render/Renderer.cpp, the lead's item: `GetSupportedShaderVersions` and `ChooseDeviceDesc` call `Direct3DCreate9`
  directly (d3d9.lib is in the modern link already), no LoadLibrary / FreeLibrary. With it the engine's own load is
  gone too (below), so the d3d9.dll beside the exe (DXVK) is the one bound at process start.
- SceneModelSetup / SceneModelParts (LoadAnimations, RebindAnimations, GetAnimationLength), platform/WinMain: no
  change needed; the engine patch's NiKFMTool members and shader-directory functions cover them.
- render/EngineExtras.h: no `TODO(engine)` left (the engine lane resolved all five accessors); nothing to do.

## What the engine patch gained here

- `NiTimeController::Blend(float fTime, float fRatio)` (NiMain): 1.1.2's `Blend(fTime, fRatio, bFirstTime)` with
  bFirstTime true, the game's only use. Base: nothing (1.1.2's base and its NiVisController / NiPSysEmitterCtlr
  did nothing either: image 0x152750, 0x1b0030). Overrides:
  - `NiTransformController` (1.1.2 NiKeyframeController 0x1802d0): translation lerp, rotation slerp on the nearer
    quaternion, |scale| lerp, each only when the interpolator has keys of that kind (as 1.1.2 tested the keyframe
    data's key counts).
  - `NiFloatInterpController` (alpha 0x181c80, texture transform 0x168960, particle float controllers 0x1bd270) and
    `NiPoint3InterpController` (material colour 0x17d710, light colour 0x17e1c0): read the target's value, update,
    read again, and write the mix by one more forced update through a pose interpolator holding it (1.2.2's
    controllers write their target only in Update; the colour clamps are no-ops on a mix of clamped values).
  Classes 1.2.2 makes float / point3 controllers that had no Blend in 1.1.2 (flip, light dimmer, ...) would now
  blend; none of them occurs in any shipped .kf.
- `NiDX9Renderer::IsD3D9Create`: binds `Direct3DCreate9` from the static import; no LoadLibrary("D3D9D.DLL" /
  "D3D9.DLL"), no library handle, no FreeLibrary in `_SDMShutdown`. The engine is static libraries, so d3d9.lib is
  needed only at the game's link, where it already is (pirates.vcxproj, modern AdditionalDependencies).

Controller classes in the shipped .kf files (all 8,610, `build/tmp/engineport/kftypes.py unpacked`): NiKeyframeController
512,623 in 8,431 files, NiVisController 4,864 / 1,435, NiAlphaController 1,242 / 541, NiMaterialColorController
1,117 / 439, NiTextureTransformController 1,454 / 135, NiLightColorController 60 / 60, NiPSysEmitterCtlr 179 / 16,
NiPSysEmitter{InitialRadius,Speed,PlanarAngle,Declination,LifeSpan}Ctlr 184 / 13. No NiGeomMorpherController.
Every one of them has one interpolator except NiPSysEmitterCtlr (two).

## 1.1.2 -> 1.2.2 differences the game depends on (2026-11-13, static verification)

Engine evolution, not Firaxis edits (those are docs/engine_changes.md). Scripts: `build/tmp_engine_verify/`. The
1.2.2 documentation was extracted to `build/tmp_engine_verify/chm12/` (`What_s_New_in_Gamebryo/...`).

**Enums, value by value** (`enumdiff2.py`: every enum of the 1.1.2 SDK headers against 1.2.2's, each `#if` branch
separately; `enumpick.py`: the render-relevant classes). Identical: NiTexturingProperty (ApplyMode, ClampMode,
FilterMode, map indices), NiAlphaProperty (AlphaFunction, TestFunction, flag masks), NiZBufferProperty,
NiStencilProperty, NiVertexColorProperty (SourceVertexMode, LightingMode), NiFogProperty, NiDitherProperty,
NiShadeProperty, NiSpecularProperty, NiWireframeProperty, NiPixelFormat (1.2.2 appends RENDERERSPECIFIC),
NiTexture::FormatPrefs (PixelLayout, AlphaFormat, MipFlag), NiRenderer::ClearFlags and caps, NiDX9Renderer
(FlagType, FrameBufferFormat, DepthStencilFormat, FramebufferMode (+1 appended), TexFormat, TexUsage, SwapEffect,
PresentationInterval), NiD3DShaderDeclaration (ShaderParameter, ShaderParameterType DX9 branch,
ShaderParameterUsage, Tesselator), NiRendererExtraData RED types, the NSB enums (render states, stage / sampler
states, packing-def types), NiD3DShaderConstantMapEntry, NiShaderAttributeDesc, NiD3DSCM_Pixel's defined mappings.
Different:
- `NiD3DSCM_Vertex::Vertex_DefinedMappings`: 1.2.2 inserts 32 texture-transform mappings before
  `SCMV_DEF_MATRIXTYPE_COUNT`, so LIGHT_POS_WS.. CONSTS_* move +32. Harmless: NSB constant maps carry the mapping by
  name (`NSBCM_Entry::m_pszKey`), and 1.2.2's `SetupPredefinedEntry` resolves the key with
  `LookUpPredefinedMapping`. No game code uses an SCMV value.
- `DeviceDesc::DEVDESC_NUM` 5 -> 7 (two REF entries appended), `DisplayFormatInfo::DEPTH_STENCIL_NUM` 7 -> 9,
  NiD3DRenderState's array-size constants: counts only. src/ passes named enumerators (render/Renderer.cpp
  `Create(..., FBFMT_X8R8G8B8, DSFMT_D24S8)`, the FormatPrefs in Water / Reflection / FShadowManager / FTrail /
  ShadowProjector / LoadTexture), so no raw number depends on 1.1.2 numbering.
Nothing here explains dithering: the 16-bit choices (Water.cpp and Reflection.cpp `HIGH_COLOR_16`) are the
original's, and `FBFMT_X8R8G8B8` means the same in both.

**Shader data**: 1.2.2 reads NSB 1.6 (the game's files; its NSB_VERSION is 1.7 and the loader branches on the read
version). Global constants: `RegisterGlobalShaderConstant` / `UpdateGlobalShaderConstant` /
`NiD3DGlobalConstantEntry::SetData` behave as the image's (0x1BE160, 0x1BE280, 0x1C9CD0: same realloc-on-grow,
same "update before any shader registered it does nothing"). Effect pass order: the same (engine_changes.md
section 3). Vertex packing: the game's packers are reached by the same keys (engine_changes.md section 8).

**Behaviour changes in 1.2 / 1.2.2's release notes that touch what the game does** (not measured; candidates when
a symptom matches):
- "NiD3DShaderDeclaration packing functions will now consistently pack the vertex buffers with 0.0f values (or
  1.0f for colours) if the input stream is NULL". A shader declaration asking for colours that a mesh lacks now
  gets white, where 1.1.2 packed something else (not established what).
- "Fixed a bug that allowed the contributions of multiple ambient lights to go beyond 1.0": scenes with several
  ambient lights (render/FrameRender lights them all) can come out darker than the original.
- "Fixed the projection matrix used for rendering NiScreenPolygon objects so the depth is set correctly when
  used with orthogonal cameras" (render/FShadowManager's screen polygon).
- NiSCMExtraData: 1.2 caches a geometry's extra data for ATTRIBUTE constants at `AttachShader`, so extra data
  added or replaced afterwards is not seen until `SetupSCMExtraData`. The game's only extra-data replacement
  (terrain/Terrain.cpp canopy "CXD") happens before `AttachShader`, and the canopy shader reads globals, not that
  attribute.
- `NiRangeLODData` picks by camera Z depth instead of distance; `NiSpotLight`'s default exponent is 1 (NIF-loaded
  lights stream theirs).
- `SetRenderTarget(NiRenderedTexture*)` exists in 1.2.2 with the 1.1.2 meaning (no render-target groups in
  1.2.x). Both refuse while a scene is open: 1.2.2 tests `m_bSceneOpen`, the image (0x1C0D30) tests +0x44C, set
  by BeginPaint 0x1C6BE0 and cleared by EndPaint 0x1C1090.

Not done statically: a comparison of 1.2.2's `NiDX9TextureData::FindMatchingPixelFormat` / default texture formats
with the image's, `NiAlphaAccumulator` sorting, NiScreenTexture coordinate conventions, and the NiD3DXEffect
annotation parser (only three .fx files ship: DanceReflection_ps11, OceanWaterEMBM_ps11(_GF3)).

## Watch list for the first run

| Path | Where to look | Wrong would look like |
|---|---|---|
| Sequence time (GetSequenceTime) | **unreachable in the current tree**: only Activate calls it, only when Load's second argument is true, and both callers (ui/FxWidgetBase 84, 384) pass 0. If a caller with true turns up: the lead's guess was lip-synced scenes and the duel | a re-activated sequence starting at the wrong frame |
| Phase and frequency (Activate; SetSequencePhase in StartMorph's blend) | FAnimation's only owners are the Fx widgets (ui/FxWidgetBase: the .kfm models in menus and screens; Play / Queue callers in menu, pedia, quest, town, ui); any Play(code, freq, layer, start, end) with start > 0 or freq != 1 | animations always starting from frame 0 or offset by a constant; the wrong speed |
| Blend (SceneModelAnimation::Blend, engine Blend) | the dance's cue / beat-hint overlays (Dance.cpp BlendAnimation), the duel's blended moves (Duel.cpp ~2760) | cue poses not appearing (blend a no-op), snapping fully to the cue pose (ratio ignored), limbs flipping the long way round (quaternion sign), shrinking / mirrored parts (scale) |
| Particle emitters driven by a .kf (SceneModelAnimation, one entry per controller) | the intro tavern's candles and lanterns (fx_candle_flame / fx_tav_e_lantern: ignite, dim, brighten, extinguish), the fireplace (fx_fireplace_flames lighting_bright / _dim), the geyser (geyser_dummy01); the dance's candles use fx_candle_flame_dance.nif (NIF-embedded emitters, not this path) | flames and smoke twice as dense as the original (an emitter kept twice), or none at all (an emitter dropped); extinguish not stopping the flame; smoke / sparks not starting at their frame |
| SetTime (SceneModelAnimation) | town scenes' character and prop models, ship trim animations (FleetAndLandmarks), scene models' text-key sounds and effects | models frozen in the bind pose (controllers not evaluated), effects / sounds at the wrong moment |
| m_cycleType | scene/TownInterior waits for a non-looping animation to end | a scene that never advances (loop seen as non-loop or the reverse) |
| Blends and transitions (NiControllerManager::Blend / StopBlend via the engine lane's BlendFromPose, Morph; FAnimation::StartMorph) | the Fx widgets' .kfm models; the shipped .kfm have no TRANSITION lines (engine.md), so every transition takes the "no transition" defaults | pops at transitions, a transition that never finishes |
| D3D9 static import | start-up with and without DXVK's d3d9.dll beside the exe | the shader-version query or device choice disagreeing with the device the engine makes (they now ask the same d3d9) |
