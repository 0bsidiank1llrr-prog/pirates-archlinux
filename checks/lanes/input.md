# Lane: input (handoff)

The game's input layer: the window's keyboard and mouse messages, the gamepad read through a key map per input
type, the user's key bindings (KeyMap.ini), the click regions of the current screen, and the debug keys and debug
text that ride on the input read.

## u017, input/Input, 2026-11-13 (wave 3)

State: 34 functions written and claimed: 2 identical, 19 match, 11 inlined, 2 open, 0 not written (the dispatch's 35
less the two compiler-generated destructors below, plus 314b0 taken over from u018).

Open:
- `GetRawInput` (2e1d0): only `-0x100`: the original returns `pressed + 0x100` with `add eax, 0x100`, ours with
  `lea eax, [ebx + 0x100]`, which the gate does not count as a constant. Same calls, globals, branches.
- `LoadKeyMaps` (2dd40): `-string_clear -string_setLength -memmove`: the original assigns the user path
  (`GetUserGameDirectory() + "KeyMap.ini"`) with an inlined `Assign(chars, length)` and the default path, in the same
  function, with the out-of-line `operator=` (12ec0). Ours uses `operator=` for both. Whatever inline the original
  had for the first one, core/String.h has no inline equivalent and is off limits this wave.

Inlined: the nine gamepad key maps and `GetGamepadKey` (ours keeps `FirstPressedChannel` / `TriggerChordPressed` out
of line; they hold the `channels[0..19]` loop and the trigger chord), `GetInputAxis` (`GetBoundKey`, which the
original inlines twice of three times).

### Edges

- 2c130..2e8bd is one source file of the original: its data is one block, 86bb50..86c368 (the debug-stat flags,
  the two key maps, the five click-region arrays and their count, the key / char / mouse state) plus 8ed590..8ed61c.
  So the debug text (`DrawDebugTextF` 2e4a0, `DrawDebugStats` 2e4f0, both called by u093's d0cd0) and
  `PlayMenuSound` (2e730) are written here.
- 2c0e0 and 2c110 are not this unit's and are not source: compiler-generated scalar deleting destructors. 2c0e0 is
  slot 0 of vtable 310b30 (stored by render/Renderer's fffb0; the base vtable it stores is 2fd148, and it decrements
  `LiveSceneObjects`): it goes with that class. 2c110 is the deleting destructor of the class whose destructor is
  baef0 (render/EffectManager), called directly by seven scene units.
- 314b0 (`GamepadButtonFired`, was `FUN_004314b0` in ui/MessageBox, u018) is written here: only this unit calls it.
  Its neighbour 31400 `isdigit2` is the same kind of out-of-line ctype wrapper as `IsSpaceOrNul` (2dc20); left in
  u018's header, called from here.

### Header changes outside input/Input.h

- ui/FxWidgets.h: `FUN_005025d0(FxWidgetLibrary*, UINT msg, WPARAM, LPARAM)` returning bool (msg in ECX, wParam EDX,
  lParam EAX, the library on the stack).
- pedia/PediaNavigation.h: `FUN_004c5910(Pedia*)`, `FUN_004c5960(Pedia*)` (X2 / X1 button),
  `FUN_004c59b0(Pedia*, int count)`, `FUN_004c5a60(Pedia*, int count)` (wheel; count 1 in EAX, the pedia in ESI).
- render/Renderer.h: `void FUN_004ffbc0(bool, unsigned int* count, unsigned int* bytes)`.
- quest/TreasureMaps.h: `FUN_004957c0(void*, const char* path, const char* group)`.
- ui/MessageBox.h: `FUN_004314b0` removed (now `GamepadButtonFired`, input/Input.h).
- render/ShipShaders.h: `class ScreenShot` / `PiratesScreenShot` (the object FUN_004d5860 makes; `m_bUnkC` set by
  Alt+Print Screen) and `g_pScreenShot` (4c9de4; game/CityEconomy.cpp calls it `g_pUnkShaderNameHolder` locally).
- audio/AudioSystem.h: slot 7 is `GetVoiceStats(AudioVoiceStats*)` (was `Unk7`), with `struct AudioVoiceStats`
  (0x28 bytes, fields 0xc / 0x10 / 0x1c printed as 2D / 3D / Streams).
- Rebuilt with buildcheck: every file including these headers. The six that fail (game/CityEconomy, CityQueries,
  GameState, MonthlyUpdate, SaveGame, town/TownGossip) fail on the core consolidation in flight (`struct1_setF`,
  `TextFileStream` redefinition), none on these changes.

For game/GameGlobals.h (after consolidation), declared in input/Input.h's block: `g_menuRemarkGroup` (325400),
`g_bAppSuspended` (326b3e), `g_unkHudModelVariant` (4cac00), `g_buildVersion` (4c9e00), `g_pAdvancedLighting`
(4cab30), `g_pBackgroundStream` (NiStream*, 4ca4e0), `g_pCamera` (NiCamera*, 4e9fd8), `g_menuSelectSound` /
`g_menuUnkSound` / `g_menuHighlightSound` (4c8270 / 74 / 78). For platform/MovieAndGamepad.h:
`g_gamepadRepeatIntervalMs` (3260d0, beside its file-static `s_gamepadRepeatDelayMs`). Also for GameGlobals.h:
`g_lastSystemTicksMs` / `g_bLastSystemTicksMsInitialized` (4ed618 / 4ed61c) are `GetElapsedTimeMs`'s function-local
static and its guard; drop them. `gamepadChannel` (GameTypes.h): `field_4` is the press time, `field_8` the release
time, `field_C` the next repeat time (u076's `SetGamepadChannelState` writes them, `GamepadButtonFired` reads them).
Suggested names for the key maps: `g_inputMap1` = bound key -> game key ("<type>_<bound>"), `g_inputMap2` = game key
-> bound key.

### Forwarders left (input/Input.h)

`FUN_0042c6f0` (town/TownGossip.cpp), `FUN_0042dd40` (game/CityEconomy.cpp), `GetInputWithMap1` (TownGossip,
menu/NewGame, platform/MovieAndGamepad), `UnkGetGamepadInput` (for the wave-3 callers of the old name).

### Kept as other wave-3 workers wrote them in this header

`kCursorX/Y`, `kRegion*`, `MOUSE_MODE`, `AddClickRegion` (an inline with corners, menu/NewGame's; the original's
out-of-line 2c590 takes a size and is `AddClickRegionSized`), `FlushInput`, `INPUT_KEY_VIRTUAL` / `INPUT_KEY_REGION`,
`PlayMenuSound`, `IsInputActive`, `HitTestClickRegions`. `g_unkMouseInput` (46c360) is now `g_mouseButtons`
(u076's header calls it `g_mouseModeAux`). The comment that said click regions are in 1024 x 768 units was wrong:
they are in the cursor's 640 x 480 units.

### Engine / library code

- 1459b0 `NiStream::GetTexturePalette` (non-inline in NiStream.h); 11bfc0 / 124e90 `NiTMapBase::GetAt` / `SetAt` for
  `NiTStringMap<int>`: names rows in checks/names/u017.tsv. `g_pBackgroundStream->GetTexturePalette()` is called and
  its result dropped before both `FUN_004ffbc0` calls; most likely LTCG dropped an unused argument of ffbc0. The
  worker of render/Renderer should check.
- None in the range.

### Bugs and oddities

- PIRATES_BUGFIX `LoadKeyMaps`: the language's default KeyMap file read can return NULL and the write goes through
  it; the `delete[]` after it tests it (NOTES.md, 2026-11-13).
- Left alone: `UpdateFreeCamera` moves up (z + 10) for Shift+Down as for Shift+Up (debug camera only); mouse wheel
  zoom clamps at -13, the triggers' at -18; `LoadKeyMapFile` dereferences NULL if `IniFile_SetGroup` fails for a
  group name it just read (cannot happen); `DrawDebugStats` prints the texture count / size uninitialised when there
  is no background stream, the memory line's figures are never filled (zero) in this build, and Ctrl+V passes the
  build string as a format; the click-region table has no bound check (200 entries).
- `s_bForceEscape` (8ed5b4) is never written.
- `FUN_004b0560` (render/HudDraw) is called with false whenever Num Lock is toggled on but not held: it switches Num
  Lock off (GetKeyboardState / SendInput); a name for its worker.

### The mouse on a widescreen display (the motivating bug)

Faithful as is; no PIRATES_MODERN code, because the fix is not local. All the game's mouse positions come from the
`lParam` that reaches `FilterInputMessage` (no GetCursorPos / SetCursorPos / ClipCursor in the image). It feeds
three consumers: the cursor (`kCursorX = LOWORD(lParam) * g_windowWidth3 / g_windowWidth`, 2c23f), the click point
(the same at 2c3c5, into `s_mouseDownX`, read by `HitTestClickRegions` through GetRawInput's latch), and the Fx widgets
(`FUN_005025d0` -> 5045a0 -> 504310, which maps x as (x / W - 0.5) * 1024 itself). With `g_windowWidth3` = 640 the
interface is taken to span the full width.

What the fix needs, as its own piece of work:
1. The interface drawn height-fit: today the UI camera is width-fit (SetResolution, d3ab0 per the pemf notes, gives it top/bottom
   (H/W) * 0.5, cropping the top and bottom at 16:9; the layer cameras of 503ca0 / 501040 too). Unbound's figures:
   UI engine frustum left/right -/+3w/(8h), top/bottom +/-0.375; D3D UI projection `_11 *= 4h/(3w)`; full-screen 2D
   layers scissored to the centred 4:3 area (docs/prior/unbound_notes.md:32-34, 70).
2. Then, at the top of `FilterInputMessage`, before the widget dispatch, one rewrite of lParam's x for 0x200..0x209:
   `x' = (2x - w) * 3w / (8h) + w / 2` (w, h the client size; y unchanged). That alone corrects all three consumers,
   because each derives from this lParam. The wheel (0x20a) and the X buttons (0x20b) carry screen coordinates that
   `FUN_005025d0` converts with ScreenToClient: their remap belongs after that conversion, in 5025d0.
3. The mode list (b2df0) offers 4:3 modes only; it has to let the wide ones through for any of this to show.
Doing (2) without (1) breaks the stock width-fit interface, which is why it is not in the source yet. A remapped x
outside the 4:3 area gives kCursorX below 0 or above 640, which no click region holds; `GetSailGamepadKey` still clamps
the gamepad cursor to 0..640.

### Names to doubt

`g_bAppSuspended`, `g_pAdvancedLighting`, `g_menuUnkSound`, `PiratesScreenShot::m_bUnkC`, `GetBoundKey` (in
checks/provisional_names.tsv). The gamepad maps' key choices are read from the code, not from play.

### First thing for the next worker in this lane

There is no other input unit planned; the follow-up is the widescreen piece above (render/HudDraw, render/Renderer
or wherever SetResolution and the UI cameras land, then the lParam remap here). When game/CityEconomy.cpp,
town/TownGossip.cpp, menu/NewGame.cpp and platform/MovieAndGamepad.cpp are next touched, drop the forwarders.
