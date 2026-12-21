# Lane: gamesound (handoff)

The game-side sound code above the audio manager (audio/AudioManager.h) and the checked wrappers (audio/GameAudio.h,
the town worker's u060): the scene music, the sailing world's ambience and listener, the sneak game's town, the ship
battle's and the duel's sounds, ambience by time of day. Units u072, u073, u074, then u070.

## u072, 2026-11-13: AudioControl (the scene music, sailing and sneak sounds)

**State:** 22 functions, all written, `src/audio/AudioControl.cpp` / `.h`. 0 identical, 9 match, 5 inlined, 8 open,
0 not written.

### Open, why

- a2080 `PrepareMusic`, a3b20 `StartPirateHunterMusic`: the original inlines `AudioManager::PlayStreamed2D` /
  `QueueMusicTrack` / `PlayMusic` (bodies in AudioManager.cpp; ours calls them).
- a24b0 `StartSailingSounds`, a29c0 `StopSailingSounds`, a4340 `StopSneakSounds`: the original inlines
  `PushScene` / `PopScene` (context constant-folded: sailing 3, town 0), `SetSound2DPitch`, `SetSound3DPitch` and
  GameAudio's `QueuePlaySound3D` (88a80, out of line in GameAudio.cpp).
- a3c40 `PlayLandmarkSound`: the original inlines `QueuePlaySound3D`.
- a39e0 `UpdateStormSounds`: the original calls `StopSoundGroup` out of line here (a0430) and inlines it everywhere
  else; ours inlines it (I moved its body into AudioManager.h, see below).
- a44e0 `UpdateSneakSounds`: only the listener's down vector: the original stores (0, 0, 1) and negates it with FCHS,
  cl folds `-up` to a -1.0f constant. Same values.
- The "inlined" ones (a3db0, a3f10, a2d50, a4140, a4880) differ only by the members above / the last recursive call
  of `FloodGuardSteps`, which LTCG turned into a loop.
- Moving more AudioManager members into AudioManager.h (plain `inline`, as PlayMusicIfIdle and StopSoundGroup are)
  would close most of these: SetSound2DPitch, SetSound3DPitch, SeekSound3DWithPitch, SetSoundGroupVolume,
  SetSound3DPosition, PlayStreamed2D, QueueMusicTrack, PushScene, PopScene, PlayMusic. Not done: the audio lane's
  worker was renaming the Sound slots in AudioManager.cpp (SetPitch) while I worked, and the inline-visibility pass
  owns the trade-off (the dispatcher a1780 calls them out of line).

### Where the unit is

a2080..a49c0 as dispatched; one coherent group (music, sailing, sneak town). a8020 `StopTownDialogSounds` (u074) is
already inline in audio/GameAudio.h (town worker).

### Header changes outside my own

- audio/AudioManager.h: `__forceinline` post-only members for the commands that have no member (each inline in the
  original wherever posted): `QueueListenerPosition` (0x01), `QueueDopplerFactor` (0x04), `QueueSetUnk40` (0x05),
  `QueueMusicCues` / `QueueClearMusicCues` (0x17 / 0x18), `QueueResumeSound` (0x1d, markStart), `QueueSoundGroup`
  (0x22, skipped while m_queueDisabled). `StopSoundGroup`'s body moved there from AudioManager.cpp (plain `inline`;
  its claim a0430 stays in AudioManager.tsv: check the gate still finds an out-of-line copy).
- game/GameGlobals.h: `g_unkLandingPartyObjects` is `SceneModel*[]` (was int).
- Callers updated (free files): game/CityQueries.cpp (StopSeaAmbience, StartLandSounds(true), StartSeaSounds(true):
  the second argument it passed to a3f10 is not the original's, which takes one flag in AL), game/GameState.cpp
  (Start/StopSailingSounds), game/MonthlyUpdate.cpp (UpdateSailingSounds(model, -1): the old call passed a bogus 0.0
  first).
- buildcheck audio/AudioControl.h: no errors from these changes (the failures are render/Sky.h, AudioManager.cpp's
  SetPitch, sailing/SailingRender.cpp's SpyGlass: other workers' edits in progress).

### Forwarders (TODO(handoff), in AudioControl.h)

FUN_004a2080 / FUN_004a21c0 (dance/DanceSupport, duel/Duel, menu/IntroScene, scene/MaroonAndPrison,
scene/PirateCaptainEncounter, scene/PlunderScene, town/TownLeaders), FUN_004a22f0 (ui/CareerScreen), FUN_004a24b0 /
FUN_004a29c0 (sailing/SailingLoop, town/TownMenu, ui/CareerScreen), UnkHandleTurnRateChange (sailing/MoveShip),
FUN_004a3db0 / FUN_004a3f10 (quest/Missions; the latter's second argument is dropped), FUN_004a3c40
(sailing/FleetAndLandmarks), FUN_004a44e0 (sneak/SneakAroundTown), FUN_004a49c0 (sneak/SneakSupport).

### Requests from other lanes

- The 0x13 posts: all files but quest/TreasureMaps.cpp (quest lane, in progress) already use QueueMusicIfIdle /
  QueuePlayMusicIfIdle.
- The queued music cue: dance/Dance.cpp (in progress) posts 0x1d by hand: `g_audioManager.QueueResumeSound(
  &g_danceMusicSound, true)`; its 0x11 post is `g_audioManager.StartMusicTrack(true, track, 100, &g_danceMusicSound,
  variant)` (m_musicStartTime = -1 included). town/TownMenu.cpp's PlayTownAmbience is `QueueSoundGroup(group, -1,
  &g_townAmbience, -1.0f)`.
- battle/ShipBattleCore.h's corrected-prototype block (a5740 / a60e0 / a6680): left for u073.

### Bugs

- Fixed (PIRATES_BUGFIX, NOTES.md): `UpdateSailingSounds` reads the listener position / direction uninitialised
  when the model or the camera is NULL.
- Left: `StartPirateHunterMusic` places sound 0x1a at hi coordinates (every other 3D position is hi / 1000); the
  three timers add GetElapsedTimeMs() (time since start) per frame.

### Names I am unsure of

checks/provisional_names.tsv (u072 rows). Command 0x29 "SetSound2DPitch" carries a volume in every u072 use (NOTES).
`g_sneakUnkAudioState` (sneak lane's) is the sneak music state last played.

### Next: u073 (read, not written)

What I read of u073 (asm lines 1..2000), for its worker:
- a4a40 `StartShipBattleSounds`: time 8c739c; clears 8c73c8, g_bUnkSound16On / WasOn, 8c73b8 / b9, 8c73c4 = -1; two
  records at 8c73a0 {float -1, float -1, int 0} (the hit sounds' timers, a60e0 / a6210); 8c73ba = enemy ship
  (g_battleShips[4]) career 1 or maneuverability > 2 (the music: 0x53 else 0x4c); for 4 ships: 8c73cc[i] = -1 (hull
  damage seen), ForgetSound3D(&8c73f4[i]) (the fire sound), 24 records {Sound3D* sound, int script, int altitude} at
  8c7408 + i * 0x120 (sound forgotten, script -1), Sleep(40) after each ship; ForgetSound3D on the 40 cannonball
  handles (g_cannonBalls + 0x34, stride 0x40, 8b9a14..8ba414); QueueStopAllMusic(0); 8c73c0 = 8c73bc = time;
  ForgetSound3D 8c73f0, 8c73ec, ForgetSound2D 8c73dc, ForgetSound3D 8c73e8, 8c73e4, 8c73e0; PushScene(AS_ShipBattle)
  inlined; QueueDopplerFactor(1.5), QueueSetUnk40(0.001); QueuePlayMusic(0x53 / 0x4c, false, 1.0, false, -1 ...);
  QueuePlaySound3D(0x42, (0,0,0), ..., &8c73e8) then SetSound3DPitch(true, 0x42, &8c73e8, 0).
- a5270 `StopShipBattleSounds`: per ship: fire sound (script 0x2e) stopped and released when 8c73cc >= 25; each record
  QueueStopSound3D(&sound, script, -1) + ReleaseSound3D (inline), script = -1; wait for the queue (Sleep 1); release
  the cannonball handles (89210 out of line); QueueStopSound2D(&8c73dc, -1, -1); release 8c73f0, 8c73ec (3D),
  8c73dc (2D), 8c73e8, 8c73e4, 8c73e0 (3D) inline; QueueClearMusicCues; a bare 0x15 post (no IsInitialised check:
  add a member post); AttachListener(true, NULL); QueueDopplerFactor(0), QueueSetUnk40(1.0); PopScene inlined.
- a5740: the player's ship each frame: listener (camera +0x5c vs 8e8f10 under GF_Unknown6, else a cross product of
  8e8f10.. / 8e8f1c.. through a9630 (u074) and 85a138), a6210, the cannonballs' wind (script 0x2d at their
  positions), the ship's speed (0x30 on 8c73e8, -44100 * speed - 11025), 0x37 on 8c73e4 like u072's 0x16, the
  records' altitude test (0x27 FadeOutSound3D 3.0 when a ball drops), and 0x45 at the model after 500 ms of 8c73c4.
- a60e0 (hull hit: ECX side, EAX slot): fire sound 0x2e at the hull (88c30) once hull damage reaches 25; hit timers;
  a62f0 (EAX slot, ECX side, ESI / EDI helm before / after): the battle's rudder sound 0x32 on 8c73ec as u072's
  PlayRudderSound; a6490 (EAX shot type, EBX the record, model by value): 0x26 / 0x33 / 0x34 at the model via 88c30;
  a6500 (EAX battle ship): broadside 0x25..0x40 by guns loaded (+0x44) and flags (+0x68 bits 6, 7); a6680: ship type
  -> sound set (byte table 0x4a66ec, jump table 0x4a66c8, 27 cases, values 0..8).
- a6710 (duel start, EAX intro), a68d0 (duel end, EBX location): 8c735c..8c7394 handles, music tables 0x70bd78 /
  0x70bd9c (rows as u072's MusicCue), PushScene(location + 3) out of line, PopScene(location + 3) out of line.

Then u074 (TimeOfDayAudio, 28 functions) and u070 (9b080 `AudioManager::PlaySoundByName`, 16 KB): not started.

## u070, 2026-11-13: audio/SoundNames (AudioManager::PlaySoundByName)

**State:** 1 function, written whole, `src/audio/SoundNames.cpp` (no header of its own: the member is declared in
audio/AudioManager.h; the provisional `audio/SoundIds.h`, included by nobody, is deleted; `checks/units.tsv` u070 ->
audio/SoundNames; claims `checks/claims/SoundNames.tsv`). Verdict `inlined`: ours calls the name test
(`SoundNameIs`, `_strnicmp(name, sound, strlen(name))`) and GetRoughDistanceFromComponents out of line where the
original expands them at each of the 229 tests.

- What it is: by the context loaded last (`m_loadedContexts.back()`, not the scene stack), a chain of name tests,
  one sound each: sailing (3D: geyser only on land within 5000 of the landing party, always queued; thunder by
  g_unkFlagshipStormDistLevel, level in the last int; hit ground / throw dirt), dance (2D 0x99..0x9d), town = sneak
  (3D 0xb1..0xc5), the duel contexts (3D; the opponent's voices `g_duelOpponentSounds * 5 + 0x87 / 0x88`; in the
  tavern, DST_Tavern, hits and misses add a queued sound at (-1, -1, -1)), the mansion (2D; the governor's lines on
  g_unkDialogSound4, the daughter's on g_unkDialogSound3), the tavern (2D on g_unkMerchantSound), Carib (2D on
  g_unkMerchantSound; the shipwright's and merchant's lines get the visited city's nation in unk5), the ship battle
  (SHIP_EXPLODE, queued). The text keys of the animations are the callers' names (GameAudio's 88880, command 8).
- The name test compares strlen(name) characters: a name that is the start of a sound's name matches it (an empty
  name matches the first). Left alone: no caller is known to pass a prefix.
- Order of the tests is the original's (compared string for string with the decompiler's order); the duel's shared
  tails (thunder, voices, the tavern echoes) are written as one call per name.

## u073, 2026-11-13: SceneSounds (the ship battle's, the duel's and the dance's sounds)

**State:** 23 functions, all written, `src/audio/SceneSounds.cpp` / `.h` (was the provisional audio/AudioEmitters.h,
deleted). 3 identical (a72c0, a7220, a73c0), 14 match, 3 inlined (a5270, a6fc0, a76c0), 3 open, 0 not written.

- Open: a4a40 StartShipBattleSounds, a7610 StartDanceSounds: inlining only (PushScene, PlayMusic, SetSound3DPitch,
  QueuePlaySound3D are inline in the original). a5740 UpdateShipBattleSounds: inlining, plus the original's three
  dead NiPoint3::Length calls (a9630) in the listener branch, left out (NOTES).
- Register arguments read from the listing (claims notes): a60e0 side ECX / slot EAX; a62f0 side ECX, slot EAX, old
  helm EDI, new helm ESI; a6490 shot type EAX, record EBX; a6500 ship EAX; a6680 type EAX; a6710 / a69b0 intro EAX;
  a6ec0 script EAX; a74d0 stage ESI; a77e0 score EAX, beauty ECX. Every caller's argument order checked.
- Names: script ids are the CSVs' rows (NOTES). a74d0 is not PlaceSceneModel: it plays the fountain at the stage's
  "dummy_audio_01" (PlayDuelFountainSound; u011's names row changed). a69b0 is PlayDuelPhaseMusic(intro, phase 1 /
  3 won / 4 lost, firstAnim, ending). The duel music globals are the duel lane's names in game/GameGlobals.h
  (g_bDuelPirateMusic, g_bDuelMusicPending, g_duelMusicVariant, g_duelMusic).

### Header changes outside my own

- audio/AudioManager.h: `QueueStopAllMusic(float)` member (the 0x15 post without the initialised test; a5270, a76c0).
- battle/ShipBattleCore.h: CannonBallSound::unk8 is `altitude`.
- game/GameGlobals.h: g_danceMusicSound is Sound2D* (was int).
- Callers renamed (textual): battle/BattleSetup.cpp, battle/ShipBattleCore.cpp, battle/BattleCannon.cpp (include),
  dance/Dance.cpp, duel/Duel.cpp, game/CityEconomy.cpp, and duel/DuelIntro.cpp (in progress, duel lane u014:
  include line, FUN_004a69b0 -> PlayDuelPhaseMusic, FUN_004a6d50 -> UpdateDuelSounds only).
- dance/Dance.cpp: the two prepared swaps (StartMusicTrack(true, track, 100, &g_danceMusicSound, variant);
  QueueResumeSound(&g_danceMusicSound, true)).
- For the duel lane: DuelIntro.cpp's ResumeDuelMusic posts PlayMusicIfIdle with fadeTime 1.0f; a6d50's copy has
  0.0f (unk5 true, unk7 false). Check against your listing.

### Forwarders

All eleven of u072's forwarders in AudioControl.h are gone; their callers use the real names (DanceSupport, Duel,
IntroScene, Missions, MaroonAndPrison, PirateCaptainEncounter, PlunderScene, WeddingAndLostCity, SneakAroundTown,
SneakSupport, TownLeaders, TownMenu). Missions' StartSeaSounds call drops the bogus second argument.

### Bugs

- Fixed (PIRATES_BUGFIX, NOTES): UpdateDuelMusic compared with the wrong music (a command a frame; nothing audible).
  StartPirateHunterMusic (u072's a3b20): the hunter's sound at hi instead of hi / 1000; **audible**: the sound now
  plays at the hunter.
- Not fixed, for the lead (NOTES): the three AudioControl timers adding GetElapsedTimeMs(); the sneak music's 5 s
  hold is lost after the first seconds (audible).

### Not done (lead's change of priorities)

The AudioManager inline-members pass was dropped. Command 0x29 / 0x30's "pitch": in u073, 0x30 carries the wake's
speed level 0..1 and 0x2b (SetSound3DPitch) 0.0 at the wake's start: the same volume-like use as u072's. Sound.h no
longer has SetPitch (the audio lane's mid-edit); left to that lane.

## u074, 2026-11-13: LandBattleSounds (partly)

**State:** a86a0..a9600 written, `src/audio/LandBattleSounds.cpp` / `.h`, 14 claims (RandomBelow inline in
TimeOfDayAudio.h, RandomUnit's body here). Not gated: terrain/Terrain.h did not compile at the time (another
lane's edit, C2555 OnContextLoaded). a9630 is NiPoint3::Length (engine, not transcribed); a96a0 / a9770 are the
land lane's.

- Register arguments: a8ed0 unit EAX; a8fb0 unit ECX, melee AL; a9020 result ESI, unit EBX, figure on the stack;
  a90a0 / a91e0 / a9270 unit EAX. PlayLandUnitRoutSound's bool picks the pirates' cheer (0xd9), so it is
  `piratesCheer` (the land caller's `side == 0` / `side != 0` as written).
- The listener (a8a70) is above the point looked at, at the camera's height, facing down.

**Not written:** a7840..a85a0 (FUN_004a7840, a78a0, a7a40, a7bc0, a7cd0, a7ee0, a8050, a82b0, a8420, a85a0): the
town scenes' sounds (tavern, governor, leaders, town menu, career screen) and the two menus' (u049 / u050). Read
only a7840 (picks 4c8200: the city's nation + 11 for small towns, + 7 for the type-7 locations) and a78a0 / a7a40
(the town scene start / stop: ForgetSound2D(4c7330), music cues 30bdc0, PushScene(AS_Carib),
AttachListener(camera), sound group 12 on 4c732c for scene types 5 / 6). Still declared provisionally in
audio/TimeOfDayAudio.h. Next in this lane: these ten, then u070.

## u074 (rest), 2026-11-13: TownSounds (the town's scenes and the introduction's tavern)

**State:** a7840..a85a0, 10 functions, all written, `src/audio/TownSounds.cpp` / `.h`, claims `TownSounds.tsv`.
0 identical, 1 match (a7840), 2 inlined (a78a0, a8420), 7 open, 0 not written. The lane's units are all written.

- Open, inlining only: the original inlines `PushScene` / `PopScene` (scene constant-folded) and
  `AudioManager::PlayMusic`'s queued branch; ours calls them. a7bc0 `UpdateTownListener`: only the up vector's
  address (`ADD ECX,0x110` against our displacement).
- What they are (names rows in checks/names/u074.tsv): a7840 PickTownMusicVariant (g_unkTownSceneArg = the town's
  nation, + 11 for a colony with wealth below 50, + 7 for a settlement); a78a0 / a7a40 Start / StopTownSounds(keepMusic)
  (AS_Carib, the listener at the camera, group 12 Carib_IndianVillage for variants 5 / 6 = Indian village / Jesuit
  mission); a7bc0 UpdateTownListener; a7cd0 / a7ee0 Start / StopMansionSounds (AS_Mansion, music 9
  Carib_Town_GovMansion_Music, contexts MansionDau / MansionGov loaded with the daughter's / governor's file variant);
  a8050 / a82b0 Start / StopTavernSounds (AS_Tavern, music 8, contexts TavernSpeech / TavernStrange with their
  variants, group 9 Carib_Tavern); a8420 / a85a0 Start / StopIntroTavernSounds (callers LoadIntroTavernScene and its
  unload, menu/IntroScene: AS_Opening, group 13 Opening, music 7 in the pirate variant 4). Script and group numbers
  are the rows of unpacked/Pak6/audio2dscripts.csv and unpacked/Pak5/audiosoundscapescripts.csv (0-based after the
  header). The cue table 30bdc0 is music 7..11 with sound ids 50..54.
- `AudioManager::LoadSoundContext`'s second argument is the sound files' variant (SharedSoundData::Init's offset;
  -2 at most callers); the mansion and tavern pass the town's nation / beauty through it. Not renamed in
  AudioManager.h (the audio lane is editing it).
- No register arguments: all ten take theirs on the stack. Every caller's order checked against the listings
  (u002 54a0, u004 Tavern 6f60.., u005 c7fb, u006 Governor dd82.., u007 TownMenu, u028 CareerScreen, u049 / u050):
  the existing FUN_ calls were right; renamed to the new names, 0 / 1 written as false / true.

### Header changes outside my own

- core/MathUtil.h: `RandomBelow` (inline) and `RandomUnit` (body in LandBattleSounds.cpp) moved here from
  audio/TimeOfDayAudio.h; LandBattleSounds.cpp, SceneSounds.cpp, SharedSoundData.cpp, render/WaterSparkle.cpp include
  it. checks/claims/LandBattleSounds.tsv and provisional_names.tsv rows updated.
- audio/TimeOfDayAudio.h is a one-line forwarder to core/MathUtil.h, `TODO(handoff)`: audio/Sound.cpp (the audio
  lane's, being edited) started including it while I worked. Delete it when Sound.cpp includes core/MathUtil.h.
- Callers renamed, include line swapped to audio/TownSounds.h (textual): game/GameState.cpp, menu/IntroScene.cpp,
  town/Governor.cpp, town/Tavern.cpp, town/TownMenu.cpp, ui/CareerScreen.cpp; town/TownLeaders.cpp's unused include
  dropped. buildcheck core/MathUtil.h, audio/TownSounds.h, audio/TimeOfDayAudio.h: all pass.
- duel/DuelIntro.cpp: ResumeDuelMusic's fade back to 1.0f. Checked both listings: PlayDuelIntro's inlined 0x13 posts
  (u014, 251f8 / 2552e) store values[0] = 1.0; a6d50's QueuePlayMusicIfIdle call pushes 0.0. SceneSounds.cpp's 0.0f
  is right, DuelIntro's had been changed to 0.0f.

### LandBattleSounds gated

14 claims: 0 identical, 10 match, 1 inlined (a86a0), 3 open (inlining only: a88d0 PopScene, a90a0 PlayMusic,
a8cc0 QueuePlayOrResume3D / GetLandFigureSoundPosition). One real difference fixed in a8cc0 UpdateLandUnitSounds:
the original moves a playing unit's sound only when the audio system is initialised (a silent IsInitialised test
before the 0x25 post); ours posted unconditionally.

### Bugs

None found in these ten. Oddities left: StopTownSounds / StopMansionSounds / StopTavernSounds stop the music twice
(the manager's unchecked 0x16 post, then GameAudio's checked one); g_introTavernSound is only forgotten and
released, nothing plays into it.

### For other lanes

- g_unkTownSceneArg (4c8200) is the town music's variant (g_townMusicVariant would be the name; g_unkPrevTownSceneArg
  likewise); not renamed: sailing/MapCells, sailing/SailingRender and the town files use it. TOWN_MUSIC_SETTLEMENT /
  TOWN_MUSIC_POOR_COLONY in audio/TownSounds.h are MapCells' + 7 / + 11.
- town/Governor.cpp's `s_governorDuelMusic = 9` is Carib_Town_GovMansion_Music, `s_governorWeddingMusic = 7` and
  TownMenu's `s_townMusic = 7` Carib_Town_Main_Music.
