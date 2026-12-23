# Lane: widescreen (feature, handoff)

The modern build's widescreen, as designed in `docs/features/widescreen.md` and decided in
`docs/features/DECISIONS.md` (2026-11-13). Everything is under `#ifdef PIRATES_MODERN` with the original in the
`#else`; the matching build and the gate see the original unchanged.

## The helper: render/Widescreen.h / .cpp

One place for the arithmetic, used at every site:

- `GetScreenAspect()` (W / H of the back buffer, exactly `STANDARD_ASPECT` at any 4:3 size), `IsStandardAspectScreen()`.
- The **interface rectangle**: the largest 4:3 rectangle centred in the back buffer, `GetInterfacePixelWidth/Height/
  Left/Top()`: min(W, 4H/3) x min(H, 3W/4). Wider than 4:3: as high as the screen, pillarboxed. Narrower (5:4): as
  wide as the screen, letterboxed (the design said "keep vanilla width-fit" for 5:4: the HUD camera is exactly
  vanilla's there; the widgets and the mouse now agree with it, where vanilla stretched the widgets and the mouse's y).
- `GetInterfaceFrustum()`: the half extents for an interface camera (HUD and widgets): 0.5 x 0.375 at 4:3,
  0.375 * W/H x 0.375 wider, 0.5 x 0.5 * H/W narrower.
- `GetHudScreenRect()`: the whole screen in HUD units, rounded outwards (fades, flashes, frame captures, bars).
- `ScreenFractionToHud()`, `HudToPixel()`: WorldToScreen / ScreenToWorld.
- The mouse: `MapMouseToHud()` (the HUD point, one truncation, unclamped), `MapMouseLParam()` (the lParam the
  widgets read, in pixels of a back buffer the interface fills, clamped). Both take back-buffer pixels: a borderless
  window's client area is scaled to the back buffer before the game sees the message, by the alt-tab lane
  (platform/WinMain.cpp ScaleMouseToBackBuffer in PiratesApp::HandleMessage, wheel included).
- `SetSceneAspectCap()` per camera-stack depth, `PillarboxFrame()` / `ClearPillarbox()`, `DrawAspectBars()`: black
  bars by `IDirect3DDevice9::Clear` with rectangles after the frame's scene, before Present (render/FrameRender.cpp
  RenderFrame). Not HUD quads: nothing accumulates in keep-HUD frames, and nothing else is drawn over them.

## The 12 groups (design's numbering): what was done, where

| # | Group | Done | Where |
|---|---|---|---|
| 1 | Hor+ frustum | yes | render/GameCamera.cpp SetCameraFov (4:3 diagonal's height kept, widened; narrower keeps the width), GetCameraFov (fov of the 4:3 frustum inside, so a read-back and set does not grow; vanilla's number within 1e-4 of 4:3) |
| 2 | The `g_bWidescreen` sites | yes, all 8 | render/SceneLighting.cpp PlaceCamera, PlaceCameraTenths, PushCamera (always, except on a 4:3 screen where the camera is left as authored); render/Reflection.cpp Reflection::Render; render/Water.cpp (reflection pass); duel/DuelIntro.cpp (thrown out of the tavern, fov 77); platform/Benchmark.cpp ShowBenchmarkStudies; render/Sky.cpp SpyGlass::PlaceCamera keeps `STANDARD_ASPECT`. The flag is not read in the modern build. |
| 3 | World camera, HUD camera | yes | platform/WinMain.cpp InitEngine (world camera refit after construction; HUD camera `GetInterfaceFrustum`), SetResolution (HUD camera; world camera, main camera and every camera on the stack refit) |
| 4 | Pedia picture camera | yes | pedia/PediaPages.cpp Pedia::SetUpPictureCamera |
| 5 | Widget camera | yes | ui/FxWidgets.cpp FxWidgetManager ctor; refit each FxWidgetManager::Render (covers the three managers and resolution changes) |
| 6 | Mouse | yes | input/Input.cpp FilterInputMessage (top: lParam remapped for the widgets; g_cursorX/Y and the click latch from `MapMouseToHud`); ui/FxWidgets.cpp FInterface::OnMouse (wheel, XBUTTONDOWN after ScreenToClient) |
| 7 | WorldToScreen / ScreenToWorld | yes | render/HudDraw.cpp |
| 8 | Text heights | yes | render/HudDraw.h MeasureTextScaled, GetHudTextHeight; render/HudDraw.cpp DrawHudText (3); ui/MessageBox.cpp MessageBoxLineHeight; menu/NewGame.cpp (sign-up hint); quest/VillainQuests.cpp ShowDefeatedTopPirateAnimation; town/TownGossip.cpp (tavern prompt); land/LandBattleDraw.cpp (goal hint, 2); ui/MapScreen.cpp (route titles 2, MeasureHudText). Heights use the interface's pixel height too, so 5:4 is right as well. |
| 9 | Full width | yes | fades and flashes: WinMain PiratesApp::OnActivate, SceneLighting ShowSnapPicture (fade and snapshot), DuelIntro (white flash), duel/Duel.cpp (grey fade-in), battle/ShipBattleCore.cpp (boarding fade), render/TimedEffects.cpp Start/UpdateScreenFlash (frame capture); bars: HudDraw CreateLetterbox / DrawLetterbox / DrawLetterboxCaption, scene/TownInterior.cpp DrawTownSceneCharacters, menu/IntroScene.cpp (LoadIntroTavernScene, DrawIntroBars), DuelIntro (caption band); captures: VillainQuests DrawDefeatedTopPirateParchment, ui/MessageBox.cpp ShowMessageBox ("SNAP*" pictures cover the screen), platform/Gamepad.cpp (the reconnect screen's still); render/AdvancedLighting.cpp AdvancedLightingQuad (darken and glow quads) |
| 10 | 4:3 paintings pillarboxed, black | yes | `PillarboxFrame()` after: WinMain title, VillainQuests (summary background), MessageBox (non-SNAP picture, except `empty.dds`), PirateCaptainEncounter, LogScreen, HallOfFame (2), PauseMenu, OptionsMenu (2), NewGame (2), LoadSaveMenu, MapScreen (chart), and also PlunderScene, TownScene (leader backdrop), IntroScene background, DuelIntro (street picture), ui/RetirementScreen.cpp (pauseMenuBG.dds), town/TownMenu.cpp DrawTownCardScene (the town card: a 3D set composed against a painted plane, see below) |
| 11 | Movies | yes | platform/MovieAndGamepad.cpp BinkMovie::ShowFrame stretch path: Clear, then StretchRect into the interface rectangle |
| 12 | Resolution list | yes | menu/OptionsMenu.cpp BuildModeList: any aspect, >= 640 x 480, X8R8G8B8, distinct sizes, sorted, desktop size (registry mode of the primary monitor) first; the size in use is added when the adapter lacks it. Config.ini keeps `WindowWidth` / `WindowHeight`; no new keys. |

Also from the design's "Default and switch": the first run (no Config.ini) takes the desktop size instead of
800 x 600 (WinMain LoadConfigFile). `/SAFEMODE` still forces 800 x 600.

**Authored set scenes** (decided: cap, black outside): every camera pushed by `PushModelCamera` (tavern, governor,
mansion, town card, dance, duels, the intro, the cutscenes) gets `SET_SCENE_ASPECT_CAP`, popped with the camera.
The 3D frustum stays Hor+ at the screen's shape; since Hor+ keeps the height, the centre cap-wide part is exactly
what a cap-aspect frustum shows, so the cap is the black bars only. **The cap is 16:9 for every set** (user,
2026-11-13, DECISIONS.md: "Just make all that 3d crap 16:9 who cares"): up to 16:9 the set fills the screen, wider
screens get a centred 16:9 picture. The shipwright's dock is drawn with the world camera (PlaceCamera), not a
model's, so it gets the cap through `SceneAspectCapScope` in Shipwright::Run. The merchant and the town card's
leader scenes have no camera of their own (2D backdrop, or the town card's camera).

**Sets that are 4:3 compositions, not free sets** (2026-11-13, the user's town card screenshot at 2560 x 1440: the
painted town backdrop ended at the 4:3 box and the bare sky and sea of the widened camera showed beside it). Rule: a
2D layer that stretches without visible distortion (a gradient, a darkening) is stretched to the visible picture; a
painting with content that the 3D is composed against makes the scene 4:3 with black bars; nothing leaves the bare
background showing beside a 4:3 layer. Applied:

| Scene | 2D layer / edge | Treatment | Where |
|---|---|---|---|
| Town card, every nation and town type | `Tm_?_townback_*.dds` / `Tm_?_settlement.dds` (ReplaceTexture on `transparent.tga`), `tm_p_townback.dds` in tm_p_menu.nif: a painted plane | 4:3, `PillarboxFrame()` | TownMenu.cpp DrawTownCardScene |
| Lost city | `lt_background.dds`: a painted sky plane ending near the 4:3 edges | cap `STANDARD_ASPECT` | WeddingAndLostCity.cpp PlayLostCityScene |
| Prison | the cell's unbuilt outside at the bottom left past 4:3 | cap `STANDARD_ASPECT` | MaroonAndPrison.cpp BeginPrisonScene |
| Leader scenes (merchant, village, mission, settlement), intro tavern, plunder, pirate captain encounter, duel intro street | HUD-quad backdrops | 4:3 (already, group 10) | |
| Treasure dig, wedding, shipwright dock, tavern, governor | none: the set fills 16:9 | 16:9 cap unchanged | looked at, build/tmp_vignette |
| Maroon, lost relative, dance, duel stages, mansion | not looked at (the maroon headless shot had no sea: not the real game state) | 16:9 cap unchanged | |

## HUD anchoring (2026-11-13, second pass)

One mechanism, render/Widescreen.h: `HudAnchorScope` (and `Anchor()` to switch a function's groups) sets
`g_hudDrawShiftX/Y`, which the four HUD primitives add: DrawHudQuad, DrawHudText (render/HudDraw.cpp), DrawHudModel
(render/SceneModel.cpp; DrawSceneModelScaled and DrawHudModelAt go through it) and AddClickRegion (input/Input.h).
So a group's drawing and its click regions move together. Hover tests that read g_cursorX themselves take the
shift off the cursor (OverworldHud IsHudIconHovered, DrawKeypad's key hover). The shift is the distance from the
640 x 480 layout's edge to the **anchor box**'s: the view (the screen, or the current set's capped picture), at most
16:9 wide (`HUD_ANCHOR_MAX_ASPECT` = `SET_SCENE_ASPECT_CAP`), centred, full height; on a screen narrower than 4:3
the top and bottom move out the same way. 0 at 4:3 and with `[Modern] HudAnchor = 0`.

| Element | Mode | Anchor |
|---|---|---|
| Keypad, its minimised tab, its click regions and key hovers (DrawKeypad) | sailing, landing party, ship battle, land battle, duel, dance | bottom right |
| Ctrl / Shift keys over the keypad (DrawLandModifierKeys) | land battle | bottom right |
| Compass frame, rose, wind arrow, knots, gold / months / crew plates, morale, fame number and banner, date (OverworldHudDraw) | sailing | bottom left |
| Quest and villain icons, "Quests:" panel, their tooltips and hovers | sailing | top left |
| Torn-paper notice | sailing | bottom (moves only on a narrow screen) |
| Off-screen city names (DrawMapCells) | sailing | the true screen border, original margins (GetHudMarkerRect) |
| Ship panels: title, flag, guns / crew / knots, upgrades (ShipBattleCore) | ship battle | top left (player), top right (enemy) |
| Load bar, "guns loaded" / "out of range" | ship battle | bottom left |
| Battle compass (DrawBattleButtons) | ship battle | bottom left |
| Mouse edge scrolling | land battle | the true screen border (independent of HudAnchor) |
| Hints and titles at the top centre, "Paused", banners, goal hint, troop placement menu, message boxes, menus, duel bars / names / crew counts, dance hearts, sneak hint | all | centred: unchanged |
| Ship labels, city labels over towns, unit labels, sneak labels | all | world-anchored (WorldToScreen): unchanged |
| Fades, letterbox bars, captions | all | full width (first pass) |
| Debug texts (frame rate, debug coordinates) | | unchanged |

Per mode: sailing, ship battle and land battle anchor to the screen (at most 16:9); duel, dance, the town scenes and
the cutscenes are authored sets capped at 16:9, so their keypad sits at the edges of the set's picture; sneak has
no edge group. The wide world map is parked (`WIDESCREEN_WIDE_MAP` 0, render/Widescreen.h): built (view reaching the
sides, scroll limits, stretched frame art) and switched off by the user's decision; the map's mouse edge scrolling
uses the real screen edges either way.

Mouse arithmetic (the shift is (anchor box width - interface width) * 640 / (2 * interface width), truncated):
- 2560 x 1440: interface 1920 x 1440 at x 320; box 2560; shift 640 * 640 / 3840 = 106. The keypad's Map key
  (layout [594, 634) x [432, 472)) is drawn and registered at [700, 740) x [432, 472): pixel 320 + 1920 * 720 / 640
  = 2480 for its centre. A click at (2480, 1356): HUD x (2480 - 320) * 640 / 1920 = 720, y 1356 * 480 / 1440 = 452:
  inside the region; the hover test 720 - 106 - 20 - 594 = 0. The first quest icon (layout x 10) is at -96, pixel
  320 - 288 = 32; a click at pixel 32 is HUD -96; IsHudIconHovered: -96 + 106 - 10 + 1 = 1, within 15.
- 3440 x 1440: interface 1920 x 1440 at x 760; box 2560 (16:9 cap); shift 106 again. The Map key's centre is drawn at
  pixel 760 + 2160 = 2920 (the box's right edge is 3000); a click at 2920 is HUD (2920 - 760) * 640 / 1920 = 720.

Looked at (build/run64_hud/shots, the user's detail settings): sailing at 1280 x 720 (corners at the real corners),
1720 x 720 (at the 16:9 box, 220 pixels in), 1280 x 1024 (5:4: corners at the real corners, an off-screen city name on
the true right border), 1024 x 768 (layout as before by eye; the main menu pixel-identical with HudAnchor 1 and 0);
land battle at 1280 x 720 (keypad and Ctrl / Shift at the bottom right); town tavern at 1280 x 720 (the set fills
16:9, nothing broken at the sides) and the governor's office at 1720 x 720 (a centred 16:9 picture with black bars).
Not looked at: the ship battle HUD (the headless test battle waits for a key and returns to the menu), duel, dance.

**Not touched:** the gamepad's cursor is still clamped to 0..640
(Input.cpp GetSailGamepadKey); widget-drawn backdrops (1024 x 768 widget screens) get no black bars of their own
(they are centred; what is beside them is whatever is drawn there).

## Verified

- Compiles: `python tools/modern/scan.py -p x64` accepts all 34 touched files (Widescreen.cpp and the 33 sites).
- Gate unchanged: `tools/gate/tucheck.py` on the 33 site files before and after, the claimed verdict lines
  compared (build/widescreen_gate/*.before / *.after).
- By hand, at 4:3 every helper returns the original's expression or a value equal to it bit for bit:
  SetCameraFov takes vanilla's path when aspect == `STANDARD_ASPECT` (and `GetScreenAspect` returns that constant at
  every 4:3 size); interface frustum 0.5 x 0.375 (vanilla's (W/W) * 0.5 and (H/W) * 0.5 are exact for 4:3 sizes);
  margins 0; `HudToPixel` = 0 + W * x / 640; the mouse's x' = (x - 0) * W / W.
- The 3D at fov 45 (tan 22.5 = 0.41421): 4:3 half extents 0.33137 x 0.24853 (36.7 x 27.9 degrees, vanilla's);
  16:9 0.44183 x 0.24853 (47.7 x 27.9); 21:9 (2560 x 1080) 0.58905 x 0.24853 (61.0 x 27.9); 32:9 82.9 x 27.9.
  GetCameraFov of the 16:9 frustum: width trimmed to 0.66275, diagonal atan(0.41421) = 22.5, so 45 again.
- The mouse, 2560 x 1080 (interface 1440 x 1080 at x 560):
  - HUD button at (100, 400): drawn at pixel 560 + 1440 * 100 / 640 = 785, 1080 * 400 / 480 = 900. A click there:
    g_cursorX = (785 - 560) * 640 / 1440 = 100, g_cursorY = 900 * 480 / 1080 = 400.
  - Widget at (800, 600) of 1024 x 768: drawn at 560 + 800 * 1440 / 1024 = 1685, 600 * 1080 / 768 = 843.75. A click
    at (1685, 844): lParam x' = 1125 * 2560 / 1440 = 2000; HitTest pickX = (2000 / 2560 - 0.5) * 1024 = 288 = 800 - 512;
    pickY = (1 - 844 / 1080 - 0.5) * 768 = -216.2 (the widget's -216 = 384 - 600).
- The mouse, 3440 x 1440 (interface 1920 x 1440 at x 760):
  - HUD (100, 400): drawn at 760 + 1920 * 100 / 640 = 1060, 1440 * 400 / 480 = 1200; click: (1060 - 760) * 640 /
    1920 = 100, 1200 * 480 / 1440 = 400. (Going through the stretched lParam first gives 537 * 640 / 3440 = 99: why
    the cursor uses `MapMouseToHud` directly.)
  - Widget (800, 600): drawn at 760 + 800 * 1920 / 1024 = 2260, 600 * 1440 / 768 = 1125; click: x' = 1500 * 3440 /
    1920 = 2687, pickX = (2687 / 3440 - 0.5) * 1024 = 287.85 (288 within a pixel); pickY = (1 - 1125 / 1440 - 0.5) *
    768 = -216.

## Not verified (the game has not run with this)

The pixels: nothing here has been looked at. In particular: that Gamebryo's interface plane maps +-0.5 of the
frustum to the 640 / 1024 units exactly as assumed (it does at 4:3 by construction); that the black Clear after
DrawScene lands on the back buffer (render target and viewport are assumed to be the back buffer's there); that
`GetHudScreenRect` quads are not clipped by the interface camera's near/far or by a model's own bounds; that
NIF scene cameras have symmetric frusta (SetCameraFov makes them symmetric, as vanilla's widescreen path would).

## First-run checklist (at 4:3 first, then 16:9 / 21:9, then a 5:4 and an odd window)

At 4:3 everything must look exactly as the original: any difference there is a bug of this lane.

1. Title screen: painting centred, black bars beside it. Wrong: stretched title, or sky blue / garbage beside it.
2. Main menu, options page: the widgets centred, round buttons round; clicking each option row hits that row;
   the resolution slider lists the desktop size first, then every size (16:9, 21:9 ...). Wrong: clicks land on the
   neighbouring row (the mouse remap), ovals instead of circles (widget frustum).
3. Change resolution in the options (to another shape and back): HUD, widgets and 3D follow without a restart.
4. Sailing: sea and sky fill the screen, the horizon at the same height as at 4:3, more sea at the sides (not a
   zoomed-in crop). Click to sail on a point beside the HUD (in the side area): the ship heads there. Compass and
   HUD inside the centred 4:3 area. The water reflection lines up with the ships (no offset or squashed reflection).
5. Sea battle: click to steer; the boarding fade covers the whole screen.
6. Town: tavern, governor, mansion, the town menu's card scene: black bars past 4:3, nothing of the set's edge
   showing. Note per scene whether the set has room for a wider cap (then raise `SET_SCENE_ASPECT_CAP` for it).
   The tavern letterbox (bottom band) spans the whole width.
7. Duel: the grey fade-in and the ramparts' white flash cover the screen; the victory caption band is full width.
8. Cutscenes / intro: letterbox bars full width and touching the screen edges; caption shadow full width.
9. Message boxes with a snapshot ("snap"): the frozen frame covers the whole screen undistorted; with a painting
   (`pauseMenuBG.dds`, `plunder.pcx` ...): centred with black bars.
10. Text: dialog frames fit their text height (not taller or shorter than the text) on a wide screen.
11. Pedia: the article picture models where they are at 4:3 relative to the page.
12. Spyglass: the lens view is not stretched.
13. Movies (Firaxis logo, intro): centred 4:3, black beside, not stretched.
14. Borderless at a render size other than the monitor's: clicks still land (the alt-tab lane's client to back-buffer scaling, then this remap).
15. Map screen: chart centred with black bars; edge scrolling with the mouse at the chart's edge.
