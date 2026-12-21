# Widescreen (any aspect ratio) and modern resolutions

Status: implemented 2026-11-13 (checks/lanes/widescreen.md has what was done, where, and what was looked at);
DECISIONS.md has the answers to the open questions below. Changes from this proposal, by the user's decisions:
- HUD edge anchoring is in (not later): edge groups go to the screen's edges, at most a centred 16:9 box on wider
  screens; off-screen city names use the true border. `[Modern] HudAnchor = 0` keeps the centred 4:3 HUD.
- Authored 3D sets are shown up to 16:9 (`SET_SCENE_ASPECT_CAP`, one value for all), bars beyond; no per-scene cap.
- The wider world map was built and **parked** behind `WIDESCREEN_WIDE_MAP` (off): the map page stays the centred 4:3
  chart. Its frame art (the pause menu backdrop, the torn edge) is 4:3; the parked code stretches it.

The proposal as written:

## What the original does

**The window and device** are Config.ini's `WindowWidth` x `WindowHeight`, any shape (`platform/WinMain.cpp` LoadConfigFile,
InitEngine, `render/Renderer.cpp` CreateRenderer). Only the options slider restricts it: `menu/OptionsMenu.cpp`
BuildModeList keeps X8R8G8B8 modes with `height * 100 / width == 75` (4:3 only).

**`g_bWidescreen`**: nothing stores it (NOTES 2026-11-13, u113: all references in `.text` are reads). `src/` has eight
reads. Each passes 16:9 instead of 4:3 to `SetCameraFov`; the camera it touches:

| Site | Camera | Notes |
|---|---|---|
| `render/SceneLighting.cpp` PlaceCamera, PlaceCameraTenths | the world camera, when the fov changes | the world camera |
| `render/SceneLighting.cpp` PushCamera | every pushed camera (scene NIF cameras through PushModelCamera, the pedia picture camera) | only when the flag is set |
| `render/ShipShaders.cpp` Reflection::Render | the ship-reflection camera, copied from the world camera | must match the world camera |
| `render/Water.cpp` (reflection pass) | the water-reflection camera, copied from the world camera | must match the world camera |
| `duel/DuelIntro.cpp` (thrown out of the tavern) | the world camera, fov 77 | |
| `platform/Benchmark.cpp` | the world camera | |
| `render/Sky.cpp` SpyGlass::PlaceCamera | the spyglass camera, which renders into a **square** lens texture | not the screen's shape |

**What does not look at the flag:**
- `GameCamera`'s constructor is always 4:3. `SetCameraFov` takes the fov **across the diagonal**: half-width
  `cos(atan(1/a)) * tan(fov/2)`, half-height `sin(...)`.
- The interface camera `kUiCamera` (InitEngine, SetResolution) and the pedia picture camera (`pedia/PediaPages.cpp`
  SetUpPictureCamera) show the 640 x 480 HUD space **width-fit**: half-width 0.5, half-height 0.5·H/W. At 16:9, rows 0..60
  and 420..480 are cut off. That hides the letterbox bars and cuts off the caption (hud.md).
- The widget camera (`ui/FxWidgets.cpp` FxWidgetManager ctor, 1024 x 768 space) is fixed at ±0.5 x ±0.375. It is
  **stretched** across any window. So at 16:9 the stock game crops the HUD and stretches the widgets: the two interface
  systems disagree.
- The mouse (`input/Input.cpp` FilterInputMessage) scales the client x by 640 / W, and `ui/FxWidgets.cpp` HitTest scales
  it by 1024 / backbuffer width. Both assume the interface spans the full width. `render/HudDraw.cpp` WorldToScreen and
  ScreenToWorld assume the same.
- Text: `g_windowWidth * size / 1024` (raster size) times `640 / g_windowWidth` (node scale) cancels. So
  **DrawHudText's size does not depend on the window** (only integer truncation does), which corrects hud.md. The real
  defect is the height measurements (`GetHudTextHeight`, and the same pattern in MessageBox, NewGame, VillainQuests,
  TownGossip and LandBattleDraw). They mix the width scale with `480 / H`, so at any shape other than 4:3 they are off by
  (W/H)/(4/3).
- Movies (`platform/MovieAndGamepad.cpp`): the stretch path StretchRects the Bink frame over the whole back buffer
  (distorted when wide). The non-stretch path centres it.

**What the dormant path would give if switched on**: the world camera, the reflections and the NIF scene cameras at a 16:9
frustum with the same **diagonal** fov. Compared with 4:3, the vertical extent drops by 18% (0.490 against 0.600 ·
tan(fov/2)) and the horizontal grows by 9%. That is a zoom-in crop, not Hor+. The spyglass would be drawn at 16:9 into a
square texture. Nothing else changes: the HUD is still cropped, the widgets stretched, the mouse wrong, and the mode list
still 4:3. **Conclusion: use Firaxis's sites but not their formula or their flag.**

## Recommendation

1. **3D: Hor+ at the back buffer's real aspect.** The vertical fov is the one the 4:3 game had, and width = height ·
   (W/H). This works for any ratio (16:10, 21:9, 32:9, odd windows) and is identical to vanilla at 4:3. `fov` keeps meaning
   "the 4:3 diagonal", so every authored fov keeps its framing. The spyglass stays 4:3.
2. **Interface: height-fit and centred** (pillarboxed 4:3 over the full-width 3D scene), for both the 640 x 480 HUD and the
   1024 x 768 widgets. This is the first deliverable. Later, HUD elements can be anchored to the screen edges: the
   compass, the on-screen keypad, the battle ship panels and the date. That list is from PEMF's hudcorners, not yet located
   in our `src/`. At a W:H narrower than 4:3 (5:4), keep vanilla width-fit.
3. **Mouse: one remap of the client x, before anything reads it**:
   `x' = (2x − w)·3w/(8h) + w/2`, clamped to 0..w−1 (Unbound's formula, verified there at six resolutions). All three
   consumers (the cursor, the click latch and the widget hit test) derive from that lParam, so their 1024 / 640 sites stay
   untouched. With a back buffer smaller than the client area (borderless, see alt_tab.md), first scale client →
   back-buffer pixels.
4. **Full-width layers** (fades, black flashes, letterbox and caption bars, frame captures) are widened to the visible
   interface width. **4:3 paintings** (title, menu backdrops, message-box pictures, the map) are pillarboxed with **black**
   bars. No new art.
5. **Modern resolutions**: the slider lists every distinct (width, height) of the adapter's X8R8G8B8 modes ≥ 640 x 480,
   of any aspect, refresh rates folded, sorted, with the desktop size first. The list means the render (back-buffer) size.
   In borderless mode the window is always the monitor (alt_tab.md). The ini keeps `WindowWidth` / `WindowHeight` as they
   are, so vanilla files still load.

**Ultrawide (21:9, 32:9) beyond 16:9:**
- Hor+ at 32:9 with the default 45° diagonal is a horizontal fov of about 83° (61° at 21:9). That is wide but sane.
- Authored set scenes may show unbuilt edges past 4:3. Those are the NIF-camera scenes: town, tavern, character creation,
  where PEMF reported "missing scenery at the sides". They need a per-scene aspect cap: render at most N:9 and pillarbox
  the rest. Which scenes, and N, is decided by looking at them.
- The interface is height-scaled, so at 5120 x 1440 it is as large in pixels as at 1920 x 1440. It is only *relatively*
  small. Edge anchoring of the HUD is worth more there than any interface scale option. I would not add an interface scale.
- The black pillarbox around 4:3 paintings covers 62% of a 32:9 screen. That is acceptable for menus. A blurred or
  extended fill is a later art question.

## Places to change (all under `PIRATES_MODERN`)

1. `render/GameCamera.cpp` SetCameraFov: halfHeight = 0.6·tan(fov/2), halfWidth = halfHeight·aspect. GetCameraFov
   computed from the height alone, so `SetCameraFov(c, GetCameraFov(c), a)` does not inflate. This is identical at 4/3.
2. A `GetWorldAspect()` (back buffer W/H) replaces `g_bWidescreen ? 16/9 : 4/3` in SceneLighting (PlaceCamera,
   PlaceCameraTenths, PushCamera: applied always, not only under the flag), ShipShaders Reflection::Render, Water,
   DuelIntro and Benchmark. Sky.cpp SpyGlass::PlaceCamera keeps 4/3.
3. `platform/WinMain.cpp` InitEngine (the world `GameCamera`, and kUiCamera) and SetResolution: the world camera and the
   camera stack get the new aspect. kUiCamera becomes height-fit (±0.375·W/H x ±0.375).
4. `pedia/PediaPages.cpp` SetUpPictureCamera: the same frustum as kUiCamera.
5. `ui/FxWidgets.cpp` FxWidgetManager ctor: ±0.375·W/H. It also needs a refit when the resolution changes: the three
   managers keep the camera they were built with (PEMF notes).
6. `input/Input.cpp` FilterInputMessage, top: the x remap for 0x200..0x209. `ui/FxWidgets.cpp` FInterface::OnMouse: the
   same remap after ScreenToClient, for the wheel and the X buttons.
7. `render/HudDraw.cpp` WorldToScreen and ScreenToWorld: interface x = 320 + (fx − ½)·480·W/H, and the inverse. y is
   unchanged.
8. Text heights: a `g_interfacePixelWidth` (min(W, 4H/3)) replaces `g_windowWidth` in every `… * size / 1024` and
   `g_windowWidth3 / g_windowWidth` pair. The sites are `render/HudDraw.h` (2), HudDraw.cpp (3), ui/MessageBox, menu/NewGame,
   quest/VillainQuests, town/TownGossip, land/LandBattleDraw (2) and ui/MapScreen (3).
9. Widened to full width (x = −m, w = 640 + 2m, m = (480·W/H − 640)/2):
   - fades and flashes: WinMain OnActivate's black quad, SceneLighting's fade, DuelIntro's white flash, the Duel fade,
     ShipBattleCore's boarding fade;
   - bars: HudDraw CreateLetterbox and DrawLetterboxCaption, TownInterior's letterbox, IntroScene's bars, DuelIntro's
     caption bar;
   - frame captures: SceneLighting's SNAP picture, VillainQuests' snapshot.
10. Pillarboxed 4:3 paintings get a helper that draws the two black margins: WinMain's title, VillainQuests' background,
    MessageBox's picture, PirateCaptainEncounter, LogScreen, HallOfFame (2), PauseMenu, OptionsMenu (2), NewGame (2),
    LoadSaveMenu, and MapScreen's chart.
11. `platform/MovieAndGamepad.cpp`: the stretch path StretchRects into the centred 4:3 rectangle after a black Clear.
12. `menu/OptionsMenu.cpp` BuildModeList: drop the `== 75` test, fold refresh rates, sort, and add the desktop size.

That is 12 groups, about 45 call sites. Groups 1 to 7 make the 3D and the mouse right; groups 8 to 11 are layout. Every
one of these is a change to how the game looks: none is a bug fix.

## Default and switch

The modern build is the widescreen build: the real aspect is always used. At a 4:3 resolution every formula above gives
exactly the vanilla numbers, so "vanilla" is simply choosing a 4:3 mode. I propose no toggle. The default resolution on
first run (no Config.ini) is the desktop size instead of 800 x 600.

## Open questions

1. A per-scene aspect cap for authored set scenes (NIF cameras) where Hor+ shows unbuilt edges: agreed in principle?
   Cap value and scene list after a visual pass.
2. Pillarbox colour around 4:3 paintings: black (proposed) or something else?
3. HUD edge anchoring: a second deliverable, or part of the first?
