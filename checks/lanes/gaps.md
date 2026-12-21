# Gap sweep (the game band's unaccounted functions), 2026-11-13

**At the start: 206 functions, 22,125 bytes unaccounted** (`python tools/plan/gaps.py`, then: 2,440 claimed, 104
matched to libraries, 229 identified by names rows, of 2,979 starts below rva 134a90). Plus 2 starts Ghidra had run
into their predecessor (a11d0, f1740), found by the tool's missing-start pass.

**Now (after gateall): 26 unaccounted, 9,216 bytes, all of them the terrain follow-on worker's** (below). Of 2,981
starts: 2,476 claimed, 104 library-matched, 375 named as engine / library / compiler code (not functions:
checks/not_functions.tsv and the unaligned pieces, dropped before counting), 0 missing starts. No claim is
"no function at rva" any more.

`progress.py` after `gateall.py`: 2,478 claims; identical 276, match 1,310, inlined 164, inlined+ 79, known
different 5, open 573, not run 16, unclaimed 55; done 1,670 functions (57.69%), 400,766 bytes (33.49%).

## Tools and tables

- `tools/plan/gaps.py` (rerun any time): classes every start of the game band as claimed / libmatch / named-lib /
  gap and writes `build/plan/gaps.tsv` (rva, size, unit, class, name on record, evidence, who refers to it: calls,
  vtable slots `vtVVV[slot]`, code pointers in data `ptr@`). `--all` writes every function. It also lists
  "missing start" rows: vtable slots and code pointers that follow a `ret` and are no function start (a function
  Ghidra ran its neighbour into); each goes into `checks/extra_functions.tsv`.
- A names row counts as engine / library / compiler code when its name is decorated as one (`??_G`, `??_E`, a
  template, an `Ni...` / `std` class) or its evidence starts with `engine:`, `library:` or `compiler:` (or says
  engine template, deleting destructor, out-of-line copy and the like). New rows should start their evidence with
  one of the three words. A game function with only a names row stays a gap.
- `checks/extra_functions.tsv` (new): 13 starts the Ghidra project lacks (11a280, 124770, the five AudioDriver
  ones, 131730, 1332a0, 1335c0, 133770, a11d0, f1740), with the function each was merged into and the evidence.
  `fnmap.Image` (non-pad mode, gog) adds them the way it drops `checks/not_functions.tsv`: the plan, the corpus and
  the gate all see them. The audio claims that said "no function at rva" can now be compared;
  FTGALoader::OnLoaded (11a280) and FInterfaceAccumulator::Sort (124770) are claimed (they were written, unclaimed).

## What the 206 were

- **Named, not transcribed (most of them)**: `checks/names/gaps.tsv` (new) plus corrected rows elsewhere. Gamebryo
  template instantiations (NiTArray / NiTPointerList / NiTListBase / NiTMapBase / NiTPointerMap / NiTMap /
  NiTStringMap deleting destructors and destructors, with the element type from the vtable's owner), engine classes'
  GetRTTI / Type / deleting destructors compiled into the band, NiPoint3::VectorLength, NiLinFloatKey's element
  constructor, the folded `return 0` (NiObject::GetBlockAllocationSize); std::vector<int> internals and
  std::length_error (a0df0..a1200, u071), ATL CComCriticalSection (aba90, abab0); compiler output of game classes:
  scalar deleting destructors (FxWidget, FxCheckBox, FxScrollbar, FxDropDownBox, FxDragWidget, FxText,
  FxWidgetListener, SceneModel, VirtualStream), NiDeclareRTTI GetRTTIs, StringCacheSlot's default-constructor
  closure (f7bc0) and implicit operator= (f7be0, "core" in the dispatch: compiler-generated, not a game function),
  the out-of-line copies of inline constructors / destructors (WaitCursor, AssetEntry, Reflection, QuadMeshBuilder,
  Sound2DParams, Sound3DParams, CellLoadContext).
- **Claimed without new code (10)**: out-of-line copies of inline members whose bodies the headers already had
  (Mutex::Lock fad90, CsvTable::Get fb1f0, FxDragWidget::GetStepX 10c6b0, VolumeChannel::GetVolume 12c130 /
  Chain 12c150), the two extra starts above, and the terrain statics GetSurfaceBlendWeight (11a8d0, match),
  SetShaderMapTexture (11d660, match), SetShaderMapTextures (11dbd0, inlined), written by the landscape lane but
  unclaimed.
- **Written (22)**:
  - u127 rest by a worker of this sweep, `ui/FxInputWidgets.cpp`: FxEditBox's sixteen members (121340..121e00),
    FxListBox::AddItem / OnMouse / AttachWidget; 9 match, 2 inlined+, 8 open on inlining / switch lowering. Its
    handoff is in `checks/lanes/ui.md` ("u127 rest"). It declared FxText::AppendChar (1142c0) and GetTextWidth
    (114310) in `ui/FxText.h` for the FxText worker to define, and made FxWidget::OnKey's second parameter
    `bool shift` across the widget classes.
  - `sneak/SneakAroundTown.cpp`: SetUpSneakScene (914e0) and TearDownSneakScene (915a0), both match (were
    FUN_004914e0 / FUN_004915a0 declared in quest/MapFeatures.h).
  - `platform/Gamepad.cpp`: ShowGamepadReconnectScreen (f0560, was a TODO stub): open, inlining only (our
    `new SceneModel(NULL, ...)` calls Load where the original inlines Reset / LoadQuad / Register).
- **Renamed**: SceneModelLoad::Unk00 -> DiscardModel (c2e80: deletes the model of a load DestroyRenderer drops).

Unreachable code written: all of u127 (nothing constructs an edit box or list box), ShowGamepadReconnectScreen (the
PC build never reports a pad pulled out).

## Left: 29, the terrain follow-on worker's (src/terrain and FxText, not touched)

u122 113ed0..114a80 (the landscape render-mode singleton 113ed0 / 113f00, FxText's members 114220..114a80
including AppendChar / GetTextWidth above) and FTerrainTriShape 1252c0..126ff0 (16). Rerun gaps.py when that worker
is done; the list should then be empty.

## Bugs fixed under PIRATES_BUGFIX (NOTES entry below)

- ShowGamepadReconnectScreen: the initial state is inverted (the player whose pad is out starts as answered, the
  one whose pad is in as missing); player 2's reconnect message shows player 1's port.

## Found, not done (for the lead)

- **StateStack**: g_screenStack / g_screenDepth (3268f0) and g_worldLightsStack / g_worldLightsDepth (326810) are
  each one static object in the original, a class with a vtable and a virtual destructor that zeroes the depth
  (a template <T, N>: int x 100 and bool x 12; static constructors 2beda0 / 2bec30; deleting destructors b0620 /
  87990, names rows `StateStack`, provisional). The source has them as plain globals. The destructors run only at
  exit, so behaviour is the same; making it the class would touch every PushScreenState user.
- **SceneModelLoad's base**: the original's SceneModelLoad derives from a class with vtable 30d01c (slot 0 an empty
  virtual, slot 1 a destructor releasing the NiPointer at +8), named `BackgroundLoadRequest` provisionally (deleting
  destructor c2e40); our SceneModelLoad has the members flat. Same behaviour.
- Corrected names: d4be0 / d45c0 are g_textCache's NiTStringPointerMap<TextCacheEntry*> (were named the FpkArchive
  map's NiTStringMap); 1117c0 / 1117e0 are NiTPointerList<NiGeometry*> and its base (were "engine template: ..."
  placeholders); 87990 (was UnkUnconstructedObject_DeletingDtor) is the world-lights StateStack's.
- `WasPressed` (a GamepadChannel went down since the last read) moved from input/Input.cpp into input/Input.h.
- Still placeholder-ish in names rows outside this sweep: 97420 / 113ce0 "empty function" (folded empty virtuals).
- buildcheck of input/Input.h: the 5 failures are others' renames in flight (BURNING_SMOKE_LEVELS, MENU_FONT_COUNT).
