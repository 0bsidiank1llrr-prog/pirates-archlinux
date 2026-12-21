# Lane: scenemodel (the SceneModel class: render/SceneModel, then render/ShipModelSetup, ShipModelParts, ...)

## u083 render/SceneModel (b97c0..bc44d), 2026-11-13

The plan called the file render/EffectManager; the range is the class the whole tree calls SceneModel (vtable 6fd14c,
0xc0 bytes, NiRefObject) and its animation class. Declared in `src/render/SceneModel.h`; `render/EffectManager.h`
now only includes it (so no includer broke). `checks/units.tsv` row: u083 render/SceneModel.

State: 45 claimed: identical 3, match 32, inlined 6, open 4, not written 0.

- Open, all inlining differences of engine inlines, explained:
  - b9f20 SceneModelAnimation(sequence, root): our compile keeps NiTArray<SceneModelNamePtr>'s constructor out of
    line; the original inlines it (hence its `vector_constructor_iterator` of the NiPointer elements).
  - bbf50 Animate: ours inlines NiPoint3::operator!= (28470), the original calls it.
  - bb500 Clone: ours inlines NiTMapBase::GetFirstPos (1065b0); the recursion shows as +FUN_004bb500.
  - bba60 kHudModel: ours inlines NiAVObject::SetTranslate(float, float, float) (2c0a0).
- Inlined (only extra callees): Draw, ShowNode, HideNode, SetAnimationTime, SetPennant (each is its own recursive
  call, which the gate cannot name the same on both sides), Register (ours calls NiTArray::SetAt, the original
  inlines it in Add).

Where things are:
- SceneModelName (c3150 / c31a0, in u087's address range): the refcounted name copy; written here. It replaces the
  provisional ShipModelName of render/ShipModelSetup.h.
- SceneModelAnimation (b9f20..ba9ff): one .kfm sequence bound to the model's nodes; text keys "PlaySound," /
  "PlayEffect," fire through ProcessTextKeys; the effect models are g_effectModels (326af4).
- Free functions: OutputObject3DRemarksF (level in EAX), FindEffectModel, Load/RemoveTextKeyEffects,
  PlayTextKeyEffect, FindAnimationTarget, ReleaseSceneModels (bb2d0), UpdateSceneModels (bb3e0, once a frame),
  NextHudModelDepth, kHudModel, FUN_004bbb80 / FUN_004bbc10 (HUD / scene draw with binary angles), UpdateShadowNodes.
  The small ones are `__declspec(noinline)`: the original keeps them out of line and /O2 would inline them.

Layout (checks/layout/SceneModel.cpp, compiles clean): 08 m_magic ('FIRE' after Reset, 'AXIS' after Register), 0c
m_createdMs, 10/14 instance pool next/prev, 18 m_pParent, 1c m_pRoot (NiNodePtr), 20 m_flags (eSceneModelFlags), 24
m_bDrawn, 25 m_bLightsScene, 28 m_time, 2c m_duration, 30 m_animation, 34/38 width/height, 3c m_shipOptions, 40/44
m_unk40/44, 48 m_sailSpread, 4c/4d m_bUnk4c/4d, 50 m_pLoading (SceneModelLoad*), 54 m_pfnOnLoaded, 58 m_pLitNode, 5c
m_lightSet, 60 m_pAnimationRoot, 64 m_spKfm (NiKFMTool), 68 m_pTrail (SwordTrail), 6c m_lightDirection, 78
m_shadowPoint, 84 m_pShadows, 88 m_pLights, 8c m_pReflective, 90 m_pShadowProjector, 94 m_parts[4], a4 m_pAnimations
(NiTPointerMap<unsigned, SceneModelAnimationPtr>), a8 m_opacity, ac m_bUnkAc, b0/b4/b8 unk, bc m_pLowDetail.

The constructors (NOTES 2026-11-13 "SceneModel"): the inline one and baa30 are one constructor (same body; LTCG
inlined it in ~58 functions and kept baa30 for 21 call sites). Both forms stay in the header with the same body:
`SceneModel(path, flags, parent, x, y, w, h, colour, u0, v0, u1, v1)` inline for the sites the original inlined,
`SceneModel(parent, path, ..., flags = SMF_BACKGROUND)` out of line (baa30) for the others. Callers that should use
the inline form (their asm stores 6fd14c and calls bdca0): 108a0, Dance (also baa30), 18dd0 PlayDanceCamera, 25ad0*,
26f50*, 29610, 2e900, 2f100, 33cf0, 3cde0, 3e550, 3ffc0*, 45410, ShowMap, 4a4e0, ShowVillainQuestSummary, 4f150,
4fa40, UnkOnDesertIsland, 50cf0, PlayFoundPersonAnimationAndUpdateState, 52890, 53030, 53a20, 54af0, 55ca0, 56b20*,
57190*, 5c270, 6baa0, 6ee50, DoShipBattleCore*, 80a80, 820e0, 82200, 82560, 826a0, 82830, 82a00, 82ca0, 85380*,
86990*, SneakAroundTown*, 923b0, 96650, 97430, b6070, b6f60, bdd90, c5d60, BenchmarkSystem, d5bd0,
InteractWithShipwright, da1e0, f0560 (* also calls baa30 elsewhere: pick per site). PlayDanceCamera, DoShipBattleCore
and BuildTownCardScene are the ones the gate currently shows open for it.

The engine's added virtual: Animate (bbf50) calls it through `UpdateDownwardPassVisible` (render/EngineExtras.h) unless
SMF_UPDATE_CULLED (0x8000) is set, when it calls UpdateDownwardPass.

Renames across the tree (exact textual): `SetUnk8000` -> `SetUpdateCulled` (dance/Dance.cpp, menu/IntroScene.cpp,
scene/MaroonAndPrison.cpp); `m_bUnk25` -> `m_bLightsScene` (battle/ShipBattleCore.cpp, sneak/SneakDraw.cpp);
`g_unkHudModelVariant` -> `g_hudModelCount` (battle/ShipBattleCore.cpp, menu/PauseMenu.cpp, platform/WinMain.cpp,
game/GameState.cpp, input/Input.cpp, game/GameGlobals.h, input/Input.h); `m_pUnkEffect` -> `m_pTrail` (no users);
`instance_pool` -> GetFreeInstance, `draw_call` -> Draw, FUN_ placeholders of the range -> the names above.

Header changes outside my own: game/GameGlobals.h (g_shipExplosionSizes 3262ec; g_hudModelCount comment);
render/ShipModelSetup.h (ShipModelName removed for SceneModelName; FUN_004be140 gains the animation argument,
default 0 for Dance; bc450 / bd7a0 / bd880 / bdaa0 / bdbc0 now members); render/ShipModelParts.h (bf130 / bf320 /
c0940 / c0a40 members; bf420, c0570, c0680, c0740 typed); render/HudDraw.h (afae0, b0a90 typed); render/Renderer.h
(500b50 typed); render/BackgroundObjects.h (c3000 typed); render/FTrail.h (~SwordTrail 50f1e0); render/FShadowManager.h
(SceneModelShadow, m_pShadows at +0x20); terrain/FLandscape.h (ShadowProjector 110e60 / 110ed0 / 111610);
quest/TreasureMaps.h (AdvancedLighting::m_pReflectiveLists, RemoveReflectiveList 959b0); town/TownScene.h (88880
typed); ui/FxDragAndDrop.h (50d2f0 is ~SceneModelShadow); render/TimedEffects.h (RemoveTimedEffectsPlaying
__forceinline: the original inlines it in Unload). buildcheck over the tree: clean except render/GameCamera.cpp
(another worker's, GameCamera defined twice).

Forwarders left (TODO(handoff)) in render/SceneModel.h: FUN_004bb2d0 (platform/WinMain.cpp), FUN_004bb3e0
(platform/MovieAndGamepad.cpp), FUN_004baaa0 x2, FUN_004bc0d0, kHudModel(int, ...), SceneModel::FUN_004bc950.

Engine / library code in the range: none; the template instantiations the bodies call are mapped in
checks/names/u083.tsv (106550 / 1065b0 / 1065e0 / ed8f0 / c2510 / 124e90 / 11bfc0 NiTMapBase, fd880 / c2470
AddFirstEmpty, f5670 SetSize, 181300 / c26f0 SetAt, c2410 / c2380 constructors, 11ac30 NiPointer<NiNode>::operator=).

Bugs: none fixed. Oddities left alone: PlayTextKeyEffect passes radian Euler angles cast to int (X, Z, Y) to
AddTimedEffect (NOTES); a one-character effect or node name is rejected by its trimming; the animation copy
constructor leaves m_cycleType unset; GetFreeInstance on a NULL model uses an uninitialised `last` (as the original);
ReleaseSceneModels calls Unload on a NULL model of a pending load.

Unsure names: checks/provisional_names.tsv (rows for SceneModel's unk members, SMF_UNK*, m_pReflective, m_parts,
SceneModelLoad, SceneModelShadow, ShadowProjector, g_endOfStaticData, g_shipExplosionSizes, the u084 members).

Next in this lane: **u084 render/ShipModelSetup is not started** (37 functions, bc450..be6c0). First Load (bdca0:
this ECX, path EAX, flags EBX; dispatches on the extension .KFM -> be0c0, .NIF -> bdfc0, .DDS / .TGA / .PCX / none ->
be3f0, else bde20), then the members already declared in SceneModel.h (FindShadowCasters bd880, SetUpTrail bdbc0,
QueueShadows bdaa0, SetModelLightDirection bd700, BlendShadowDirection bd7a0, FUN_004bc450, LoadAnimations be140,
the ship setters bc740..bcd30), DressPlayerModel bcd90. Then u085 ShipModelParts (SetUpdateCulled c0870, SetUnk4000
c0940, SetLitNode / ClearLitNode, c0740 the lights) and the pedia-range helpers c3150 (done here) / c30a0.

## u084 render/SceneModelSetup (bc450..be9bf), 2026-11-13

File: `src/render/SceneModelSetup.cpp` / `.h` (the plan's render/ShipModelSetup: the range is setting scene models
up, not only ships). `render/ShipModelSetup.h` now only includes it (14 includers, most in lanes in progress).
`checks/units.tsv` u084 -> render/SceneModelSetup. Members stay declared in `render/SceneModel.h`.

State: 39 claimed (the 37 of the range, c30a0 from u087's range, and bc210 HideNode moved here from SceneModel.cpp):
identical 0, match 23, inlined 15, open 1, not written 0.

- Open: be3f0 LoadQuad: the original inlines NiTexturingProperty::SetBaseFilterMode (and calls Map() / NiTArray::SetAt
  out of line inside it); ours calls the out-of-line copy (4aad20). Inlining only.
- Inlined (extra callees only): the members whose body is now in render/SceneModel.h because the original inlines
  them at most sites (HideNode, SetFlagTexture, SetCrewNation, SetHullNation, SetPennantNation: the out-of-line copy is
  emitted here by their own recursion, which the gate cannot name the same on both sides) and the other recursive
  members (SetWarColours, ApplyShipOptions, SetCopperPlating, SetCottonSails, SetSailEmblems, SetShipNation, SetUnk4c,
  SetZRotation, FindShadowCasters, AddShadows).

Names (checks/names/u084.tsv): SetWarColours (bc450), ApplyShipOptions (bc5c0), SetShipNation (bc7e0, this in ESI,
code in EDI), SetCrewNation / SetHullNation / SetPennantNation / SetSailEmblems (bc990..bca20), ShowRopes (bcb20),
TurnSailsWithMainSail (bcc10), DressPlayerInRags (bd520), SetQuadColour / SetQuadTexture (bd600 / bd640), AddShadows
(bd940), RemoveShadow (bdb30), RemoveTrail (bdc40), SetLowDetailModel (bdd90), LoadText (bde20: any path that is not
.nif/.kfm/.dds/.tga/.pcx is drawn as text), OnBackgroundLoaded (bdf20), LoadNifFile (bdfc0), LoadKfmFile (be0c0),
LoadAnimations (be140: count, then that many event codes as varargs; 0 = all and drop the .kfm), LoadQuad (be3f0),
FShadowManager::RemoveShadow (c30a0). Fields: +40 m_hullDamage (damage / 20), +44 m_sailDamage (damage / 6 * 6),
+4d m_bRopesHidden. New flags: SMF_WAR_COLOURS (4) / SMF_PEACE_COLOURS (8), SMF_LOAD_ANIMATIONS (0x10000); ship
options SHIP_OPTION_COPPER / _COTTON. +4c (m_bUnk4c) goes to FUN_004c03c0, which then calls c0120 (u085): name it
there. +ac..b8 are SetOpacity's (c2200, u086).

u085 functions named and typed from their callers and entry code (render/ShipModelParts.h; bodies not written):
MatchName bf440, FindObject bf690, ReplaceTexture bf760 (forwarder FUN_004bf760 kept), SetPennantRotation bf8c0,
SetFlagPivotRotation bf940, SetFlagNodeTexture bf9c0, SetNationTexture bfaf0, SetDecalNationTexture bfbf0,
ShowRopeGeometry bfce0; typed: bfdd0, c0240, c03c0, c0480.

Header changes outside my own: render/SceneModel.h (members, flags, the fields above, SceneModelLoad's inline
constructor + g_sceneModelLoadCount 4cabfc, includes render/ShipModelParts.h; kHudModel(int) and FUN_004baaa0(int)
forwarders dropped: no callers); render/ShipModelParts.h; render/FShadowManager.h (SceneModelShadow constructor 10d070,
m_unk04; FShadowManager::RemoveShadow); render/FTrail.h (SwordTrail constructor 10ee00, m_pTop / m_pBottom at
0x1c / 0x20; FUN_0050ee00 removed); game/GameGlobals.h (g_headAgeNames 3272a8, g_rankOutfitNames 3272b4);
render/TimedEffects.h (FUN_004ab380 forwarder removed, no callers). buildcheck: clean except files already broken by
others (sailing/SailingRender.cpp: SpyGlass members; town/Tavern.cpp: FUN_004ae210; ui/MapScreen.cpp,
game/CityEconomy.cpp, platform/MovieAndGamepad.cpp: FFont / HudDraw changes).

render/SceneModel.cpp changes: ApplyLoadFlags uses SetWarColours / SetShipNation, GetAnimation LoadAnimations,
SetPennant LoadNif, GetRoot PollBackgroundLoads, Unload `g_pSceneModelLoads->Remove` (names row 100b50); Reset / Clone
the field names. PlayTextKeyEffect and ReleaseSceneModels: PIRATES_BUGFIX (below). Gate: 44 claimed, identical 3,
match 32, inlined 5, open 4 (the four of u083's list).

Forwarders left (TODO(handoff)): SceneModel::FUN_004bc950, FUN_004bcc10 (battle/ShipBattleCore.cpp,
scene/MaroonAndPrison.cpp); FUN_004bc7e0, FUN_004bc9c0, FUN_004bd520, FUN_004bd600 / FUN_004bd640, FUN_004be140
(render/SceneModelSetup.h, for battle/, sailing/, scene/, town/, quest/, render/TimedEffects.cpp, dance/);
FUN_004bf760 (render/ShipModelParts.h); in SceneModel.h FUN_004bb2d0 (platform/WinMain.cpp), FUN_004bb3e0
(platform/MovieAndGamepad.cpp), FUN_004baaa0(SceneModel*) (town/TownGossip.cpp), FUN_004bc0d0 (game/CityEconomy.cpp:
UnkAddNodesToEffects takes the models as int; the file was being edited, left).

The inline constructor at call sites: every file that constructs SceneModels outside this lane (battle, dance, duel,
land, menu, pedia, quest, sailing, scene, sneak, town, ui, render/HudDraw.cpp, render/TimedEffects.cpp) belongs to a
lane with a unit in progress, so none was switched. In this lane's files the sites already use the inline form.

Engine calls to functions Gamebryo 1.2.2 does not have (for the port): NiKFMTool::StreamFile (be10d, LoadKfmFile:
reads the .kfm; 1.2.2 LoadFile), NiKFMTool::GetEventCodes (be1e4, LoadAnimations: every event code of the .kfm; 1.2.2
GetSequenceIDs). Also changed in 1.2.2, not out-of-line calls: GetName / GetFilename(code, &file, &index) (be2c4 /
be2de: the sequence's name and .kf file with its index; 1.2.2 GetSequence(id)->GetName() / GetFilename()),
GetDefaultPaths / GetDefaultKFPath / GetDefaultNIFPath (inline field reads in LoadAnimations' remarks; gone in 1.2.2),
the NiKFMTool(bool) constructor (1.2.2 takes a base path). No call to the added virtual (+0x4c).

Engine / library code in the range: none. Out-of-line engine inlines it calls: c2fc0 NiTexturingProperty::SetDetailMap
(u086's range), 4aad70 SetBaseTexture, 4aacc0 SetBaseClampMode, 4aade0 Map::SetTexture (named
NSBPass::SetUserDefinedDataSet by the facts: folded), 4aac50 the property list's AddHead.

Bugs fixed under PIRATES_BUGFIX (NOTES 2026-11-13 "scenemodel lane (u084)"): PlayTextKeyEffect's angles (b9c20:
radians cast to int, X Z Y; now binary angles Z X Y: text-key effects now turn with their node), Load's extension read
before a path shorter than 4 (bdca0), ApplyShipOptions' strcat on an uninitialised buffer (bc5c0), ReleaseSceneModels'
Unload on a NULL model (bb2d0). The ab380 call itself was right (the lead's report: checked against ab380 / ab290).
Oddities left: in NOTES.

Next in this lane: u085 render/ShipModelParts (46 functions, be9c0..c1480): the helpers above are declared; write
their bodies (bf440 MatchName first: a dozen callers), settle +4c through c03c0 / c0120, then u086.

## u085 render/ShipModelParts (be9c0..c1480) and u086 (c1480..c3097), 2026-11-13

The range is three things, so four files (`checks/units.tsv`: u085 render/ShipModelParts, u086 render/ModelCollision):
- `render/SceneModelParts.cpp`: SceneModel's members of both ranges (the class's third file; declared in
  render/SceneModel.h) and SceneModelLoad's two virtuals.
- `render/ShipModelParts.cpp` / `.h`: the walks over a model's scene graph by name or texture file (flags, pennant,
  sails, hull colours and damage, ropes, lights, particles, hash sizes) plus c27a0 / c2810.
- `render/ModelNodes.cpp` / `.h` (new): effects and .nif models at a model's named nodes, node positions.
- `render/ModelCollision.cpp` / `.h` (new): SetCollisionBox, ShowBoundingBox, ModelsCollide.
- `render/BackgroundObjects.h` is now a shim (includes the two headers above) declaring only what is not written.

State, u085: 46 claimed: identical 0, match 19, inlined 22, inlined+ 1, open 4, not written 0.
- Open, all inlining or naming: CollectLights bf320 and SortParts bf130 (the original inlines NiTArray::Add's SetAt
  / SetSize; ours calls the out-of-line ones, named after other instantiations); EmptyNode c0e60 (the original inlines
  RemoveTrail bdc40 and RemoveTimedEffectsAttachedTo ab1c0); DrawQuad be9c0 and SetQuadColours c0480 match apart from
  the recursion name. RebindAnimations c0c60 is inlined+ (GetFirstPos inlined in ours).
State, u086: 8 claimed (ShowBoundingBox c1480 inlined+, ModelsCollide c1a50 match, SetMaterialAlpha c2120 inlined,
SetOpacity c2200 inlined, SetEmittanceRecursive c27a0 inlined, SetAlphaTestReference c2810 inlined,
SceneModelLoad::~SceneModelLoad c2ea0 match, SceneModelLoad::Unk00 c2e80 identical).
- **Not written:** c1ac0 FUN_004c1ac0 (1626 bytes, the land battle's projected texture: "ProjectedPlane", a
  terrain-following strip from the LandscapeManager at 72cd78 and the table 726248, a texture transform): it needs the
  terrain lane's LandscapeManager layout (u104 in progress); its helpers c2cd0 (NiTextureTransform::SetTranslate out of
  line), c2d20 (the base map's texture transform, engine inline out of line) and c2d70 (FindTerrainAt with float x, y)
  go with it. Its state is SceneModel +ac / +b0 / +b4 (named m_bProjected / m_projectedX / m_projectedY from its
  entry); +b8 (m_unkB8, -1 on Reset) is not read anywhere in the range.
- Left to the fx lane: c2f00, c2f70 and c3000 (the sword trail's list, g_pUnkNodeList: c3000 detaches the trail's
  geometry from the list's node and removes the trail from the list's array, RemoveAtAndFill after a search up to the
  array's allocated size).
- Engine / library code in u086's range, not transcribed: c2380 NiTPointerMap<unsigned, SceneModelAnimationPtr>
  constructor, c23d0 its deleting destructor, c2470 NiTArray<NiAVObject*>::AddFirstEmpty, c24e0
  NiPointer<SceneModel>::operator=, c2510 NiTMapBase::SetAt, c26f0 NiTArray<NiPointer<..>>::SetAt, c2770
  NiTPointerList::RemoveHead, c2600 / c28b0 / c28f0 / c2930 / c2950 / c29b0 / c29f0 / c2b60 map destructors, c2980 /
  c2a30 / c2a60 / c2a90 / c2ac0 NiTArray deleting destructors (vtables 30d13c, 30d048, 311680, 30d028, 30d024), c2af0 /
  c2b10 an NiTObjectArray of smart pointers (NiControllerSequence's), c2970 a 7-byte `*this = 0`, c2e10 ShaderMap's
  deleting destructor, c2e40 the background load base class's deleting destructor (vtable 30d01c, releases +8),
  c2fc0 NiTexturingProperty::SetDetailMap (ESI).

Names (checks/names/u085.tsv, u086.tsv): as the claims; fields +4c m_bHullShader (was m_bUnk4c), +8c m_pSails (was
m_pReflective), +ac/b0/b4 above; flags SMF_RESET_PARTICLES (2), SMF_LOCAL_PARTICLES (0x4000), SMF_COPY_GEOMETRY
(0x20000); SetUnk4000 -> SetLocalParticles, SetUnk4c -> SetHullShader. The layout check (checks/layout/SceneModel.cpp)
has every field named except +b8 and the flag 0x40000.

Register arguments (read from the listing, the reason for each signature): MatchName name EAX / pattern EDI;
SetFlagNodeTexture object EAX; Set(Decal)NationTexture object ECX, pattern EAX; ShowHullDamage step EAX;
SetQuadColours object EDI; SetLitNode this ESI / node EBX; ClearLitNode this EDI / node EBX; SetZBuffer this EDI;
PlayEffectAtNode model EAX, name ECX, effect EBX (stack: duration, size, rate); AttachEffectToNode model EAX, name ECX,
effect EDX; AttachNifAtNode path EDI; AttachAtNode node EAX; GetNodePosition model ESI, result EBX;
AttachEffectToDummies effect EBX (stack: model, name, size, sound); RemoveEffectFromDummies effect EAX;
FindDummyEffect name EAX, index ECX, effect EDX; SetDummyEffectsState name EBX (stack: model, effect, state);
SetCollisionBox extents EAX, centre EBX. Callers in free files were checked against these orders.

Header changes outside the lane's: render/EngineExtras.h (NiCollisionDataAccess: SetPrecacheAttributes is protected
in the SDK), quest/TreasureMaps.h (comment), render/BackgroundObjects.h (rewritten). Call sites updated (free files):
battle/BattleShipMotion.cpp, battle/ShipBattleCore.cpp, dance/Dance.cpp, duel/Duel.cpp, menu/IntroScene.cpp,
quest/VillainQuests.cpp, land/LandBattleScene.cpp, sneak/SneakAroundTown.cpp, ui/CareerScreen.cpp,
platform/WinMain.cpp, platform/MovieAndGamepad.cpp.

Forwarders dropped: FUN_004bb2d0, FUN_004bb3e0, FUN_004bc0d0, SceneModel::FUN_004bcc10, FUN_004be140, FUN_004bc9c0,
the free FUN_004beee0 / FUN_004bef50 declarations. Left (TODO(handoff)): SceneModel::SetUnk4000 (ui/RetirementScreen),
SetUnk4c (sailing/FleetAndLandmarks, scene/MaroonAndPrison, town/TradeScreen), FUN_004bc950 (scene/MaroonAndPrison,
town/TownMenu), FUN_004beee0 / FUN_004bef50 (game/CityEconomy), FUN_004bed70 (scene/), FUN_004baaa0 (town/TownGossip),
FUN_004bf760 (town/TownMenu), FUN_004c1000 (sailing/MapShips, duel/DuelSetup, scene/), FUN_004c1080 / 1150 / 12a0
(scene/), FUN_004c1210 (town/TownGossip); in SceneModelSetup.h FUN_004bd520 (render/HudDraw), FUN_004bd600 / 640
(render/TimedEffects), FUN_004bc7e0 (battle, quest and others: the calls span lines).

The added engine virtual: not called in either range. Engine functions 1.2.2 lacks: none new (NiCollisionGroup,
NiBoxBV, NiLines, NiCollisionData are in 1.2.2). Neither SetOpacity nor the collision code touches
NiGeometryBufferData or the renderer.

Bugs fixed under PIRATES_BUGFIX (NOTES 2026-11-13 "scenemodel lane (u085)"): PlayEffectAtNode's radian angles (now
binary angles, Z X Y as before: **changes looks**, the duel's sword-hit effects turn with their node; agrees with
PlayTextKeyEffect's fix; the fx lane's tag handler is not written yet, nothing to compare), MergeParts skipping every
other part (may change what a sinking ship's part lists hold; nothing reads them yet), SortParts' layer 4..9 past
m_parts, MatchName's suffix read before the name, SetOpacity clamping the 0..1 opacity at 100 (now 1; only percentages
over 100 change), ShowBoundingBox reading the model as the box when the root has none (unreachable from its only
caller).

Next in this lane: c1ac0 (with the terrain lane's LandscapeManager), then the forwarders above as their files free up.

## u086 rest: c1ac0 DrawProjected, the sword trails' list, +b8 / 0x40000, 2026-11-13

State: 6 written and claimed: c1ac0 SceneModel::DrawProjected (render/SceneModelParts.cpp) open, inlining only; in
render/FTrail.cpp FTrail::Start c2f70 match, TrailList::Add c2f00 match, Remove c3000 match, and from u122's range
the TrailList constructor 113f40 match and Update 113fe0 match. Not written: none.

- DrawProjected open: the original calls engine inlines out of line (NiPointer::operator= c24e0, NiObject::DynamicCast,
  NiTextureTransform SetTranslate / SetRotate / SetScale, SetCenter c2cd0, SetBaseTextureTransform c2d20) and
  FindTerrainAt(int, int, int) c2d70; ours inlines them. The table and float constants show under our names. Same calls
  otherwise (GetFreeInstance(true), Attach(100), GetObjectByName, LoadInterfaceTexture, SetBaseTexture, GetHeight,
  UpdateProperties).
- Edges: c2cd0 / c2d20 engine inlines (names rows), c2d70 is the new inline LandscapeManager::FindTerrainAt(int first,
  int x, int y) in terrain/LandscapeConfig.h (no claim). 114060 the trail array's deleting destructor (engine).
  checks/units.tsv has the note.

Names: DrawProjected (was FUN_004c1ac0; `this` = the model, force in AL); TrailList / g_pTrailList (was UnkNodeList /
g_pUnkNodeList, moved out of terrain/FLandscapeCells.h into render/FTrail.h); FTrail::Start; g_pLandscapeManager
(was g_pUnkCameraController, renamed across src/, 31 files); SceneModel::m_unusedB8 (was m_unkB8: Reset's -1 is the
only access, every other +0xb8 read in the corpora is another type); SMF_NO_SORTER (was SMF_UNK40000:
LoadCharacterModel sets it for a background load, ApplyLoadFlags then calls SetNoSorterAll(root, true)).

render/BackgroundObjects.h is deleted; its includers include render/ShipModelParts.h / render/ModelCollision.h for
what they use (battle/ShipBattleCore, duel/Duel, land/LandBattleDraw, land/LandBattleScene, pedia/PediaPages,
quest/VillainQuests, render/SceneModel, render/SceneModelSetup, render/WaterSparkle, sailing/MapShots,
town/TradeScreen). Call sites updated: land/LandBattleScene, land/LandBattleDraw (DrawProjected), duel/Duel (Start,
Add), render/SceneModel and render/SceneModelSetup (Remove), render/FrameRender (Update, m_spNode), platform/WinMain
(new / delete TrailList). buildcheck: render/FTrail.h, render/SceneModel.h, terrain/LandscapeConfig.h,
terrain/FLandscapeCells.h, game/GameGlobals.h: 151 files, 0 fail. checks/layout/SceneModel.cpp compiles (FTrail for
SwordTrail, m_unused04 for SceneModelShadow's renamed field, the flag); checks/layout/FTrail.cpp has TrailList.
checks/layout/Terrain.cpp does not compile (m_bUnkCD, FLandscape::m_unk10 renamed by the terrain lane; left to it).

Bug fixed under PIRATES_BUGFIX (NOTES 2026-11-13 "scenemodel lane, the projected texture"): DrawProjected indexes the
terrains at -1 when none holds (x, y); now draws nothing there. No visible change expected. Oddities left (NOTES): a
texture that fails to load leaves a NaN texture centre; 81 vertices are written without checking the plane's count;
TrailList::Update skips the trail moved into a removed slot for one frame.

No call to the added engine virtual; NiNode::AttachChild / DetachChild are called at +0x70 / +0x74 (the facts name
those slots). Engine functions 1.2.2 lacks: none.

Next in this lane: the forwarders listed above as their files free up; SceneModelLoad::Unk00 (c2e80) still has a
placeholder name.
