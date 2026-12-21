# Lane: audio port (handoff)

The `PIRATES_MODERN` port of the audio driver to Miles 9.3, 2026-11-13. One source, two builds: the 2003 gate sees
the original's Miles 6.6 calls in the `#else` branches, untouched; the modern build calls 9.3. No wrapper layer,
no second driver class. Evidence and sources: NOTES 2026-11-13 "the audio port".

Files changed: `src/audio/AudioDriver.h`, `src/audio/AudioDriver.cpp`, `src/platform/MovieAndGamepad.cpp`
(`BinkMovie::UseDirectSound`), `pirates.vcxproj` (copies 9.3's plugins). `audio/Sound.cpp`'s three direct calls
(`AIL_stream_ms_position` x2, `AIL_sample_ms_position`) exist unchanged in 9.3: not touched.

## Verified

- **Gate unchanged.** `tools/gate/tucheck.py src/audio/AudioDriver.cpp`, before and after: the same 125 symbol lines,
  scores included (unclaimed 48, match 26, identical 22, inlined 18, open 6, no function at rva 5).
  `MovieAndGamepad.cpp`: UseDirectSound still `match 0.773 22/22` (not recorded before; the `#else` is the original).
- **Compiles in the modern build**, both platforms: `scan.py -p Win32 src/audio/AudioDriver.cpp` compiles (C4100
  warnings only); x64 compiles once `game/GameTypes.h`'s stringp size check is masked (it stops every x64 file).
- **The tree** (`scan.py` over all of `pirates.vcxproj`; other lanes were writing at the same time):

  | | before | after |
  |---|---|---|
  | Win32 | 88 / 164 compile | **159 / 165** |
  | x64 | 6 / 165 | 6 / 165 (every failure is GameTypes.h's stringp check first) |
  | x64, stringp check masked (measurement only, `build/tmp/x64mask`) | | 144 / 165 |

  build.md had 154 Win32 with the Miles types masked; 159 now without a mask. The six Win32 failures left are
  build.md's classes 2 and 4 (FAnimation, SceneModel: `NiControllerSequence::GetCount`; Renderer:
  `GameTexturePalette`; FxWidgetBase: `NiStream::GetLastErrorMessage`; FTrail: `NiTriStripsPtr`; TownMenu: `goto`).
  The 21 masked-x64 failures: Duel.h's size check (class 3, includes SceneSounds / SoundNames) and the same engine
  and conformance errors; none is Miles.

Nothing links or runs yet: everything below is unverified until it does.

## The header

`MilesSample3D`, `MilesListener3D`, `MilesSample3DCallback` (typedefs, both builds): 6.6's `H3DSAMPLE`,
`H3DPOBJECT`, `AIL3DSAMPLECB`; modern `HSAMPLE`, `HDIGDRIVER`, `AILSAMPLECB`. Used by `GetSample3D`, `m_listener`,
`m_on3DSampleEnd`, `m_samples3D`, the 3D helpers and `Miles3DSampleEnd`. A typedef does not change a decorated
name, which is why the gate is unchanged. `MilesAlloc` takes `UINTa` in the modern build (9.3's AILMEMALLOCCB).
`HPROVIDER`, `HSTREAM`, `AILLPDIRECTSOUND`, `AILSTREAMCB` exist in 9.3 and stay.

Layout: the size (0x68) and member offsets are checked only in the 2003 build (checks/layout/Audio.cpp). Modern
Win32 keeps them (every changed member is still one pointer; `HPROVIDER` is `UINTa`, 4 bytes); x64 does not
(pointers), as for every class with pointers.

## The three hard parts

1. **The 3D provider family.** A 3D voice is an HSAMPLE allocated from the digital driver, made 3D by its first
   `AIL_set_sample_3D_position` (SetPosition3D, which Sound3D::Init calls after Open and before Play); the
   listener is the driver (`m_listener = m_digitalDriver`, `AIL_set_listener_3D_*`); the three factors take the
   driver; `AIL_set_speaker_configuration(dig, NULL, 0, 1.0f)` right after `AIL_open_digital_driver` (9.3's
   falloff power bug). Voice counts: no `AIL_set_preference`; with 9.3's default pool of 64 they come out as the
   original's with its default provider, 32 3D / 22 2D / 10 streams, because "Miles Fast 2D Positional Audio"
   also took its 3D voices from the digital driver's 64 (NOTES). `DIG_MIXER_CHANNELS` is therefore not raised
   (raising it only grows the game's voice counts, toward a hardware provider's 64 / 54).
   **Options page**: `Enumerate3DProviders` reports one usable provider named "Miles Fast 2D Positional Audio"
   (pseudo-handle 1). Open3DProvider's search is unchanged except that nothing is opened, so whatever Config.ini
   names, the preferred list's first entry finds it. The 3D sound row (`menu/OptionsMenu.cpp`, untouched) shows the
   provider as before, and its list offers only the "Default" line (that provider); choosing it writes that name.
   Had the provider a new name (med2's "Miles Built-in 3D"), `IsKnown3DSoundProvider` would drop it and the
   Default line would point at provider -1.
   Pirates! differs from med2 here: med2 opened 3D voices separately from its 2D ones and raised the pool; this
   driver keeps the original's one-pool counting.
2. **End-of-sound callbacks.** Kept as callbacks, not polled: 9.3 still has `AIL_register_EOS_callback` (now also
   for the 3D voices, which are HSAMPLEs) and `AIL_register_stream_callback`, with 6.6's semantics (NOTES). The
   `Update` slot stays empty. Threads, unchanged from the original: the sample callback runs on Miles's mixer
   thread, or on the game's thread inside `AIL_end_sample` (Close); the stream callback on Miles's service timer
   thread; both under Miles's mutex. What the game's callbacks touch (AudioSystem.cpp OnSampleEnd and the rest):
   they walk `g_audioSystem.m_sounds2D` / `m_sounds3D` (std::vector) and call Sound2D / Sound3D::OnEnd, which sets
   `m_playing`, `m_params.endTime` (AudioSystem::GetTime) and possibly `Stop(true)` (releases a streamed sound's
   data, marks it for unloading). None of it calls Miles, so no deadlock; the vectors and sounds are changed by the
   game thread without a lock, which was already a race in 6.6 (same thread, same timing). Not made worse, not
   fixed.
3. **Stream volume, pan and rate.** Every stream call 6.6 removed was, in 6.6g's own source, a forward to the
   stream's sample (`AIL_set_sample_volume_pan(stream->samp, ...)`, mssstrm.cpp 1638, 1691, 1776, 1791). The modern
   build makes the same sample call on `AIL_stream_sample_handle(stream)`: GetVolume / SetVolume / GetPan /
   SetPan / Get/SetPlaybackRate for types 2 and 3, and SetStreamVolume. Exact equivalents.

Also:
- `AIL_get_DirectSound_info`: GetDirectSound writes the HDIGDRIVER through its out pointer (and still returns
  NULL); `BinkMovie::UseDirectSound` passes it to `BinkSoundUseMiles` (both libs export BinkOpenMiles). If the
  driver failed to open, Bink gets NULL and plays no sound, where 6.6's Bink made its own DirectSound.
- `AIL_init_sample(S)` -> `AIL_init_sample(S, DIG_F_MONO_16)`. The format does not matter: setting the file
  re-initialises the sample in the file's format (9.3's AIL_set_sample_file / _named_ init with MONO_16 themselves).
- 3D sample file: 6.6's `AIL_set_3D_sample_file` took mono PCM .wav only (anything else failed and the voice was
  freed). The modern build checks the same with `AIL_WAV_info` before `AIL_set_sample_file`, so no 3D sound that
  was silent starts playing.
- `AIL_mem_use_malloc` / `free`: same calls; 9.3 returns the old callback (ignored, as before); the size is UINTa.
- `MSS_auto_cleanup` / `AIL_startup`: unchanged (atexit then AIL_startup). 9.3's AIL_shutdown is guarded, so the
  second shutdown at exit does nothing.
- Redist directory: modern `"miles9"` (relative to the Miles DLL, i.e. the exe's directory); `pirates.vcxproj`'s
  runtime copy now puts `runtime\<arch>\miles\*` (mss*mp3.asi and the filters) there. Not `"miles"`: the release
  sits in the game's folder, whose `Miles\` (case-insensitive) is the original's, with 6.6's plugins in `Miles\win32`
  (checks/lanes/packaging.md).

## The original's quirks, ported as they behave

- z = 0: every 3D voice position reaches Miles as (x, y, 0); the listener gets its full (x, y, z). Kept.
- 2D handles given to the 3D calls (SetSamplePosition3D for type 0, SetStreamPosition3D for types 2 / 3, the
  stream velocity / cone / orientation / distance helpers): no call in the modern build. In 6.6 the handle was not
  a 3D object and got no position; the 9.3 call would make it positional. So a streamed 3D sound still plays as a
  plain 2D stream, and SetPosition3D still returns false for type 2.
- Type 3 (3D streams) stays dead; its `AIL_open_stream((HDIGDRIVER)m_provider3D, ...)` compiles in both and is
  never reached.
- The PIRATES_BUGFIX fixes already in the file (GetSample bounds, delete[], the usable-flag off-by-one) are on in
  the modern build as before; the modern enumeration does not go through the off-by-one loop.

## Unit conversions (every converted call, checked against both headers and both sources)

| 6.6 | 9.3 | units |
|---|---|---|
| AIL_set_3D_sample_volume(S, v) / AIL_3D_sample_volume | AIL_set_sample_volume_pan(S, v, 0.5f) / AIL_sample_volume_pan(S, &v, &pan) | F32 0..1 in both, both apply pow(v, 10/6) (6.6 mssbase.cpp 296, 9.3 wavefile.cpp 5288) and the getter returns v. Pan 0.5 = centre; a 3D voice's pan was never set |
| AIL_set_stream_volume_pan / AIL_stream_volume_pan | AIL_set_sample_volume_pan / AIL_sample_volume_pan on AIL_stream_sample_handle | identical: 6.6's were forwards to stream->samp |
| AIL_set_stream_playback_rate / AIL_stream_playback_rate | AIL_set_sample_playback_rate / AIL_sample_playback_rate on the stream's sample | S32 Hz, forwards in 6.6 |
| AIL_set_3D_sample_playback_rate / AIL_3D_sample_playback_rate | AIL_set_sample_playback_rate / AIL_sample_playback_rate | S32 Hz; 6.6's getter returned the nominal rate, doppler applied separately, as in 9.3 |
| AIL_set_3D_sample_loop_count (U32) / AIL_3D_sample_loop_count | AIL_set_sample_loop_count (S32) / AIL_sample_loop_count | count, 0 = forever; the game passes 0, 1 or n |
| AIL_set_3D_sample_offset / AIL_3D_sample_offset | AIL_set_sample_position / AIL_sample_position | bytes (Fast 2D forwarded to these very calls) |
| AIL_set_3D_position(S, x, y, 0) | AIL_set_sample_3D_position(S, x, y, 0) | world units |
| AIL_set_3D_position(listener, x, y, z) / AIL_set_3D_orientation(listener, ...) | AIL_set_listener_3D_position / _orientation(dig, ...) | same; both left-handed per their docs (not verified) |
| AIL_set_3D_velocity_vector | AIL_set_sample_3D_velocity_vector | units per ms in both; a non-zero vector enables doppler in both |
| AIL_set_3D_sample_distances(S, max, min) | AIL_set_sample_3D_distances(S, max, min, 1) | max first in both; 1 = 9.3's default for the distance-scaled reverb send (no room is ever set) |
| AIL_set_3D_sample_cone(S, in, out, vol) | AIL_set_sample_3D_cone(S, in, out, vol) | degrees, F32. Fast 2D ignored cones; 9.3 enables one only for in < 360 and vol < 1, and the game's defaults are 360 / 1.0 |
| AIL_set_3D_orientation(S, face, up) | AIL_set_sample_3D_orientation | vectors; matter only for cones |
| AIL_set_3D_distance / rolloff / doppler_factor(provider, f) | the same (dig, f) | unitless, default 1.0 in both; the distance factor is used only for doppler in both |
| AIL_init_sample(S) | AIL_init_sample(S, DIG_F_MONO_16) | 6.6 inits to MONO_8; overwritten by the file |
| AILMEMALLOCCB (U32) | AILMEMALLOCCB (UINTa) | bytes |

## For the day it runs (by ear)

Log once at start-up: `m_sampleCount`, `m_sample3DCount`, `m_streamCount` (expect 22 / 32 / 10).

- **2D sound**: menu clicks and interface sounds play, at the original's loudness; Sound2D pan (left / right)
  goes the right way.
- **3D sound position and falloff**: a ship's cannon or a town sound to the left is heard on the left (if
  swapped, the listener's front / up or the handedness differs). Loudness against distance close to the original
  (same law; my estimate, not measured: 9.3's constant-power pan puts about 0.71 on each side of a centred sound
  where Fast 2D's linear split put 0.5, so 3D sounds may come out up to 3 dB louder), silence beyond
  max distance, no change with height (z = 0). Not every 3D sound silent (would mean the speaker configuration
  call did not take). No 2D sound moving around with the camera (would mean a 2D handle became 3D).
- **Music stream volume**: the music slider and fades change the music (stream volume through the stream's
  sample); keep-position cues continue from the right place (AIL_stream_ms_position).
- **End-of-sound re-triggering**: one-shot sounds end and free their voice (voices do not run out after a while);
  looping scripts and ambiences re-trigger; music moves to the next track at the end of one; no crash or hang
  when a sound ends while a scene unloads (the callback race the original has too).
- **Movie audio**: the logos, the intro and the ending have sound, at the movie volume. If silent: Bink found no
  free HSAMPLE (the game holds 54 of the 64 and up to 10 streams), and the pool would need raising past
  64 + streams + Bink's.
- **MP3s load**: sounds whose define is MP3 and the music (if MP3) play, i.e. the plugins in `miles\` were found.
- **Exit**: quitting does not hang or crash in AIL_shutdown.

## Open

- Whether 6.6a's `AIL_set_3D_position` on a 2D handle faults or does nothing (6.6g reads out of bounds): it cannot
  give the sound a position either way, which is what the port relies on.
- Whether 9.3 shares any HSAMPLE of the pool with something else at start-up (counts would come out lower).
- The ear checks above.
