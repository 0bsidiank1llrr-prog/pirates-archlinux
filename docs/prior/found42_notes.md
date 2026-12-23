# found42 (nicolas-found42/sid-meiers-pirates): notes for import

Mined read-only from `artifacts/prior/nicolas-found42__sid-meiers-pirates` (HEAD `3a3c634`). All paths below are relative to that repo unless marked "ours". Their image is **our `gog` target**: same SHA-256 `6e88b90e…7c9`, 3,323,288 bytes (`findings/2026-11-08-target-identification.md:28`, checked against `artifacts/target/gog/Pirates!.exe`). Every address in the output files is a gog VA.

The ignored `analysis/` tree (the Ghidra pseudocode corpus, the REA bundle, the team dossiers and triage JSON, the units census) is **not in the copy**. Every "evidence" path that starts with `analysis/` is unavailable.

## Output files

| File | Rows | Content |
|---|---:|---|
| `found42_vtables.json` | 562 | Their whole vtable map, plus our GetRTTI cross-check (`rtti_*` keys; these are ours, not theirs) |
| `found42_classes.json` | 562 | Every struct from the 57 headers (51 named + 6 regional files holding 511 `Class_<va>` structs), 1,188 fields |
| `found42.tsv` | 4,004 | 562 vtable, 3,253 func, 180 code, 6 data, 3 string |
| `found42_units.tsv` | 485 | 8 bands, 8 subsystem ranges, 469 generated harness units. **None of them is a translation-unit boundary** (see C.4) |

Vtables by `where`: **engine 401, game 139, mixed 22**. The rule: take the union of slot targets and storing functions, drop the 85 "filler" targets that occur in 10 or more vtables (`ret`, `ret 4`, `xor eax,eax; ret`, `_purecall` and similar), then count the fraction below VA 0x534410. A fraction of 0.8 or more is game, 0.2 or less is engine, anything between is mixed. `game_fraction` is stored on each record.

## C. What the findings establish

### C.1 Image identity (`findings/2026-11-08-target-identification.md`)
- PE32 i386 GUI, base 0x400000, entry 0x5f09ac, `.text` 0x401000–0x6c0000 (raw 2,879,488), `.rdata` 0x6c0000, `.data` 0x717000 (raw 69,632, virtual 1,929,744, so about 1.86 MB of BSS), `.rsrc` 0x8ef000, linker 7.10, PE timestamp 2007-02-16 22:13:27 UTC, version 1.0.2.0 build 30927 (:41-58).
- CodeView RSDS, GUID `1f2eb43b-699e-4f99-b761-08b9a02f75cf`, age 5, PDB path `d:\projects\archive\PiratesPC\Pirates\Release\Pirates!.pdb` (:62-66). This differs from the retail05 path in our CLAUDE.md (`c:\Projects\branches\piratespcpatch\…`).
- Rich header: the dominant build is 3077. Other builds present: 3052, 2179, 2067, 4035, 8444, 9178, 9210 (:72). **They did not count objects per build and did not notice the LTCG (`/GL`) entries.**
- Imports: 348 from 13 DLLs. msvcr71 113, kernel32 87, mss32 71, user32 33, binkw32 10, winmm 8, advapi32 6, msvcp71 5, ole32 4, version 3, shell32 3, oleaut32 3 (by ordinal), gdi32 2. There is **no d3d9.dll and no dinput8.dll import**: D3D9 is loaded dynamically and input goes through Win32 messages plus `joyGetPosEx` (:76-94).
- Gamebryo identification comes from the strings `NiMain/NiAnimation/NiCollision/NiDX9 Gamebryo Version 10.1.0.0`, plus `NiDX9Renderer`, `NiD3DXEffectShaderLib` and others (:98-107). The D3DX9 shader compiler banner `5.04.00.2904` is in band 8 (`findings/2026-11-08-team-decompilation.md:54`).
- Only four `.?AV` strings exist: type_info 0x7187e8, exception 0x727110, logic_error 0x727128, length_error 0x727148 (`experiments/2026-11-08-source-reconstruction/out/classes/REPORT.md:10`). ATL is present (`CSimpleArray`, `CAtlBaseModule`). There are 179 EH funclets: 12 `Catch@`, 167 `Unwind@` (target-identification:109).
- Ghidra 12.2 inventory: 8,181 internal functions, 341 externals, 8,099 placeholders, 140 thunks, 179 EH funclets, 7,862 "matchable", span median 128 and max 40,256 (FUN_0041b1d0) (:113-134). **Spans are next-entry deltas**, not Ghidra body sizes (:134). `reconstruction/decompilation-index.json` does carry Ghidra's real body `ranges` per function, including the non-contiguous chunks.
- External RE notes (wine-assembly.berrry.app): graphics init at 0x4d2950, device setup at 0x500080, caps check at 0x5c0963 (:139).

### C.2 Compiler, flags, calling conventions
- Toolchain: `cl` 13.10.3077 and `link` 7.10.3077 from the archive.org item `visual-studio-2003-unpacked` (`VisualStudio2003.zip`, MD5 `d042ad27f42814691dedde8613b24f8d`), extracted by HTTP Range reads of single members. It runs under Mach9 Wine/FEX on macOS arm64. Binary hashes are listed (`findings/2026-11-08-compiler-availability.md:25-41`, :74-92). `mspdb71.dll` has to be staged next to `cl.exe` (:112-125).
- **The only flags proven are `/O2`, and only for the 6 PASS functions** (`findings/2026-11-08-first-match.md:8-61`, `build/progress-census.json`):
  - 0x547610, 0x54a9f0 and 0x5366b0 (hand-written units, engine range);
  - 0x497420 (`ret`), 0x4ae720 (a 24-byte global stack pop, game range) and 0x6bf6e0 (`ret`), from generated units.
  - **0x4ae720 is the only non-trivial game-side byte match.**
- Calling convention: the `__thiscall` keyword is rejected by this cl (`error C4234`), so thiscall has to come from a real member function. The return type matters: returning `this` produces the shipped `mov eax,ecx` (first-match:101-105).
- Flag sets in `docs/METHOD.md:53-66` (/O1 /O2 /Ox, /GR-, /EHsc, /G6 /G7, /GS) are hypotheses only. They state that `/GL` "cannot be reproduced object-by-object" (METHOD:64, :88), but **never test whether the image is /GL**.
- Census: 469 units (3 hand-written, 466 generated). Unit status: 4 pass, 23 mixed, 434 error. Functions: **6 PASS, 119 FAIL**, the rest unverified (`build/progress-census.json` totals; `PROJECT.md` State). The dominant errors are the file-level C++ compile of Ghidra-flavoured candidates. The CRT helpers `__aullshr`, `__allmul` and `__allshl` FAIL because they are hand-written asm (`findings/2026-11-09-units-pipeline.md:43-55`).

### C.3 Harness ("VA→obj relocation", "census", "unit generation")
- `tools/match.py` compiles a unit, parses the COFF, and derives each object section's base VA from a declared function address (all claims in one section must agree). It applies DIR32, DIR32NB, REL32, REL32_1..5, SECREL, SECTION and ABSOLUTE relocations against the declared and external address maps, trims trailing CC/90/00 padding, and byte-compares (`findings/2026-11-08-matching-harness.md:35-47`). Data bytes are not compared, and there is no /GL support (:81-88).
- The "VA→obj relocation fixes" of commit 3a3c634 are two COFF parser fixes (`findings/2026-11-09-units-pipeline.md:17-24`):
  - `IMAGE_SCN_LNK_NRELOC_OVFL` sections carry the real relocation count in the first relocation's symbol-index field;
  - relocation symbol indices are physical record indices, aux records included.
- Unit generation (`tools/gen_units.py`) turns each candidate .cpp into a `gen_<wave>` unit:
  - it maps the `// 0xADDR` headers to the definitions that follow them;
  - it declares undefined `FUN_` and `DAT_` externs by the address in their names;
  - it binds Win32 calls through their `__imp__` IAT slots;
  - it compiles against `build/shim/vc71shim.h`, generated from the import table by `tools/gen_win32_shim.py`, because VC7.1 has no `<cstdint>` and no SDK headers in their install (units-pipeline:15-41).
- "Census" means `tools/compare_census.py`, which runs `match.py compare` per unit and pins the SHA-256 of the units, functions and image (`findings/2026-11-09-progress-tracker.md:60-69`).

### C.4 Bands and translation units
- **There is no TU or object-boundary data anywhere in the repo.**
- The eight "bands" are equal-count slices of 1,023 inventory functions each (`findings/2026-11-08-team-decompilation.md:7`, table :27-39), labelled by string triage. The labels are explicitly not subsystem proof (:39).
- `src/game|engine|crt` routing reuses those bands (`src/README.md:45-48`, `tools/merge_reconstruction.py:29-40`).
- The generated harness units are agent batches of about 20 functions in queue order (`tools/plan_mass_reconstruction.py`, `BATCH_SIZE = 20`).
- I recorded all three in `found42_units.tsv` with these caveats, for completeness only.
- Their subsystem map (team-decompilation:45-54) has low to medium confidence and is coarse.

### C.5 Vtable and class derivation (`experiments/2026-11-08-source-reconstruction/out/classes/REPORT.md`)
- Vtables were found from `*in_ECX = &PTR_FUN_…` stores in the Ghidra corpus: 564 distinct addresses at 932 store sites. Two "dispatch quad" tables (0x6dde4c, 0x6ddfe0) were dropped, leaving 562 (:8, :12).
- Slots are runs of `.text` dwords from the stored address, split where another stored address falls inside the run. 316 tables are bounded that way; the other 246 are unbounded and may be concatenations (:9, :13).
- `base_candidate` (149 tables) means 60% or more of the non-slot-0 entries are equal, with at least 3 matching. It is slot sharing, not proven inheritance (:21).
- Class names: 32 `Ni*` names plus 19 other strings found adjacent to the vtable bytes (:11, :19). The other 511 are synthetic.
- Fields are the union of the `in_ECX[n]` dword indices seen in each class's storer functions. All are typed `unsigned int`, and padding was inserted by `tools/fix_class_headers.py`. The "1,188 field offsets check clean" claim (`tools/check_class_layout.py`) only checks that the padding arithmetic is self-consistent.
- No class sizes were derived.

### C.6 Other findings
- `findings/2026-11-08-external-sources.md`:
  - nif.xml lists Pirates! under NIF 10.1.0.0 (0x0A010000) (:14, :62-65).
  - Adam Milazzo's retail non-Steam **file offsets** 0x5E699, 0x66EB0, 0x72F3B, 0x72F67, 0xB24A7, 0xB5DD9, 0xB5FD6, 0xD4B94 and 0xF617E (:67-74). These are retail file offsets, not gog VAs, so they are not in the TSV.
  - It classifies the Gamebryo 2.6 leaks as forbidden sources (:49-57).
- `findings/2026-11-08-decompilation-landscape.md` and `experiments/2026-11-08-decompilation-methods/README.md` are a survey of FNV, pkmn-colosseum, SMAS and BotW. There is nothing Pirates-specific in them.
- `findings/2026-11-08-toolchain-acquisition.md`, `findings/2026-11-08-wine-probe.md`: superseded attempts to get cl running on macOS arm64.
- `findings/2026-11-09-progress-tracker.md`: design of the GitHub Pages progress page.
- `findings/2026-11-08-reconstruction.md`: coverage counts (:11-25). It also records three translation defects found by the retry audit, at 0x670fb9, 0x67feb4 and 0x6b2a2b (:87-91), and duplicate definitions at 0x443a00, 0x4be3f0 and 0x478690 (:53-56).

## E. Tools

| Tool | What it does | Reusable? |
|---|---|---|
| `tools/pe.py` | Stdlib PE32 reader (headers, imports, CodeView, Rich, VERSIONINFO) | Minor; we have our own |
| `tools/build_inventory.py` | REA `list_procedures` bundle → `build/functions.json` (spans = next-entry deltas) | No (the bundle is absent) |
| `tools/match.py` | Compile, COFF relocate, byte-compare harness with the NRELOC_OVFL and physical-symbol-index fixes | **Yes, as reference** for our matching-build oracle |
| `tests/run_fixture.py` | Positive fixture plus one-byte-flip negative control for match.py | Pattern only |
| `tools/gen_win32_shim.py` | Generates the VC7.1 compile shim (typedefs plus `extern "C"` dllimport decls for 252 imports) from the import table | Maybe |
| `tools/gen_units.py` | Normalizes candidate .cpp files into compilable units and declares externs by name-derived addresses | Idea only |
| `tools/compare_census.py` | Parallel per-unit compare with per-worker Wine prefixes, pinned census JSON | Pattern only |
| `tools/triage_census.py` | Clusters census errors by compiler error code | No |
| `tools/make_progress.py` | Census → `docs/progress.json` plus a static HTML page | No |
| `tools/build_decompile_index.py` | Re-hashes the Ghidra .c corpus and writes `reconstruction/decompilation-index.json` and `DECOMPILATION.md` | The index's `ranges` field (function chunk ranges) is reusable data |
| `tools/plan_mass_reconstruction.py` | Splits the queue into 20-function agent batches | No |
| `tools/ingest_mass_reconstruction.py` | Derives manifests from the agent sources (address-header regex) | No |
| `tools/merge_reconstruction.py` | Copies the waves into `src/<subsystem>/`, routed by majority band | No |
| `tools/recon_status.py` | Manifest and duplicate audit | No |
| `tools/check_class_layout.py` / `tools/fix_class_headers.py` | Padding insertion and an offset self-check for the generated headers | No |
| `tools/wine-cl.sh` | Wine wrapper for cl.exe | No (macOS/Mach9-specific) |

Reusable data: the vtable slot lists and storers, the 6 PASS sources and flags (`build/units.json`), the function chunk `ranges`, and the agent comments (as leads only).

## How much of this is trustworthy

**Verified by them, by mechanical means:**
- the image identity;
- the inventory counts;
- 6 byte-identical functions, reproducible with their harness (6 of 7,862);
- the corpus completeness hashes.

**Verified by me against our gog image:**
- All 562 vtable slot lists equal the dwords at the vtable address (0 mismatches).
- Filler `0x5f090c` = `jmp [0x6c0348]` = MSVCR71 `_purecall`; `0x513ce0` = `ret 4`; `0x4aaef0` = `xor eax,eax; ret`; `0x497420` = `ret`.

**Wrong, as shown by my check:**
- **Their class names are not trustworthy.** Ni classes carry a `GetRTTI` virtual (`mov eax, &ms_RTTI; ret`), and each `NiRTTI` object is built by a static initializer `push base; push "Name"; mov ecx, &rtti; call NiRTTI::NiRTTI`. Scanning `.text` for that pattern gives **194 named RTTI objects with base chains**. For their 51 adjacency names:
  - **0 are confirmed, 29 are contradicted**, and 22 have no RTTI slot to check;
  - the adjacency rule is off by one: the name string follows its own vtable in `.rdata`, and they attached it to the next one. For example, their "NiObject" at 0x6c0a10 is NiPixelData, and their "ScreenShot" at 0x710c40 is FxDragWidget;
  - the non-Ni names (`MAIN`, `VOID`, `PURE`, `WAVE`, `E_OUTOFMEMORY`, `D3DFMT_R8G8B8`, `WinClass_FXS`…) are just nearby strings, as they themselves suspected.
- **"Filler" is partly wrong.** 0x57eca0 is a this-adjustor thunk (`add ecx,0xc; jmp`), and 0x5c8c10 is a real function.

**The `rtti_*` keys in found42_vtables.json are mine, not theirs:**
- 152 of the 562 vtables resolve to an RTTI name.
- 8 are flagged ambiguous: another `.rdata` location references the same GetRTTI function, so the vtable may be a subclass with no RTTI of its own, and the name would then be an ancestor's. That heuristic can false-positive on concatenated tables, as with 0x6c4c48.
- 47 `.rdata` references to GetRTTI functions do not line up with any of their vtable starts, so their map misses vtables (for example NiObject at about 0x6c09a0, NiAVObject at about 0x6c4c4c, NiExtraData at about 0x70fe60).
- Inherited GetRTTI means `rtti_class` is the nearest class that declares RTTI.

**Machine-generated and unverified:**
- all 7,856 bulk candidate bodies;
- the 117 descriptive function names, which are agent-invented from strings and behaviour (e.g. `pirate_recruitment` 0x40a670, `engine_init` 0x428fd0) and whose manifest text says "original source name not invented";
- the 2,752 header comments in `src/`;
- the signatures in `reconstruction/manifest.json`, which are Ghidra/agent guesses and are not copied into the TSV except for the named rows;
- all base candidates;
- all class fields: in_ECX accesses unioned across the storers can belong to other objects (e.g. the `NiD3DShader` field at 0x2288);
- the band and subsystem labels.

**Inconsistent or stale in their own documents:**
- The NEEDS_MANUAL count is given as 340, 341 and 336 (reconstruction.md:20 vs team-decompilation.md:94 vs units-pipeline.md:9).
- The caller count of 0x497420 is given as 30 (target-identification:155) and as 56 (team-decompilation:74).
- `first-match.md:133-145` lists 0x54a9f0 and 0x5366b0 as non-matching, while the same document reports them as PASS. The negatives were earlier source variants.
- Band 5 (0x591460–0x5dab60) is routed to `game` by default, but it holds Gamebryo particle code (NiMeshParticleSystem storers at 0x5ae700, NiPSys* at 0x5bc740).
- Band 3 (0x5141c0–) is routed to `engine` but starts inside the game range below 0x534410.

**Worth checking on our side (a lead, not proven):** the vtable 0x6c0640 has GetRTTI pointing at NiAVObject, ctor/dtor storers at 0x534040 and 0x5349d0, and slots 0x533d40–0x534d60. That straddles our 0x534410 game/engine cut; its slot 3 is exactly 0x534410. Also, the vtables for NiZBufferProperty (0x70bed4), NiVertexColorProperty (0x70bf10), NiAlphaProperty (0x70bf4c), NiFogProperty (0x70dea4) and NiStencilProperty (0x70e93c) are stored only by game-range functions (0x4aae10–0x4aaea0, 0x4d46e0–0x4d57d0). These could be inline ctors in game TUs.
