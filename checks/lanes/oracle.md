# Lane: oracle (behaviour tests against the original exe)

How to run, what is skipped and stubbed: `tests/logic/README.md`. Tools: `tools/oracle/` (dbg, dump, regions,
layouts, symbols, compare, compare_sailing, disasm). No Ghidra.

## State (2026-11-13, late: sailing; the modern build's ingredients)

New scenario **sailing** (README "Scenario sailing"): five scripts (calm, left, right, sails, cardinal), 3000 frames,
seed 1, every frame compared. In `run.py` (`sailing`, `sailing.left`, ...).

- x86 /fp:precise; x64 /fp:fast /arch:AVX2 /GL; + PIRATES_BUGFIX; + PIRATES_MODERN with the gameplay fixes off: all
  **identical** to the original in all five scripts for 3000 frames (globals and random state after every frame).
- x64 /fp:fast for every other scenario (worldgen, monthly + 3 variants, landbattle + 3 scripts, save + repairs, 3
  seeds each): **identical**. The tests compute the sine table themselves now (it used to come from the image).
- Each gameplay fix alone (14 x 5 scripts): only **ShipUpgradeRoll** changes anything in sailing (first at frames
  208 / 210 / 511 / 511 / 1032, g_ships[n].upgrades; the random state unchanged at that frame). **AxisDistance**
  changes nothing (SafeGetAxisAlignedDistance folds every heading; the two direct callers pass first-quarter
  constants), as the bug-fix audit found.
- Found and fixed in src/core/Angles.cpp (commit 67139f7, the lead's): CreateSinTable under /fp:fast gave
  g_sinTable[255] = 65534, not 65535 (now `float_control(precise)`); GetAxisAlignedDistance reads 0 past the table in
  every build (option A, provisional, docs/features/DECISIONS.md), its products wrap through MulWrap. Verified
  against the original's arithmetic for every fraction of the last step (x86, x64 modern flags).
- /fp:precise costs nothing measurable in the sailing logic: MoveShip(0) + UpdateWorldShips take ~16 us a frame
  (48 ms for 3000 frames) under /fp:fast and under /fp:precise alike (3 runs each, within noise).
- rand(): where the random state is equal after every step the game code consumed the stream identically (the LCG
  state after N and M calls can only agree if N = M mod 2^32). Proven so per step: sailing (every frame, every build
  above, fixes off), monthly (every month), landbattle (every dump), worldgen (at the end). No per-caller counter
  was needed: no scenario's random state differs.
- Harness: build.py `--x64/--fast/--avx2/--bugfix/--modern`; per-file renames replace `/FORCE` for replaced
  functions (works under /GL); text regions load and write in the original's element size on x64; the crash handler
  names x64 calls through unresolved imports; `ORACLE_FIXES`.

## State (2026-11-13, night: the land battle to its end, the save round trip)

`run.py` scenarios now: worldgen, monthly (+ repairs, desertion, starving), landbattle (+ attack, concede, rout),
save (+ save.repairs). **20 seeds each, all identical**, as of this entry:

- **landbattle seeds 13 and 15** (open in the previous entry): a harness artefact, not a game difference. The test
  stubbed the land sounds, and PlayLandFigureDeathSound / PlayLandUnitFireSound ask the ground's height for the
  sound's position: one engine query fewer on our side, so the replay of the recorded answers slid by one and the next
  animation length came back 0. The land sounds are now linked (audio/LandBattleSounds.cpp), stubbed below that. No
  src/ change; 20 / 20.
- **Fire orders** (landbattle.attack): the original now also calls DrawLandBattle each frame (it is what fills the
  fire-target list); its writes into .data and the random state after it are recorded per frame and replayed on our
  side, which does not draw (README). The script orders fire whenever the selected unit has a target. Units fire and
  figures fall (the strike and death animations are in the record; in seeds 3 and 9, of the five compared, the attack run differs from
  the advance run from then on). On the way: `g_landFireTargets` is declared without a size, so the state table had
  left it out; unsized externs now take their definition's size (tools/oracle/state_globals.py), and build.py gives
  one that nothing defines zeroed storage of that size.
- **The end of a battle**: landbattle.concede (the Q key at frame 30: the defenders win, decided at frames 88..363)
  and landbattle.rout (the defenders' panic set to the rout level at frame 30: the party wins, frames 86..280), both
  run until decided and compare the final state (units: figures, panic, positions; outcome; camera; message state):
  20 / 20 each. What the caller does with the result (the town's sack, the crew's losses) is not in the scenario.
- **Save round trip** (save, save.repairs): the original's own SaveGame (1ee0, called on the game thread with a full
  path) of the career's start state, and with the repairs variant (a four-ship fleet, seven deliveries): our SaveGame
  of the same state is **byte-identical** (1,028,0xx bytes, 20 seeds each); our LoadSavedGame reading the original's
  file restores all 35 saved regions exactly. So no load/save data difference on the logic side; the x64 autosave
  crash the build worker sees is not in the save data.
- **Desktop**: one more guard: the original's single-instance check is answered "only one" at once (fdbe0, ret 4):
  with the user's pirates64.exe running, the original would otherwise restore and front that window, then quit.

Build tooling learned on the way: a variable whose class's inline constructor calls something not linked now gets
zeroed storage too (build.py), as the game's `g_app` in the save test.

## State (2026-11-13, evening: variants and the land battle)

Scenarios in `run.py --all`: worldgen, monthly, monthly.repairs, monthly.desertion, monthly.starving, landbattle.
20-seed result: see the end of this section.

**Monthly variants** (tools/oracle/variants.py): repairs (a damaged four-ship fleet, carpenter and sailmaker, seven
pending deliveries), desertion (a weary, poor crew that already complained, a fleet), starving (no food, a big crew,
a fleet). The original writes the edits into memory at the career start and dumps that as the start state. 20 seeds
x 24 months each: identical. They reach the branches the plain start did not: repairs (damage falls month by month),
self-resolving deliveries, the second lieutenant's complaint and the desertion (a fleet ship leaves; 476 message
boxes over 20 seeds), starvation (284), and MoveShip for the deserter (with the route search: g_pathCost and the
queues are compared). One difference showed on the way and was a harness artefact: our g_worldRate was 0 (not a
region), so the deserter did not move; the tests now load the original's whole .data image first (README, "The
state image").

**Land battle** (UpdateLandBattleSide stepped, README): the debugger sets the battle up in the original
(StartLandTurn, SetUpLandBattle, the troop placement screen answered with Escape), then 600 frames of
RunLandBattle's frame with scripted orders and clock; ground heights and animation lengths recorded and replayed.
Two real differences, both fixed in src/ after reading the listing:

1. **land/LandBattleScene.cpp RunLandUnitAI**: the heading and distance to the chosen target are taken from where
   the target was last seen (the original, 33445..334bd: `[edi + 0x86fee4]` / `+0x86fee8` = the target's lastSeenX /
   lastSeenY), not from its leader figure. Found with a hardware write watch on unit 18's targetDistance (seed 1,
   frame 270: the original wrote 5509, ours 5030). The destination a few lines on (destX / destY) is the figure's in
   both, as before.
2. **core/Angles.cpp GetAxisAlignedDistance** (non-BUGFIX branch): at the last step of a quarter turn the original
   interpolates towards the int past g_sinTable, which in its image is audio/AudioQueue.cpp's s_delayHistogram[0]
   (0 while no sound has played: true in every oracle run, the game runs with AudioSystem=0); the transcription read
   past its own table, whatever the linker put there (a figure off by one unit at seed 2 frame 44). Now it reads 0
   there. **Open for the lead**: with sound on, the original's value is the count of audio commands handled in the
   fastest bucket, so its last 1/256 of each quarter turn drifts during play. Faithful-with-sound would read that
   count (a dependency of core/Angles on the audio queue); the BUGFIX branch already uses 65535. The gate now shows
   +0x100 for it: a row in checks/known_different.tsv.

After both: seeds 1..6 identical for 600 frames, and engine replay has no argument mismatches. The data diff over
the 600 frames shows one write outside the regions, g_landMessage (text; its declaration has no size, so the C++
table cannot hold it).

Two more harness fixes on the way: OrderLandUnit reads Ctrl from the live keyboard (GetAsyncKeyState), so two runs
of the original differed when the user pressed it; both sides now see no key down (the original's import is answered
0 on the game thread; the test patches its own import). And GetAnimation takes the animation id in EAX (LTCG), not
on the stack (the replay check had compared the wrong argument).

**20 seeds x 600 frames: 18 identical.** Seeds 13 and 15 still differ (seed 13 from frame 394, seed 15 from about
frame 360), with equal random state and the same engine calls in the same order up to the divergence. Localised for
seed 13: frame 394, defender 17, figure 5, in UpdateLandBattleSide's firing cycle: the original takes the
"reloading" branch (38a0f..38a24: cycle < reload x 500, Shoot at aimTime - 1 = 1598), ours ends with the fight
animation at time 0, which only the `aimTime == 0` path gives; figureReload[5] is 72 on both sides before it (watched).
Not found by reading 38931..38cb0 against the source; next step: print aimTime / cycle / inMelee for that figure on
our side. Not fixed.

The firing itself is reached (units shoot and figures die: the record has the strike and death animations);
not reached: fire orders from the player (the fire-target list is filled by DrawLandBattle, not run) and the end of
the battle (outcome 0 after 600 frames for the seeds checked).

**Standing check now** (`run.py --all --seeds 20`): worldgen 20/20, monthly 20/20, monthly.repairs 20/20,
monthly.desertion 20/20, monthly.starving 20/20 (24 months each), landbattle 18/20 (600 frames). One full cycle
with fresh dumps: about 10 minutes (the original's runs: worldgen 2.5 s, monthly 4-5 s, land battle 6 s a seed).

## State (2026-11-13, afternoon)

`python tests/logic/run.py --all --seeds 20`: **ALL IDENTICAL**. worldgen: 20 seeds x 28 regions. monthly: 20
seeds x 24 months x 27 compared regions (ships, player, cities and stats, top pirates, missions, villain quests,
deliveries, the event log and its count, war and peace, the clock, the treasure fleet, food, the landmark log, map
quests, the city averages, the notice and the formatter's last text), with the random state equal after every month.
Time for that: original 115 s (34 runs), builds 13 s, our runs 5 s, compare 4 s. Run with poisoned `operator new`
(the default now).

A mutation (`rand() % 13 > i + 1` -> `>=` in OnNewMonth's top-pirate loop, through `--patch`) is caught in month 1
of every seed (g_cities, g_topPirates, g_eventLog, g_warPeace, random state): the comparison does see differences.

### Fixed in src/ (each read against the listing first)

1. sailing/WorldLocations.cpp InitializeWorld: the era / coast / shore loops over `MAJOR_CITY_COUNT` (bound 8610e8).
   worldgen 28 / 28 without any patch; the patch file is deleted.
2. core/TextFormat.h: `TextVariable() : values(NULL) {}`, where the original's inlined constructor zeroes it
   (f58f7..f58fe: name = the empty string, values = 0); kind stays unset as in the original.
3. core/AssetIndex: the constructor's parameters are (sourceDir, virtualRoot, dir, patterns, copyJob). The original
   (d4b00) passes its 3rd argument in EAX, Mount's guarded destination folder, and its 1st on the stack, Mount's
   unguarded source folder (Mount fc0b0: ScanArchives(EAX) only when non-empty, ScanArchives(stack 1) always,
   FileCopyJob(this, source = stack 1, destination = EAX, patterns = stack 2, root = ECX)). Mount and its callers
   (InitEngine's `AssetIndex("Assets", ...)`, MountAssetIndex) were right; only the constructor's forwarding was
   swapped. The tests check the index holds 10,000..40,000 entries (it holds about 16,000; it was 2.1 million).
4. core/String: `EmptyStringBlock g_emptyStringBlock` (header and terminator in one object), defined in String.cpp;
   `EmptyChars()` returns its characters; `g_emptysStr` / `g_emptyStr` are gone (String.h, String.cpp,
   StringTable.cpp, the comment in GameGlobals.h). g_remarkWriter was meanwhile defined in core/Remarks.cpp by its
   owner (default OutputRemarkToDebugger). The tests' stand-ins for both are removed.

Poisoning (0xCD from `operator new` in every allocation the transcribed code makes) exposed nothing further on these
two paths: both scenarios stay identical for 20 seeds. Gamebryo's own allocations (NiNew) are not poisoned.

### For the generator (tools/modern/gen_globals.py; not edited here)

- `g_emptysStr` / `g_emptyStr` no longer exist (core/String owns `g_emptyStringBlock`); GameGlobals.cpp has dropped
  them already.
- game/GameObjects.cpp constructs the audio objects (g_audioManager, g_audioSystem with an AudioQueue member and an
  AudioSettings::Reset): any headless program that links it needs audio/'s constructors; the tests stub them. A
  split (logic globals in one file, objects with engine / audio constructors in another, as GameGlobals / GameObjects
  nearly are) keeps tests linkable; `g_pedia` (Pedia) has no definition anywhere yet (the tests give it zeroed
  storage).
- The tests rely on every logic global the scenarios touch being in GameGlobals.cpp with the original's initial
  value; the "in" regions are compared with the original's at the entry as a check (worldgen: 5 of 7 equal; the two
  others, g_hudWidth / g_hudHeight, are set by WinMain at run time).

### Desktop safety (the user works on this machine)

The original runs off-screen and never activates, never changes the display mode or the keyboard state (README,
"Keeping the user's desktop alone"). Its own desktop is not possible: Direct3D 9 does not create a device there.
Verified per run: the device is windowed 800x600, the screen size and the foreground window are the same before and
after.

## 2026-11-13: scenario 2, the monthly update (OnNewMonth 60480)

Dump-in / dump-out: the original runs to the career's start (PlayCareer after its warm-up, 72474), dumps every
region, then the debugger calls OnNewMonth on the game thread 24 times (clock advanced a month before each; frame
built below the stack, return into int3 padding at 2c091, registers restored at the end). Forced: ShowMessageBox
(30190) returns 0 (the second lieutenant's complaint: 15 times in 24 months, every seed). Our side loads the same
start state (so world generation and the career set-up cannot cause a difference) and runs the transcribed
OnNewMonth with the same pins. The .data section is diffed around every month in the original: nothing outside the
regions changes.

Result: 24 / 24 months identical for 20 seeds. No transcription error found in OnNewMonth and what it reaches here:
SpawnTreasureFleet (each February), the crew complaint (message, no desertion: the start fleet is one ship), food,
repairs (no carpenter / sailmaker at the start), the three cities' favour, the top pirates' growth, the city
averages / goods / anger (CityEconomy), the cooldown flags, war and peace with its log events.

Not reached by this state, so not tested: the desertion branch (needs a fleet of two or more), deliveries that
resolve themselves (needs g_deliveryMissions), the carpenter / sailmaker repairs, the starving branch (food runs out
only with a fleet at sea for long), MoveShip of a deserter. A start state with those (a saved game loaded in the
original, or memory writes before the first month) is the way to reach them.

## 2026-11-13: scenario 1, world generation (InitializeWorld 6c8d0), end to end

The original side drives the GOG exe from WinMain to the main menu (two force-returns: PlayBikMovie, the
inactive-window wait), jumps from 2b825 to the new-game call of InitializeWorld(false) (2bdca), pins the random
state, dumps 28 regions before and after. The reconstruction side runs the transcribed InitializeWorld headless (x86,
installed MSVC, 18 `src/` files, Gamebryo 1.2.2's NiSystem / NiMain / NiAnimation, 8 stubs) from the original's
entry state. One cycle, three seeds, from clean: original 10.9 s, our build 7.1 s, our runs 0.2 s, compare 0.5 s
(19 s in all).

### Result, seeds 1, 2, 3 (identical picture for each)

- 24 of 28 regions identical; the random state after the scenario identical (seed 1: holdrand 1496842692 on both
  sides; 162,884 rand calls, 2 srand calls), so both sides drew the same numbers in the same count.
- Identical: g_cityStats (all 128 places: positions, kinds, nations, sizes, wealth, flags), g_cities,
  g_cityLocations, g_cityNames and g_locationNames (texts, gender, number), g_locationNamesUsed, g_heightMap,
  g_landDirsMap, g_mapQuests, g_oldEventLog (the named landmarks), g_topPirates (bases), the flags and the generator
  limits, and the 7 input regions.
- Different, one cluster, a real transcription error: g_mapFlags, g_featureMap, g_landCountMap at 3 cells each
  (x 140 y 40, x 256 y 256, x 444 y 50: places 44, 45, 46, the three fixed places after the major cities), and
  g_distFromLandMap at 335 cells around them (coast distances computed with those cells as land).
  **Cause**: src/sailing/WorldLocations.cpp InitializeWorld, the three loops at lines 322 (era test and city cells),
  343 (coast distances: cities and neighbours as land) and 357 (distance 1 next to the cities) run `i < CITY_COUNT`;
  the original runs them over the 44 major cities (6cd96..6ce0f, 6ce31..6ce8d, 6ceae..6cefc, all bounded by 8610e8 =
  &g_cityStats[44]). **Fix**: MAJOR_CITY_COUNT in those three loops. Proven: with that change
  (`tests/logic/patches/WorldLocations.majorcities.cpp`) all 28 regions are identical for all three seeds.
- Our initial values of the input regions (game/GameGlobals.cpp) against the original at the entry: 5 of 7; the
  two others, g_hudWidth / g_hudHeight (640 / 480), are set by WinMain at run time, not initial values. Expected.

### Found on the way (not world generation's regions; fixes for the lead, none applied in src/)

1. **core/TextFormat.cpp LoadTokens (f5870)**: `new TextVariable` leaves `values` uninitialised; the original's
   inlined constructor stores 0 there (f58f7..f58fe: name = the empty string, values = 0). TextVariable_AddValue then
   uses the garbage pointer: the test crashed in NiTArray<String>::Add on Text.INI. Fix: initialise `values` (a
   constructor, or `new TextVariable()`). The test hands out zeroed memory from operator new meanwhile
   (`ORACLE_POISON_NEW=1` turns that off to look for more of these).
2. **core/AssetIndex.cpp, AssetIndex::AssetIndex (d4b00) -> Mount (fc0b0)**: the original's constructor passes its
   third argument in EAX, the one Mount tests for NULL before ScanArchives, and its first argument on the stack, the
   one Mount scans unconditionally (traced in the running original: InitEngine's index scans "Assets" through the
   second ScanArchives call, returning to fc101). Ours has them the other way round, so InitEngine's
   `new AssetIndex("Assets", NULL, NULL, NULL, NULL)` scans Assets and then ScanArchives(NULL), which appends "\" to
   the empty path and **indexes the whole current drive** (2.1 million entries, 66 s in the test; in the modern game
   too, and any file on the drive can shadow an asset name). Fix: swap the two in the constructor's call of Mount or
   in Mount's parameter list (which names are right is for the core lane); the test passes "Assets" third meanwhile.
3. **g_emptysStr has no definition in src/**, and whoever defines it must put the empty string's characters right
   after it: `BasicString::EmptyChars()` is `&g_emptysStr + 1` (the original: header 4cacc8, characters 4cacd0). A
   plain `string g_emptysStr;` makes every empty String read whatever variable follows (the test saw garbage names).
   The test defines one object (header + zeroed characters) under its decorated name.
4. **g_remarkWriter has no definition in src/** (the original's default is OutputRemarkToDebugger, 3264d4); with
   NULL every remark crashes. The test sets it.
5. game/GameGlobals.cpp defines g_audioManager / g_audioSystem as objects: any program that links GameGlobals.cpp
   needs audio/'s constructors (AudioQueue, AudioSettings::Reset) and thereby Miles. The test stubs them.

### State of the tools (first version; superseded by "State" at the top)

- `build.py` copes with a moving tree (generated variable definitions, `/FORCE:UNRESOLVED`, constructors not linked
  -> zeroed storage). Renames reach `tests/logic` and `tools/oracle/regions.py` through `tests/logic/sync_names.py`
  (checks/rename/*.tsv). A `src/` file in the middle of an edit breaks the build until it compiles again (it
  happened three times today: GameGlobals.cpp's duplicate BURNING_SMOKE_LEVELS, CityQueries, String.cpp).

## Next scenarios

1. **The month with a richer start state**: write a fleet, deliveries, a carpenter / sailmaker and low food into
   the start state on both sides (memory writes in the original before the first call, the same values loaded on
   ours) to reach the branches listed above. Cheap: the machinery is all there.
2. **PassTime** (6b790): the month step inside the world step (MoveShip for every ship, SpawnCareerShip every tick):
   callable the same way (`PassTime(ticks)`, cdecl, one argument). Needs sailing/MoveShip's AI and the ship spawner
   headless (they link already for the monthly test) and MoveShip's drawing / sound calls stubbed.
3. **A land battle turn**: `UpdateLandBattleSide(side)` (land/LandBattleCombat.cpp) is a callable step. Blocker: a
   battle's state. RunLandBattle (land/LandBattleLoop) does the set-up and then runs its own input loop, so either
   call the set-up functions directly in the original (land/LandBattleSetup: which ones, and what they need from the
   scene, is the first thing to read) or break inside RunLandBattle after its set-up and call the step from there.
   Orders: the units' order fields written before each step on both sides. Layouts for the land units are in
   land/'s headers, not GameTypes.h: layouts.py reads one header list (add them).
4. **A ship battle step**: DoShipBattleCore (battle/ShipBattleCore.cpp) is one function with its frame loop inside,
   input polled in it and the drawing interleaved: no step to call. Either break per frame inside its loop in the
   original and compare against a headless run of the whole function with input and drawing stubbed (orders as
   forced input-function returns, the same on both sides), or split nothing and test the pieces it calls
   (BattleShipMotion's GetPointOfSailSpeed, the cannon hits) one by one.
5. **Save / load round trip**: game/SaveGame.cpp headless; save in one, load in the other, compare the regions.
