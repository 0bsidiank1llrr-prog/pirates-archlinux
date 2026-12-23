# Lane: sneak (handoff)

The town sneaking mini-game: the town map, the player sneaking through it, the guards, the townspeople, and
SneakAroundTown (u063) with its loop (u064) that set it up and draw it.

## u061 + u062, 2026-11-13 (wave 3)

Files: `src/sneak/SneakState.h` (the lane header: every shared type and global), `src/sneak/SneakSupport.h/.cpp`
(u061's sneak functions), `src/sneak/SneakDemo.h/.cpp` (u062), `src/render/CameraOrbit.h/.cpp` (the head of u061's
range, which is not sneak code). Claims `checks/claims/SneakSupport.tsv`, `SneakDemo.tsv`, `CameraOrbit.tsv`; names
`checks/names/u061.tsv`, `u062.tsv`.

State: 8 functions written, 0 identical, 1 match, 2 inlined, 5 open, 0 not written.

- 89360 OrbitCamera, 893d0 OrbitCameraAlt: open on `+0x40000000` only: the original adds the quarter turn to a
  register argument with LEA, ours to a stack argument with ADD.
- 89440 StepTurnRate: inlined (Sign).
- 89940 FloodSneakMap: inlined (the tool names the recursive call FUN_00489940 on one side only).
- 894d0 GenerateSneakMap: open on `-0xffffffe8` only, the start of an induction variable (y - 24) the compiler made
  in the original; the source loops y from 0 like the first loop.
- 899f0 UpdateSneakTownspeople: open on the inlined animation length (the original inlines
  `SceneModel::GetAnimationKeyTimeMs(anim, NULL)`: GetAnimation + `m_duration * 1000` + ftol; ours calls it), the loop
  bound as a byte offset (0x1c00) and an AND immediate on a memory operand.
- 89e70 UpdateSneakPlayerAndGuards: open on inlining (GetAnimationKeyTimeMs, GetRoughDistanceFromComponents, rand1,
  Sign) and on constants that are immediates on memory operands in one image and on registers in the other (0x202,
  0x400, -1500, -1050, the half-degree turn step, which Ghidra also reads as FUN_005b05b0). Call sequence checked
  against the original's. The player and the guard parts are `__forceinline` helpers of the one function.
- 8c0e0 RunSneakDemo: match.

### Edges

- 89360-894c8 (three functions) are camera / turning helpers called from Dance, Duel, battle, sailing and the town
  scene: moved to the new `render/CameraOrbit`. **Lead: in `checks/units.tsv`, 89360-894d0 -> render/CameraOrbit.**
- u062 (8c0e0) is a test entry ("Escape From Cartagena Prison!", difficulty picks sneaking in or out), no callers:
  written as `sneak/SneakDemo`; the provisional `src/sneak/SneakHostage.h` is deleted (nobody included it). **Lead:
  u062 -> sneak/SneakDemo.**
- u061's sneak part (894d0-8c0d5) is complete: map generator, flood fill, townspeople update, player + guards update.

### Header changes outside my own

- `render/EffectManager.h`: `SceneModel::GetAnimationKeyTimeMs(int animation, const char* textKey)` (bc160; ECX
  model, EAX animation, EDI key name, 0 at every call here) replaces `FUN_004bc160`.
- `render/SceneLighting.h`: FUN_004ad0c0 / FUN_004ad3d0 prototypes (x, y, z, three angles, fov; void).
- `town/TownScene.h`: UnkAudio1 is `(int soundId, NiPoint3 position, int, int, int, int, int, float gain, int)`: the
  position goes on the stack as a 12-byte record, like FUN_00488b00 beside it.
- `audio/AudioControl.h`: FUN_004a49c0 returns bool (the caller tests AL).
- buildcheck over those headers: only game/CityEconomy, CityQueries, EventLog, GameState, SaveGame, ShipSpawn fail,
  all with the consolidation's String / stringp errors, none touching these declarations.
- No forwarders. No "For <file>" blocks were needed: input/Input.h (GetInputAxis, INPUT_AXIS_X / Y, GPAD_*) and
  platform/MovieAndGamepad.h (g_activeGamepadPort, 4c84dc) already had what I needed.
- No virtual calls on scene objects in this unit (db0a0 not involved). No engine or library code in the range.

### Bugs and oddities (nothing under PIRATES_BUGFIX)

- FloodSneakMap and the guard and townsperson movement read the map before their bounds checks, and the player's
  blocked-move test reads cell y = -1 or a row off the map at the edges: reads only, left alone.
- The player's turn animations (g_sneakAnimPlayerTurnLeft / Right) add 2 or 6 "mod 8" to the player's heading, which
  is a full 32-bit angle; nothing in u061/u063 starts those animations for the player, so it looks dead.
- An arresting guard gets a full heading in its direction field (SneakActor::heading, an eDirection for guards); the
  arrest path returns before anything indexes the direction tables with it in u061. Check u064's drawing.
- A guard's suspicious flag toggles: set at random when clear, cleared when set. Looks deliberate.
- The knocked-out and coming-to animations are ids 401 and 402, which the guard model does not have: their length is
  0, so the timing is the -1050 ms start alone.

### Names I am unsure of

In `checks/provisional_names.tsv`: OrbitCameraAlt and the camera angle names, g_sneakAnimGuardUnkA/B and
g_sneakAnimPlayerUnkC (only u063 sets them), g_sneakUnkReset, g_sneakStalking / g_sneakStalkSwing,
g_sneakAlertMusic, SneakActor.homeX/Y, the knock-out flags, SNEAK_COST_CLIMBABLE, the townsperson animation enum,
GetAnimationKeyTimeMs.

### For the workers on SneakAroundTown (u063) and the sneak loop (u064)

Include `sneak/SneakSupport.h` (it includes `sneak/SneakState.h`). Every global below has its rva in
`checks/names/u061.tsv`. Maps are `[x][y]`, 48 x 48; positions are thousandths of a cell, `SneakCell(pos)` the cell.

- `g_sneakActors[32]` (4c23c0, 0x44 each): [0] the player, [1..31] guards, [8] also the alarm guard placed at the
  mansion door when an alert starts. u063's `piVar19[-3]` / `[-2]` / `[9]` / `[10]` etc. are `active`, `x`,
  `animation`, `animationTime`; `DAT_008c23cc/d0` are `cellX/cellY`. The 0x220-dword clear is `sizeof(g_sneakActors)`.
- `g_sneakTownspeople[128]` (4c06d8, 0x38); u064 draws them with `g_sneakTownspersonModels[type]` (4c2c40, 8 entries,
  ending at 4c2c60). 4c2c60 / 64 / 68 (light rig, Ground.nif, columnfire.nif) are u063's, not named yet.
- Models: `g_sneakPlayerModel` (4c2cf0, pc_sneak_base / rags), `g_sneakGuardModels[32]` (4c2c70; [0] loaded by
  nation, [1..31] copies made with FUN_004bb500). Animation ids: the 21 globals 4c22d8-4c2328 plus 326094/98/9c, all
  named in SneakState.h; u063 sets them in two sets by g_unkSneak1. `g_sneakIdleStart/Loop/EndLength` (4c23b8 / b4 /
  b0) are the player's animations 3 / 21 / 4 lengths (`SPA_IDLE_START`, `SPA_IDLE`, `SPA_IDLE_END`); 4c23bc is
  `g_sneakIdleTime`. u063's `FUN_004bc0d0(n, model); __ftol2()` pairs are
  `model->GetAnimationKeyTimeMs(n, NULL)`.
- Map state: `g_sneakMap` (4c63a0: 0 outside, 1 street, 4 building), `g_sneakPatrolCost` (4c2d98, int: u063's
  rand() % 10 + 10 fill; u064 writes 99999 hiding places and 1s), `g_sneakReached` (4c5a98: flood marks; u063 places
  guards only where set), `g_sneakCrowd` (4c5198: townspeople, or u064's torch flicker). u063 calls GenerateSneakMap,
  clears g_sneakReached, sets `g_sneakFloodLimit = -1` and floods from (25, 25), then per frame
  UpdateSneakPlayerAndGuards and UpdateSneakTownspeople unless GF_UnkPaused.
- Places: `g_sneakMansionCellX/Y` (22, 19: the door; u063's literal 22000 / 0x4c2c test is the same cell),
  `g_sneakTavernCellX/Y` (27, 30), `g_sneakExitX/Y` (4c2d14 / 10: the nearest way out; u063 ends the game there) and
  the exit marker (4c2d00 / 2cfc, fade 4c2cf8).
- Alert: `g_sneakAlert` (4c06cc; u063's "> 1000: dragged off to prison" is SNEAK_ALERT_CAUGHT), `g_sneakSpottedTime`
  (4c06d0), `g_sneakCaughtTime` (4c2d04), `g_sneakFrame` (4c2d28, u063 starts it at 10).
- Camera: `g_sneakCameraDistance` (4c2d30), `g_sneakCameraYaw` (4cab10), `g_sneakStalking` (4cab1c),
  `g_sneakStalkSwing` (4cab28). 85a134 / 85a138 (camera target y / x) and 4c2d2c / 34 / 38 / 3c (camera turn rates
  and heading, stepped with StepTurnRate) are u064's to name. OrbitCamera is in render/CameraOrbit.h.
- 4c2334-4c23ac (31 ints) is an audio table (FUN_004a44e0 fills it from the player's cell; FUN_004a49c0 counts it),
  not part of SneakState.

Next in the lane: u063 SneakAroundTown, then u064 (the loop, which draws all of the above).

## u063, 2026-11-13 (wave 3)

Files: `src/sneak/SneakAroundTown.h/.cpp` (u063); `src/sneak/SneakDraw.h` (u064's header, DrawSneakTown declared;
the provisional `SneakLoop.h` is deleted, nobody included it). Claims `checks/claims/SneakAroundTown.tsv`, names
`checks/names/u063.tsv`. **Lead: in `checks/units.tsv`, u064 -> sneak/SneakDraw.**

State: 1 function written: 0 identical, 0 match, 0 inlined, 1 open, 0 not written. u064 not started.

- 8c160 SneakAroundTown: open on inlining only: the original inlines FloodSneakMap(25, 25, 5) one level,
  GetElapsedTimeMs, GetInput, AudioManager::Pause / Resume (the AudioCommand copy and Post), Water::Show,
  GetRoughDistanceFromComponents and SafeGetAxisAlignedDistance (the halving loop round GetAxisAlignedDistance);
  ours calls them. Calls, constants and globals otherwise agree. The register arguments are read from the asm:
  Water::Hide (EAX), the crewman models (ECX -1, EDX the node), FUN_004a44e0 (EAX model, ECX x), the SneakShadows
  calls, SceneModel::GetAnimation (ECX, EAX).

### Header changes outside my own

- `render/SneakLighting.h`: class SneakShadows (size 0x2f4, m_bEnabled at +0x24c) with SetLightLevels (db9a0),
  AddStaticModel (dc190), ClearFrameLists (dcbf0), Enable (dccd0); `g_pSneakShadows` (4cac58).
- `render/FShadowManager.h`: `FShadowManager::SetShadowColor(NiColorA)` (10b690), `m_shadowColor` at +0x10.
- `render/ShipModelSetup.h`: bd700 is `SetModelLightDirection(SceneModel*, NiPoint3)`.
- `audio/AudioControl.h`: `void FUN_004a44e0(SceneModel* playerModel, int cellX, int cellY)`.
- `game/GameGlobals.h`: g_cameraTargetX / Y (45a138 / 45a134), moved there from SneakState.h's block.
- buildcheck over all of these: clean but for game/EventLog.cpp, which fails in ui/FxWidgets.h (FUN_00506040), not
  mine. No forwarders left. No scene-object virtual calls (db0a0 not involved); no engine code in the range.

### Bugs (NOTES 2026-11-13, sneak)

- Fixed under PIRATES_BUGFIX in SneakSupport.cpp: the knock-out loop's patrol-cost write past the map's west edge
  (overwrites model pointers); the map / patrol-cost reads off the map in FloodSneakMap, the player's move, slide,
  climb, hide and unhide tests, the guards' ahead and random-turn tests and line of sight, and the alert's
  hiding-place test (`SneakMapAt` / `SneakPatrolCostAt`: off the map is outside).
- Not fixed: the arresting guard's heading (nothing reads it afterwards, u064 included). The townspeople's moves
  read before a bounds test too, but no townsperson is ever created in u061-u064.
- Oddities left: the test town's prison picture is dead code; sneak.ini's three mods are uninitialised locals.

### For the worker on u064 (8f160, DrawSneakTown)

- One 9 KB function; mode is always 1 (`a3`: guards drawn only when mode < 2, other tests `!= 1`, `== 0`).
- 4c2d2c..4c2d40: distance rate (named), camera heading rate (2d34), camera heading (2d38, named), camera target
  rates y / x (2d3c / 2d40); g_cameraTargetX / Y in GameGlobals. 726090 and 8ed5b8 are draw globals of u064's.
- g_sneakTownModels is indexed [STM_TALL_HOUSE + variant] / [STM_HOUSE + variant] with variant 0 or
  SNEAK_HOUSE_VARIANT_B; g_sneakCourtyardModel / g_sneakChurchModel alternate by cell. SneakShadows' arrays at
  +0x1d0 / +0x1e8 / +0x200 / +0x218 are NiTArrays u064 appends to (struct2_4C3730), +0x230 the ground, +0x234 the
  player: add them to the class.
- draw_call is FUN_004bbc10-like: identify from the asm.

## u064, 2026-11-13 (wave 3)

Files: `src/sneak/SneakDraw.h/.cpp` (DrawSneakTown and its file-static helpers, all `__forceinline` parts of the one
function). Claims `checks/claims/SneakDraw.tsv`, names `checks/names/u064.tsv`. `checks/units.tsv`: u064 is
`sneak/SneakDraw` (set). Added to `pirates.vcxproj`.

State: 1 function written, the whole of 8f160..914da: 0 identical, 0 match, 0 inlined, 1 open, 0 not written.

- 8f160 DrawSneakTown: open on inlining and constant forms only. The original inlines SafeGetAxisAlignedDistance
  (the halving loop round GetAxisAlignedDistance, constant 0x7d00), AudioManager::SetSound3DPosition (the
  AudioCommand copy, Post, g_emptyStr), SetCameraNearFar (SetViewFrustum + FUN_004ad820) and
  GetRoughDistanceFromComponents; ours calls them. The shadow lists' offsets (0x1d0..0x218) are ADD immediates there,
  LEA displacements here; 0x10000000 / 0xf0000000 / 0xc0000000 are our compiler's folding of the two side-camera
  and sign-turn ternaries. Call counts otherwise agree (ours merges two identical block draws the original keeps
  apart: 21 / 22 Draw, 23 / 24 MakeEulerRotation, 18 / 19 AddFirstEmpty).

### Edges

- The function is the whole range; nothing else in it. No engine or library code transcribed: fd880 is
  `NiTArray<T*>::AddFirstEmpty` (named for `NiTArray<SceneModel*>` in u064.tsv), dadc0 MakeEulerRotation.
- No virtual call on a scene object (the only vcall is AudioSystem::IsInitialised); nothing to do with the added
  +0x4c virtual. No renderer member offsets.

### Header changes outside my own

- `sneak/SneakState.h` (lane header): `IsInSneakMap` and `SneakMapAt` moved here from SneakSupport.cpp (the
  PIRATES_BUGFIX edge test now serves both files); SPA_STALK_WALK / SPA_STALK_RUN; the new globals
  g_sneakCameraHeadingRate, g_sneakCameraTargetRateX / Y, g_sneakCrewSound, g_sneakCrewSoundPending (u072's audio
  reset sets it), g_sneakModelSize. Renamed across the tree: g_sneakAnimGuardUnkA / UnkB ->
  g_sneakAnimGuardTurnLeftAlert / TurnRightAlert, g_sneakAnimPlayerUnkC -> g_sneakAnimPlayerStalk (u061.tsv rows
  updated).
- `render/SneakLighting.h`: SneakShadows gets its frame lists, `NiTArray<SceneModel*>` m_guards (+0x1d0),
  m_buildings, m_props, m_crew, then m_pGround (+0x230), m_pPlayer (+0x234).
- `render/Renderer.h`: FUN_004ffa00 is `bool IsBoundVisible(NiCamera*, const NiBound&)` (EAX camera, ESI bound).
- `render/SceneModel.h` (was EffectManager.h when I started; u083's worker owns it now): Draw returns
  `SceneModel*` (this) — already so in their rewrite. +0x25 is their m_bLightsScene; the guards set it before
  FUN_004bbc10.
- `render/Sky.h`: HeadingToRadians — the land worker added the same at the same moment; one copy kept (theirs).
- `ui/Fonts.h`: FUN_004d0cd0's third argument is `const NiPoint3*` (callers that pass 0 still compile).
- buildcheck: sneak/SneakState.h, render/SneakLighting.h, render/Sky.h, render/EffectManager.h clean;
  render/Renderer.h and ui/Fonts.h fail only in terrain/Terrain.cpp and terrain/LandscapeConfig.cpp (terrain lane in
  progress; missing members of theirs, not these declarations). No forwarders.

### Bugs (NOTES 2026-11-13, sneak u064)

- Fixed under PIRATES_BUGFIX (through SneakMapAt): the block corners' neighbour test reads y - 1 / y - 2 at y = 0
  (the bottom row is never outside, so it has buildings): cells 46 / 47 of the previous column; the block side's
  y - 1 likewise; the close camera's look along the street out of a hiding place and round the player.
- Left alone: the "Mansion" label's world point is the constant (-1976, -3976, 100), off the town's corner, not at
  the mansion (22000, 22000); the intended point is not recoverable. The camera heading's StepTurnRate rate is
  stored and never applied (the heading is set straight to the player's + 5/3 degree). The docks' z is the column
  + 400.
- Settled (u063's candidate): the arresting guard's heading field is not read here; DrawSneakTown turns it to the
  player itself. Not a bug.
- DrawSneakTown writes the map: a side cell of a block row or column without buildings either side becomes a street
  on the first frame it is in view. Deliberate-looking (it tidies GenerateSneakMap's output); left.

### Names I am unsure of

In `checks/provisional_names.tsv`: the SneakShadows lists, SPA_STALK_*, the renamed animation ids, the new globals,
IsBoundVisible. GF_Unknown11 is the close camera's flag (caught, knocking out, climbing); not renamed (battle uses
it too).

### Transcription fix in SneakSupport.cpp (lead's report, quest lane)

- GetDirectionFromVector takes x in ESI, y in EAX. All five calls in SneakSupport.cpp had the components swapped;
  checked against build/prep/u061/asm.txt and fixed (our error, no PIRATES_BUGFIX): 89c41 townspeople meeting
  (dx, dy); 8ac80 the player's climb heading (cellX - fromX, cellY - fromY; EDI is cellX, stored to
  g_sneakHideCellX); 8b8cd the guard's line of sight (-dx, -dy); 8bcbe and 8bd60 the guard hearing / stalk test
  (dx, dy). SneakAroundTown.cpp has no such call; DrawSneakTown's sign call is (24 - x, 24 - y) as the asm has it.
- Gate state at hand-off: the last good run of SneakDraw is the one above; since then render/SceneModel.h (u083, in
  progress) fails to compile in every includer (NiPointer<NiKFMTool> of an incomplete type), so neither file could
  be re-gated after the last edits (m_bUnk25 -> m_bLightsScene, the five argument swaps).

### Next in the lane

Nothing: u064 was the last unit under `sneak/` in checks/units.tsv. The lane is written; its open functions are open
on inlining only.
