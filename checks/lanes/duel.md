# Lane: duel (handoff)

The sword duel: `Duel` and the functions around it, `src/duel/`.

## 2026-11-12: u012 (duel/DuelSupport), wave 3

**State: no functions. u012 is not a unit, and neither is u013.** 0 identical / 0 match / 0 inlined / 0 open /
0 not written; no `.cpp`, no claims, nothing added to `pirates.vcxproj`.

### What the range is

The seven "functions" of u012 (1c450, 20a60, 20d70, 213c0, 21420, 214d0, 21550) and u013's single 14 KB
"function" (21660) are all inside `Duel`. Duel is one function, 1b1d0..24c4c, followed by its jump and index
tables up to 24f10 (u014 starts there): IDA has it so (`build/idb/functions.tsv`: 1b1d0..24c4c, next sub_424F10),
fnmap pairs it exactly at the same rva in both images with 40428 bytes, and a linear disassembly of 1b1d0..24c4c
has one `ret` (at the end) and no int3. Every one of the eight starts is the middle of an instruction whose
displacement holds a 0xCC byte, e.g. 20a5c `mov [ebp+0x72ccdc], 0x18` (bytes `c7 85 dc cc 72 00 ...`): the
fighter globals are at 0x72ccXX.

Why the planner made them: Ghidra's body for Duel is 22 ranges with gaps (switch cases it did not follow,
`build/gog/ghidra/facts/functions.tsv` rows for 1b1d0). `tools/map/fnmap.py` treats an aligned address after a
0xCC byte, in bytes no known body covers, as a function start; the gaps are not covered, so the 0xCC inside
`0x72ccXX` displacements made starts. fnmap prunes such starts inside paired functions in its rounds, but
`tools/plan/units.py` uses `Image(...).build()` directly and never gets the pruning. The comment in fnmap
("which split the 33 KB function when tried") is this function.

**For the lead:**

1. Duel is u011 + u012 + u013: 1a280..24f10 is `duel/Duel` (u011's three helpers and Duel). `DuelSupport.h` and
   `DuelScene.h` are placeholders of non-units with nothing declared in them; nothing includes them. Delete them
   and drop u012 / u013 from `checks/units.tsv` (I left that to you: it is the plan's file).
2. **The prep for Duel is missing about 5.7 KB of its code.** u011's `asm.txt` has the decompiler's body and an
   extra block covering only 1c014..1c44b. Not in any prep file: 1c44c..1c8d4, 1d075..1d10b, 1f72a..1f7f2,
   1f9f1..1fa26, 1fa55..1fa92, 1fd38..1fd52, 2083c..209a6, 20a09..217f9 (3.5 KB: the 30-case switch at 209f2,
   table at 24d48 / index bytes at 24d54), 21812..21820, 21a22..21a32, 21b16..21b46, 21bb6..21c2e, 21dc6..21dda,
   21df4..21e35. 24c4c..24f10 is the tables (dwords like 0x0041c014). Before the Duel worker starts, Ghidra should
   be told the switch tables (or the body set to 1b1d0..24c4c) and the prep re-run, or the worker gets those ranges
   some other way. A plain capstone listing is what I used (`build/scratch_u012/u012dis.py lo hi`, gog rvas; it
   has no annotations).
3. Duel is a 40 KB function with a 0x484-byte frame: more than one worker's unit. It splits naturally only by
   the switch cases; say how you want it cut.

### The duel's shared types (in `src/duel/Duel.h`)

Written from Duel's initialisation (1e65f..1e791) and the references in 18dd0..24c4c; names rows in
`checks/names/u012.tsv`, the unread ones in `checks/provisional_names.tsv`.

- `DuelFighter`, 0x4C bytes, `g_duelFighters[2]` (32ccd8; fighter 1 at 32cd24). Fighter 0 is the player
  (crew / level from the player's arguments), fighter 1 the opponent.
  `+00 move, +04 anim, +08 animTime, +0C x, +10 y, +14 unk14, +18 deckPos, +1C unk1C, +20 queuedMove,
  +24 queuedMove2, +28 animLength, +2C unk2C, +30 unk30, +34 unk34, +38 unk38, +3C level, +40 crew, +44 flags,
  +48 allowedMoves`.
  - Start: both records zeroed; queuedMove, queuedMove2, unk34 = -1; level and crew from the arguments at
    [esp+4a0]/[esp+49c] (fighter 0) and [esp+4a8]/[esp+4a4] (fighter 1); allowedMoves = g_duelMoveMask or
    0x0fffffff; x = 30 / -70, y = 0; flags |= 0x20 on both at duel location 2 or 5; a nonzero byte at 0x869b21
    (player record) shifts fighter 0's deckPos and both x.
  - level is clamped to >= 0 every frame and used as clamp(12 - level, 3, 13).
  - x, y are ints, the first two coordinates of the NiPoint3 handed to the positional sound call (488a80).
  - allowedMoves is tested as `1 << move` for moves 0..9.
  - flags bits seen: 0x1, 0x10, 0x20, 0x1000. No enum yet: name them when the code that sets them is read.
  - **Idiom**: the code indexes fighters with ebp = 0 or 0x4C, and reaches the *other* fighter as
    `0x72cd68 - ebp` (fighter 1's flags minus the index): that is `g_duelFighters[1 - i].flags`, not a pointer
    trick.
- `g_duelWeapons[2]` (32ccb8): read as `[fighter*4 + 0x72ccb8]`; the opponent's is set by u011's 1a300 (villain
  setup) and pvp says rand()%3 otherwise; values 0..2, which weapon is which not established.
- `g_duelMoveMask` (4ca918): only the developer duel-test menu (19370, in u010) writes it.
- `g_duelTwoPlayers` (4ca91c, bool): pvp's debug two-player flag.

Not declared yet, for the Duel worker: 32ccc0..32ccd4 (six ints of duel state: 32ccc4 set to 1 / 0x82 / 0x87 by
1a300 and 19578, 32ccd0 set to -3 / -16 / -2, 32ccd4 set to 250 at 1c155 and subtracted from a fighter's x when its flag 0x20 is set, at 21d23),
32cd70 / 32cd74 right after the fighters, the time step 3268ec (stores 2 * dt, dt = ms * 2 / 5 clamped 5..20 at
1e943..1e979), 4ca91d (byte, set by 1a300). `g_duelLocation` (32cb4c) is already in GameGlobals.h.

### Other

- Header changes outside my own: only `src/duel/Duel.h` (u011's provisional header; free this wave). Its
  prototypes are untouched and still provisional. `buildcheck duel/Duel.h`: the one includer,
  `game/GameState.cpp`, fails on `core/TextFormat.h` (the consolidation in flight), nothing from Duel.h; Duel.h
  alone compiles clean.
- Forwarders: none. Engine / library code: none in the range. Bugs: none.
- **Duel-side code in the dance unit** (u010, being written now, not touched): 19370 is the developer duel-test
  menu (calls Duel, writes g_duelMoveMask); 199e0..1a1e0 are called by Duel and touch the fighter globals (the loop
  at 199f0..19a0f runs up to `g_duelWeapons`). Whoever writes them should use the types above; if they defined their
  own, merge into `DuelFighter`.
- Names I am unsure of: everything from pvp's log labels (move, anim, animTime, animLength, queuedMove*) and
  `level` (IDA calls it speed).

**Lead, 2026-11-13, on 1-3:**

1. Done. u012 / u013 are gone from `checks/units.tsv`, the two placeholder headers are deleted, and `fnmap.Image`
   no longer makes padding-derived starts unless the mapper asks (`pad=True`), so the planner cannot do this again.
   `build/plan/functions.tsv` still has the old rows until the plan is regenerated: ignore them.
2. Done. `build/prep/u011/asm.txt` is regenerated: Duel's listing now has everything to 24c4c; the 1,800 lines
   after "not in the decompiler's body" are the switch cases (plain disassembly, symbol notes only). `decomp.c`
   still lacks them: Ghidra's body is unchanged.
3. One worker, one function, written in passes: the frame setup and initialisation, then the per-frame loop, then
   the 30-case switch at 209f2, with the handoff here updated after each pass so a second session can continue. Do
   not split it into several C++ functions: the original is one.

**Next in this lane:** then u011 as the whole of 1a280..24f10, starting with the
three helpers (1a280 reads both anims and fighter 0's deckPos; 1a300 picks the opponent's weapon by villain).

## 2026-11-13: u011 (duel/Duel), wave 3, session 1

**State: 1 identical / 1 match / 0 inlined / 2 open / Duel mostly not written.** `src/duel/Duel.cpp` compiles
with the gate and is in `pirates.vcxproj`; claims in `checks/claims/Duel.tsv`, names in `checks/names/u011.tsv`.

- 1a280 `GetDuelViewDeckPos`: identical.
- 1a9f0 `LoadDuelStage(nation, props, winCamera, loseCamera)`: match. The player's duel model name is built in
  g_strBuffer (armour prefix + stage .kfm); the cameras go to the two buffers (EDX win, EAX lose); props[0..2] are
  `new SceneModel`. c24e0 is `NiPointer<SceneModel>::operator=` out of line (names row added).
- 1a300 `GetDuelOpponentModel(nation, crew, level, villain, pirateCaptain, unk)`, returns `String` by value
  (hidden pointer first on the stack; nation ECX, crew EDX, pirateCaptain EAX): open only because the original
  biases its two switches with `lea eax, [ebp - 0x1e]` / `[ebp - 2]` and ours with `add` / `sub`, which the gate
  counts as constants; blocks and calls are the same. Leave it.
- 1b1d0 `Duel`: **open, written 1b1d0..1b608 only** (the claim row says so). The code stops at a
  `TODO(u011): not transcribed from 1b608 to 24c4c` and returns pOutcome. Written: WaitCursor, the water
  Reflection, saved object detail / g_strBuffer / g_backgroundColor, the tavern background, the screen push,
  location / nation / weapons, the sky dome by time of day, the cells cleared, the opponent level (+ difficulty,
  + tavern rank bonus, - 1 with the fencing skill), g_duelIntro, SwapUnkSceneTriple, the water set-up, the
  fWaterTexScale constant, and the eight NiPointer<SceneModel> arrays (constructed with vector_constructor_iterator
  in the original).

### Duel's frame (offsets from ESP after the four register pushes; the decompiler's local_N is at 0x4a4 - N)

Stack arguments: [0x498] pOutcome, 49c playerCrew, 4a0 playerLevel, 4a4 opponentCrew, 4a8 opponentLevel (written
back + difficulty), 4ac nation, 4b0 villain, 4b4 pirateCaptain, 4b8 a10, 4bc options; ECX = stage.
Locals seen so far: 0x24 `fighters[3]` (0x24 the player's model from af680 with g_strBuffer, 0x28 the opponent's
from GetDuelOpponentModel's name), 0x7c [3], 0x88 [3], 0xa8 [2], 0x124 `props[3]` (LoadDuelStage), 0x184 [5],
0x1a8 `crewCounts[20]` ("Crewcount_01.nif".. in g_pUnkOverlayNode), 0x208 [3]; 0xc8 light; 0xd0 saved object
detail; 0x110 the opponent's model name (String); 0x158 time of day; 0x29c saved background colour; 0x2a8 saved
fWaterTexScale; 0x2b8 saved water height; 0x2bc 2.5f; 0x2d0 WaitCursor; 0x328 Reflection; 0x344 saved scene
triple; 0x350 saved g_strBuffer (64 bytes); 0x390 lose camera; 0x410 win camera; 0x7b water-was-hidden flag.

### Where the rest is (for the next session)

- 1b608: the sky dome's object at +0x14 (vtable 312a2c, built in 5202b0; slot 4 at 120790 sets its node's
  translation from three floats, slot 3 at 120810 not read) gets vfunc 4 (0, 0, -(float)g_duelWaterLevel) and
  vfunc 3 (0). That class needs a name and a header before the line can be written; I stopped there rather than
  guess.
- 1b64f..1b7eb: g_duelSwordModel = -1; GetDuelOpponentModel(...) into 0x110; fighters[1] = new SceneModel(node2,
  name); FUN_004a6710(g_duelLocation, nation, g_bDuelUberVillain) (EAX = g_duelIntro); LoadDuelStage(nation,
  props, win, lose); fighters[0] = FUN_004af680(g_pUnkSceneNode2 by value, g_strBuffer, 0,0,0,0, -1, 1, 0,0,0,0).
- 1b7eb..1bc72: crewCounts[0..9] = new SceneModel(g_pUnkOverlayNode, "Crewcount_01.nif" .. "_10.nif") written out.
  1bc72..1bf15: FUN_004bb500 on each (ten calls). Then two models in g_pUnkWorldRoot, the stage switch at 1c004
  (table 24c4c: stage 0..5 -> 1c014 1c058 1c086 1c14e 1c0c7 1c104), 1c155 the fighter globals (32ccd4 = 250,
  32ccc8 = 0x55, 32ccd0 = -3, 32cb3c = 0), the drifting smoke by light, the stage switch at 1c290 (table 24c64).
- 1c8d4: the boarding text ("The ships collide...", "Select your weapon...") and UnkShowMsgOrAskPlayer picking
  g_duelWeapons[0]; 1caca..1cc66 seven FUN_00481560 models; energyBar, sword-hit and dizzy effects, fire by stage
  (723908 table), duel_props.kfm twice, bucket / gaff, explosion; 1d049 the pirate captain's texture variant
  (switch at 1d05d, table 24c80, "morgan_var.dds"...); 1d173 Blackbeard's fire; 1d8f0..1e523 the introductions
  by g_duelIntro (0x12c / 0x130, 0x82, 0x87, 0x259); 1e65f..1e791 the fighters' records.
- The frame loop runs from about 1e799 (GetRawInput) to 24358; timing at 1e918 (timeGetTime) and 22e7a; the
  "Camera All" view at 2393a..23e97 uses GetDuelViewDeckPos. Clean-up from 24358 (Sleep / timeGetTime wait, the
  vector_destructor_iterator calls at 24aee..24c01) to the ret at 24c4b.
- The switches in the loop: 1f723 (10 cases, table 24c9c), 1f9ea / 1fa4e (input ids 0x200.. / 0x2c8..), 1fd31
  (table 24d00), **20835: the fighter's move - 1** (table 24d24: moves 1 and 7 -> 20ce1, 3 and 5 -> 210d9,
  8 -> 2083c, 9 -> 21191, 2 / 4 / 6 -> 209a6); that switch's cases are most of 2083c..217f9, not the one at
  209f2. **209f2 is small**: anim - 40 through the byte table 24d54 to three targets (40..43 -> 21820, the same
  as anims 0x50..0x53; 44..47 and 66..69 -> 21812; others 2182e), with anims >= 0x454 (1108) through 217ff
  (table 24da4 / bytes 24db0). Then 21a1b (82 cases, bytes 24de0), 21b0f, 21b93 / 21baf, 21dbf (48), 21ded.

### Header changes outside my own

- `render/Renderer.h`: FUN_00500920 is `SetBackgroundColor(NiColor)`; `g_backgroundColor` (4cade0).
- `render/Water.h`: class `Water` (Show e2df0, SetUnk68 e4370, SetDetail e43c0, SetHeight e4580; m_height +0x2c,
  m_bShown +0xf0), `g_pWater` (32cd74), `GetWaterTexScale` (e4550); the five FUN_ declarations removed (nothing
  called them; game/CityEconomy.cpp declares its own e43c0 and calls 32cd74 `g_pOverworldCamera`, as u042's names
  row does: one of the two names has to go at consolidation).
- `render/Sky.h`: `struct UnkSkyDome;`, `g_pUnkSkyDome`, FUN_004d96a0(sky in EAX, path, float).
- `render/ShipShaders.h`: `Reflection()` / `~Reflection()` (d4da0 / d4e00, names rows).
- `duel/DuelSetup.cpp`: g_duelEnemyCharacter is now `g_duelIntro`.
- buildcheck of all five headers: the only failures are game/GameState.cpp, game/CityEconomy.cpp and
  game/ShipSpawn.cpp, on the core consolidation's types (stringp, AssetStream); none mentions these headers.

For game/GameGlobals.h (after consolidation), in duel/Duel.h: `g_bUnkFencingSword` (4cac15), `g_timeOfDay`
(4cabd4), `g_tavernBackgroundColor` (327424). For game/CityEconomy.h: UnkSceneTriple's three fields are floats
(Duel passes 0, 2125.17f, -1764.16f; written as their bit patterns until the struct is fixed). For
game/ShipSpawn.h: `WaitCursor`'s constructor is out of line in the original (12db0); the header's inline body
makes the gate show GetCursor / LoadCursorA in Duel.

### Other

- SceneModel's out-of-line constructor (baa30) also takes EBX = 1 (the u049 form's flags argument); every caller
  in the tree uses the 11-argument declaration without it. Whoever writes render/EffectManager should merge the
  two constructors.
- Engine / library code: c24e0 (NiPointer<SceneModel>::operator=). Bugs: none found in the helpers.
- Names unsure: listed in checks/provisional_names.tsv (GetDuelViewDeckPos, g_duelIntro, g_bDuelUnkFlag,
  g_bUnkFencingSword, g_tavernBackgroundColor, g_timeOfDay, g_duelWaterLevel, g_duelUnkC0, g_duelUnk70, Water).

**Next in this lane:** continue Duel from 1b608: name the sky dome's +0x14 class (vtable 312a2c) first, then the
model loading to 1c004, then the rest of the initialisation to 1e799, updating this section after each pass.

## 2026-11-13: u011 (duel/Duel), wave 3, session 2

**State: 1 identical / 1 match (LoadDuelStage) / 1 open (GetDuelOpponentModel, as before) / Duel open, written
1b1d0..1e7a5: the whole initialisation.** The file compiles with the gate; the cut is the single
`TODO(u011): not transcribed from 1e7a5 to 24c4c`. Every callee the written part makes matches one of the original
Duel's (the gate's `+` list is only WaitCursor's inline body, FUN_00481100 = TurnOffWorldLights, which the original
inlines in PushWorldLightsOff, and String's operator= now expanding inline: the core consolidation's String.h, not
this file).

### What 1b608..1e7a5 is (in source order)

The sky dome's FEntity (`g_pUnkSkyDome->m_pEntity`, render's u101 declared FEntity meanwhile: slot 3 Update, slot 4
SetPosition) to -water level; the opponent's model (GetDuelOpponentModel into a String) as fighters[1]; FUN_004a6710;
LoadDuelStage; fighters[0] = FUN_004af680; the 10 crew counters and their 10 clones; the win / lose camera models;
`player` / `opponent` copies of fighters[0] / [1]; the stage camera (switch 1c004); the stage globals; the drifting
smoke by light; the stage model (switch 1c290; the tavern also loads the railing and three global models and sets the
renderer's background colour); the boarding text and the weapon question (g_duelWeapons[0]); the seven boarding crew
models with their texture variants (only with playerCrew != -1 and object detail on); energy bar, sword hit, dizzy,
the stage's fires (g_duelStageEffects), duel_props x2, bucket / gaff, explosion; the pirate captain's texture variant;
Blackbeard's fire and smoke; the duel swords; the slow-machine node updates; crew cutlasses and crew textures; the
tavern interface (the 10th argument, now `SceneModel* tavernInterface`); the crew counter textures; world lights off;
UnkAttachSceneLights; stage placement and effects; the tavern floor shadow point; the introductions by g_duelIntro
(300 / 0x130 one block, then 0x82, 0x87, 0x259: PreloadDuelIntro, WaitForBackgroundLoads, PlayDuelIntro); camera
set-up; garden-pool reflection; the deck obstacles (rand); the fighters' records; FlushInput.

### Locals (offsets from ESP after the four pushes)

Smart pointers, declared in the original's construction order (from the destructor order at 24a8c..24c01):
0x24 fighters[3], 0xa8 duelProps[2], 0x124 props[3], 0x17c unkModel17C, 0xb4 explosion, 0x168 unkModel168,
0xb8 crewExtra, 0x208 groundProps[3] ([1] bucket, [2] gaff), 0x7c crew[3], 0x88 enemyCrew[3], 0xe8 blackbeardFire,
0xe0 blackbeardSmoke, 0x18 stageModel, 0x9c railing, 0xc0 swordHit, 0x1a8 crewCounts[20], 0x138 dizzy, 0x94 smoke,
0x184 stageEffects[5], 0xd8 energyBar; then String 0x110 opponentModel; 0x2c4 loseCameraModel (raw copy at 0xb0),
0x25c winCameraModel (raw copy at 0xec), 0x4c cameraModel, 0x2b4 player, 0x2ac opponent; Strings 0xcc oldTexture,
0xc4 newTexture. Plain: 0x390 loseCamera[128], 0x410 winCamera[128]; 0x238 / 0x214 / 0x2d8 the crew texture
variants [3][3] (0x2d8 is reused as deckObstacles[17] at 1e601); 0x1fc the tavern floor NiPoint3.
Loop locals set by the initialisation (declared with Unk names in the source; name them when the loop reads them):
0x198, 0xd4 = 0; 0x14c, 0x148 = -1; 0x40, 0x144, 0x44, 0x30, 0x20 = 0; 0x64 = (pistols + 4) * 10; 0x154 = 0. Not
yet declared: the ones session 1's part sets at 1b35d..1b3a0 (decomp.c lines 1002..1017: 0x150, 0x174, 0x120 (the
loop's frame counter, read at 1e7d9), 0x68 = 0, 0x34 = -1 and others), and 0x98 (a SceneModelPtr constructed empty
at 1e7bb), 0xa0 = 1 (1e7c8).

### Where the next session starts

1e7a5: `SetCursor(waitCursor.m_previous)` needs a public member on WaitCursor (game/ShipSpawn.h, off limits this
wave: add `void Restore() { SetCursor(m_previous); }` or make m_previous public at consolidation); then
`SceneModelPtr unk98;`, `int unkA0 = 1;` and the loop head at 1e7d3 (decomp.c line 2805, LAB_0041e7d3): water detail,
SetCameraNearFar, a fade-in quad for the first 70 frames when there is no introduction, the timing at 1e918 (dt =
ms * 2 / 5 clamped 5..20, g_duelTimeStep 3268ec = 2 * dt), the advantage bar and the names / weapons HUD at
1e9a0..1f0xx. The rest of the frame map from session 1 above still holds.

### Header changes outside my own

- `render/EffectManager.h`: SceneModel's out-of-line constructor (baa30) takes `unsigned int flags = 1` last (EBX in
  the original; Duel passes 0 for the intro cameras, the rope, the lockets and Blackbeard's fire / smoke). New names
  row with the new decorated name. `SceneModel::SetUnk4000()` (c0940).
- `scene/CrewModels.h`: FUN_00481560's three outputs are `int*` (the crew texture variants) and a7 is the nation;
  FUN_00482a00 is `SceneModel* CreateCrewModel(int nation, int kind, int city)`.
- `audio/AudioEmitters.h`: FUN_004a6710 (intro, location, nation, uberVillain), FUN_004a69b0 (four ints),
  FUN_004a6fc0 (stage, heading, x, y, z); FUN_004a74d0 is `PlaceSceneModel(model, heading, x, y, z)`.
- `land/RampartScene.h`: 24f10 `PlayDuelIntro`, 27db0 `WaitForBackgroundLoads`, 27de0 `PreloadDuelIntro`. That unit
  (u014, "land/RampartScene") is the duel's introduction code, not a rampart scene: its file name is wrong.
- `render/Renderer.h`: FUN_00501e50 takes a NiAVObject*, with a forwarder for the old int form.
- `render/HudDraw.h`: FUN_004afb90 takes a NiAVObject*.
- `duel/DuelSetup.h` / `.cpp`: SetDuelShadowPoints takes `NiPointer<SceneModel>*` arrays (claim row updated; still
  match).
- `town/Tavern.cpp`: DuelSceneModel returns SceneModel* (static_cast from GameGlobals' void* models, marked TODO:
  drop at consolidation).
- `duel/Duel.h`: Duel's 10th parameter is `SceneModel* tavernInterface`; DUEL_INTRO_*; the stage globals
  (g_duelUnk74, g_duelUnkC8 / CC / D0 / D4, g_duelStagePlacement[s], g_duelStageEffects), the three tavern models
  g_spDuelTavernWindow / Crew / BrokenGlass. For game/GameGlobals.h (after consolidation): g_dialogFrameTexture
  (4e66f0), the camera globals 45a120..45a138. For game/CityEconomy.h: `UnkAttachSceneLights(SceneModel* stage)`
  (its int form is the pre-consolidation one; this overload is undefined until then).
- buildcheck of all of these: the only failures are land/LandBattleScene.cpp (g_bUnkAfterShipBattle) and
  platform/MovieAndGamepad.cpp (FUN_004d3c60), files in progress, not from these headers.

### Bugs

- Duel, the seventh boarding crewman (crewExtra, 1cc2e): his "crew_6b" variant is written to the slot of crew[1]
  (`&crew6bVariants[1][0]`, ESP + 0x2e4) while his other two outputs go to row 0 column 2; crew[1] loses its own
  variant and crewExtra's is always 0. Fixed under PIRATES_BUGFIX (`&crew6bVariants[0][2]`).

### Other

- g_bUnkSceneLightsAttached (GameGlobals, 4c9df4) is duel/DuelSetup.h's g_bSwordsAttached: two names for one byte.
  Duel uses the GameGlobals one; DuelSetup's should go at consolidation.
- 1d6b2: the world lights are turned off inline in the original (PushWorldLightsOff with TurnOffWorldLights inlined).
- Names rows: checks/names/u011.tsv; provisional ones in checks/provisional_names.tsv.

**Next in this lane:** continue Duel at 1e7a5 (above), into the frame loop, keeping the TODO marker moving.

## 2026-11-13: u011 (duel/Duel), wave 3, session 3

**State: 1 identical (GetDuelViewDeckPos) / 1 match (LoadDuelStage) / 1 open (GetDuelOpponentModel, as before) / Duel
open, written 1b1d0..20715 plus the endings at 243d8..245c0 (7682 of 11423 instructions in the gate, sim 0.22).**
UnkAttach / UnkDetachSceneLights (CityEconomy) still inlined / match after their SceneModel* change. buildcheck of
every header changed: the only failures are other lanes' in-flight work (audio/AudioSystem.h OutputSoundRemarksF3,
battle/ShipBattleCore.cpp BSND_*, town/Tavern.cpp FUN_004841b0, a NiTexture.h macro clash), none from these headers.

### Pass 1: 1e7a5..2083c, the frame loop's head to the move switch

Written: the wait cursor restored, the frame loop (`for (;;)`, head 1e7d3): water detail, near / far, the grey fade-in
for the first 70 frames without an introduction, the timing (g_duelTimeStep), FUN_004a6d50, levels kept >= 0; the
advantage bar (drift every 16 ticks, the shown value a step every other tick, clamp -50 / 0 .. 50), "Advantage"; the
names and weapons (no crews) or the crew counters (blinking under 10); the crews' fight (a man falls on one side,
sounds g_duelCrewSounds, crewResult when a crew is gone or front is 0 / 80, g_duelCrewFront); the deck sway; then
the per-fighter loop (`for (int i ...)`, 1f2d0..2298f): animLength, the debug text (GF_Unknown5), the opponent's
AI (its move by the player's, the allowed-moves fallback switch at 1f723, the cells), the player's input (mouse and
keypad mappings, Escape = the pause menu on Options, P / 0x113 pause, the move keys through DuelFightersFree), the
crews'-fight-over anims (0x5a / 0x5f), the keypad hint (switch 1fd31), the queue; the player breaking off a move; the
salute when both are idle; a queued move starting (riposte variants 0x30 / 0x31 at the higher levels, the deck
obstacles, the fighter's sounds); the deck-end endings (FUN_00425ad0 / FUN_00426f50 with `goto duelOver`); the sword
effect on lunges; flags 0x1000 / 0x100; the contact moment (the "Contact" key) up to `switch (fighter.move)`.

### Pass 2: the contact moment, 207d7..20715 with the whole move switch

Written: the move switch at 20835 (all of 2083c..217f9 in the extra listing): move 8 (blocked by the other's 3 / 4 / 5
in its window, or for the opponent's thrust by the player's armour, specialItems[2], with sound 0xaa / 0xab; both
thrusting -> the salute; else a hit: other anim 6, front +-5); moves 1 / 7 (the ripostes 0x31 / 0x30, the parries
0x13 / 0x16, the player's block catching the opponent's lunge, else a hit 0x19 / 0x1a, front +-10, then the anim
switch at 21054 through 24d90 / 24d74); 3 / 5 (a riposte 0x30 / 0x31 lands); 9 (advantage +-20); then the shared
tail 20c1f (`if (front != pushed)`: the stage features at g_duelUnkCC / g_duelUnkD0 on the first and third decks and
the tavern, with the bytes 0x1c / 0x1d, the stage light set 0xa4 and the mask 0x16c), the other fighter's broken-off
anim (209a6, the switches at 209f2 / 217ff: flag 0x20 by anim) and the push-back win (21832 -> 24437: FUN_00425ad0,
the uber sword on the ramparts). Every path that left the switch for 20c1f only differs by front, so the source
tests `front != pushed` after the switch.

The cut: the single forward `TODO(u011): not transcribed from 20715 to 2298f` at the end of the per-fighter loop's
written part (20715: the end of the fighter's animation, crewResult's anims, the 82-case switch at 21a1b ...), then
2298f..243d3 (the rest of the frame, the camera and the drawing) is inside the same TODO; after the frame loop,
`duelOver:` with `TODO(u011): not transcribed from 245c0 to 24c4c` (the end of the duel and the clean-up; every
written exit of the loop is `goto duelOver`). 243d8..245c0 (the endings) is written where the loop reaches it.

Locals named this pass (offsets from ESP after the four pushes): 0x40 tick, 0x30 advantage, 0x20 shownAdvantage,
0x44 crewResult, 0x144 lastCrewLossTick, 0x64 front ((8 - player deckPos) * 5 each frame, (pistols + 4) * 10 at the
start), 0x120 frame, 0x154 lastMs, 0x98 fade, 0xbc opponentStartedAnim, 0x2d8 deckObstacles (index deckPos + 8);
in the per-fighter loop 0x14 i, 0x38 newAnim then the local animTime copy, 0x5c anim, 0x60 push (i ? 10 : -10),
0x58 otherAnim, 0x48 otherAnimTime, 0x50 pushed (front at contact, then the steps), 0xa0 &other.anim, 0x54 unk54
(-1, 0x74..0x76 at the tavern features; barY's slot reused), 0x6c deckSway; 0xa4 stageLightSet (0 at 1b5fc, 1 at the
loop's start, 2 after the deck feature), 0x16c unk16C (a mask of moves), 0x1c / 0x1d unk1C / unk1D (the player's /
the opponent's first fall at the feature). Not yet declared: 0x150, 0x174, 0x68, 0x34 (-1), 0x180, 0xf0 (-1), 0xdc,
0x130, 0x178 (-1), 0x170, 0xe4 (-1).

Header changes outside my own: game/ShipSpawn.h `WaitCursor::Restore()`; game/CityEconomy.h / .cpp
UnkAttach/DetachSceneLights take the stage SceneModel* (claims renamed); render/ShipModelParts.h FUN_004beee0 /
FUN_004bef50 take SceneModel*; render/Renderer.h FUN_00501cc0 takes NiAVObject*; render/BackgroundObjects.h
FUN_004c2f00 / FUN_004c2f70 take the `SwordTrail` (SceneModel's +0x68, `m_pTrail` in render/SceneModel.h, which only
forward-declared it): the class is now in render/FTrail.h (node first, +0x18 on);
audio/AudioEmitters.h FUN_004a6ec0(sound, NiPointer<SceneModel>); land/RampartScene.h FUN_00425ad0 / FUN_00426f50
(the endings, nine arguments). duel/Duel.h: DuelFighter +0x24 is `queuedAnim` (not a second move); g_duelAnims,
g_duelMoveAnims, g_duelCrewFront, g_duelTimeStep, g_duelCrewSounds, g_duelNumberText; DuelOptions' constructor no
longer sets unk18 (the quest lane's correction).

Bugs: the player's frame reads g_duelMoveAnims[move & 0xfff] with move = -1 (64 KB past the table; unused):
fixed under PIRATES_BUGFIX. Oddity left: without crews the opponent's name is kept left of the middle by
`w/2 - width + 8` (crosses the middle by 8; the player's side uses +8 the other way); an unused rand() call in the
hint flag 0x100 (20602).
Left alone (could be tuning, could be a typo; say if you want it fixed): at contact, the opponent's riposte 0x31
against lunge 1 needs g_difficulty != 0, the riposte 0x30 against lunge 7 needs g_difficulty == 0 (plus the deck
check); the queued-move ripostes at 2006b both need != 0.

### Consolidation clean-up and decisions

- The lane's "after consolidation" blocks are gone from duel/Duel.h: g_timeOfDay, g_tavernBackgroundColor,
  g_unkCameraDistance, g_unkDistToTargetInShipBattle were in GameGlobals.h already; g_bUnkFencingSword (4cac15) and
  g_dialogFrameTexture (4e66f0) added there. **The camera globals were wrong in Duel.h**: 45a124 / 45a128 are
  GameGlobals' g_cameraAimY / X and 45a134 / 45a138 its g_cameraTargetY / X; Duel.cpp now uses those, and u011's
  names rows for 45a134 / 45a138 (g_unkCameraTarget*2) are dropped. UnkAttachSceneLights' block: done (above).
- 4c9df4: neither name is right. Its one reader is the frame render (d0cd0): when set it runs FUN_00534350 (the
  root's effects update) on the world root and clears it; Duel, AttachCrewSwords / AttachDuelSword,
  UnkAttachSceneLights, RestoreWorldLights set it whenever lights or lit geometry change. It is a "scene effects
  changed, update them" flag (g_bUpdateEffects would say it; 4c9df5 next to it is g_bUpdate). GameGlobals'
  g_bUnkSceneLightsAttached is the closer of the two and stays (in-progress files use it); DuelSetup's
  g_bSwordsAttached is deleted (DuelSetup.cpp uses the GameGlobals one, u010's names row dropped). Rename it across
  the tree when its users are free.
- DuelOptions' constructor no longer stores unk18 (the quest lane's correction; nothing in Duel contradicts it).
  `villain` was already documented as an eMissionType by the quest lane.

**Next in this lane:** continue Duel at 20715 (the `TODO(u011): not transcribed from 20715 to 2298f`, inside the
per-fighter loop after the contact block): `unk54` and EBX = -1 there; `if (animTime < fighter.animLength)` goes to
21ce5 (the anim still running), else the anim's end with crewResult (219fe / 218cb..21922, the 0x5b / 0x60 anims,
0x174 counting), the 82-case switch at 21a1b (bytes 24de0), 21b0f, 21b93 / 21baf, 21dbf (48), 21ded, to 2298f; then
the rest of the frame loop 2298f..243d3 (the "Camera All" view with GetDuelViewDeckPos at 2393a..23e97, timing at
22e7a, the loop's end test at 243c2 -> 245c0); then `duelOver:` 245c0..24c4c. The asm's extra part ("not in the
decompiler's body") has 21812..21820, 21a22..21a32, 21b16..21b46, 21bb6..21c2e, 21dc6..21dda, 21df4..21e35.

## 2026-11-13: u011 (duel/Duel), wave 3, session 4

**State: Duel is complete (1b1d0..24c4c, no TODO left).** 1 identical (GetDuelViewDeckPos) / 1 match (LoadDuelStage) /
2 open: GetDuelOpponentModel (as before) and Duel, sim 0.335, 11819 instructions against 11423. Every callee of the
written frame and clean-up is one the original calls, in the same numbers (a call-by-call count of the --diff:
`build/scratch_u011/calls.py`); the constants >= 0x100 and the globals agree. What keeps Duel open is what one file
compiled without /GL cannot reproduce: the original calls the WaitCursor, Reflection, NiPointer and String
constructors / destructors and the vector iterators out of line (ours inline them), and ours inlines what the
original called here (PopScreenState, MeasureTextScaled, AudioManager::Resume, TurnOffWorldLights' detach calls);
NiPoint3::operator!= the other way. The gate's `-g_heightMap` / `-FUN_005b05b0` are the constants 0x800000 / 0x5b05b0
read as addresses. Leave it.

### What 20715..24c4c is (source order)

The fighter's animation end: with the crews' fight decided, the winner's cheer 0x60 / loser's 0x5b (the player's
second cheer ends the duel: `done`, or with g_bDuelUnkFlag the options' text1 / text2 "snap" message and straight to
the end); otherwise the steps the animation took (the 82-case switch on anim at 21a1b; a man driven back with his
crew down to one loses the crews' fight), the lunges' advance (switch on move 21b0f), the raised-part flag 0x20 by
anim (21b93 / 21baf; the tavern's stage placement 1 / 2 follows the player), the stage light set 1 after the deck
feature. Then the fighter drawn (fountain: round the circle, g_duelFountainRadius, heading by the 48-case switch at
21dbf and the move switch 21ded; anims >= 1000: at the tavern's placement with unk54's sound), dizzy, the sword-hit
effect (PlayEffectAtNode), the deck obstacles, the broken-off animation blended out (blendAnim / blendAnimTime), the
three click bands, and the animation speed (level, age, fencing shirt + swords, crews, weapons, advantage, the
reversal under flag 2). After the loop: the stage (tavern railing / crowd, tavern interior, stage, shadow points,
water rotation by deck sway, smoke), the crewmen overboard (crewExtra, enemyCrew), the cannon-ball explosions, the
deck crews' animations, the fountain / ramparts props, the camera, the 360-degree turn (g_duelUnk70), the fade, the
tick, the pool reflection, the frame render and the 31 ms (120 debug) frame wait; `done || g_bQuitting` ends the
loop. `duelOver:` undoes the stage and the water, frees the models, restores the camera, sky, time of day and screen,
sets g_hintFlags 2 on a win / GF_UnkLostDuel on a loss and fills pOutcome (wonLost is the crews' / push-back result).

Locals named this session: cheers 0x174, done 0x150, cameraTime 0x34 (-1: jump), cameraSet 0x68, cameraHeading 0xdc,
cameraXRate 0x198 and cameraHeadingRate 0xd4 (were unk198 / unkD4), playerFallTime 0xf0 / playerFallHeading 0x278,
enemyFallTime 0xe4 / enemyFallIndex 0x170 / enemyFallX 0x130 / enemyFallAnim 0x178, crewAnimTime 0x180,
explosionTimes 0x148 (were unk148 / unk14C), explosionX 0x1fc, explosionY 0x320; in the fighter loop shift, advance,
speed, screenX / screenY (0x2cc / 0x100). Two static __forceinline helpers in Duel.cpp: DrawDuelStageModel (a model
at the stage placement) and PoseDuelCamera (the camera model's draw + SetAnimationTime + Animate + m_bDrawn = false).

### Header changes outside my own (all buildchecked; the only failures are other lanes' in-flight work:
render/SceneModel.h's SetFlagNodeTexture / SetNationTexture, FUN_004a2d50 / FUN_004a2c20 in game/MonthlyUpdate.cpp
and game/CityQueries.cpp)

- render/SceneModel.h: inline `float GetAnimationKeyTime(int animation, const char* textKey)` (the original inlines
  bc160's body here: GetAnimation + SceneModelAnimation::GetKeyTime, 0.0f without the animation).
- render/SceneLighting.h: FUN_004ad6f0 is `PoseSceneCameraAt(camera, animation, timeMs, x, y, z, angleX, angleY,
  angleZ)` (cdecl, model in ESI; PoseSceneCamera with a place). Nobody else called it.
- render/ShipModelParts.h: FUN_004c0b10 is `PlayEffectAtNode(model, nodeName, effect, durationMs, size,
  ratePercent)` (provisional row). Nobody else called it.
- duel/Duel.h: DuelFighter +0x2C / +0x30 are blendAnimTime / blendAnim; g_duelUnk74 is g_duelStepLength (26: a deck
  position's length); g_duelFountainRadius (323878); g_duelStagePlacements has three records (the third, {100, -175,
  0, 90}, is the tavern's with the player off the raised part); g_duelCrewSounds are Sound2D* (the audio lane's
  QueuePlayOrResume2D, which renamed the calls in Duel.cpp); the fall globals g_pDuelFallingCrewman, g_duelFallSound,
  g_duelEnemyFallStartMs, g_duelEnemyFallSound and g_duelFountainSound (4c7360..4c7394).
- land/RampartScene.h moved to duel/DuelIntro.h (still provisional: u014 is not written); duel/Duel.cpp and
  ui/CareerScreen.cpp include it (CareerScreen's include is where RampartScene's was, not re-sorted).
- 4c9df4 renamed g_bUnkSceneLightsAttached -> g_bUpdateEffects (GameGlobals.h, with what it does), textually in
  battle/BattleSetup.cpp / .h, dance/Dance.cpp, duel/Duel.cpp, duel/DuelSetup.cpp, game/CityEconomy.cpp,
  land/LandBattleScene.cpp, menu/IntroScene.cpp, quest/VillainQuests.cpp, render/TimedEffects.cpp / .h,
  scene/MaroonAndPrison.cpp, scene/PirateCaptainEncounter.cpp, scene/PlunderScene.cpp, scene/TownInterior.cpp,
  scene/WeddingAndLostCity.cpp, sneak/SneakAroundTown.cpp, town/TradeScreen.cpp, ui/CareerScreen.cpp and the names
  rows of u015 / u035 / u050 / u056.
- Duel.cpp now includes audio/GameAudio.h, core/TextWrap.h, game/GameState.h, render/CameraOrbit.h,
  render/TimedEffects.h, ui/Fonts.h (two of them for other lanes' renames that reached Duel.cpp without the include).

### Bugs and candidates

- Fixed under PIRATES_BUGFIX: the opponent's name without crews was clamped to `w/2 - width + 8` by a test that bounds
  it at `w/2 - 8` (NOTES 2026-11-13, duel lane).
- Settled, not fixed (NOTES): the contact ripostes. The `g_difficulty == 0` of the lunge-7 riposte (20d93) is almost
  certainly the reversed one (the player can only be in move 3 / 5 with `g_difficulty != 0`, so his riposte against
  lunge 7 can never land; the AI's lands against lunge 7 only at the lowest difficulty, against lunge 1 only above
  it), but which test was meant cannot be proven and either fix changes play: the user's call.
- Oddities left: the enemy crewman's fall is turned by `(int)(enemyFallX * degrees)`, his x read as degrees (22e01);
  `g_duelLocation == DST_ShipDeck3 ? -g_duelUnkD4 : 0` and `(g_duelLocation == DST_ShipDeck3) * 8` are tested where
  the location cannot be that (dead, as the original); the shown-advantage colour form (0x3fffff vs 0xffc00001) is
  the compiler's.

**Next in this lane:** u014 `duel/DuelIntro` (24f10..2833x: PlayDuelIntro 24f10, the endings 25ad0 / 26f50,
FUN_00425600 / FUN_004259f0, WaitForBackgroundLoads 27db0, PreloadDuelIntro 27de0; corpus `build/prep/u014/`). Its
header is `src/duel/DuelIntro.h` (provisional, moved from land/RampartScene.h); nothing of u014 is written yet. Name
the two endings first (Duel's calls give their nine arguments).


## 2026-11-13: u014 (duel/DuelIntro), wave 3

**State: 1 identical / 3 match / 0 inlined / 4 open (inlining only) / 0 not written.** `src/duel/DuelIntro.cpp` is in
`pirates.vcxproj`; claims `checks/claims/DuelIntro.tsv`, names `checks/names/u014.tsv`.

- identical: WaitForBackgroundLoads (27db0). match: PreloadDuelIntro (27de0), RandomPirateEnding (259f0),
  PreloadDuelAnimations (27e70, moved here from game/CityEconomy, where it was `UnkAddNodesToEffects`).
- open, inlining only: PlayDuelIntro (24f10: the original inlines PreloadDuelIntro and SetCameraNearFar, calls
  QueuePlayMusicIfIdle's inline body), DrawDuelVictoryBackground (25600, the ShowMessageBox scene callback of the
  win ending), PlayDuelVictory (25ad0: inlines SetDuelShadowPoints, StopPreparedMusic with ReleaseSound2D,
  SceneModel::GetRoot, RemoveTimedEffectsAttachedTo, Water::SetRotation), PlayDuelDefeat (26f50: GetRoot,
  RemoveProperty, StopPreparedMusic, Water::SetRotation). Every register argument was read from the listing:
  QueuePlaySound2D (handle EAX, unk4 ECX, unk5 ESI), PlayEffectAtNode, SetDuelShadowPoints, PreloadDuelAnimations
  (first EAX, fighters EBX, props EDI), FUN_004a69b0 (intro EAX; second arg 1 intro / 3 won / 4 lost), SetCameraFov.

### What the unit is

24f10..27e70 plus 27e70 (the next function, u015's by the plan, the duel's animation preloader). The endings: the
win camera's animations by stage (pirate captain: 0x5e7.. then a second sequence by his ending 0, 2 or 3, recorded
in his top-pirate flags TPF_PirateEnding* and the deck's time of day TPF_DeckAt*; replayed by the career page through
`DuelOptions::pirateEnding`, was unk20), the opponent's splash and fade (`s_duelSplashes`, 323ab0), the ramparts'
torch / barrel / explosion effects, the crews; then options->text1 in a message box with DrawDuelVictoryBackground
behind it (state `s_duelVictory`, 32cae0..32cb2c). The defeat: the tavern's window scene (the room drawn once and
detached, the street picture and "tav_%c_duel_out.nif", the fighters moved to other roots), the player's splash,
the opponent's crew, options->text2 over "snapall".

### Header changes outside my own

- game/GameGlobals.h: g_bDuelPirateMusic / g_bDuelMusicPending / g_duelMusicVariant / g_duelMusic (4c735d..4c7384,
  the duel music PlayDuelIntro restarts); `g_unkSceneTriple` is now `NiPoint3 g_lightDirection` (326ae8) and
  g_sceneSavedShadow a NiPoint3; `class NiPoint3;` forward declaration.
- game/CityEconomy.h / .cpp: struct UnkSceneTriple deleted; SwapUnkSceneTriple is `NiPoint3 SwapLightDirection(const
  NiPoint3&)` (claim and u015 names rows renamed); UnkAddNodesToEffects removed (claim moved to DuelIntro.tsv, u015
  row dropped).
- Retype, textual fixes: duel/Duel.cpp (float values 2125.174f / -1764.164f, the same bits), render/SceneLighting.cpp,
  render/SceneModel.cpp, scene/PlunderScene.cpp (PLUNDER_SHADOW_* now floats 1335 / -591 / -4044, same bits),
  scene/TownInterior.cpp ({0, 0, -1}), town/Shipwright.h / .cpp (m_savedLightDirection), town/TownScene.cpp.
- game/GameTypes.h: TPF_PirateEnding0 / 2 / 3 (4 / 8 / 16; were TPF_DuelAtSunset / Night, a misreading of the test
  menu) and TPF_DeckAtNoon (32); TOP_PIRATE_COUNT. duel/Duel.h: DuelOptions::pirateEnding. ui/CareerScreen.cpp and
  duel/DuelSetup.cpp updated.
- Forwarders: TPF_DuelAtSunset / TPF_DuelAtNight enumerator aliases and a `unk20` union member in DuelOptions, both
  `TODO(handoff): remove when ui/RetirementScreen.cpp` (being written) is updated.
- Duel.cpp calls PlayDuelVictory / PlayDuelDefeat.

### Bugs and oddities (none fixed)

- RandomPirateEnding indexes its two 9-entry tables by the count of top pirates 1..9 with no plunder (0..9): 9 reads
  past them. Reachable only if all nine have no plunder while one is being fought; not shown, left.
- PlayDuelVictory writes g_topPirates[pirate].flags for topPirateOwner 1..10; 10 is past the array. Whether an owner
  can be 10 is not established; left.
- PreloadDuelAnimations is called with the last animation as its (exclusive) end: the last one loads on first draw.
- pirateEnding 1 (no caller sets it) replays the whole sequence once more.

**Next in this lane:** the lane's files are written. Open questions for the lead: the riposte candidate (user's
call); RetirementScreen's forwarders once it lands.
