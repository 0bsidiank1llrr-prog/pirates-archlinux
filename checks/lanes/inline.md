# Inline-visibility pass, 2026-11-13

A cross-cutting pass, not a unit: put the bodies of small helpers where the gate's single-file compile inlines them
as the original's whole-program compile did, and the reverse; plus three gate fixes. Measured by gateall before and
after each change. Seventeen workers edited the tree at the same time (between 10 and 50 files did not compile at
any one run), so each change was judged by the functions whose debt names the helper, not by the tree's totals.
Tools for the measurement (scratch, not part of the tree): `build/tmp/inline/` (`tally.py` counts `+X` / `-X` over
open functions, `callers.py` lists the original's callers of an rva with their verdicts and the open functions that
inline it, `cmp.py` / `attrib.py` compare two `results/gate` snapshots).

How to decide a helper: `callers.py <rva>` gives the original's out-of-line call sites against the open functions
that have it inlined. Move the body when the inlined sites outnumber the called ones (the called ones are usually
large functions where LTCG declined; most are open for other reasons anyway).

## Moved (helper: where; debt items removed; functions that changed verdict)

| helper | now | `+X` removed from | verdicts |
| --- | --- | --- | --- |
| GetRoughDistanceFromComponents | inline, game/ShipSpawn.h | 26 functions | 15 (13 to match, 2 to inlined) |
| rand1 | inline, game/ShipSpawn.h | 14 | 5 |
| Sign | inline, game/ShipSpawn.h | 6 | 2 |
| GetElapsedTimeMs | ONE inline with its local static, game/GameGlobals.h | 6 | 1 |
| MeasureTextScaled, GetHudTextHeight | written (from u078's asm) inline in render/HudDraw.h | 8, 5 | 1 (the rest have other debt) |
| AudioManager::Pause / Resume | inline in the class, audio/AudioManager.h | 6, 6 | 5 (WinMain's four activate / session handlers, PauseMenu) |
| AudioManager::PlayMusicIfIdle | inline after the class, audio/AudioManager.h | 4 | 2 (DrawPrisonScene, PlayPrisonIntro) |
| String::GetBuffer / ReleaseBuffer | inline in core/String.h; GetBuffer uses `SetLengthInline` | 6, 8 | 6 |
| String::Clear | inline; Assign / AssignSub call `ClearOutOfLine` (noinline) | 18 | 14 (inlined to match) |
| GetRoughDistanceBetweenCities | inline in town/TownGossip.h, via GetRoughDistanceFromComponents | 4 | 2 |
| SetBackgroundColor | inline in render/Renderer.h | 5 | 1 |
| AddClickRegion | `__forceinline` (cl declined it in Pedia::AddNavigationButtons) | 1 | 1 |

About 55 functions changed verdict from these, none for the worse that survived a re-run (two WinMain functions
went open in one run, from a mid-edit of WinMain.cpp, and are match again).

Notes per helper:

- GetElapsedTimeMs: input/Input.cpp's out-of-line copy and the GameGlobals `GetElapsedMs` (with the static and guard
  as two globals) were one original function (2c4b0). Now one inline in game/GameGlobals.h with
  `static DWORD s_startTime`; Input.h includes GameGlobals.h. `g_lastSystemTicksMs` /
  `g_bLastSystemTicksMsInitialized` are gone from GameGlobals.h (u017's names rows map the static and its guard to
  4ed618 / 4ed61c). platform/MovieAndGamepad.cpp's file-static copy (GetMovieClockMs) is replaced by the call.
  **Forwarder left**: `GetElapsedMs()` in GameGlobals.h, `TODO(handoff)` for land/LandBattleCombat.cpp,
  land/LandBattleScene.cpp and duel/Duel.cpp (in progress when this ran).
- MeasureTextScaled (aef70) / GetHudTextHeight (aefd0): nobody had written them (render/HudDraw is still
  provisional); the bodies are transcribed from build/prep/u078/asm.txt, unclaimed until u078 is written (an inline
  in a header is emitted in any file that calls it, so the claim can go in HudDraw.tsv then).
- String::GetBuffer: the original's GetBuffer (f3050) has SetLength inlined in it, and where it is inlined its
  callers call Reallocate directly. SetLength itself is out of line at 92 of its 98 call sites, so its body is now the
  `__forceinline SetLengthInline` that both SetLength (String.cpp) and GetBuffer use.
- String::Clear: 66 out-of-line call sites in the original against 37 open functions that inline it. The out-of-line
  ones are almost all the Clear inside an inlined operator= (Assign); direct calls are inlined. Making Clear plain
  inline made cl stop inlining operator= at several callers (27 functions worse); so Assign and AssignSub call
  `ClearOutOfLine()` (noinline, the same function: checks/names/core.tsv maps it to 12f90 / f3e10) and Clear is
  inline for direct callers. Net: 14 better, 0 worse.
- Pause / Resume / PlayMusicIfIdle are in the audio lane's files: bodies cut and pasted only. The audio lane is
  rewriting the call layer (audio/GameAudio.h) with the same aim; the rest of its inline work is theirs.

## Tried and not kept

- `__forceinline ~BasicString`: the original inlines the destructor at most sites but cl declines at some (Pedia's
  DrawNavigationLabel); forcing it: 2 better, 2 worse plus new `+0xfffffff8` debt. Reverted.
- `~BasicString() { Free(); }` (the original's out-of-line ~String 12c90 has Free's body, and several callers call
  Free where ours calls ~String): about 100 functions worse. Reverted.
- `__forceinline` String::operator=(const String&): 7 better (the implicit copy assignments and a few Pedia
  functions), 13 worse. Reverted; the ones it would fix are in known_different.tsv.

## Not moved (the original calls them out of line at most sites)

PlayMenuSound (22 called / 9 inlined), TurnOffWorldLights (20 / 4), TurnOnWorldLights (9 / 4), RestoreWorldLights
(8 / 0), AssetStream::Close (19 / 1), GetInput (9 / 12, but inlining it needs NiTStringMap and sprintf in Input.h for
little: the inlining sites are open for other reasons), CsvTable::Get (already inline), GetD3DDevice (already
inline, render lane), WaitCursor (already inline), GetCityAtPosition, FindActivePirateHunter, IsSpecialDuelAnim,
AssetStream::Read / Seek (one to three sites each, mixed). SceneModel's members: left to the scenemodel lane; the Fx
widgets (FxScrollbar::SetStepCount): left to the ui lane. PauseMenu::Run and PediaStyle::operator= no longer show as
`-` debt anywhere.

## known_different.tsv (category inlined)

SaveSlotInfo::operator=, PediaStyle::operator=, GetPediaFileName, ParseColour: open only because the original
inlines String::operator=(const String&) there and cl will not without `__forceinline` (which loses 13 others).
StringCacheSlot's constructor: the original inlines the String copy constructor, which stays noinline for the 31
functions it fixed (u069).

## Gate (tools/gate/tucheck.py)

- CRT thunks: ours keyed a call to `__CIfmod` (resolved to the thunk's address) by address, the original by the
  import's name: `-CIfmod +CIfmod`. A callee whose name on record is a DLL import is now keyed by name on both
  sides. Also fixed `-CxxThrowException +CxxThrowException`.
- Constants: the original's side dropped every immediate of an instruction that also addressed a global (absolute
  field addresses there), ours only when relocated; `or [g + x], 0x1000` against `or [reg + 0x20], 0x1000` showed
  as `+0x1000`. Both sides now count an immediate unless the immediate itself is an address.
- Jump tables: ours disassembled the table and the index bytes after the code as instructions (`+0x5050505`
  constants); the code now stops at the first table its own labels point to and the table becomes T / R tokens as
  fnmap makes them for the original.
- Claimed inline functions: a claimed function inline in a header that nothing in its owner's file calls has no
  out-of-line copy there (Sign, Pause / Resume). tucheck now compiles the file once more with a global holding each
  missing claimed function's address (`build/gate/<file>.keep.cpp`) and takes those functions from that object
  (constructors and destructors excepted). So a claim stays in the owner's claims file when its body moves to a
  header.
- Before / after on one tree (gateall with the old and the new tucheck back to back): 24 functions better
  (19 to match, 5 to inlined), none worse, no debt item added anywhere.

## For the lead

- Proposed, not done: a transitive `inlined` verdict. Most remaining "inlining" opens are `-Y +X` where the
  original inlined X and so calls X's callee Y directly (`-AudioCommand copy -AudioQueue::Post +PlaySound2D`,
  `-Reallocate +SetLength`, ...). The gate could take `-Y` as explained when Y is a callee of X in the original's
  call graph (build/gog/ghidra/facts/calls.tsv). It would turn a large share of the open list into `inlined`
  without source changes; it is a policy change, so it is yours to decide.
- The String core is where most of the remaining inlining debt is (`string_setLength`, `memmove`, `string_resize`,
  `string_setS`): LTCG inlined operator= / SetLength per call site, and no header arrangement gets both sides; each
  of the experiments above lost about as much as it gained.
