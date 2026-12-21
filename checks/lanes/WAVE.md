# Current wave: conditions (read after the worker rules; these override them where they differ)

Wave 3, 2026-11-13. Ten lanes, one unit each: town u004, sailing u047, battle u053, land u022, quest u032, ui u029,
menu u049, dance u010, scene u036, duel u012; and, launched a little later, audio u068, render u100, terrain u103,
pedia u087, sneak u061, input u017, platform u076 (files: `src/audio/AudioDefines`, `src/render/Wake`,
`src/terrain/LandscapeConfig`, `src/pedia/PediaIndex`, `src/sneak/SneakSupport`, `src/input/Input`,
`src/platform/MovieAndGamepad`). The first ten's files: `src/town/Tavern`, `src/sailing/MoveShip`,
`src/battle/BattleShipMotion`, `src/land/LandBattleCombat`, `src/quest/VillainQuests`, `src/ui/StatusScreen`,
`src/menu/NewGame`, `src/dance/DanceSupport`, `src/scene/PirateCaptainEncounter`, `src/duel/DuelSupport`.

**Since launch** (the lead keeps this current). Finished, now ordinary written files (fix them where they are
wrong, as the rules say) unless a later unit of the same lane has them in progress: u049 `menu/NewGame`, u036
`scene/PirateCaptainEncounter`, u022 `land/LandBattleCombat`, u019 `land/LandBattleSetup`, u087 `pedia/PediaIndex`,
u068 `audio/AudioDefines` + `audio/AudioManager`, u047 `sailing/MoveShip`, u004 `town/Tavern`, u010
`dance/DanceSupport` + `duel/DuelSetup`, u076 `platform/MovieAndGamepad`, u053 `battle/BattleShipMotion`, u029
`ui/StatusScreen` + `ui/MapScreen`, u100 `render/Wake`, u032 `quest/VillainQuests`, u103 `terrain/LandscapeConfig`,
u017 `input/Input`, u061 / u062 `sneak/SneakSupport` + `sneak/SneakDemo` + `render/CameraOrbit`.

In progress, and off limits with their lane's files (each lane's worker owns every `.cpp` of its lane's directory):
audio u071 `audio/AudioQueue`; sailing u046 `sailing/FleetAndLandmarks`; duel u011 `duel/Duel` (+ `duel/DuelSetup`);
menu u050 `menu/IntroScene`; scene u035 `scene/MaroonAndPrison`; land u020 `land/LandBattleScene`; pedia u090
`pedia/PediaWidgets`; dance u009 `dance/Dance`; town u005 `town/TownLeaders`; platform u094 `platform/WinMain`;
battle u055 `battle/ShipBattleCore`; ui u030 / u031 (`ui/MapScreen`, `ui/MapLabels`); render u101 / u102
(`render/Water`, `render/WaterSparkle`); quest u033 `quest/Missions`; terrain u104 `terrain/LandscapeTextures`;
sneak u063 (+ the sneak lane's files). u012 / u013 were not units (inside `Duel`).

**The goal is code that behaves the same, not code that matches (user, 2026-11-13).** The gate is a mistake
detector, not a score. Use its diff to find what is WRONG in your transcription: a call the original makes that
yours lacks, a different constant, a different global, a missing branch. Once the differences left are inlining,
loop shape, instruction encoding or which helper the compiler chose to expand, the function is finished: say
"open: inlining only" in one line and move on. Do not restructure code, add `noinline` / `forceinline`, keep two
forms of one constructor, or move bodies between files and headers to change a verdict; do not write per-function
explanations of open verdicts. Spend that time on the next function, and on what the gate cannot see: argument
order (especially register arguments), field meanings, the logic between calls.

**No placeholder names in what you write (user, 2026-11-13: "without the unmapped / provisional shit").** The tree
is to end with no `FUN_xxxxxxxx`, `Unk...`, `g_unk...`, `m_unk...`, `unkNN`, `field_NN` and no forwarders. So: do
not add any. A function you call gets a name for what it does, from its own code (read it: a minute in the
listing), not `FUN_`; a field or global gets a name from how it is used. Where you touch a line that has a
placeholder name and the code in front of you shows what the thing is, rename it across the tree. Something that
is provably never read (set by a constructor and nothing else) is named as that (`m_unused28`), which is a fact,
not a placeholder. A name you are not sure of still goes in `checks/provisional_names.tsv`, but as a real name.

**Standing points for every worker of this wave:**

- Bugs in the original are fixed under `#ifdef PIRATES_BUGFIX` with the original's behaviour in the `#else` and a
  dated NOTES.md entry (append with Edit, not a shell heredoc). Earlier workers kept listing real bugs as "left
  alone": out-of-bounds reads and writes, overwritten texts, loops that cannot end are bugs; tuning-like oddities
  are not. Your lane's handoff lists the candidates the previous worker left: settle them.
- A class or function nobody has declared is never a reason to stop: declare it in its owner's header
  (provisionally if need be, with a `checks/provisional_names.tsv` row) and carry on.
- A giant function is written as one function, in passes, with the handoff updated after each pass. If you run out
  of room: the file compiles, one `// TODO: not transcribed from X to Y` marker, the claim open, nothing faked.
- Unaligned "functions" in a corpus `functions.tsv` (start not a multiple of 16) are pieces of the function before
  them that Ghidra cut off: one function. If `asm.txt` has a part headed "not in the decompiler's body", `decomp.c`
  lacks those switch cases: write them from the listing.
- Do not run Ghidra-based tools (`decomp.py`, `prep.py`); use the corpus and capstone. Do not run git commands that
  change the index. Do not rerun the gate after every block.
- The engine's differences from the SDK are listed in `docs/engine_changes.md` (the added scene-object virtual is
  slot 19, +0x4c, after `UpdateDownwardPass`; db0a0 is `NiAVObject::UpdateWorldData`).

**The core consolidation has finished (2026-11-13).** Nothing under `src/core/` or `src/game/` is off limits any
more: they are ordinary written files, fixed where they are wrong like any other (small, targeted edits: sixteen
workers share them). What that changes for you:

- **Move your "For <file> (after consolidation)" blocks to where they belong** before you finish: globals into
  `game/GameGlobals.h` (with the rva comment, as the rows there have it; grep the address first: the consolidation
  added many, and if the address is already there under another name, use that name or rename it across the tree
  when yours is the better evidenced one), field corrections into `game/GameTypes.h`, prototypes into the owning
  unit's header. Do the same for the blocks earlier workers of your lane left in its headers. Then delete the block.
- The core model as it is now: `checks/lanes/core.md`, section "2026-11-13: consolidation". `String` members are
  real members with an inline `operator=`; the empty string is one object; `WaitCursor` is inline; `CsvTable` has
  inline `Get` / `GetInt`; screen push / pop and `MAP_HEIGHT` are in `game/GameState.h`; `rand1` is the one
  random-below-n; HUD alignment is `HUD_ALIGN_*` in `render/HudDraw.h`; `stringp` is `{gender, plural, String text}`;
  the text formatter is `g_struct1.SetText(fmt, ...)` / `AppendText`.
- Drop forwarders (`TODO(handoff)`) of yours whose callers you can now update.
- What stays off limits: the `.cpp` files of other lanes' units in progress (list above).
