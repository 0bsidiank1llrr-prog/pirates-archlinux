# Lane: hud

The interface's drawing helpers and the scene's camera / lighting helpers that every lane calls: render/HudDraw
(u078) and render/SceneLighting (u077).

## u078, 2026-11-13: render/HudDraw (wave 3)

**State**: 34 claims in `checks/claims/HudDraw.tsv` plus b1130 in `checks/claims/String.tsv`: 1 identical, 23 match,
6 inlined, 4 open, 0 not written (b1130: match). Engine code and one unidentified destructor not transcribed (below). Gate: `python tools/gate/tucheck.py src/render/HudDraw.cpp`.

Open (all read; none is a behaviour difference I know of):
- `CreateLetterbox` (afe30): the original inlines SceneModel::Load (Reset, the quad maker be3f0, Register); ours calls
  Load (bdca0). The arguments are the same.
- `EnumerateCustom` (b00e0): the original inlines String's `+=` and the SetLength of its assignments (Reallocate,
  length stored); ours calls `operator+=` and Clear. Same calls otherwise (GetUserGameDirectory, operator+ 12a60 and
  b1130, Mid, FindFirstFileA / FindNextFileA / FindClose, FindString, NiTArray<String> SetSize / SetAt).
- `SimplifyForSlowMachine` (afd20): the original calls NiTexturingProperty::SetGlossMap out of line (102220); cl
  inlines it into ours (SetAt + 542690).
- `ToggleWireframe` (aea30): the original inlines NiAVObject::AttachProperty (the AddHead); ours calls it.
- `DrawHudText`, `kHudQuad` are `inlined`: NextHudModelDepth (bba20, render/SceneModel.cpp, declared now in
  render/SceneModel.h) is inline there in the original. Its body is in SceneModel.cpp as `__declspec(noinline)`
  (render lane's file); moving it into the header as an inline would make these match.

### What the range is (ae700..b12d5)

Helpers of several kinds, in one file: the screen push / pop (game/GameState.h's inlines, ae700 / ae720), world /
screen conversions (ae740..aea2f), the wireframe switch, the text cache and the two text drawers, the HUD quad and the
letterbox, model material helpers (no-sorter alpha, the character model loader, the player's ship skin, the keypad
key pictures, environment-map shaders), IsRichPrize, EnumerateCustom (custom flag / sail files), AnySaveGameExists,
SetNumLock, ArgbToColor. b1130 (String operator+(String, String)) is written in core/String.cpp.

Engine / library code in the range (names rows in `checks/names/u078.tsv`, not transcribed): b0650
NiTPointerAllocator::Deallocate (its critical section 727870), b0b20 NiTPointerAllocator::CreateFreeMem, b0b90
NiTArray<String>::SetSize and b0df0 SetAt (u087's rows), b1030 / b1050 the NiTStringPointerMap<FpkArchive*>
destructors, b0f60 / b0ff0 deleting destructors of two other NiTStringMap instantiations (vtables 30c0e4, 30c11c;
value types not identified), b1200 NiTexturingProperty::SetBaseMap, b1250 NiColorA's default closure (u102's row),
b12c0 / b12d0 NiWireframeProperty::GetRTTI / Type. b0620 is the deleting destructor of a class (vtable 70c160, one
slot, zeroes +0x194) that nothing constructs: the only reference to the vtable is in b0620; not written, not named.

### The interface's coordinates and the window (for the widescreen work)

- The interface is a 640 x 480 space (`g_windowWidth3` x `g_windowHeight3`, and `g_windowWidth2` / `g_windowHeight2`
  the callers lay out with; both pairs are 640 / 480 whatever the window, set by WinMain / SetResolution). kHudQuad
  and DrawHudText put a quad or text at camera-space `(x - g_windowWidth3 / 2, -depth, -(y - g_windowHeight3 / 2))`
  under the interface root's first child (kHudQuad flag 0x200: under g_spUnkSceneNode5); depth is
  NextHudModelDepth's counter (g_hudModelCount / ±100). No window size enters the placement: the interface camera
  (InitEngine / SetResolution, platform/WinMain) decides where 640 x 480 lands, and it is width-fit, so at 16:9 only
  rows 60..420 show.
- The window size enters the text only: DrawHudText takes the size percent to `g_windowWidth * size / 1024` (the
  font's raster size) and scales the text node by `that * 0.01 * g_windowWidth3 / g_windowWidth`, so the drawn size
  in interface units is `size% * 0.01 * 640 / 1024` at any width. MeasureTextScaled returns the width the same way
  (`MeasureText * g_windowWidth3 / g_windowWidth * scaled * 0.01`), but GetHudTextHeight uses the height
  (`MeasureTextHeight * g_windowHeight3 / g_windowHeight + 2`, times the width-scaled size): at 4:3 the two agree,
  at 16:9 GetHudTextHeight is 4/3 of the drawn height. DrawWorldText's size is not window-dependent (size * 80 / 100
  * 0.01, under g_spUnkSceneNode4, in the world camera's scene).
- WorldToScreen (ae7d0) maps the world camera's normalised screen point to interface units as if the interface
  covered the whole window both ways: `(fx * 640, (1 - fy) * 480)`. ScreenToWorld (ae900) maps an interface point to
  window pixels the same way (`x * g_windowWidth / 640`, `y * g_windowHeight / 480`) for WindowPointToRay. Both agree
  with the cursor (scaled by the window size in input/Input), not with where the width-fit interface camera draws:
  at 16:9 a label placed with WorldToScreen and drawn with DrawHudText lands off vertically by
  `(y - 240) * (W/640 - H/480)` pixels.
- The letterbox: CreateLetterbox's bars are (g_windowWidth2 + 2) x (g_windowHeight2 / 8 + 1) = 642 x 61 interface
  units, drawn by DrawLetterbox at the top (centre y = 29.5) and from y = 420 down; DrawLetterboxCaption draws five
  black-to-transparent quads and the text at `y = (480 - 15 - textHeight) & ~1`. At 16:9 the width-fit camera crops
  exactly rows 0..60 and 420..480, so the bars are invisible and the caption is cut off below row 420.
- A height-fit interface (480 rows always visible, pillarboxed or widened x) needs: the interface camera's frustum
  (WinMain); WorldToScreen and ScreenToWorld's x mapping (interface x = 320 + (pixel - W/2) * 480 / H and back);
  DrawHudText's and MeasureTextScaled's scale by the height instead of the width (GetHudTextHeight already uses the
  height); and full-width quads (x = -1, width g_windowWidth2 + 2: the letterbox, the caption's shadow) would stop
  at the 4:3 edges unless widened. kHudQuad's and DrawHudText's placement need no change.

### Outside my files

- ui/FFont.h: `FFont::m_scale` (+0x10, from u046's `Font`); FFontText's +0x34 is `NiAVObjectPtr m_spRoot` (was
  m_spUnk34), `FFontText::SetColor(NiColorA)` (50a3b0, this in EDI); `CreateFontText` (508e20) and `WrapText` (509720)
  declared with their real arguments (the provisional FUN_00508e20 / FUN_00509720 / FUN_0050a3b0 lines are gone).
- **Font is FFont**: InitEngine makes WorldLabelManager a `new FFont`, and DrawWorldText's / DrawHudText's font is
  what FFont's text functions take. `class Font` is gone (a typedef forwarder remains); WorldLabelManager is `FFont*`
  in game/GameGlobals.h. g_pCurrentFont (4c9de0) stays `void*` because ui/MapScreen.cpp assigns it a void*, and
  platform/WinMain.h's g_pUnkFont (4c9ddc, DrawWorldText's font) stays `void*` because WinMain.cpp defines it so; my
  code reads both through a cast marked TODO(handoff).
- game/GameGlobals.h: PlayerColorTex (4e8fb0), PlayerSailSmlTex (4e8fbc), g_spUnkPlayerTex (4e8fc0),
  g_pUnkPlayerAssetIndex (4cabd8), g_keypadModels (4cf558), g_keypadKeyNames (3260e0).
- render/SceneModel.h: `float NextHudModelDepth();` declared (body in SceneModel.cpp).
- render/ShipModelSetup.h: bd520 is `void FUN_004bd520(SceneModel* model, int aging)` (model in ESI, aging in EDI).
- core/String.cpp: operator+(const String&, const String&) written (b1130, match).
- game/CityEconomy.cpp: calls LoadKeypadModels / UnloadKeypadModels / ReleasePlayerSkin.
- Buildcheck (render/HudDraw.h, ui/FFont.h, game/GameGlobals.h, platform/WinMain.h, render/SceneModel.h,
  render/ShipModelSetup.h): nothing of mine fails; the remaining failures are other lanes' in-flight names
  (FUN_004a2c20, FUN_004a2d50, FUN_00504c40, SetCameraNearFar in render/ShipShaders.cpp, fmod in terrain/FLandscape).

### Forwarders left (TODO(handoff) in render/HudDraw.h)

`FUN_004ae7d0` (land/LandBattleCombat, sailing/MapCells, sneak/SneakSupport), `FUN_004ae850` (sailing/
FleetAndLandmarks, sailing/MapCells), `FUN_004ae900` (battle/ShipBattleCore, land/LandBattleLoop), `FUN_004ae720`
(duel/Duel), `FUN_004afdb0` (battle/ShipBattleCore, dance/Dance), `FUN_004b0a90` and `FUN_004afae0`
(render/SceneModel), `FUN_004af680` (dance/Dance, duel/Duel, land/LandBattleScene, menu/IntroScene,
scene/MaroonAndPrison, scene/PirateCaptainEncounter, scene/TownInterior, sneak/SneakAroundTown), `FUN_004af990`
(dance/Dance, sailing/FleetAndLandmarks, sailing/SailingLoop), `FUN_004afb90` (duel/Duel), `FUN_004afd20`
(menu/IntroScene), `FUN_004b04e0` (menu/NewGame), the `Font` typedef (sailing/FleetAndLandmarks), the void* font
templates of DrawHudText / MeasureTextScaled / GetHudTextHeight (platform/MovieAndGamepad, ui/MapScreen, and
game/CityEconomy / EventLog / ShipSpawn's DrawHudTextCentred / Right / Left, which keep `void* font` because
land/LandBattleCombat takes their addresses), and the old int forms of DrawHudText and kHudQuad.

### Bugs fixed under PIRATES_BUGFIX (NOTES.md, 2026-11-13, hud lane)

- SetNumLock: the Windows 9x branch kept the toggle bit when switching off (`&= 1`); the SendInput records' time and
  dwExtraInfo were uninitialised.
- RefreshPlayerSkin: the player-colour part was given PlayerFlagTex (dead in the shipped game: nothing stores
  PlayerColorTex).
- Left alone: SetNumLock sends only the key-down when switching on; the NULL tests SimplifyForSlowMachine,
  StripEnvironmentMaps and RefreshPlayerSkin do not make (NOTES).

### Names to doubt

checks/provisional_names.tsv: CreateFontText, WrapText, FFontText::SetColor, FFont::m_scale, HQF_UNK_ROOT,
g_pUnkPlayerAssetIndex, g_spUnkPlayerTex, SimplifyForSlowMachine. `eHudQuadFlags`' corner names follow the vertex
order (0 bottom left, 1 bottom right, 2 top left, 3 top right), read from the positions.

## u077, 2026-11-13: render/SceneLighting (wave 3)

**State**: 21 claims in `checks/claims/SceneLighting.tsv`: 2 identical, 16 match, 1 inlined, 2 open, 1 not written.
Gate: `python tools/gate/tucheck.py src/render/SceneLighting.cpp`.

- Not written: **ad8f0 PaintSkyGradient** (declared in render/SceneLighting.h; `// TODO(u077)` in the .cpp). It fills a
  NiSourceTexture's pixel data (loading it through vtable +0x3c when there is none) row by row, the first half of the
  rows in one colour and the rest in the other, through the pixel format's masks and shifts (copied from pixel data
  +0xc), alpha mask 0xffffff at 24 bits per pixel else all bits, stride +0x48; then bumps the pixel data's revision
  (+0x4c). SetSkyColors calls it, so the sky dome's colours do not change until it is written. First thing to do.
- Open: GetDXVersionViaDxDiag (ace40): the original imports SysStringLen / VariantInit / VariantClear from
  OLEAUT32 by ordinal, which the gate cannot name; the code is the DirectX SDK sample's. SetTimeOfDay (add70): the
  original forms the light's world direction as `light + 0x110` before copying; ours copies the three members. Same
  stores.
- FindCameraTransform is `inlined` only through its recursion symbol.

### What the range is (ace40..ae6fd)

The DirectX version (the SDK sample's GetDXVer code), the world camera's placement (PlaceCamera; PlaceCameraTenths;
the camera stack PushCamera / PopCamera / PushModelCamera; InheritClipPlanes), the scene root's fog, the time of day
(the time-of-day model's lights into the fog, the sky dome, the two scene lights and the shaders), the sky colours,
the "SNAP" picture, FindCameraTransform. ace40 was named nowhere; ad6f0 is PoseSceneCameraAt (someone else's name,
kept). **add70 is SetTimeOfDay, not SetDuelTimeOfDay**: duel/DuelSetup's SetDuelTimeOfDay is the duel's own function
that calls add70 (the dispatch's list had them as one).

### Outside my files

- game/CityEconomy.h: UnkSceneTriple is `{float x, y, z}`: SetTimeOfDay copies "Scene" light 0's world direction
  into g_unkSceneTriple (SceneModel's default shadow light direction).
- game/GameGlobals.h: g_pUnkSceneLight0 is `NiDirectionalLight*` (the "Scene" light), g_pUnkSceneLight1
  `NiAmbientLight*`.
- input/Input.h: `g_bFreeCamera` (4cabc4), which makes PlaceCamera use g_freeCameraAngles / g_freeCameraPosition.
- render/FShadowManager.h: +1 `m_bCameraChanged`, +8 `NiCameraPtr m_spCamera` (InheritClipPlanes).
- render/Sky.h was being rewritten by the render lane while I worked (UnkSkyDome is SkyDome now); +0x20 is its
  `m_spCloudLight`, which SetTimeOfDay lights like the "Scene" light.
- Forwarders (TODO(handoff) in render/SceneLighting.h): FUN_004ad0c0, FUN_004ad3d0, FUN_004ad820, FUN_004add70,
  FUN_004ae0d0, FUN_004ae210 (town/Tavern), FUN_004ae5b0.
- Buildcheck of render/SceneLighting.h, game/GameGlobals.h, game/CityEconomy.h, input/Input.h,
  render/FShadowManager.h: nothing of mine fails (ShipShaders.cpp's SetCameraNearFar needs game/ShipSpawn.h; the
  SailingRender / AudioManager errors are other lanes' in-flight changes).

### Widescreen facts from this unit

PushCamera gives every pushed camera a 16:9 frustum when g_bWidescreen (keeping its field of view), and PlaceCamera
sets 16:9 or 4:3 by g_bWidescreen whenever the field of view changes: the world cameras follow the flag, the
interface camera (InitEngine / SetResolution) does not. Nothing here touches the 640 x 480 interface space.

### Bugs and oddities

No PIRATES_BUGFIX here. Left alone (NOTES.md, 2026-11-13, u077): the clouds' light never gets the scene dimmer
(scene light 0 gets it twice), the fog light read without a NULL test, the uninitialised fog colour without a fog
property, the shared last-placed globals of the two placement functions.

### First thing for the next worker in this lane

Write PaintSkyGradient (ad8f0). Then the forwarders of both units, as their callers' lanes finish; and when
render/SceneModel.cpp is free, make NextHudModelDepth an inline in render/SceneModel.h (DrawHudText and kHudQuad
then match).

## 2026-11-13: PaintSkyGradient and the loose ends of u077 / u078

- **PaintSkyGradient (ad8f0)**: written, `match` (u077 is now 2 identical, 17 match, 1 inlined, 2 open). Names rows
  317860 / 317870 (`NiPixelFormat::ms_aColorOffsetMask` / `Shift`, read by the inline GetShift) in u077.tsv.
  PIRATES_BUGFIX: the 4-byte store per pixel ran one byte past the last pixel at 24 bits per pixel; the fix copies
  `GetPixelStride()` bytes (NOTES 2026-11-13, hud lane). Left: no NULL test of the texture or of the pixel data.
- **NextHudModelDepth**: not moved into the header (the lead dropped the item: behaviour, not verdicts). DrawHudText
  and kHudQuad stay `inlined`.
- **Forwarders dropped** (callers updated, same argument order as each forwarder's body): render/HudDraw.h
  FUN_004ae900, FUN_004ae720, FUN_004afdb0, FUN_004af680, FUN_004af990, FUN_004afb90, FUN_004afd20, FUN_004b04e0, the
  int `kHudQuad` and the three `void*` font templates; render/SceneLighting.h FUN_004ad3d0, FUN_004ae0d0. Callers
  renamed in battle/ShipBattleCore, dance/Dance, dance/DanceSupport, duel/Duel, land/LandBattleCombat,
  land/LandBattleDraw, land/LandBattleScene, menu/IntroScene, menu/NewGame, quest/TreasureMaps, render/CameraOrbit
  (.cpp, .h comments), sneak/SneakAroundTown, sneak/SneakSupport, sneak/SneakDraw, game/CityEconomy, game/ShipSpawn
  (and a comment in game/GameTypes.h).
- **Forwarders left**, callers in lanes still working: FUN_004ae7d0 (sailing/MapCells), FUN_004ae850
  (sailing/FleetAndLandmarks, MapCells), FUN_004b0a90 / FUN_004afae0 (render/SceneModel), the `Font` typedef
  (sailing/FleetAndLandmarks), the int `DrawHudText` (town/TownGossip); FUN_004ad0c0 (sailing/SailingRender,
  scene/TownInterior, town/Shipwright), FUN_004ae5b0 (town/Governor, Tavern, TownMenu), FUN_004ad820 (render/Sky,
  sailing/FleetAndLandmarks, terrain/Terrain), FUN_004add70 (duel/DuelSetup, sailing/SailingRender,
  scene/MaroonAndPrison, terrain/Terrain, town/Shipwright, ui/CareerScreen), FUN_004ae210 (town/Tavern).
- **Fonts**: `g_pCurrentFont` (game/GameGlobals.h) and `g_pUnkFont` (platform/WinMain.h / .cpp) are `FFont*`; the
  casts in render/HudDraw.cpp are gone. ui/MapScreen.cpp's MeasureHudText / GetMapLabelFont and
  platform/MovieAndGamepad.h's `SubtitlePlayer::m_font` take / hold `FFont*`; game/CityEconomy, EventLog and
  ShipSpawn's DrawHudTextCentred / Right / Left take `FFont*` (land/LandBattleCombat's HudTextDrawer typedef with
  them). For the fonts lane: ui/FFont.h's `void*` MeasureText template has no `void*` caller left in MapScreen.cpp;
  render/SceneModelSetup.cpp's `static_cast<FFont*>(g_pUnkFont)` is now a no-op (scenemodel lane's file).
- Gate note: DrawWorldText shows `+?$S3`, the guard of its `s_upright` static, which has no names row.
