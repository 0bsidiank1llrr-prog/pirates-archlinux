# Lane: audio (handoff)

The game's sound layer: the definition tables (CSV), the audio manager and its command queue to the audio thread,
the audio system over Miles 6.6 (`mss.h`, SDK source in `milessrc/`), sounds, streams, emitters, listener.
Units u068..u074 and u130..u134.

## u068, 2026-11-13: AudioDefines (and AudioManager)

**State:** 12 functions, all written, two files. 0 identical, 2 match, 0 inlined, 10 open (every open one read and
explained below), 0 not written.

- `src/audio/AudioDefines.cpp`: `LoadAudioDefines` (98b50), `LoadAudio2DScripts` (99810).
- `src/audio/AudioManager.cpp` (new file): 983f0..98a50, ten members of the audio manager plus `GetMovieVolume`.

### Where the unit really is

The range is two things. 98b50 and 99810 are the CSV loaders (AudioDefines.csv, Audio2DScripts.csv); they fill
`g_audioSystem`'s tables directly (free functions, not members). 983f0..98a50 are members of the **audio manager**
(`g_audioManager`, rva 4e67b0; the object every caller loads into ESI/EAX/EDI as 0x8e67b0), so they went into the new
`src/audio/AudioManager.cpp` / `.h` (please add the file to `checks/units.tsv` notes: u068's 983f0..98a50 ->
audio/AudioManager). The manager's other members are elsewhere:

- **u067's tail (97d30..983ef) is audio, not sailing/SeaLife:** 97d30 is the audio thread's Run (vtable 30ab5c, a
  `Thread` subclass, deleting dtor a12b0), 97e60 the manager's constructor, 97f10 its destructor, 97fd0 `Init`
  (frees the vectors, calls d4500, `LoadAudioDefines`, `LoadAudio2DScripts`, 9a010, 9aa50, `InitAudioSystem`,
  starts the thread, posts six 0x1e commands for 8c8270..8c8288, `ApplyFn`), 98260 the shutdown (six 0x1f
  commands). They belong in audio/AudioManager.cpp.
- u069's 9aed0 / 9af70 are `AudioManager::LoadSoundContext` / `UnloadSoundContexts` (declared in AudioManager.h;
  removed from Audio3DScripts.h). u069's 9a010 is the Audio3DScripts.csv loader, the same shape as mine: it belongs
  in AudioDefines.cpp (and 9aa50 probably too: check its file name string).
- u071: a14b0 `AudioQueue::Post`, a15a0 `AudioCommand::operator=` (compiler-generated), a0b70
  `GetSceneSoundContext`, a1230 `AudioSettings::Reset`, a1780 the audio thread's command dispatcher (switch on
  `AudioCommand::type`, 0..0x32), a16b0 its loop over the queue, a13c0 the queue statistics (remarks).

### The model (lane types, defined once)

- `audio/AudioSystem.h` (u130's header, partly written): `class AudioSystem` (vtable 312e08, 27 slots: Init 0,
  Update 4, GetTime 5, IsInitialised 6, GetListener 14, Pause 20, Resume 21, deleting dtor 26; the rest `UnkN`
  with unknown signatures), its fields at +0x548 (sound defines), +0x550 (context masks), +0x728 (2D scripts),
  +0x744 (volume channels), +0x74c..+0x76c (the name lists), the rest padding; `AudioSettings` (0x50), `VolumeChannel`
  (with the recursive inline `Chain`; the out-of-line copy is 12c150), `eVolumeChannel`, `AudioListener` (vtable
  313238, u133: SetNode slot 2, SetTransform slot 9). The lookups 129f10 / 129f60 / 12a060 are
  `AudioSystem::FindSoundType / FindSoundId / FindLoadType` (u131 range).
- **Virtual calls on the audio system go through `GetAudioSystem()`** (an inline returning a reference to
  `g_audioSystem`). The original dispatches them through the vtable at 0x8ecd78; calling them on the object
  directly makes cl devirtualise them. Fields: `g_audioSystem.m_...` directly.
- `audio/AudioQueue.h` (u071's header, partly written): `AudioCommand` (0x64: type, time, int args[8], float
  values[4], void* objects[4], NiPoint3 points[2], String text; the block grouping is what the compiler's copy
  constructor 985e0 shows), `eAudioCommand` (only the six values I could name), `AudioQueue` (100 commands, write
  index, read index; `Post`, inline `Pending`), `GetSceneSoundContext`.
- `audio/AudioManager.h`: `AudioManager` (thread, queue at +4, Mutex at +0x271c, 3D driver name, vector of loaded
  contexts at +0x2728, scene stack vector at +0x2738, pause count / flag, then unknowns to +0x275c), `eAudioScene`,
  `IsAudioAvailable()` (the "system initialised and (not quitting or g_bAudioDuringQuit)" test that Post, PushScene
  and PopScene inline). `std::vector<int>` is VC7.1's (16 bytes); a0d90 is `vector<int>::push_back`.
- `audio/AudioDefines.h`: `eSoundContext` (the 28 "In ..." columns), `SoundDefine` (0x4c), `Script2D` (0x40), counts.

### Open functions, why

- 983f0 `Set3DAudioDriver`, 984a0 `InitAudioSystem`: the original inlines `String::operator=` (its body, Assign:
  SetLength / Clear / memmove); ours calls it. 983f0 has no NULL test of the source where 984a0 has one; both written
  as `=`.
- 98570 `Pause`, 98670 `Resume`, 986e0 `AttachListener`, 987a0 `SetListenerTransform`: only `+operator_delete
  +0xfffffff8`, the destructor of the local `AudioCommand`'s empty String. The original folds the empty-buffer test
  away because its `g_emptysStr` / `g_emptyStr` are one object; ours declares two (core/String.h). For core:
  making them one object (a struct of header + chars) would remove this from every caller of `String()`.
- 98850 `PushScene`: the original inlines `GetSceneSoundContext` as a jump table (one case body per scene); ours
  calls it. Same behaviour.
- 98a50 `PopScene`: `+0xffffffff` is the `!= -1` test the original turns into the 0..15 switch.
- 98b50, 99810: loop-shape constants only (strength-reduced row offsets); `CsvTable::Get` is inlined eight times
  in the original and then called out of line (fb1f0), ours calls it everywhere. No callee or global differences.

### Header changes outside my own

AudioSystem.h, AudioQueue.h (written parts above), Audio3DScripts.h (dropped 9aed0 / 9af70), SharedSoundData.h
(dropped 129f10, 129f60, 12a060, 12c150). buildcheck: all pass. No forwarders.

### For off-limits files (after consolidation)

- core/CsvTable.h: an inline `int GetInt(int row, int column) const` (`!m_unk4 || text ? atoi(text) : 0`), written
  as `CsvTable_GetInt` in AudioDefines.h; `m_unk4` means "a missing cell reads as 0" (all three loaders pass true).
  `Get` itself was inline in the original (inlined eight times per loader, fb1f0 its out-of-line copy).
- game/GameGlobals.h: `g_duelOpponentSounds` (4c7354), `g_bAudioDuringQuit` (4cac26), declared in AudioManager.h.
- core/String.h: the single empty-string object (above).

### Engine / library code in or near the range

a0d90 `std::vector<int>::push_back`; a15a0 and 985e0 are compiler-generated (`AudioCommand` assignment / copy
constructor; I claimed 985e0 since our compile emits it out of line too).

### Bugs and oddities (none fixed)

- `PopScene` reads `m_scenes.back()` after the pop without checking that the stack is not empty.
- `GetMovieVolume` dereferences `GetChannel()` without the NULL test (fine: there are always 5 channels).
- `AttachListener` posts the node as a raw pointer and then releases its reference: the queued command holds no
  reference of its own (the dispatcher AddRefs when it runs it). Safe only while the caller keeps the node alive.
- `LoadAudioDefines` leaks the lists it allocated when a header check fails, leaving `g_audioSystem` half filled.

### Names I am unsure of

`GetMovieVolume`, the scene / context names, `AttachListener` / `SetListenerTransform` and the listener slots,
`g_bAudioDuringQuit`, `g_duelOpponentSounds`, every `m_unk*` (listed in checks/provisional_names.tsv).

### Next in this lane

Start with u071 (AudioQueue): `Post` (a14b0), the dispatcher a1780 (it will name the remaining `eAudioCommand`
values and the `args` / `values` / `objects` slots) and `GetSceneSoundContext`; then u067's tail into
AudioManager.cpp (constructor, destructor, Init, shutdown, the thread's Run) and u069 (LoadSoundContext,
UnloadSoundContexts, the Audio3DScripts loader into AudioDefines.cpp). u130's worker should replace the `UnkN`
slots of `AudioSystem` and its padding with the real members.

## u071, 2026-11-13: AudioQueue (and the rest of AudioManager)

**State:** 44 functions written (u071's 39 game functions and u067's five audio ones), three files. 0 identical,
10 match, 1 inlined, 33 open (all read and explained below), 0 not written. Library code in the range: listed below.

- `src/audio/AudioQueue.cpp` (new, claims `AudioQueue.tsv`): the remark wrapper a12f0, `AudioQueue` constructor /
  destructor / `Close` (statistics) / `Post` / `Process` (a1330..a16b0), `AudioCommand::operator=` (a15a0, the
  compiler's), `ExecuteAudioCommand` (a1780, the dispatcher).
- `src/audio/AudioManager.cpp` (claims appended to `AudioManager.tsv`): `AudioThread::Run` (97d30) and its deleting
  destructor (a12b0), the manager's constructor / destructor / `Init` / `Shutdown` (97e60..98260, u067's tail), the
  27 sound members 9eff0..a0ac0, `GetSceneSoundContext` (a0b70), `LoadDanceCues` (a0c00).
- `src/audio/AudioSystem.cpp` (new, u130's file, claims `AudioSystem.tsv`): only `AudioSettings::Reset` (a1230).

Please add to `checks/units.tsv` notes: u067's 97d30..98260 -> audio/AudioManager; u071's 9eff0..a0c00 and a12b0 ->
audio/AudioManager, a1230 -> audio/AudioSystem.

### Where the unit really is

9eff0..a0ac0 are `AudioManager` members, one per queued command: called with `queued` set they post the command
(`this` + 4 is the queue), the dispatcher calls them again with it clear and they act. Every command type is now
named after its member (`eAudioCommand`, AudioQueue.h). The handle arguments are the caller's `Sound**`: 2D ones are
checked through the sound's slot 51 (`GetScript2D`, the row at +0x5c), 3D ones through slot 60 (`GetScript3D`).
a0b70 and a0c00 are the manager's too; a1230 is the audio system's settings. a0d90..a1200 is library code.

### Open functions, why

- The 27 sound members, `Init`, `Shutdown`: only `+operator_delete / +0xfffffff8`, the destructor of the local
  command's empty String. Most likely the original drops it because LTCG sees that the out-of-line copy constructor
  (985e0) leaves the source alone, which a single TU cannot see. It is not the two empty-string objects u068
  suspected: core has made them one and the destructor is still there (u068's Pause / Resume / AttachListener /
  SetListenerTransform are open for this same reason).
- `Init` also: the two vectors are released with the swap idiom; the original inlines `vector::_Tidy` (free, zero
  the three pointers), which no public member does. Same behaviour.
- 97d30 `Run`: the original inlines `Thread::Wait` (the context mutex) and `ExitIfCurrent`; ours calls them.
- 97e60 constructor: only `-CxxThrowException +CxxThrowException` (the Mutex's `throw -1`, the import named twice).
- a12b0: the original inlines `~Thread` (`CloseHandle` of the exit semaphore); ours calls core's out-of-line one.
- a0c00 `LoadDanceCues`: on the failure path the original calls 12fb0 (`String::Free`, identical code to the
  destructor, folded), ours the out-of-line destructor 12c90.
- a15a0 `AudioCommand::operator=`: the original inlines `String::operator=` down to the resize; ours calls
  `SetLength` / `Clear`.

### Header changes outside my own

- `audio/AudioSystem.h`: `m_music` (`MusicPlayer`) at +0x518, `m_scripts3D` / `m_script3DCount` at +0x730,
  `m_startPosition` at +0x798 (the class is bigger than 0x770: 1281c0 writes +0x798, slot 9 uses +0x7d4); members
  `PlayScript2D` 1281c0, `PlaySoundFile2D` 1283d0, `PlayScript3D` 1285f0, `PlaySoundFile3D` 128a10,
  `PlaySoundGroup` 128d50, `PlayMusic` 128e70, `PlayMusicIfIdle` 128ee0, `FreeNameLists` 129b50 (FUN_ lines
  dropped); slots `Unk23(float)` / `Unk25(float)`; inline `GetSoundDefine`, `CheckAudioSystem` (the "not properly
  initialized" remark every system call inlines); `OutputSoundRemarksF3(int level, const char* format, ...)` (level
  in EAX); listener slot 7 is `SetPosition`.
- `audio/Sound.h` (u133): `Sound`, `Sound2D`, `Sound3D` (one assumed base; see provisional names), `MusicPlayer`
  (12f700 `Play`, 12faf0 `Stop`, 12fbb0 `StopSound`, 12fd80 `SetVolume`), `MusicTrack`.
- `audio/SharedSoundData.h` (u131): `SoundGroup` (12c350 `StopAll`, 12c4a0 `FadeOut`, 12c4d0 `SetVolume`); 129b50
  moved to AudioSystem.
- `audio/SoundStreams.h` (u132): 12c980 is `MakeSoundFileName(name, extension, variant)` (variant in ECX).
- `audio/Audio3DScripts.h` (u069): `Script3D` (0x58, `id`, `soundId`), `SCRIPT3D_COUNT` 244.
- `audio/AudioControl.h` (u072): `g_unkSound6` (4c8280). `audio/SoundIds.h` (u070): 9b080 is
  `AudioManager::PlaySoundByName` (declared in AudioManager.h; this on the stack, name in EDI).
- buildcheck: all pass except `platform/MovieAndGamepad.cpp` (`FUN_004d3c60` not found: its own, in progress, not
  from these headers). No forwarders.

### For off-limits files (after consolidation)

- game/GameGlobals.h: `g_menuSelectSound` (4c8270) and `g_menuUnkSound` (4c8274), declared in AudioManager.h (also
  in input/Input.h). The six session handles (4c8270..4c8288) should be `Sound2D*`, not `int`.
- town/Tavern.h: `g_bUnkAudioDisabled` (4e8eff) is `g_audioManager.m_queueDisabled`, not a global; the tavern's
  inline posts (0x22, 0x23) are `PlaySoundGroup`'s command and `AudioManager::StopSoundGroup`.
- core/CsvTable.h: an inline `CueList::Free()` (delete[] points, NULL, count 0): inlined in 97f10, 97fd0, a0c00 and
  at the top of both loaders (`FreeCues` in AudioManager.cpp for now).
- core/Thread.h: `Thread::Idle` with a time: Run waits 30 ms the way `Idle` waits 1 ms (written out in Run).
- game/CityQueries.cpp's TODO(u042) at 5fb69: the wind sound is `SeekSound2DWithPitch(true, 0x61, &handle-at-8c8240,
  offset, level)` (command 0x2e).

### Engine / library code in the range

a0d90 `std::vector<int>::push_back`, a0df0 `_Insert_n` (catch funclets a0f58, a0f64), a0f6d..a1165 its helpers
(`_Ufill`, `_Ucopy`, the throw funclets), a1170 / a1190 / a11a0 / a1200 `std::length_error` / `logic_error`
(vtable 30ab54); 1cea70 is `NiPoint3::NiPoint3()` (names row).

### Bugs and oddities

Fixed under `PIRATES_BUGFIX`:
- `PopScene` (98a50): `m_scenes.back()` after popping the last scene reads before the vector; the fix skips the
  load when the stack is empty.
- `LoadDanceCues` (a0c00): the bounds test is `script > m_script2DCount`, letting script == count read one row
  past the 2D scripts; the fix is `>=`.

Left alone: `AttachListener`, `PlaySound3D`, `PlayOrResume3D`, `PlaySoundFile3D` queue a raw node pointer without a
reference (the fix needs the dispatcher to drop one, two sites per command); `StopMusic` indexes `m_scripts2D`
unchecked; `LoadDanceCues` passes a NULL wave entry to `CompareFileTime` when the .cue exists and the .wav does not;
`SetMusicVolume` tests the handle's script and then sets the music player's volume, not the sound's; the dispatcher's
case 0xc stores `args[3]` into a dead local; `LoadAudioDefines`' leak (u068) not touched.

### Names I am unsure of

Listed in checks/provisional_names.tsv: the members after 9eff0 and their unk parameters, `m_unk274D/E`,
`m_queueDisabled`, `m_musicStartTime`, the Sound slot names, `MusicPlayer`, `SoundGroup`, the AudioSystem members
named from their callers, `g_unkSound6`, `MakeSoundFileName`.

### Next in this lane

u069 (LoadSoundContext 9aed0, UnloadSoundContexts 9af70, the Audio3DScripts loader 9a010 and 9aa50 into
AudioDefines.cpp; `Script3D`'s fields come from 9a010). Then u130 (`AudioSystem`: the members declared above, the
`UnkN` slots, the padding) and u133 / u134 (the sound classes: check the one-base assumption against the vtables
313268 / 313280 / 3133d4 first).

## u069, 2026-11-13: the 3D script and sound scape loaders, LoadSoundContext / UnloadSoundContexts

**State:** 4 functions, all written. 0 identical, 1 match, 1 inlined, 2 open (read, explained), 0 not written.

- `src/audio/AudioDefines.cpp`: `LoadAudio3DScripts` (9a010, Audio3DScripts.csv), `LoadSoundScapes` (9aa50,
  AudioSoundScapeScripts.csv). Both open on loop-shape constants only (-0x3d0 / -0x5c / -4: strength-reduced row
  and name-list offsets) and the original's out-of-line `CsvTable::Get` (fb1f0) after eight inlined copies; no
  callee or global differs. Same as u068's two loaders.
- `src/audio/AudioManager.cpp`: `LoadSoundContext` (9aed0) match; `UnloadSoundContexts` (9af70) inlined (our
  `vector::erase` calls memmove, the original's is a copy loop).

`src/audio/Audio3DScripts.h` is deleted: u069 has no file of its own (lead: `checks/units.tsv` u069 ->
audio/AudioDefines, plus 9aed0 / 9af70 -> audio/AudioManager). Its types are in AudioDefines.h.

### The String-destructor investigation (the ~40 open audio posts): solved

The body of `BasicString(const BasicString&)` moved from core/String.cpp into the class in core/String.h, still
`__declspec(noinline)`. With the body visible, cl 13.10 (no /GL) knows the out-of-line `AudioCommand` copy leaves the
local's String alone and drops its destructor, as the original does. Evidence and the scratch test: NOTES.md
2026-11-13 (u069). gateall: of the 37 functions with `+operator_delete` in their debt line, 31 are now `match`
(every AudioManager poster: Pause, Resume, AttachListener, SetListenerTransform, Init, Shutdown, the 27 sound
members); String.cpp's own counts unchanged. Whole tree, before -> after (other lanes worked meanwhile, so only
indicative): match 407 -> 456, open 257 -> 243.

### Header changes outside my own

- audio/AudioDefines.h: `Script3D` (22 fields, 0x58), `SoundScape` / `SoundScapeScript` (0x5c), `ePositionType`,
  `eScriptType`, `eAudioNameList`, the counts; the `CsvTable_GetInt` forwarder is gone (`CsvTable::GetInt`).
- audio/AudioSystem.h: `m_soundScapes` / `m_soundScapeCount` at +0x738, the name lists +0x75c / +0x760 are
  `m_script3DNames` / `m_soundScapeNames`; members `LoadContext` 127f40, `UnloadContexts` 1280d0, `FindName` 129d60,
  `FindContext` 129ec0, `FindPositionType` 129fb0, `FindScriptType` 12a000 (FUN_ lines dropped there and in
  SharedSoundData.h).
- core/String.h / String.cpp (above); core/CsvTable.h: inline `CueList::Free()` (u071's block), used in
  CsvTable.cpp's two loaders and AudioManager.cpp (FreeCues gone).
- game/GameGlobals.h: `g_bAudioDuringQuit` (4cac26), `g_duelOpponentSounds` (4c7354) moved there from
  AudioManager.h (its after-consolidation block is gone; g_menuSelectSound / g_menuUnkSound were already there);
  new `g_windSound` (4c8240, `Sound2D*`).
- game/CityQueries.cpp: u042's TODO at 5fb69 written: `g_audioManager.SeekSound2DWithPitch(true, 97, &g_windSound,
  speed * speed * 60 - 11000, level)` (the original inlines the member, IsInitialised test included).
- buildcheck of all changed headers: pass. The tree's failures (Dance, Duel, CityEconomy, Water, MaroonAndPrison)
  are other lanes' in-progress code. No forwarders.

Left in other lanes' blocks: input/Input.h's after-consolidation block (input lane); town/Tavern.h's
`g_bUnkAudioDisabled` is `g_audioManager.m_queueDisabled` (town lane in progress).

### Bugs and candidates

- Fixed (PIRATES_BUGFIX): `LoadDanceCues` passed NULL + offset to `CompareFileTime` when the .cue exists and the
  .wav does not; now the .cue file is used as it is.
- Settled, not bugs: `StopMusic`'s unchecked index (every poster passes a constant script); `LoadAudioDefines`'
  leak on a bad header row (once, at start-up, data file malformed). `UnloadSoundContexts` restarts its scan after
  each erase: quadratic, harmless.

### The sound classes (for u133 / u134)

classes.tsv mis-splits them: Sound2D's vtable starts at 313280 (deleting dtor 130730 at slot 5), Sound3D's at
3133c8 (deleting dtor 131aa0 at slot 5); 31328c / 3133d4 are only where a `CALL [vtable + 0xc]` reads. Both
destructors restore 313268, the base: 6 slots, five pure and the deleting dtor 131a10. No intermediate class, so
Sound.h's 48 shared `Sound` slots are a model, not the hierarchy: Sound should have 5 pure virtuals and the dtor,
Sound2D and Sound3D each their own slots from 6 (check each named slot against its own table when writing them).

### u130 (AudioSystem): not started

Read only 127f40 (`LoadContext`: walks the sound defines with the context's bit, skips load types 1 / 2 —
DYNAMIC_RES / STREAMED — copies the file name through the static 8ca540, reuses a loaded sound from the vector at
+0x560 (clearing its +0x114) or creates one through system slot 13 and loads it through its slot 2, then adds the
context's bit to +0x558). Nothing of u130 is written; all 60 functions remain.

### Next in this lane

u130: start with 127f40 / 1280d0 (the loaded-sound vector at +0x560 and the mask at +0x558 are the members to
declare first), then the vtable slots (312e08) in order.

## u130, 2026-11-13: AudioSystem

**State:** the whole range 127000..129b00 written, `src/audio/AudioSystem.cpp`, claims `AudioSystem.tsv` (58 rows
with a1230). 10 identical, 41 match, 0 inlined, 7 open (all read, below), 0 not written. 1293e0 / 129420 / 129680
are not functions: they are the second halves of slots 9 / 10 / 13 (the slot jumps into them), so 57 of the
corpus's 60 rows are claims and the three halves are covered by them.

### Open, why

- 1276f0 `AudioSettings::operator=` (the compiler's): the original inlines `String::operator=` down to SetLength /
  memmove / Clear; ours calls it. Same as u071's `AudioCommand::operator=`.
- 1293c0 / 129400 / 129660 `CreateSound2D / 3D / SoundData`: the gate compares only the first half (the
  initialised test); the pool call is in the half Ghidra split off. Same behaviour.
- 127f40 `LoadContext`: only `-0xfffffffe`: the original tests the loop index against -2 (an inline's check, here
  `IsStreamedSound`); cl folds it away for an index that starts at 0.
- 1283d0 / 128a10 `PlaySoundFile2D / 3D`: the original inlines `AssetStream::GetLength` and `Read` (the archive /
  file read: fe190, f10f0); ours calls f4e50 / f4ea0. 128a10 also calls the out-of-line `Sound3DParams`
  constructor (12bc30) where PlayScript3D inlines it; the header has it inline, which PlayScript3D matches.

### The model (what changed)

- `AudioSystem` (audio/AudioSystem.h): every slot named (Init, InitListener, Shutdown, ShutdownListener, Update,
  GetTime, IsInitialised, GetVoiceStats, SetRolloffFactor, CreateSound2D / 3D, DestroyFinishedSounds,
  FreeUnloadedSoundData, CreateSoundData, GetListener, Set/GetVolume, Set/GetUnk5A4, StopSoundScapes, Pause, Resume,
  Get/SetDopplerFactor, Get/SetUnk40, dtor); every member from +4 to +0x798 (layout in `checks/layout/Audio.cpp`).
  **Packed to 4** (see NOTES): the 64-bit counter at +0x290 must not 8-align the class. The settings copy at +0x214
  carries the clock (+0, +4) and the pause flag (+0x4c). Members of u131 declared there: DestroySounds2D / 3D /
  DestroySoundData / UpdateSoundVolumes / UpdateSounds2D / 3D / UpdateGroups / IsInContexts (12a220..12a520), with
  FreeNameLists / Find* (129b50..12a060) already there: **u131's range starts with ~19 more AudioSystem members;
  they belong in AudioSystem.cpp** (please note in checks/units.tsv: u131 129b50..12a6e0 -> audio/AudioSystem).
- `AudioDriverBase` (vtable 313150) / `AudioDriver` (313068, 0x68 bytes) in audio/SoundStreams.h; `g_pAudioDriver`
  is gone: it was `g_audioSystem.m_driver` (platform/MovieAndGamepad.cpp updated). `SoundData` (vtable 312f28, 13
  slots) there too.
- audio/SharedSoundData.h: `SoundGroup` rewritten (it is a sound scape player: 2D and 3D sound vectors, the scape,
  fade fields; `m_unk32` is `m_active`), `Sound2DParams`, `Sound3DSettings`, `Sound3DParams`, `SoundMemory`,
  `SoundPool<T>` and the three pools + `g_unkSoundNames` (globals at 8ed51c..8ed56c, not members), the six driver
  end callbacks (plain cdecl, not AILCALLBACK: they `RET` without popping), `GetAssetEntryPath` (12bf10).
- audio/Sound.h: slot names Destroy (0), Init (2), IsFinished (22), GetVolume (25), IsStreamed (32), SetParams (43),
  Sound2D GetSample (57) / GetStream (58); `MusicPlayer` gained Reset (inline), StopAll, Update, IsPlaying,
  TaperFor and its real tail (`m_unk24`, `m_taperEnd`, `m_unk2C`); `MusicTrack::Reset`; `SoundScapeInstance` /
  `SoundScapeSet` (the ten instances at +0x298), `AudioError` / `AudioReport` (12ff60 / 12ffc0).
- audio/AudioDefines.h: `eSoundLoadType`. audio/AudioQueue.h: commands 4 / 5 are `AC_SetDopplerFactor` /
  `AC_SetUnk40`. audio/AudioManager.cpp / AudioQueue.cpp: callers renamed (Shutdown, SetDopplerFactor, SetUnk40,
  m_use3D, m_cacheLimit, m_active). game/GameGlobals.h: `g_soundRemarkGroup` (3265e4), `g_soundFilePath` (4ca540).
  game/GameTypes.h: `FF_None` in eFileFlags.
- buildcheck of every changed header: the 8 failures are other lanes' in-progress work (fonts, TradeScreen,
  LandGroundDecals, PauseMenu), none from these headers. AudioManager / AudioQueue regated: no regressions. No
  forwarders.

### Miles calls (for the port to Miles 9.3) — complete (u132, 2026-11-13)

Every `AIL_*` call in the image is in `src/audio/AudioDriver.cpp` (u132) except the three of audio/Sound.cpp (u133,
marked "direct") and mss.lib's `MSS_auto_cleanup` thunk (133b60, `jmp [AIL_shutdown]`, the atexit target). The rest
of the audio code reaches Miles only through the driver's slots (vtable 313068). Semantics from `milessrc/` (6.6g);
the image links 6.6a. **The game never calls `AIL_set_preference`**: every Miles preference stays at 6.6a's default.

Voice types (`eAudioVoiceType`, the first argument of every voice slot): `AVT_Sample` 0 = HSAMPLE (2D, file image in
memory), `AVT_Sample3D` 1 = H3DSAMPLE on the 3D provider, `AVT_Stream` 2 = HSTREAM on the digital driver,
`AVT_Stream3D` 3 = HSTREAM "opened on the 3D provider" — **dead**: CountVoices never sets its count, so no 3D-stream
voice exists and every type-3 row below is unreachable (kept for completeness, marked †). A voice is an index into
the driver's arrays; the sounds keep the index, never the Miles handle. `GetSample(i)` / `GetSample3D(i)` return NULL
for an index out of range (bound `<=`, fixed under PIRATES_BUGFIX); stream indexes are not bounds-checked.

Order: **S** = start-up (AudioSystem::Init → driver slot 0), **D** = shut-down (AudioSystem::Shutdown → slot 1),
**run** = at play time. AudioSystem::Init calls SetCallbacks, then driver Init; then, with use3D, InitListener.

| # | function (slot) | call | arguments as the game passes them | result used for | order |
|---|---|---|---|---|---|
| 1 | Init (0) | AIL_set_redist_directory | ".\Miles\win32" | ignored | S1 |
| 2 | Init (0) | AIL_mem_use_malloc | MilesAlloc (12f4a0, stdcall; calls the game's AllocMilesMemory: operator new[] of size+16, 16-aligned, counted in AudioSystem::m_bytesAllocated) | ignored | S2 |
| 3 | Init (0) | AIL_mem_use_free | MilesFree (12f4c0; FreeMilesMemory unless NULL) | ignored | S3 |
| 4 | Init (0) | (mss.lib MSS_auto_cleanup) | registers atexit → AIL_shutdown; 6.6a's `AIL_startup` macro; ours calls atexit directly (6.6g's header comments it out) | — | S4 |
| 5 | Init (0) | AIL_startup | — | ignored | S5 |
| 6 | Init (0) | AIL_open_digital_driver | (sampleRate, bits, channels, 0) from AudioSettings: 22050, 16, 2; flags 0 | HDIGDRIVER m_digitalDriver; NULL → Init fails (AIL_shutdown not called) | S6 |
| 7 | Enumerate3DProviders | AIL_enumerate_3D_providers | (&next = HPROENUM_FIRST, &g_3DProviders[n], &g_3DProviderNames[n]) | loop while non-zero, at most 64; the names fill the options page | S7 (use3D only) |
| 8 | Enumerate3DProviders | AIL_open_3D_provider | (g_3DProviders[i]) | == M3D_NOERR → g_3DProviderUsable (stored one slot too far: bug, fixed) | S7, per provider |
| 9 | Enumerate3DProviders | AIL_close_3D_provider | (g_3DProviders[i]) | — | S7, per provider |
| 10 | Open3DProvider | AIL_open_3D_provider | the provider whose name strcmp-equals AudioSettings::m_3dDriverName (Config.ini "3DAudioDriver") | M3D_NOERR → m_provider3D | S8 |
| 11 | Open3DProvider | AIL_open_3D_provider | else the first of: "Miles Fast 2D Positional Audio", "Creative Labs EAX 3 (TM)", "Creative Labs EAX 2 (TM)", "Creative Labs EAX (TM)", "Dolby Surround", "DirectSound3D Hardware Support", "Aureal A3D Interactive (TM)", "Aureal A3D 2.0 (TM)" that opens | M3D_NOERR → m_provider3D; none → -1, Init fails | S8 |
| 12 | CountVoices (40) | AIL_allocate_3D_sample_handle | (m_provider3D), until NULL or 64 | counted (when a provider is open) | S9 |
| 13 | CountVoices (40) | AIL_allocate_sample_handle | (m_digitalDriver), until NULL or 64 | counted | S10 |
| 14 | CountVoices (40) | AIL_release_sample_handle | each from 13 | — | S11 |
| 15 | CountVoices (40) | AIL_release_3D_sample_handle | each from 12 | — | S12 |
| 16 | CountVoices (40) | AIL_open_stream | (m_digitalDriver, FindSoundFile(first sound define + ".wav", else ".mp3"), 0), until NULL or 10 | counted = m_streamCount; no file → Init fails | S13 |
| 17 | CountVoices (40) | AIL_close_stream | each from 16 | — | S14. Then total = 2D + 3D − streams; 3D = min((int)(total × 0.6), 3D available); 2D = the rest |
| 18 | CreateSamples (45) | AIL_allocate_sample_handle | (m_digitalDriver) × m_sampleCount | m_samples[i]; NULL → Init fails | S15 |
| 19 | CreateSamples (45) | AIL_init_sample | (each) | — | S15 |
| 20 | Create3DSamples (47) | AIL_allocate_3D_sample_handle | (m_provider3D) × m_sample3DCount | m_samples3D[i]; NULL → Init fails | S16 (use3D) |
| 21 | InitListener (9) | AIL_open_3D_listener | (m_provider3D); false when -1 | m_listener | S17 (use3D, from AudioSystem::Init) |
| 22 | SetDistanceFactor (6) | AIL_set_3D_distance_factor | (m_provider3D, f): AudioSystem::SetDistanceFactor, audio command 5; scenes post 0.001 or 1.0 (AudioControl, SceneSounds) | — | run |
| 23 | SetRolloffFactor (7) | AIL_set_3D_rolloff_factor | (m_provider3D, f): AudioSystem::SetRolloffFactor | — | run |
| 24 | SetDopplerFactor (8) | AIL_set_3D_doppler_factor | (m_provider3D, f): AudioSystem::SetDopplerFactor, command 4 | — | run |
| 25 | SetListenerPosition (11) | AIL_set_3D_position | (m_listener, x, y, z); false without a listener | — | run (AudioListener) |
| 26 | SetListenerOrientation (13) | AIL_set_3D_orientation | (m_listener, front x y z, up x y z) | — | run |
| — | SetListenerVelocity (12) | none | returns m_listener != NULL; velocity never reaches Miles | — | run |
| 27 | GetDirectSound (3) | AIL_get_DirectSound_info | (NULL, out, NULL); BinkMovie::UseDirectSound calls it first with out NULL, then with its pointer | the LPDIRECTSOUND handed to BinkSoundUseDirectSound | run (movies) |
| 28 | FindFreeSample (43 → type 0) | AIL_sample_status | (m_samples[i]) for free slots | == SMP_DONE → take it | run (Open) |
| 29 | FindFreeSample | AIL_init_sample | (the slot taken) | — | run |
| 30 | FindFreeSample3D (43 → 1) | AIL_3D_sample_status | (m_samples3D[i]) | == SMP_DONE → take it (no re-init) | run |
| 31 | Open (4), 0 | AIL_set_named_sample_file (SetSampleFile) | (GetSample(i), isMp3 ? ".mp3" : ".wav", file image, size, 0) | 0 → slot freed, -1 | run |
| 32 | Open (4), 1 | AIL_set_3D_sample_file | (GetSample3D(i), file image); size / isMp3 ignored | 0 → slot freed, -1 | run |
| 33 | Open (4), 2 | AIL_open_stream | (m_digitalDriver, file name, 0); AudioSystem::OpenStream | the HSTREAM; NULL → slot freed (row 61), -1 | run |
| 34 | Open (4), 3 † | AIL_open_stream | ((HDIGDRIVER)m_provider3D, file name, 0): a provider handle as a driver | as 33 | dead |
| 35 | Close (5), 0 | AIL_end_sample | (GetSample(i)) | then slot freed | run |
| 36 | Close (5), 1 | AIL_end_3D_sample | (GetSample3D(i)) | then slot freed | run |
| 37 | Close (5), 2 / 3† | AIL_pause_stream | (stream, 1) | then FreeVoice closes it (row 61) | run |
| 38 | Play (14), 0 | AIL_start_sample + AIL_register_EOS_callback | (GetSample(i)); (GetSample(i), MilesSampleEnd) — callback registered after the start | — | run |
| 39 | Play (14), 1 | AIL_start_3D_sample + AIL_register_3D_EOS_callback | (GetSample3D(i)); (…, Miles3DSampleEnd) | — | run |
| 40 | Play (14), 2 / 3† | AIL_start_stream + AIL_register_stream_callback | (stream); (stream, MilesStreamEnd / Miles3DStreamEnd) | — | run |
| 41 | Pause (15) | AIL_stop_sample / AIL_stop_3D_sample / AIL_pause_stream(s, 1) | by type | — | run |
| 42 | SetPaused (16) | AIL_stop_sample or AIL_resume_sample; AIL_stop_3D_sample or AIL_resume_3D_sample; AIL_pause_stream(s, paused) | by type and flag | — | run (AudioSystem::Pause / Resume through the sounds) |
| 43 | Restart (17) | AIL_start_sample / AIL_start_3D_sample / AIL_start_stream | no callback | — | run |
| 44 | ServiceStream (18) | AIL_service_stream | (stream, 1); types 2/3 only; AudioSystem::PlayScript2D after preparing a streamed sound, the sounds' ServiceStream | — | run |
| 45 | GetPlaybackRate (19) | AIL_sample_playback_rate / AIL_3D_sample_playback_rate / AIL_stream_playback_rate | by type | *rate | run |
| 46 | SetPlaybackRate (20) | AIL_set_sample_playback_rate / AIL_set_3D_sample_playback_rate / AIL_set_stream_playback_rate | (h, rate Hz) | — | run |
| 47 | GetLoopCount (21) | AIL_sample_loop_count / AIL_3D_sample_loop_count / AIL_stream_loop_count | by type | *count | run |
| 48 | SetLoopCount (22) | AIL_set_sample_loop_count / AIL_set_3D_sample_loop_count / AIL_set_stream_loop_count | (h, count; 0 = forever) | — | run |
| 49 | GetVolume (23) | AIL_sample_volume_pan / AIL_3D_sample_volume / AIL_stream_volume_pan | (h, &volume, &pan) / returns volume | *volume | run |
| 50 | SetVolume (24), 0 / 2 | GetPan (slot 25) then AIL_set_sample_volume_pan / AIL_set_stream_volume_pan | (h, volume, the current pan); 4th slot argument (a sound flag) ignored | — | run |
| 51 | SetVolume (24), 1 | AIL_set_3D_sample_volume | (h, volume) | — | run |
| 52 | SetVolume (24), 3 † | AIL_stream_volume_pan + AIL_set_stream_volume_pan (SetStreamVolume) | keeps the pan | — | dead |
| 53 | GetPan (25), 0 / 2 | AIL_sample_volume_pan / AIL_stream_volume_pan | (h, &dummy, pan) ; 3D types return false | *pan | run |
| 54 | SetPan (26), 0 / 2 | GetVolume (slot 23) then AIL_set_sample_volume_pan / AIL_set_stream_volume_pan | (h, current volume, pan 0..1, 0.5 centre); 3D false | — | run (Sound2D pan) |
| 55 | GetPosition (27) | AIL_sample_position (bytes) / AIL_3D_sample_offset (bytes) / AIL_stream_ms_position(s, NULL, &ms) | by type | *position | run |
| 56 | SetPosition (28) | AIL_set_sample_position / AIL_set_3D_sample_offset / AIL_set_stream_ms_position | (h, bytes / ms) | — | run |
| 57 | SetPosition3D (30), 0 | AIL_set_3D_position | ((H3DPOBJECT)HSAMPLE, x, y, **0**): a 2D sample handed to the 3D call | true | run (Sound2D) |
| 58 | SetPosition3D (30), 1 | AIL_set_3D_position | (H3DSAMPLE, x, y, **0**) — **the height is never passed**: Miles gets z = 0 | true | run (Sound3D) |
| 59 | SetPosition3D (30), 2 / 3† | AIL_set_3D_position | ((H3DPOBJECT)stream->samp, x, y, 0); type 2 returns **false** | — | run |
| 60 | SetVelocity (32), 1 / 3† | AIL_set_3D_velocity_vector | (h, dx, dy, dz) per ms; types 0/2 false | — | run |
| — | SetDistances (34), 1 / 3† | AIL_set_3D_sample_distances | (h, maxDistance = slot arg 4, minDistance = slot arg 3); 0/2 false | — | run (Sound3D) |
| — | SetCone (36), 1 / 3† | AIL_set_3D_sample_cone | (h, (float)inner, (float)outer, outerVolume raw F32); no caller found | — | (unused) |
| — | SetOrientation (38), 1 / 3† | AIL_set_3D_orientation | (h, front xyz, up xyz); 0/2 false | — | run (Sound3D) |
| — | GetPosition3D / GetVelocity / GetDistances / GetCone / GetOrientation (29 31 33 35 37) | none | return true, write nothing | — | — |
| 61 | FreeVoice (44) → CloseStream / CloseStream3D† | AIL_close_stream | (m_streams[i]) when 0 <= i < count; slot cleared and free | — | run (Close, failed Open) |
| 62 | FreeSamples (46) | AIL_release_sample_handle | each m_samples[i] | — | D1 (AudioDriverBase::Shutdown) |
| — | FreeStreams (50) | none | **open streams are not closed** (array freed) | — | D2 |
| 63 | Free3DSamples (48) | AIL_release_3D_sample_handle | each | — | D3 (use3D) |
| 64 | Shutdown (1) | AIL_close_3D_provider | (m_provider3D) when use3D and open | — | D4 |
| 65 | Shutdown (1) | AIL_close_digital_driver | (m_digitalDriver) when open | — | D5 |
| 66 | Shutdown (1) | AIL_shutdown | — | — | D6; again at exit (row 4) |
| — | ShutdownListener (10) | AIL_close_3D_listener | (m_listener) when open | — | D, from AudioListener::Shutdown (before or after slot 1: not read) |
| 67 | direct (u133) MusicPlayer::Play (12f700) | AIL_stream_ms_position | (stream, &total, &current) | a cue with keepPosition starts the new track at current % total | run |
| 68 | direct (u133) Sound2D::Update (130810) | AIL_stream_ms_position | (stream, NULL, &current) | with reportStart: AudioSystem::m_startPosition | run |
| 69 | direct (u133) Sound2D::Update (130810) | AIL_sample_ms_position | (sample, NULL, &current) | the same for a sample | run |

The Miles callbacks (all `AILCALLBACK` = stdcall, set in Init at +0x40..+0x54): MilesSampleEnd(HSAMPLE),
Miles3DSampleEnd(**H3DSAMPLE**), MilesStreamEnd(HSTREAM), Miles3DStreamEnd(HSTREAM)† find the handle's index in their
array and call the game's AudioEndCallback with it (OnSampleEnd, On3DSampleEnd, OnStreamEnd, On3DStreamEnd: cdecl,
`int` voice index); MilesAlloc(U32) / MilesFree(void*) forward to AllocMilesMemory / FreeMilesMemory. A streamed
3D sound's stream is a type-2 voice, so its end comes through OnStreamEnd, which searches only the 2D sounds (u134:
check).

### The distinct Miles functions (71 imports; 32 absent from 9.3)

9.3 = `artifacts/extracted/miles-9.3/include/mss.h`: **present**, **absent**, or **changed** (signature). med2 =
what `D:\vault\med2_upgrade_n\src\game\sound2_impl.inl` calls for it in 9.3 (the port's target, not an explanation of
6.6). Rows = the call rows above.

| function | rows | 9.3 | med2's port |
|---|---|---|---|
| AIL_startup | 5 | present | AIL_startup |
| AIL_shutdown | 66, 4 | present | AIL_shutdown |
| AIL_set_redist_directory | 1 | present | AIL_set_redist_directory("miles") |
| AIL_mem_use_malloc | 2 | changed (returns the old callback; AILMEMALLOCCB takes UINTa) | AIL_mem_use_malloc (debug builds only) |
| AIL_mem_use_free | 3 | changed (returns the old callback) | AIL_mem_use_free (debug builds only) |
| AIL_open_digital_driver | 6 | present | AIL_set_preference(DIG_MIXER_CHANNELS, 96), DIG_DS_MIX_FRAGMENT_CNT 14, DIG_3D_MUTE_AT_MAX 0 before; AIL_open_digital_driver; AIL_set_speaker_configuration(dig, NULL, 0, 1.0f) after |
| AIL_close_digital_driver | 65 | present | AIL_close_digital_driver |
| AIL_get_DirectSound_info | 27 | **absent** | none: "use HDIGDRIVER directly" — BinkSoundUseMiles(dig) (NOTES "Bink and Miles in the modern build") |
| AIL_enumerate_3D_providers | 7 | **absent** | no equivalent in med2 (it enumerates filters, AIL_enumerate_filters, for room effects): needs deciding — 9.x has no 3D providers; the options page's provider list goes |
| AIL_open_3D_provider | 8, 10, 11 | **absent** | no equivalent: needs deciding (9.x positions every HSAMPLE itself) |
| AIL_close_3D_provider | 9, 64 | **absent** | no equivalent: drop |
| AIL_set_3D_distance_factor | 22 | changed (HDIGDRIVER, not HPROVIDER) | no call in med2: AIL_set_3D_distance_factor(dig, f) by the same rule as the other two factors |
| AIL_set_3D_rolloff_factor | 23 | changed (HDIGDRIVER) | AIL_set_3D_rolloff_factor(dig, f) |
| AIL_set_3D_doppler_factor | 24 | changed (HDIGDRIVER) | AIL_set_3D_doppler_factor(dig, f) |
| AIL_open_3D_listener | 21 | **absent** | none: the listener is the driver |
| AIL_close_3D_listener | (ShutdownListener) | **absent** | none |
| AIL_set_3D_position | 25, 57–59 | **absent** | listener: AIL_set_listener_3D_position(dig, …); sample: AIL_set_sample_3D_position(S, …) |
| AIL_set_3D_orientation | 26, SetOrientation | **absent** | listener: AIL_set_listener_3D_orientation(dig, …); sample: no call in med2 (9.3 has AIL_set_sample_3D_orientation) |
| AIL_set_3D_velocity_vector | 60 | **absent** | AIL_set_sample_3D_velocity_vector(S, …) (listener velocity commented out in med2) |
| AIL_set_3D_sample_distances | SetDistances | **absent** | AIL_set_sample_3D_distances(S, max, min, 1) |
| AIL_set_3D_sample_cone | SetCone | **absent** | no call in med2 (9.3: AIL_set_sample_3D_cone); unused by the game |
| AIL_allocate_sample_handle | 13, 18 | present | AIL_allocate_sample_handle (a pool, some reserved for streams) |
| AIL_release_sample_handle | 14, 62 | present | AIL_release_sample_handle |
| AIL_init_sample | 19, 29 | changed (takes a format: S32) | AIL_init_sample(S, DIG_F_MONO_16) / (S, -1) |
| AIL_sample_status | 28 | present | AIL_sample_status |
| AIL_set_named_sample_file | 31 | present (size U32) | AIL_set_sample_file(S, data, 0) after AIL_file_type (ADPCM decompressed first) |
| AIL_start_sample | 38, 43 | present | AIL_start_sample |
| AIL_stop_sample | 41, 42 | present | AIL_stop_sample |
| AIL_resume_sample | 42 | present | AIL_resume_sample |
| AIL_end_sample | 35 | present | AIL_end_sample |
| AIL_register_EOS_callback | 38 | present | no call in med2 (it polls AIL_sample_status): needs deciding (9.3 still declares it) |
| AIL_sample_playback_rate | 45 | present | no call in med2 |
| AIL_set_sample_playback_rate | 46 | present | AIL_set_sample_playback_rate |
| AIL_sample_loop_count | 47 | present | no call in med2 |
| AIL_set_sample_loop_count | 48 | present | AIL_set_sample_loop_count |
| AIL_sample_volume_pan | 49, 53 | present | no call in med2 |
| AIL_set_sample_volume_pan | 50, 54 | present | AIL_set_sample_volume_pan |
| AIL_sample_position | 55 | present | no call in med2 (uses AIL_sample_ms_position) |
| AIL_set_sample_position | 56 | present | no call in med2 (uses AIL_set_sample_ms_position) |
| AIL_sample_ms_position | 69 | present | AIL_sample_ms_position |
| AIL_allocate_3D_sample_handle | 12, 20 | **absent** | AIL_allocate_sample_handle; 3D enabled per sample by AIL_set_sample_3D_position |
| AIL_release_3D_sample_handle | 15, 63 | **absent** | AIL_release_sample_handle |
| AIL_3D_sample_status | 30 | **absent** | AIL_sample_status |
| AIL_set_3D_sample_file | 32 | **absent** | AIL_set_sample_file |
| AIL_start_3D_sample | 39, 43 | **absent** | AIL_start_sample |
| AIL_stop_3D_sample | 41, 42 | **absent** | AIL_stop_sample |
| AIL_resume_3D_sample | 42 | **absent** | AIL_resume_sample |
| AIL_end_3D_sample | 36 | **absent** | AIL_end_sample |
| AIL_register_3D_EOS_callback | 39 | **absent** | no equivalent in med2: needs deciding (AIL_register_EOS_callback on the HSAMPLE) |
| AIL_3D_sample_playback_rate | 45 | **absent** | no call in med2 (AIL_sample_playback_rate) |
| AIL_set_3D_sample_playback_rate | 46 | **absent** | AIL_set_sample_playback_rate |
| AIL_3D_sample_loop_count | 47 | **absent** | no call in med2 (AIL_sample_loop_count) |
| AIL_set_3D_sample_loop_count | 48 | **absent** | AIL_set_sample_loop_count |
| AIL_3D_sample_volume | 49 | **absent** | no call in med2 (AIL_sample_volume_pan) |
| AIL_set_3D_sample_volume | 51 | **absent** | AIL_set_sample_volume_pan(S, v, 0.5f) |
| AIL_3D_sample_offset | 55 | **absent** | no call in med2 (AIL_sample_ms_position) |
| AIL_set_3D_sample_offset | 56 | **absent** | AIL_set_sample_ms_position |
| AIL_open_stream | 16, 33, 34 | present | AIL_open_stream(dig, path, 0) |
| AIL_close_stream | 17, 61 | present | AIL_close_stream |
| AIL_service_stream | 44 | present | AIL_service_stream(s, 1) before AIL_start_stream |
| AIL_start_stream | 40, 43 | present | AIL_start_stream |
| AIL_pause_stream | 37, 41, 42 | present | AIL_pause_stream |
| AIL_register_stream_callback | 40 | present | no call in med2 (polls AIL_stream_status): needs deciding |
| AIL_stream_playback_rate | 45 | **absent** | no equivalent in med2: needs deciding (AIL_sample_playback_rate on AIL_stream_sample_handle) |
| AIL_set_stream_playback_rate | 46 | **absent** | no equivalent in med2: needs deciding (as above) |
| AIL_stream_loop_count | 47 | present | no call in med2 |
| AIL_set_stream_loop_count | 48 | present | AIL_set_stream_loop_count |
| AIL_stream_volume_pan | 49, 52, 53 | **absent** | no call in med2: needs deciding (AIL_sample_volume_pan on AIL_stream_sample_handle) |
| AIL_set_stream_volume_pan | 50, 52, 54 | **absent** | AIL_set_sample_volume_pan(AIL_stream_sample_handle(s), v, pan) |
| AIL_stream_ms_position | 55, 67, 68 | present | AIL_stream_ms_position |
| AIL_set_stream_ms_position | 56 | present | AIL_set_stream_ms_position |

The 32 absent: the whole 3D-provider / H3DSAMPLE / H3DPOBJECT family (24: enumerate / open / close provider, open /
close listener, set_3D_position / orientation / velocity_vector, allocate / release / status / end / start / stop /
resume / set_file / register_EOS / playback_rate ×2 / loop_count ×2 / volume ×2 / offset ×2 / distances / cone of the
3D sample), the stream volume and rate calls (4: stream_volume_pan, set_stream_volume_pan, stream_playback_rate,
set_stream_playback_rate), and AIL_get_DirectSound_info. **What matters most:** the 3D provider family, because it is
how every positional sound plays (rows 7–12, 20, 21, 25–26, 30, 32, 36, 39, 57–60; the port makes 3D samples plain
HSAMPLEs with `AIL_set_sample_3D_*`, and the options page's provider choice has nothing to choose); then the end
callbacks (`register_3D_EOS_callback`; med2 polls instead — the game's sounds learn they ended only through these);
then the stream volume (every streamed sound's and the music's volume / pan go through rows 49–54);
`AIL_get_DirectSound_info` (movies' sound) is already decided (BinkSoundUseMiles).

### Bugs

- Fixed (PIRATES_BUGFIX, NOTES 2026-11-13 u130): PlayScript2D / 3D bound the script with `>` (one row past the
  table); LoadContext adds the context bit instead of ORing it (latent on the paths known today).
- Left alone: PlayScript2D / 3D leak a pool sound when the script is out of range or Init fails; PlaySoundFile3D
  ignores FindSoundFile's result and Open's return; LoadContext's unused 128-byte copy of the file name.

### Names I am unsure of

In checks/provisional_names.tsv (13 rows): most u131..u134 names given from u130's side, `m_unk5A4` / `Unk40`,
the params structs' fields, `SoundGroup`'s fade fields, `UpdateSoundVolumes`.

### Next in this lane

- **u131 first, AudioSystem's tail**: 129b50..12a6e0 into AudioSystem.cpp (FreeNameLists, the Find* lookups,
  DestroySounds*, UpdateSound*, IsInContexts, UpdateGroups, the six end callbacks); then the SoundGroup members
  (12c170 Start, 12c400 Update, 12c550 Remove, StopAll / FadeOut / SetVolume), the pools (12b5d0..12c060), the
  params constructors (12bc30..12be40), 12bf10. Declarations and names rows are in place (checks/names/u130.tsv).
- u133 / u134 (sounds): settle the hierarchy from the slot contents first (NOTES 2026-11-13 u130: u069's "no
  intermediate class" does not follow from the destructors). The raw tables: 313280 (Sound2D, 59 slots to
  1314e0 / 1dbd70 / 1dbe20) and 3133c8 (Sound3D, 66 slots); many leading slots are shared rvas only where the
  code is identical (e.g. slot 31 1dbe30, slot 32 1319d0 in both).

## Note from the town lane (u060, 2026-11-13): the game's audio calls

88840..89210 are audio/GameAudio (new file): the game's wrappers that test the audio system and queue a command
(QueuePlaySound2D, QueuePlayMusic, ReleaseSound2D, ...; town.md's u060 section has the list and the old names), and
StopTownDialogSounds (a8020, inline; moved from TimeOfDayAudio.h). Changed in this lane's files, textually:
AC_ForgetSound / AC_ReleaseSound / AC_ForgetSoundB / AC_ReleaseSoundB are AC_ForgetSound2D / AC_ReleaseSound2D /
AC_ForgetSound3D / AC_ReleaseSound3D (callers pass 2D handles to 0x1e / 0x1f and 3D ones to 0x20 / 0x21);
AudioManager.cpp's PostSessionSoundCommand takes Sound2D**; AudioControl.h's g_musicSound, g_music2Sound, g_unkSound6
are Sound2D*. Six wrappers stay open only because the original inlines the AudioManager member's queued branch
(PlaySound2D, PlayOrResume2D, StopMusic, SetMusicVolume, StopSound2D, StopSound3D): inline members in
AudioManager.h would make them matches, as PlayMusicIfIdle already is.

## u131, 2026-11-13: SharedSoundData (the pools, SoundGroup, the params) and AudioSystem's tail

**State:** 86 corpus rows: 53 game functions (49 claimed, 4 inline-only, below) and 33 library rows (names rows
only). 50 claims with 133980 (u134's range): 7 identical, 30 match, 5 inlined, 8 open (inlining only, below),
0 not written.

- `src/audio/AudioSystem.cpp` (claims appended to `AudioSystem.tsv`): FreeNameLists, FindName and the six Find*,
  OpenStream (12a0c0), StealVoice2D / 3D (12a140 / 12a1b0), DestroySounds2D / 3D / DestroySoundData,
  UpdateSoundVolumes, UpdateSounds2D / 3D, IsInContexts, UpdateGroups, the four end callbacks, AllocMilesMemory /
  FreeMilesMemory (12a690 / 12a6e0), AudioUnk770::Reset (12c0c0). Being in the same file as their callers, cl now
  inlines several of them where the original calls them (AudioSystem::Update, Clear): open, inlining only.
- `src/audio/SharedSoundData.cpp` (new, claims `SharedSoundData.tsv`): SoundPool<T> Alloc / Grow / Free / Release
  (Release is 133980, in u134's range: one copy for the three pools), the Reset of SoundMemory / Sound2DParams /
  Sound3DSettings / Sound3DParams, GetAssetEntryPath, the SoundGroup members, SharedSoundData::SetMemory / Destroy.
- Not claimed, inline: 12bc30 (`Sound3DParams()`), 12be40 (`Sound2DParams()`) and 12c130 / 12c150
  (`VolumeChannel::GetVolume` / `Chain`, recursive inlines): ours inlines them; names rows.

### Open

Inlining only, all eight (the six Find* / FindName through the shared helper, Start's push_back, UpdateGroups'
pointer walk, Free<SharedSoundData>'s inline destructor) and AudioSystem::Update / Clear, which now inline the u131
members next to them. u130's earlier opens are unchanged; CreateSound2D / 3D / CreateSoundData and FindSoundFile
match now.

### The hierarchy (decided; NOTES 2026-11-13 u131)

`SoundObject` (313268: Destroy, IsUnk1, Init, Shutdown, IsInitialised pure; destructor) <- `Sound` (slots 6..47,
no vtable of its own in the image) <- `Sound2D` (313280, 59 slots, 0x80 bytes) / `Sound3D` (3133c8, 67 slots,
0xcc bytes). The deciding evidence is the shared fade code (130670 = SoundFade::Update) calling slots 7, 8, 9, 17
through a `Sound*` of either kind. All in `audio/Sound.h`; Sound3D's bodies go to SoundInstances.cpp (u134).

### Header changes outside my own

- audio/Sound.h: the class hierarchy above; SoundFade; Sound2DParams / Sound3DSettings / Sound3DParams moved here
  (fields: `streamed`, `volumeScale`, `fade`); Sound2D's and Sound3D's fields; Sound2DLess / Sound3DLess; slot names
  GetFadeState 12, UpdateFade 13, OnEnd 21, SetVolumeScale 30 (was SetPitch: it stores the volume factor), Clear 40,
  GetPriority 42; GetVolume returns bool.
- audio/SoundStreams.h: SharedSoundData moved out to SharedSoundData.h (renamed from SoundData across the tree,
  claims and names rows too); callback typedefs (int handles, the allocator pair), m_stream3DEnd / m_alloc / m_free;
  driver slot 4 `Open(type, name, size, isMp3)`, slot 18 `Unk18(int type, int handle)`.
- audio/AudioSystem.h: FreeNameLists(keepScriptNames), OpenStream, StealVoice2D / 3D, VolumeChannel::GetVolume.
- audio/AudioSystem.cpp / AudioManager.cpp: m_memory fields, GetData, the fade field names, SetVolumeScale.
- audio/TimeOfDayAudio.h (u074, gamesound lane's, header only): `RandomBelow(seed, n)` (a95b0) inline, replacing
  `FUN_004a95b0`; the gamesound worker should claim a95b0 against it. game/GameGlobals.h: `g_audioRandomSeed` (327080).
- buildcheck: below.

### Library code (33 rows, checks/names/u131.tsv)

12a720 vector::reserve, 12a800 _Ufill, 12a820 _Xlen, 12a870 _Ucopy, 12b030 _Uninit_copy, 12c8e0 _Copy_opt,
12c640 push_back<Sound3D*>, 12c690 _Insert_n (12c7fb, 12c8c2 are its unaligned pieces), catch funclets 12a7e5,
12b099, 12c7e6, 12c7f2; std::sort internals for the two voice stealers 12a890..12b4b0 (18) and 12b510
copy_backward.

### Bugs

- Fixed (PIRATES_BUGFIX, NOTES): FreeNameLists' scalar delete of arrays; FreeMilesMemory's delete[] of an
  operator-new block.
- Left alone: SoundPool::Grow reserves `count`, not size + count (only a reallocation more); SoundGroup::Update
  keeps applying the target once a fade in has ended (fade time never reset); SoundGroup::SetVolume scales each sound
  by its own volume again (volume squared in the result; looks deliberate enough not to touch).

### Next

u133 (Sound2D, the listener, MusicPlayer, AudioError / AudioReport), then u134 (Sound3D, SoundScapeInstance).

## u133, 2026-11-13: Sound (first part: MusicPlayer, AudioError / AudioReport, the listener, SoundFade). Not finished

**State:** 93 corpus rows. Written and claimed (`src/audio/Sound.cpp`, new, claims `Sound.tsv`): 29 functions,
12f5d0..130670 except 12f700: 8 identical, 19 match, 1 inlined (AudioListener::SetPosition: ours inlines the engine's
NiPoint3::operator!=), 1 open (MusicPlayer::SetVolume: constants only). Library: 6 rows (130090 list<string>::clear,
1300d0 its head node, 130160 _Buynode, 1301f0 _Incsize, catch funclets 13013f / 1301d2; checks/names/u133.tsv).

**Not written (TODO markers in Sound.cpp):**
- 12f700 `MusicPlayer::Play` (993 bytes; this in EAX, 11 stack arguments as declared): same-track volume change with a
  random volume when -1 (RandomBelow, the script's min/max), fade time split 0.5 / 0.33, the cross-fade through
  CanCrossFade and AIL_stream_ms_position on the old track's stream (driver table +0x60), FadeOut / FadeIn of the two
  tracks. Its asm is read up to 12f8d0 in this session; nothing written.
- 130730..131a00, the whole Sound2D: deleting destructor 130730, 130790 (helper of 130980), slots 6 Update (130810:
  AIL_sample_ms_position / AIL_stream_ms_position), 43 SetParams (130890), 40 Clear (1308d0), 0 Destroy (130910), 2
  Init (130940), 41 (130980, 521 bytes: AcquireSoundData, AddSound2D, StealVoice2D, driver open), 3 Shutdown (130b90),
  7 Play (130c10), 11 (130cf0), 8 Pause (130d50), 9 / 10, 21 OnEnd (130e60), 16 IsPlaying (130ea0), 17 .. 39, 42
  GetPriority (131920), 44..58 (131250 / 1313d0 / 131460 / 1314e0 are the big ones), FadeOut 1316b0 and FadeIn 131730
  (read: fields of SoundFade as in Sound.h; 131730 is its own function, slot 15, merged into 1316b0 by Ghidra), the
  volume helpers 131070 / 1310c0 (VolumeChannel::GetVolume inlined), Sound2DLess (131940), the 4-byte getters
  1319d0..131a00. The fields in Sound.h are from the constructor / destructor / small slots; check them as you write.

### Header changes outside my own (this unit)

- audio/Sound.h: MusicPlayer fields m_cues / m_cueCount / m_volume / m_taperVolume (were m_unk18 / 1C / 24 / 2C),
  StopAll returns bool, StopSound void, SetVolumeScale, CanCrossFade, FindCue, static IsLive; Sound slots 14 / 15 are
  `bool FadeOut / FadeIn(float time, float start, float paused, float level)` (callers in AudioManager.cpp updated:
  the third argument is a float).
- audio/AudioSystem.h: AudioListener's twelve slots (Init, Shutdown, SetNode, GetNode, Update, Set, Get, SetPosition,
  GetPosition, SetTransform, GetTransform, destructor), its params as a member, AudioListenerParams::Reset.
- audio/SoundStreams.h: driver slots 9..13 are the listener's (InitListener, ShutdownListener, SetListenerPosition,
  Unk12, SetListenerOrientation): u132 should check them against their AIL calls.
- audio/AudioControl.h (gamesound lane's header): MusicCue's second field is `soundId` (MusicPlayer compares it with
  Sound::GetSoundId, slot 31 = `mov eax,[ecx+0x14]`, the params' sound id), not a 2D script. Sound.h forward-declares
  it. audio/AudioQueue.cpp: the cue table and taper volume commands use the new names.
- buildcheck (audio/Sound.h, SharedSoundData.h, SoundStreams.h, AudioSystem.h, AudioControl.h, TimeOfDayAudio.h):
  the remaining failures are other lanes' (FUN_004c1xxx placeholders, FxWidgetLibrary, ShowMessageBox), none from
  these headers.

### Bugs

- Fixed (PIRATES_BUGFIX, NOTES): AudioError hands its formatted text to AudioReport as the format; a '%' in a file
  name would be read as a conversion. The fix passes it through "%s".
- Left alone: MusicPlayer::SetVolume ignores a volume of 0 or below (the music slider at 0 leaves the music where it
  was?) — the test is `volume <= 0` before the clamp, so the clamp's `< 0` branch is dead; could be deliberate, check
  the options screen before fixing. MusicPlayer::Stop with a fade keeps the queued next track.

### Miles calls

None written by u131 or this part of u133 (the calls of u131 / u133's written part go through the driver). The table
above stays at its 8 rows. Seen and not yet written: AIL_sample_ms_position / AIL_stream_ms_position (130810, Sound2D
Update; 12f700, MusicPlayer::Play) — both still declared in the 9.3 mss.h (lines 3943, 4392).

### Next

Finish u133: MusicPlayer::Play, then Sound2D in address order from 130730 (the claims for 131940 / 131730 and the
fields are prepared: names rows in u133.tsv / u131.tsv). Then u134 (Sound3D: same slot layout as Sound2D, 3D params at
+0x14, fade at +0x88; the root destructor 131a10; SoundScapeInstance 1339f0..133ac0; 133980 is already claimed as
SoundPool::Release).

## u133, 2026-11-13 (second part): MusicPlayer::Play and Sound2D. u133 finished

**State:** `src/audio/Sound.cpp`, claims `Sound.tsv` (89 rows). Whole file: 36 identical, 45 match, 2 inlined, 4 open,
1 "no function at rva". This part: MusicPlayer::Play and the 59 functions 130730..131a00, all written and claimed.

- Open, all read: Sound2D::SetVolume (inlines UpdateVolume; `+0x3f800000` is ours storing 1.0 as an immediate where
  the original loads and stores it), Sound2D::SetPan and MusicPlayer::SetVolume (the same 1.0 store), and
  ??_GSound2D (130730: the destructor's Shutdown call through the vtable slot, named differently on the two sides).
  Encoding only.
- FadeIn (131730, slot 15) is written and claimed, but the gate reports "no function at rva": the project's function
  starts come from the Ghidra facts, which merged it into FadeOut (1316b0). It needs a start at 131730 in the facts (or
  a way to add one by hand); FadeOut's comparison covers both bodies until then.
- Not claimed, folded out of the range (identical code shared with other classes): GetFadeState 1dc0e0, GetSoundId
  1dbe30, GetSample 1dbd70, GetStream 1dbe20; IsLooping is 132620 (u134's range, shared with Sound3D).

### The model (what changed)

- `Sound` declares slots 6..46 only, pure (no vtable of its own in the image, and nothing must reference one). From
  slot 47 the classes differ: Sound2D 47 is SetPan, Sound3D 47 is its volume update. Slots 44..46 are
  GetParams / SetSettings / GetSettings with `void*`: a Sound2DParams / Sound2DSettings for 2D, Sound3DParams /
  Sound3DSettings for 3D (Sound2D's GetSettings copies 13 dwords, Sound3D's 0x21).
- New `Sound2DSettings` (volume, pan, pitch, baseRate, volumeScale, fade) inside Sound2DParams at +0x10, as
  Sound3DSettings is in Sound3DParams. Params fields named: loopCount (was delay), priority (unkC, unsigned),
  finished (unk44), endTime (startTime), nextPlayTime (unk54, a float), variant (offset), position (unk5C).
  Sound3DParams got the same renames (to be checked in u134).
- Slot renames: IsUnk1 -> HasParams, Unk9 ServiceStream, Unk10 Restart, Unk11 Halt, IsReady -> IsPaused (Resume plays
  the sounds that are paused), SetOffset -> SetPitch (playback rate = base rate + pitch), SOUND_FLAG_SEEK / SPF_Unk2
  -> SPF_Pitch, Unk19 SetLoop, Open (41), and the rest in names/u133.tsv. Sound2D fields m_hasParams, m_paused,
  m_playTime (was m_priority: the time Play last ran; GetPriority returns 0 while playing).
- MusicPlayer::Play's arguments: (script, volume, pan, pitch, loop, fadeTime, fullFadeOut, Sound2D** handle, variant,
  prepare, reportStart); MusicTrack::unk8 is `variant`. The `void* unk8` handle is `Sound2D**` along the whole chain
  (AudioSystem::PlayMusic / IfIdle, AudioManager's four music members, AudioQueue's dispatcher casts objects[0] as for
  the other handles, GameAudio's QueuePlayMusic / IfIdle). PlayScript2D's unk5 / unk6 / streamed are pitch / variant
  / prepare (with prepare the sound is not started: a stream is serviced instead).
- MusicCue's third field is `bool keepPosition` (read as a byte; the tables' 1 stays 1).

### Header changes outside my own

audio/AudioSystem.h / .cpp (PlayScript2D, PlayMusic, PlayMusicIfIdle; field renames in PlayScript2D, PlaySoundFile2D,
PlayScript3D; Halt / IsPaused in StopSoundScapes / Resume), audio/AudioManager.h / .cpp, audio/AudioQueue.cpp,
audio/GameAudio.h (the music chain), audio/AudioControl.h (MusicCue), audio/SharedSoundData.h (`CountSoundVariants`,
12cdc0, u132's body) and **audio/SharedSoundData.cpp: the Reset of Sound2DParams / Sound3DParams for the field
renames** (u132 is writing that file now: if its copy is older it will not compile; the renames are the fix).
audio/SoundStreams.h: my driver slot additions were superseded by u132's AudioDriver.h, which I use (Play, Pause,
SetPaused, Restart, ServiceStream, Get/SetPlaybackRate, SetLoopCount, SetVolume, SetPan, Get/SetPosition,
SetPosition3D, Close, Open with `const void* file`, GetSample, m_streams). checks/layout/Audio.cpp extended (Sound2D,
MusicCue, driver voice tables). buildcheck audio/Sound.h, AudioControl.h, GameAudio.h: 74 files, 0 fail. No
forwarders.

### Bugs and candidates

- Settled, not a bug: MusicPlayer::SetVolume ignoring volumes <= 0. The options screen's music slider does not reach
  it: ApplyVolumeSlider sets the VC_Music channel's volume, which Sound2D's mix volume multiplies in, so the slider at
  0 silences the music. SetVolume is reached by the same-track branch of Play and by command SetMusicVolume, whose one
  user is the sailing town ambience (SailingRender: 1 %, then 100 - distance; below 0 the 1 % stays).
- Left alone: Sound2D::Open strcpys from GetSoundDefine(soundId)->filename without the NULL test (soundId out of range
  crashes; the scripts' ids are in range); Destroy does nothing for a sound that has parameters but was never
  initialised (it is not given back to the pool); MusicPlayer::Play, when the new track does not start, puts the old
  one back as current and then stops it (Stop(true) on the sound it just restored): the music ends instead of
  continuing; AudioDriver::GetSample's `<=` bound (u132 fixed it under PIRATES_BUGFIX in its header).
- Odd, left: Sound2D::SetPan reads the system volume into a local and never uses it.

### Next in this lane

u134 (Sound3D, this file's sibling).

## u132, 2026-11-13: AudioDriver (the Miles driver) and the SharedSoundData members

**State:** 86 corpus rows, all written, plus five driver slots that are not functions in the Ghidra project
(12dc10, 12de50, 12e9d0, 12ec90, 12f340). Two files:
- `src/audio/AudioDriver.cpp` / `.h` (new; replaces audio/SoundStreams.h, which is deleted; claims
  `AudioDriver.tsv`, 77 rows): 22 identical, 26 match, 18 inlined, 6 open, 5 "no function at rva" (the five above;
  read with capstone, `build/prep/u132/u132dis.py`). Open, all explained: Init (`atexit` where the original calls
  mss.lib's MSS_auto_cleanup, see NOTES), the four Miles end callbacks (`-0xffffffff`: the original's inline finder
  returns -1 and tests it), SetPosition3D (ours inlines SetSamplePosition3D), Open3DProvider (block layout only).
- `src/audio/SharedSoundData.cpp` (claims appended): MakeSoundFileName, Init, Unload, AddRef, Release,
  CountSoundVariants, GetSize, LoadSoundVariants, the six getters: 8 identical, 2 match, 2 inlined, 1 open
  (LoadSoundVariants: the original inlines AllocSoundMemory and ~AssetStream in its loop). Free<SharedSoundData>
  (u131's) is open only because the original calls Unload through the vtable memory in the inlined destructor.

**The Miles tables** are above, under "Miles calls" (69 call rows + 8 rows for slots that call nothing / repeat;
71 distinct functions, 32 absent from 9.3, med2's port per function).

### Where the unit really is
`checks/units.tsv`: u132 -> audio/AudioDriver, with the note that 12c980..12d4a0 go to audio/SharedSoundData.

### Model
- `AudioDriverBase` (313150): 53 slots, the counts at +8..+0x14 (2D samples, streams, 3D samples, 3D streams), the
  game's six callbacks. `AudioDriver` (313068, 0x68): +0x30 m_unused30 (only slot 39 Reset writes it), digital
  driver, 3D provider (NO_3D_PROVIDER = -1), listener, the six Miles callbacks (stdcall statics), four
  `AudioVoice<H>` arrays ({handle, free}). `eAudioVoiceType` (AVT_Sample / Sample3D / Stream / Stream3D) is the
  first argument of every voice slot; a "handle" the sounds keep is a voice index.
- Slots: 0 Init, 1 Shutdown, 2 Update, 3 GetDirectSound, 4 Open(type, file, size, isMp3), 5 Close, 6
  SetDistanceFactor, 7 SetRolloffFactor, 8 SetDopplerFactor, 9..13 listener (Init, Shutdown, Position, Velocity,
  Orientation), 14 Play, 15 Pause, 16 SetPaused, 17 Restart, 18 ServiceStream, 19..28 rate / loop / volume / pan /
  position get-set, 29..38 3D position / velocity / distances / cone / orientation (getters are stubs), 39 Reset,
  40 CountVoices, 41 CreateVoices, 42 FreeVoices, 43 AllocVoice, 44 FreeVoice, 45..52 create / free per type.
- Renamed across the tree: AudioSystem Get/SetUnk40 -> Get/SetDistanceFactor, AudioSettings::m_unk40 ->
  m_distanceFactor, AC_SetUnk40 -> AC_SetDistanceFactor, QueueSetUnk40 -> QueueSetDistanceFactor (AudioControl.cpp,
  SceneSounds.cpp, AudioQueue, AudioManager.h; claims / names rows); driver Unk6 / Unk18 -> SetDistanceFactor /
  ServiceStream. SharedSoundData::Unload / AddRef / Release return bool (they return 1).
- game/GameGlobals.h: inline `Get3DProvider(i)`; the four provider globals are defined in AudioDriver.cpp.
- AudioSystem.cpp: AllocMilesMemory back to new[] and FreeMilesMemory's (wrong) bugfix removed (NOTES).
- buildcheck: AudioDriver.h, SharedSoundData.h, AudioSystem.h, AudioManager.h pass; GameGlobals.h's two failures are
  render files' own (SceneModelSetup m_unk04, ShipShaders SetCameraNearFar). MovieAndGamepad.cpp now includes
  AudioDriver.h (changed by its lane meanwhile). No forwarders.

### Bugs
Fixed (PIRATES_BUGFIX, NOTES 2026-11-13 u132): the 3D provider flags stored one slot late (options page);
GetSample / GetSample3D's `<=` bound; FreeStreams / Free3DStreams' scalar delete; LoadSoundVariants' unbounded
variant loop. The "end callback that takes a 3D-sample handle" is Miles3DSampleEnd (AIL3DSAMPLECB, H3DSAMPLE): not a
bug — each of the four callbacks is registered for its own kind and searches its own array.
Left alone (NOTES): z = 0 for every 3D position; 2D handles given to AIL_set_3D_position; the dead 3D-stream type;
FreeStreams leaves streams open; Init's size[variant] for a random variant; the 128-byte s_soundFileName.

### For other lanes
- u134 (sounds): a streamed Sound3D opens a type-2 voice, so its end arrives at OnStreamEnd, which searches only the
  2D sounds (AudioSystem.cpp): check whether streamed 3D sounds ever learn they ended.
- menu lane: g_known3DSoundProviders (4e8fc4) is `String[5]` built by 2badd0 (NOTES); OptionsMenu.h declares
  `const char*[5]`. With the provider-flag fix the options page will offer a different set of providers.
- u131's own placeholders remain in SharedSoundData (SoundGroup m_unk30 / m_unk31, the params' unkNN): not this unit.

### Next in this lane
u134 (Sound3D): its slots call driver slots 4, 5, 14..18, 22..24, 30, 32, 34, 38 by these names; the modern port
(Miles 9.3) starts from the tables above.

## u134, 2026-11-13: Sound3D, the root destructor, SoundScapeInstance. u134 finished

**State:** `src/audio/Sound3D.cpp` (new, claims `Sound3D.tsv`, 76 rows): 30 identical, 40 match, 3 open, 3 "no
function at rva". The SoundScapeInstance members (1339f0 Reset, 133a60 Update, 133ac0 PlayScript) are in
`src/audio/Sound.cpp` next to SoundScapeSet (claims `Sound.tsv`): 3 match. 133980 is u131's SoundPool::Release.
`audio/SoundInstances.h` (the provisional header) is deleted; units.tsv: u134 -> audio/Sound3D.

- Open, read: ~Sound3D (the original inlines ~Sound3DParams, the node's release; ours calls AudioSystem.cpp's), GetPlacement
  (the 1.0 / -1.0 direction constants: the original stores immediates, ours loads them), SetVolume (the 1.0 store).
  Inlining / encoding only.
- "No function at rva": GetPitch 1332a0, GetCone 1335c0, AddFlags 133770 (written, claimed; merged by Ghidra into
  the function before, as Sound2D's FadeIn). Not claimed, folded with Sound2D's: GetSoundId 1dbe30, IsStreamed 1319d0
  (claimed as Sound2D's); Sound2D::IsLooping is 132620, claimed as Sound3D's.
- The gate's diff caught one mistake of mine that the summary line did not flag: GetPlacement's PT_Random draws
  below 10 (PT_All..PT_Rears), not 9. Below 0x100 constants are worth a `--diff` on the big functions.

### Sound2D and Sound3D: where they behave differently

1. Driver voice types 1 / 3 (3D sample / 3D stream) for 0 / 2.
2. Update: 3D has no reportStart (no AIL_*_ms_position); it copies the position to lastPosition, runs the delay
   (which then moves a script-placed sound), follows its node, hands the velocity to the driver for caller-placed
   sounds (SPF_Position), and updates the volume through slot 47.
3. ServiceStream on a sample: 2D returns false; 3D calls Pause().
4. Pause: 2D clears m_playing; 3D leaves it set (only m_paused).
5. Shutdown: 2D resets m_sample / m_stream / m_data / the sound id; 3D only m_initialised (Clear resets the rest).
6. Init: 3D refuses a define marked compressed (MP3) first; Open: 2D detects ".mp3" in the file name for the sample,
   3D always opens its sample as not MP3.
7. Open: 3D also applies position, speed, distances, cone and orientation; its pitch is set before the volume.
8. SetPitch: 2D clamps base rate + pitch at 0; 3D does not.
9. SetSettings: 2D applies volume, pan and pitch only; 3D copies the whole Sound3DSettings first (fade, offsets,
   rates included), then applies pitch, position, speed, distances, cone, orientation, volume.
10. Volume to the driver: 2D scale * volume * channel, with params.unk45 as the driver's (ignored) flag; 3D volume
    lowered with the squared distance to the listener (full inside minDistance, 0 beyond maxDistance, between:
    volume minus the fraction of the way in squared distances, so it can go below 0 for a volume under 1), times
    channel * scale, flag false.
11. ApplyScript: 2D volume, pitch, pan; 3D placement, distances, volume, pitch.
12. Sound3DLess also weighs distance (beyond its max distance -2, nearer than the other +1).

### Header changes outside my own

audio/AudioSystem.cpp (PlayScript3D / PlaySoundFile3D: settings.pitch; the scape's Reset / startNext),
audio/AudioManager.cpp (SetSound3DPosition calls SetPosition3D), audio/SharedSoundData.cpp (Sound3DSettings /
Sound3DParams Reset: the renamed fields; u132's file: same note as above), checks/layout/Audio.cpp, names/u130.tsv
(dropped its 1339f0 / 133a60 rows, superseded in u134.tsv). buildcheck audio/Sound.h, SharedSoundData.h: 73 files,
0 fail. No forwarders.

### Bugs

- Fixed (PIRATES_BUGFIX, NOTES 2026-11-13 u133 / u134): Sound3DLess calls GetPosition on a NULL listener (a crash
  whenever the 3D voices run out); Sound3D::Init reads the sound define of id -2 (PlaySoundFile3D) before the table.
- Left alone: Sound3D::Open strcpys from GetSoundDefine(...)->filename without the NULL test (as 2D);
  GetListenerDistanceSquared and the comparator assume a listener (GetListener makes one); GetDistances takes
  (max, min), the reverse of SetDistances (its only caller, Sound3DLess, uses it that way); the distance attenuation
  subtracts the fraction instead of scaling by it.

### Miles calls

None in u134: every 3D call goes through the driver (Play, Pause, SetPaused, Restart, ServiceStream, Close, Open,
Get/SetPlaybackRate, SetLoopCount, SetVolume, Get/SetPosition, SetPosition3D, SetVelocity, SetDistances, SetCone,
SetOrientation). The three direct calls of u133 are in the table above.

### Next in this lane

The gate needs function starts at 131730, 1332a0, 1335c0 and 133770 (facts) for those four claims. AudioManager's
command names still say "Seek" / "WithPitch" where the code is SetPitch / SetVolumeScale (SeekSound2D adds SPF_Pitch
and calls SetPitch; SetSound2DPitch and the WithPitch variants call SetVolumeScale): a rename across AudioManager,
AudioQueue, GameAudio and CityQueries.
