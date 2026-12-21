# Lane: fonts

The game's bitmap fonts and the text geometry built from them: ui/FFont (u117), and what of u093 is font code.

## u117, 2026-11-13: ui/FFont (wave 3)

**State**: 29 claims in `checks/claims/FFont.tsv` (28 of u117 with u116's 108120, plus cff30 of u093). u117: 0
identical, 23 match, 2 inlined, 3 open, 0 not written; cff30 match. (~FFontText 10a350 is out of line in FFont.cpp:
the original calls it, and the gate cannot emit an inline destructor.) Gate: `python tools/gate/tucheck.py src/ui/FFont.cpp`. Layout:
`checks/layout/FFont.cpp` (compiles).

Open (all read; none is a behaviour difference):
- `FFont::Load` (108670): the original inlines AssetStream::Read (FileStream::Read / FpkArchive::ReadEntry) and the
  AssetStream destructor's Close (IsOpen, InterlockedDecrement); ours calls Read (f4ea0) and the destructor. The
  "dds" / "tga" stores show as `+0x736464 +0x616774` against `-g_distFromLandMap -216774`: the gate reads the
  original's immediates as addresses.
- `FFont::ReadGlyphs` (109970): the original inlines the NiTMap constructor (the 0x400-byte table) and both GetAt;
  cl leaves the SDK's out of line. "fnt" shows the same way as above.
- `FFont::VisibleCharacters` (10a070): the returned String is copied with the inlined Assign in the original, with
  String's noinline copy constructor in ours.
- (`CreateFromImage` 108360 and `UpdateGeometry` 10ac30 are `inlined`: SetBaseFilterMode / AttachProperty.)

### What the classes are

- `FFont` (0x68): path (file name only), line height, texture width / height, letter spacing (+0x10: added to every
  advance; was `m_scale`, a union keeps the old name for sailing/FleetAndLandmarks), default / text / markup colours,
  the glyph map `NiTMap<unsigned short, FontGlyph*>` (256 slots), the glyph array, NiSourceTexturePtr, texturing /
  vertex colour / two alpha properties (blended, additive), the list link (`g_pFontList` 4cad20), the geometry group.
- `FontGlyph` (0x18): u, v, width, width in u, baseline, overhang.
- `FFontText` (0x44): font, flags (`eFontTextFlags`: 1 left, 2 right, 4 centred, 8 vertically centred, 0x10
  additive), colour, quad count / used / capacity, the four vertex arrays, `NiTriShapePtr m_spRoot` (+0x34),
  `NiTriShapeDynamicDataPtr m_spData` (+0x38), the line top, trailing spaces.
- The .fnt format and the image conventions: NOTES.md 2026-11-13 fonts lane.
- `g_pUnkFontSource` / `UnkFontSource::Unk1` was NiGeometryGroupManager::ms_pkManager / CreateGroup (the lead's
  correction): `FFont::CreateGeometryGroup` (108340, inline in the header) is `CreateGroup(DYNAMIC)`. Names rows in
  u117 and u050 (327b28) say so.

### The font type question

Settled with the hud lane's decision: `Font`, `FFont`, and WorldLabelManager's type are one class, `FFont`
(ui/FFont.h). WorldLabelManager is `FFont*` (game/GameGlobals.h). `g_pCurrentFont` (4c9de0) and `g_pUnkFont` (4c9ddc)
stay `void*` until ui/MapScreen.cpp / platform/WinMain.cpp are free; `MeasureText` has a template forwarder for
them.

### For the widescreen work: what the font code assumes

- A font is one fixed-size raster: the glyphs are cut from one image at its own pixel size, and a text's geometry is
  in that image's texels (one unit = one texel; lines `m_lineHeight` apart; advance = width + spacing - overhang).
  Nothing in u117 reads the window or screen size; the size on screen is entirely the caller's scale (DrawHudText's
  `g_windowWidth * size / 1024`, then `* 0.01 * 640 / g_windowWidth`: the hud lane's notes).
- Sizes exist as separate images (NewFontWithButtons_67 / 75 / 100 / 120 / 150, CreateFontFiles), but InitEngine
  always loads `_150` as the default font: no font is chosen by resolution.
- New texts are laid out from (0.5, 0.5) and centred / vertically centred offsets are truncated to whole texels:
  the code aims at texel centres at a 1:1 texel-to-pixel scale, which only holds when the caller's scale is 1.
- Filtering: the texturing property asks FILTER_TRILERP; Load gets its texture through LoadTexture with no prefs
  (render/Renderer.h: no mipmaps), CreateFromImage mipmapped.

### Outside my files

- ui/FFont.h rewritten (no longer provisional). Forwarders (TODO(handoff)): `UnkFontSource` / `g_pUnkFontSource`
  and `FUN_00508670` (menu/PauseMenu, menu/NewGame, platform/WinMain, town/TradeScreen, render/Renderer); the
  `m_unk64` / `m_scale` union names (the same files, sailing/FleetAndLandmarks); `MeasureText(T*)` (ui/MapScreen);
  `FUN_005096b0` (town/TownGossip). The int form of MeasureText for game/EventLog is gone (EventLog passes FFont*).
- game/GameGlobals.h: `g_pFontList` (4cad20), `g_assetSearchDirs` (327044), `g_assetSearchDirCount` (327050).
- core/MathUtil.h: `IntPower`, `TruncateToPlaces` (BuildFontText's inlined modf / power-of-ten truncation).
- core/IniFile.h / .cpp: `ParseColorText` (u093's d02e0, match), `<NiColor.h>` included.
- ui/Fonts.h (u093's header): see below.
- checks/names/u050.tsv: 327b28 is ms_pkManager.
- Buildcheck (ui/FFont.h, ui/Fonts.h, core/MathUtil.h): nothing of mine fails; the failures are other lanes'
  in-flight names (MusicCue, g_pFxWidgetLibrary, TOP_PIRATE_COUNT, render/ShadowProjector.h, SetCameraNearFar).

### Engine / library code in the range (names rows in checks/names/u117.tsv, not transcribed)

10afa0 NiTMapBase::SetAt, 10b150 GetAt, 10b020 / 10b0b0 the NiTMapBase / NiTMap deleting destructors, 10b060
KeyToHashIndex, 10b070 IsKeysEqual, 10b090 SetValue (all `<unsigned short, FontGlyph*>`); also named: 151880
NiTriShape(NiTriShapeData*), 1535d0 NiTriShapeDynamicData's constructor, 10b0f0 NiColorA::operator!=. 10af70 is the
deleting destructor of a class with vtable 3115f4 (frees the array at +4: an NiTArray-like instantiation), not
referenced from u117's code; not named.

### Bugs fixed under PIRATES_BUGFIX (NOTES.md, 2026-11-13, fonts lane)

- ~FFont: `delete` of the `new[]` path.
- BuildFontText: an appended text's trailing spaces measured with `m_glyphs[32]` ('A' in the game's fonts) instead
  of the space glyph.
- ParseMarkup: the `<COLOR:` digit buffer (16 bytes) unbounded.
- Left alone (NOTES): the geometry group never destroyed; no-alignment-flag texts start at position.x twice; NULL
  glyph when the font lacks both the character and '?'; the unshown "Not all rows" message; CreateFontFiles reuses one
  FFont for seven images (each leaks the previous glyphs and path).

### Names to doubt

checks/provisional_names.tsv: none added for u117 beyond what the strings give; `FTF_ADDITIVE` (from the blend only,
the setter of flag 0x10 not found), `FontGlyph::baseline` / `overhang` (from the image markers and their use).

## u093, 2026-11-13: what it is, and what is done

u093 (cff30..d1a5f) is not a font unit. Done:
- cff30 `CreateFontFiles` in ui/FFont.cpp (match).
- d02e0 `ParseColorText` in core/IniFile.cpp (match). Its comma scans have no NUL test (a value without two commas
  reads past the text): a candidate for PIRATES_BUGFIX, not fixed (the value comes from the game's own ini files).

Not written (no claims), and where each belongs:
- d0080 (creates the scene's ambient and directional lights g_pUnkSceneLight1 / 0, attaches the world nodes) and
  d0340 (reads the lighting ini: NavLights, AmbientLightColor, DirectionalLight*Color, the light's rotation; uses
  ParseColorText): render/SceneLighting (hud lane, u077, in progress when I stopped).
- d05f0 (the trilinear filtering setting, LoadConfigFile's): render/Renderer (render lane).
- d0650, d0880, d08a0, d0ab0, d0cd0, d1130, d1240: the frame render. d0cd0 is the frame (callers in every lane;
  declared `RenderFrame` in ui/Fonts.h, provisional, with a FUN_004d0cd0 forwarder, because duel/DuelIntro.cpp already
  calls it so), d1240 the world render (NiTextureAccumulator subclass, vtable 30dfa0: the lighting lane's notes on
  dae80), d0650 / d08a0 / d0ab0 its passes, d1130 a node maker. They want a new file, render/FrameRender (or
  platform/, with WinMain's loop); checks/units.tsv still maps u093 to ui/Fonts, which is wrong for them.

The next worker in this lane (or whoever takes the frame render): read d0cd0's asm for its three arguments, then
write d0650..d1240 as render/FrameRender, moving the prototypes out of ui/Fonts.h.

2026-11-13: the rest of u093 is written (render/FrameRender, render/SceneLighting, render/Renderer); ParseColorText's
comma scans are fixed under PIRATES_BUGFIX. checks/lanes/framerender.md.
