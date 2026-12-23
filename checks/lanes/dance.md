# Lane: dance (handoff)

The dance with the governor's daughter (`Dance`, u009) and what sits around it, `src/dance/`.

## 2026-11-13: u010 (dance/DanceSupport), wave 3

**State: 16 functions written in two files.** 1 identical / 11 match / 0 inlined / 4 open / 0 not written.

- `src/dance/DanceSupport.cpp` (claims `DanceSupport.tsv`): `PlayDanceCamera` (18dd0), open.
- `src/duel/DuelSetup.cpp` (claims `DuelSetup.tsv`, **new file**): 192f0..1a27f, 15 functions; add
  `u010 (192f0..1a27f) -> duel/DuelSetup` to `checks/units.tsv`'s notes. Both files are in `pirates.vcxproj`.

Open, each explained:
- `PlayDanceCamera`: only the inlined constructor: the original inlines `SceneModel`'s constructor (baa30) and
  calls its loader bdca0 (and bumps `NiRefObject::ms_uiObjects`); ours calls baa30.
- `AttachCrewSwords` (19ac0): the original inlines `AttachNifAtNode` (c0cf0) four times; ours calls it.
- `DuelFightersFree` (19a60): the original inlines the first `IsSpecialDuelAnim` call (its range constants show
  as missing); ours calls it twice.
- `DuelTestMenu` (19370): the original calls `DuelOptions`'s compiler-generated destructor out of line (a610,
  named `??1DuelOptions@@QAE@XZ`), ours inlines it (the extra `operator delete` and -8 constant); `choice - 11` is
  `add eax,-0xb` there and `lea` here.

### Where the unit's edges are

- **18dd0 is the dance's** (called only by `Dance`): it plays one camera animation of dance_intro_camera.kfm
  (ids below 70) or dance_outro_camera.kfm, with music for ids 60 / 70 / 71 / 72, the floor mirrored through a
  `Reflection`, until it ends or the player skips it. It stays in `dance/DanceSupport`.
- **192f0..1a27f is the duel's** and runs straight into u011 (1a280 on, `duel/Duel`). It went to a new file,
  `duel/DuelSetup`, not to `Duel.cpp` (u011's, unwritten) and not to `DuelSupport` (the dispatch's in-progress file;
  the duel lane has since found u012 / u013 are inside `Duel`). Contents: `GetRandomDuelingSkill` (villain special
  move, called by the quests), the developer duel-test menu (19370, mutiny.pcx; no callers), Duel's helpers (cells,
  anim test, keypad, time of day / lighting, shadow points), the stage set-up shared with other scenes (sword
  models: 19ac0 is also called by u028 and u038, 19c20 by u058; shadow points by u014's rampart scene; the tavern
  interior; the stage water reflection). If the lead prefers them in `Duel.cpp`, moving them is a cut and paste.

### Header changes outside my own

All in free (provisional) headers; `buildcheck` on every one of them: the failures are all the core consolidation
(`struct1_*`, `stringp::pssStr`, `AssetStream` redefinition), none from these. The wave files that use them
(PirateCaptainEncounter, LandscapeConfig, Tavern, BattleShipMotion) compile.

- `duel/Duel.h`: `eDuelStage`, `DuelOptions` (Duel's last argument; 0x24 bytes, three Strings first), `g_duelUnkCells[90]`,
  `g_duelEnemyCharacter`; `Duel`'s prototype: `stage`, `pirateCaptain`, `DuelOptions* options`.
- `render/EffectManager.h` (`SceneModel`, being extended by several workers at once): `SetAnimationTime` (bbe10),
  `Animate` (bbf50), `m_bDrawn` (+0x24); removed the unused `FUN_004bbe10` / `FUN_004bbf50` declarations.
- `render/ShipShaders.h`: class `Reflection` (d4e60 `Release`, d4eb0 `Init`, d4fe0 `Render`; layout from them).
- `render/SceneLighting.h`: `g_pCamera`, `g_pUnkWaterArg`, `g_pUnkWorldRoot`, `g_pUnkSceneNode2/3` (CityEconomy.cpp
  declares the same locally: move to GameGlobals.h after consolidation), `PopCamera` (ae4f0), `SetFogColor` (ad730,
  the fog property's colour).
- `render/HudDraw.h`: `CreateLetterbox` (afe30), `DrawLetterbox` (afee0).
- `audio/AudioControl.h`: `FUN_004a2080(track, track2, a3, a4)`, `FUN_004a21c0()`, `g_bMusicPlaying`, `g_musicSound`.
- `town/TownScene.h`: `FUN_00488ed0(float)`, `FUN_00489130(int* sound)`.
- `render/Renderer.h`: `GetSupportedShaderVersions(unsigned int*, unsigned int*)` (compared unsigned),
  `NiNode* FUN_00500600(const char* path)`.
- `render/ShipModelParts.h`: `AttachNifAtNode` (c0cf0).
- `sailing/SailingLoop.h`: `eKeypadHighlight` (kKeypad's key bits).
- `ui/MessageBox.h`: `UnkShowMsgOrAskPlayer`'s image is `const char*`.

Forwarders: none.

### Engine / library code

None in the range. Found while reading: 134350 is `NiAVObject::UpdateEffects` and 134130
`NiAVObject::UpdateProperties` (names rows; u015's note had 134350 as UpdateProperties). The calls past the added
scene-object virtual: `NiNode::AttachChild` / `DetachChild` (+0x70 / +0x74 in the original, 4 lower in ours); I do
not call or override db0a0.

### Bugs and oddities (none fixed)

- `PlayDanceCamera`: if the camera model's allocation fails it pops a camera it never pushed and then dereferences
  the null model. Out-of-memory only; left alone.
- `DuelTestMenu`: `DuelOptions::unk20` is left unset for stages above Ship Deck 3 and for "Select Character". A
  developer menu; left alone.

### Names I am unsure of

All in `checks/provisional_names.tsv`: `PlayDanceCamera`'s parameter roles, `IsSpecialDuelAnim`,
`DuelFightersFree`, `RandomlyClearDuelCells` / `g_duelUnkCells`, `g_duelEnemyCharacter`, `g_bNotInDuelTest`,
`DuelOptions`'s fields, `eDuelLight`, `Reflection`, `FUN_004a2080`'s parameters, `g_bMusicPlaying`.

### Next in this lane

u009, `Dance` (one 13.7 KB function at 15860): it calls `PlayDanceCamera`; read its call to name the three models
(which is the player, which the daughter) and correct `PlayDanceCamera`'s parameter names.

## 2026-11-13: u009 (dance/Dance), wave 3

**State: 1 function written, whole.** 0 identical / 0 match / 0 inlined / 1 open / 0 not written.

- `Dance` (15860, `src/dance/Dance.cpp`, claims `Dance.tsv`): open, sim 0.40, only inlining: the original inlines
  SceneModel::GetRoot (the BackgroundLoad* wait), the inline SceneModel constructor (bdca0 instead of our call),
  SetUnk8000 (the -0x8000), RemoveTimedEffectsOfModel (ab3c0 walk), GetAnimationKeyTimeMs (ba7c0), SetBackgroundColor
  (kRendererPtr), TurnOnWorldLights (the lights' AttachAffectedNode), AudioManager::Pause / Resume, GetElapsedTimeMs
  (g_lastSystemTicksMs), GetCrewModelNation (725fd8 / 725fdf), rand1; and it calls PopWorldLights out of line (81180)
  where ours inlines BattleSetup.h's copy. No missing call, constant or global otherwise.
- `PlayDanceCamera` (u010's, now `(animation, player, daughter, ballroom, floorReflection)`, from Dance's calls):
  still open for the inline constructor only.

### What the unit is

15860..18cdf, the whole of u009. Layout: 18 dancers (`s_dancers`, 0x30 bytes, at 32c780; even gentlemen, odd
ladies; the player and the daughter are 0 and 1; only couples 0, 2, 4, 6, 8 are drawn), 10 step patterns of 8
(`s_dancePatterns`, 322a50), the beats from the music's .cue file (`AudioManager::LoadDanceCues` / `GetCueTimeMs`),
the bar judged a beat into the step, the daughter cueing the next step over the two beats before it, flourishes for
the right key early / late, hearts for runs of them, her reactions (anims 20 / 21), the governor and butler watching.

### Header changes outside my own

- `game/GameGlobals.h`: `g_pInterfaceRoot` (4ea008), `g_tavernBackgroundColor` (327424), `g_musicPositionMs`,
  `g_musicStartMs`, `g_danceMusicSound`; removed `g_pUnkInputDevice` (3268dc is `render/TimedEffects.h`'s
  `g_timedEffects`, a TimedEffectList; game/CityEconomy.cpp now calls `ClearTimedEffects(&g_timedEffects)`, and
  `FUN_004ab230` (= ClearTimedEffects) left platform/MovieAndGamepad.h).
- `audio/AudioManager.h`: inline `GetCueTimeMs(cue)`.
- `render/EffectManager.h`: `SceneModel::BlendAnimation` (bbea0, replaces `FUN_004bbea0`); bbc10's a8 is the
  animation. `render/TimedEffects.h`: `g_timedEffects`.
- `scene/CrewModels.h`: FUN_00482200 (governor) / FUN_004826a0 (butler) typed; `g_bCrewModelHasPirateNation[8]`
  (325fd8) and the inline `GetCrewModelNation(kind, city)` (also inlined by 82a00 CreateCrewModel and u058).
- `audio/AudioEmitters.h`: `FUN_004a77e0(int score, int beauty)`. `render/ShipModelSetup.h`: `FUN_004be140(model, a2)`.
- buildcheck: my headers fail nothing of their own. Open across the tree, not mine to fix: `src/duel/Duel.cpp` (in
  progress) uses `g_pUnkOverlayNode`, which menu/IntroScene.h no longer declares: it is 4ea008, now
  `g_pInterfaceRoot` in GameGlobals.h (scene/PirateCaptainEncounter.h still has the old name). Input.h was mid-edit.

No forwarders. No "after consolidation" blocks left in the lane's headers. I do not call or override db0a0.

### Bugs

Under PIRATES_BUGFIX (NOTES 2026-11-13): PlayDanceCamera's failed camera allocation (return false instead of the
stray PopCamera and the null read); Dance's leaked governor and butler models (deleted). Left alone: see NOTES.

### Names I am unsure of

In checks/provisional_names.tsv: the Dancer fields, the step names (left / right may be mirrored), the cue and
reaction animation ids, the three file statics, the music globals, GetCrewModelNation's table, g_tavernBackgroundColor
(probably NiColor::BLACK).

### Next in this lane

Nothing left in u009 / u010. The dance's callers: dd82 (u006, the governor's visit) passes beauty = daughterBeauty
% 4. If the lead wants Dance closer: the inline SceneModel constructor (u083) is the largest single difference.
