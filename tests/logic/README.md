# Logic tests: the transcribed game logic against the original exe

Two processes, compared by data (CLAUDE.md, "rebuild, do not swap"). The original GOG exe runs under a script-driven
debugger that takes it to the logic of a scenario, pins the random state and dumps the regions of the image the logic
writes; a headless test program runs our transcribed code from the original's state with the same random pins and
writes the same regions; a comparison reads both by the struct layouts of `src/game/GameTypes.h`.

Scenarios: **worldgen** (InitializeWorld), **monthly** (OnNewMonth, month after month, and three start-state
variants), **landbattle** (four scripts), **save** (the round trip) and **sailing** (the sailing loop's logic, frame
by frame, five scripts). Results, findings and the next scenarios: `checks/lanes/oracle.md`.

## Running

    python tests/logic/run.py --all [--seeds N]          # the standing check: every scenario, seeds 1..N (3)
    python tests/logic/run.py worldgen [seeds...]        # one scenario
    python tests/logic/run.py monthly 1 --months 24 -v   # -v prints every comparison in full

`run.py` dumps the original for the seeds that have no dump (`--redump` to force), builds the tests, runs them,
compares, prints a line per seed and the stages' times, and exits non-zero on any difference. The parts:

    python tools/oracle/dump.py worldgen 1 2 3           # the original side
    python tools/oracle/dump.py monthly 1 --months 24
    python tests/logic/build.py worldgen|monthly         # our side, x86, the installed MSVC
    python tools/oracle/compare.py <scenario> <seed> [--phase month05] [--max N]
    python tests/logic/sync_names.py [--dry-run]         # after a rename pass: checks/rename/*.tsv -> these files

Output: `build/oracle/<scenario>/<seed>/original/<phase>/` and `.../ours/<phase>/` (`<region>.bin`, `.strings` for
name tables, `manifest.json`), `run.json` per side (random state per phase, srand calls, forced returns).

A fix can be tried without touching `src/`: `--patch SRC=FILE` (run.py, build.py) compiles FILE in place of
`src/SRC` (output `ours-patched/`).

The modern build's ingredients, one at a time (build.py flags; run.py `--build <flag>`, repeatable): `--x64` (x64,
`/GL` + `/LTCG`), `--fast` (`/fp:fast /arch:AVX2`), `--avx2` (`/arch:AVX2` with `/fp:precise`), `--bugfix`
(PIRATES_BUGFIX), `--modern` (PIRATES_MODERN). The build folder and our side's output are named after them
(`build/oracle/logic/<test>-x64-fast-BUGFIX`, `.../ours-x64-fast-BUGFIX/`). With `--modern` the gameplay fixes are
off unless `ORACLE_FIXES=all` or `ORACLE_FIXES=<i>,<j>` (eGameplayFix indices). The tables the game computes at
start-up (the sine table) are computed by the test's own build after the state image is loaded, so a float model
that changes an entry shows.

Environment for the test exes: `ORACLE_TIMEOUT=<s>` (watchdog, default 60: prints where the main thread is),
`ORACLE_PROFILE=1` (a sampling profile at exit), `ORACLE_VERBOSE=1`, `ORACLE_REMARKS=1` (the game's remarks to
stderr), `ORACLE_ZERO_NEW=1` (operator new hands out zeroes; by default it fills with 0xCD, so that members the
transcription leaves uninitialised show). A crash names the caller of an undefined function.

## The files

- `tools/oracle/dbg.py`: the debugger (ctypes, Win32 debug API, WOW64 contexts; software breakpoints, register and
  memory access, force-return, calling a function on a thread, exports read from the debuggee). The debuggee is
  killed and reaped in a `finally` whatever happens.
- `tools/oracle/dump.py`: the original side; `tools/oracle/regions.py`: each scenario's regions (name, rva, type,
  count, role); `tools/oracle/layouts.py`: the struct layouts, read from `src/game/GameTypes.h` and checked against
  its `_check_size_` assertions; `tools/oracle/symbols.py`: name -> rva (the header's rva comments, checks/names,
  the database).
- `tools/oracle/compare.py`: per region, per element, the first differences by field name (map regions by cell x,
  y), the texts of name tables and text buffers, the random state.
- `tools/oracle/disasm.py`: capstone disassembly of the target (no Ghidra).
- `tests/logic/build.py`: compiles the test's files and the `src/` files it lists (every `core/` file), generates the
  region table from `regions.py`, links with `/FORCE:UNRESOLVED`, defines every variable still undefined
  (`decltype(x) x;`, or zeroed storage when its constructor is not linked), links again. `unresolved.txt`: the
  functions nobody defines; a call to one is reported by the crash handler.
- `tests/logic/oracle_rt.*`: msvcr71's rand / srand with the pins, region files, crash handler, watchdog, profiler,
  the poisoning operator new. `oracle_game.*`: InitEngine's asset index (with a plausibility check on its size) and
  text formatter, region loading. `worldgen.cpp`, `monthly.cpp` and their `stubs_*.cpp`.

## Keeping the user's desktop alone

The original runs on the user's machine while he works; a run must not change the display mode, take focus, move
anything, or touch the keyboard state. `dump.py`:

- breaks at `IDirect3D9::CreateDevice` (through `Direct3DCreate9`'s result) and records the presentation
  parameters; if they ask for full screen it forces `Windowed = TRUE` and a back buffer of at most 640x480. (The
  game asks for windowed 800x600: Config.ini says so.)
- returns at once from `ChangeDisplaySettings{A,W,ExA,ExW}`, `SendInput`, `keybd_event`, `SetKeyboardState`,
  `SetForegroundWindow`, `SetActiveWindow`, `BringWindowToTop`, `ClipCursor`, `SetCursorPos`, and the game's
  `SetNumLock`;
- creates top-level windows at (-32000, -32000) with `WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW` (no taskbar button),
  turns every showing `ShowWindow` into `SW_SHOWNOACTIVATE`, keeps `MoveWindow` / `SetWindowPos` off-screen and
  non-activating;
- answers the game's single-instance check (`CheckSingleInstance`, fdbe0) with "the only one" at once: with another
  Pirates! running (the user's own game, or our pirates64.exe, which shares the mutex name) the original would restore
  that window, bring it to the front and quit;
- answers `MessageBoxA` with OK (its text is logged: a box would wait for a click nobody can give);
- records the screen size and the foreground window before and after every seed and warns if either changed;
- does not start while the user's Pirates! runs (a `pirates64.exe` / `Pirates!.exe` / `pirates32.exe` whose image is
  outside `build/`, or under `build/msbuild/x64/Release`: the workers' harness runs under `build/` are exempt): it
  waits up to half an hour; and kills its own run at once if one starts meanwhile (result `stopped`).

A desktop of its own (`CreateDesktopW`, `STARTUPINFO.lpDesktop`) was tried first and does not work: Direct3D 9
cannot create a device there, and the game stops at "Unable to initialize DirectX" (`dbg.Debugger(desktop=...)`
keeps the option).

## The random state

msvcr71.dll keeps rand's state per thread (`_tiddata + 0x14`, `holdrand * 214013 + 2531011`, result bits 16..30).
Pinned on both sides the same way:

1. worldgen: the seed is written into the game thread's state at its first `rand` after `InitializeWorld`'s entry
   (a breakpoint in rand after its `_getptd` call, where EAX is the thread's `_tiddata`); monthly: the state is set
   to `seed * 1000 + 1` at the career's start (the `_tiddata` is known by then).
2. The k-th `srand` of the game thread inside the scenario gets `base + k + 1` instead of its argument.
   `InitializeWorld` reseeds from the clock twice (MarkRandomSettlement and MarkRandomMission).

The state is pinned rather than a recorded stream of rand results substituted: two breakpoint hits per scenario
instead of one debug event per rand call (about 165,000 per world), and a stream only lines up while both sides call
rand in the same order, which is the thing under test. The state after each phase is compared too: it says whether
both sides drew the same number of values.

The game's rand / srand are msvcr71.dll's, found through the import table (rand 2c0304, srand 2c0350). rand: 304
call sites in 93 functions (98 load the import into a register first); `rand1` (12950, `max > 0 ? rand() % max :
0`, 27 sites in 5 functions; inlined elsewhere). srand: GameApp::Create (`srand(GetTickCount())`),
MarkRandomSettlement, MarkRandomMission, CreateCrewmanModel (ten sites), CreateBartenderModel, BeginTownScene. Other
time sources: timeGetTime (84 sites in 42 functions, through GetElapsedTimeMs), QueryPerformanceCounter (2),
GetTickCount (4). Neither scenario reads the clock except through the srand calls above.

## Scenario worldgen: what is skipped and stubbed

Original: run directory `build/oracle/PiratesOracle` (a copy of the pinned exe, the GOG install's DLLs, junctions to
this repo's `Assets/` and the GOG install's `miles/` and `custom/`); settings in `My Documents\My Games\PiratesOracle`,
Config.ini written before every run (windowed 800x600, no sound, no intro). `PlayBikMovie` and `WaitWhileInactive`
return at once; at the main menu after `LoadGameModels` (2b825) EBX = 0 and EIP = 2bdca, the new-game branch, so the
menu and `StartNewCareer` (movies, intro tavern: name, nation, era, difficulty) are skipped and the new game has the
image's defaults (era 1660); the regions are dumped at `InitializeWorld`'s entry and after its return (2bdf9).

Ours: `InitializeWorld(false)` from the original's entry state. Stubs (`stubs_worldgen.cpp`): the sky dome's entity
(SetPosition / Update do nothing), `LandscapeManager::AddFeature` (counted), `DeleteFlatSpots` and
`UnloadTerrains` (PIRATES_BUGFIX only; nothing to delete or unload), `ProbeLand` / `GetGroundHeight` (exit:
only reached when piratemap*.dta are missing), `SceneModel::GetRoot` / `Clone`, `ShowNumberedNodes`, and the audio
objects' constructors.

## Scenario monthly: what is skipped and stubbed

Original: as worldgen up to `InitializeWorld`, which runs with the same seed pin (the same world as worldgen's
seed); then `PlayCareer(0)` runs its set-up and warm-up (InitializeGameData, the first OnNewMonth calls, the start
city, the flagship, ship spawning and movement without drawing until g_sailingFrameCount reaches 100, 10 for
Apprentice). At 72474, after the warm-up and
before the sailing loop, every region is dumped ("start"), the random state is pinned, and the debugger then calls
`OnNewMonth` (60480) on the game thread N times: `g_elapsedGameTicks += TICKS_PER_MONTH`, a call frame built below
the current stack with a return address in int3 padding (2c091), a breakpoint there, the regions dumped after each
month, the thread's registers restored at the end. `ShowMessageBox` (30190) returns 0 at once (counted: the second
lieutenant's complaint, 15 times in 24 months for seed 1). The whole `.data` section is compared before and after
each month, and every changed byte outside the scenario's regions is reported by label in `run.json`
("uncovered_writes"; empty now: the regions cover everything the month writes).

Ours (`monthly.cpp`): every region loaded from the original's "start" dump (the world, the fleet, the player, the
name tables), the same pin, the same month step. Stubs (`stubs_monthly.cpp`): `ShowMessageBox` (returns 0,
counted), `QueuePlaySound2D` (counted), the audio objects' constructors.

## Start-state variants (monthly.repairs, monthly.desertion, monthly.starving)

`tools/oracle/variants.py`: edits of the career's start state that reach the branches the plain start does not (a
damaged four-ship fleet with the carpenter and the sailmaker and seven pending deliveries; a weary, poor crew that
has complained once; a big crew with no food). The original side applies them to its start dump and writes the
edited regions into the game's memory before the first month, then dumps "start" again; our side loads that dump.
`python tools/oracle/variants.py monthly repairs` lists a variant's edits.

## The state image

The regions are what is compared; what the logic reads is more. Both sides of the monthly and land battle tests
start from the original's whole `.data` section (`start/_data.bin`): the test loads every plain-data global with a
known address from it (`tools/oracle/state_globals.py`: numbers, enums, pointer-free structs and arrays of them,
about 610; build.py generates the table into `oracle_state.cpp`), then the regions. Without it the monthly test
diverged in month 7 of a variant because g_worldRate was 0 on our side.

## Scenario landbattle: what is skipped, scripted and stubbed

Original: as monthly up to the career start; then, on the game thread, the debugger does what RunLandBattle does
before its loop: `StartLandTurn(0)` (side in EAX), `SetUpLandBattle(city)` (the first major city from `seed % 44`
that is shown and populated). SetUpLandBattle's troop placement screen (PlaceLandTroops) waits for a key: its
`GetInput("menu")` returns Escape (forced at 32587, "start the battle" with the troops where they stand). Then
"start" is dumped (and `_data.bin`), the random state pinned (`seed * 7919 + 17`), and RunLandBattle's frame is run
600 times without its drawing and input: combat-active cleared, `g_landTimeStep` = 30, UpdateLandBattleSide(0) and
(1), the turn / selection test and SelectNextLandUnit, the outcome test, then the scripted order: when it is the
party's turn and nothing is moving, `OrderLandUnit(playerSide, selected, direction)` with
`direction = (facing + (frame / 11) % 3 - 1) % 8` (mostly ahead, now and then a step to either side), and
`g_landFrame++`. The regions are dumped every 30 frames.

- The clock: GetElapsedTimeMs's start (a function static at 4ed618) is set to 0 and `timeGetTime` returns a
  scripted clock (1000 + 30 per frame) on the game thread, so the combat timers (g_landCombatResolveTime) run alike.
  Our side's `timeGetTime` is the same clock (winmm is not linked into the test).
- The engine's answers are recorded in the original, in call order, while the battle is stepped: the ground height
  under a point (`LandscapeManager::GetGroundHeight`, e7510: LTCG convention, the landscape in EDI, the first bool in
  AL, x, y, the second bool on the stack; the float from ST0) and the animations' lengths
  (`SceneModel::GetAnimation`, bc0d0). Our side replays them in the same order and checks the arguments
  (`engine_calls.txt`; a mismatch is counted in run.json).
- The keyboard: OrderLandUnit reads Ctrl with GetAsyncKeyState, the live keyboard of whoever sits at the machine;
  the original's import answers 0 on the game thread while the battle is stepped, and the test points its own
  import at a function returning 0 (`OracleReplaceImport`).
- Not done: DrawLandBattle (so `g_landFireTargets`, which it fills, stay as set up: the script orders no fire),
  sounds, the camera's mouse scrolling, the pause menu.

Ours (`landbattle.cpp`): the same frame with the transcribed functions. Stubs (`stubs_landbattle.cpp`): the two
replays, the clock, WorldToScreen and the DrawHudText* notes, the land sounds, QueuePlaySound2D, the ground decals'
SetCell (an object to write into), the audio objects' constructors.

**Drawing.** Each frame the original also calls DrawLandBattle (35260) at its place in RunLandBattle's frame: it
fills the list of targets the selected unit can fire at, moves the camera, and draws random numbers (the figures'
fidgets). Its engine queries are not recorded; what it changes in `.data` (diffed around the call) and the random
state after it are recorded per frame (`draw_writes.bin`), and our side, which does not draw, writes those bytes into
the globals the state table knows and sets the random state at the same point.

**The land sounds are linked** (audio/LandBattleSounds.cpp), not stubbed: a figure's sound position asks the ground's
height, one of the engine queries the replay must see in order (stubbing them shifted the replay: that was seeds 13
and 15). Below them QueuePlaySound2D / 3D, the audio system's IsInitialised (false) and the queue's Post are stubs.

**Scripts** (`landbattle.<script>`): `advance` (600 frames, the orders above); `attack` (600 frames; fire whenever the
selected unit has a target, else advance); `concede` (the Q key at frame 30: the defenders win once the outcome has
counted down past -1000); `rout` (every defender's panic at the rout level at frame 30: the party wins). The battle
scripts run until it is decided (at most 3000 frames) and dump the state at the end ("final"): outcome, casualties
(each unit's figures), positions. What follows a battle in the caller (the town's sack, the crew's losses on the
ship) is not part of the scenario: RunLandBattle returns {won, men} computed from the compared units.

`tools/oracle/dump.py` can also watch a word with a hardware breakpoint and log every write to it with the writer's
address (`run_landbattle(..., watch=(address, first frame, last frame))`): that is how the AI's targeting difference
was found.

## Scenario save: the round trip

Original: at the career start, the state is dumped, then the debugger calls the original's own `SaveGame(path, NULL,
false)` (1ee0, cdecl) on the game thread with a full path under `build/oracle/save/<seed>/original/` (no menu, no
overwrite question, no message). Ours (`save.cpp`): the same state loaded (state image and regions, the name tables
and the player's name with them), our `SaveGame` into `ours/`, byte-compared with the original's file; then every
saved region is cleared and our `LoadSavedGame` reads the ORIGINAL's file, and the regions it filled are compared with
the original's start state.

## Scenario sailing: the frame's logic, replayed around

`dump.py sailing[.left|.right|.sails|.cardinal] <seed> --frames N` runs the original's own sailing loop from the
career's start. The first frame's MoveShip(0) enters the home port; the town visit is skipped (VisitTown answers
"visited" at once, also for any port entered later), EnterPort backs the flagship out to sea, and the scenario starts
at the next loop top: the state is dumped (regions and the whole .data image) and the random state seeded. Pinned
from there: timeGetTime and QueryPerformanceCounter stand still within a frame and the frame's closing Sleep(2)
advances both by the time asked (every frame 32 ms), GetAsyncKeyState answers the script's keys.

Each frame is cut in three: segment A (the HUD, before MoveShip(0)), the logic (MoveShip(0), UpdateWorldShips),
segment B (drawing, sea life, the wind, the clock). A and B are recorded as their writes into .data and the random
state after them; inside the logic the calls into drawing, the terrain, the input mapping and two dialogs are
recorded with their writes and results (DrawMapShip, GetGroundHeight, IsSurfaceTypeAt, IsInputActive, GetInputAxis,
DrawWorldText, PlaceLandingParty, EnterPort; not nested); after the logic the whole .data is recorded as the
difference from the start image. Our side (`sailing.cpp`) loads the start image, replays A, runs the logic with those
calls replayed in order (a call out of order is counted as a record mismatch), writes the globals after the logic,
replays B. `tools/oracle/compare_sailing.py <seed> --script S [--side ours-x64-fast] [--track]` compares every
frame's globals (by name and field) and random state; `--track` prints the ships' position error over the frames.

Not tested by it: what A and B do (the wind and storms in SailingRender, the frame time), the town visit, the
terrain queries themselves. Scripts: calm (no keys), left / right (the rudder held from frame 1), sails (battle sails
at frame 60, full at 150), cardinal (the flagship's start heading set to east + 5: its north-south component falls in
the sine table's last step). FleetAndLandmarks.cpp's DrawMapShip and EnterPort are compiled under other names
(build.py `replaces`) so that the test's replays are the ones linked.

## Adding a scenario

Regions in `tools/oracle/regions.py` (names of globals; rvas and layouts are looked up); a `run_<scenario>` in
`dump.py` (where to break, what to force, when to dump; `Run` has the start-up and the pins; `Debugger.call` calls a
function on the game thread); a test in `build.py`'s TESTS with its `src/` files, and its main (load the original's
state, `OracleSeed`, call the logic, `OracleWriteRole`); a line in `run.py`'s `run_ours` / `phases`.
