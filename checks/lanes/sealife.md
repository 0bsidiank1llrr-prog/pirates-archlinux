# Lane: sealife (handoff)

## u067 sailing/SeaLife, u135 (engine), the static initialisers: 2026-11-13

State of u067: 12 functions claimed (`checks/claims/SeaLife.tsv`): 2 identical, 8 match, 2 open; none unwritten.
- identical: ReleaseSeaLife (96370), SeaCreature's deleting destructor (97cd0, which Ghidra had missed).
- match: UpdateSeaLife (96410), SeaDolphin constructor / deleting destructor / Start (96650, 96720, 96770), SeaGull
  constructor / deleting destructor / Start / Update (97430, 974c0, 97510, 975a0).
- open, read and explained:
  - SeaLifeList::Remove (963a0): the original addresses the list's globals directly (whole-program optimisation made
    `this` the constant g_seaLife; the creature comes in EDI); ours is an ordinary member through ECX.
  - SeaDolphin::Update (96820): the NiPoint3 operators are inlined at different sites (the original calls
    operator+= out of line in the swim state and inlines the rest; ours calls operator- for the separation and
    operator+= in the surface state). Every call, branch, constant and store was read against the asm.
- not claimed: 97420 (a lone `ret` the linker folded for SeaCreature's empty virtuals and ~30 engine functions:
  names row only).

What the unit is: the dolphins and gulls (parrot.kfm) about the flagship on the world map, spawned from the Ini.ini
settings g_maxDolphins ... g_gullsEndAt (platform/WinMain reads them). A small class hierarchy without RTTI
(SeaCreature, SeaDolphin, SeaGull; vtables 30ab18 / 30ab28 / 30ab38) kept in g_seaLife, a singly linked list with an
empty head node. The state numbers are the animations drawn. It is a second dolphin system beside sailing/Dolphins
(u039's UpdateDolphins, 5a160).

Edges: the unit is 96370..97cef. Inside it, 97ca0 (NiPoint3::operator+) and 97cf0 (NiPoint3::Cross) are engine
copies called from engine code (names rows). Its tail 97d30..983ef is the audio manager's (claimed in
audio/AudioManager, untouched).

u135 render/EngineTail (12 functions): no game code, nothing transcribed, names rows in `checks/names/u135.tsv`:
133b70 MSS_auto_cleanup (mss.lib: `atexit(AIL_shutdown)`, called through mss.h's AIL_startup macro); NiAVObject
members the libmatch did not pair because of the added slot: 133d10 Update, 133d50 AttachParent, 133e70 CullShow,
1340b0 UpdateDownwardPass (also slot 19, UpdateDownwardPassVisible), 1340e0 UpdateSelectedDownwardPass, 134120
UpdateRigidDownwardPass, 134130 UpdateProperties, 134350 UpdateEffects, 134a70 the deleting destructor; 135350 /
135370 the pointer-list base / NiTPointerList deleting destructors (vtables 2c07c8 / 2c07d4). render/EngineTail.h
(provisional, used by game/CityEconomy only) is deleted; units.tsv says so in a comment (tools/plan/headers.py would
seed it again if rerun).

Changes outside the unit (buildcheck run on sailing/SeaLife.h and audio/AudioManager.h: the failures it shows are
ui/FxWidgets (g_pFxWidgetLibrary), MessageBoxSceneFn in GameState.cpp and FUN_004bed70 in MaroonAndPrison.cpp, other
lanes' edits in flight, none from these):
- audio/AudioManager.h: the AudioManager start / stop forwarders FUN_00497fd0 / FUN_00498260 (moved from SeaLife.h,
  now forwarding to AudioManager::Init / Shutdown).
- game/GameGlobals.h, Sailing section: g_seaLifeSplashModel (4cdbd8, fx_dolphin_splash.nif, loaded by u016's
  loader; ShipWakeFx.h is the world lane's in-progress header, so it went here).
- game/CityEconomy.cpp: DestroyWorldScene calls ReleaseSeaLife; the cutscene stage calls
  `GetRoot()->UpdateEffects()` (was FUN_00534350); the EngineTail include is gone.
- checks/layout/SeaLife.cpp (offsets and sizes), checks/names/u067.tsv, u135.tsv, provisional_names rows.

Forwarders left: audio/AudioManager.h's FUN_00497fd0 / FUN_00498260 for platform/WinMain.cpp and
sailing/SailingLoop.cpp (both in progress): replace with `g_audioManager.Init()` / `.Shutdown()` and delete them.

PIRATES_BUGFIX (NOTES.md 2026-11-13, sealife lane): SeaDolphin::Start leaves m_splashStartMs uninitialised and
Update draws a splash whenever it is non-zero: Start sets it to 0.
Left alone (NOTES): Remove reads past the list end for a creature not in it (unreachable); ReleaseSeaLife frees only
the nodes (at exit); the gull's m_heading is never read; leap 21 does not move.

Static initialiser table (`checks/static_init.tsv`): all 466 entries done, automatically (scripts in
build/tmp/sealife/: initscan.py, objinit.py, annotate.py; rerun them after more files are written to refresh the
"defined in src" and "our initialiser" columns). 241 library entries, then 225 from the game's objects: 163 game
globals, 54 engine header statics repeated per file (animation key loaders, NiRTTI), 8 not identified. What it shows:
the construction order of the game's globals (link order of the game's files); and that most SceneModel globals
were arrays in the original (SceneModel[46] at 4cba18, [68] at 4d1058, [66] at 4d4358, [32] at 4dc980, ...), each
built by one loop, of which our headers declare slices; g_landmarkModels has 32 elements, not 31. Rows were spot-read,
not all read by hand; the "defined in src" column comes from a regex over src/*.cpp.

Names I am unsure of: in checks/provisional_names.tsv (the class names, OnRemove, the state names, ReleaseSeaLife,
s_flagshipForward / Side, g_seaLifeSplashModel).

Next: nothing left in u067. For the lead: decide whether the SceneModel arrays become arrays in our headers (code that
indexes past one of our slices into the next, as the original may, only works with the original's layout); the
4e9fec duplicate in GameGlobals.h (g_pUnkWorldRoot / g_spUnkWorldRoot, as the file says) is still open.
