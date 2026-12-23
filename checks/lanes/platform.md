# Lane: platform (handoff)

The game's platform layer: the game clock, gamepad channels and the input log, Bink movies, and (u094 / core)
WinMain and the application window.

## u076, 2026-11-13: platform/MovieAndGamepad (wave 3)

**State**: 25 functions written and claimed: 2 identical, 20 match, 3 open, 0 inlined. 12 functions of the range not
written (a different subsystem, below); 5 engine / library functions identified, not transcribed.
Gate: `python tools/gate/tucheck.py src/platform/MovieAndGamepad.cpp` (bink.h is now on the gate's include path, see
"Outside my files").

Open:
- `BinkMovie::Open` (abce0), `BinkMovie::ShowFrame` (abf10): only `-kRendererPtr -RendererPtr`. The original inlines
  GetD3DDevice (1002d0) at some call sites and calls it at others; ours calls it everywhere. Same calls otherwise.
- `PlayBikMovie` (abb50): our compile does not inline CursorHider's constructor (the ShowCursor(FALSE) loop); the
  original does. Same calls.

### What the range is (aaf00..ace35)

- **aaf00..ab0af, game clock**: GetElapsedSeconds (QueryPerformanceCounter), ResetInputLogTime, UpdateInputLogTime
  (was FUN_004aafd0: once a frame, scaled time, clamp 0.2 s, 64-entry time-stamp ring).
- **ab0b0..ab9df, timed scene effects and a screen flash: not written, a different subsystem** (render / combat
  effects; callers are battle, duel, dance, scene and the main loop d0cd0). Declarations and the layout I read are
  in a new provisional header `src/render/TimedEffects.h`: `TimedEffect` (0x5c bytes), `TimedEffectList`
  (NiTPointerList<TimedEffect*> + an override time at +0x10; the list global is 7268dc per pemf).
  ab0d0 QueueTimedEffectState (the "effect-state function" the scene worker met: effect in ESI, state, durationMs),
  ab180 / ab1c0 / ab200 remove-by-model / remove-by-key / find, ab230 clear, ab290 add (12 args), ab380 a wrapper
  of ab290 with unk08 = 0 (one argument in EDX), ab3c0 remove (stops the sound, waits for the audio queue indices
  8e8ec4 / 8e8ec8 to meet, NiTPointerList::Remove at 100b50), ab440 moves attached effects with their node,
  ab530 update. ab530 posts a 0x64-byte audio command by value (985e0 is its copy constructor, a14b0 the queue's
  post, queue at 8e67b4): an inlined audio helper, needs the audio queue (u071) first. ab800 / ab9e0 are a white
  full-screen flash fading out (two 0xc0-byte SceneModels built with the inline constructor, colour 0x80ffffff,
  alpha (1 - t / duration) * 255); note ab9e0 deletes the sprite at +0x10 but never the one at +0x14 (a leak,
  left for whoever writes it). Suggested unit file: render/TimedEffects (add to checks/units.tsv).
  game/CityEconomy.cpp and town/TownGossip.cpp declare FUN_004ab230 / FUN_004ab0d0 locally; they go when this is
  written.
- **ab0b0, ab7a0, ab7c0**: engine, NiTPointerList<TimedEffect*> deleting destructor / NiTListBase deleting
  destructor / ~NiTPointerListBase (vtables 70bffc, 70bff0). Not transcribed.
- **aba90, abab0**: library, ATL: `_ATL_BASE_MODULE70` member zeroing and `CComCriticalSection::Init`. Not
  transcribed.
- **abb50..ac8cf, Bink movies**: PlayBikMovie; class `BinkMovie` (ctor abc50, UseDirectSound abca0, Open abce0,
  ShowFrame abf10, Close ac130); `CursorHider` (dtor ac1d0); `MovieSubtitles` (Clear ac200, Draw ac2b0, Update
  ac340, Load ac4b0, Next ac860, Start ac880); `Subtitle` (ctor ac660). Subtitles are `<movie>_<LANG>.txt`, lines
  "start, end, fade in, fade out, text" in ms, ';' comments; drawn centred at y 408. ac1a0 is engine
  (NiTArray<Subtitle*> deleting dtor).
- **ac8d0..ace35, gamepad channels and input log**: OutputGamepadChannelRemarksF (static in the original, its own
  "GamePad" group pointer 3260c8), SetGamepadChannelState, UpdateGamepads (aca20), OpenInputLog, LogGamepadInput
  (acb90), GetInputLogTime, RumbleGamepads (acd50), UpdateGamepadRumble (acda0).

The range ends at ace35; ace40 is u077's.

### How it fits with the device layer (platform/Gamepad, f0280..f0d7f, was in core/FileStream)

Two layers, two source files in the original (each has its own static "GamePad" remark group). The device layer
(Gamepad.cpp) emulates the Xbox controller API over joyGetPosEx: OpenGamepads, PollGamepads (reads port 0),
UpdateGamepadChannels (calls SetGamepadChannelState for pads 1..4: 8 buttons, 8 analog buttons, 4 thumb axes), and
SetGamepadRumble. The channel layer here owns `g_gamepads` (pads[0] = the sum of the ports, pads[1..4] = ports, 20
channels each: value, press ms, release ms, next-repeat ms = press + 500), runs once a frame from UpdateGamepads
(OpenGamepads once through a function static, then Poll + UpdateChannels unless the reconnect screen is up or an input
log is being played back), records / replays pad 1 in the input log (/So<name>, /Si<name>, opened on D:), and drives
rumble ramps per player through RumbleGamepads -> SetGamepadRumble. The input log shares one 8-byte record with
g_elapsedSeconds (the frame clock, or a {channel, value} pair when its low word is below 20): see the file statics
s_inputLogChannel / s_inputLogValue.

### Outside my files

- `render/Renderer.h`: FUN_005002d0 -> `LPDIRECT3DDEVICE9 GetD3DDevice()` (includes d3d9.h).
- `render/HudDraw.h`: FUN_004aefd0 -> `float GetHudTextHeight(void* font, const char* text)` (font in EAX).
  (DrawHudText's typed prototype and its int forwarder were already there from another worker.)
- `battle/BattleReset.h`: FUN_00459f80 -> `unsigned int ReadTextAssetLines(NiTArray<String>*, const char*, bool)`;
  FUN_0045a050 removed (it is NiTArray<String>'s destructor, engine; names row).
- `audio/SoundStreams.h`: `class AudioDriver` (vtable 313068) with `GetDirectSound` (slot 3, 12d9a0) and
  `extern AudioDriver* g_pAudioDriver` (4ecd7c).
- `render/TimedEffects.h`: new, provisional (above).
- `tools/toolchain/vc71.py`: `artifacts/extracted/bink-med2/include` added to INCLUDE. The dispatch said bink.h was on
  the include path; it was only in pirates.vcxproj.
- `pirates.vcxproj`: MovieAndGamepad.cpp added.
- buildcheck on every header above: no new errors; the files that fail (game/CityEconomy, SaveGame, TownGossip,
  CityQueries, ShipSpawn) fail on the core consolidation's changes.

For files I may not edit this wave (declared in MovieAndGamepad.h's "For ... (after consolidation)" block):
- game/GameGlobals.h: g_bAppActive (326b3c), g_inputLogTimeStamps[64] (4c8290), g_inputLogTimerCounter (4c84b8),
  g_gameFrameCount (4cab68), g_gamepadTimeMs / g_gamepadPrevTimeMs (4c84d4 / 4c84d8, unsigned; LONGLONG_008c84d4 is
  two ints), g_activeGamepadPort (4c84dc), g_previousGamepads (4c84e0, a `gamepads`), g_playerGamepadPorts[2]
  (4caba8), g_rumbleRamps[2] (4cab70), kUiCamera (NiCamera*, 4e9fe0), g_pInterfaceRoot (NiNode*, 4ea008).
  Also wrong there: `g_pFile` is a FILE* (I cast at each use), `g_inputLogTimeStampIndex` is unsigned,
  `g_bLastSystemTicksMsInitialized` / `g_lastSystemTicksMs` are the guard and value of a function-local static
  (written out by hand in GetMovieClockMs).
- game/GameTypes.h: `gamepadChannel.field_4 / field_8 / field_C` are the press time, release time and next repeat time
  in ms (unsigned).
- audio/AudioDefines.h: `float GetMovieVolume()` (98450; 0 unless g_audioSystem.IsInitialised()); u068 dropped it.

No forwarders left. The modern build: UseDirectSound hands Miles' DirectSound object to Bink through
AIL_get_DirectSound_info, which MSS 9.3 does not have; it becomes `BinkSoundUseMiles(HDIGDRIVER)` under
PIRATES_MODERN (NOTES.md, "Bink and Miles in the modern build"). Not changed here.

### Bugs

- Fixed under PIRATES_BUGFIX: `OpenInputLog` copies the command line from the option on into a 256-byte buffer with
  no bound (NOTES.md 2026-11-13).
- Left alone: `ShowFrame`'s non-stretch path leaks the back buffer when LockRect fails; the movie's subtitle
  wrap is called once on the empty text before parsing (harmless); ab9e0 (not written) leaks one flash sprite.

### Names I am unsure of

g_pInterfaceRoot, g_gameFrameCount, g_rumbleRamps (pemf read it as a camera shake; the writers are elsewhere),
AudioDriver's placeholder slots, BinkMovie::m_unk10 / m_unk14 (released, never set here). All in
checks/provisional_names.tsv.

### Next in this lane

Write render/TimedEffects (ab0b0..ab9df) once the audio queue's command type (u071) and the SceneModel inline
constructor (u083 / u049) are settled; then WinMain (u094), which calls PlayBikMovie, UpdateInputLogTime,
UpdateGamepads and UpdateGamepadRumble from its frame loop (d0cd0 is in u093's range).

## u094, 2026-11-13: platform/WinMain (wave 3)

**State**: 20 functions claimed in `checks/claims/WinMain.tsv` (19 of the range and the class's deleting destructor
d4c60): 1 identical, 9 match, 1 inlined, 9 open, 0 not written. d4580 is engine (below). Plus three of u108's
application members written into platform/Application.cpp (Create f3f40, Run f4010, Quit f40c0: all match).
Gate: `python tools/gate/tucheck.py src/platform/WinMain.cpp` and `... src/platform/Application.cpp`.

Open (all read; none is a behaviour difference I know of):
- `PiratesApp::OnActivate / OnDeactivate / OnSessionLogoff / OnSessionLogon` (d3e50, d3ef0, d3f50, d3f90): the
  original inlines AudioManager::Resume / Pause (the AudioCommand copy 985e0 and AudioQueue::Post a14b0); ours calls
  them.
- `??_GPiratesApp` (d4c60): the original inlines Quit; ours calls it.
- `ShutdownEngine` (d3720): cl does not inline ~ScreenFlash (the original does, calling ~RenderTexture 50ba80);
  __forceinline makes it call a deleting destructor instead, so left.
- `SetAudio3DDriver` (d4500): only the by-value String's destructor shape (-0xfffffff8).
- `WinMain` (d3fd0): `g_unkAppText = g_app.m_unk48` is an inline copy-and-assign in the original.
- `InitEngine` is `inlined` with one extra callee: the original calls SelectDefaultLanguage through the vtable, ours
  directly (g_struct1 is an object). The NiNode::AttachChild calls are at vtable +0x6c with the SDK headers and +0x70
  in the original: the scene-object slot Firaxis added (the added virtual db0a0 is not called or overridden here).

### What the range is (d1a60..d45be)

Config.ini (LoadConfigFile, WriteConfigString d2100, WriteConfigFile), the watchdog thread, the wait cursor, the
engine start-up and shut-down (InitEngine, ShutdownEngine), SetResolution, PurgeTextCache (the text cache of u078's
DrawWorldText / DrawHudText at 326bb4), FormatFileTime (the exe's date into g_buildVersion), the game's application
class PiratesApp (vtable 70de80: Idle d3df0 runs the whole game (2b810) and returns false; HandleMessage d3e00; the
four activation / session handlers), WinMain, ApplyVolumeSettings, SetAudio3DDriver. d4580 is engine
(NiTPointerList-style destructor, vtables 70e058 -> 70e04c), not transcribed. The class's destructors are past the
range: d4c60 (claimed here), d4cb0 = ~GameApp, d4d80 its deleting form, and the static initialiser / atexit 2bb400 /
2bf0d0 (not written). d4a30 (u095's) is ShutdownAssetIndexes, named only.

### Start-up order (WinMain, then InitEngine)

1. Num Lock state read; the exe's file time into g_buildVersion; current directory = the exe's folder.
2. LoadConfigFile("Config.ini") from the user folder (no width: 800x600 and g_bRecreateConfigFile). /SAFEMODE: 800x600
   written back. /BREAK= read and ignored.
3. g_app.Create("Sid Meier's Pirates! 21031" (instance mutex), "Sid Meier's ~ Pirates!", hInstance, width, height,
   fullscreen, icon): AcquireSingleInstance, g_pApp, CreateGameWindow (client size width x height; fullscreen
   WS_POPUP|WS_VISIBLE, windowed WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_MAXIMIZEBOX; placed at width/8, height/8),
   WTSRegisterSessionNotification, srand(GetTickCount), OnCreate, GetModuleVersion. Failure: -1.
4. /UPDATE -> g_bUpdate. InitEngine(hWnd, width, height, fullscreen, true): g_bDisableShadersActive; watchdog
   thread if "WatchDog"; CreateRenderer(NULL, fullscreen, hWnd, width, height, true); asset indexes reset, new
   AssetIndex("Assets"); wait cursor on; Text.INI tokens (formatter output = g_strBuffer, '@', default language);
   renderer failure: "requires DirectX 9.0c" below 0x90003, else "Unable to initialize DirectX", return false (WinMain
   returns 100). Then SetGamma, a screen-stack push, the audio manager start (sound off if it fails), the "custom"
   asset folders (game folder, then user folder), the FPU remark, two shader libraries + the DX9 program folder,
   background colour (94,164,226), the screen flash object, 11 scene nodes (8 under g_spSceneRoot, one child under
   g_spInterfaceRoot), the world camera (fov 45, at (10000,10000,3000), turned 45 degrees about y then z), fog (colour
   (93,163,225), depth 0.99) on the scene root, FUN_004d0080, the interface camera, the shadow manager, the node list,
   the default font (NewFontWithButtons_150.fnt), scene update, FUN_004ff6b0, the four shader choices, Wake.ini.
5. Screen size = interface size (640x480); RegisterSaveFileAssociation when m_version[0] is 0; shortcuts "Saves",
   "Config", "KeyMap" to the user folder; the two logo movies unless SkipIntro; FUN_0042c000; quit here ->
   ShutdownEngine.
6. Title screen (titleScreen.dds for US / Canadian English, else titleScreen_Euro.dds), one frame (d0cd0), the
   benchmark + WriteConfigFile when the config was new, CreateWorldScene, the /FXSLOAD= save name, g_app.Run(),
   DestroyWorldScene, ShutdownEngine, Num Lock restored, the WM_QUIT code returned.

### For the modern build's two features

**Widescreen.** This unit fixes the window and interface geometry: the window's client area is exactly the
Config.ini WindowWidth x WindowHeight (any aspect; no mode list here, SetResolution takes what the options screen
gives); the device is that size (CreateRenderer / Recreate). The interface is a 640x480 coordinate space
(g_windowWidth2 / g_windowHeight2 = g_windowWidth3 / g_windowHeight3 = 640 / 480, set by WinMain and SetResolution,
never the window size) drawn by kUiCamera, whose frustum is always 0.5 wide and (height / width) * 0.5 high at
distance 640: the whole 640 width always fills the window and only 640 * height / width of the 480 height shows
(360 at 16:9: 60 units cut at top and bottom). So at 16:9 the interface is cropped vertically, not stretched or
pillarboxed, and a cursor scaled to 640 by the window width (2c170) lands where the camera shows it only if the y
scale and the crop offset are applied too. A widescreen fix touches InitEngine's and SetResolution's frustum (and
the world camera's, which GameCamera's constructor sets 4:3, in render/Renderer) together with 2c170.

**Alt-tab.** WndProc (platform/Application) turns WM_ACTIVATE into m_bActive (inactive also when minimised) and
calls OnActivate / OnDeactivate; there is no WM_ACTIVATEAPP handling. OnDeactivate pauses the audio and sets
GF_UnkPaused (remembering whether it was already set); OnActivate resumes the audio, restores the flag, and draws a
black full-screen quad. g_app.m_bActive (the database's g_bAppActive, 326b3c) stops a movie. Session logoff / lock
(WM_WTSSESSION_CHANGE) sets m_bLoggedOff, under which Run only waits for messages (the frame loop itself runs inside
Idle, so this matters only before Idle starts) and the audio is paused. No game code handles a lost device: the only
caller of NiDX9Renderer::Recreate in the game band is SetResolution; a fullscreen alt-tab relies on the engine's own
lost-device handling.

### Outside my files

- platform/Application.h / .cpp (my lane, free): GameApp corrected (slot 0 is the destructor; Idle / HandleMessage
  with the base's bodies; OnCreate is slot 8; members m_bQuitting, m_bLoggedOff, the saved accessibility structs,
  the mutex, the version shorts, the strings); Create, Run, Quit written (u108's range; rows added to
  checks/claims/Application.tsv); WndProc calls Quit. FUN_004f4260 -> CreateShortcut, FUN_004f46e0 ->
  GetCommandLineSaveFile, RegisterSaveFileAssociation takes const char*.
- platform/MovieAndGamepad.h / .cpp: PlayBikMovie takes the unread float every caller passes (claim symbol changed);
  calls PurgeTextCache.
- render/Renderer.h: CreateRenderer (100080), DestroyRenderer (ffe70), SetGamma (100950), LoadShaderLibrary (1004e0),
  `NiDX9RendererPtr g_spRenderer` (4ea08c), FUN_004ff6b0(NiCamera*, float). (GameCamera arrived from another worker
  while I wrote.)
- render/ShipShaders.h: ShaderChoice and its four classes, g_shaderChoices; FUN_004d4a30 -> ShutdownAssetIndexes.
- render/FShadowManager.h: FShadowManager (ctor / dtor), RenderTexture, g_pShadowManager.
- render/HudDraw.h: TextCacheEntry, g_textCache (326bb4); FUN_004af030 -> DrawHudImage; FUN_004b0560 -> SetNumLock.
- render/SceneLighting.h: FUN_004ad050 -> GetDirectXVersion(DWORD*). render/TimedEffects.h: ScreenFlash,
  g_pScreenFlash.
- terrain/FLandscapeCells.h: UnkNodeList, g_pUnkNodeList. quest/TreasureMaps.h: AdvancedLighting (~ at 954c0).
- sailing/SeaLife.h: FUN_00497fd0 / FUN_00498260 take the AudioManager (they are its start / stop, u067's range).
- ui/FFont.h: FFontText. pirates.vcxproj: WinMain.cpp added.
- buildcheck on all of these: no new errors (battle/ShipBattleCore.cpp fails on its own line 373, in progress).

**scaffold.cpp defines WinMain too**: the modern build now has two. CLAUDE.md says to delete scaffold.cpp when the
first real unit lands; I left that to the lead.

Forwarders left (TODO(handoff)):
- `PlayBikMovie(const char*)` (platform/MovieAndGamepad.h) until menu/IntroScene.cpp (in progress) passes 1.0f.
- ShutdownEngine casts WorldLabelManager (void* in GameGlobals; its users include files in progress) to FFont*.

After the consolidation finished, the blocks were moved: g_masterVolume .. g_danceVolume are float in GameGlobals;
the scene smart pointers (g_spCamera .. g_spUnkSceneNode6, kUiCamera) are in GameGlobals, next to the older raw
declarations of the same addresses (g_pCamera, g_pUnkWorldRoot, g_pUnkLitNode, g_pUnkSceneNode2/3,
g_pInterfaceRoot; g_pUnkWaterArg / g_battleModelParent in lane headers): **two variables per object in the modern
build until they are merged** (their users are in progress: dance, duel, scene, menu, battle); u076's MovieAndGamepad
block went into GameGlobals (the gamepad / input-log globals) and AudioManager.h (GetMovieVolume, already there);
g_bAppActive / g_bAppSuspended are g_app.m_bActive / m_bLoggedOff (input/Input.cpp and MovieAndGamepad.cpp use the
members now); AssetIndex's constructor and MountAssetIndex take const char* (core/AssetIndex.h / .cpp, claims and
names updated; MountAssetIndex still matches); TextFormatter::Reset (f74e0) declared in core/TextFormat.h (not
written); AcquireSingleInstance / GetModuleVersion declared in core/VirtualStream.h (u112's range, not written);
g_pAdvancedLighting is an AdvancedLighting* (input/Input.h), SetNumLock replaced FUN_004b0560 in input/Input.cpp.
g_lastWatchdogTime / g_bWatchdogInitialized stay globals: they are WatchdogThreadFunc's function-local static and
its guard, written out by hand like u076's clock.

### Bugs

- Fixed under PIRATES_BUGFIX: WinMain does not restore Num Lock when the game is quit during the logo movies.
- Left alone (NOTES.md 2026-11-13): LoadConfigFile's DisableShaders auto-detection writes the variable InitEngine
  overwrites; FormatFileTime's buffer handling; ShutdownEngine leaves WorldLabelManager / g_pShadowManager dangling.
  For u078: SetNumLock's Windows 9x branch ANDs with 1 instead of clearing the bit.

### Names I am unsure of

In checks/provisional_names.tsv: PiratesApp, the Unk scene nodes, g_unkAppText and GameApp's version / string
members, g_interfaceCameraDistance, g_pUnkFont, g_bUnkPausedBeforeDeactivate, the shader-choice classes,
UnkNodeList / RenderTexture / FFontText / TextCacheEntry, TextFormatter_Reset, CreateShortcut,
GetCommandLineSaveFile, AcquireSingleInstance, GetModuleVersion, GetDirectXVersion, DrawHudImage.

### Next in this lane

The rest of platform/Application: ~GameApp (d4cb0) and its deleting form (d4d80), OnCreate (f47b0), the window-size
helper f4210, CreateShortcut (f4260), RegisterSaveFileAssociation (f4440), GetCommandLineSaveFile (f46e0), f40f0,
and the static initialiser of g_app (2bb400; the field at +0x10 is built by fcbe0). Then render/TimedEffects
(ab0b0..ab9df) as the u076 entry says. Delete src/scaffold.cpp once the lead agrees.

## u095 / u076 rest, 2026-11-13: platform/Application, render/TimedEffects, render/ShipShaders (wave 3)

**State**: 44 functions claimed this session: 4 identical, 27 match, 1 inlined, 12 open; the u095 range's
shipwright screen not written (town lane). Gates: `python tools/gate/tucheck.py src/platform/Application.cpp`,
`... src/platform/WinMain.cpp`, `... src/render/TimedEffects.cpp`, `... src/render/ShipShaders.cpp`,
`... src/core/AssetIndex.cpp`.

Open (all read; none a behaviour difference):
- GameApp::GetWebBrowser (f40f0), CreateShortcut (f4260), RegisterSaveFileAssociation (f4440): the temporaries'
  ~String; the original's calls land on 12fb0 (Free, folded with ~String by ICF), ours on 12c90. CreateShortcut
  also shows the CLSID / IID globals (import data, no names rows).
- `_$E2` (2bf0d0, g_app's atexit destructor) and `??_GPiratesApp` (d4c60): the original inlines Quit.
- `??_GAssetIndex` (d4aa0), ShutdownAssetIndexes (d4a30): our cl does not inline ~AssetIndex.
- StartScreenFlash (ab800): the original inlines SceneModel's inline constructor's Load (baae0, be3f0, baca0).
- UpdateTimedEffects (ab530): the original inlines AudioManager::SetSound3DPosition (the 985e0 copy and a14b0 post).
- ShipHullShaderChoice (d4890): the string's address is an immediate in the original (SBB / AND), a relocation in
  ours.
- Reflection::CreateCamera (d4f10), Reflection::Render (d4fe0): GameCamera::Animate (ff6b0) has no names row yet
  (render/GameCamera is in progress), so the gate maps ours to SceneModel::Animate by its short name. Render also
  calls GetCameraFov, which the original inlines.
- Reflection::FlipCulling (d5480): the original inlines AttachProperty (calling the list's AddHead) and
  NiDynamicCast.

### Which function went where

- platform/Application: ~GameApp (d4cb0), GetWebBrowser (f40f0, was FUN_004f40f0), GetWindowSize (f4210, was
  FUN_004f4210), CreateShortcut (f4260), RegisterSaveFileAssociation (f4440), GetCommandLineSaveFile (f46e0),
  OnCreate (f47b0). platform/WinMain emits `??_GGameApp` (d4d80) and g_app's initialiser `_$E1` (2bb400) and
  atexit destructor `_$E2` (2bf0d0): cl 13.10 numbers the dynamic initialisers per file and g_app is the first;
  the claims are in WinMain.tsv.
- core/AssetIndex: the AssetIndex constructor (d4b00), its deleting destructor (d4aa0), ShutdownAssetIndexes
  (d4a30).
- render/TimedEffects (new; checks/units.tsv note: u076's ab0b0..ab9df): ab0d0..ab9e0, 12 functions.
- render/ShipShaders (u095's own file): the four ShaderChoice constructors and their four virtuals (d4720..d4950),
  Reflection (d4da0..d5590: the constructor and destructor are inline in ours; Release, Init, CreateCamera, Render,
  CreateReflectionTexture, SetUpSurface, MirrorScene, FlipCulling, GetReflectionMatrix), PiratesScreenShot's
  constructor (d5860) and PrepareFrame (d58b0, vtable slot 2).
- Not written: d5910..d65ff (d5910, VisitShipwrightCore d5a50, d5b90, d5bd0, d6330, d65b4) is the shipwright
  screen, town/Shipwright: the town lane's, in progress. Their two declarations stay in render/ShipShaders.h for
  town/TownMenu.cpp.
- Engine / library code in the ranges, not transcribed: d45c0 / d4be0 (NiTStringMap<FpkArchive*> deleting
  destructor and destructor), d45e0 (NiTListBase deleting destructor, vtable 70e04c), d4600 (a NiTMap item clear),
  d4620 / d4660 / d46a0 / d46e0 (NiTMap deleting destructors), d4a10 / d4a20 / d4bb0 (NiFogProperty GetRTTI and
  type, NiTextureAccumulator GetRTTI), d57d0 / d5810 / d5840 / d5850 (NiStencilProperty constructor, deleting
  destructor, GetRTTI, type); ab0b0 / ab7a0 / ab7c0 (NiTPointerList<TimedEffect*> destructors). Names rows for
  those the gate needed are in checks/names/u095.tsv.

### What they are

- GameApp (0x58 bytes, vtable 70df44): m_savedKeys (AccessibilityKeys, now with its restoring destructor in
  core/VirtualStream.h), m_instanceMutex (InstanceMutex, new: the destructor's order implies member objects),
  m_webBrowser (the HKCR http open command, read once; 2b810 opens http://www.firaxis.com with it), m_version (a
  FileVersion: g_unkAppText is its text, renamed g_versionText; WinMain's m_version[0] is .major).
  AcquireSingleInstance was CheckSingleInstance (fdbe0, u112's): Create passes the class before the title.
- Timed effects: TimedEffect +8 is the node the effect follows (AnimateTimedEffects), and the key the removals
  compare; +0x24 the size; the sound is a Sound3D handle. TimedEffectList is a struct (list + override ms), not a
  derived class. ab380 is AddTimedEffect without a node (duration in EDX). The screen flash: duration and elapsed
  (floats; the fields keep the names startMs / nowMs for menu/PauseMenu.cpp), the capture (a 1024 x 1024
  RenderTexture drawn by d1240), a quad showing it and a white quad.
- ShaderChoice's slots: Attach (NiShaderFactory::AttachShader), AttachAll (1012b0, AttachShaderTree), Detach (only a
  matching name and implementation), DetachAll (101370). Reflection is the dance floor's and the duel water's
  mirror ("TDanceReflections_11", "mtxReflect"); GetReflectionMatrix is Water::GetReflectionMatrix's twin with the
  projection scaled by 1 / near and the result transposed.

### Outside my files

- core/VirtualStream.h: AccessibilityKeys' destructor, FileVersion's constructor; the stale "not written" block
  (AcquireSingleInstance, GetModuleVersion(HINSTANCE, unsigned short*)) removed.
- core/AssetIndex.h / .cpp: the AssetIndex constructor and ShutdownAssetIndexes (moved from ShipShaders.h).
- platform/WinMain.h / .cpp: g_versionText; g_buildVersion defined (it had no definition; char[800]); input/Input.h:
  BUILD_VERSION_CAPACITY.
- render/FShadowManager.h: RenderTexture gets Create (50baf0), Render (50bbc0), GetTexture, the texture and draw
  function members; FUN_0050baf0 / FUN_0050bbc0 removed (no callers).
- render/ShipModelSetup.h: FUN_004bd600(SceneModel*, colour), FUN_004bd640(SceneModel*, NiTexture*).
- town/TownScene.h: UnkAudio1's seventh argument is Sound3D** (its callers pass 0); FUN_00489210(Sound3D**) (posts
  AC_ReleaseSoundB).
- render/Renderer.h: AttachShaderTree / DetachShaderTree declared; the render worker moved them to
  render/SceneGraph.h, which ShipShaders.cpp includes.
- platform/MovieAndGamepad: ShowFrame's back-buffer leak fixed; g_spInterfaceRoot instead of the raw name; the
  header includes render/TimedEffects.h for FUN_004ab0d0's users.
- pirates.vcxproj: TimedEffects.cpp, ShipShaders.cpp. checks/names/u094.tsv: g_versionText; the fdbe0 / fdc60 rows
  dropped (u112 has them). buildcheck: no errors from these changes; the failures it shows are other workers'
  files in progress (SceneModel, GameCamera, ShipBattleCore, Duel, Tavern).

Forwarders left (TODO(handoff)):
- render/TimedEffects.h: FUN_004ab0d0 (menu/IntroScene.cpp, town/TownGossip.cpp) and FUN_004ab380
  (render/SceneModel.cpp: its call passes the size where it says rate and the duration last; the forwarder keeps
  that order). platform/MovieAndGamepad.h includes render/TimedEffects.h only for FUN_004ab0d0's users.
- ScreenFlash::startMs / nowMs keep their names for menu/PauseMenu.cpp: rename to duration / elapsed with it.

### Bugs

- Fixed under PIRATES_BUGFIX (NOTES.md 2026-11-13, platform lane): UpdateScreenFlash never deleted the white quad;
  BinkMovie::ShowFrame leaked the back buffer when LockRect failed; QueueTimedEffectState read index -1 when no
  state was queued.
- Settled, left: FormatFileTime (its one caller passes an empty global buffer); ShutdownEngine's dangling
  WorldLabelManager / g_pShadowManager (nothing reads them after it: WinMain returns). Left alone: the full state
  queue replacing its last state; UpdateTimedEffects' NULL-model path writing through NULL (every caller passes a
  model).

### Scene smart pointers and raw names (for the lead's merge)

One variable per address, the smart pointer. Raw declarations are in game/GameGlobals.h unless noted.

| address | keep (smart pointer) | raw name(s) | raw type | files using the raw name |
|---|---|---|---|---|
| 4e9fd8 | g_spCamera | g_pCamera (also input/Input.h, render/SceneLighting.h) | NiCamera* | battle/ShipBattleCore, dance/Dance, dance/DanceSupport, duel/Duel, duel/DuelSetup, game/CityEconomy, game/GameState, input/Input, land/LandBattleDraw, land/LandBattleScene, menu/IntroScene, pedia/PediaPages, pedia/PediaText, quest/TreasureMaps, sailing/FleetAndLandmarks, scene/MaroonAndPrison, scene/PirateCaptainEncounter, scene/PlunderScene, scene/TownInterior, sneak/SneakDraw, sneak/SneakSupport, town/TownMenu |
| 4e9fe8 | g_spSceneRoot | g_pUnkWaterArg (render/SceneLighting.h) | NiNode* | dance/Dance, dance/DanceSupport, duel/DuelSetup, sailing/FleetAndLandmarks |
| 4e9fec | g_spUnkWorldRoot | g_pUnkWorldRoot (also render/SceneLighting.h) | NiNode* | dance/Dance, dance/DanceSupport, duel/Duel, duel/DuelSetup, game/CityEconomy, menu/IntroScene, scene/PlunderScene, scene/TownInterior, sneak/SneakAroundTown, town/TownMenu |
| 4e9ff0 | g_spBattleModelParent | g_battleModelParent (battle/BattleShipMotion.h) | NiNode* | battle/BattleShipMotion, scene/MaroonAndPrison |
| 4e9ff4 | g_spUnkLitNode | g_pUnkLitNode | NiNode* | game/CityEconomy, terrain/Terrain |
| 4e9ffc | g_spUnkSceneNode2 | g_pUnkSceneNode2 (also render/SceneLighting.h) | NiNode* | dance/Dance, dance/DanceSupport, duel/Duel, duel/DuelSetup, game/CityEconomy, land/LandBattleScene, scene/MaroonAndPrison, scene/PirateCaptainEncounter, sneak/SneakAroundTown |
| 4ea000 | g_spUnkSceneNode3 | g_pUnkSceneNode3 (also render/SceneLighting.h) | NiNode* | battle/ShipBattleCore, dance/Dance, dance/DanceSupport, duel/Duel, game/CityEconomy, land/LandBattleScene, menu/IntroScene, pedia/PediaPages, scene/MaroonAndPrison, scene/PirateCaptainEncounter, scene/PlunderScene, scene/TownInterior, sneak/SneakAroundTown, town/Governor |
| 4ea008 | g_spInterfaceRoot | g_pInterfaceRoot; g_pUnkOverlayNode (menu/IntroScene.h) | NiNode* | g_pInterfaceRoot: battle/ShipBattleCore, dance/Dance, menu/IntroScene, menu/LoadSaveMenu, pedia/PediaPages, pedia/PediaText, quest/TreasureMaps, quest/VillainQuests, scene/PirateCaptainEncounter, scene/TownInterior, ui/MapScreen; g_pUnkOverlayNode: duel/Duel |

4e9fdc (g_spUnkCamera), 4e9fe0 (kUiCamera), 4e9ff8, 4ea004, 4ea00c and 4ea010 have no raw twin. None of the raw
names has a definition in src/ (the modern build's link needs the merge).

### Next in this lane

The platform lane's ranges are written. Around it: town/Shipwright takes d5910..d65ff (town lane); the ScreenShot
base class (1022c0, 102320, 1023e0) is u114's; rename ScreenFlash's fields with menu/PauseMenu.cpp; drop the
forwarders above when their callers are free.
