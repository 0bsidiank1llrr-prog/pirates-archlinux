# Lane: core (handoff)

The game's own framework layer: strings, streams and files, text files, the text formatter, remarks (debug
logging), ini files, threads, the asset index over the FPK archives, string tables. Everything else includes it.

## 2026-11-12/13: state after waves 1 and 2, before consolidation (written by the lead from the workers' reports)

Waves 1 and 2 ran these units in parallel under rules that forbade editing shared headers, so the same types
were defined several times under different names and the tree does not compile as a whole. Each file compiled
on its own at its worker's last gate run (some only against a scratch copy of a neighbour's header). The job of
the consolidation pass is one consistent interface and a tree that compiles; nothing below is settled by
authority, only by what the instructions show.

### Units written

| unit | file | functions | state at the worker's last run |
|---|---|---|---|
| u108 | core/String | 53 of 62 written | 1 identical, 32 match, 20 open (inlining, allocator name) |
| u109 | core/TextFormat | 31 written, 4 engine templates | 1 identical, 15 match, 1 inlined, 14 open |
| u110 | core/Remarks | 45 claimed | 4 identical, 27 match, 14 open; about 12 not written (see below) |
| u111 | core/Containers | 47 of 52 | 13 identical, 17 match, 3 inlined, 18 open; 5 engine templates |
| u112 | core/VirtualStream | 44 | 2 identical, 24 match, 18 open; 3 engine templates not written |
| u107 | core/FileStream | 26 of 27 | 3 identical, 14 match, 1 inlined, 8 open; f0560 not written |
| u008 | game/ShipSpawn | 42 + 12bc0 | 9 identical, 27 match, 1 inlined, 6 open |
| u001 | game/NameTables | 6 | 2 match, 4 open until u008's names resolve |
| u015 | game/CityEconomy | 13 of 14 | 11 match, 2 open; 282e0 is NiAVObject::DetachProperty (engine) |
| u003 | town/TownGossip | 10 | 1 identical, 8 match, 1 open |
| u000 u002 u024 u042 u043 | game/SaveGame, GameState, EventLog, CityQueries, MonthlyUpdate | 42 | wave 1; now broken by the core headers' changes |

### What the code showed (the model to consolidate on)

- **String** is a template, `BasicString<T>`, with `String` (char) and `WideString` (wchar_t): a handle `m_chars`
  pointing 8 bytes past a {capacity, length} header, a shared empty buffer (`g_emptyStr` / `g_emptysStr`, one
  object). `string_vsformat` is MFC's `CString::FormatV` with `%c` counted as 1. Out-of-line members of the
  narrow class sit in u008's range under the old free names: 12df0 copy ctor (`string_setS2`), 12ec0
  `operator=(const String&)` (`string_setS`), 12f10 `operator=(const char*)` (`string_set`), 12e50
  `operator+=(const char*)` (`string_append`), 12f90 `Clear`, 12fb0 `Free` (`string_delete`), 12fe0 default ctor,
  12cb0 `String(const char*)`, 129c0 / 12a60 the two `operator+`; also 89300 `operator+=(const String&)` (u060),
  75ff0 `AppendChar` (u053), 76050 `Left(count)` (u053; result in ESI, source EDI, count ECX), f1840 `Mid`.
  core/String.h declares those members without bodies; ShipSpawn.cpp has the bodies as free functions. One of
  the two has to become the other.
- **Streams**: `FileStream` is a class (vtable 2f5864, ten slots: deleting dtor, OpenWide, Open, Close,
  GetLength, SetLength, IsOpen, Seek, Read, Write). `AssetStream : FileStream` (vtable 2f583c; reads a file or
  an entry of an FPK archive; +0x28 archive, +0x2c entry) and `TextFileStream : AssetStream` (vtable 2f5814;
  +0x30 wide flag, +0x34 String text, +0x38 WideString, +0x3c read position, +0x40 text start) are declared in
  game/ShipSpawn.h and belong in core. `VirtualStream` / `BufferedStream` are declared in core/VirtualStream.h
  and again locally in core/FileStream.cpp (delete the local copy). `TempFile : FileStream` in core/Remarks.h.
  GameTypes.h's `stream`, `stream_vtbl`, `virtualStream` structs and GameGlobals.h's `stream g_stream` are the
  old model and should go (`g_stream` is a `FileStream`).
- **One FPK directory entry, four names**: `AssetEntry` (core/VirtualStream.h, 0x28 bytes: FILETIME time, String
  name, String path, String* container, position +0x14, size +0x18, offset, nameCrc, unk24) = `ArchiveEntry`
  (game/ShipSpawn.h) = `PackFileEntry` (core/Remarks.h) = u109's. Its ctor is out of line at fbe90, its dtor fbfd0.
- **`FpkArchive`** must not derive from FileStream (its vtable in the image is FileStream's own): it holds a
  FileStream, then `AssetMap* m_entries`, a `Mutex` at +0x2c, `m_version`. Ctor / dtor fbf10 / fbec0 / fc300.
- **String table**: `StringTable` (core/VirtualStream.h, vtable 310694) = `FileArchive` (core/Remarks.h); its
  cache types are `StringTableCache` / `StringCacheSlot` = Remarks.h's `KeyedList` / `KeyedEntry`.
- **Engine templates under game names**: GameTypes.h's `struct2` is Gamebryo's `NiTArray<T*>`; `stringint_map` is
  `NiTMapBase` (16 bytes; the 17th byte belongs to `NiTStringMap`). Shared instantiations: e6420
  `NiTMapBase::RemoveAll` (was `stringint_map_clear`), 11bfc0 `GetAt` (`map_strint_lookup`), 124e90 `SetAt`,
  ed8f0 `RemoveAt`, f76e0 the NiTMap ctor, 117f90 `NiTPointerListBase::RemovePos`, fd880
  `NiTArray::AddFirstEmpty` (`struct2_4C3730`), and the NiTArray / NiTMap destructors listed in u110's and u111's
  reports (f7730, f7d60, f7750, f7780, fa470, fa4a0, f77b0, f7a30, f7b60, f7b90, fa440, f7d20, f7dc0, fbdf0,
  fbe10, fbe50, fc050, fc070, fd780, fd930). These are compiled from the engine headers, not transcribed; they
  need names rows (decorated symbol -> rva) so the gate resolves calls to them.
- **Threads** (in core/Containers, which is misnamed): `Thread` (vtable; +4 exited, +8 exit semaphore, +0x14
  state, +0x18 `Mutex* m_startAfter`, +0x1c stop requested, +0x20 stop event, +0x2c handle, +0x30 id), `Mutex`,
  `Semaphore` (= VirtualStream.h's `OwnedHandle`, vtable 710aac), `TlsSlot`. `FileCopyJob` derives from Thread.
- **Remarks**: `g_remarkWriter` (3264d4; GameGlobals.h has it as `void* OutputRemarkString`), `eRemarkLevel`
  (0 always, 1 info, 2 warning, 3 detail). Per-group wrappers elsewhere are `bool f(int level, const char*, ...)`.
- **Text formatter** (u109): `class TextFormatter` (vtable 70db70) replaces GameTypes.h's `struct1`; the instance
  stays `g_struct1` until renamed. `struct1_setF(&g_struct1, fmt, ...)` -> `g_struct1.SetText(fmt, ...)`,
  `struct1_appendF` -> `AppendText`, `struct1_vsformat` -> `FormatV(fmt, va_list, bool append)`, plus
  `LoadTokens`, `SetLanguage`, `HasStringTable`, `FindVariable`; virtuals in slot order `GetLanguageCode`,
  `OnTextFormatted`, `GetStringTableName`, `SelectDefaultLanguage`. `TextVariable {kind, String name, values}`,
  `eTextTokenKind` 0..13, `eLanguage`. Every wave-1 and wave-2 game file still calls the old free functions.
  core/TextFormat also has the window (`CreateGameWindow`, `WndProc`, `GameApp` behind `g_pApp`, declared in the
  .cpp for now) and the asset-stream members and free functions (`AssetStream::Open` f4b20, `Close` f4de0,
  `GetLength` f4e50, `OpenArchivedAsset` f4c70, `IsAssetStreamOpen` f4e60, `SeekAssetStream` f4e80,
  `ReadAssetStream` f4ea0, `AssetExists`, `ReadAssetFile`, `CopyAssetFile`, `MountAssetIndex`,
  `UnmountAssetIndex`, `UnmountAllAssetIndexes`, `FindAsset`, `FindAssetArchive`), which belong with the asset
  index. `UnmountAllAssetIndexes` (f53b0) behaves differently until `~AssetIndex() { UnmountAll(); }` and
  `~AssetMap() { Clear(true); }` exist. Engine templates in its range: f55a0, f5640, f5670 (`NiTArray::SetSize`,
  was `struct2_resize`), f5720 (`SetAt`, was `struct2_4FBA30`). Globals to add: `g_pApp`, `g_pAssetIndexes`,
  `g_pBaseAssetIndex`, `g_openAssetStreams`, `g_pStringTable`, `g_assetMutex` (Mutex at 326c18).
- **Wait cursor**: `WaitCursor` (ctor 12db0, dtor 12da0) in game/ShipSpawn.h; `g_hInstance` at 4cacd8 is really
  the wait cursor handle.

### Seams found (ranges that are not what the file name says)

- core/Containers is: threads (fa8b0..fad90), a CSV table (fadc0..fb1f0, used by audio), cue points (fb210..fb620,
  used by audio/AudioQueue), the asset index (fb640..fca80), a NiFile adaptor over the asset stream (fcaa0..fcbd0).
  Suggested: core/Thread, core/AssetIndex, and the CSV table and cue list with their callers or in a small core file.
- core/FileStream: f0280..f0d7f is a separate file, the gamepad layer (an emulation of the Xbox controller API
  over joyGetPosEx; apparently dead on PC); f0d80 on is FileStream.
- core/String: f3f40, f4010, f40c0, f40f0, f4210, f4260, f4440, f46e0, f47b0 are the application / window class
  (file association, shortcut creation, the /FXSLOAD= command line): one file with u109's f48a0 and WndProc
  f49b0 and u094's WinMain (platform/Application).
- game/ShipSpawn: 127e0..12950 and 12f70 are HUD / camera helpers plus rand1 and Sign; 129c0..13070 are String
  and stream members (above) and WaitCursor; 13080..157c0 is ship spawning.
- game/CityEconomy: 27e70..28530 scene helpers for the duel and land scenes; 28570..28fcf the economy;
  28fd0..2960b the world scene created and destroyed by WinMain.
- core/Remarks: text files f8110..f8a90, remarks f8b40..f8f10, ini files f8f50..fa610, temp file fa4d0..fa570,
  and at its start (f74e0..f80b0) TextFormatter / StringTable / cache members and engine templates.

### Not written, to redo

u110: f74e0, f7630 (TextFormatter reset / clear variables), f7bc0, f7be0, f7c50, f7cc0 (StringCacheSlot), f7e00,
f7fe0 (StringTableCache), f7ed0, f7f80 (StringTable dtor / ctor), f8060 (`CompareVariableNamesDescending`),
f80b0 (`TextVariable_AddValue`). u107: f0560 (`ShowGamepadReconnectScreen`; needs u083's HUD sprite class, vtable
6fd14c). u108: the nine application functions above. u042: the camera lines at the end of DoShipBattle and the
wind sound post in CalculateWindSpeed.

### Shared-header changes the workers asked for

GameGlobals.h: `g_cityNames[128]`, `g_playerShipNames[8]` (done); `cityStats g_cityStats[128]` (done); add
`g_landCountMap[135366]` (3b10a0), `g_nationWarshipTypes[6][5]` (3252d0), `g_traderShipTypes[32]` (322988),
`g_screenId` (3263bc), `g_screenDepth` (326a84), `g_screenStack[100]` (3268f4), `g_noticeText` (476bf8),
`g_bBattleActive` (45a118), `kTick` (45a154; a monotonic sailing tick), `g_playerGamepadPorts[2]` (4caba8),
`g_avgMajorCitySophistication` (renames `g_avgMajorCityPlayerFavor`), `g_cityRanks[2][2][2]`, `g_pCurrentFont`
(4c9de0), `WorldLabelManager` (4c9dd8, the default font), `g_pPauseMenu` (4cabe8), `g_hWaitCursor` (4cacd8,
replaces `g_hInstance`), `g_locationNames` (4db678), `g_locationNamesUsed[7]` (4ca938),
`g_nationalPirateNames[16][4]` (4cae00), and the rest in each unit's `// Not in GameGlobals.h yet (lead)` block
and `checks/names/*.tsv` data rows. `g_ssPlayerName` + `g_sPlayerName` are one `stringp`.

GameTypes.h: `stringp` is {gender, plural, String text}; `logEntry.unkId` is the time in game ticks;
`cityStats.populationLevel` is unsigned char; `playerData.specialists` unsigned; `cityLocation.pierDirection16` is
a 32-bit value; `city.field_54` + `gap56` are short[25]; `city.daughterBeauty` is a per-city seed; `ship.stock` is
7 shorts; `eGoodType` 2 / 3 (luxuries / goods) contradicts the stock field order; `UnkCameraController` (0xcc
bytes) and `OverworldCamera` are defined in three .cpp files with different fields.

Constants defined more than once: `CITY_COUNT`, `MAJOR_CITY_COUNT` (44), `FLEET_SIZE`, `TICKS_PER_MONTH` (6000),
map height 293, HUD text alignment (left / right = 2), random-below-n, screen-state push / pop, string
assign / release helpers (file statics in SaveGame, GameState, CityQueries, NameTables, CityEconomy, EventLog).

Wrong prototypes recorded as `proto` rows in `checks/names/*.tsv` and in `// Wrong in ... (lead)` blocks at the
top of the .cpp files: about 80 in all. The correct declarations there are the workers' readings of the
instructions; move each into the header that owns the function.

### Bugs found and left unfixed (waves 1 and 2 were told not to fix): candidates for PIRATES_BUGFIX

Listed in each worker's report; the mechanical ones: RemoveShipFromFleet resets wake slot 3 instead of 7;
`string_collapseRuns` misses a run one character after another; `string_shiftUp` / the .pse encryption compare a
signed char with 0xff; CsvTable::Load drops the first character of every row after the first (already fixed
under PIRATES_BUGFIX by u111); `StringTable_GetFromBlock` returns false on a cache hit; ShowTransientPopupMessage
copies 4096 bytes with an unbounded strcpy; LoadOrSaveChampions writes its ten names ten times (the file format
depends on it: leave); SpawnTradeShip and SpawnTreasureFleet write to g_ships[-1] when no slot is free; a UTF-8
byte-order mark makes a text file read as UTF-16; LoadShipNames / LoadLocationNames never test for end of file.
Left as they are by the user's decision (possibly design): monthly shop stock resetting to a third; which fleet
slots can desert; the specialist chosen by ship index.

## 2026-11-13: consolidation

One pass over the core units and the game files written in waves 1 and 2, with wave 3 running beside it (so some
headers of wave-3 lanes were touched too, listed below).

### The model now

- `core/String.h`: `BasicString<T>` (`String`, `WideString`) owns its out-of-line members (default / `const T*` /
  copy / `(src, count)` constructors, `operator=` both, `operator+=` both, `==`, `!=`, `Clear`, `Free`, `Mid`, `Left`,
  `AppendChar`, ...), defined once in `core/String.cpp` and instantiated there; the three `operator+` are free.
  `operator=` is inline (the original inlines it at most callers; String.cpp instantiates the out-of-line copies
  12ec0 / 12f10). The `string` header struct and `g_emptysStr` / `g_emptyStr` live here; `EmptyChars()` is
  `&g_emptysStr + 1`, so the empty string is one object (lead request 1). `Unlock()` replaces two file statics. The
  `string_*` / `wstring_*` free functions stay free (they have their own addresses).
- `core/FileStream.h`: `FileStream`, `VirtualStream`, `BufferedStream`, path helpers `PathToBackslashes` /
  `PathAppendBackslash`.
- `core/AssetIndex.h`: `AssetEntry` (with `~AssetEntry`, `Seek`), `FpkArchive : FileStream`, `AssetMap`,
  `AssetIndex` (constructor d4b00, `~AssetIndex() { UnmountAll(); }`), `AssetStream` (IsOpen / Seek / Read overrides,
  `OpenEntry` = the old OpenArchivedAsset), `FileCopyJob : Thread` (members, not `FileCopyJob_*`), `AssetFile`, the
  asset free functions.
- `core/TextFile.h`: `TextFileStream` (`OpenText`, `AtEnd`, `m_readPos` = the old m_unk3C), `TextFile_*` (now taking
  `String*` / `WideString*`), `ReadTextLines(NiTArray<String>*, ...)`.
- `core/StringTable.h`: `StringCacheSlot`, `StringTableCache`, `StringTable` (class, vtable 310694, members instead of
  `StringTable_*`).
- `core/IniFile.h`: `IniKey` / `IniGroup` / `IniFile` with String and NiTArray members and real destructors (the old
  IniFile_Destroy / IniGroup_Destroy), `IniFile_*` free functions, `TempFile`.
- `core/Thread.h`: `TlsSlot`, `Mutex` (`Lock` inline: every caller in the original inlines it), `Semaphore` (= the
  old OwnedHandle), `Thread`.
- `core/CsvTable.h`: `CsvTable` (`Get` inline, `GetInt`, `m_bMissingIsZero`; lead request 2), `CueList`.
- `core/Remarks.h`: remarks only. `core/TextFormat.h`: `TextFormatter` (+ `GetLanguageFileSuffix` ce080 declared,
  lead request 3; `ClearVariables` declared), `TextVariable { kind, name, NiTArray<String>* values }`.
- `core/VirtualStream.h`: what is left of u112 (AccessibilityKeys, Crc32Table, CheckSingleInstance, FileVersion);
  BufferedStream's members are still in VirtualStream.cpp (and three in FileStream.cpp).
- `platform/Gamepad.{h,cpp}` (the old FileStream.cpp gamepad layer), `platform/Application.cpp` (CreateGameWindow,
  WndProc; the header is the platform lane's now).
- `game/GameTypes.h`: `struct2`, `struct1`, `stream`, `virtualStream`, `stringint_map` and their vtables, `variable`,
  `varValue`, `eVarType` removed; `stringp` is `{ int gender; int plural; String text; }` (GameTypes.h includes
  core/String.h). Engine containers are used directly: `NiTArray<T>`, `NiTMap`, `NiTStringMap<int>` (g_inputMap1/2).
- `game/GameGlobals.h`: every lead-block extern, with rvas, in two new sections (core, game); `g_stream` is a
  `FileStream`, `g_struct1` a `TextFormatter` (name kept: wave 3 codes against it), `g_playerName` is the stringp
  that was `g_ssPlayerName` + `g_sPlayerName`, `g_pUnkCameraController` is a `LandscapeManager*`. Names and types
  agree with the wave-3 "For game/GameGlobals.h" blocks (grepped first, lead request 4); where a lane already owns a
  global under another name the lane's name won: `g_pWater` (32cd74, was g_pOverworldCamera / OverworldCamera),
  `g_pedia` (4e8fe8), `g_pScreenShot` (4c9de4, was g_pUnkShaderNameHolder), `g_spSceneRoot` (4e9fe8, was
  g_pUnkWaterArg), `g_shipWakes` (Wake.h). 3253b8 is `g_unkBattleTimeOfDay` (duel's `g_timeOfDay` is 4cabd4);
  4cac38 is `g_framesToSkip`.
- Shared helpers: `PushScreenState` / `PopScreenState` and `MAP_HEIGHT` in game/GameState.h (with FLEET_SIZE,
  CITY_COUNT, MAJOR_CITY_COUNT, TICKS_PER_MONTH); random-below-n is `rand1` (ShipSpawn.h) everywhere; HUD alignment is
  render/HudDraw.h's `HUD_ALIGN_*`; string assign / release are String members; `WaitCursor` is inline in
  game/ShipSpawn.h (lead request 5).

### What moved where

Recorded in checks/units.tsv (comment block above the table) and in the claims tables: core/Containers is gone
(Thread, CsvTable, TextFile, AssetIndex); Remarks lost text files (TextFile) and ini files (IniFile); TextFormat lost
the window (platform/Application) and the asset streams / indexes (AssetIndex); VirtualStream lost the string
tables (StringTable) and the FPK archive / AssetEntry / FileCopyJob (AssetIndex); FileStream lost the gamepad layer
(platform/Gamepad); ShipSpawn lost the String, AssetStream and TextFileStream members. All new .cpp files and the
wave-2 files are in pirates.vcxproj (none of the core files were).

### Gate

Before (the files this pass touched, as the workers left them; 9 of 15 did not compile): 363 claimed, 40 identical,
203 match, 10 inlined, 110 open. After: 375 claimed, 46 identical, 217 match, 19 inlined, 93 open. Per function: 31
better, 12 worse (build/tmp/cmp.py against the snapshot in build/consol_before). Whole-tree gateall at the end
(includes wave 3): 765 claimed, 57 identical, 398 match, 56 inlined, 238 open; 61 files, all compile under tucheck.

Worse, and why:
- 1260 LoadOrSaveStrings, 3ca20 ShowLogbookPage, 28a30 / 294c0 (CityEconomy), f6f40 Translate: calls to String
  members the original inlines here (Clear, GetBuffer, the String-array destructor) or calls in a different order
  now that the loops are real objects; behaviour the same.
- 12970 TextFileStream::Close: the original inlines Free there, while 14 other callers call it; Free stays out of
  line.
- fc300 FpkArchive's deleting destructor: the original inlines ~FpkArchive into it; making ~FpkArchive inline would
  lose fbec0 instead (one or the other).
- match -> inlined (done either way): 3050, 4ca0, fe2d0, fe5e0, ff0d0 (call the out-of-line String members / the
  shared helpers the original inlines).
- fad90 Mutex::Lock, fb1f0 CsvTable::Get, 12da0 / 12db0 WaitCursor: now inline at their callers, as the original has
  them almost everywhere; their claims became names rows in checks/names/core.tsv.

### Bugs fixed under PIRATES_BUGFIX (gate unchanged: it never defines it)

- RemoveShipFromFleet (4ca0): resets wake slot 3, not the emptied last slot FLEET_SIZE - 1.
- string_collapseRuns (f1f80): `ReverseFind(c, before - 1)` skips a run ending just before the kept character;
  `before` is the limit.
- string_shiftUp (f3270), also the .pse encryption (IniFile_Save now calls it instead of a copy): `char == 0xff`
  never holds; compares as unsigned char.
- StringTable::GetFromBlock (fd5e0): returned false for an entry already in the block, so Lookup failed on it.
- ShowTransientPopupMessage (CityQueries): strcpy of g_strBuffer (4096) into g_noticeText (256: 476bf8 to the next
  global at 476cf8); strncpy and terminate.
- SpawnTradeShip, SpawnTreasureFleet (ShipSpawn): no free slot gave -1 and writes to g_ships[-1]; bail out.
- TextFile_DetectEncoding (f8110): a UTF-8 mark set the UTF-16 flag; it stays 8-bit.
- LoadShipNames, LoadLocationNames (NameTables): the list loops never tested for end of file.
- CsvTable::Load: already fixed by u111.
Left: LoadOrSaveChampions' tenfold names (file format), and the three gameplay oddities left by the user.

### Not done

- `string_*`, `TextFile_*`, `IniFile_*` stay free functions taking the object first; converting them to members is
  the next interface step.
- The GameTypes.h field corrections from the brief (logEntry.unkId, cityStats.populationLevel unsigned,
  playerData.specialists, cityLocation.pierDirection16, city.field_54 + gap56, city.daughterBeauty, ship.stock,
  eGoodType 2 / 3): not applied.
- Not written: f74e0 (TextFormatter reset), f7630 (ClearVariables, declared), f7bc0 / f7be0 (compiler-generated
  StringCacheSlot default closure / operator=). Written here: StringCacheSlot ctor and operator== (f7c50, f7cc0),
  StringTableCache ctor / Clear (f7fe0, f7e00), StringTable ctor / dtor (f7f80, f7ed0),
  CompareVariableNamesDescending (f8060), TextVariable_AddValue (f80b0), String::Left (76050), String ==, != (b0fa0,
  b0f10).
- Engine template rows: 40 rows in checks/names/core.tsv (NiTMapBase GetAt / SetAt / RemoveAt / RemoveAll for every
  4-byte instantiation, NiTMap ctor, NiTArray<T*> SetSize / SetAt / AddFirstEmpty / Compact, NiTArray<String> and
  NiTArray<StringCacheSlot> members, RemovePos, several deleting destructors). Not identified: f7730, f7750, f7780,
  f7b60, f7b90, fa440, fa470, fa4a0 (destructors of NiTArray / NiTMap instantiations).
- Seams not moved: ShipSpawn's HUD / camera helpers, rand1, Sign (127e0..12950, 12f70); CityEconomy's scene helpers
  and world scene (27e70..28530, 28fd0..2960b); BufferedStream's members split between FileStream.cpp and
  VirtualStream.cpp; VirtualStream.{h,cpp} keeps its now-wrong name.
- game/CityEconomy still passes a scene id as an int to `FUN_004baaa0` through EffectManager.h's int forwarder with
  reinterpret_casts (UnkAttachSceneLights' parameter is really a SceneModel*); its callers decide the type.
- `python tools/gate/buildcheck.py`: 2 failures at the end, both wave-3 files in flight, not touched here:
  platform/MovieAndGamepad.cpp (FUN_004d3c60, dropped from platform/WinMain.h by the platform lane) and
  dance/Dance.cpp (AudioManager members). `python tools/plan/checkheaders.py`: 0 errors.

### Headers of other units changed (wave-3 files marked *)

pedia/PediaScreen.h (FUN_004ccf60), render/ShipShaders.h* (d4b00 is AssetIndex's ctor; PiratesScreenShot ctor),
render/Renderer.h, render/HudDraw.h, render/EngineTail.h, render/SceneLighting.h, render/Sky.h (UnkSkyDome /
UnkSkyObject with ctors / dtors), render/Water.h* (ctor / dtor), render/WaterSparkle.h, render/ShipModelParts.h,
render/Wake.h* + Wake.cpp* (g_pUnkCameraController is GameGlobals.h's LandscapeManager*), town/Tavern.h* +
Tavern.cpp* (same; g_townSceneModel0/1 are SceneModel*), audio/AudioEmitters.h, audio/AudioDefines.h*
(CsvTable_GetInt forwards), ui/Fonts.h, terrain/LandscapeStreaming.h, menu/PauseMenu.h (ctor / dtor, padded to
0x104), menu/IntroScene.h* (screen helpers removed; FUN_00470a80), scene/PirateCaptainEncounter.h* (PushScreenId /
PopScreenId forward), scene/TownScenery.h (FUN_004ce190; ce080 forwarder), core/StringMap.h, ui/MessageBox.h,
pedia/PediaIndex.h* (FUN_004c31e0), platform/MovieAndGamepad.h* (kUiCamera as NiCameraPtr, FUN_004ab0d0 moved
here from IntroScene.h), battle/BattleShipMotion.h* (g_battleModelParent is NiNode*, as scene/MaroonAndPrison.h has
it).

### Forwarders left (TODO(handoff))

scene/TownScenery.h `GetLanguageFileSuffix(TextFormatter*)` (input/Input.cpp, pedia/PediaIndex.cpp,
platform/MovieAndGamepad.cpp); audio/AudioDefines.h `CsvTable_GetInt`; scene/PirateCaptainEncounter.h
`PushScreenId` / `PopScreenId`.

### Next in this lane

Merge the remaining "For game/GameGlobals.h" blocks into GameGlobals.h (none conflict with it now), then apply the
GameTypes.h field corrections, then turn the `TextFile_*` / `IniFile_*` / `string_*` families into members.

## u124 core/BackgroundLoader (+ u125 identified, TextFormat leftovers, TextFile members), 2026-11-13

**State** (`python tools/gate/tucheck.py src/core/BackgroundLoader.cpp`): 38 claimed: 7 identical, 20 match,
1 inlined, 10 open. Written but not claimable: FTGALoader::OnLoaded (11a280: no function on record; the corpus shows
it as unreached code of 11a210). FFileLoader::Load's catch block and tails (1191fc, 119246, 11926f) are part of Load.
core/TextFormat: Reset (f74e0) and ClearVariables (f7630) written, both match.

Open, all explained:
- 1193c0 ~FFileBackgroundLoader: ours calls ~BackgroundContext and the queue's RemoveAll out of line; the original
  inlines both (and deletes each context without a null test).
- 119ca0 GetContext, 119580 GetLoader, 1196c0 IsContextFinished, 119880 IsContextLoaded, 119ae0 DestroyLoaders,
  1198f0 CopyBuffer: the original calls Mutex::Lock out of line (fad90) in these; core/Thread.h has it inline, as
  most callers in the original have it. CopyBuffer also: Thread::Pause's ExitIfCurrent is inline in the original.
- 119e10 Run: SetPriority(0) and ExitIfCurrent inline in the original.
- 119110 FFileLoader::Load: the catch block calls SetState out of line (ours inlines it); the success path's
  ReleaseMutex is in the part Ghidra split off (119246).
- 11a040 FBMPLoader::OnLoaded: the palette loop's addressing (-0xfffffffe); same behaviour.

**What u124 is** (79 corpus functions): 40 the background loader (FFileBackgroundLoader, the image's name from its
messages) and its file loaders (FFileLoader, FBMPLoader, FTGALoader, FNIFLoader, also image names) plus the
one-slot loader factory (FFileLoaderFactory, provisional). 26 engine code: 24 template instantiations (the loader's
list / map / array destructors, AddTail 11a480; the stream controller's member templates 1186e0..118900; 11abb0 /
11abf0 the blend table's NiTMap) and NiSortAdjustNode's 118e80 / 118ec0. 13 game code of other units, not written:
118940 (FLandscapeStreamController's deleting destructor, u123) and the terrain cluster 118960..118d30,
11a7e0..11ab30 (the base class of the terrain render modes' cell classes, vtable 311fbc, its slot functions
118a40 / 118b90 / 118c20 / 118c90 / 118d00, ShutdownUnkStringMap 118d30, and the 4-bit blend table FLandscape
loads, 11a830 / 11a960). The terrain lane is active (it moved to `FFileBackgroundLoader` in LandscapeTypes.h while
I wrote this), so those stay theirs; checks/units.tsv says so.
**u125 is not a string map**: it is the virtual members of those cell classes (vtables 30fd80, 30fdd4, 312790,
312860; their constructors and destructors are u106's, terrain/TerrainShader). Its engine code: 11bfc0
(NiTMapBase::GetAt), 11c040 / 11c200 / 11c1e0 (NiTArray<NiGeometryPtr> SetSize / destructor / deleting
destructor, shared with NiPSysMeshEmitter), 11bf30 / 11bf80 / 11c000 (a NiTMap's constructor and deleting
destructors, vtables 3127d4 / 3127f0), 11c1b0 / 11dcd0 (NiTArray<T*> deleting destructors), 11dc70 / 11dd00 (NiTMap
deleting destructors), 11dcb0 / 11dd40 / 11dd60 (SetValue / NewItem / DeleteItem of a map with a {byte, short}
value); 11c390 / 11c3d0 / 11c3f0 are a small game class (vtable 312848: vtable + NiPointer, base dtor 155340).
units.tsv: u125 -> terrain/TerrainShader. core/StringMap.h (provisional, u125's placeholders) is included by nobody.

**Layouts settled** (NOTES.md 2026-11-13 core/BackgroundLoader): FFileBackgroundLoader 0x70 (the terrain lane's 0x70
boundary holds), BackgroundContext 0x40, FFileLoader 0x48 (AssetStream member at +0xc), FBMPLoader 0x54, FTGALoader
0x5c (TgaHeader unpacked at +0x48), FNIFLoader 0x50, FFileLoaderFactory 4 (vtable 311860).

**The consolidation's eight template functions**: f7730 / f7750 / f7780 / fa470 / fa4a0 are deleting destructors of
NiTArray<StringCacheSlot> / <String*> / <TextVariable*> / <IniGroup*> / <IniKey*>; f7b60, f7b90, fa440 are not
destructors: NiTArray<String*>::RemoveAt and SetAtGrow (TextFormatter's names / strings) and NiTArray<IniKey*>::Add.
Rows in checks/names/u124.tsv.

**Header changes outside my own**: core/Thread.h: `Mutex::Lock(DWORD milliseconds)` (StartLoadingContext's try-lock)
and `Thread::Pause(DWORD)` (the inline wait with a stop check the original uses with 20 and 35 ms; Idle is Pause(1),
still identical). core/TextFile.h: the `TextFile_*` family are TextFileStream members now (DetectEncoding, LoadText,
ReadLine*, WriteLine*, ReadChar*, UnreadChar); callers in core/CsvTable, core/IniFile, game/NameTables updated,
claims and checks/names/u110.tsv renamed. Gate after: TextFile open 10 -> 6, CsvTable 3 -> 2, IniFile 5 -> 2,
NameTables 5 -> 4. terrain/LandscapeStreaming.h: the stale `OutputBackgroundLoaderRemarksF(char*, ...)` removed (the
real one takes the level first, core/BackgroundLoader.h). core/TextFormat.h: Reset's comment. buildcheck: every file
these touch compiles; the tree's failures are other lanes' renames in flight (WordWrap, QueuePlaySound2D, FFont).

**Forwarders left** (TODO(handoff)): core/TextFile.h `TextFile_ReadLineNarrow` (pedia/PediaIndex.cpp),
`TextFile_ReadLine` / `TextFile_ReadLineWide` (terrain/Terrain.cpp); core/BackgroundLoader.h `GetFile` with the
`BackgroundFile` / `UnkBackgroundImageInfo` view (terrain/Terrain.cpp reads a canopy map's FBMPLoader through it:
it should call GetLoader, cast to FBMPLoader and read m_pInfo->biWidth / biHeight).

**Skipped**: `IniFile_*` (platform/WinMain.cpp 61 uses, terrain/LandscapeConfig.cpp 59, render/WaterSparkle.cpp 36,
render/Wake.cpp 12, sneak/SneakAroundTown.cpp 11: all in progress) and `string_*` (36 files, most of them other
lanes' in-progress files: duel/Duel, platform/MovieAndGamepad, pedia/*, menu/NewGame, town/TownMenu ...).

**Bugs** (NOTES.md): fixed CopyBuffer's `index <= count` (reads one past the loaders), FFileLoader::Load keeping the
load mutex on a failed or throwing read, ~FFileLoader's scalar delete of a new[] buffer. Left: DestroyBuffer frees
char buffers and the NIF root node alike with scalar delete (needs a per-loader release).

**Not written in my units**: 118d30 `ShutdownUnkStringMap` (declared in core/BackgroundLoader.h by another worker;
render/Renderer.cpp calls it, so the modern link needs it): a map at 4cad3c whose values are deleted virtually, 1254f0,
4cad50, the NiRefObject at 4ea524. It belongs with the terrain cluster above; whoever writes it should move the
declaration to that header.

**Next in this lane**: the GameGlobals.h / GameTypes.h items from the consolidation's list; `IniFile_*` and
`string_*` into members once their heavy users are no longer in progress (the TextFile change is the pattern:
script the body rewrite, keep forwarders for in-progress files).
