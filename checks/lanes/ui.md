# Lane: ui (handoff)

The game's screens and their widgets: the pause menu pages (status, map, log, fleet, career), message boxes, the
Fx* widget classes, fonts and HUD text.

## u029: ui/StatusScreen (+ ui/MapScreen), 2026-11-13

State: 8 functions written in two files. identical 1, match 2, inlined 2, open 3 (all explained below), not
written 0. One engine template not transcribed (44600).

| rva | function | file | verdict |
|---|---|---|---|
| 43a00 | ShowStatusScreen | ui/StatusScreen.cpp | open: inlining only (below) |
| 44620 | FillInMinDistanceToCoastMap | ui/MapScreen.cpp | inlined: the gate does not resolve the original's self-call (`call 0x444620`); same code (sim 0.98) |
| 446c0 | InitializeMinDistFromCoastMap | ui/MapScreen.cpp | identical |
| 44770 | IsMapPointUnderPauseMenu | ui/MapScreen.cpp | open: the original inlines three of its four GetRoughDistanceFromComponents calls; the constants it flags are LEA displacements on its side |
| 44830 | GetCityDescription | ui/MapScreen.cpp | match |
| 44a90 | MapPositionToScreen | ui/MapScreen.cpp | open: only `-40` (LEA displacement in the original, SUB here) |
| 44b70 | DrawShipRouteOverlay | ui/MapScreen.cpp | match |
| 44e10 | ShowShipRouteOnMap | ui/MapScreen.cpp | inlined: GetRoughDistanceBetweenCities (town/TownGossip) inlined in the original |

ShowStatusScreen is open because the original inlines `String(const char*)` (12cb0) with its SetLength /
Reallocate (string_resize, memmove, the `& ~31` capacity constant); the other constants (-12, -13) are the
optimiser's strength-reduced y / x offsets. Calls, globals and the rest agree.

### Edges

- The dispatch range is two things. 43a00 (+ 44600, the out-of-line `NiPointer<T>::~NiPointer`, engine, not
  transcribed) is the status page. 44620..45090 is the head of the world-map module that u030 and u031 continue
  (the coast-distance map, the city description and the map projection used by ShowMap, the ship-route view).
  Those seven went to a new file **ui/MapScreen.cpp** (u031's file; u031 and u030 were free). The u031 worker adds
  ShowMap there; MapScreen.h is "partly provisional" until then. Add to `checks/units.tsv` notes: u029's
  44620..45090 is in ui/MapScreen.
- The coast-distance map has no file of its own. It sits with the map code in the image (same object, by
  adjacency) and is used by sailing (MoveShip) and AI; if sailing gets a world-geography file, move the two
  functions there.
- u030 ("MapLabels") is really the route finder and route drawing (45410 FindMapRoute, 45550 DrawMapRoutes, the
  path cost callbacks 45370 / 453b0) plus the map bitmaps and maplabel.dta; its name may want to change.

### What the code showed about the widget interface (for every UI screen after this one)

- **FxWidget : NiNode** (ui/FxWidgetBase.h), 0x290 bytes (NiNode is 0xec in the SDK, so 420 bytes of FxWidget
  fields, not read yet: +0xf2 a bool that makes SetStepX/Y do nothing, +0xf8 what the manager lists, +0xfc the
manager).
  Ctor at 106e60 takes `this` in EAX: `FxWidget(name, modelPath, x, y, z, scale, unk7)`; name -1 means none, 0 a
  generated one; modelPath can be a .nif, .kfm (an animated model) or .dds.
- **FxScrollbar : FxWidget** (ui/FxWidgets.h), 0x2a0 bytes, ctor 103270 (`this` in EBX, 13 stack arguments: name,
  track texture, thumb / up / down models, x, y, z, length, thickness, an unread float, an int passed to FxWidget,
  vertical). Children: +0x290 / +0x294 two FxButtons, +0x298 an FxDragWidget thumb, +0x29c vertical. Inline members
  written from the inlined code in 43a00: `SetStepCount`, `GetStep`, `SetStep` (the original inlines them at every
  use; `SetStepCount` needs `__forceinline` with this compiler).
- **FxDragWidget : FxWidget** (ui/FxDragAndDrop.h), 0x2b4 bytes: step counts +0x290 / +0x294, drag offset +0x2a0 /
  +0x2a4 and range +0x2a8 / +0x2ac (floats), +0x2b0 has-range. `SetStepX` / `SetStepY` are 10c550 / 10c5d0,
  `this` in ESI; they sit at the end of u118's range (render/FShadowManager), not in u119. `GetStepX/Y` are inline.
- **FxButton : FxWidget**, no fields of its own (0x290 bytes).
- **FxWidgetManager** (ui/FxWidgets.h; name invented, provisional): `AddWidget` 103fb0 / `RemoveWidget` 104070
  (thiscall), +4 `m_root`, the NiNode the caller attaches shown widgets under. The pattern a page uses (43a00):
  `new` the widget into a NiPointer, `AddWidget`, `m_root->AttachChild(w, true)`, `UpdateProperties()`,
  `Update(0.0f)`; on leaving, `RemoveWidget`, `w->GetParent()->DetachChild(w)`, release.
- `NiAVObject::UpdateProperties` is 134130 (Firaxis wrapped it in the scene lock); `NiAVObject::Update(0, true)`
  is 133d10. The AttachChild call is game vtable slot +0x70 / DetachChild +0x74 (one slot later than the SDK,
  the added scene-object virtual); code calls them through the SDK's NiNode, which is right.
- **PauseMenu** (menu/PauseMenu.h, partial): +0 page, +4 shown page, +0x10 `FxWidgetManager* m_widgets` where a
  page adds its own widgets. A page's loop: `DrawPauseMenuBackdrop(g_pPauseMenu, false)`, `kRegionN = 0`, draw,
  `GetPauseMenuInput(g_pPauseMenu, false)`; leave on 1 (tab clicked), 27, 32. The mouse wheel is g_unkZoomLevel
  (read and reset to 0 by the page). Keys: 0x100 + VK_UP / VK_DOWN.
- Page layout constants are initialised data, never written: `g_infoColumnX[3]` (3261dc: 60, 238, 420) and
  `g_infoRowY[3]` (3261e8: 60, 90, 147); u026 and u028 read them too. Title font is `g_fonts[0]` (4c9568,
  capt_kidd_30pt.fnt).
- HUD text: `DrawHudText(font in EAX, text, x, y, size%, colour, align, wrapWidth, angle)`; align 1 left, 2 right,
  4 centred, | 0x40000000 to wrap at wrapWidth. The caller stores the size in g_unkDisplayedMessage first (the
  function resets it to 100 after drawing); one call in 43a00 passes 67 without the store.
- HUD models: SceneModel (render/EffectManager.h) is the old HudModel; `DrawSceneModelScaled` is the inlined
  corner-to-centre helper. Special item models come from `CreateSpecialItemModel(item)` (2e900, ui/MessageBox.h,
  item in EAX, returns a SceneModelPtr); item + 17 is the item's second kind.

### Header changes outside my own headers

- ui/FxWidgetBase.h: class FxWidget (dropped FUN_00506e60, its ctor). ui/FxDragAndDrop.h: class FxDragWidget.
  ui/FxWidgets.h: FxButton, FxScrollbar, FxWidgetManager (dropped FUN_00503270 / 503fb0 / 504070); another
  worker (pedia) has since added FxWidgetLibrary using FxWidgetManager. render/FShadowManager.h: dropped
  FUN_0050c550 / 0050c5d0 (now FxDragWidget members).
- menu/PauseMenu.h: class PauseMenu; DrawPauseMenuBackdrop / GetPauseMenuInput (the menu lane's names) now take
  `PauseMenu*` and `bool`; their FUN_ forwarders kept for EventLog.cpp.
- ui/FFont.h: `MeasureText(void* font, const char* text, bool)` + forwarder for EventLog.cpp.
- ui/MessageBox.h: FUN_0042e900 -> CreateSpecialItemModel; the two string-map prototypes take `void*` (the old
  `stringint_map` type is gone from GameTypes.h and broke every includer).
- ui/MapLabels.h: FUN_00445410 -> FindMapRoute(slot, x0, y0, x1, y1), FUN_00445550 -> DrawMapRoutes(count, view).
- ui/MapScreen.h: rewritten (MapView, MapOverlayFn, ShowMap's real parameter types, my functions).
- Rebuilt with buildcheck: every includer of those headers; the 7 failing files (CityEconomy, CityQueries,
  EventLog, GameState, MonthlyUpdate, SaveGame, TownGossip) fail only on the core consolidation (struct1_*,
  stringp::pssStr, stream_*), none on these headers.

### For off-limits files (in my headers' "after consolidation" blocks)

- ui/StatusScreen.h: SPECIAL_ITEM_COUNT, GOOD_TYPE_COUNT (GameTypes.h); g_fonts, g_infoColumnX, g_infoRowY,
  g_goodIcons (was u002's g_unkHudModels: the goods icons), g_menuHighlightSound, g_pPauseMenu (GameGlobals.h).
- ui/MapScreen.h: MAP_WIDTH / MAP_HEIGHT (GameTypes.h); g_distFromLandMap, g_landCountMap (as sailing/MoveShip.h
  has them), the route globals (g_mapRoute*), g_nationFlagIcons, g_mapRouteVillainIcon, WorldLabelManager,
  g_pCurrentFont (GameGlobals.h); `DrawHudModelAt(SceneModel*, ...)` for game/ShipSpawn.h, whose HudModel is
  SceneModel.
- `cityStats::populationLevel` must be unsigned char (MOVZX); GetCityDescription casts until GameTypes.h changes.
- town/Tavern.h (in progress) declares `int FUN_00444e10(caption, ship, mode)`: it is
  `void ShowShipRouteOnMap(const char* title, int shipIndex, int kind)` in ui/MapScreen.h (kind: eShipRouteKind;
  the original returns nothing meaningful). Tavern should switch to it; no forwarder added (Tavern.h declares it).
- quest/VillainQuests.h keeps `FUN_0044a670` as a forwarder "until ui/StatusScreen.cpp is updated": MapScreen.cpp
  calls ScaleToRange now, the forwarder can go.

### Bugs and oddities (none fixed)

- ShowShipRouteOnMap reads `g_cityStats[-1]` for the route length and the map centre when the ship has no start
  or destination city (-1); DrawShipRouteOverlay reads `g_ships[-1]` before its own `shipIndex != -1` test. Not
  fixed: no caller is known to pass such a ship.
- The route flag is drawn with rotation 8.38e-8 (0x33b40000), in effect 0.
- "@PROP2.\n " is formatted and then the ".\n " trimmed off again.

### Names unsure

IsMapPointUnderPauseMenu (what the x > 410 line and four points are), g_mapRouteVillainIcon, FxWidgetManager,
the `unk` fields: rows in checks/provisional_names.tsv.

### Next in this lane

u030 / u031 (the map): MapScreen.h has MapView and the overlay type ShowMap calls; FindMapRoute / DrawMapRoutes
prototypes are read from their callers only. Then u116 / u114 (FxWidget, FxScrollbar) can fill in the widget
classes declared here: their fields are padding until then.

## u030 (+ u029's map half, + 49320): ui/MapScreen, 2026-11-13

State: u030's 11 functions plus 49320 written into ui/MapScreen.cpp (u031 not started). identical 2, match 4,
inlined 2, open 4 (all explained), not written 0. With u029's seven the file has 19 claims.

| rva | function | verdict |
|---|---|---|
| 45090 | DrawCityRouteOverlay | match |
| 451f0 | ShowCityRouteOnMap | inlined (GetRoughDistanceBetweenCities, twice) |
| 45370 | MapRouteEstimate | identical |
| 453b0 | MapRouteStepCost | match |
| 45410 | FindMapRoute | match |
| 45550 | DrawMapRoutes | inlined (GetRoughDistanceFromComponents) |
| 456c0 | DrawCityPrices | open: the original loads the flags before `test ecx, 0x101` and ends the icon loop on &g_goodIcons[5] (`jle`) where ours ends on [6]; same code otherwise |
| 458d0 | DrawMapImage | open: the original inlines AssetStream::Read / Seek / Close / the destructor (ReadEntry fe190, stream_read, SetFilePointer, InterlockedDecrement); and its engine calls an out-of-line NiObject::DynamicCast (49390) where the SDK's NiDynamicCast is inline |
| 45d40 | LoadMapBitmapHeader | open: AssetStream inlining, as above |
| 46050 | ResetMapLabels | match |
| 460e0 | LoadMapLabels | open: AssetStream inlining, as above |
| 49320 | FreeMapImages | identical (in u032's range; only ShowMap calls it) |

189be0 (`mov eax,1; ret`, a folded body) is the route finder's step-test callback: MapRouteCanStep, names row only,
no claim.

### Edges: the map module is one file

- **ui/MapScreen** holds u029's 44620..45090, all of u030 (45090..461bf), 49320 and (to come) u031's ShowMap. One
  file because ShowMap reads and resets the route views' state (325540.., 472bc8, 4ca98c) and the map image's cache
  (32554c..), so the data is shared by every function; they are file statics now (`s_`), not GameGlobals entries.
  The u029 worker's `g_mapRoute*` "after consolidation" globals became `s_mapRoute*` (names rows in u029.tsv
  updated). For checks/units.tsv notes: u030 -> ui/MapScreen (ui/MapLabels.h deleted; "MapLabels" was the map
  labels loader only); u032's 49320 is in ui/MapScreen.
- The coast-distance map (44620, 446c0) stays here until sailing has a world-geography file.

### Header changes outside my own

- ui/FxWidgets.h (u114, provisional): `PathNode` and `class PathFinder` (the A* finder at 102c80..1031e0: Free,
  Init, FindPath; callbacks, layout 0x4c) replace FUN_00502c80 / 502cd0 / 502e10. Not a widget: it wants its own
  file when u114 is written. u023 (39fe0, 3a800) also uses it.
- render/Sky.h: `HeadingToDegrees(int)` (heading * 360 / 2^32), next to GetHeadingFromVector.
  battle/BattleShipMotion.cpp has the same as a file static `AngleToDegrees`; switch it when that file is free.
- ui/MapScreen.h: rewritten (route views, path callbacks, map image, labels; ShowMap's parameters named from a
  skim: zoom rounding, inPauseMenu, focusCity; a4 unread). Someone else meanwhile moved MAP_HEIGHT to
  game/GameState.h and added that include: kept.
- buildcheck: ui/MapScreen.h, ui/FxWidgets.h, render/Sky.h; the failures left are EventLog.cpp (core
  consolidation), sailing/MoveShip.cpp and FleetAndLandmarks.cpp (sailing lane in flight), none from these headers.

### For off-limits files (in ui/MapScreen.h's "after consolidation" block)

- GameGlobals.h: `g_heightMap` is read with MOVSX (453b0): `short`, not `unsigned short`; MapRouteStepCost casts
  until then. 4ea008 has two names in the tree: `g_pInterfaceRoot` (platform/MovieAndGamepad.h, used here) and
  `g_pUnkOverlayNode` (menu/IntroScene.h, scene/PirateCaptainEncounter.h); one should go.
- town/Tavern.h (in progress) still declares `int FUN_00444e10`: it is ShowShipRouteOnMap here. Untouched.

### Bugs

Fixed under PIRATES_BUGFIX (NOTES.md 2026-11-13): ShowShipRouteOnMap's `g_cityStats[-1]` reads (centres on the ship
for a missing end) and its 2048-byte copy of g_strBuffer; DrawShipRouteOverlay's `g_ships[-1]` read; DrawCityPrices'
1024-byte copy of g_strBuffer. Left alone: DrawMapImage's first copied row is the one above `top` (bottom-up
bitmap, seek to row height - top); zoom 1 would index the bitmap table at -1.

### Engine / library code

None transcribed. The map image uses NiPixelFormat::PAL8 (3178c8), NiSourceTexture::ms_kDefaultPrefs (3179a4) and
NiSourceTexture's RTTI (327520): names rows in u030.tsv.

### Next in this lane

u031, ShowMap (461c0, 12.5 KB, 3560 instructions): not started. What is known: it news the map's SceneModels
(xMark.dds, mapTownIcon.nif, mapHeartIcon01.nif, mapEdgeMaskLarge.dds, mapEdgeMask.dds, mapPanel.dds, townIcon_0..5
as smart pointers), computes the origin per zoom, LoadMapLabels, on the pause menu page four FxCheckBox filters
(mapLogFilter / mapFrtFilter / mapRmnFilter / mapEcnFilter, ctor 106e60 then vtable FxCheckBox, +0x290 checked) and
ten fixed click regions, then the frame loop: DrawMapImage, per city icons / labels / click regions (labels from
s_mapLabels, the second set at 4722ec for another kind of label), the overlay with a MapView on the stack, the
description of focusCity (GetCityDescription) and DrawCityPrices; on leaving FreeMapImages, the widgets removed and
`delete s_mapRoutes[i]` (~PathFinder calls Free). Read it end to end before writing; it is one function.

## u031: ui/MapScreen ShowMap, 2026-11-13

State: ShowMap (461c0) written whole, one function (461c0..4492b3; the jump tables after it are data). Verdict
open, sim 0.42, explained: every call of the original is there in order; what the gate lists is codegen (the
original strength-reduces the event colour into three counters, 0x500 / 0x6400 / 0x50000, and walks the cities with
pointers ending at 0x85b970; `-0xffff` is its 16-bit compare of baseCity with -1), the two PathFinder deletes it
unrolls, and the pause-map's fixed hint cases it lays out apart. Not written: nothing. MapScreen now has 20 claims.

### What the code showed

- ShowMap's a4 is a mode: 2 draws one frame (after the hit test), frees the map images and returns without the
  pause-menu cleanup; every caller passes 0 (`eShowMapMode`). The overlay's nonzero return skips the rest of the
  frame. A city clicked on the pause map (input 0x200 + 11 + city) switches to that city's close-up as a focus city
  (inPauseMenu cleared, zoom 6); Escape / Enter / Space / button 25 go back to the saved view.
- Click regions / inputs: 0..9 the page's buttons (zoom in / out, up, down, left, right, the four filters), 10 the
  close button (pause menu id 25), 11 + city. The page's buttons are the pause menu's ids 15..20 (AddPauseMenuButton)
  and report the same 0x200 + n inputs; the filters are FxCheckBoxes with m_id 21..24.
- Two passes over the cities each frame: icons, placed by s_mapLabels[1] (town size icon, marker, the filters' coin
  / cannon / heart icons lined up along the label angle), then names by s_mapLabels[0] with the nation flag after the
  name. s_mapLabels[1].font is read as "no flags after the names" in the second pass (it is never a font there).
- Model globals: g_mapCoinIcons / g_mapCannonIcons / g_mapHeartIcons (4ce418 / 4ce718 / 4cea18, four each, loaded
  by u016). townIcon_0.dds is the city marker; townIcon_1.dds is loaded and never drawn; 2..5 by population.
- FxCheckBox (ui/FxWidgets.h): ctor inline (FxWidget ctor, SetChecked(0)), +0x290 m_checked, +0x294 / +0x298 the
  sequences, set by the caller. FAnimation (render/FAnimation.h): StopAll (105920, this in EDI), m_queue
  (NiTPointerList at +0x14, RemoveAll inlined here and out of line at 106520 elsewhere), FUN_00505fc0 queues.
- IsMapPointUnderPauseMenu takes (x, y) with the y tests first: u029 had the axes swapped (NOTES 2026-11-13).

### Header changes outside my own

- render/FAnimation.h: class FAnimation (partial), FUN_00505920 -> FAnimation::StopAll. ui/FxWidgetBase.h: FxWidget
  m_id (+0xec), m_animation (+0x23c), size check (another worker has since added more fields there). ui/FxWidgets.h:
  FxCheckBox, FxCheckBoxPtr. menu/PauseMenu.h: GetButton (the menu worker's version is the one there now).
  render/EffectManager.h: DrawSceneModelScaled takes an optional rotation (the compass rose). ui/LogScreen.h:
  FUN_0043cde0 has six arguments.
- After-consolidation blocks of this lane moved and deleted: game/GameTypes.h SPECIAL_ITEM_COUNT, GOOD_TYPE_COUNT;
  game/GameState.h MAP_WIDTH; game/GameGlobals.h g_fonts, g_infoColumnX, g_infoRowY, g_goodIcons (replaces
  g_unkHudModels at 4cdc98; g_unkHudModelOffsetX / Y were its [0].m_width / m_height and are gone, GameState.cpp
  updated), g_mapRouteVillainIcon, g_nationFlagIcons, the three icon arrays; g_heightMap is `short` (the casts in
  LandscapeConfig.cpp / FleetAndLandmarks.cpp are now no-ops, left for their lanes). DrawHudModelAt, g_distFromLandMap,
  g_landCountMap, g_menuHighlightSound, g_pPauseMenu, WorldLabelManager, g_pCurrentFont were there already.
- Still two names for 4ea008: g_pInterfaceRoot (platform/MovieAndGamepad.h's block, used here) and
  g_pUnkOverlayNode (GameGlobals.h); the platform lane's block, not moved.
- buildcheck: ui/StatusScreen.h, ui/MapScreen.h, ui/LogScreen.h clean; GameGlobals.h / FxWidgets.h /
  EffectManager.h fail only in Dance.cpp, Duel.cpp, CityEconomy.cpp, Water.cpp, MaroonAndPrison.cpp, on names other
  workers are changing now (FUN_00482ca0, FUN_004ad790, FUN_004cddf0, PauseMenu::Run, WaterSparkle::Stop).

### Bugs

None fixed. The dispatch's two candidates: zoom 1 is unreachable (no caller passes it, the map keeps 2..6); the
first-row offset happens on every draw but stays inside the file (originY >= 1), and fixing it is safe only if the
bitmaps are 646 * zoom rows tall, not checked. Event rows: safe at the 480-unit interface height, an overflow
candidate if PIRATES_MODERN makes g_windowHeight2 > 600. Details in NOTES.md.

### Next in this lane

The map module is complete (u029 / u030 / u031). u116 / u114 (FxWidget, FxScrollbar, FxCheckBox's out-of-line
members 106c30..) can now fill in the widget classes; the FAnimation members (u115) want names (106040 plays,
105fc0 queues).

## u116 ui/FxWidgetBase + ui/FxCheckBox, then u114 ui/FxWidgets + core/PathFinder (part), 2026-11-13

State u116: 31 functions claimed (FxWidgetBase 26, FxCheckBox 5). identical 6, match 20, inlined 1, open 4
(explained), not written 0. State u114: 23 claimed (FxWidgets 17, PathFinder 6): match 17, inlined 2, open 4
(explained); not written: listed below.

Open, all explained: FxWidget ctor (106e60) inlines AttachTo where the original calls 107520; AttachWidget (b9720,
the inline virtual) calls AttachTo where the original has the body; IsInScrollClip calls Renderer::Get inline where
the original calls ffe50; FxCheckBox::OnEvent calls SetChecked out of line (the original inlines it; ShowMap now
also calls the FxCheckBox ctor / SetChecked out of line, inlining only); FxButton::CreateObject 0x294 vs 0x290
(NOTES); FInterface::Render / Update: the profile record's guard symbol only; FxWidgetManager::OnMouse: byte tests
of the flags (`TEST BH,0x20`) where ours tests the dword.

### The classes (layouts in checks/layout/FxWidgets.cpp)

- **FxWidget : NiNode** 0x290: +0xec m_id, +0xf0 m_passThrough (the hit test looks past it; FxText sets it), +0xf1
  m_mouseOver, +0xf2 m_pressed (left button down on it; the manager keeps the mouse on it), +0xf3 m_disabled, +0xf4
  m_state (eFxWidgetState), +0xf8 m_pListener, +0xfc m_manager, +0x100..+0x120 unknowns (ctor only), +0x124
  m_highlight (un-culled while hovered), +0x128 NiRect<float> m_clipRect (0, W, 0, H pixels), +0x138 unk float 1.0,
  +0x13c char m_kfmPath[256], +0x23c FAnimation*, +0x240 int m_sequences[20] (the .kfm sequence per state).
  Virtuals added after NiNode's 33 slots (image slots): 33 Draw(NiCamera*), 34 SetEnabled, 35..37 empty, 38 PlaceAt,
  39 / 40 SetPosition (point / x, y, z), 41 Move, 42 AttachWidget, 43 OnMouse(x, y, flags), 44 SetMouseOver, 45
  OnEvent, 46 OnKey, 47 SetFocus, 48 OnAdded, 49 OnRemoved. In our compile they sit one slot (4 bytes) earlier
  (the SDK NiNode lacks slot 19); the gate drops vtable offsets.
- **FxCheckBox : FxWidget** 0x29c (ui/FxCheckBox.h, new): +0x290 m_checked, +0x294 m_sequence[2].
- **FxScrollbar** 0x2a0 (unchanged fields), **FxButton** 0x294 (m_enabled +0x290; see NOTES), **FxDropDownBox**
  0x29c (FxDragAndDrop.h, minimal), FxListBox / FxEditBox / FxRadioButton (FxInputWidgets.h, CreateObject only;
  FxRadioButton derives from FxCheckBox by its destructor), FxText (ui/FxText.h, the town worker's).
- **FxWidgetManager** 0x50 (name still invented): +0 NiCameraPtr, +4 FxWidgetPtr m_root ("FullScreen"), +8 focus,
  +0xc hover, +0x10 / +0x14 / +0x18 left / middle / right button-down widget, +0x1c NiTStringPointerMap of the
  widgets by name, +0x20 the listeners list, +0x30 a list, +0x40 time, +0x44 / +0x48 unknown, +0x4c the
  FInterfaceAccumulator.
- **FInterface** (was FxWidgetLibrary; the image's name): +0 the manager. g_pFxWidgetLibrary -> g_pInterface.

NiNode virtuals overridden (from classes.tsv): every Fx class: 3 LoadBinary, 6 SaveBinary, 11 PostLinkObject,
18 UpdateDownwardPass (all 107a10). FxScrollbar, FxDropDownBox, FxRadioButton, FxListBox, FxEditBox also 4
LinkObject; FxListBox and FxText their own PostLinkObject. **None overrides slot 19** (all keep NiNode's 13aef0).
FxWidget-slot overrides: FxCheckBox 45; FxScrollbar 45, 46; FxDragWidget 43; FxDropDownBox 34, 45, 46; FxRadioButton
45; FxListBox 42, 43, 45, 46; FxEditBox 46, 47; FxText 43, 44 and new 50..52; FxPane 43 and new 50.

### The widget mouse path (widescreen)

FilterInputMessage -> FInterface::OnMouse (1025d0: window-client pixels, ScreenToClient for the wheel) ->
FxWidgetManager::OnMouse (1045a0) -> HitTest (104310). HitTest maps the pixel to the 1024 x 768 interface
((px / W - 0.5) * 1024, (0.5 - py / H) * 768, W x H the backbuffer) and picks along the ray from the manager's
camera: consistent with the drawing at any window size (both stretch the 4:3 frustum). Not 640 x 480. The one
resolution-dependent piece is FxWidget::IsInScrollClip (107fa0): pixels against interface units + half the
backbuffer, right only at 1024 x 768 (NOTES; not fixed, needs FxScrollableArea's clip rect). Widgets then get
OnMouse(px, py, flags) in window pixels; what a widget does with them (FxDragWidget's drag, 10ca90) is u119's.

### Edges, files

- New files: ui/FxWidgetBase.cpp, ui/FxCheckBox.{h,cpp} (106c30..106e50; FxCheckBox moved out of FxWidgets.h,
  which includes it), ui/FxWidgets.cpp, core/PathFinder.{h,cpp} (102c80..1031e0; moved out of FxWidgets.h, which
  includes it). For checks/units.tsv notes: u116 106c30..106e5f -> ui/FxCheckBox; u114 102c80..10326f ->
  core/PathFinder; 108120 (FFont's ctor) is u117's.
- Not transcribed (compiler-generated): the deleting destructors 106c30, 1071d0, 102760, 1027e0, 102b90; GetRTTI
  106e50, 108110, 102790, 102810, 102bc0. Engine / library: 104770..104950 (the name map's and the two lists'
  RemoveAll / deleting destructors, template instantiations).

### u114: what is left

- 1022c0, 102320, 1023e0: not widgets: a screenshot saver (a String member at +4, CreateDirectory, "%s%04d"-style
  names up to 9999, TakeScreenShot through renderer +0x64, 120ef0 writes it). Owner unclear; left.
- CreateObject of FxListBox (102820), FxEditBox (102970), FxRadioButton (102990), FxText (102c00), and the default
  constructors 102840 (FxListBox) / 1029b0 (FxRadioButton) with their destructors 1028e0 / 102a00 and the container
  helpers 102940, 102a50..102a90: they need those classes (u127, u122) declared in full.
- FxScrollbar: 103270 (ctor), 103560 (OnEvent, slot 45), 1036e0 (OnKey, 46), 103730, 103780 / 1037e0 (step
  forward / back), 103840, 103890, 1039e0 (track texture quad), 103bc0 / 103c00 / 103c60 (Load / Save / LinkObject).
- FxWidgetManager: 103ca0 (ctor: camera, frustum, "FullScreen" root, map, FInterfaceAccumulator), 103ef0 (dtor),
  1041a0 (Render), 1042a0 (Update: +0x44 / +0x48 objects unknown).

### Header changes outside my own

render/FAnimation.h (ctor, dtor, Load, SetTarget, Update, fields to 0x8c), render/Renderer.h (class Renderer, the
singleton at 4cad0c; g_hRenderWindow), ui/FxPane.h (FxBoundingBox, FxScrollableArea minimal), ui/FxDragAndDrop.h
(FxDragWidget RTTI / CreateObject / default ctor; FxDropDownBox), ui/FxInputWidgets.h (three minimal classes),
game/GameGlobals.h (g_interfaceClipRect, 4ca4e4), input/Input.cpp (g_pInterface->OnMouse). buildcheck: the
failures left are other lanes' renames in flight (audio Queue*, TownScene.h, NiTexture via duel, DrawHudText).

Forwarders: `typedef FInterface FxWidgetLibrary` and `static FInterface*& g_pFxWidgetLibrary` in ui/FxWidgets.h
(TODO(handoff): menu/*.cpp and pedia/*.cpp still use the old names).

### Bugs

Fixed under PIRATES_BUGFIX (NOTES 2026-11-13, u116): FxWidget ctor's ".dds" test past a shorter model path;
SaveBinary's overlapping strcpy; FxCheckBox ctor's comparison with an unset m_checked; DrawMapImage's first row and
its read past the bitmap at the map's bottom (the bitmaps are 645 * zoom rows, not 646); ShowMap's rowTaken bound.
Left (NOTES): IsInScrollClip's mixed units; a failed model load skips positioning and the parent; the GUID name
prints a pointer; FxCheckBox's listener sees events twice; FxButton's 0x290 / 0x294.

### Next in this lane

u114's remainder (FxScrollbar first: StatusScreen and the pedia use it; then the manager's ctor / Render / Update),
then u119 (FxDragWidget, FxDropDownBox) and u127 / u128 (FxInputWidgets, FxPane, FxScrollableArea: its clip rect
decides the IsInScrollClip fix).

## u018 ui/MessageBox, 2026-11-13

Written whole; its handoff and the box's interface for every caller are in checks/lanes/messagebox.md. In short: 5
match, 1 inlined (ShowMessageBox, the SceneModel constructor the original inlines), IsDigitChar (31400) in
input/Input.cpp a match; UnkShowMsgOrAskPlayer is ShowMessageBox across the tree, no forwarders. Next in this lane:
u093 ui/Fonts (not started: RenderFrame d0cd0, d1240 and ten smaller functions; read checks/lanes/hud.md first, the
hud worker has rewritten ui/FFont.h), then the widget classes (u114 / u116).

## u114 rest (ui/FxWidgets), u119 ui/FxDragAndDrop, u128 ui/FxPane, u127 (part) ui/FxInputWidgets, 2026-11-13

State (claims per file; gate run at the end):
- ui/FxWidgets.cpp, 39: identical 6, match 26, inlined 3, open 4. New: FxScrollbar whole (12), the manager's
  constructor / destructor / Render / Update, CreateObject of FxListBox / FxEditBox / FxRadioButton / FxText,
  FxButton::LoadBinary / SaveBinary (10c4a0 / 124500, folded with FxPane's).
- ui/FxDragAndDrop.cpp (new), 18: identical 4, match 14. FxDragWidget (10c4d0..10ccb0, incl. u118's 10c4d0..10c740)
  and FxDropDownBox (10cd70..10d020).
- ui/FxPane.cpp (new), 13: identical 2, match 10, open 1. FxBoundingBox, FxPane whole.
- ui/FxInputWidgets.cpp (new), 27: identical 4, match 20, inlined+ 1, open 2. FxRadioButton whole; FxListBox except
  three; FxEditBox constructor and destructor only.
- render/ShipShaders.cpp: ScreenShot::SetName / Take / Save (1022c0 / 102320 / 1023e0) and the .tga writer (120ef0,
  120fa0), 5 claims, not gated: the file does not compile at the moment (`SetCameraNearFar` at line 110, someone's
  rename in flight: game/ShipSpawn.h declares it, render/GameCamera.h has SetCameraClipPlanes).

Open, each read: ~FxWidgetManager (the original calls NiTPointerList's destructors 104910 / 104950 out of line, ours
inlines them from the SDK header); FxWidgetManager::OnMouse, FInterface::Render / Update (as u116 left them);
FxBoundingBox::AddObject (TransformPoints through its function pointer: the gate names the call one way on each
side); FxListBox::OnEvent (the switch on the key is lowered differently: `-0x21` base); FxListBox::LinkObject
(NiTArray::Add's SetSize, named struct2_resize on the original's side). FxListBox::RemoveAll is inlined+: the
original inlines FxWidget::Detach and FxScrollbar::SetStepCount there (both out of line at their other callers).

Not written (u127): FxListBox::AddItem (121e70; declared, a names row), OnMouse (122310, slot 43), AttachWidget
(122730, slot 42); FxEditBox 121340..121e00 (16: insert / append / backspace / delete / SetText / Clear /
UpdateCursor, the shifted-key tables 121960 / 1219c0, IsPrintable, SetFocus slot 47, KeyToChar, OnKey slot 46,
LoadBinary / SaveBinary / LinkObject). They lean on FxText (u122: the constructor 114090 takes the text in ECX and the
parent in EAX, SetColor 114430, 114310 a text width, 1142c0) and FFont::IsNamed / GetGlyph (u117). Nothing in the game
constructs a list box, edit box or drop-down box (only their loaders exist), so none of this runs in play.

### FxButton
FxButton is 0x290 (every allocation with its vtable but one: 102b10, 103355, 103392, d881f, dd762); the pause menu's
buttons are `PauseMenuButton : FxButton` (menu/PauseMenu.h) adding `m_enabled` at +0x290, built 0x294 by b1840, read
only through the pause menu's table. FxButton::CreateObject and CreateTradeButton now match; AddPauseMenuButton
matches as `?AddPauseMenuButton@@YAPAVPauseMenuButton@@...` (claims and names rows renamed). PauseMenu::m_buttons,
GetButton, AddPauseMenuButton and their users (menu/PauseMenu.cpp, ui/FleetStatusScreen.cpp, quest/TreasureMaps.cpp)
say PauseMenuButton. NOTES 2026-11-13 (this unit).

### IsInScrollClip
Not fixed, on purpose: FxScrollableArea has a type record and nothing else (no vtable, GetRTTI, constructor or loader),
so no object of it exists, IsInScrollClip always returns true and FxWidget::Draw's branch never runs. A player saw
nothing at any resolution. There is no clip rectangle in the game to fix the units against (NOTES).

### The classes (layouts in checks/layout/FxWidgets.cpp, all checked)
- FxButton 0x290 (+ LoadBinary / SaveBinary: a version float). FxScrollbar 0x2a0: +0x290 up, +0x294 down, +0x298
  thumb, +0x29c vertical; constructor (name, track texture, thumb, up, down, x, y, z, height, width, tileLength,
  parent, vertical); the track is FxPanes tileLength long (< 0: the texture's size).
- FxDragWidget 0x2b4: +0x290 / +0x294 step counts, +0x298 / +0x29c grab offset, +0x2a0 / +0x2a4 drag offset,
  +0x2a8 / +0x2ac range, +0x2b0 has range. Events FXE_StepX (9) / FXE_StepY (10) carry the steps passed.
- FxDropDownBox 0x29c: +0x290 button, +0x294 a one-line FxListBox showing the selection, +0x298 the list.
- FxPane 0x2c4: +0x290 rect, +0x2a0 texturing, +0x2a4 texture, +0x2a8 material, +0x2ac the quad (NiTriStrips in
  the x / z plane), +0x2b0 shown, +0x2b4 colour. Slot 50 Contains (no caller found).
- FxListBox 0x2f4: rect, text / selected colours, margins, +0x2c8 first shown, +0x2cc font, +0x2d0 selected,
  +0x2d4 scrollbar, +0x2d8 NiTArray<FxText*>, +0x2f0 loaded count. FXE_Select (11) is a chosen line.
- FxEditBox 0x2d0: +0x290 cursor, +0x294 rect, +0x2a4 / +0x2b0 text / cursor offsets, +0x2bc font, +0x2c0 FxText,
  +0x2c4 cursor widget, +0x2c8 password char, +0x2cc String.
- FxRadioButton 0x2b0: FxCheckBox + NiTPointerList of its group (+0x29c) + loaded count.
- FInterfaceAccumulator 0x54 (NiAlphaAccumulator + NiTArray at +0x38 + an int), declared in ui/FxWidgets.h with the
  constructor only (its members are u129's). The manager's +0x44 / +0x48 have provisional types (FxManagerUnk*).
- FxWidget::OnMouse is (unsigned int, unsigned int, unsigned int) (renamed claim); GetPosition / GetScreenPosition
  are inline in FxWidgetBase.h; FxCheckBox::SetChecked is inline in FxCheckBox.h (the trade lane's request).
  FX_INTERFACE_WIDTH / HEIGHT (FxWidgetBase.h) replace the file statics (names rows 3135c8 / 3135c4).

### Widescreen (the widget interface; the HUD's 640 x 480 is separate)
Today a 4:3 interface stretched to the window. For a height-fit (pillarboxed) 4:3 interface on a W x H window with
W / H > 4 / 3, these change, and only these:
- the manager's camera frustum (constructor 103ca0): left / right -0.5 / 0.5 become -0.375 * W / H / 0.375 * W / H;
  top / bottom +-0.375, near 921.6, far 1536, the camera at (0, -1024, 0), the root at (-512, -384) and the 45-degree
  GameCamera stay. Render (1041a0) needs nothing: it hands the renderer the camera's own frustum and viewport every
  frame. Update (1042a0) needs nothing (time only).
- every window-pixel to interface conversion, x only (y stays py / H * 768): HitTest's pickX
  `(px / W - 0.5) * 1024` becomes `(px / W - 0.5) * 768 * W / H`; FxDragWidget::Drag and OnMouse's and
  FxScrollbar::OnTrackClick's `px / W * 1024` become `(px / W - 0.5) * 768 * W / H + 512`.
- FxWidget's m_clipRect (0, W, 0, H pixels, from the constructor) and IsInScrollClip are never used against a
  scrollable area (none exist); nothing to change there.

### Header changes outside my own
menu/PauseMenu.h (PauseMenuButton; GetButton / m_buttons / AddPauseMenuButton types), render/ShipShaders.h (ScreenShot:
vtable order Save / Take / PrepareFrame, non-virtual destructor, m_dirCreated), ui/FxText.h (destructor declared, a
protected default constructor for CreateObject, m_unk29c -> FxPane* m_pBackground), ui/FxWidgetBase.h (OnMouse
types, FXE_StepX / StepY / Select, the interface constants, inline GetPosition), ui/FxCheckBox.h. Callers edited:
menu/PauseMenu.cpp, ui/FleetStatusScreen.cpp, quest/TreasureMaps.cpp (PauseMenuButton), menu/NewGame.cpp,
menu/OptionsMenu.cpp, menu/PauseMenu.cpp, pedia/Pedia.h, pedia/PediaIndex.cpp (FxWidgetLibrary -> FInterface: the
forwarders are gone). buildcheck on all of these: the only failures are others' in-flight changes
(render/ShadowProjector.h missing from terrain/FLandscape.h; SetCameraNearFar in render/ShipShaders.cpp).

### Bugs
Fixed under PIRATES_BUGFIX: FxBoundingBox::AddObject's else-if min / max (NOTES). Left alone (NOTES): FxPane::Contains
compares y with the depth; FxDragWidget saves m_pressed and not m_hasDragRange; the vertical scrollbar uses the up
button's size at both ends; the last vertical track tile is flipped; FxRadioButton's listener sees events twice (as
FxCheckBox's); the .tga header's colour-map depth.

### Engine / library code in the range, not transcribed
102940 (NiTArray deleting destructor), 102a50 / 102a70 / 102a90 (NiTPointerList / NiTListBase), 104770..104950 (the
name map's and the lists' RemoveAll / destructors; 104910 / 104950 named), the GetRTTIs (102790, 102810, 102930,
102a40, 102bc0, 102c70, 121e60, 124530) and the trivial deleting destructors (102760, 1027e0, 102b90, 102c50, b96e0).

### Next in this lane
u127's rest (above), then u122's FxText (114090..) which it needs; FxEditBox first if anything ever constructs one,
else the list box's AddItem / OnMouse / AttachWidget. Gate render/ShipShaders.cpp once its rename lands.

## u127 rest (ui/FxInputWidgets), 2026-11-13

u127 is finished: 19 functions written and claimed (FxEditBox 121340..121e00, FxListBox AddItem 121e70, OnMouse
122310, AttachWidget 122730); 121e60 is NiDeclareRTTI's inline GetRTTI (names row only). The file now has 46 claims:
identical 4, match 29, inlined+ 3, open 10. Of the new 19: match 9, inlined+ 2 (IsPrintable: GetGlyph is inline in
FFont.h; LinkObject: NiNode::LinkObject), open 8, all read:
- AddItem, AttachWidget, OnMouse: open: inlining only (ours inlines GetNextLinePosition / GetVisibleLineCount /
  FxWidget::AttachWidget, the original calls them; UpdateScrollbar is the original's inlined helper, ours calls it).
- Backspace, DeleteChar, InsertChar: open: the String destructor's `add eax, -8` against the original's `lea`, block
  order. ShiftDigit / ShiftPunctuation: the switch is lowered by subtraction, the original compares each case.
- Still open from before: FxListBox::OnEvent, FxListBox::LinkObject (as described above).

### Readings
- FxEditBox: SetText (text in EAX, this on the stack) keeps m_text, shows m_passwordChar per character when set, makes
  the FxText (FTF_LEFT, passThrough) at m_textOffset + (4, 0, -0.1) the first time; SetCursor puts the cursor widget's
  local translate (+0x5c, raw node axes) at the text width + m_textOffset.x + 2 + m_cursorOffset.x. OnKey: Backspace /
  End / Home / Delete / Left / Right, else KeyToChar(key, shift) typed when IsPrintable, else FxWidget::OnKey.
  KeyToChar: MapVirtualKeyA(key, MAPVK_VK_TO_CHAR), 0x92 (VK_OEM_NEC_EQUAL) as '='; letters lower case unless shift;
  US shift tables. Version 1.01 (constants EDIT_BOX_*; names rows on the float pool entries as FX_INTERFACE_WIDTH has).
- FxWidget::OnKey's second argument is `bool shift` (was `int unk`) across the tree: FxEditBox hands the dword it gets
  straight to KeyToChar, which tests its low byte. Renamed in FxWidgetBase, FxWidgets (FxScrollbar), FxDragAndDrop
  (FxDropDownBox), FxInputWidgets; claims and names rows `...UAE_NH_N@Z` (FxWidgetBase, FxWidgets, FxDragAndDrop,
  FxInputWidgets; u114 / u116 / u119 names). No caller of slot 46 in the tree yet to confirm it from the other side.
- FxListBox::OnMouse: FXM_Wheel scrolls up and FXM_XDown (0x800000) scrolls down. FInterface::OnMouse converts
  0x800000's coordinates with ScreenToClient like the wheel's, which an XBUTTONDOWN does not need: 0x800000 is most
  likely a wheel-down pseudo-message, and FXM_XDown / FXE_XButtonDown misnamed. Not renamed (no sender in the tree).

### Header changes outside my own
- ui/FxText.h: declared `AppendChar(char, NiColorA)` (1142c0: char in BL, this in ESI) and `GetTextWidth(int)`
  (114310: this in EBX; -1 for the whole text) for the FxText worker to define; names rows in u127.tsv.
- core/String.h: `IsDigitChar`, `ToLowerChar` (beside IsAlnumChar / IsPrintChar).
- ui/FxInputWidgets.h includes ui/FxText.h and ui/FxWidgets.h (inline GetTextLength / UpdateScrollbar).
- buildcheck: FxInputWidgets.h, FxText.h, FxWidgetBase.h, FxWidgets.h, FxDragAndDrop.h clean; core/String.h fails only
  in town/TownScene.cpp (LEADER_MUSIC_*, someone's rename in flight).

### Oddities left alone
- The loaders (FxEditBox and FxListBox) read a font name of the file's length into char[512] unchecked (as
  Gamebryo's own loaders trust their files); only a malformed file overruns it, and nothing loads either class.
- FxEditBox::SetCursor stores m_cursor only when there is a cursor widget: without one the cursor stays at 0 and every
  character after the first is inserted at the front.
- FxListBox::OnMouse compares window pixels with interface units unscaled (right only at 1024 x 768): for widescreen
  it needs the same conversion as FxDragWidget's.

### Next in this lane
u122's FxText rest (in progress); the two FxText members above must be defined there.
