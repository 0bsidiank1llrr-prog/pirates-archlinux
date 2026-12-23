# Lane: menu (handoff)

The front end: the new-career sign-up sheet, the opening tavern scene, and (later) the pause menu and the other
menu screens.

## u049, 2026-11-13: menu/NewGame (and the start of menu/IntroScene)

**State**: 5 functions written and claimed, none left out. 1 match (DrawSignupHint), 4 open, each only by inlining
or a lowering the compiler chose (below). 0 identical.

- 6e300 `DrawSignupSheet`: open. The name-shrinking loop has `MeasureTextScaled` (aef70) inlined in the original
  (-MeasureText, -WorldLabelManager, -g_pCurrentFont, -g_windowWidth, -0x3ff); the tick-box colour
  `colour != disabled ? white : disabled` is lowered with 0x7fc1d7e9 here and 0x803e2817 there.
- 6eb00 `ChooseSignupOptions`: open. `GetInput("Menu")` (2e440) is inlined in the original together with the
  NiTMap lookup (-sprintf, -g_inputMap1); the key test is a subtraction chain there (-0x106), compares here.
- 6edc0 `AttachCaptainCandleLights`: open on `+0xfffffff8` only: the String destructor's header pointer, `add -8`
  here and `lea [ebx-8]` there. Diff read: same calls in the same order.
- 6ee50 `LoadIntroTavernScene`: open. The original inlines `WaitCursor` (12db0 / 12da0), `SetCameraNearFar` (12840,
  with `NiCamera::SetViewFrustum` and FUN_004ad820 inside), `TurnOffWorldLights` (81100), `SceneModel::SetUnk8000`
  (c0870, the -0x8000) and, for the one quad with no path, `SceneModel::Load` (bdca0: -GetCurrentThreadId
  -FUN_004baae0 -FUN_004be3f0 -FUN_004baca0).

**Edges.** The dispatch's range 6e080..6f6cf is two things. 6e080..6edbf is the sign-up sheet: NewGame.cpp.
6edc0 / 6ee50 load the tavern scene of the opening into a struct that is a local of u050's 6fe30 (the tavern, "Take
yer pick!"): they went into **menu/IntroScene.cpp** with the struct (`IntroTavernScene`, IntroScene.h). IntroScene.h
is now partly written: its u050 prototypes are still the provisional ones, under a "Provisional:" line. Conversely,
u050's 70b90 (typing the name, calls DrawSignupSheet(true)), 71860 (the sheet's setup: "signUp_BG.dds",
"signupfont_48pt.fnt", the Continue button), 719a0 (its teardown) and 71a40 (the driver: name, then the choices, then
the start year) are the sign-up sheet's: they could go into NewGame.cpp. The u050 worker decides.

Data defined in NewGame.cpp (initialised .data of this range): `g_signupCursor` (325748, -1),
`g_signupChoicesEnabled` (32574c), the two box textures and `g_signupPortraits[5][5]` (325750..3257bb).
During the sheet `g_eraStartYear` holds the era index 0..4; 71a40 turns it into the year afterwards (3 for an
Apprentice).

**Header changes outside my own** (all provisional headers of units not in this wave):

- input/Input.h: `HitTestClickRegions` (2c6f0), `PlayMenuSound` (2e730), the click-region arrays with `kRegionY0` /
  `kRegionY1` (were DAT_), `AddClickRegion` and `FlushInput` (inline helpers the original inlines),
  `INPUT_KEY_VIRTUAL` / `INPUT_KEY_REGION`, `GetRawInput` takes `const char*`. Another worker has since reworked the
  file (GetInput, g_mouseButtons); I follow its names.
- town/TownScene.h: `DrawDialogFrame(width, height, x, y)` (881b0); FUN_004889c0 takes the sound record pointer and a
  float (the signature town/TownGossip.cpp declared locally).
- audio/AudioControl.h: `PlayUiSound` (a2380).
- render/HudDraw.h: `DrawHudText(void* font, const char* text, ...)`, `kHudQuad(NiTexture*, ...)`,
  `MeasureTextScaled(font, text)` (aef70), FUN_004af680 (a character model; takes an NiNodePtr by value and returns a
  SceneModel*), FUN_004afd20(NiAVObject*).
- ui/FFont.h: `MeasureTextHeight(text, font)` (1096b0).
- scene/TownScenery.h: FUN_004cddf0 returns `NiTexture*` and takes `int*` width / height.
- render/FAnimation.h: FUN_00505fc0 / FUN_00506040 take an `FAnimation*` and a sequence id.
- menu/PauseMenu.h: `KfmButton` (FUN_004b17f0's button; only its animation at +0x23c is known).
- render/SceneLighting.h: FUN_004ae5b0(SceneModel*, camera name).
- render/ShipModelParts.h / ShipModelSetup.h: FUN_004c1080 / FUN_004c12a0 typed; FUN_004c0870, FUN_004beee0,
  FUN_004bdca0 became SceneModel members.
- render/EffectManager.h: **`SceneModel` (vtable 6fd14c) derives from `NiRefObject`**: refcount at +4, and its inline
  constructor increments `LiveSceneObjects` (327444), which is `NiRefObject::ms_uiObjects`. Members added: the inline
  constructor (path, flags, parent, x, y, width, height, colour, texture rect) that calls `Load` (bdca0), `GetRoot`
  (baaa0), `SetUnk8000` (c0870), `SetLitNode` (beee0), the fields m_magic, m_pRoot, m_flags, m_shadowPoint,
  m_pLowDetail, m_unk64. u053 and others edited the same class at the same time; the merge is in the file.

buildcheck on all of these: a scratch file with both the old and the new call shapes compiles; every failure in the
tree's other files is the core consolidation's (stringint_map, struct1_*, AssetStream), none from these headers.

**Forwarders left** (TODO(handoff)): Input.h `FUN_0042c6f0` (town/TownGossip.cpp); HudDraw.h the old int
`DrawHudText` (game/CityEconomy, EventLog, ShipSpawn, town/TownGossip) and the old `kHudQuad` (game/EventLog);
FFont.h `FUN_005096b0` (town/TownGossip); TownScenery.h the old `FUN_004cddf0` (game/EventLog); EffectManager.h
`FUN_004baaa0(SceneModel*)` (now a forwarder to GetRoot).

**For the lead (after consolidation)**: blocks in menu/NewGame.h (g_screenId, WorldLabelManager, g_pCurrentFont,
g_pUnkMenuFont 4c9570, g_menuSelectSound 4c8270, g_menuHighlightSound 4c8278) and menu/IntroScene.h (g_screenDepth,
g_screenStack, the `PushScreenState` helper, g_pCamera, g_pUnkWorldRoot, g_pUnkSceneNode3, g_bUnkSceneLightsAttached,
g_pUnkOverlayNode 4ea008). `PushWorldLightsOff` (battle/BattleSetup.h, another worker's) leaves out the store
`g_bUnkSceneLightsAttached = 1` that both of its inlined copies (6ee50, 6fe30) and `PopWorldLights` (81180) make:
LoadIntroTavernScene makes it after the call; it belongs in the helper.

**Engine code**: cce40 (`SetViewFrustum`) is `NiCamera::SetViewFrustum` from NiCamera.inl, emitted out of line;
327444 is `NiRefObject::ms_uiObjects`.

**Bugs**: none fixed. Oddities left: Up plays the highlight sound through PlayUiSound(4), Down through
PlayMenuSound(5) (the same sound, two switch functions numbered one apart); the keys cannot reach Continue (the
cursor stops at the last era); the shipped text "consumate" is kept.

**Names unsure** (in checks/provisional_names.tsv): g_pUnkMenuFont, g_pUnkOverlayNode, SceneModel::SetUnk8000,
SceneModel::m_shadowPoint, KfmButton, IntroTavernScene::bar, PlayUiSound. The names rows for SceneModel members carry
the decorated symbol (a bare `Load` / `GetRoot` collides with other classes' members in the gate's resolver).

**Next in this lane**: u050 (menu/IntroScene): the tavern 6fe30 owns the `IntroTavernScene` local; check the struct
against its uses there (it may be longer than +0x40) and decide where 70b90 / 71860 / 719a0 / 71a40 go.

## u050, 2026-11-13: menu/IntroScene (and the rest of menu/NewGame, and sailing/SailingLoop's first function)

**State**: all 14 functions written and claimed. 0 identical; 7 match (709b0 ~IntroTavernScene, 6f860
DrawIntroTavernScene, 6fd50 HighlightIntroCaptain, 6f6d0 UnloadIntroTavernScene, 71860 BeginSignupSheet, 719a0
EndSignupSheet, 71a40 RunSignupSheet); 1 inlined (71b40 PrepareSailing: GetRoughDistanceFromComponents inlined there);
6 open, each only by inlining or a lowering the compiler chose:

- 6fa20 `PlayIntroTavernShot`: `GetHudTextHeight(NULL, NULL)` (aefd0) is inlined there, with MeasureTextHeight
  (5096b0) folded to the font's line height for NULL text (-0x3ff, -g_windowHeight3).
- 6fe30 `PlayIntroTavern`: inlined there: GetInput (2e440, -sprintf -g_inputMap1), MeasureTextScaled (aef70),
  GetHudTextHeight (aefd0), RestoreWorldLights (81180, with TurnOn/TurnOffWorldLights: -Attach/-DetachAffectedNode,
  -4c97c0/4c97c4); the key test is a subtraction chain (-0x118, compares 0x125 / 0x127 here).
- 70a80 `TrimNameToFit`: MeasureTextScaled and String::Delete (f1d50: -memmove) inlined there.
- 70b90 `EnterPlayerName`, 71120 `EnterShipName`: inlined there: GetElapsedTimeMs (2c4b0: -timeGetTime),
  GetInput, MeasureTextScaled, GetHudTextHeight, string_trimEndChar (f1b70). The name's size step is
  `y + ((~y & 1) | 2)` there, `(y | 1) + 2` here (the same values).
- 71ab0 `StartNewCareer`: the original passes PlayBikMovie a second argument, 1.0f (-0x3f800000);
  platform/MovieAndGamepad.h's PlayBikMovie takes the path only (platform lane's, in flight: not edited).

**Edges.** The range is three things. 6f6d0..709b0 is the opening's tavern (IntroScene.cpp, with 71ab0, the new
career's movies around it). 70a80..71a40 is the sign-up sheet's name typing, setup, teardown and driver, plus the
ship-naming screen (71120, called from the fleet screen 3e550) that shares the typing code and TrimNameToFit: all in
NewGame.cpp, by the address order (the original's file went 6e080..71ab0). 71b40 is the sailing loop's setup
(callers 71e00, b6070): written into a new **sailing/SailingLoop.cpp** (u051's file; added to pirates.vcxproj),
claims in checks/claims/SailingLoop.tsv. `IntroTavernScene` is 0x4c bytes: +0x40 the background (NiTexturePtr), +0x44
the animation, +0x48 its time; 709b0 is its implicit destructor. Its +0x24 model is a letterbox bar drawn top and
bottom.

**Header changes outside my own** (buildcheck run on each; the failures left are not from these: CityEconomy.cpp's
`Water::m_pLitNode`):

- ui/FFont.h: class `FFont` (0x68 bytes, constructor 108120, destructor 108190, m_unk64), `UnkFontSource` /
  `g_pUnkFontSource` (327b28), `FUN_00508670(FFont*, const char*)`; the old FUN_00508190 line removed.
- ui/FxWidgetBase.h: FUN_00508120 removed (FFont's constructor; nobody called it).
- menu/PauseMenu.h: `AddPauseMenuButton` (b17f0), `RemovePauseMenuButton` (b1940), `LoadMenuFont` (b20f0),
  `FreeMenuFonts` (b2170). Another worker added PauseMenu's fields at the same time; merged.
- render/ShipModelParts.h: `FUN_004bed70(SceneModel*, int lightSet)`, `FUN_004c1210(name, index, SceneModel* effect,
  SceneModel* model)` returning the effect instance.
- render/EffectManager.h: `SceneModel::GetAnimationDurationMs` (bc160).
- terrain/LandscapeShader.h: `FUN_004ed490(LandscapeManager*, bool)`.
- sailing/SailingLoop.h: `PrepareSailing`, two globals.
- menu/NewGame.h: g_pUnkMenuFont is gone: it is u029's `g_fonts[2]` (4c9568 + 8), loaded by LoadMenuFont.

**Forwarders** (TODO(handoff)): ShipModelParts.h `FUN_004c1210` taking `void*` effect (town/TownGossip.cpp, whose
g_fxCandleTemplate / g_fxLanternTemplate are `void*` in GameGlobals.h); IntroScene.h `FUN_00470a80` -> TrimNameToFit
(game/CityEconomy.cpp; the consolidation had added a plain declaration of it there).

**For the lead (after consolidation)**: NewGame.h's block (g_fonts[3] 4c9568 and g_pPauseMenu 4cabe8 as in
ui/StatusScreen.h; g_screenId, WorldLabelManager, g_pCurrentFont, g_menuSelectSound, g_menuHighlightSound, most now in
GameGlobals.h); IntroScene.h's block (g_pCamera, g_pUnkWorldRoot, g_pUnkSceneNode3, g_bUnkSceneLightsAttached, all in
GameGlobals.h now, and g_pUnkOverlayNode 4ea008); SailingLoop.h's block (g_unkSailingState 4ca9c0,
g_bUnkSeaSoundsStarted 4b9991). Still true: battle/BattleSetup.h's `PushWorldLightsOff` leaves out the store
`g_bUnkSceneLightsAttached = 1` that its inlined copies make (6ee50, 6fe30 write it after the call); 81180 is
`RestoreWorldLights` there (names row in checks/names/u050.tsv). The font globals are `void*` across the tree; the
sign-up font is `FFont*` because 71860 makes it with `new`.

**Engine code**: none in the range.

**Bugs**: none fixed. Oddities left: UnloadIntroTavernScene takes the fx_candle effect off the tavern but not
fx_lantern, though LoadIntroTavernScene attached both (the tavern is released right after); EnterShipName stores the
name unconditionally when the game quits (an Escape-emptied name stays empty), the player's name only when not
empty; the starting-city pick (6fe30) retries forever if every major city of the nation is CF_Invisible /
CF_UnkIgnored (it only relaxes size and wealth after 100 tries); Escape in the name screens empties the name rather
than restoring it (Enter on an empty name restores it).

**Names unsure**: in checks/provisional_names.tsv (PrepareSailing and its globals, UnkFontSource, FFont.m_unk64, the
candle effect states, FUN_004bed70's light set, PlayIntroTavernShot).

**Next in this lane**: the pause menu (menu/PauseMenu, u079: b12e0..b2810, AddPauseMenuButton & co. are typed now)
or menu/OptionsMenu (u081, which also calls PrepareSailing from b6070). The sailing lane should know SailingLoop.cpp
exists with 71b40 in it.

## u079, 2026-11-13: menu/PauseMenu (and menu/OptionsMenu's first function)

**State**: all 17 functions of the range written and claimed, plus b97a0 (u082's range). 1 identical (b12e0
IsKnown3DSoundProvider, in OptionsMenu.cpp); 11 match (b1740 ctor, b17f0 AddPauseMenuButton, b1940
RemovePauseMenuButton, b1990 ShowPauseMenuButton, b20f0 LoadMenuFont, b2160 LoadMenuFonts, b2170 FreeMenuFonts, b21a0
Run, b2760 GetPauseMenuInput, b2810 HandleKey, b97a0 SetPage); 5 open, each by inlining only:

- b1350 `PauseMenuListener::OnEvent`: the original calls `NiPointer<T>::~NiPointer` out of line (444600, engine) for
  the wheel scrollbar's temporaries; our GetButton is not inlined by the gate's build.
- b19e0 `PauseMenu::Open`: `AudioManager::Pause` (98570) inlined there (AudioCommand copy 985e0 + Post a14b0).
- b1ec0 `PauseMenu::Close`: `AudioManager::Resume` (98670) and `FxWidgetManager::DetachWidget` (104160, as 104070 +
  the parent's DetachChild) inlined there.
- b2040 `~PauseMenu`: FreeMenuFonts inlined there.
- b24a0 `DrawPauseMenuBackdrop`: MeasureTextScaled (aef70) and String's operator= inlined there.

**Edges.** b12e0 is the options page's (its only caller is b4760: the 3D sound driver list): written into a new
**menu/OptionsMenu.cpp** (u081's file, added to pirates.vcxproj) with a TODO marker for the rest. b97a0
(`PauseMenu::SetPage`) sits in u082's range but is the pause menu's (inlined at the end of Open): written here. For
checks/units.tsv notes: u079's b12e0 is in menu/OptionsMenu; u082's b97a0 is in menu/PauseMenu.

**What the code showed**: class PauseMenu complete (0x104 bytes; layout in checks/layout/PauseMenu.cpp);
`PauseMenuListener` (vtable 30c4d8, the object at +0x14, given to the widget root's +0xf8): FxWidget's events go to
`FxWidgetListener::OnEvent(widget, event, a, b)`, slot 1 (`eFxWidgetEvent` in ui/FxWidgetBase.h); FxButton is 0x294
bytes with `m_enabled` at +0x290 and an inline constructor (scale 1, unk7 0); the tabs' .kfm sequences are
`eFxButtonSequence` (0 normal, 1 down, 3 clicked, 7 highlight, 9 disabled). Run is the pages' dispatcher (ePauseMenuPage
1..10, 12 back to the game); HandleKey maps F1..F12 (End / Page Down when open).

**Header changes outside my own** (buildcheck run on each; failures left are other workers' in-flight renames:
CityEconomy.cpp `FUN_004ad790`, Dance.cpp / MaroonAndPrison.cpp `FUN_00482ca0`):

- ui/FxWidgetBase.h: `FxWidgetListener`, `eFxWidgetEvent`, FxWidget `m_unkF2`, `m_disabled` (+0xf3), `m_pListener`
  (+0xf8), merged with u031's concurrent `m_id` / `m_animation`.
- ui/FxWidgets.h: `eFxButtonSequence`; FxButton constructor and `m_enabled`; FxScrollbar `StepForward` / `StepBack`
  (103780 / 1037e0, u089's names); FxWidgetManager constructor / destructor (103ca0 / 103ef0), `SetFocus` (1044d0),
  `m_root` is `FxWidget*`, `m_focus`, size 0x50; FUN_00503780 / 5037e0 / 503ca0 / 503ef0 / 5044d0 lines removed.
- render/FAnimation.h: `GetActiveSequence` (106440) replaces FUN_00506440.
- ui/LogScreen.h (someone had already given FUN_0043cde0 its six arguments), menu/OptionsMenu.h: FUN_004b5a40 takes a
  bool (AL); `IsKnown3DSoundProvider`, `g_known3DSoundProviders`.
- game/GameGlobals.h: `g_fonts` is `FFont*[3]`; g_menuSelectSound / g_menuUnkSound (4c8270 / 4c8274),
  g_unkSailingState / g_bUnkSeaSoundsStarted. pedia/PediaPages.h: its g_fonts declaration likewise `FFont*`.
- menu/NewGame.h / .cpp: KfmButton is gone: `g_pSignupContinueButton` is an FxButton, its `m_animation`.

**The lane's "after consolidation" blocks**: moved and deleted (NewGame.h, IntroScene.h, SailingLoop.h). 4ea008: the
tree now has `g_pInterfaceRoot` in GameGlobals.h (someone else's row); IntroScene.cpp uses it. CityEconomy.cpp calls
TrimNameToFit; the FUN_00470a80 forwarder is gone. IntroScene.cpp's StartNewCareer now passes PlayBikMovie its 1.0f:
open only on `and [g_gameFlags], ~4` done through a register.

**Forwarders left** (TODO(handoff)): PauseMenu.h `FUN_004b21a0` -> PauseMenu::Run (battle/ShipBattleCore.cpp,
dance/Dance.cpp, sneak/SneakAroundTown.cpp); IntroScene.h `extern g_pUnkOverlayNode` (duel/Duel.cpp; the same object as
g_pInterfaceRoot). The DrawPauseMenuBackdrop / GetPauseMenuInput FUN_ forwarders are gone (no callers left).

**Engine code**: 106520 is `NiTListBase<...>::RemoveAll` out of line (FAnimation::m_queue's; names row); 444600 is
`NiPointer<T>::~NiPointer`.

**Bugs** (NOTES.md 2026-11-13): fixed HandleKey's F3 testing / enabling the Files tab instead of the player's; fixed
(u050's candidate) PlayIntroTavern's starting-city loop that never ends when every major city of the nation is hidden
(gives up on the flags after 10000 tries). Left: Escape emptying a name (intended); EnterShipName storing an emptied
name when quitting (harmless); with the menu closed F11 / F12 open page `playerEnabled`; the constructor leaves
m_page, m_open and others uninitialised.

**Names unsure**: rows in checks/provisional_names.tsv (FXE_* / FXB_*, m_disabled, SetFocus, m_focus,
GetActiveSequence, g_pUnkWheelScrollbar, m_pausedGame, m_spUnkFC, IsKnown3DSoundProvider).

**Next in this lane**: u081 menu/OptionsMenu: b4760 (the options page, 4.6 KB), b5a40 (the files page), b5d90 /
b5f80 / b6020 (the save list), b6070 (the load / save page, 3.4 KB, calls PrepareSailing). OptionsMenu.cpp exists with
b12e0 and a TODO marker. Then u082 (menu/LoadSaveMenu; its b97a0 is done, b9780 is the folded deleting destructor).

## u081 / u082 / u080, 2026-11-13: menu/OptionsMenu and menu/LoadSaveMenu

**State.** All three units written; 19 functions claimed (20 with u079's b12e0), none left out. 2 identical (b12e0
IsKnown3DSoundProvider, b5f80 ~SaveSlotInfo), 7 match (b5a40 RunFilesPage, b5d90 ReadSaveSlot, b6020 SaveSlotInfo copy constructor, b2f10
SetOptionLabel, b31e0 IsOptionDisabled, b3420 MeasureOptionRows, b3590 InitOptionsPage), 1 inlined (b2df0
BuildModeList: the gate does not resolve its self-call), 10 open, each by inlining or a lowering only:

- b4760 `RunOptionsPage`: the original calls NiObject::IsKindOf (879c0), String's operator= / destructor (12f10,
  12fb0) and `vector destructor iterator` out of line and inlines GetInput (2e440).
- b6070 `RunLoadGamePage`, b6f60 `RunSaveGamePage`: GetInput inlined there; `slots[i] = ReadSaveSlot(i)` calls
  b6de0 there and is inlined here; the cursor colour is lowered with 0xffffcc01 here.
- b6de0 `SaveSlotInfo::operator=` (implicit): the original inlines String::Assign, ours calls string_setS.
- b7c70 `RunSailsAndFlagsPage`: the original inlines SceneModel::GetRoot (the background-load wait: NiStream calls,
  4ca4c8 / 4ca4cc / 4ca4e0) and SetZRotation (MakeZRotation, bf8c0, bf940) and calls String's operator= out of line.
- b2a70 `AddOptionSlider`, b3640 `ShowOptionRows`: AudioSystem::GetChannel and FxDragWidget::GetStepX are not
  inlined by the gate's build; NiPointer::operator= is out of line there (c24e0, named for SceneModel by u011).
- b2d00 `AddOptionCheckBox`: FxCheckBox::SetChecked (106cd0) is inlined there.
- b3270 `DrawOptionValue`: only `+0xfffffff8` (the String destructor's `add -8`).
- b40b0 `ApplyOptionRows`: the original calls `NiPointer<T>::~NiPointer` (1e4780) out of line for the widget root.

**Files.** menu/OptionsMenu.cpp: the options page, its rows (all of u080: VideoOptions was the options page's rows,
video, audio and main alike; src/menu/VideoOptions.h deleted) and the sails and flags picker (b7c70, u082's range:
it is the options page's row 18). menu/LoadSaveMenu.cpp: the Files tab (b5a40), ReadSaveSlot and SaveSlotInfo's
implicit members (b5d90, b5f80, b6020, b6de0), the load page (b6070) and the save page (b6f60). For checks/units.tsv
notes: u080 -> menu/OptionsMenu; u081's b5a40..b6de0 -> menu/LoadSaveMenu; u082's b6de0 / b6f60 -> menu/LoadSaveMenu,
b7c70 -> menu/OptionsMenu. Not ours in u082's range: b9650 is `NiTArray<String>::RemoveAll` (engine template, names
row core.tsv), b9710 FxButton::GetRTTI, b9720 an FxWidget virtual (slot after SetFocus in the Fx vtables: attaches a
child widget and registers it), b9780 the folded deleting destructor of the FxWidgetListener classes; b97a0 is u079's.

**What the code showed.** The options page has 28 rows (eOptionRow): main 16..27 (22..27 are console rows, never
shown; 19 / 20 only in a game), video 0..9, audio 10..15. Inputs are 0x200 + row; Enter is the cursor's row. The rows'
widgets live in a local `NiPointer<FxWidget>[28]` made by ShowOptionRows. The 3D driver list is Miles's enumerated
providers (g_3DProvider*, 4ca6c0.., filled by u132's 12d5e0) that opened and are IsKnown3DSoundProvider; line 0
"Default" is "Miles Fast 2D Positional Audio". **Resolutions** (for the widescreen work): BuildModeList offers only
the adapter's X8R8G8B8 modes at least 640 wide with height * 100 / width == 75, i.e. 4:3; the list is rebuilt each
time the page opens; details in NOTES.md 2026-11-13.

**Header changes outside my own** (buildcheck: every failure left is another lane's in-flight rename: HudDraw's
FFont change, CityEconomy / ShipSpawn / LandscapeConfig / Terrain FUN_ names, GameAudio's AC_ enum, WinMain's
g_pUnkFont; none from these):

- core/TextFormat.h / .cpp: SetText, AppendText, FormatV return `char*` (they return g_strBuffer; SaveGame and
  CopySavedGame take `char*`); claims TextFormat.tsv and names u109.tsv updated to the new decorations.
- game/GameGlobals.h: g_menuBulletDownModel (4d1358), the 3D provider table (g_3DProviderUsable / g_3DProviders /
  g_3DProviderNames / g_3DProviderCount, MAX_3D_PROVIDERS, inline Is3DProviderUsable / Get3DProviderName), eAutoSave
  for 3226f0 (g_bUnkShipBattleStarted: it is the last automatic save; rename it when FleetAndLandmarks.cpp is free).
- menu/PauseMenu.h: SetPauseMenuWidgetsHidden (the root's app-culled bit around message boxes).
- render/HudDraw.h: FUN_004aea30 -> ToggleWireframe; EnumerateCustom(String filter, NiTArray<String>* list).
- render/ShipModelParts.h: FUN_004bf530 / 4bf5e0 -> FindBaseTextureProperty / FindDecalTextureProperty.
- ui/FxDragAndDrop.h: FxDragWidget's RTTI, inline constructor, SetDragRange (10c4d0), StepForwardX / StepBackX
  (10c650 / 10c680) (the ui lane has since merged them into its version).
- Callers updated: dance/Dance.cpp (PauseMenu::Run), menu/PauseMenu.cpp (RunOptionsPage, RunFilesPage,
  ShowCareerScreen after the ui lane's rename).

**Forwarders left:** PauseMenu.h `FUN_004b21a0` for sneak/SneakAroundTown.cpp (in progress).

**Bugs fixed** (NOTES.md 2026-11-13): the mode table's mismatched delete (b4760); ShowOptionRows' call through NULL
for disabled rows without a widget (b3640: the audio list without 3D sound, the main list without custom sails or
flags); the load page's read past its slots for Cancel (b6070). Left alone (NOTES): ApplyOptionRows run once per row
drawn; the save page's slot 15 shown by name when empty; `h / 4 | 1` in the load page's box.

**Names unsure:** rows in checks/provisional_names.tsv (ToggleWireframe, Find*TextureProperty, eAutoSave, the
picker's thumbnail layers, SaveSlotInfo's text fields).

**Next in this lane:** the menu lane's units are done through u082. Data the code initialises that was not read:
326238 / 32623c / 326240 (s_displayMode*) are in .data and may have non-zero initial values. The main menu (who
calls RunFilesPage / RunLoadGamePage / RunOptionsPage standalone, with the pause menu closed) is not found yet.

## u016 (rest), 2026-11-13: menu/MainMenu

**State**: all 5 functions written and claimed (checks/claims/MainMenu.tsv). 1 identical (2b660 ReplayIntroMovie),
3 match (2b6f0 SetNavCursor, 2b7c0 DrawMainMenuTitle, 2c000 WaitWhileInactive), 1 open:

- 2b810 `RunMainMenu`: open, inlining only. The original inlines LoadMenuFonts / FreeMenuFonts (b2160 / b2170, with
  LoadMenuFont, FFont's inline constructor and its 71779c.. colour, FFont::Load, ~FFont) and GetInput's map lookup;
  it calls PopScreenState (ae720) out of line in the load branch. Read against the asm end to end, including the
  switch cases the decompiler did not have (the jump table at 2bfc4 and the choice table at 3253c0 read from the exe).

**What the code showed.** The menu box's choice indexes `s_mainMenuActions` (3253c0, 16 bytes in .data: {0, 7, 13,
11, 12, 14, 8, then zeros}), and the switch runs on that byte (eMainMenuAction). Seven choices are shown; choices 7..15
map to a new career, so the switch's developer cases (DuelTestMenu, RunSneakDemo, DoShipBattleCore(0), the dance
test, the land-battle test at city 26, the quick start PlayCareer(1), Pedia::Run, an empty case 10) are unreachable
unless the table is patched (the pvp project patches it). A save named on the command line (/FXSLOAD=,
g_commandLineSaveFile) skips the box: choice 1, load. `g_bAudioDuringQuit` (4cac26) is really "quit to the main
menu": the abandon-game option and retiring set it with g_bQuitting; the menu clears both, sets g_framesToSkip 10,
puts the landscape back (RestoreNavTextures in a landing party, else every terrain's canopy shown) and restarts the
audio manager (Shutdown, Init). Not renamed: its users include audio/ and town/ files in progress.
4c8280 (`g_unkSound6`, audio/AudioControl.h) is the menu music, script 0x44 (comment updated; same reason not
renamed). The box's timeout is g_msInMenu (0xffffffff in .data: none); on a timeout the intro movie replays.

### From WinMain to the main menu

After `InitEngine` returns true (platform/WinMain.cpp), in order. Everything is written unless marked **NOT
WRITTEN**:

1. `g_windowWidth2 / g_windowHeight2 = g_windowWidth3 / g_windowHeight3` (640 x 480).
2. `RegisterSaveFileAssociation(".pirates_savegame")` when `g_app.m_version.major < 1` (platform/Application).
3. `CreateShortcut("Saves" / "Config" / "KeyMap", GetUserGameDirectory() [+ "Config.ini" / "KeyMap.ini"])`.
4. Unless `g_bSkipIntro`: `PlayBikMovie("Firaxis_Logo.bik", 1.0f)`, `PlayBikMovie("Logos.bik", 1.0f)`.
5. `WaitWhileInactive()` (menu/MainMenu); if `g_bQuitting`: `ShutdownEngine()`, return 0.
6. The title screen: `LoadInterfaceTexture("titleScreen.dds", ...)` + `kHudQuad` (US / Canadian English), else
   `DrawHudImage("titleScreen_Euro.dds", ...)`.
7. `FUN_004d0cd0(false, 0.0f, 0)`: **NOT WRITTEN**. d0cd0 is the frame (names row: `RenderFrame`, u093): input clock,
   gamepads, debug text, the screen flash, terrain models, the scene and interface updates, timed effects, the
   spyglass, scene models, PurgeTextCache, shadows, glow, FInterface::Update, the swap. Its own unwritten callees:
   d0650, d08a0, d1130, d1240 (u093).
8. If `g_bRecreateConfigFile`: `BenchmarkSystem()`, `WriteConfigFile("Config.ini")`.
9. `CreateWorldScene()` (game/CityEconomy); `g_commandLineSaveFile = GetCommandLineSaveFile()`.
10. `g_app.Run()` -> `PiratesApp::Idle()` -> `RunMainMenu()`:
11. `LoadGameModels()` (sailing/GameModels); `g_difficulty = DIF_Apprentice`, `g_joystickEnabled = 0`;
    `SetNavCursor()` (FindAsset, LoadCursorFromFileA, SetCursor, SetClassLongA).
12. The title wait, up to 5 s of g_currentScaledInputLogTimeSecs or the first input: `UpdateInputLogTime(false)`,
    `GetInput("Menu")` (GetRawInput). No frame is drawn: the title from 6 / 7 stays.
13. The menu loop: pause menu page reset; the quit-to-menu reset (above) when g_bAudioDuringQuit;
    `QueuePlayOrResume2D(&g_unkSound6, 0x44, ...)`; `LoadMenuFonts()`; `g_struct1.SetText(menu text)`;
    `MeasureTextScaled` (MeasureText); `ShowMessageBox(..., "pauseMenuBG.dds", ..., g_msInMenu,
    DrawMainMenuTitle, ...)` (ui/MessageBox). **The first frame of the menu** is ShowMessageBox's first call of
    d0cd0 (its frame loop, call at 31068), after DrawMainMenuTitle (DrawHudText).

The choices (after the box: `g_bNoCopyrightNotice = true`, `FreeMenuFonts()`):

- **Play** (new career): `QueueStopSound2D(&g_unkSound6, 0x44, -1)`, `QueuePlaySound2D(0x31, ...)`,
  `StartNewCareer()` (menu/IntroScene: movies, the tavern, the sign-up sheet); if it returns true:
  `PushScreenState(0xfffffff)`, `InitializeWorld(false)` (sailing/WorldLocations), `PlayCareer(0)`
  (sailing/SailingLoop) unless quitting, `PopScreenState()`.
- **Load A Game**: stop the music; `RunLoadGamePage(true)` (menu/LoadSaveMenu) unless a command-line save is named;
  then if one is (the page sets g_commandLineSaveFile): push, `InitializeWorld(true)`, `PlayCareer(1)`, pop.
- **Options**: `RunOptionsPage(false)` (menu/OptionsMenu), music left playing.
- **Firaxis website**: `ShellExecuteA(NULL, NULL, g_app.GetWebBrowser(), "http://www.firaxis.com", NULL,
  SW_SHOWDEFAULT)`, `ShowWindow(SW_MINIMIZE)`, then `WaitMessage()` + `GetRawInput(NULL)` until active or quitting.
- **Hall of Champions**: `ShowHallOfChampions()` (ui/HallOfFame), `PlayMenuSound(3)`.
- **Credits**: stop the music, `ShowCredits()` (ui/HallOfFame; written meanwhile by its lane).
- **Quit**: stop the music; "Are you sure you want to quit?" `ShowMessageBox`; Yes (0) returns from RunMainMenu, so
  Idle returns false and Run calls Quit; No loops back (the music restarts at the loop top).

**Not written on the path to the first menu frame** (the call graph's closure from steps 1..13, game band, engine
templates and library code left out; 106 unclaimed of 716 reachable, most of them engine templates with names rows):
u093 d0cd0 RenderFrame and d0340, d0650, d08a0, d0ab0, d1130, d1240 (the frame and its helpers: the main gap); u119
10d070..10e4d0 (SceneModelShadow and the rest of the shadow code); u098 db3d0..dcbf0 (the sneak shadows' lists,
reached through the frame); u122 113e60 / 113ed0 / 113fe0 / 114f80 (landscape render modes, TraverseScene); u123
1177d0; u124 11a7e0 / 11a830 / 11a960 / 11ab30 (the landscape surface type map); u131 12be40 Sound2DParams,
12c150 VolumeChannel::Chain; u071 a0df0..a1100 (audio queue internals, in progress); u086 c27a0
SetEmittanceRecursive, c3000; u107 f0560 ShowGamepadReconnectScreen; u110 f7be0. Inline-in-header functions whose
out-of-line copies have no claim (Mutex::Lock fad90, CsvTable::Get fb1f0, FLandscapeCell::GetNode edfd0) are
written. Each choice reaches far more (PlayCareer: 1459 game functions, 156 unclaimed), i.e. the game itself.

### 2c000 WaitWhileInactive and alt-tab

It loops while `!g_app.m_bActive && !g_bQuitting`: `GetInput("Menu")` (whose GetRawInput pumps the window's
messages, so WM_ACTIVATE can end the wait), then `Sleep(20)`. It draws nothing and makes no device call. Callers:
WinMain after the logo movies, StartNewCareer after each opening movie, ReplayIntroMovie after the intro: a movie
stops when the window loses focus (PlayBikMovie tests m_bActive), and this holds the game until it is back.
A device lost while waiting is not noticed here at all: nothing in the loop touches the renderer. It is found when the
next frame reaches the engine: Gamebryo's NiDX9Renderer runs LostDeviceRestore (TestCooperativeLevel) in
BeginPaint, SwapBuffers, ClearBuffer and SetCameraData (1.2 source, CoreLibs/NiDX9Renderer/NiDX9Renderer.cpp
4592; 1.1.2 is assumed to match, not checked against the game's binary): while D3DERR_DEVICELOST it skips the frame's
drawing, on D3DERR_DEVICENOTRESET it calls Recreate. So after a fullscreen alt-tab the waits return as soon as the
window is active again, possibly before the device can be reset (DEVICELOST persists until the app is foreground),
and the first frames afterwards are dropped by the engine. The game registers no lost-device callback (no
AddLostDeviceNotificationFunc in src/), so whatever lives in D3DPOOL_DEFAULT outside the engine's own handling (the
shadow and reflection RenderTextures, the screen-flash capture) is the engine's Recreate's business. Note also that
the title wait (RunMainMenu step 12) and the menu do not call this: they run regardless of focus (the box's frames go
through the engine's lost-device handling).

**Header changes outside my own**: sailing/ShipWakeFx.h (the provisional prototypes removed; it is now only the
GameModels forwarder); audio/AudioControl.h (g_unkSound6's comment). Callers updated: platform/WinMain.cpp (Idle ->
RunMainMenu, the logo wait; includes menu/MainMenu.h instead of sailing/ShipWakeFx.h), menu/IntroScene.cpp
(StartNewCareer's two waits; same include swap). buildcheck on both headers: no failures (an earlier run hit
audio/AudioManager.h mid-edit by the audio lane; clean on the rerun). checks/units.tsv's world-lane note updated;
pirates.vcxproj: MainMenu.cpp.

**The two fixes the world lane asked for** were already done when I looked: `SetCameraNearFar` is only 12840
(game/ShipSpawn), `SetCameraClipPlanes` only ff590 (render/GameCamera). Checked every call site against the
original's calls: ff590 is called directly only from 12840, the GameCamera constructor (ff360, which our
GameCamera.cpp calls SetCameraClipPlanes from) and PlayWeddingScene at 4f881, where it is an inlined copy of 12840
(compare, then ff590 + 4ad820), so WeddingAndLostCity.cpp's SetCameraNearFar is right. game/MonthlyUpdate.cpp
already calls UpdateSailingSounds.

**Forwarders**: none added. ShipWakeFx.h's include forwarder stays for its seven includers (listed in it).

**Engine code**: none in the range. **Bugs**: none fixed; none found (the dead developer cases are the table's
doing, not a bug). **Names unsure** (checks/provisional_names.tsv): ReplayIntroMovie, the developer MMA_* actions.

**Next in this lane**: nothing left of the menu's ranges. For the modern build's milestone, the frame (u093 d0cd0 and
helpers) is what stands between WinMain and the menu.
