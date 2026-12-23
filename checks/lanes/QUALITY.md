# The source-quality pass (read after STYLE.md)

The user looked at the transcribed code and called it "ghidra-flavoured pseudo-C++ slop with provisional names".
What he asked for, in his words: "I don't want proactive refactoring (i.e. splitting methods like Uncle Bob), but
I want proper names, structure and source quality. Proper constants, no unknown crap." This pass delivers that,
one group of directories per worker. Transcription is finished; the shared vocabulary (game/GameTypes.h,
game/GameGlobals.h: structs, flags, globals) was renamed tree-wide on 2026-11-13 from `checks/rename/shared.tsv`.

## What "done" means for your directories

1. **No placeholder names.** Zero hits in your directories for: `FUN_xxxxxxxx`, anything containing `Unk` / `unk`
   as a word part (`UnkPlaySound`, `g_unkFoo`, `m_unk1C`, `unk18`), `field_NN`, `unused` names that are not proven
   unused, `Unk00`-style virtual slots, `a1` / `a2` / `param`-style parameters, `v12` / `local`-style locals,
   `sub_` / `DAT_` / `LAB_`. Each gets a real name from what the code does with it: read every use (grep the tree),
   the lane handoffs (`checks/lanes/*.md`) and NOTES.md, which often already say what the thing is, and the game's
   own vocabulary: the ini files, string tables and CSVs under `unpacked/` (ini keys and UI strings are the
   developers' words). A comment that says what a thing is while its name says `Unknown` is the commonest case:
   the comment becomes the name. Something provably never read (written by a constructor / reset and nothing else
   anywhere in `src/`, and no read in the original's listing: check `build/prep/*/asm.txt`) is named `unusedNN` /
   `m_unusedNN`: that is a fact, and the only acceptable "unknown". A thin guess still gets a real name and a row
   in `checks/provisional_names.tsv`.
2. **Named constants.** A number that means something is a named constant or an enumerator: sizes of tables,
   counts, ids (sound scripts, animations, pictures, screens, key codes, message ids), distances and thresholds
   that recur, bit masks, sentinels (`-1` meaning none), time spans. Name them from the game's data where it names
   them (an animation's name in the .kfm, a sound's row in the audio CSVs, an ini key). File-local ones are
   `enum` / `static const` at the top of the file; ones other files share go in the owning header. Do NOT name
   every literal: arithmetic that is just arithmetic (`x / 2`, `* 100 /`, a loop from 0) stays. `switch` cases on
   an enum use the enumerators.
3. **Right types, so casts are rare.** A variable that holds a flags value is its flags type; an index into a
   table is an int and the table's element type is real; a handle is its handle type; `bool` where the code treats
   it as one (keep `char` / `int` width where the field's size is a layout fact). Remove casts that existed only
   because a type was wrong (`(eShipFlags)x`, `(int)&handle`, `(void*)callback`). Flags enums get `|`, `&`, `~`
   operators through the shared macro (see "Shared work"); do not cast at every use.
4. **One convention** (STYLE.md "Names"): types `PascalCase`; functions `PascalCase`; globals `g_name`; members
   `m_name` in classes with behaviour, plain names in plain data structs; file statics `s_name`; enumerators with
   their enum's prefix; locals and parameters `camelCase`. No `k`-prefixed leftovers, no lower-case struct names.
5. **Comments that help a reader of source.** Remove comments that narrate the reverse engineering (addresses,
   "the decompiler shows", "was FUN_...", "u053's name") unless the fact matters to someone maintaining the code;
   STYLE.md says no addresses in source. Keep and tidy comments that explain intent or a non-obvious original
   quirk. Fix comments the renames made false.
6. **Unchanged: function boundaries and behaviour.** No splitting or merging functions, no reordering of side
   effects, no "cleaning up" logic. `PIRATES_BUGFIX` / `PIRATES_MODERN` blocks stay as they are. This pass changes
   names, types, constants and comments only.

## How to rename

- **Check the Rider rename tool first**: `ToolSearch` with `select:mcp__rider__execute_tool`; if it loads, a
  semantic rename is `mcp__rider__execute_tool` with `rootFolder` = `D:/vault/pirates` and command
  `rename_refactoring --filePath "<solution-relative path of the declaring file>" --symbolName "<Name>" --newName
  "<NewName>" --preview true` (drop `--preview true` to apply; `TypeName.MemberName` for members). It resolves the
  symbol, so it is the right tool for anything not globally unique: fields (`flags`, `type`, `unk18` exist on
  several structs), members, methods, types whose name is also a word. It does not touch `checks/`: after a
  function or type rename, update the decorated symbol in `checks/claims/<File>.tsv` and the name column in
  `checks/names/*.tsv` rows for it (grep the old name there).
- **For globally unique names in bulk**, write rows into your own map `checks/rename/<lane>.tsv` (same format as
  `checks/rename/shared.tsv`: its header explains the columns) and apply with
  `python tools/quality/apply_renames.py --map checks/rename/<lane>.tsv` (`--dry-run` first: it reports collisions
  and unresolved sites, and it updates `checks/` too). It is idempotent.
- Local variables and parameters: plain Edit.
- A rename that reaches outside your directories is fine and expected (a function you own is called elsewhere):
  the tools above do it tree-wide. Do not hand-edit other workers' directories beyond what a rename does.

## Checks, before and after each file

- `python tools/gate/tucheck.py <file.cpp>`: record the verdict lines before you start a file; after, every
  function must have the same verdict or better. A rename cannot change generated code: if a verdict changes,
  you changed behaviour or a type's size / signedness: find it. (An `unsigned` / `signed` or width change IS a
  behaviour change: check the listing before changing a type's signedness.)
- `python tools/gate/buildcheck.py <header>` for every header you change (it compiles all includers).
- `python tools/modern/scan.py -p Win32 <file.cpp>`: the modern compiler must still accept it.
- Count with `grep -rhoE "FUN_00[0-9a-f]{6}|\b\w*Unk[A-Z0-9]\w*|\bunk[0-9A-F]+\b|field_[0-9A-Fa-f]+" <dir> | wc -l`
  before and after; your report gives both numbers per directory, and the after number is 0 or you say exactly
  which names remain and why.

## Shared work (one owner each; others use the result)

- **Flag operators and shared constants** (`checks/rename/README.md` has the to-do list with exact declarations:
  the flag-operator macro, the `*_None` sentinels, map size and coordinate scales, table sizes, angle constants,
  interface sizes, `FRAME_MS`): owned by the **game** worker; it lands them first thing and tells nobody: they
  simply appear in `game/GameTypes.h`, `core/Angles.h` etc. If you need one before it exists, check the README
  for its intended name and use that name; do not define your own copy.
- `checks/units.tsv`, `checks/lanes/*.md`, NOTES.md: not part of this pass (the lead trims them afterwards).

## Other workers in the tree right now

A build worker is making the modern build link (mechanical fixes anywhere); a gap-sweep worker is writing the last
scattered functions; a terrain worker owns `src/terrain/`; one quality worker per group of directories. Re-read a
file immediately before each edit; never write a whole file back from an earlier read.

## Report (short)

Per directory: placeholder count before / after; number of constants introduced; number of casts removed; what
remains and why; any place where naming a thing showed the transcription is WRONG (a field read as one thing in
one function and another elsewhere, a swapped argument): list those prominently: finding them is a bonus of this
pass, not a distraction.
