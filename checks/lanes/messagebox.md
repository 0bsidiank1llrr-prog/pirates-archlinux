# The message box (ui/MessageBox): interface and handoff

Every town, quest and scene file shows its texts and questions through this box. Header: `ui/MessageBox.h`.

## How to use it

```cpp
g_struct1.SetText("Welcome to @CITYNAME.\n Trade\n Leave\n", ...);   // the text goes in g_strBuffer
int choice = ShowMessageBox(x, y, image, disabledOptions, timeoutMs, drawScene, onFrame, defaultOption,
                            playMusic, noEscape);
```

- **Text**: g_strBuffer, one line per '\n'. A line that starts with a space is an option; options are numbered from
  0 in order (the first option line is option 0). Text lines before the options are drawn as they are; the options
  are indented 16, 5 lower when text comes before them, each with a bullet (`g_menuBulletDownModel`, the highlighted
  one `g_menuBulletModel` on a blue bar in yellow text). g_strBuffer is restored when the box closes, so the caller can
  format its next text right after.
- **x, y**: the top left of the first line, in interface units (640 wide). An **odd y** also draws the dialog frame
  (DrawDialogFrame) around the text: callers write `g_windowHeight2 / 8 + 1` or `| 1` for a framed box. With
  GF_Unknown24 set, an even y above a fifth of the screen moves the box to the bottom of the screen. The text shrinks
  (from size 100 in steps of 10, to 30, drawn at no less than 40) until the box fits the screen.
- **image**: a full-screen picture (.dds / .pcx; a 1024 or 512 wide .dds is taken as 4:3) drawn behind the box, ""
  or NULL for none. "pauseMenuBG.dds" also draws the copyright and version lines (unless g_bNoCopyrightNotice).
- **disabledOptions**: bit n greys option n out; it cannot be highlighted or chosen.
- **timeoutMs**: the box closes by itself after so many ms (returning MBR_TIMED_OUT, -2).
  `MESSAGE_BOX_NO_TIMEOUT` (0xffffffff, callers often write -1) waits for the player; with no enabled option it shows
  the Continue button (DrawContinueButton) under the text.
- **drawScene** (`void (*)()`): called every frame before the text, to draw the scene behind the box (DrawTownScene,
  DrawPlunderScene, DrawPrisonScene, ...). g_strBuffer is saved around it, so it may format texts. NULL for none.
- **onFrame** (`void (*)(int highlighted)`): called every frame after the box is drawn, with the highlighted option
  (-1 for none). NULL for none.
- **defaultOption**: the option highlighted at the start (-1: none; the player then has to point at one).
- **playMusic**: posts the plunder music (script 0x29, QueuePlayMusicIfIdle) every frame.
- **noEscape**: Escape does nothing (otherwise it cancels).

**Returns** the option chosen (Enter, Space, numpad 5, a click on an option, or the highlighted option when the box
times out with one highlighted); `MBR_CANCELLED` (-1) for Escape or when the game is quitting (a click closes the box only
with an option highlighted, or when no option is enabled); `MBR_TIMED_OUT` (-2) when timeoutMs passed; or a click region's input as it is (0x200 .. 0x259, `MBR_REGION_FIRST`
.. `MBR_REGION_END - 1`) for regions the callbacks add (the Continue button with a region id, map buttons). A box
with no options returns -1 when clicked or Enter is pressed (nothing is highlighted).

Keys: up / down (0x100 + VK_UP / VK_DOWN) move between enabled options and wrap; a letter jumps to the next enabled
option starting with it; the mouse highlights the option under it (between x - 8 and the box's right edge - 8) with
the highlight sound.

**The picture beside the text**: `SetMessagePicture(picture, nation)` before ShowMessageBox; the next box draws it
and clears it when it closes. picture is eMessagePicture: a group (multiple of 100) plus an index: PIC_MODEL + i
(g_messagePictureModels[i]), PIC_SHIP_CLASS + type (the hull's model in the spyglass, with the nation's flag),
PIC_VILLAIN + villain, PIC_ITEM + item (+ SPECIAL_ITEM_COUNT for the better kind), PIC_BOUNTY + nation (the flag in
the spyglass), PIC_RANK + rank (the rank's icon), PIC_PORTRAIT + portrait (PIC_TOP_PIRATE, PIC_RELATIVE, PIC_MENDOZA,
PIC_MONTALBAN, PIC_SPECIALIST are named points in it). nation is used by PIC_SHIP_CLASS only (callers pass 4).

**Continue button**: `DrawContinueButton(y, noHover, x, regionId)` draws it at (x, y) (its corner) in any screen;
with regionId not -1 it adds a click region with that id (the screen's own loop reads the click).

## u018, 2026-11-13 (wave 3)

State: 7 functions written: 0 identical, 6 match (CreateSpecialItemModel 2e900, CreatePortraitModel 2f100,
SetMessagePicture 2f7d0, DrawMessagePicture 2fc70, DrawContinueButton 2fee0, IsDigitChar 31400 in
input/Input.cpp), 1 inlined (ShowMessageBox 30190: the original inlines SceneModel's (parent, path, ...) constructor
baa30 for the box quad; every other call matches). Not transcribed (engine templates): 311e0
`NiPointer<SceneModel>::operator=(const NiPointer&)` (names row), 31210 / 31360 / 313a0 NiTStringMap / NiTMap
destructors and deleting destructors (the old "stringint_map" members), 313c0 a deleting destructor (calls 168200),
313e0 NiFloatData::GetRTTI, 313f0 a one-byte setter (+4 = 12) of an engine class. 314b0 is GamepadButtonFired
(input/Input.cpp, done by the input lane).

### Header and caller changes

- ui/MessageBox.h rewritten: UnkShowMsgOrAskPlayer -> **ShowMessageBox** with typed callbacks (MessageBoxSceneFn,
  MessageBoxFrameFn), eMessageBoxResult, MESSAGE_BOX_NO_TIMEOUT; FUN_0042f7d0 -> SetMessagePicture, FUN_0042fee0 ->
  DrawContinueButton, FUN_0042f100 -> CreatePortraitModel, FUN_0042fc70 -> DrawMessagePicture; eMessagePicture gains
  PIC_NONE, PIC_MODEL, PIC_PORTRAIT; the globals. The stringint_map / isdigit2 declarations are gone. It includes
  render/SceneModel.h (was render/EffectManager.h).
- Callers renamed across the tree, exact textual fixes (no forwarders left): battle/BattleCannon, ShipBattleCore;
  dance/Dance; duel/Duel, DuelSetup; game/CityQueries, GameState, MonthlyUpdate, SaveGame; menu/IntroScene,
  LoadSaveMenu, OptionsMenu; quest/TreasureMaps; sailing/MoveShip; scene/MaroonAndPrison, TownInterior;
  sneak/SneakAroundTown, SneakDemo; town/Governor, Tavern, TownLeaders, TownMenu (TradeScreen's own worker switched
  it); ui/CareerScreen, FleetStatusScreen, MapScreen. `(void*)DrawX` callbacks lost their cast where DrawX is
  `void ()`; DrawTownScene and DrawLeaderScene return `unsigned int` (tail calls; scene / town lanes) and
  UpdateLeaderScene takes an int, so those calls are cast to MessageBoxSceneFn (town/Governor, Tavern, TownLeaders,
  TownMenu, ui/CareerScreen): make the two scene functions void and the casts go. town/TownMenu.cpp's ShowTownCard
  holds the callback as MessageBoxSceneFn.
- input/Input.cpp: isdigit2 -> static `IsDigitChar` (noinline: the original calls it), claimed there.
- game/GameGlobals.h, duel/DuelIntro.h: comments name ShowMessageBox.

### Bugs

Fixed under PIRATES_BUGFIX (NOTES.md 2026-11-13, u018): the two unbounded copies of g_strBuffer into stack buffers,
and the 64-line array. Left alone (NOTES): UpdateLeaderScene as a no-argument callback (town lane), uninitialised
paths for out-of-range items / portraits, the last option line without '\n'.

### Names unsure

checks/provisional_names.tsv: g_bMessagePictureIsModel (set, never read here), g_bNoCopyrightNotice,
PIC_MODEL / g_messagePictureModels (what the 0..99 pictures are), the portrait ranges. (g_bReleaseBuild was a
second name for g_app.m_version.major, 326b74, merged 2026-11-13.)

### Next

ui/Fonts (u093). The ui lane's widget classes (u114 / u116) are still open.
