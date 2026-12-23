# PEMF: non-address knowledge, by subsystem

Extracted from D:\vault\pirates\artifacts\prior\pemfofficial__PEMF (PEMF 0.3.0, commit 27a146c). Addresses are GOG VAs (sha256 6e88b90e..., 3,323,288 bytes) unless marked. Every claim carries its repo-relative path:line. Literal extraction: statements are the project's, contradictions are kept and marked. Subsections are titled "<original heading> [slice]".

## Executables: GOG / Steam / retail / Challenge Pack differences, identification

### Target identification and safety checks (game.h) [src/core/game.h]
- Target is `Pirates!.exe.gog-original`, sha256 6E88B90E4E2E3024..., 3,323,288 bytes; no ASLR (DllCharacteristics=0, ImageBase 0x400000) (src/core/game.h:3).
- VerifyTarget is a gate: checks image base == 0x400000 and byte probes at AddText0/1, GetMoraleLevel, WrapText, ShowMessage, the main-loop PeekMessageA call, SailingRender, DrawHudText; any failure and PEMF loads nothing (src/core/game.h:2002, 2039).
- Per-feature probes (8 bytes each) at AssetExists, LoadTexture, RefreshPlayerSkin, DrawWorldText, PresentDialog, EnumerateCustom and the three ship factories; a mismatch disables only that feature (src/core/game.h:2053).
- game.h claims the Steam exe is DRM-packed, `.text` unpacking from 1,176,576 bytes on disk to 5,177,344 in memory, so only runtime signature checks verify it (src/core/game.h:2047). The later re/experiments/steam_static_verification README says the packer is PECompact 2, not SteamStub, and verifies Steam statically from an unpacked image -- the "cannot be verified from the file at all" claim is superseded.
- IAT slots (timeGetTime, PeekMessageA, CreateFileA/W) are hooked by absolute address because the Steam build's import name tables are destroyed; same VAs on both builds (src/core/game.h:521).

### Target binary and builds [docs/GAME_API.md 1-1330]
- GOG stock exe: SHA-256 prefix 6E88B90E4E2E3024, 3,323,288 bytes, x86, image base 0x00400000, ASLR disabled (DllCharacteristics = 0), linker MSVC 7.1 (2005-07-06), Gamebryo 10.1.0.0 NiDX9 renderer; d3d9.dll loaded dynamically, not in the import table (docs/GAME_API.md:14-24).
- Challenge Pack binary (`_modtools\backups\Pirates!.exe.cp-base`) is a different build: 2,634,387 of 2,879,488 .text bytes differ (91%); none of the addresses apply; VerifyTarget byte-probes and refuses on mismatch (docs/GAME_API.md:29-34).
- Steam exe: SHA-256 5342209C..., 1,189,888 bytes, DRM-packed; two sections on disk; .text ~1.1 MB raw, ~5 MB virtual, entropy 8.00; kernel32 imports only LoadLibraryA/GetProcAddress/VirtualAlloc/VirtualFree (docs/GAME_API.md:41-49). (The later steam_static_verification experiment identifies the packer as PECompact 2; this section just says "DRM-wrapped".)
- Stub keeps one token import per dependent DLL (binkw32 _BinkClose@4, mss32, MSVCP71, MSVCR71, USER32, GDI32, ADVAPI32, SHELL32, ole32, OLEAUT32, WINMM, VERSION.dll VerQueryValueA), so the version.dll proxy loads through the ordinary loader on Steam too (docs/GAME_API.md:51-59).
- Runtime probe on Steam: faulting on encrypted/mid-unpack memory (even caught) disturbs the packer's exception-based unpacking and corrupted later screens (blanked character creation); core checks pointers with VirtualQuery first (PageReadable) (docs/GAME_API.md:63-69).
- Once unpacked, VerifyTarget's byte probes at GOG addresses match: underlying build is GOG, whole offset map transfers (docs/GAME_API.md:70-72).
- Steam import directory is destroyed even fully unpacked (descriptor walk yields garbage), but IAT slots are populated at GOG VAs; PEMF polls until VerifyTarget passes (~100 ms typical), then hooks slots by absolute address with retry; name-based walk first (GOG), by-address fallback (Steam). Verified in game on both (docs/GAME_API.md:73-96).

### Builds: GOG / Steam / Challenge Pack [docs/GAME_API.md 1330-3428]
- GOG 3,323,288 byte-identical to reference; Steam 1,189,888 DRM-packed (.text virtual 5,177,344 vs 1,176,576 on disk); Challenge Pack 3,334,144 is a different build with a code cave (3219-3227).
- Unpacked Steam image (2026-10-17): same code and .data/.bss addresses; 599 .rdata pointers differ (mostly 8 or 24 bytes); any 0x006C0000-0x00716FFF GOG address must be checked; extra 6-byte function at 0x004EDAC0; packer is PECompact 2 not SteamStub (3229-3250).
- Reading the packed Steam file at an address is meaningless; a parity script compared against the Challenge Pack exe and produced a false alarm of 15 mismatches (3252-3262).
- Runtime verification: VerifyTarget() gates loading; ReportFeatureProbes() signature-checks every engine function PEMF calls; hooks installed by absolute IAT slot address and retried (3264-3276).
- Profile folder: Steam "My Games\Sid Meier's Pirates!", GOG "My Games\Sid Meier's Pirates" (exclamation follows install folder); ResolveProfileDir() matches the install folder name, falls back to newest Config.ini (3158-3183).
- KeyMap.ini is UTF-16LE with BOM, sections per context, entries CommandName_default = key; WASD collisions AttackShip_a -> Space, QuickSave_S -> F5 (Quick Load F9) (3185-3215).

### Executable identification (GOG / Steam / other) [town, market, crew, suspicion, session, proxy]
- check_install.ps1 tells builds apart by size: 3,323,288 = GOG (stock), 1,189,888 = Steam (DRM-packed). Comment says sizes tell "the three shipped builds" apart but only two are listed. The Challenge Pack executable is "a different build of the game" and PEMF refuses it. tools/check_install.ps1:100-105, 204
- GOG verifies immediately; Steam unpacks .text lazily, so VerifyTarget's byte probes are polled up to ~15 s; reading not-yet-unpacked .text returns garbage, not a fault. src/core/core.cpp:3222-3237
- "The GOG exe is byte-identical to the reference"; "the Steam exe is DRM-packed and cannot be checked from the file at all". src/core/core.cpp:3239-3242 (later superseded by re/experiments/steam_static_verification, which found the packer is PECompact 2 and checked statically -- outside this slice)
- Steam wrapper checks its own .text; patching ~4 ms after DLL load raced it and produced "Application corrupt." about half the time; v0.2.0 never wrote .text, weather (v0.2.1) introduced the fault. src/core/core.cpp:420-434, 3245-3248
- Diagnostics dump the import table at load and 10 s later to show a DRM stub IAT turning into the real one; touching a mid-unpack import table must never fault (a caught fault corrupted the Steam build's character creation). src/core/core.cpp:86-87, 189-198, 287-294
- Profile folder differs: GOG `Documents\My Games\Sid Meier's Pirates`, Steam `Documents\My Games\Sid Meier's Pirates!` (follows the install folder name, both from the same title string); Config.ini is rewritten by the game on every exit, KeyMap.ini may never be touched. src/core/core.cpp:1348-1375
- Default install paths: `C:\GOG Games\Sid Meier's Pirates`, `C:\Program Files (x86)\GOG Galaxy\Games\Sid Meier's Pirates`, Steam `steamapps\common\Sid Meier's Pirates!`. tools/check_install.ps1:130-131, 409

### version.dll proxy [town, market, crew, suspicion, session, proxy]
- Pirates!.exe imports three functions from version.dll; d3d9.dll (loaded later, dynamically) imports GetFileVersionInfoW, so the proxy must export all 17 real exports (generated from the system DLL by gen_proxy.py). src/proxy/proxy.cpp:3-10, src/proxy/proxy.def:1-20
- Stubs are naked tail-calls; real DLL loaded by absolute system path on first use (not in DllMain, loader lock); core (pemf_core.dll beside the exe) loaded from a thread created in DllMain; version passed via env var PEMF_PROXY_VERSION. src/proxy/proxy.cpp:12-14, 42-69, 113-168

### Executables: GOG vs Steam vs others [JOURNAL and other docs]
- GOG exe is "byte-identical to our reference" (docs/RELEASE_NOTES_0.2.0.md:99). Steam exe is packed: code "unpacks from 1.1 MB on disk to 5 MB in memory" (RELEASE_NOTES_0.2.0.md:100); `.text` 1,176,576 -> 5,177,344 bytes (docs/DEVELOPER.md:139, docs/ARCHITECTURE_REVIEW.md:658).
- Packer identity is stated inconsistently: "SteamStub-packed on disk (sections .text, .rsrc only)" (docs/JOURNAL.md:1007) vs "The Steam packer is PECompact 2" (docs/RELEASE_NOTES_0.3.0.md:63). The later statement (static verification) supersedes. Older docs just say "DRM-packed" (ROADMAP.md:513) / "wrapped in DRM" (RELEASE_NOTES_0.2.3.md:16).
- Packing wrecks import NAME tables; IAT slots are populated at known addresses, so Steam hooks by absolute slot address (ROADMAP.md:513).
- Steam wrapper checksums code in memory while unpacking; PEMF patching ~4 ms after load lost the race -> "Application corrupt." on roughly every other launch; fix: write code only at the first safe point (first main-loop frame) (RELEASE_NOTES_0.2.3.md:10-27). GOG never affected.
- Launching the Steam exe directly exits silently before the first frame; launch via steam://rungameid/3920 (docs/JOURNAL.md:1009).
- Correction: "Steam is the GOG build once unpacked" (docs/JOURNAL.md:53) holds for code and game state only. Steam is a separate link of the same 1.0.2.0 source; 599 pointers to .rdata differ (mostly 8 or 24 bytes apart); one extra 6-byte function at 0x004EDAC0 shifts three small functions 16 bytes up to 0x004EDB60; WorldTextTilt double at 0x007135F8 on Steam vs 0x00713600 GOG (docs/JOURNAL.md:1085-1094). Both report version 1.0.2.0 (30927).
- Comparing GOG against the Challenge Pack exe produced fifteen false mismatches: the Challenge Pack exe is neither store build; PEMF refuses it (docs/ARCHITECTURE_REVIEW.md:659, docs/RELEASE_DISCORD_FAQ.md:4). Challenge Pack / retail disc are different builds, unsupported (ROADMAP.md:523).
- User profile folder differs by store: `My Documents\My Games\Sid Meier's Pirates!` (Steam) vs `...\Sid Meier's Pirates` (GOG); holds KeyMap.ini, saves, personal Custom\ flags (docs/RELEASE_NOTES_0.2.2.md:17-24, INSTALL.txt:93).
- Install paths: GOG `C:\GOG Games\Sid Meier's Pirates\`, Steam `...\steamapps\common\Sid Meier's Pirates!\` (INSTALL.txt:9).

### Which image each file is for [re/ experiments and scripts]
- `re/out/offsets.json` targets `Pirates!.exe.gog-original`, sha256 prefix 6E88B90E4E2E3024, 3,323,288 bytes, imagebase 0x400000, MSVC 7.1, Gamebryo 10.1.0.0 / NiDX9, no ASLR (re/out/offsets.json:3-11).
- The `code_cave` block (.modCode 0x004F3000, .modData 0x004F4000, 4096 bytes each, RWX/RW) is present only in the cp-base / Challenge Pack exe, not gog-original, and is all zero there. It is marked as not a target (re/out/offsets.json:147-159).
- Every script in `re/scripts/` defaults to `...\re\bin\Pirates_gog.exe` (for example re/scripts/xref_scan.py:124 and re/scripts/disasm.py:7). `diff_exe.py` also compares against `Pirates_cp.exe` (re/scripts/diff_exe.py:6-7).
- The experiment READMEs (flags, nations, shipyard, screen_state, career_state, trade_goods) carry no explicit image tag. They cite the same GOG addresses as offsets.json, and the measurements were taken in running games. trade_goods notes that on the DRM-packed Steam build the by-address hooks only take once the unpacker has run (re/experiments/trade_goods/README.md:121-124).
- steam_static_verification compares GOG against an unpacked Steam image (re/experiments/steam_static_verification/README.md:25-30).

### GOG vs Steam (steam_static_verification, in full) [re/ experiments and scripts]
- Inputs (README.md:25-30):
  - GOG exe, SHA-256 6E88B90E…
  - Steam packed exe, SHA-256 5342209C…
  - Unpacked Steam image `D:\pirates-reference\raw\binaries\Pirates.analysis.exe`, SHA-256 E09ADBB9…, rebuilt by statically decoding the packer and checksum-matched to the loader.
  - Steam disassembly: Ghidra 12.1.2 `instructions.jsonl`.
- Both builds report version 1.0.2.0 (30927) and the build string `Pirates! 21031` (README.md:32-33).
- Code is the same: 2,873,268 of 2,878,602 code bytes are identical. Almost every difference is a 4-byte pointer to read-only data, 599 distinct pointers, all `.rdata`→`.rdata`. None point at `.data` or bss, so all game state sits at the same address in both builds (README.md:37-41).
- Per-section parity (results/summary.json:parity):

  | Section | Identical bytes | Different bytes |
  |---|---|---|
  | .text | 2,873,268 | 5,334 |
  | .rdata | 338,114 | 17,636 |
  | .data | 69,617 | 15 |
  | .rsrc | 2,681 | 4,239 |
- Read-only data moved. The vtables at 0x6F5814 and 0x6F583C swap places. Float-constant runs shift, mostly by 8 or 24 bytes (README.md:42-45). The computed pair deltas are: -8 ×271, -24 ×108, +4 ×64, +28 ×22, -4 ×14, -36 ×8, +12 ×8, +24 ×7, -40 ×5, -116 ×5, +48 ×4, +16 ×3 (computed from results/relocated_rdata.json:pairs). The full GOG→Steam map is in `results/relocated_rdata.json`. Only the pairs whose GOG side is cited in the repo were emitted as TSV rows.
- Any address in 0x006C0000-0x00716FFF taken from the GOG file has to be checked against Steam (README.md:20-22). Region boundaries used by the script: text below 0x6C0000, rdata below 0x717000, data below 0x730000, then bss. The IAT is 0x6C0000-0x6C0600: GOG holds pre-load thunks there, the unpacked image holds zeros (verify_steam.py:55-59).
- One code difference: Steam has an extra 6-byte function at 0x004EDAC0 (`mov eax, 0x727898; ret`). It pushes the next three small functions 16 bytes later, up to 0x004EDB60. There are 138 unexplained code bytes, in the ranges 0x4edac0-0x4edb40 (README.md:46-50; results/summary.json:relocated_rdata).
- The packer is PECompact 2, not SteamStub: there is a `PEC2` marker, no `.bind` section and no Steam API. Rule: write no code before the first safe point, because the loader checksums code while it unpacks (README.md:51-54).
- Source checks (README.md:58-65; results/summary.json):
  - 417 absolute addresses in src/ and sdk/: 292 text, 7 rdata, 27 data, 91 bss.
  - Of the code addresses, 281 are instruction starts, 9 are operands and 2 are not code: the jump table 0x00463CB4 (game.h:1203) and 0x00473968 (sailkeys.h:69).
  - 32 of 33 byte signatures are found where they are checked. The exception is storms.h:1194 `6b c0 90 90 90 90`, which is patch bytes PEMF writes, not a check.
  - Exactly 24 E8 calls to set-frustum 0x004CCE40 on Steam.
- Flagged source addresses, where GOG and Steam differ inside the 32-byte window: 0x004118A8 (+7, townmenu.h:36), 0x0047DF75 (+21), 0x0047DF76 (+20), 0x004BBC10 (+16), 0x004FF57E (+20), 0x00538400 (+2) and 0x00713600 (+0, moved to 0x007135F8). README.md:66-72 says six of these are harmless: the difference lies beyond the bytes PEMF touches, or the address only appears in a comment. WorldTextTilt is wrong for Steam but never read.
- Docs that cite GOG-only data (README.md:76-87):
  - The UI 1024/768 constants are at 0x007135C4/C8 on GOG and 0x007135BC/C0 on Steam.
  - Ten instructions read them: 0x00446BD1, 0x00446D5F, 0x005038ED, 0x00503985, 0x0050436D, 0x005043C8, 0x0050C7EF, 0x0050C841, 0x0050CAFC, 0x0050CB40. On Steam these carry the Steam addresses. Patching the operand is safe if the old operand is compared against the build's own value.
  - The strings at 0x00712E74 and 0x00712F68 are at 0x00712E6C and 0x00712F60 on Steam.
- Method (verify_steam.py:1-16, :99-134): byte parity per section; relocated .rdata items inferred from differing 4-byte pointer operands; every `0x00[4-8]xxxxx` literal in src/docs compared GOG vs Steam over 32 bytes; instruction-bounds check against the Steam disassembly; signature arrays extracted by regex and searched in the Steam image.

## Widescreen, resolution, rendering, D3D9, alt-tab

### Main loop / engine objects / renderer [src/core/game.h]
- Main loop FUN_0042E1D0; the return address of its PeekMessageA call (0x42E20C) uniquely identifies the top of the frame (src/core/game.h:514).
- Renderer singleton at [0x727C30], IDirect3DDevice9* at +0x60, created via IDirect3D9 at 0x728D74 around 0x5C60E0; 19 sites read [[0x727C30]+0x60]. PEMF patches the device's vtable rather than creating a throwaway device (its vtable is per-instance heap memory) (src/core/game.h:531).
- Live scene-object count at 0x727444 (constructors increment, destructor 0x538400 decrements); used to test whether D3D Reset failed with D3DERR_INVALIDCALL because of leaked engine objects (src/core/game.h:547).
- Refcounting: count dword at +4, reaching zero calls vtable[0](1); ownership order copied from config load: load, release old, store, AddRef. Skipping the AddRef crashed the game (src/core/game.h:308, 1536).
- Engine string type: characters at the pointer, length dword at -4 (src/core/game.h:291).

### HUD and world text, rendering [docs/GAME_API.md 1-1330]
- DrawHudText FUN_004B06C0: 307 call sites; sites push args, then buffer, then xor eax,eax (eax register param always 0); per-frame draw, no "show for N seconds" call (docs/GAME_API.md:662-693).
- Wind/sails HUD call: DAT_0085a11c = 0x4b; FUN_004b06c0(&DAT_00869b48, DAT_0085a26c/2, 0x18, 0x4b, ((0x95 < DAT_008b9984) - 1 & 0xffc0c0) - 0x1000000, 4, 0xffffffff, 0) (docs/GAME_API.md:676-685).
- Frame hook on the game's own device (renderer singleton 0x00727C30, device at +0x60). BeginScene (vtable 41) for world-anchored text (scene-graph nodes), EndScene (42) for screen-space 2D HUD; getting it backwards is silent. At BeginScene the real method is called first, then the callback (docs/GAME_API.md:704-723).
- One displayed frame is several BeginScene/EndScene passes with different cameras; world text is drawn in the first pass only (the world pass) (docs/GAME_API.md:727-737).
- This game never calls Present (vtable 17) on the device; frame boundary taken from the main-loop safe point instead (docs/GAME_API.md:739-746).
- World coordinates are projected against the current screen's camera, so world text is gated on the overworld being on screen (docs/GAME_API.md:750-753).
- Shared message buffer trap: text left in 0x00869B48 is drawn by the game over the player's ship in its own style; every notice appeared twice until understood. Resolve once at post time, copy out, hand buffer back empty (docs/GAME_API.md:800-808).
- DrawWorldText FUN_004AEC30: 13 call sites; register params + 9 cdecl stack args; per-site argument table; world coords = map units / 1000 as plain ints (not the x0.001 float of positional audio); a5 = round(-70 or -90 x [0x00713600]) depending on view flag 0x40; a7 0..500 ramped up as a line appears; a9 = 0 default label manager [0x008C9DD8]; game re-projects the label every frame (docs/GAME_API.md:812-861).
- Correction: FUN_00488A80 was previously documented as the world-label drawer; it is positional audio. The apparent success was the game redrawing the stale message buffer. "A call that works is not a call that is understood" (docs/GAME_API.md:865-880).
- Render phase: FUN_004612B0 called once at 0x004726CA (E8 E1 EB FE FF). Dialogs need a fully drawn frame (composite over back buffer, else "scene under the modal looks broken"); HUD text drawn at top of frame is painted over (docs/GAME_API.md:892-904). PEMF rewrites that rel32 to a naked stub (registers eax, ecx pass through, return value preserved), verifies previous target, reverts if not (docs/GAME_API.md:908-920).

### Rendering, resolution, widescreen, input (PEMF widescreen slice) [widescreen / render slice]
All addresses GOG unless marked. W = docs/WIDESCREEN.md, WS = src/core/widescreen.h, HC = src/core/hudcorners.h, R = src/core/render.h, D = src/core/d3d9hook.h.

### The original's resolution model [widescreen / render slice]
- The game never lays out in real pixels. Two fixed 4:3 virtual spaces, independent of display resolution: Draw 640x480 (quad blit, HUD text) at 0x0072637C/0x00726380, and Input 1024x768 (widget hit-test and interaction) from constants 0x007135C8 (1024) / 0x007135C4 (768) on GOG, 0x007135C0 / 0x007135BC on Steam (W:14-20). The Steam README (re/experiments/steam_static_verification/README.md:78) lists the pair in the opposite order; relocated_rdata.json operand counts (C8: 9 refs, C4: 4 refs) match WIDESCREEN.md's assignment (4 UI + 5 other uses of 1024).
- 0x0072637C / 0x00726380 are never written by any store in the image; they are constants (W:29-30).
- SetResolution (0x004D3AB0) sets ScreenW 0x0085A26C <- 640 and ScreenH 0x0085A268 <- 480, so game "screen size" globals are virtual; the resolution arguments only reach the window and the frustum (W:37-45).
- SetResolution rebuilds the frustum as FUN_0054AA00(-Cx,+Cx,+Cy,-Cy,near,far) (NiFrustum(l,r,t,b,n,f)), Cx = C = 0.5, Cy = (H/W)*C. The startup call in FUN_00503CA0 passes (-0.5,+0.5,+0.375,-0.375,921.6,1536.0) = 4:3 (W:51-61). Interface cameras: far/near = 5/3 (921.6/1536 at startup, 0.9D/1.5D from SetResolution) (WS:168-169).
- The game is width-fit: UI needs 1.5C of height; frustum gives 2(H/W)C. Equal at 4:3; at 16:9 1.125C < 1.5C, so the top and bottom of the UI are cut off. This is why the game only offered 4:3 (W:63-72). At 16:9 SetResolution gives the UI camera t/b = (H/W)*0.5 = 0.28 (WS:35-36).
- Real backbuffer size lives at 0x008CAC18 / 0x008CAC1C (WS:91-92). Game window HWND at 0x00726B8C (WS:94).
- Options resolution list: FUN_004B2DF0 (cdecl int BuildModeList(Entry** table), Entry {mode,w,h} 12 bytes) reads renderer = *(0x008EA08C), info = *(renderer+0x280), modes = D3DDISPLAYMODE** at info+0x454, count at info+0x45C; keeps X8R8G8B8, Width >= 640, Height*100/Width == 75; allocates (n+1)*12 via 0x00533C9D, terminator {-1,-1,-1}. One outside call at 0x004B3631; caller FUN_004B3590 does count = BuildModeList(&table) into 0x008CABF0 / 0x00726238; built once at startup (WS:495-518, 630-634). Lifting only the 4:3 test exposes every adapter mode (62 on the dev machine, 1440x1080 twelve times, one per refresh rate), which breaks the slider (WS:504-507). WIDESCREEN.md:200 still says "the 4:3 filter at 0x004B2E8A is lifted, as in July" while the code replaces the whole function: doc/code disagreement.
- Adapter mode order is not sorted (1440x900 came after 1920x1080 on the dev machine) (WS:578-580).

### NiCamera / frustum internals [widescreen / render slice]
- FUN_004CCE40 = NiCamera set-frustum, __fastcall ecx = camera, edx = NiFrustum* {l,r,t,b,near,far,ortho}; near = max(near, far/10000.0, 0.1) (constants 0x007177E4, 0x007177E0); stores at camera+0x128..0x140; jmp FUN_00536F80 (mark dependents dirty). ECX preserved by the original (FUN_00536F80 never writes it) and an optimised MSVC 7.1 caller may rely on it; EAX/EDX clobbered (WS:14-29).
- 24 call sites, all E8 rel32 (WS:100-107); confirmed also on Steam (steam README:63). Many call sites copy the camera's current frustum, change near/far and set it again (WS:40-43).
- The renderer derives both the fixed-function projection and the vertex-shader constants from the camera after set-frustum, so correcting at this choke point reaches both pipelines (W:181-185; WS:14-17).
- Setting a frustum does not rebuild culling planes: only NiAVObject::Update FUN_00533D10 (thiscall, ret 8, (time, updateControllers), entry 8B 54 24 04 56 8B F1) -> FUN_005373F0 does. The game always calls it right after its own set-frustums outside per-frame paths, e.g. SetResolution at 0x004D3BBB (push 1; push 0; ecx = camera; call 0x00533D10) (W:188-194; WS:255-270, 686-694).
- The interface camera (NiCamera* at 0x008E9FE0) is built at startup. FUN_00503CA0 builds interface LAYERS with their own heap camera (camera at +0), always 4:3, built from 0x004B1794, 0x004D5AE2, 0x004DD1DD. SetResolution re-fits only 0x008E9FE0, so other layers keep the frustum they were built with across a resolution change (WS:273-283).
- Camera objects: vtable at +0, refcount at +4, Gamebryo deletes at zero (WS:285-287, 317).
- Gamebryo NiCamera carries viewport rect m_kPort (normalised, default 0,1,1,0); both projection and WindowPointToRay derive from it (window pixel -> [0,1] -> m_kPort -> m_kViewFrustum -> view plane). The game's UI hit-test does not use WindowPointToRay; 0x00504310 is a hand-rolled mapping ignoring the camera, which is why drawing and hit-testing can diverge (W:157-171).
- Town / full-screen card scene flag 0x008CADEC (tm_<n>_menu.nif): set by FUN_004108A0 before activating the scene camera, zeroed by ShowMessage FUN_00410C50 when the card closes (WS:95-98).

### Why the first (July) attempt broke [widescreen / render slice]
- Corrected projections in SetTransform: ships tore in half because shader-drawn geometry gets its projection through vertex-shader constants (SetVertexShaderConstantF, slot 94), not SetTransform (WS:7-10; W:142-149). Game uses vs_1_1, vs_2_0, ps_2_0 with Gamebryo shader set in Assets\Shaders\FX (HullShader, SailShader, WaterShader) (W:147-149).
- Patched 1 of 8 mouse operands (hit-test only): cursor mapped into a corrected plane while sliders/widgets used the raw one, mismatch factor (W/H)/(4/3) = 1.333 at 16:9 -> mouse missing buttons, slider thumbs offset. Rule: all eight operands move together or none (W:106-131). The earlier note calling three pairs "widget positions" was wrong for at least two (W:117-121).
- Correct X multiplier for a centred 4:3 region: 768*(W/H); Y stays 768 (W:101-104).

### PEMF's second approach (what it patches) [widescreen / render slice]
- Corrected frustum, height-fit: Cy = 0.75C, Cx = 0.75C*(W/H); stock values at 4:3; ~853 virtual px visible at 16:9 (W:74-85).
- All 24 set-frustum calls redirected (rel32 rewrite) to a stub that pushes the return address and calls PemfSetViewFrustum, preserving ECX. World cameras (dx/dy exactly 4:3, not ortho) get l/r *= 3W/4H (Hor+). UI frustum (far/near 5/3, l/r -/+0.5, 0 < t <= 0.3751, t = -b) -> t/b = +/-0.375, l/r = -/+0.375*W/H. While 0x008CADEC is set, world cameras get cover (t/b *= 4H/3W). Only applied when 3W > 4H. Corrections idempotent (WS:24-43, 166-212, 363-406).
- Existing UI camera corrected once in place via the game's function, then FUN_00533D10(cam, 0.0, 1); without the update culling kept the stock +/-0.28 and small pieces near the top (attack prompt frame corners) were culled (WS:686-709; W:189-194).
- Interface layer cameras remembered and re-fitted when the return address is 0x004D3B7D (SetResolution) (WS:283-353, 385).
- Mouse: subclass the game window (SetWindowLongPtr, no code write) and remap client X for WM_MOUSEFIRST..0x020E: nx = floor((x - left)*cw/safeW + 0.5), safeW = ch*4/3, left = (cw - safeW)/2, clamped 0..cw-1. The eight operand sites are untouched, they all receive an already-corrected coordinate (WS:412-464; W:195-199).
- Mode list: call at 0x004B3631 redirected to a builder listing every 32-bit resolution once (desktop refresh, else 60 Hz, else highest), >= 640x480, sorted; rebuilt immediately because the game built it before the hook (WS:509-636).
- All code writes only from the first safe point: patching while the Steam wrapper is still checking its image gives "Application corrupt." (WS:59-61). Every site checked (E8 + target) before writing, all-or-nothing (WS:646-676).
- Full-screen 2D layers handled at DrawIndexedPrimitive (slot 82), 4-vertex/2-prim draws under the UI projection (_33 = far/(far-near) = 2.5, _34 = 1, _44 = 0): FVF XYZ|DIFFUSE|TEX1 quads with corners |x| = 320, |z| = 240 classified as Painting (DXT texture: cover, _11 = 2 and _22 scaled), Strip (untextured or non-DXT/render-target frame copy spanning 640/642: exact full width, _11 = 2), Map (z -200..240: stays 4:3, side strips filled with generated parchment texture, black fallback via Clear). Enlarging a frame copy produced a ghost image; the world behind a dialog card is a copy in an ordinary texture, so only DXT art counts as a painting (WS:765-915; W:206-212). Cinematic bars: 642 x 40, black, z = 221 / -222 (WS:781-782).
- Cross-checked against Pirates! Unbound (MIT), which uses the same choke point and input handler on Steam 1.0.2.0 (WS:63-66; W:202-204).
- Status 2026-10-16, five test rounds on Steam: main menu, options, character creation, recruitment cutscene, tavern, governor, town menu, shipwright, sailing, map verified (W:214-217).

### HUD in the corners (hudcorners.h) [widescreen / render slice]
- Margin = (480*W/H - 640)/2 interface units (107 at 16:9) (W:222; HC:192-201).
- Five HUD primitives, each taking x on the stack, converting x - 640/2: FUN_004BBA60(node,x,y,scale,angle); FUN_004B06C0(text,x,y,...) eax = 0; FUN_004884A0(x,y) with eax/ecx/edx; FUN_004AF080(tex,u,v,w,h,x,...); FUN_00412900(x,y,size) esi = node (W:224-234; HC:12-23).
- Positions: compass at W/13 (sailing) and W/10+8 (battle), keypad at W - 3*(W/16) - 6, battle ship panels at W/4 and 3W/4, battle buttons from offset table 0x0072581C, date at x = 8 (W:236-239).
- 51 draw call sites redirected to stubs adding a group offset to x and jumping on with all registers intact (LEFT, RIGHT, SIDE with a 64-unit centre band); the notice strip stays centred (W:241-246; HC:99-139). Keypad FUN_00473B70 has 13 callers; wrapper moves keypad click boxes (ids 200-208, 0xD2-0xD4) in the region table after it returns (HC:142-147, 181-182, 292-319).
- Hover is tested against the unmoved positions; four cursor reads of 0x008DC30C (0x00474009, 0x00474434, 0x004745F1, 0x0047626C) repointed to PEMF copies moved the opposite way (HC:46-51, 151-156). Battle buttons and quests act on the hovered id 0x00725828 / 0x0072568C (W:258).
- Click-region table: count int16 0x0086C330, int16 arrays id 0x0086C1A0, x0 0x0086C010, y0 0x0086BE80, x1 0x0086BCF0, y1 0x0086BB60 (0x190 apart, 200 entries); add FUN_0042C590, find FUN_0042C5E0, remove FUN_0042C610, hit-test FUN_0042C6F0 (W:259-262; HC:83-87).
- Both 17-byte conversions replaced with `call PemfCursorXStub; jmp short +10`; returns the stock value unless a moved HUD was drawn in the last 250 ms, then converts the raw client position saved by the subclass, clamped to -m..640+m-1 (W:265-273; HC:321-356, 433-442).
- Failed alternatives: changing ScreenW 0x0085A26C (keypad button size is W/16); changing the 640 at 0x0072637C (text primitive uses it as scale at 0x004B09EC: size*640/device width) (W:248-252; HC:38-43).

### D3D9 device access, render phases, alt-tab / Reset [widescreen / render slice]
- The game's device: [[0x00727C30]+0x60] (game.h, cited in D:9-15). The vtable is per-instance heap memory: a throwaway device's vtable was MEM_RESERVE right after Release, so patching it could not affect the game (D:22-25).
- The vtable is rebuilt under PEMF (observed repeatedly in-game); hooks must be re-verified every safe point. A recreated device can come back on the same vtable (D:30-33, 471-509).
- Slots: Reset 16, Present 17, BeginScene 41, EndScene 42, SetTransform 44, DrawPrimitive 81, DrawIndexedPrimitive 82, DrawPrimitiveUP 83, DrawIndexedPrimitiveUP 84, SetVertexShaderConstantF 94 (D:49-63; W:145-146).
- A displayed frame contains 2-3 BeginScene/EndScene pairs with different cameras; drawing in each pass duplicated notices; PEMF draws world text in the first pass (the world pass) only (D:113-123, 281-286).
- "This game does not call the device's Present", so a per-frame counter reset only there never resets; reset from the main-loop safe point instead (D:124-131, 289-291). Self-contradiction: D:161-162 says the alt-tabbed game is "calling Present ~8,000 times a second and never reaching BeginScene".
- BeginScene phase: world-anchored text (scene-graph nodes walked by render); EndScene phase: screen-space HUD text (immediate 2D blit) (D:222-232).
- Redirecting the sailing-render call at 0x004726CA (sole caller of FUN_004612B0, which spans 0x004612B0-0x00463CB2, cdecl with eax/ecx args, plain ret) black-screened on world entry even with a callback that only incremented a counter (2026-07-25); the engine never raises dialogs from inside rendering (R:15-44).
- Alt-tab loses the device. Observed: R6025 "pure virtual function call" on returning (virtual called on a destructed refcounted Gamebryo object during rebuild) and `Reset #1 FAILED (0x8876086C)` = D3DERR_INVALIDCALL when D3DPOOL_DEFAULT buffers or any state block are alive during Reset. A fast alt-tab (out and straight back) failed every time; clicking another window first did not (D:135-192, 404-407).
- After a successful Reset the engine rebuilds its render state over the following frames; PEMF waits 750 ms wall clock before drawing (D:194-211). While alt-tabbed the game sits on a lost device for as long as the player is away; the main loop runs ~8,000/s (D:158-169). Engine live-object count global used for diagnosis (D:364-371; game.h LiveSceneObjects).
- Deferring the Reset log line to the safe point made the game crash sooner (R6025 instead of hang) and hid the reset from the log; reverted (D:373-385).
- The game minimises on every outside capture tool and the Steam overlay key is unreliable, so PEMF screenshots the backbuffer itself (WS:1179-1183).

### Known bugs / open items in the original or in PEMF's widescreen work [widescreen / render slice]
- Original is 4:3-only: UI cut off at wide aspect (W:67-72).
- Open: 3D geometry stays 4:3-proportioned via vertex-shader constants (superseded by camera choke point), missing scenery at the sides in character creation, toggling shaders off and on leaves the video options unclickable (not investigated; check on a stock install) (W:140-155). Sailing HUD at the 4:3 edges was open before hudcorners (W:217-218).
- Clicks reported "hit or miss" after changing resolution (diagnostic logging added) (WS:425-427). Clipped dialog frame suspected from a UI camera slipping past the classifier (round 7) (WS:216-218).

### Rendering / D3D9 / Gamebryo [JOURNAL and other docs]
- Device at [[0x00727C30]+0x60]; confirmed by 19 sites; vtable is per-instance heap memory (a throwaway device's vtable dies with it, MEM_RESERVE after Release); the game rebuilds the vtable mid-session (docs/README.md:222-241). Pirates! Unbound uses renderer *(0x008EA08C) instead (docs/JOURNAL.md:91).
- "This game never calls Present on the device" (docs/DEVELOPER.md:116, docs/README.md:258). DISAGREES with docs/JOURNAL.md:193 (PEMF saves the finished frame "at Present"; d3d9hook Present calls screenshot check, JOURNAL.md:227).
- A displayed frame has several BeginScene/EndScene pairs with different cameras; world text built at BeginScene of the first pass (docs/DEVELOPER.md:114).
- World text drawer builds scene-graph nodes (must be issued before the render walk); HUD text is an immediate 2D blit (docs/DEVELOPER.md:107-112).
- Engine HUD text call uses 0x00869B48 as scratch; any draw leaves text there and the sailing render paints it over the sea next frame (docs/SUSPICION.md:329, docs/ARCHITECTURE_REVIEW.md:629).
- Gamebryo refcount at +4, zero -> vtable[0](1); the flag picker releases textures as it scrolls (docs/DEVELOPER.md:154-160).
- Device reset on alt-tab: engine rebuilds its refcounted objects over the next few frames after Reset; drawing through engine routines too early gives R6025 pure virtual call (docs/RELEASE_NOTES_0.2.5.md:24-32, docs/DEVELOPER.md:143-153). A hard black-screen lockup inside the driver's Reset remains, stock game survives the same test (docs/RELEASE_NOTES_0.2.5.md:62, RELEASE_NOTES_0.2.6.md:77).
- Culling planes: built by FUN_005373F0 from camera frustum +0x128 during NiAVObject::Update (FUN_00533D10, thiscall(time, updateControllers), ret 8); set-frustum FUN_004CCE40 only marks dependents dirty and does NOT rebuild planes; the game always calls Update after setting the interface frustum (SetResolution 0x004D3BBB, startup builder 0x00503DC2) (docs/JOURNAL.md:483-493).
- Storm cloud is a particle system: cull bound covers emitter (radius 1464.28 at scale 3.99 = 367.0 x scale) while particles spread tens of thousands of units (content/PEMF/storms.ini:156-160).
- Interface layers built by FUN_00503CA0 have their own camera at fixed 4:3 (+/-0.5, +/-0.375, near/far 921.6/1536); SetResolution re-fits only the main interface camera 0x008E9FE0, so layers built at 4:3 stay 4:3 after a mode switch (docs/JOURNAL.md:524-528).

### Resolution / widescreen (from JOURNAL; WIDESCREEN.md covered by another slice) [JOURNAL and other docs]
- Stock bug: mode list FUN_004B2DF0 keeps only X8R8G8B8, width >= 640, height*100/width == 75 (4:3); jne at 0x004B2E8A (75 21). Built once at startup from FUN_004B3590 (docs/JOURNAL.md:113, :199).
- Stock UI frustum from SetResolution FUN_004D3AB0: l/r = -/+0.5, t/b = +/-(H/W)*0.5, so at 16:9 t = 0.28 -> top/bottom of interface cut off (docs/JOURNAL.md:108).
- ScreenW/ScreenH 0x0085A26C/0x0085A268 are the INTERFACE virtual size (copied from 0x0072637C/0x00726380), device size is 0x008CAC18/0x008CAC1C (docs/JOURNAL.md:626).
- Mouse: FUN_0042C170 (via relay 0x004D3E00, called synchronously from the window procedure) converts LOWORD(lParam)*640/deviceW, unsigned (move 0x0042C23F, button down 0x0042C3C5) and hit-tests widgets from the same lParam via FUN_005025D0 -> FUN_005045A0 -> FUN_00504310 (docs/JOURNAL.md:115, :753). Cursor in interface units at 0x008DC30C/0x008DC310 (JOURNAL.md:756).
- HUD primitives take x on the stack and centre with x - [0x0072637C]/2; text primitive scales by [0x0072637C] (0x004B09EC); keypad buttons sized W/16; HUD hover-tests use its own computed x; battle buttons/quests act on hovered id 0x00725828/0x0072568C; keypad click boxes at 0x0086C330 (docs/JOURNAL.md:743-752).
- PEMF fix approach: redirect all 24 E8 calls to set-frustum through an ECX-preserving stub; world Hor+ (l/r x 3W/4H); UI height-fit (t/b +/-0.375, l/r -/+0.375*W/H); mode list replaced at its one outside call 0x004B3631; mouse X remapped from centred 4:3 area in a window subclass (docs/JOURNAL.md:129-135). Pirates! Unbound (Steam reference) hooks 0x004CCE74 and 0x0042C170 instead (docs/JOURNAL.md:65-92). Observed at 1920x1080: UI l/r -/+0.6667, t/b +/-0.375; world l/r -/+0.4418, t/b +/-0.2485 (JOURNAL.md:159).
- Two frustum call sites arrive already sized from the screen (0x0046F488, 0x004D975D) (JOURNAL.md:445).
- Full-screen art: 640x480 backdrop quads (textured XYZ|DIFFUSE|TEX1, x +/-320, z +/-240, map backing z -200..240), 642x242 dialogue fade; DXT-compressed full-screen quads are paintings, other textured full-screen quads are frame copies (a copy of the frame laid back over the screen as a 640x480 quad); dialog-card world-behind frame copy is an ordinary texture, not a render target (docs/JOURNAL.md:182, :208, :350, :369).
- Town menu is a scene file tm_<n>_menu.nif with its own Camera01 (FUN_004108A0, activation FUN_004AE5B0); DAT_008CADEC holds it; ShowMessage zeroes it on close (0x00410CFA) (docs/JOURNAL.md:212).
- Dialog frame is nine pieces (64x64 DXT5 atlas DAT_008E66F0) created by FUN_004881B0 via FUN_004AF080; at 16:9 the two top corners vanished because PEMF's camera correction skipped the Update -> stale culling planes (docs/JOURNAL.md:449-501). "Which ship shall we attack" box at y = ScreenH/16 + 1 (0x0047336D).
- 62 32-bit modes on the test machine, 1440x1080 twelve times (one per refresh rate); adapter lists 1440x900 after 1920x1080 (docs/JOURNAL.md:196, :241).

## Input: mouse, keyboard, keymaps

### Mouse input path in the original [widescreen / render slice]
- Every mouse message reaches the handler FUN_0042C170 through the relay at 0x004D3E00 (inside the window procedure, synchronous), carrying the Windows lParam. Both the UI cursor and the widget hit-test FUN_00504310 are computed from that lParam (WS:45-51; W:272-273).
- Cursor conversion: LOWORD(lParam) * 640 / device width, unsigned, so the cursor never leaves 0..640. Sequence `movzx eax,bx / imul eax,[0x0072637C] / cdq / idiv [0x008CAC18]` (17 bytes, lParam in ebx, result eax) at 0x0042C23F (move -> 0x008DC30C/0x008DC310) and 0x0042C3C5 (button down -> 0x0086C33C/0x0086C340, used for click tests) (W:265-268; HC:159-165).
- Gamepad cursor path 0x0042CC60 clamps to 0..640 (W:274).
- Widget hit-test 0x00504310: x = (px/W - 0.5)*1024 (fmul operand 0x0050436D), y = (1.0 - py/H - 0.5)*768 (0x005043C8) (W:94-99).
- Four X/Y operand pairs read the 1024/768 constants: hit-test 0x0050436D/0x005043C8; second screen->plane 0x00503985/0x005038ED; drag math 0x0050C7EF/0x0050C841 (fdivr before, fsub [esi+0x298] after = widget stored x); 0x0050CAFC/0x0050CB40 (fdivr before). Five more 1024 refs at 0x00446BD1-0x00446D5F are another subsystem (fadd [const], no divide) (W:108-136).
- WM wheel messages carry screen coordinates, the rest client coordinates (WS:451-453).

### Input / keys [storms, wind, audio, combat, pirate start, keys]
- The sailing view dispatches some keys as raw virtual keys, not through KeyMap.ini: `add ebx,-9; cmp ebx,0x69; ja; movzx ecx,[ebx+0x473968]; jmp [ecx*4+0x473934]` at 0x00472D74. 'A' = slot 5 = load "arrival" (the port-arrival autosave) via FUN_004022e0; 'L' = slot 6 = load "quick"; 'S' = slot 8 = FUN_00401ee0 save "quick"; default slot 0x0C -> 0x00473731 does nothing. 'W' and 'D' are not in the table (sailkeys.h:12-40, 68-71).
- KeyMap.ini `QuickLoad_L` / `QuickSave_S` entries belong to a different handler. Rebinding them does not change the raw table (sailkeys.h:33-37).
- Space is also read straight from the keyboard while sailing: "enter the nearest port" when close to one. KeyMap.ini cannot rebind it (KeyMap_WASD.ini:18-26).
- The stock sailing key table leaves B C E G H I J K M N O Q R T U X Y Z free (keys.ini:5).
- KeyMap.ini names carry the original default key as a suffix (e.g. `TurnLeft_Num4`, `AttackShip_a`, `QuickSave_S`). Sections: Battle, Dance, Duel, Fight, Menu, Sail, Shell, Sneak (KeyMap_WASD.ini:10-12, 28-111).
- PEMF's own bug, a useful warning: binding 'A' to steering also loaded the arrival save. The symptom was being teleported to a port with "Game loaded." (sailkeys.h:5-31).
- Code writes must happen only from the first safe point. The Steam build's packer checksums its image while unpacking and reports "Application corrupt." otherwise (sailkeys.h:53-55; wind.h:42).

### Input / keys [JOURNAL and other docs]
- Sailing view raw-key table 0x00473968 (Tab, Esc, Space, +, -, =, A, L, P, S, num1, num8, F3) bypasses KeyMap.ini: A loads the "arrival" autosave (written on reaching a port), L quick load, S quick save, Space enter nearest port. KeyMap.ini's QuickLoad_L/QuickSave_S entries have no say over that table (docs/JOURNAL.md:901, docs/RELEASE_NOTES_0.2.6.md:11-36).
- KeyMap.ini action names carry the original default key as suffix (content/PEMF/KeyMap_WASD.ini:10).

## Text, message and dialog system

### Text / message / dialog system [src/core/game.h]
- AddText (0x4F6090) is printf-style with named @-tokens consuming varargs left-to-right like printf conversions; requires esi = message-buffer object 0x8E9F58; the wrappers do not set it, the game holds esi across compose -> wrap -> show (src/core/game.h:31, 42).
- AddText REPLACES the message buffer; a whole prompt (body + every option line) must be one string (src/core/game.h:799).
- Choice prompts: options are lines of the message text, each beginning with a single space and ending '\n'; the renderer turns them into selectable rows and returns the 0-based index. Verified at the landing-party prompt 0x4692DA; decline is listed first by convention, "Yes" = index 1 (src/core/game.h:785, 905).
- AddText1 / mode 1 is a different system: the persistent town menu, 53 leading-space option strings (src/core/game.h:624, 796).
- @CITYNAME consumes three arguments (a 12-byte three-dword name record at 0x8DBD08 + city*12), not a string pointer; passing one leaves two reading stack garbage (src/core/game.h:339).
- @NATIONALITY for a city is a signed byte (movsx before push) (src/core/game.h:1685).
- @ITEM is a __VAR lookup into the [ITEM] list parsed from text.ini at runtime; an index past the end is believed unguarded (src/core/game.h:1970).
- The message text 0x869B48 is reset by the game with `DAT_00869b48 = 0` after presenting a card; composing without resetting appends to the last one (src/core/game.h:718). Anything left there is redrawn over the player's ship by the sailing render next frame, including scratch use from a plain HUD draw (src/core/game.h:1836, 1874).
- WrapText is cdecl, not stdcall: plain `ret` at 0x487CD5; MSVC deferred the `add esp,8` at the game's call site and folded it into later [esp+N] offsets, which misleads a reader into stdcall (src/core/game.h:653). Line 36 still says stdcall (internal contradiction).
- ShowMessage (0x410C50) is modal, returns the chosen option index in eax; ecx is the city index (not an art index, corrected at line 745) consumed by FUN_00410BF0 to draw the settlement's backdrop; eax form -1 = message box, 10 = non-blocking polled town-menu form returning -2 while nothing is picked (src/core/game.h:678, 713, 745).
- FUN_00430190 is the underlying modal dialog renderer, cdecl 10 args, returns 1 on confirm; it composites over the current 3D scene, so in port it shows the overworld coastline behind the card (src/core/game.h:725, 740).
- Body-only text through FUN_00430190 renders a single Continue (landing-party follow-up 0x46934D) (src/core/game.h:878).

### HUD and world text [src/core/game.h]
- DrawHudText (0x4B06C0): per-frame draw with no timer; re-issued every frame while visible; 307 call sites; eax is a register parameter, 0 at every examined site; the game sets [0x85A11C] = 0x4B immediately before (src/core/game.h:498, 1788).
- DrawWorldText (0x4AEC30) builds Gamebryo scene-graph nodes that the render walk draws, so it must be issued at BeginScene before the world is built, not at EndScene with the HUD text (src/core/game.h:77).
- a5 of DrawWorldText is an angle in binary-angle units: (close camera ? -90 : -70) * 2^32/360 (constant at 0x713600) (src/core/game.h:116).
- Ship-name label lifts by 500 map units only when the camera global is zero (0x4622C2) (src/core/game.h:1951).
- Notice strip: two plain globals (text 0x876BF8, byte TTL 0x8CA9E8); one slot, no queue; posting overwrites the game's own news; game sets TTL 100 and the sailing render decrements per tick (src/core/game.h:209, 1142).

### Message / text system [docs/GAME_API.md 1-1330]
- Pipeline: compose into buffer, optionally word-wrap, present; all narrative flows through it (docs/GAME_API.md:102-103).
- Tokens are printf-style named tokens consuming varargs left to right; example "Your crew of @NUM stands @HAPPY." + (40, 4) -> "Your crew of 40 stands DEVOTED." verified in game (docs/GAME_API.md:107-127).
- Wrong arg count does not error; reads next stack slot (docs/GAME_API.md:131-133). @CITYNAME takes 3 (a three-word record), shown by the sailing render asm at 0x00462548 (docs/GAME_API.md:143-163). PEMF's content loader refuses tokens not in its verified table (docs/GAME_API.md:163-166).
- Tokens are data: text.ini (in Pak1.FPK) defines each token as section [NAME] with Type = __...; file header documents the types; TextLoadTokens maps type -> kind 0..13, unknown -> __STR (docs/GAME_API.md:174-180).
- Arg count fixed by kind in TextExpandTokens: kinds 0-3 one arg (int, char*, char, or __VAR 0-based index into the token's Value = list); kinds 4-13 three args = name record {int gender; int plural; string text}; string is the engine string with length at ptr-4; undefined @WORD left as written, takes no argument (docs/GAME_API.md:181-190).
- 72 tokens enumerated by kind; agrees with hand-verified counts; value count for __VAR tokens is in text.ini (docs/GAME_API.md:191-205).
- Message buffer capacity 4096 bytes, set by InitEngine; TextFormat bounds strncpy/strncat to capacity-1 so the game cannot overrun it (docs/GAME_API.md:209-214).
- Mode 0 replaces, mode 1 appends (strncat): town menu builds rows one line at a time; mode 1 useless for a one-piece modal card (docs/GAME_API.md:215-219).
- Grammar pass (gender/plural agreement) gated by [0x008CAD04]; arg counts unchanged (docs/GAME_API.md:220-222).
- esi must equal 0x008E9F58 across the whole compose -> wrap -> present sequence; the game sets it once at top of the calling function; setting it per-call and restoring makes WrapText access-violate (docs/GAME_API.md:238-243).
- WrapText is cdecl (plain ret at 0x00487CD5); game call sites show no add esp,8 because MSVC folds deferred adjustment into later [esp+N] offsets (0x0046932B add esp,0x30 cleans 40 bytes renderer args + WrapText's 8). Misread as stdcall -> pop esi takes an argument, ret jumps into it, 0xC0000005 (docs/GAME_API.md:247-253).
- Reset between events with *(char*)0x00869B48 = 0, the game's own idiom after every card (docs/GAME_API.md:263-264).

### Dialogs [docs/GAME_API.md 1-1330]
- ShowMessage eax selects form: -1 modal card (blocks, returns -1), 10 polled town menu (renders one frame, returns -2; called one-shot it flashes) (docs/GAME_API.md:270-278).
- Appending options to an eax=-1 card does not make them selectable (docs/GAME_API.md:280-282).
- Options are lines of the message text: body, then one line per option each starting with a single space and ending '\n'; renderer returns 0-based index. Ground truth: landing-party prompt at 0x004692DA, WrapText(0x2c, 0), FUN_00430190(screenW/4, screenH/8+1, "snap", 0,-1,0,0,-1,0,0), result 1 = second option (docs/GAME_API.md:286-301).
- "snap" is a sound-effect name; empty string = no sound (docs/GAME_API.md:303).
- AddText per option leaves only the last one: bodyless card with single Continue, returns -1 (docs/GAME_API.md:305-308). A card with no leading-space option lines renders a single Continue (docs/GAME_API.md:320-321).
- Emit option text literally, never through %s: engine formatter uses @-tokens and printf conversions cannot be assumed (docs/GAME_API.md:323-324).

### Flags, emblems, textures [docs/GAME_API.md 1-1330]
- Custom flags/sails are enumerated, so adding files needs no mod: FUN_004B00E0 splits filter on ';' (flag_*.dds;flag_*.tga), scans game custom\ and profile Custom\ with FindFirstFileA, de-duplicates, appends to resizable array (docs/GAME_API.md:961-966).
- Counts read 0 until Options -> Change Sails and Flags first opened (lazy scan); measured 11 flag files -> 11, 8 emblem files -> 8 (docs/GAME_API.md:973-974).
- Picker FUN_004B7C70 (Options case 0x212): three thumbnails, 1 % count, carousel not cap; persists by name as CustomFlag/CustomSail in Config.ini (docs/GAME_API.md:976-979).
- Player's flag is one texture pointer 0x008E8FB4, re-applied by FUN_004AF760 every time round; verified in game across repeated swaps and restore (docs/GAME_API.md:983-994).
- AssetExists/LoadTexture take the name in ESI, end in plain ret; eax = 0 loader requires .dds and picks format; bare filename works, verified across all eleven flags (docs/GAME_API.md:1001-1009).
- Engine objects refcounted: count dword at +4, zero calls vtable[0](1); ownership sequence load -> store -> AddRef(new) -> Release(old); capturing a texture without a reference crashes the game because the picker releases each as it scrolls away (docs/GAME_API.md:1026-1037).
- Nation flags are five fixed meshes (FUN_0046BAA0); custom nation art possible by retexturing a live node; sixth nation not possible (five hardcoded slots) (docs/GAME_API.md:1041-1053).
- Ship record +0x04 is not the player's flag: cycling it changed nothing; reads 0 (Spanish) under English; player's nationality field vestigial, four careers under four crowns all read 0. Flag and nationality are unrelated systems; engine has no concept of false colours (docs/GAME_API.md:1067-1082).

### Notice strip / text [docs/GAME_API.md 1330-3428]
- Notice strip = two globals, verified in game; countdown byte set to 100 and decremented per tick; 256-byte buffer measured via next referenced global; game's FUN_004600A0 strcpy unbounded (latent overflow in the original); PEMF caps at 200 (2038-2079).
- Strip wrap width 0x20 = 32 columns (2106-2108); text colour 0xFF1A3E1A dark green (2093).
- One slot, last-write-wins, no queue: gate on counter == 0 (2110-2118).
- Engine formatter never calls printf-family (0 call sites in 0x4F5000-0x4F8000) (3125). WrapText at column 44 verified (3119).
- Tier names for @HAPPY are not in the exe; they come from text.ini, which is not loose-file overridable (2738-2742).

### Sailing master "far out to sea" card [docs/GAME_API.md 1330-3428]
- Timer, not map bounds: tick counter, (B+1)*500 interval, FUN_0045B890 speaks if nearest port distance >= 12 (60 leagues; leagues = distance*5); re-arms +250 quiet, +99999 spoke (3290-3315). List function FUN_0045FCB0 scans 44 cities unless Pirate mask (3322-3326).
- Reopened 2026-08-12: original measurement sampled open water only; "a measurement only closes the case it actually sampled"; suspect tick rate or 0x008B98D4 reset by FUN_00471E00 (3352-3378).
- Latent PEMF defect: five setters take unchecked index; __try/__except does not catch writes into valid memory (3396-3404).
- City record starts at 0x00860B68; CityRecords/CityFlags constant 0x00860B70 is +8 (flags) (3408-3413). City coords in thousands of map units; engine IMUL 0x3E8 to compare (3414-3417).
- Done 2026-10-16: sailmaster.h replaces call at 0x0047376D; farOutLeagues default 150 (3422-3428).

### Sailing master's "far out to sea" card [storms, wind, audio, combat, pirate start, keys]
- Timer at the sailing loop tail (0x00473749): INC [0x0085A154]; CMP against ([0x0085A158]+1)*500 + [0x008B98D4]; CALL 0x0045B890 (sailmaster.h:36-40). Inside, the function always sets due = tick+250, and sets due = tick+99999 only when it speaks. The gates are [0x0085A158]==0, FUN_00405D90()>11 (60 leagues; 1 unit = 5 leagues), and [0x0085A164]>=0 (sailmaster.h:42-48, 203).
- 0x0085A154 is a monotonic game clock, advanced only by 0x0047246D in a catch-up loop. The due value is rewritten by 0x00471F41 on entering the sailing view. A zero write there would make the card fire after every return to the view (sailmaster.h:158-169).
- FUN_00405D90 reads a different city-position table (0x00860B68 + c*32, in thousands of map units, multiplied by 1000) from the 0x0085B170 stride-16 table. The decompiled form looks like a scale bug but is not (sailmaster.h:69-91).
- Playtest finding: the card is right by its own rule (from 3 to 13.8 units off port in 80 s, spoke at 12). The complaint is that 60 leagues from a port can still be in sight of islands (sailmaster.h:237-242). The investigation method was to log the card's own table and arithmetic next to PEMF's, and to detect a fire from a jump in due of more than 250, without hooking (sailmaster.h:14-31, 50-52, 178-180).
- 0x0085A158 has several roles across files: wind target factor (wind.h:63), card gate (sailmaster.h:65), card threshold term, and reach factor in game.h.

### Text / message system [town, market, crew, suspicion, session, proxy]
- AddText formatter is @-token based and never calls printf-family (zero vsprintf/sprintf/_snprintf call sites in the formatter region), so '%' in text is safe; tokens consume varargs positionally; text must be 7-bit ASCII. src/core/content.h:12-26
- Token slot counts (only those read from disassembly are allowed): @NATIONALITY 1, @CITYNAME 3 (three-word name record), @LOCTYPE 1, @HAPPY 1 (0-4 mood), @NUM 1. src/core/content.h:239-249, 298-299
- Morale level names come from @HAPPY out of text.ini, "the one data file the engine will not read loose from disk". src/core/crewmorale.h:11-13
- Options are lines of the message string each starting with one space; menus composed by the game run ~200 bytes; MessageText (0x00869B48) capacity never measured. src/core/townmenu.h:66-75, 166-183
- The HUD drawer uses the shared buffer 0x00869B48 as scratch, so merely drawing leaves text in it, and the next sailing render paints it over the player's ship; the game re-composes immediately before each of its own draws, so an empty buffer between frames is what it expects. src/core/content.h:1524-1536, 1298-1303
- The engine CENTRES text on the x it is given, in interface units (ScreenW x ScreenH 640x480, copied by SetResolution from 0x0072637C); no width query. src/core/content.h:1295, 1308-1317
- Notice strip: text not wrapped to the parchment by the engine; the game's own post FUN_004600A0 wraps to 32 columns first (WrapText(0x20,0)). src/core/content.h:1128-1141
- Item names: [ITEM] in text.ini, indices 0-6 Gold/Food/Luxuries/Goods/Spice/Sugar/Cannon; engine lookup for index 7 "may well not be bounds checked". src/core/core.cpp:3005-3009, 2751-2757, src/core/market.h:11-12

### Text / dialogs [JOURNAL and other docs]
- AddText (0x004F6090) REPLACES the buffer; whole prompt must be one string (docs/DEVELOPER.md:463). esi held across whole message sequence (DEVELOPER.md:452). WrapText is cdecl (DEVELOPER.md:453).
- Engine formatter never calls printf: zero vsprintf/sprintf/_snprintf call sites in 0x4F5000-0x4F8000; % is literal; risk is @-token over-consumption; @ITEM past end of its list access-violates, no bounds check (docs/DEVELOPER.md:140, :459).
- Text system: 72 tokens, 4,096-byte message buffer, AddText replace vs append mode (docs/RELEASE_NOTES_0.3.0.md:64; detail in GAME_API.md).
- Item names and morale tier names come from text.ini (@HAPPY), not the exe (docs/CREW_AND_OFFICERS.md:57, ROADMAP.md:281).
- Menu renderer shows six selectable lines (from PEMF's own docs, not disassembly; open question) (docs/CREW_AND_OFFICERS.md:163, :329).
- ShowDialogDirect clears the card picture on the way out (0x00431127 sets 0x00725408 = -1) (docs/JOURNAL.md:690).
- Trinket seller: AddText, WrapText(0x30, 0), item picture 0x0042F7D0, ShowDialogDirect at 0x00409AEF; two options when purse covers price (EBP), else none ("Unfortunately you only have ..."); result 0 = bought: purse -= price, item level byte 0x00869B20[item] += 1 (docs/JOURNAL.md:683-689).
- Town menu in a village/mission remaps the raw row after present (1 -> 2, higher +3) (docs/JOURNAL.md:693).
- Port-trade refusal FUN_0040FE00(edx=city): only Spanish ports ever refuse ("We do not trade with @NATIONALITY heretics") (docs/JOURNAL.md:808).

### Text system [re/ experiments and scripts]
- AddText 0x004F6090 (flag 0) and 0x004F60B0 (flag 1) are printf-style formatters with @tokens. esi must be the msgbuf object 0x008E9F58, and the wrappers do not set it. Formatter core: 0x004F60D0, `__fastcall(ecx = fmt)(void* varargs, int flag)`. Call counts: 740 sites / 96 callers and 416 sites / 47 callers (re/out/offsets.json:14-31).
- WrapText 0x004879F0, `cdecl (int width, int mode) -> lineCount`. It pulls the text via FUN_00412F10, wraps with FUN_004F22C0(&s, width), strcpy's into 0x869B48 and returns the line count (re/out/offsets.json:77-79).
- MeasureText 0x00509500 walks glyph widths at font+0x44 and handles `\n` and `<` markup. FitTextToWidth 0x00487E90 widens the wrap by 2 until the text fits in 3 lines (re/out/offsets.json:82-89).
- Call-site VAs in offsets.json point at the start of the argument setup, not at the CALL. Example: divide_plunder setup is at 0x00410321, the call at 0x0041032A (re/out/offsets.json:137).
- The original's `text.ini` (in Pak1.FPK) defines the substitution tokens. Each `[KEY]` has a Type: __NUM, __STR, __CHAR, __INITIAL, __VAR, __GEN, __PER, __MALE, __FEMALE, __NEUTER, __MP, __FP, __NP, __SING or __PLUR. __VAR keys list Values, one permutation per value, and can be linked. __GEN-family values carry an FTextGenVarData (string, gender, plurality) (re/experiments/trade_goods/text.ini:1-75). Every section was emitted as an enum or list.
- The copy of text.ini in the repo has `[ITEM]` with 8 values, ending in `Rum` (text.ini:185-194). The README's probe read 7 stock names, Gold..Cannon, and index 7 raised an AV (trade_goods/README.md:77-80). The README says nothing about where the copy came from.
- `@ITEM` is not bounds checked: an index past the list access-violates (0xC0000005). The engine's trade screen iterates items 0-5 only (trade_goods/README.md:30-32, :20-22).
- Gold/plunder 0x00869AB4 is slot 0 of the 7-entry contiguous cargo array. The next value after the block is used for something else, and 82 code sites read the block (re/out/offsets.json:42; trade_goods/README.md:8-11).

### Notice strip, HUD [re/ experiments and scripts]
- The game's post is FUN_004600A0: WrapText(32 cols), then strcpy 0x869B48→0x876BF8 (char[256], unbounded copy from the 4096-byte compose buffer, a latent overflow), then ttl byte 0x8CA9E8 = 100. It is called at 0x0044E91B after the news composer. The ttl is decremented in FUN_004612B0 at 0x004633B3. There is one slot and no queue (re/out/offsets.json:97-135).
- The overworld HUD 0x004741B0 draws Fame, knots, crew, date and the strip ('tornPaper.dds', colour 0xFF1A3E1A via FUN_004B06C0) (re/out/offsets.json:102-104).

## Main loop, timing, screens, session state

### Screen state [docs/GAME_API.md 1-1330]
- Section "a dead end" (docs/GAME_API.md:632-645) says ScreenId/ScreenDepth are not usable, samples pointer-like (0x1000EF5F x120, 0x1000EF7A x4, 0x1000FF5F x1). Later section (docs/GAME_API.md:762-783) says that conclusion was too strong and the pair is a stable per-screen signature; values differ entirely from the dead-end samples. Self-contradictory within the doc.
- Battle row 0x8FFFEFFF/0x8FFFFFFF depth 4-5 (docs/GAME_API.md:773); game.h says this signature is the boarding duel and a naval battle reads as overworld.
- "Am I sailing" heuristic: in a career and position changed within 2.5 s; validated over ~10 min; pausing at sea reads as not sailing (docs/GAME_API.md:649-658). Superseded by self-calibrating signature learning: motion used to learn the signature, never to be the answer; fails closed; >4 overworld signatures logs a warning; battle deliberately not learned (own ship array, overworld position frozen) (docs/GAME_API.md:776-793).

### Career / screens / saves [docs/GAME_API.md 1330-3428]
- Depth alone indicates career presence; crew count does not return to zero on leaving a career (1897-1914).
- Starting a new career reads a save file, indistinguishable from a load by file access; Load/Save screen opens every save to list them; PEMF fingerprints the career instead (1916-1924).
- New-career order: default settlement records copy, tavern, settlement generation, career setup (2913-2934). Tavern picks random colonial city < 0x2C, size >= 5, economy >= 0x32, flags & 0xC0000000 clear (2920-2921). Starting stats rows (crown + era*4)*16, era = (year-1600)/20 (2931).
- Player outfit PC_%s_%c.dds with nation letters "SEFD"; Pirate (4) letter byte is 0 -> untextured pink; only pc_<rank>_{s,e,f,d}.dds ship (2936-2942).
- .pirates_savegame format not examined (3153-3154).

### Hooking model / main loop [town, market, crew, suspicion, session, proxy]
- Four IAT hooks, no inline patching in the original design: WINMM!timeGetTime (cheap tick, triggers only POST), USER32!PeekMessageA (safe point, queue drained), KERNEL32!CreateFileA and CreateFileW (save/load detection). src/core/core.cpp:10-14
- Safe point = the main loop's PeekMessageA call identified by return address 0x0042E206+6 = 0x0042E20C; modal dialogs run their own nested pumps from elsewhere and must not be mistaken for it. src/core/core.cpp:300-303, src/core/events.h:10-14
- timeGetTime is called from ~84 sites, many times per frame; presenting modals from it re-entered the game from unpredictable stack depth. src/core/events.h:3-8, src/core/core.cpp:2642
- Pirates!.exe imports CreateThread and _beginthreadex; its worker threads also call timeGetTime, so PEMF latches the first thread as the game thread. src/core/core.cpp:2624-2636
- The exe imports BOTH CreateFileA and CreateFileW; saves may go through the wide path. src/core/core.cpp:2945-2947
- Hooks are tried by name first (GOG), then by absolute IAT slot (Steam: import name tables destroyed, slots populated at runtime). src/core/core.cpp:3056-3073
- All code writes (call redirections: storms, wind, sailmaster, hunter leash, flag trader, market, combatfx, piratestart, town menu, render, widescreen, hudcorners, sailkeys) happen only at the first safe point. src/core/core.cpp:418-452
- Call-redirection technique: check byte 0xE8 and that s+5+rel32 equals the expected target before rewriting (flag trader, market, leash). src/core/flagtrader.h:189, src/core/market.h:244, src/core/suspicion.h:613
- Alt-tab out of fullscreen D3D9: device lost; the game spins calling Present ~8,000 times/s and never reaches BeginScene; the safe point is that same loop. src/core/core.cpp:465-470
- Vanilla Pirates! survives a fast alt-tab; PEMF did not; Sleep(1) in the pump (0.2.5) delayed WM_ACTIVATEAPP / display-mode messages and caused a deadlock on Reset; PEMF now does nothing while not foreground. src/core/core.cpp:355-378, 491-501
- A modal card runs a NESTED message loop that renders, so EndScene/BeginScene hooks are re-entered during dialogs. src/core/core.cpp:826-839
- Game world-text call builds scene-graph nodes, so anchored text must be issued at BeginScene; 2D HUD text at EndScene. src/core/core.cpp:846-849

### Screen state / career detection [town, market, crew, suspicion, session, proxy]
- Signatures (ScreenId, ScreenDepth): overworld 0x0FFFEFDF/0x0FFFFFDF d3, town 0x0FFFEFFA/0x0FFFFFFA d3, Load/Save 0x0FFBE770/0x0FFBE750 d4, main menu 0x0FFFEFF0/0x0FFFFFF0 d1, top-bit 0x8FFFEFFF/0x8FFFFFFF d4-5. They read as a bitfield, one bit of the overworld id flickers. src/core/triggers.h:55-70, 94-97
- Measured 2026-08-12: the top bit marks the BOARDING duel, not a ship battle; a naval battle keeps the overworld signature, and the overworld position stayed frozen during the fight (contradicting the earlier "a battle moves the ship" note). src/core/triggers.h:105-153, 511-520
- BattleActive 0x0085A118: set at 0x0047A07B in FUN_0047A040, cleared at 0x0045F996, exactly two writers; stays set through boarding. src/core/triggers.h:155-171
- Depth 1 main menu, 2 character creation, >=3 career (3 sailing/towns, 4 Load/Save, 4-5 battle). src/core/session.h:182-198

### Imports, threads, main loop [JOURNAL and other docs]
- Exe imports CreateThread and _beginthreadex; worker threads call timeGetTime (observed: thread 8368 alongside game thread) (docs/ARCHITECTURE_REVIEW.md:18, :224). Mss32 and binkw32 call timeGetTime through their own IATs.
- timeGetTime has ~84 call sites in the exe, called every frame (docs/DEVELOPER.md:213, docs/ARCHITECTURE_REVIEW.md:118).
- Exe imports both CreateFileA and CreateFileW; saves go through the ANSI path; no CreateFileW save ever observed (docs/ARCHITECTURE_REVIEW.md:250, :287).
- Exe statically imports VERSION.dll and uses only 3 of its functions; d3d9.dll imports GetFileVersionInfoW (docs/DEVELOPER.md:182-188).
- Main loop FUN_0042E1D0: PeekMessage/TranslateMessage/DispatchMessage then per-frame work; return address 0x0042E20C of the PeekMessageA call is the top of frame; modal dialogs run a nested pump from a different PeekMessageA site (docs/ARCHITECTURE_REVIEW.md:65-76, docs/DEVELOPER.md:81).
- When alt-tabbed away the game does not idle: it spins calling the graphics driver ~8,000 times a second drawing nothing (docs/RELEASE_NOTES_0.2.5.md:40).
- Render-hook EndScene measured 57,221 calls in 15 s in town vs ~3,000 while sailing (docs/ARCHITECTURE_REVIEW.md:472).
- Game reads no cursor position directly (ScreenToClient only, no GetCursorPos); all mouse input arrives via window messages (docs/JOURNAL.md:173).

### Screens [re/ experiments and scripts]
- The ScreenId 0x007263BC + ScreenDepth 0x00726A84 pair is a stable per-screen signature; see the enum (screen_state/README.md:93-109). The values read as a bitfield, not an enum. In the town code: `DAT_007263bc = (&DAT_007268f4)[DAT_00726a84 * 4]` (game.h, cited by the README's argument). Depth alone cannot tell town from sailing.
- Projection matrices, for reference (screen_state/README.md:67-80):

  | Camera | _11 | _22 | _33 | _43 |
  |---|---|---|---|---|
  | UI | 2.0 | 2.6667 | 2.5 | -1440 |
  | World | 3.0178 | 4.0237 | 1.0001 | -10.001 |

  _33 discriminates the two; both have aspect 1.3333. At BeginScene the transform still holds the UI camera in 140 of 142 samples.
- 0x0085A11C reads 100 on every screen, the main menu included (screen_state/README.md:82-89).
- The battle has its own ship array, and the overworld position stays frozen throughout (screen_state/README.md:132-134).
- Measured EndScene rate: 57,221 calls in 15 s in town against about 3,000 while sailing (nations/README.md:227-229).

### Main loop / timing [re/ experiments and scripts]
- There are about 84 timeGetTime call sites, and the IAT slot is 0x006C0430. find_safe_point searched 0x0042C000-0x0042F000 (main loop FUN_0042E1D0) for a timeGetTime call whose return address marks a safe point (re/scripts/find_safe_point.py:1-16).

## Save format, career state

### Save format [src/core/game.h]
- The save serializer FUN_00401400 pushes (address, size) for every persisted block and calls read-or-write on each: player record 0x869A70/0xD8 (or staging 0x72C6B8/0xB8 when the mode word is 2 = character creation), relations 0x100 bytes, ship array 0x45C00 bytes (src/core/game.h:447, 464).
- Career start copies the staging buffer into the player block with two rep movsd (0x401BA6), then zeroes the odd (high) bytes of the reputation and rank arrays (src/core/game.h:437).

### Save format [docs/GAME_API.md 1-1330]
- Save serializer 0x00401400 pushes (address, size) per persisted block; blocks: player record 0x00869A70/0xD8, pending-career 0x0072C6B8/0xB8 only in mode 2 (character creation), relations 0x0085A168/0x100, ship array 0x008142F8/0x45C00, settlements 0x00860B68/0x1000 (128 records) (docs/GAME_API.md:1161-1170).
- Ship array is 256 slots (0x45C00/0x45C), not the 24 PEMF loops walk (docs/GAME_API.md:1172-1174).
- Note: settlement save block base 0x00860B68 is 8 bytes below the CityRecords base 0x00860B70 used elsewhere; the doc does not reconcile this (docs/GAME_API.md:1170 vs 398).

### Career start / pirate start (piratestart.h) [storms, wind, audio, combat, pirate start, keys]
- New game: FUN_0042B900 case at 0x0042BDBD. Character creation at 0x00471AB0 copies default settlement records 0x007242D0 -> 0x00860B68 (0x400 dwords). Then come the tavern FUN_0046FE30 (a loop while [0x00876BE0]==-1; picking a table stores a random large colonial city of that crown, index < 0x2C), settlement generation FUN_0046C8D0(0) (villages, missions, pirate havens with nation byte 4), and career setup FUN_00471E00(0) (piratestart.h:7-34).
- Career setup chooses the start city EDI (0x00471F9B..E6). The starting-stats row index is (crown + era*4)*16 into a 20-row table of ship/crew/cannon/gold (0x0047226D). The nation cache 0x00869AA8 = crown is written at 0x004722F7, and a crown other than 0 is put at war with Spain (0x00472318). Ship position comes from the harbour direction word [city*0x94+0x85BFF6] (0..23) plus 0x0085B170, and the map position from 0x00860B68/6C (piratestart.h:23-34, 79).
- The tavern walk switch is at 0x004707BB, with table crowns {2,0,3,1}. Values above 3 take the default (no walk) (piratestart.h:17-20). The sign-up acceptance test (0x004706F5..0x0047073D) requires a large, prosperous city that is not ruined. PEMF reproduces it as size>=5, economy>=0x32, !(flags&0xC0000000) (piratestart.h:138-147).
- Bug in the original (latent): FUN_004BCD90(outfit, nation, head) builds "PC_%s_%c.dds" from the letters at 0x0070D594 ("SEFD" then 0). With nation 4 (Pirate) the name becomes "PC_Grunt_.dds", which does not exist, and the model draws pink. Only S/E/F/D textures ship (Pak0) (piratestart.h:48-60). The text says "seven callers" but lists eight addresses (piratestart.h:51-52).
- Name conflict: piratestart.h:23 calls FUN_00471E00 "career setup", while sailkeys.h:12 calls FUN_00471e00 "the sailing update" (its key dispatch is at 0x00472D74).

### Save / load [town, market, crew, suspicion, session, proxy]
- Game saves are `<name>.pirates_savegame`; detection via CreateFile (write = save, read = load). Starting a NEW career also makes the game read a save file, at the same distance in time, indistinguishable by access; the load screen listing read seven files within 13 ms; browsing slowly gives lone reads. src/core/session.h:8-42, 96-109
- Crew count does NOT return to zero at the main menu (measured). src/core/session.h:175-180
- The game keeps a single flag choice in Config.ini, global for every captain. src/core/session.h:82-85
- The game finds custom flags with a directory scan (pattern flag_*.dds, two folders, de-duplicated), run only when "Change Sails and Flags" is first opened; the loader takes a bare filename. src/core/core.cpp:1332-1342, 1461-1477

### Save / load [JOURNAL and other docs]
- Save files are `<name>.pirates_savegame`; game opens them via CreateFileA (docs/ARCHITECTURE_REVIEW.md:84-87). The Load/Save screen opens every save it lists (seven files in 13 ms); starting a new career also reads a save file (ARCHITECTURE_REVIEW.md:428, :663). Save sidecars under Proton live in the prefix `Documents/My Games/` (docs/TROUBLESHOOTING.md:163).
- Config.ini stores the custom flag/sail by name; settings `WindowWidth`, `WindowHeight` (docs/JOURNAL.md:56, ROADMAP.md:317).

## Assets, FPK, file loading, textures

### Assets [src/core/game.h]
- AssetExists / LoadTexture take the name in ESI and end in a plain ret; LoadTexture with eax = 0 requires the name to end ".dds" and picks the format itself (src/core/game.h:298).
- Custom flags/sails are enumerated at startup by a directory scan (FUN_004B00E0) into growable arrays 0x726AA8 / 0x726A90; selected names stored as engine strings and written to Config.ini (CustomFlag line) (src/core/game.h:275, 291).

### Assets / FPK [JOURNAL and other docs]
- Ten archives: Pak0-Pak7 ~100 MB (dds, nif, kf, kfm), Pak8 8.5 MB, lang0 372 KB (ship names, city names, pedia, credits) (docs/ASSETS.md:6-10). Format = Firaxis FPK also used by Civ4 (tools/fpk.py:4): u32 version 2, u32 count, entries {u32 name_len, name[round_up(len,4)] each byte +1, padding bytes([n]) + (n-1) zeros, u32 checksum, u32 tag, u32 length, u32 offset}, bodies in offset order with gaps (docs/ASSETS.md:31-56). Checksum algorithm unknown; whether engine validates untested (ASSETS.md:127-143).
- Loose-file override is per subsystem (probe of file opens incl. misses): Data\AdvancedLighting.ini and assets\data\Landscape.ini probed on disk first; custom\flag_*.dds and sail emblems on disk; Assets\Sounds\* loose; text.ini (in Pak1.FPK) has no disk probe at all (docs/ASSETS.md:105-120).
- Inherited fpkextract.py bugs: header size counted filename blocks as bytes; padding indexed by len%4 (ASSETS.md:84-89).
- Custom flags: game enumerates custom\flag_*.dds and custom\ship_sail_emblem_lrg_*.dds by directory scan into a growable array; Options picker wraps around the count; nation flags are a separate system (ROADMAP.md:313-320). Flags attach via bone_flag_*_pivot named nodes (ROADMAP.md:382).

### Flags, assets [re/ experiments and scripts]
- Custom flags and sails are enumerated by FUN_004B00E0. Filters split on `;` (`flag_*.dds;flag_*.tga`). It scans the game's `custom\` and `My Documents\My Games\Sid Meier's Pirates!\Custom\`, de-duplicates, and scans lazily, on the first opening of Change Sails and Flags. The picker FUN_004B7C70 is a wrapping 3-thumbnail carousel, reached from case 0x212 in Options FUN_004B4760. The selection is saved by name as `CustomFlag =` / `CustomSail =` in Config.ini (flags/README.md:40-67).
- Nation flags: FUN_0046BAA0 loads five meshes (textures `custom\flag_spa.dds` etc.). A `custom\` folder missing the defaults gives pink flags. A sixth nation is not possible (flags/README.md:69-87).
- FUN_004AF760 re-applies the player textures at 0x008E8FB0..BC. A Config.ini custom flag overrides the faction flag on every career; this is original behaviour (flags/README.md:91-104, :273-278).
- Refcount rule: refcount at obj+4, vtable[0](1) when it reaches 0. The picker releases textures as you scroll, so a captured pointer crashed the game (flags/README.md:129-153).
- The config-load path at 0x004293D7 is the load-by-name recipe: AssetExists 0x004F4ED0, then LoadTexture 0x00500850, both taking the name in esi (flags/README.md:191-219).
- Loose override is per subsystem. `Data\AdvancedLighting.ini` and `assets\data\Landscape.ini` are probed on disk before Pak1.FPK. `text.ini` is never probed. The ten FPKs (LANG0, PAK0-8) are opened once at startup, followed by Config.ini and KeyMap.ini under My Games (trade_goods/README.md:126-178).
- Map bitmaps: CaribbeanMap6/4/2.bmp at 0x00701B2C/40/54. Map render is 0x004458D0, the map bitmap loader 0x00445D40, and the map cache global 0x008DC920 (0 = needs reload) (re/scripts/map_recon.py:20-28; re/scripts/map_switch_recon.py:7-10).

## Audio

### Audio [src/core/game.h]
- FUN_00488A80 plays sound id at a world position via the audio manager [0x8ECD78]; sailing render uses it for ship hails (src/core/game.h:47).

### Audio [docs/GAME_API.md 1330-3428]
- Music ducking via the four volume globals + FUN_004D4480; never capture your own zero as the player's setting (1394-1413).
- Miles Sound System, 71 AIL_* imports, contiguous IAT; all Miles calls are FF 15 indirect from one module 0x0052C000-0x0052F800 (2184-2194).
- Single audio manager object + table of registered sounds 0x40 bytes each; game plays by numeric id; manager loads and plays (2196-2204). Confidence: decompiled, not run (2178-2182).
- Sounds resolved by constructed filename at runtime, numbered wav, wav, numbered mp3, mp3; MP3 supported (2218-2236). Sounds are loose files under Assets/Sounds/ (2238-2239).
- AIL_set_named_sample_file takes a memory image; the game reads file bytes itself (2249-2250).
- FUN_004888E0 and FUN_00488A80 are audio (proven by error string); rule: in 0x4888xx-0x4889xx read the function's own strings before naming it (2136-2164).
- Sound guard CALL 0x00412810 / CMP EAX,0x1C = positional: no sting for a far city (2157-2158).

### Audio [storms, wind, audio, combat, pirate start, keys]
- Volume settings are floats from 0.0 to 1.0, not ints: MasterVolume 0x00726388, MusicVolume 0x0072638C, SFXVolume 0x00726390, DanceVolume 0x00726394. The settings writer FUN_004D2170 writes them through the float writer FUN_004F9AC0 (also used for Gamma) (gameaudio.h:6-15). stormaudio.h had called 0x00726388 "sound", which gameaudio.h:17-20 corrects.
- FUN_004D4480 (cdecl void, sig 8B 0D C0 D4 8E 00 33 C0) copies the four globals into the live channel array. The settings screen calls it when a slider moves (gameaudio.h:64-70).
- The game writes Config.ini from these globals on exit, so a music duck left in place is persisted (MusicVolume = 0.000000 found in a real Config.ini) (gameaudio.h:30-47).
- The game's audio is Miles. The filename resolver FUN_0052CDC0 builds `<base>.mp3` and probes for it. A by-name entry point for clips outside the pre-registered sound table needs the audio manager `this` plus the lower-level loader, which is unfinished (audiomix.h:6-13). MCI `setaudio volume` reports success and reads the value back, but does not change the gain (audiomix.h:15-24). PEMF uses XAudio2 + Media Foundation instead.
- Battle music boundary: a boarding duel and the boarding menu have the game's own music and are not "ship battles" (battlemusic.h:7-10; storms.ini:316-317).

### Audio [JOURNAL and other docs]
- Game uses Miles Sound System; play-by-id core 0x0052F700 with wrappers 0x004A06C0, 0x004A07C0, 0x00528E70, 0x00528EE0; positional 0x00488A80 used for ship hails (ROADMAP.md:128-137). Game has a MusicVolume setting (storms.ini:197). MCI setaudio volume reports success and reads back but does not change volume (docs/ARCHITECTURE_REVIEW.md:649).

### Audio [re/ experiments and scripts]
- PlaySoundCue 0x004888E0 is audio. Its own error string at 0x00709E20 reads "The audio manager has not been properly initialized yet". Sound ids: 0x2A news sting, 0x39 card. FUN_00488A80 is the spoken-callout entry (re/out/offsets.json:91-94).
- Volume globals: 0x00726388 sound, 0x0072638C music, 0x00726390, 0x00726394. FUN_004D4480 copies them into the live channel array at 0x008ED4BC (stride 8). MusicVolume was identified through the settings writer at 0x004D260F, which pushes key 0x0070C948. To duck: save the value, write 0, call apply, then restore in reverse. Never capture your own zero as the saved value (re/out/offsets.json:348-356).
- Sound tracing method: Miles imports are `FF 15 <IAT slot>` calls. Wrappers were found by attributing those calls and the `.wav` (0x0070AB88) / `-%03d.wav` (0x00712F68) references to enclosing functions, with function starts taken from CC padding, then walking E8 callers upward. The Miles wrappers cluster around 0x0052Dxxx. The key APIs are AIL_allocate_sample_handle, set_named_sample_file, start_sample, init_sample, set_sample_volume_pan and set_sample_loop_count (re/scripts/trace_sound.py:75-82; re/scripts/trace_sound2.py:1-8, :82-85).
- Storm cue strings NAV_THUNDER_LOW/MEDIUM/HIGH are at 0x0070B814. The files `Assets/Sounds/sailing/Storm.wav`, `StormBoom.wav` and `StormYell1/2/Neg-NNN.wav` are loose on disk (re/out/offsets.json:297-305).

## Weather, wind, sailing

### Weather [docs/GAME_API.md 1-1330]
- Storms and clouds are prefab instances drawn by the overworld tick FUN_004612B0, positioned every frame by FUN_004BBC80, registered at startup by FUN_00429610 (docs/GAME_API.md:1178-1180).
- Two cloud prefabs: cloud00.nif fair-weather vs stormcloud_sound.kfm storm; registered on adjacent lines; first attempt scaled the wrong one (docs/GAME_API.md:1184-1193).
- Drawn size = scale * 0.01 via node+0x68 (docs/GAME_API.md:1205-1208).
- Patch sites for storm/cloud size and height and slot count; storm pair is six bytes, replaced by imul edx,ebx,imm32 (69 D3 imm32), same registers, no code displacement (docs/GAME_API.md:1214-1225).
- Three weather slots is a hard ceiling: x and y position arrays are 12 bytes apart; count 4 writes x into y; slot 0 is the storm's (docs/GAME_API.md:1229-1241). More storms would need calling FUN_004BBC80 directly at jittered offsets (unproven) (docs/GAME_API.md:1242-1245).
- 0x00725678 feeds fair-cloud scale and ship AI engagement distances; do not scale weather through it (docs/GAME_API.md:1247-1251).
- StormIntensity FUN_0045FA70: returns 128000/(d + 4000); ~32 on top of storm, 14 at 5,000, 10 at 9,000, 4 far out; no hard edge; result to 0x0085A0F8 read by six sites; safe with playSound = 0 (trailing write stores back the read value); reads positions, never drawn scale (docs/GAME_API.md:1255-1278).
- Numerator 0x1F400 at 0x0045FAF6 controls drop SIZE and wind (feeds sailing update), not drop count; measured 300000 -> 27-knot winds etc.; denser rain needs particle count in FUN_0047A040 (docs/GAME_API.md:1280-1294).
- Storms seeded once relative to the player (player X/1,000,000 + 8 coarse cells, x1000) when reseed flag 0x008B996C set; never move or drift; flag only ever written to zero (0x00463587, 0x00471F3A), setter is a bulk struct write not found (docs/GAME_API.md:1296-1314).
- Internal inconsistency: table says 0x008B98E4 = x, 0x008B98F0 = y (docs/GAME_API.md:1232-1233); seeding disassembly labels 0x008B98F0 storm X and 0x008B98E4 storm Y (docs/GAME_API.md:1304-1305).
- Known limitation: scaling a cloud does not scale its culling sphere, so the cloud is dropped when 20-30% off screen; Gamebryo 2.6 header ordering m_kWorldBound -> m_kLocal -> m_kWorld used to place world bound centre node+0x28, radius node+0x34 (docs/GAME_API.md:1316-1331).

### Weather / storms [docs/GAME_API.md 1330-3428]
- Gamebryo world bound: centre node+0x28, radius node+0x34 (from Gamebryo 2.6 header member order); node = *(int*)(instance+0x1C). Storm disappearing when ~20-30% off screen attributed to world-bound culling; not fixed; Gamebryo recomputes world bounds in its update traversal so the durable fix is scaling the model bound (docs/GAME_API.md:1320-1338).
- Prefab instance pool: each draw of an already-used instance allocates another; calling the draw again yields another cloud rather than moving it (docs/GAME_API.md:1342-1346). Offsets for extra draws must be fixed per frame or the front strobes (1350).
- Never skip FUN_004BBC80: used flags never clear, pool grows unbounded, exhausts the shared scene-node budget and clouds stop appearing anywhere, including the fair-weather prefab (1451-1467). Hide a storm by drawing at scale 1 (1466).
- Storm position globals: first measured as rewritten ~10x/s (1354-1356); later measured as a drifting system: latitude constant, longitude falls ~350 map units/s; a re-seed is a discontinuous jump (1415-1438). Engine seeds eight coarse cells EAST of the player (upwind; trade wind blows east to west) (1365-1368).
- Global screen-wide rain is a separate effect from the cloud's rain, drawn over clouds with no depth test (1373-1392).
- Vanilla storm scale 80; verified up to 700 with height 1100; scale 1000 at height 320 washes the screen to haze; raise height with scale (1487-1494). The cloud is purely visual (1500).
- Storm effects on ships (FUN_00467F90): see table at 1507-1513; storm state 0 clear/1 near/2 inside/3 core (1515). Wind still comes from the engine's (invisible) storm position, so PEMF holds slot 0 on its own system (syncEngineStorm) (1482-1485, 1520-1523).
- Wind: int32 angle full turn 2^32; eased each sailing tick by (target-wind)/32 toward ~90 deg; battle sets 90 deg (1531-1540). AI ships 8+ use a separate wind global written once; player and others sail different winds if only one is changed (1547-1552).
- Battle sets its own weather intensity 4..20 every entry (3011-3029); pushing it higher produced heavy, static, partial-screen rain -- turned off, storms.ini battleIntensity = 0 (3042-3055). Intensity feeds rain placement, not a simple amount (3049-3055).
- The battle scene already draws the fair-weather cloud (FUN_0047A040 at 0x0047B3CB); storm prefab only drawn on the overworld but registered globally (2958-2974). Prefab arrives as a pushed argument in battle vs ecx on the overworld (2993-2996).
- Storm music never returning after a fight was because the storm was retired mid-battle; PEMF storms no longer age while off the overworld (2951-2956).

### Weather and storms (GOG addresses) [storms, wind, audio, combat, pirate start, keys]
- Storms are drawn from two different prefabs: the dark storm prefab at 0x008CCB58 and the ordinary fair-weather cloud `cloud00.nif` at 0x008CC498. The first PEMF version scaled the fair cloud by mistake (storms.h:8-25). storms.h:3 itself still opens with "storms are instances of cloud00.nif", which contradicts storms.h:9.
- Look is set by immediates in FUN_004612B0: storm scale EBX*80 (lea x5 at 0x0046374A + shl 4 at 0x00463752, not adjacent), storm z 300 (0x0046376E), fair scale [0x00725678]*0xFA (0x0046393A), fair z 500 (0x0046395D), slot count cmp 3 (0x00463973) (storms.h:14-26, 248-284).
- FUN_004BBC80 (thiscall, ecx = prefab, 7 stack args, ret 0x1C) writes node scale `*(float*)(*(int*)(node+0x1c)+0x68) = ABS(param_6*0.01)`, so drawn scale = [0x00725678]*imm*0.01 (storms.h:28-32, 368). 0x00725678 is a shared world constant: FUN_00467F90 uses it *1000 and *0x960 for AI engagement distances, so don't scale weather through it (storms.h:34-38).
- Prefab pool: FUN_004BB4B0 walks the instances at +0x10 and allocates a new one when the current one is marked used this frame (+0x24). Calling the draw again gives another cloud. Skipping FUN_004BBC80 once it is entered leaks the pool: the scene-node budget runs out and every cloud disappears for good ("the sky is empty") (storms.h:345-349, 397-406, 500-503).
- 3 weather slots is a hard ceiling. The loop at 0x0046354A indexes parallel arrays 0x008B98E4 / 0x008B98F0, which are 12 bytes apart, so a 4th slot overruns into the other array (storms.h:231-241). The x/y naming is self-contradictory: :234-235 say E4 = x and F0 = y, while :316-317 and :1298 say F0 = x and E4 = y.
- Storm positions are in map units (the same scale as PlayerX/1000). They are built from 0x008B96B4 / 0x008B96B0 (player position / 1e6), so storms sit on a coarse grid relative to the player (storms.h:1297-1302). The engine seeds the storm about 8000 units due east (eight coarse cells east) and rewrites its position about 10 times a second. Measured drift is west at about 350 map units/s with latitude unchanged (storms.h:139-143, 208-212, 1388-1391; storms.ini:212-215, 283).
- Weather intensity: FUN_0045FA70 `int __cdecl (x, y, playSound)` returns 128000/(octdist + 4000) over the 3 slots, with +2000 on slots 1 and 2. It is about 32 on top of a storm, 14 at 5k, 10 at 9k and 4 at 28k. There is no hard edge. Calling it with playSound=0 has no side effects. It reads the position arrays, so the drawn cloud size has no gameplay effect (storms.h:1307-1328). Numerator immediate B8 00 F4 01 00 at 0x0045FAF6 (storms.h:286-300).
- 0x0085A0F8 (the intensity) is shared: the global rain multiply at 0x0047BC3C reads it, and so do 5 other sites, including the overworld tick and the sailing update (the storm push) and the wind (storms.h:295-311). Measured: raising weatherPower makes bigger drops and stronger wind (27-knot winds at 300000), not denser rain. The particle count is elsewhere, not isolated (storms.ini:118-125).
- Global rain is not emitted by the cloud. It is a separate screen-wide effect that draws over the storm. The cloud carries its own rain underneath (storms.h:94-107). Every cloud instance carries its own rain and shadow, so overlapping clouds stack darkness (storms.ini:70-74).
- Storms already cost hull through the game's own lightning; the core of a storm damages the fleet (storms.h:1294; storms.ini:78, 441-443). Exactly where storm damage, crew loss and speed effects live is "not located" (storms.h:40-42).
- Cull bound: the storm is a particle system (FUN_004C0740 rescales emitter parameters). The node bound covers the emitter (about 367 units x scale; measured 1464.28 at scale 3.99), not the particles, so a scaled cloud gets culled while still mostly on screen (storms.h:664-673). Node layout +0x28 centre, +0x34 radius, +0x38 m_kLocal is DERIVED from the Gamebryo member order. +0x68 scale is known (storms.h:626-644).
- Battle weather: the sea battle FUN_0047A040 always draws the fair cloud (PUSH 0x008CC498 at 0x0047B3CB, MOV EDX,0x3E8, CALL 0x004BBC10 at 0x0047B3D5), so a fight begun in a storm has a clear sky (storms.h:475-491). FUN_004BBC10(prefab,x,y,z,rotX,rotY,rotZ,p8,p9) -> FUN_004DADC0 rotation -> FUN_004BBC80(x,y,z,matrix,EDX,p8,p9). The scale is in EDX, not on the stack. Measured: the battle cloud sits at (16981,16000), z=100, scale 1000 (storms.h:182-197). The call-site comment at :485 labels `PUSH 0x64` "scale", which contradicts :189.
- The battle derives its own intensity at 0x0047EE97, clamped to 4..20 (the faint drizzle in every fight). The rain multiply at 0x0047BC3C reads it inside the same function (storms.h:1429-1441). Forcing it to 20 from outside gave heavy, static, partial-screen rain (storms.h:174-179).
- FUN_004BBC80 stores `*(float*)(inst+0x28) = param_8*0.001`, which looks like a 0..1000 fade (unconfirmed) (storms.h:762-765).
- Range mismatch (PEMF-side): storms.ini:25 says the stormScale range is 20-4000, but the code clamps to kScaleMax 2032 (storms.h:230). A stale comment at storms.h:1185 describes the abandoned 6-byte `imul edx,ebx,imm32` rewrite above WriteRainAmount.

### Wind [storms, wind, audio, combat, pirate start, keys]
- Wind direction is int32 at 0x007253BC. A full turn is 2^32, and 0x40000000 = 90 degrees, the trade wind blowing weather west (wind.h:6-7). There are three writers. At 0x00461E51 (every sailing tick, in FUN_004612B0, used by both the overworld and sea battles): target = 3*(DAT_008CA930*DAT_0085A158 + 0x15555540), wind += (target-wind)/32, which leaves it all but fixed. The other two are 0x0047A0C9 (battle start, = 0x40000000) and 0x0047EDE3 (wind.h:8-17).
- Readers: ship speed / point of sail (FUN_00467F90 at 0x0046885E), weather drift -(sin w, cos w)*speed via FUN_004DB210 (0x0046359C..D2), the HUD needle FUN_004741B0, and sail and wave rendering (wind.h:19-25). The wind comes FROM +(sin w, cos w) (storms.h:943-946).
- AI ships 8+ use a separate wind, 0x00725600, read at 0x00468845. It is written once, to 90 degrees, at 0x0045F99D. Only ships 0..7 (the player's fleet) read 0x007253BC (wind.h:65-70).
- PEMF patch: the 12 bytes at 0x00461E23 (A1 30 A9 8C 00 0F AF 05 58 A1 85 00) become `mov eax,[g_term]` + 7 NOPs. 3 is invertible mod 2^32 (0xAAAAAAAB), so the target can be hit exactly (wind.h:30-36, 75-76, 316-318).

### Sailing simulation, weather, wind [JOURNAL and other docs]
- Weather curve FUN_0045FA70(x, y, sound) = 128000 / (oct-distance to nearest weather slot + 4000); slots 1-2 count 2000 further than storm slot 0; stored in 0x0085A0F8 = HUD "@NUM knots"; needle turns knots/2 + 10 (docs/JOURNAL.md:263). Same value multiplies rain (drop SIZE, not count) and is read in five other places incl. the sailing update (content/PEMF/storms.ini:112-133).
- Stock storm rules in FUN_00467F90 (0x00468907-0x00468B35): ship speed includes wind x per-type factor (0x00723B0C + type*0x44), floor 200; R = DAT_00725678*2000/3; inside R speed +400, state 2; core R/(2*DAT_00869B26+3) state 3, random fleet ship +1 damage max 70 unless 0x0085A164 & 0x484; near state 1; AI inside R 1-in-3 per update +1 damage max 50; 0x00869B26 inferred Navigation (docs/JOURNAL.md:268-277).
- This CONTRADICTS earlier statements that stock storms are "purely visual" / effects "never located" (ROADMAP.md:166, content/PEMF/storms.ini:3); JOURNAL.md:278 says the August note is resolved. Release notes also say storms damage the hull "through the game's own lightning" (RELEASE_NOTES_0.2.1.md:33).
- FUN_0045FBF0 re-seeds the three weather slots within +/-10 cells of (0x008B96B0, 0x008B96B4), slot 0 offset +10; storm seeded ~8000 units due east: (playerX/1e6 + 8) * 1000 (docs/JOURNAL.md:280, storms.ini:300). Storm drifts west ~350 map units/s, latitude fixed (storms.ini:283); a value "rewritten ten times a second" was actually movement (docs/ARCHITECTURE_REVIEW.md:653).
- Wind direction 0x007253BC (int32, 2^32 = 360 deg, 0x40000000 = 90 deg trade wind); read ~20 places, written at 0x00461E51 (every sailing tick, target = 3*(DAT_008CA930*DAT_0085A158 + 0x15555540), wind += (target - wind)/32) and in the battle instance FUN_0047A040 (0x0047A0C9 = 90 deg, 0x0047EDE3) (docs/JOURNAL.md:283-291).
- Stock bug-ish: point-of-sail speed reads 0x007253BC only for ships 0-7; others read 0x00725600, written once to 90 deg (0x0045F99D) (docs/JOURNAL.md:338).
- Weather drifts with wind: x -= v*sin(w), y -= v*sin(w+90), v = DAT_00725684/16 (0x0046359C-0x004635D2) (docs/JOURNAL.md:292).
- Three weather slots is a hard ceiling: loop at 0x0046354A indexes two position arrays 12 bytes apart (ROADMAP.md:180).
- Storm vs fair-weather cloud are different prefabs (0x008CCB58 vs 0x008CC498); registered on adjacent lines with stormcloud_sound.kfm next to cloud00.nif (ROADMAP.md:156, docs/ARCHITECTURE_REVIEW.md:638). Storm scale code is lea edx,[ebx+ebx*4] + shl edx,4 (x80) with push esi and lea eax,[esp+0x60] in between (ARCHITECTURE_REVIEW.md:641-642). Global rain amount is one imul (ARCHITECTURE_REVIEW.md:651). The storm draw's param_8 is a timer, not opacity: storms cannot fade (ROADMAP.md:162). Skipping the weather draw leaks scene-graph instances (that call marks instances reusable) (ARCHITECTURE_REVIEW.md:654).
- Battle draws its own cloud, always the fair-weather prefab, at z = 100, size 1000; battle rain intensity clamped 4..20 (storms.ini:394-434).
- Sailing master card FUN_0045B890 (no args, one caller 0x0047376D) fires at 60 leagues from the nearest PORT; quiet path [0x008B98D4] = tick + 250 (docs/JOURNAL.md:343-349, storms.ini:485).
- Keypad labels from @NAVKEYHELP via FUN_00473AA0, drawn last-to-first by FUN_004B06C0; "Map" is the ninth and last (docs/JOURNAL.md:353).

### Weather (overworld) [re/ experiments and scripts]
- FUN_004612B0 is the overworld tick. Weather is drawn via FUN_004BBC80 (`__thiscall(prefab,x,y,z,rotMatrix,scale,p7,p8)`; drawn size = scale*0.01 → *(node+0x1c)+0x68). FUN_004BBC10 wraps it and builds the rotation from three binary angles. Prefabs are registered by FUN_00429610: storm 0x008CCB58 (stormcloud_sound.kfm) and white cloud 0x008CC498 (cloud00.nif) (re/out/offsets.json:238-292).
- Patch sites and their original bytes (re/out/offsets.json:249-273):

  | Site | Original | Meaning |
  |---|---|---|
  | storm scale 0x0046374A | `8D 14 9B C1 E2 04` | ×80 |
  | storm z 0x0046376E | `push 0x12C` | z = 300 |
  | cloud scale 0x0046393A | `imul ebx,ebx,250` | ×250 |
  | cloud z 0x0046395D | `push 0x1F4` | z = 500 |
  | slot count 0x00463973 | `cmp eax,3` | 3 slots is a hard ceiling: x/y arrays 0x008B98E4 / 0x008B98F0 are 12 bytes apart |
- The slot loop head is 0x0046354A, with the index at [ESP+0x1c]. Slot 0, the storm, is special-cased at 0x00463563 (re/out/offsets.json:277-278).
- Weather curve FUN_0045FA70, `int __cdecl(x, y, playSound)`, returns 128000/(dist+4000) over the 3 slots, with a +2000 penalty on slots 1-2. The result is cached in 0x0085A0F8 and read by 6 sites. It reads positions, never the drawn scale. The power immediate is at 0x0045FAF6 (`mov eax,0x1F400`). It is a drop-size dial and also changes wind. The rain particle count is in FUN_0047A040 but has not been isolated (re/out/offsets.json:309-319).
- Global rain site 0x0047BC3C: `imul eax,[0x0085A0F8]`. It can be replaced with `imul eax,eax,imm8` plus 4 NOPs to decouple rain from the curve. Global rain draws over clouds with no depth test (re/out/offsets.json:342-347).
- Storm seed: flag 0x008B996C and site 0x00463567. Seeded once at (playerX/1e6 + 8, playerY/1e6)*1000. The flag is only ever written to zero (0x00463587, 0x00471F3A), and its setter has not been found (re/out/offsets.json:320-324).
- The storm moves. It is a drifting weather system seeded to windward that drifts about 350 map units/s west, latitude unchanged. A real re-seed shows as a large discontinuous jump (re/out/offsets.json:358-361).
- The positions are engine-owned and rewritten about 10×/s (122 interventions in a session, one per ~95 ms) (re/out/offsets.json:335-341).
- The last draw argument is elapsed time, measured climbing ~1000/s. There is no known opacity argument (re/out/offsets.json:362-364).
- Never skip the draw. FUN_004BBC80 marks an instance used (+0x24), and FUN_004BB4B0 allocates a new instance whenever the current one is marked. Skipping the draw grows the pool without bound until clouds vanish everywhere. To hide a storm, draw it at scale 1 (re/out/offsets.json:365-367, :331-334).
- Scaling a cloud grows the visual but not the cull sphere (node+0x28 centre, +0x34 radius, from Gamebryo 2.6 NiAVObject member order anchored on m_kLocal at +0x38). The fix probably belongs in the model bound. Not fixed (re/out/offsets.json:325-330).
- 0x00725678 also feeds the ship AI engagement distances (*1000, *0x960), so it must not be used to scale weather (re/out/offsets.json:293-296).
- Measured: vanilla storm scale is 80. Scale 700 at height 1100 still reads as a storm. Scale 1000 at height 320 washes the screen to haze (re/out/offsets.json:306-308).

## Ships, combat, battles, boarding

### World / ships / cities / nations [src/core/game.h]
- Ship array: 256 records of 0x45C from 0x8142F8 (serializer writes 0x45C00); player = slot 0; factories scan from slot 8 for type word -1, slots 1-7 reserved; past the end lie the sailing tick (0x85A154), sailing master interval (0x85A158) and view flags (0x85A164) (src/core/game.h:464, 936, 990).
- Ship purpose (+0x02) is chosen by which factory is called, not patched afterwards; three factories set role/flags/nationality differently (src/core/game.h:1012).
- Pirate-hunter dispatch recipe 0x45F060 (dup 0x465670): strength = 2 - rep/5 clamped [2,4] -- the worse the standing the stronger the hunter; city remembers the slot (aux +0x12), city flag 0x800, ship +0x2A = strength, news item FUN_0043A970(0xF, city, 0, 0) (src/core/game.h:1251, 1269).
- Hunter chase (FUN_00467F90): purpose 1 steers every tick for the player's position (0x8B96B4/0x8B96B0, copied from slot 0) through terrain-aware pathing FUN_004750C0 and skips the arrived/dock test; +0x44 wanted heading, +0x14 current; stays a hunter while within reach of port +0x3E, view flag 0x400 clear, and slot-0 damage within bound, else becomes a raider (purpose 3) and goes home (src/core/game.h:1716).
- +0x3E / +0x40 are misnamed in PEMF: +0x3E is the return port, +0x40 where she is bound; in port (0x200) she stays docked while they are equal (src/core/game.h:1717).
- Ship +0x08 target overrides the war-relations check in the engagement test 0x46A4FC; written only by the convoy builder 0x44EF0D; 0 is player and no-target sentinel (src/core/game.h:1469).
- Ship nationality (+0x04) is what the ship is SEEN as; writing the player's does not change the drawn flag (the player's flag is a texture pointer 0x8E8FB4 re-applied by FUN_004AF760); it reads 0 on a career started under the English flag (src/core/game.h:184, 261). game.h:982 says nothing in the binary reads the player's nationality.
- Nation indices fixed by the 5-slot flag-mesh table (Spanish, English, French, Dutch, Pirate); a sixth nation is not possible, custom nation art is (src/core/game.h:235).
- Relations 8x8 int32, 6x6 used; slots 4 and 5 permanently at war with the four crowns (src/core/game.h:352).
- Reputation is two-level: FUN_004051C0 adds a delta to the port's opinion (city aux +0x0C) and the crown's (player rep[nation]); no clamp; thresholds 0, -1, +3 (promotion), <= -20 (max hunter) (src/core/game.h:1294).
- The player's nation is not stored at character creation; it is recomputed on every promotion as the crown with strictly the highest rank and cached at 0x869AA8 (src/core/game.h:401).
- Distance: octagonal approximation d = (dy<dx ? dy+2dx : dx+2dy)/2 in city units; player coords are milli-units (/1000) (src/core/game.h:1702).
- City backdrops: settlement type 0..4 colonial (FUN_004108A0), 5 native village, 6 Jesuit mission, else rich town back; that also explains the 5/6 in the town menu's index remap (src/core/game.h:749).

### World, cities, map [docs/GAME_API.md 1-1330]
- Player position in milli-units; divide by 1000 for city coordinates, the game does so at 0x004691xx before FindNearestCity (docs/GAME_API.md:376-377).
- FindNearestCity typical call: (playerX/1000, playerY/1000, 0xFFFFFFFF, 2000, 0x80000000); typeMask tested as 1 << type; excludeFlags against record flags; octagonal distance d = (min(|dx|,|dy|) + max*2)/2 (docs/GAME_API.md:390-405).
- Scan loop checks 4 cities per pass, while (iVar5 + 2 < 0x80): 128 settlement slots. 44 (0x2C) named colonial cities: city capture gates a home-nation write with index < 0x2C; rest are villages, pirate havens, Jesuit missions, native settlements (docs/GAME_API.md:411-426).
- Internal inconsistency: line 398 says city record "type at +4", the layout table (line 433) says nation byte at +4 (docs/GAME_API.md:398, 433).
- Cargo: 7 items, names from [ITEM] in text.ini (Gold, Food, Luxuries, Goods, Spice, Sugar, Cannon); hold is int array at 0x00869AB4; 82 code sites touch the array; each item also referenced by its own absolute address 11-18 times; count appears as immediate loop bounds, 15 such sites near cargo accesses; array boxed in by live global 0x00869AD0 (~43 refs) (docs/GAME_API.md:447-478). Confidence: static analysis (docs/GAME_API.md:444).
- Item names not in the exe: text.ini parsed at runtime; @ITEM not bounds-checked, index past end access-violates (confirmed in running game) (docs/GAME_API.md:482-490).
- Loose-file override per subsystem: ten .FPK archives opened once; Data\AdvancedLighting.ini and assets\data\Landscape.ini are probed on disk first (miss observed) before packed copies, so loose copies override; no disk probe at all for text.ini, so [ITEM] cannot be extended without repacking Pak1.FPK or patching the parsed table (docs/GAME_API.md:491-499). Method: startup-armed file probe (docs/GAME_API.md:492).
- Town side stores no per-good table: record has a single goods int (+0x08) and economy (+0x0C); prices/availability derived; engine trade screen iterates 0-5 (docs/GAME_API.md:500-508).
- Overworld map: loaders read CaribbeanMap2/4/6.bmp (2/4/6 = zoom levels), build a 0x400x0x400 surface from an 8-bit paletted bitmap, blit at 0x400x0x286 (1024x646); 0x400 hardcoded in surface size and row stride; coordinates are 32-bit ints (docs/GAME_API.md:520-529). Replacing coastline bitmaps works; game re-fits towns procedurally (docs/GAME_API.md:531-533).
- World-edge handler FUN_00460F50: naval message "You have strayed too far from the action. You turn around and set sail for the heart of the Caribbean!", land "...you turn around and walk further inland."; X bounds ~15,000,000..437,000,000 (0x1A10AB20), Y ~15,000,000..280,000,000 (docs/GAME_API.md:547-561).
- Map loaded once and cached; renderer FUN_004458D0 calls loader FUN_00445D40 three times only when cache 0x008DC920 is null, then re-blits every frame (docs/GAME_API.md:569-571).
- World-event resolver FUN_0044D2E0 composes messages through AddText @NATION/@CITYNAME; towns are data-driven, created and re-owned at runtime (docs/GAME_API.md:597-604). City capture overwrites nation (+0x04); founding (case 0x15) writes nation, economy = 100, population, goods = rand % 20 (docs/GAME_API.md:611-614). A complete town is a bundle: record, coastline position, name, linked economy/governor/relations state (docs/GAME_API.md:620-630).
- Measured map scale: ~1000 into harbour, ~1500-3000 harbour in sight, ~10000+ open sea, -1 none in radius; two sessions' minimums 988 and 1620 (docs/GAME_API.md:938-950).

### Ships / AI (overworld) [docs/GAME_API.md 1330-3428]
- Hunters: purpose 1 steers every tick for the player's position via terrain-aware pathing and skips arrival; retention test at 0x0046AECC; on failure becomes raider (purpose 3) and goes home (1554-1572).
- AI navigation is a waypoint graph of ports; per-city 0x94-byte rows, distance limit 0x9A (1574-1581).
- Nothing reads the player's nationality field, checked exhaustively; hostility is expressed by building and sending a ship (1585-1591).
- +0x08 target: measured three runs 2026-08-02, target=0 identical to control; overworld ships never initiate combat with the player, contact does (1622-1652).
- Ships far from player culled in ~2 s (spawn 11,023-15,492 away culled in 1.8-2.6 s; 2,328-6,315 lived 25 s+); a ship that has arrived also docks and is removed in ~2 s (1654-1668).
- Array holds 256 (third independent statement: allocator stop at 0x00859EF8) (1678-1680).
- The destination is the lever: builders set destination = build port; write another city to +0x3E and it sails (1787-1807). Roles 1 and 2 cannot be produced by any callable builder (1809-1813). FUN_004154F0 does not validate 0x00722A08; fresh career -> ships at (1,2), crashes (1815-1819).
- Offsets were first written +0x22/+0x36/+0x38 (subtraction errors); method: derive by subtracting, check against a field with known value (1861-1867).
- Flag 0x400000 written in five places, read in none (1869-1873).
- "Hunting" is the absence of the steer-away branch for purpose 1; ship needs flag 0x8 to enter that path and no builder sets it (1773-1780).
- Pirate-hunter strength = 2 - rep/5 clamped [2,4] (imul 0x66666667 / sar 1 is /5) (1744-1757).

### Combat (naval) [docs/GAME_API.md 1330-3428]
- Battle reuses the overworld sailing render FUN_004612B0 (1949-1954); ship-to-ship distance uses the same octagonal approximation (min + max*2)/2 (1988-1990). Confidence: decompiled, not run (1943-1944).
- Battle effects table: debris pool, shot table, smoke, camera shake (stock: player struck 500 ms, event 0x4D 200 ms), timed effects with rate (lower rate = slower, longer) (2895-2908).

### Sea battle effects (combatfx.h) [storms, wind, audio, combat, pirate start, keys]
- Debris FUN_00476F10 (cdecl, 6 args) uses a pool of 40 x 0x40 at 0x008B99D8. Types: 0/1 crewman in the water, 2 cannon_barrel, 3 cannon_truck, 4 barrel_01. A hit throws ONE piece, sometimes (calls at 0x0047DE17/DE91/E11B) (combatfx.h:9-15).
- Shot FUN_00477CB0(side, ship, x, y), once per gun at 0x0047E4E6, side 0 = player. Muzzle smoke/flash size is mov edx,0x46 at 0x0047E56D into FUN_004BBC10 (combatfx.h:16-19).
- Timed effects FUN_004AB290: 12 args, ret 0x30, list in EDI, 0x5C node, lifetime arg 10, rate arg 11 (+0x2C = rate/100). FUN_004AB530 ages nodes by dt*rate (combatfx.h:20-26). The cannon-hit blowout at 0x0047DF65..0x0047E044 picks one of 3 effects at 0x008E66B4 (loaded 0x00480B26..C72) with rate 0x64 (push at 0x0047DF75) into the list 0x007268DC (combatfx.h:27-30).
- Camera shake at 0x008CAB70 is float[4] amp, start (clock 0x008C8494), ms, active. The game shakes only when the player's ship is struck (combatfx.h:31-33).

### AI ships, hunters, navigation [JOURNAL and other docs]
- AI navigation is a waypoint graph: per-city 0x94-byte rows (0x004696EA), limited by city distance FUN_00405D50 (0x9A) and city flags bits 2 / 0xC0000000 (docs/JOURNAL.md:358-362).
- CORRECTION (docs/JOURNAL.md:545): +0x3E is the port a ship RETURNS to (leash), +0x40 where she is BOUND; GAME_API.md and game.h had them reversed; JOURNAL.md:359 itself earlier said destination/next waypoint.
- Pirate-hunter (purpose 1) steers every tick for player position (0x008B96B4/0x008B96B0, copied from slot 0) via terrain-aware pathing FUN_004750C0, skips the arrival test; stays hunter only while (0x0046AECC) dist to home port (FUN_00405D90) <= reach FUN_0045E6B0, !(0x0085A164 & 0x400), and damage word at absolute 0x0081431A (slot 0's) <= (10 - rep)*5; else purpose 3 + FUN_0045B740 (flag 0x80) (docs/JOURNAL.md:530-543). Angle function FUN_004DB270 (dx, dy -> 2^32 = 360 deg).
- AI-vs-AI chase/engagement (hostile neighbour within 3000 -> wanted heading; within R/6 mutual engagement) is guarded if (other != 0): overworld AI never engages the player; contact is the player's (docs/JOURNAL.md:553). Overworld ships never open fire (docs/SUSPICION.md:290).
- Hostile ships hail "Stay clear you scurvy Pirate!" from their own scan, which includes slot 0; hunters hail "Stand and fight you yellow-bellied Pirate!" (docs/SUSPICION.md:44, :293).
- The overworld culls a ship ~11,000 astern / built too far away in ~2 s (docs/SUSPICION.md:267, :277).
- Slots 1-7 are the player's fleet; a prize keeps its nationality (docs/JOURNAL.md:880).
- FUN_004154F0 reads its home port from a global that is -1 in a fresh career and builds ships at a null settlement (docs/ARCHITECTURE_REVIEW.md:623).
- Hunter strength: imul 0x66666667 + sar 1 is /5 (sar 2 would be /10) (docs/ARCHITECTURE_REVIEW.md:635); strength 2 - reputation/5, clamped 2..4 (content/PEMF/suspicion.ini:112).

### Sea battle effects [JOURNAL and other docs]
- Debris FUN_00476F10(type, x, y, height, f5, f6) cdecl, pool of 40 x 0x40 at 0x008B99D8, busy random slot = no-op; hits throw one piece sometimes (0x0047DE17, 0x0047DE91, 0x0047E11B; 0x0047CBA9 not a hit) (docs/JOURNAL.md:811-815).
- FUN_00477CB0(side, ship, x, y) fires one shot into the shot table 0x008BA668 (24 per ship, 0x28 bytes) per gun from broadside loop 0x0047E4E6; muzzle smoke/flash FUN_004BBC10 with EDX = 0x46 (0x0047E56D), a per-side effect object re-placed per shot (FUN_004BBC80) (docs/JOURNAL.md:816-820, :1000).
- Camera shake 0x008CAB70..0x008CAB88 (four float amplitudes, start on game clock 0x008C8494, duration ms, active); stock shakes only when player struck (500 ms) and on event 0x4D (docs/JOURNAL.md:821).
- Timed effect list FUN_004AB290 (12 args, ret 0x30, list in EDI, arg 10 lifetime, arg 11 rate %), update FUN_004AB530 ages nodes by dt x rate; cannon-hit blowout 0x0047DF65..0x0047E044 picks one of three effects at 0x008E66B4 (fx_cannon_hit_blowout01/02.nif..., loaded 0x00480B26), rate push 0x64 at 0x0047DF75, list 0x007268DC (docs/JOURNAL.md:993-999).

### Ships / AI [re/ experiments and scripts]
- Ship array: 0x008142F8, stride 0x45C, 256 slots. Slot 0 is the player, 1-7 are reserved, 8-255 are the AI pool, and a free slot has type word -1. The allocator stops at 0x00859EF8 (re/out/offsets.json:162; shipyard/README.md:39-47).
- ShipAI FUN_00467F90 has two engagement paths. The relations-based path excludes the player. The target-based path (0x0046A61E) is unreachable for slot 0. The neighbour scan at 0x00469DF6 starts at slot 0 or 8 depending on a bit of 0x0085A164 (re/out/offsets.json:106-110).
- Overworld vessels never open fire on the player. Combat starts on player contact (re/out/offsets.json:233-235).
- Measured culling: ships spawned 2,328-6,315 units away lived 25 s or more. Ships 11,023-15,492 away were culled in 1.8-2.6 s. A ship whose destination equals its origin port has arrived, docks, and is removed in about 2 s (re/out/offsets.json:227-232).
- Builders (shipyard/README.md:56-60):
  - FUN_00414FC0 `(city, kind)`, cdecl
  - FUN_00415290: city in eax, type on the stack (mixed convention)
  - FUN_004154F0 `(type)`: reads its home port from 0x00722A08 without validating it. With -1 there it builds ships at map position (1,2), which crashed the game.

  Roles 1 and 2 are written only by the encounter spawner FUN_00413710 and the governor's dispatch. Ship kind 0x0B is the governor's blockade value (0x0040DA9A) (shipyard/README.md:65-68, :238-241).
- Ship offsets were first mis-subtracted as +0x22/+0x36/+0x38. The correct values are +0x2A/+0x3E/+0x40 (shipyard/README.md:129-133).
- BuildConvoyWithEscorts 0x0044EB10 is the only writer of +0x08 (re/out/offsets.json:111-115).
- DispatchPirateHunter 0x00465670 (duplicate at 0x0045F060) sets strength = clamp(2 - rep/5, 2, 4) (re/out/offsets.json:116-120).
- The hostile hail "Stay clear you scurvy Pirate!" (0x00707A40) is pushed at 0x0046239A and 0x004628A9 (re/out/offsets.json:219-223).

## Nations, reputation, ranks, suspicion

### Nations and standing [docs/GAME_API.md 1-1330]
- Relations matrix 8x8 int32 live state, confirmed changing as wars ended; size stated twice (reset rep stosd 0x40 dwords, serializer 0x100 bytes); slot 5 is a sixth power, at war with every crown and neutral toward pirates (docs/GAME_API.md:1088-1097).
- Reputation and rank arrays read 0 for a captain with no commission, the correct value (docs/GAME_API.md:1108-1111).
- Negative reputation = that nation hostile; corrects earlier claim that no hostility model existed (search looked for a per-ship flag; it is per-nation). Settled by price-on-head check (0x0040B5DC) and port search skipping cities with negative nation reputation (0x00406265) (docs/GAME_API.md:1115-1138).
- Reputation is player state saved with the career; writing it is a smaller step than touching the relations matrix (world state) (docs/GAME_API.md:1140-1142).
- PlayerNation: game stores a consequence of the choice, recomputed on every promotion at 0x0040D690; measured across four careers English 1, Dutch 3, Spanish 0, French 2 (docs/GAME_API.md:1146-1154).

### Nations, rank, reputation, hunters [town, market, crew, suspicion, session, proxy]
- Player nation: career setup at 0x004722F7 caches the crown of the starting port at 0x00869AA8; no rank granted at creation; rank array incremented only by governors at 0x0040D3BF and 0x0040D5FF; 0x00869AA8 is read as @NATIONALITY ([NATIONALITY] has a 5th entry "Pirate"), in two compares, and as the outfit letter index in FUN_004BCD90 (no Pirate letter). src/core/core.cpp:1248-1257
- Reputation: engine runs in tens; a crown's flag comes with a letter of marque (rank > 0). src/core/standing.h:78-81, src/core/core.cpp:967-970
- The engine writes reputation for promotions, missions, gifts and every hostile act (penalty 1-3 points as a rule); sacking towns via FUN_00404FF0, ships via the battle code. src/core/standing.h:25-27, src/core/suspicion.h:1107-1120
- Hunter leash (0x0046AECC): hunter stays a hunter while FUN_00405D90(home) <= FUN_0045E6B0(home); else raider + home; reach "a couple of dozen map cells". Reach function eax = city in / reach out, two callers, one at 0x0046AEF0 with EBP = slot*0x45C. Other call-offs at 0x0046AEFD: view flag 0x400 and a damage word read from the PLAYER's record. Stock give-up FUN_0045B740: purpose 3, flag 0x80, home port. src/core/suspicion.h:549-570, 780-782, 823-828
- Hunter strength: suspicion.ini says engine formula 2 - reputation/5, 2..4. content/PEMF/suspicion.ini:112
- Governor's blockade dispatch passes ship kind 0xB at 0x0040DA9A; AI branch at 0x0046A345 tests ship flag 0x8 first. src/core/core.cpp:2111-2114, 2178-2181
- Ship heading fields +0x44 (wanted) and +0x14 (actual) are full-circle 2^32 angles. src/core/suspicion.h:642-647
- A ship in port stays docked while +0x40 == +0x3E; the factory leaves them in step. src/core/suspicion.h:715-718
- Pirate has no uniform of his own in the game's art, only the four crowns' colourings. content/PEMF/suspicion.ini:143-146

### Nations, reputation, career [JOURNAL and other docs]
- Reputation: negative = that nation hostile; below zero ports close; below -1 price on your head and amnesty (docs/SUSPICION.md:144). Reputation lives in the 216-byte player record (SUSPICION.md:154).
- FUN_00404FF0(nation), EAX = amount, EBX = hostile: hostility bookkeeping for sacking a town (sole caller town approach FUN_004054A0): victim reputation falls (twice while positive), its enemies' rises, allies' falls; FUN_004051C0(city, delta) is the good-deed credit; ship attacks change reputation indirectly (docs/JOURNAL.md:887-893).
- Rank array 0x00869A88 is only incremented, by the governor (0x0040D3BF, 0x0040D5FF); character creation grants no rank (docs/JOURNAL.md:894).
- Nation cache 0x00869AA8: set at career start to the STARTING PORT's crown (0x004722F7), rewritten by the governor (0x0040D6C9). JOURNAL.md:899 said "never an index"; CORRECTED at JOURNAL.md:984: FUN_004BCD90(outfit, nation, head) uses it as index into "SEFD" (0x0070D594) at eight call sites; sprintf("PC_%s_%c.dds", outfitName[outfit], letter). Pirate (4) letter is 0 -> pink untextured captain; only pc_<rank>_{s,e,f,d}.dds exist.
- "Nothing in the entire binary reads the player's nationality" (docs/SUSPICION.md:54, ROADMAP.md:363) refers to the ship-record nationality field; the player's field read 0 in four careers under four crowns (ROADMAP.md:360).
- New-career order (0x00471AB0 then 0x0042BDF4): default settlement records copied (0x007242D0 -> 0x00860B68, 0x400 dwords); character-creation tavern FUN_0046FE30 ("Take yer pick!" loop while [0x00876BE0] == -1; picking a table stores a random large colonial city: index < 0x2C, size >= 5, economy >= 0x32, flags & 0xC0000000 clear, of that table's crown; table crowns {2,0,3,1}); FUN_0046C8D0(0) generates villages, missions and pirate havens (nation 4); FUN_00471E00(0) career setup: start city of sign-up crown, 20-row stats table (crown + era*4), nation cache, war with Spain if not Spain (0x00472318), ship placed from harbour direction word [city*0x94 + 0x0085BFF6] (0..23) (docs/JOURNAL.md:965-983).
- FUN_00419370 "Select Nationality..." (mutiny.pcx) is a developer duel-test menu, not character creation (docs/JOURNAL.md:972).
- The game's base map uses ~44 named cities of 128 slots; towns are runtime table data (captures, foundings); map is a fixed ~1024 grid, 8-bit paletted bitmap at three zoom levels (ROADMAP.md:251-257). Map ~422,000 city units across (content/PEMF/suspicion.ini:75).
- "You've strayed too far" map-edge handler detects which edge was crossed (ROADMAP.md:259).
- A "month" passes in seconds of sailing (content/PEMF/suspicion.ini:161).

### Nations, reputation, career, save [re/ experiments and scripts]
- Relations: 0x0085A168, int32[8][8], `[a*8+b]`; 1 war, -1 treaty, 0 neutral. The size is fixed by the new-game reset at 0x00404229 (`rep stosd` of 0x40 dwords) and by the serializer (0x100 bytes). The reset loop 0x004042E0-0x0040431D sets slots 4 (Pirate) and 5 (unidentified) at war with every crown; 4 and 5 are neutral to each other. Verified live: three wars ended between two probes 24 s apart (nations/README.md:39-87).
- Player standing, both word[4] indexed nation*2: reputation 0x00869A78 and rank 0x00869A88. The promotion check at 0x0040D38F requires rank < 9 and reputation ≥ 3, then increments the rank (nations/README.md:93-107).
- The nation served is int16 0x00869AA8, which is player-record offset 56. It is recomputed at 0x0040D690 as the strictly highest rank among crowns 0..3. Confirmed at 0x0040DA19 and 0x0040FF62, and measured over four careers (nations/README.md:121-160).
- The ship record +0x04 is not the player's nation: it read 0 in all four careers (nations/README.md:171-183).
- Save serializer: FUN_00401400 pushes (address, size) per block and calls read-or-write on each (nations/README.md:196-206):

  | Block | Size |
  |---|---|
  | 0x0085A168 | 0x100 |
  | 0x00869A70 player record | 0xD8 |
  | 0x0072C6B8 staging | 0xB8, mode word 2 only |
  | 0x008142F8 ship array | 0x45C00 |
  | 0x00860B68 settlements | 0x1000 (128 records) |

  At career start, 0x00401BA6 copies the staging buffer into the player record (nations/README.md:185-190).
- Player record: crew at +0x40 reads 40 and gold at +0x44 reads 600 on a fresh career, which confirmed the base (shipyard/README.md:148-151; nations/README.md:208-211).
- Reputation writers: 0x00405010, 0x00405029, 0x00405050, 0x00405085, 0x004051DC, 0x00405AA6, 0x0040D5AF, 0x0040D86E. Below 0, the port search skips that nation (0x00406265 plus five siblings). Below -1 there is a price on your head and an amnesty is offered (0x0040B5DC) (shipyard/README.md:216-228).
- The crew count does not reset at the main menu, so `crew > 0` does not mean "in a career". PEMF uses `crew > 0 && depth >= 3` (career_state/README.md:79-108).
- The Load/Save screen opens every save to list them: seven files in 13 ms. Starting a New Career also reads a save (`slot1`), 3.1 s before the career begins, so file access cannot identify a load (career_state/README.md:47-68).
- A new career starts at months 0, gold 600, crew 40 (career_state/README.md:117-119, :139-141).

## Towns, market, trade goods, governors

### Town menu [docs/GAME_API.md 1330-3428]
- Composition, jump tables, row->id table, index remap when [EBX+0x860B80] is 5 or 6, unsigned dispatch: anything > 5 including -1/-2 = leave; 0x00411BF4 is the departure sequence, not an error handler (2281-2427). No "nothing happened" return value exists; PEMF shim owns a loop and re-presents, snapshotting the message buffer 0x008E9F58 (2444-2471).
- Confirmed in game 2026-08-06 on Steam: leave row reads "Sail away"; "Divide the Plunder" can appear greyed and unselectable with no plunder; "English Village of Antigua" showed the full menu, so "Village" is a size, not the 5/6 type (2486-2502).
- Backdrop is a scene with named cameras ("Camera01"), refcounted/cached; a second ShowMessage rebuilds without leaking (2504-2531). Port card: ShowMessage ecx = city index (2533-2574).
- A menu holds the safe point open while the world is not drawn; card appeared on flat blue 2 ms after a row pick; events::Suspend/Resume (2576-2588).

### Town menu (FUN_00410D30) [town, market, crew, suspicion, session, proxy]
- Composes with AddText0 (description), AddText1 per row, ShowMessage to present, then dispatches on picked index. Action ids 0 Mayor/Chief/Abbot, 1 Tavern, 2 Merchant, 3 Shipwright, 4 Divide the Plunder, 5 Check Status, 6+ leave; guard `CMP ESI,5 / JA` is unsigned so -1 and polled-form -2 also leave; no "nothing happened" sentinel. src/core/townmenu.h:3-29
- Leave row always composed last (0x004118A8); in village/mission (0x00860B80 = 5 or 6) index remapped after ShowMessage returns at 0x00411925: 1 -> 2, higher +3. src/core/townmenu.h:34-44, 324-332
- ShowMessage convention: ecx = background (city index), edx = flags, eax = form, result eax, no stack args. src/core/townmenu.h:230-233
- In-town narrative card at 0x00411C91: ecx = [esp+0x458] city, eax = -1 (message box), edx = 0 flags. src/core/townmenu.h:518-523
- The menu runs the game's own nested pump; the safe point keeps being reached while the world is not drawn; cards presented then come up on flat blue. src/core/townmenu.h:575-580, src/core/core.cpp:786-788
- Unexplained R6025 ("pure virtual function call") seen minutes after menu use; cause unknown. src/core/townmenu.h:402-406

### Market / prices [town, market, crew, suspicion, session, proxy]
- FUN_00428570(city), cdecl, writes int16 prices at 0x0085BFB4 + city*0x94 + good*2 (goods 0..6, gold always 1); inputs: town size 0x00860B75, wealth 0x00860B7C, world averages 0x00861B70/74 (rebuilt by FUN_00428A30); a switch on city index gives some ports specialties; called fresh before use at 0x0041010B (merchant), 0x004110B2 (town menu), 0x00428E0D (world recompute, every town at once), 0x0044E8C7. src/core/market.h:8-24, 157-159
- Map is about 422,000 across in "city units"; a harbour approach is a few thousand. content/PEMF/market.ini:29-30, content/PEMF/suspicion.ini:75-76
- City distance: octagonal approximation ((dy<dx) ? dy+2dx : dx+2dy)/2 over CityPositions (stride 16). src/core/market.h:111-119

### Tavern trader (FUN_00406F60) [town, market, crew, suspicion, session, proxy]
- Offer code 0x00409650-0x00409B78: random item EDI = 0..16, owned/level byte 0x00869B20[item], price in EBP, AddText into message object 0x008E9F58; WrapText(0x30,0) at 0x00409A94; picture via 0x0042F7D0 at 0x00409AB0; ShowDialogDirect at 0x00409AEF; test/jne to decline 0x00409B4C at 0x00409AF7; `sub [0x00869AB4], ebp` at 0x00409B27; options buy (0) / no (1). src/core/flagtrader.h:8-21

### Economy / cargo [JOURNAL and other docs]
- Price table FUN_00428570(city) cdecl -> int16 at 0x0085BFB4 + city*0x94 + good*2 from size 0x00860B75, wealth 0x00860B7C, world averages 0x00861B70/74 (rebuilt by FUN_00428A30 from world update 0x00460D12 and new-game setup 0x00404512); a switch on city index gives specialties; called fresh before use at 0x0041010B, 0x004110B2, 0x00428E0D, 0x0044E8C7 (docs/JOURNAL.md:798-805). The town side stores no per-good table of its own beyond derived prices (ROADMAP.md:288).
- Hold: seven contiguous slots at 0x00869AB4 indexed by item; 82 code sites; goods referenced by hardcoded address; count baked into loop bounds; boxed in by a live global (ROADMAP.md:279-285).
- Loot running total 0x00861FF8 rises on earning (combat, sacking, treasure), never on spending (docs/CREW_AND_OFFICERS.md:113). Site awarding captured-ship spoils unidentified (CREW_AND_OFFICERS.md:326).

## Crew, morale, officers, plunder

### Crew and morale [docs/GAME_API.md 1-1330]
- Morale formula from FUN_00404810 (returns 0-4, the @HAPPY index): d = DAT_00869A76 - 4 + DAT_0085A158; d = d*d/4 - DAT_00869B27*4; clamp(d,1,999); morale = (undividedPlunder + 500) / ((stateFlags & 0x80 ? 1 : 20) + crewCount) / d; clamp 0..4. The classic "gold per man" mechanic (docs/GAME_API.md:332-346).
- State globals safe to read any time; crewCount == 0 reliably means not in a game (menu/intro) (docs/GAME_API.md:362-363).

### Economy / loot [docs/GAME_API.md 1330-3428]
- Town prices FUN_00428570, goods 0..6; regional specialties by switch on city index; only Spanish ports refuse trade ("heretics") (1928-1939).
- Undivided plunder has 60 xrefs; writer family listed (2784-2797). Battle +50 pickup at 0x0047EBE2 (2799-2813). Real award FUN_004DCF20 at 0x004DD01F, amount from memory (2827-2846).
- 0x00861FF8 rises only on earn, never on spend; PEMF multiplies loot by observing it at the safe point (2848-2884).

### Morale [docs/GAME_API.md 1330-3428]
- Morale is computed, not stored; formula and measurement in 2631-2725. Byte 0x00869B27 written by nothing; save load replaces it; useful range ~-8..0; level 3 unreachable at measured wealth (2670-2721). Engine clamps at 0 (2757).
- Mutiny/desertion on long voyages is engine behaviour (2762-2774).

### Crew, morale, plunder [town, market, crew, suspicion, session, proxy]
- No morale variable: GetMoraleLevel (0x00404810) derives 0-4: expect = ((A-4+B)^2/4) - 4*[0x869B27] clamped 1..999; level = ((plunder+500)/(0x14 + crew - (flags&0x80 ? 19 : 0)))/expect clamped 0..4; A = int8 [0x00869A76], B = int32 [0x0085A158]. src/core/morale.h:7-12, 47-69
- 0x00869B27 has one xref (the read in GetMoraleLevel); shifts expect by at most +/-508. Measured: byte reaches every level 0..4, but only about four usable notches (-8..0); level 3 unreachable at the wealth tested (expectation jumped 12 -> 8 -> 4). A and B were zero in the test. src/core/crewmorale.h:26-40, src/core/morale.h:14-22
- Morale reads 0 whenever the crew's share is under what they expect, ordinary for a poor captain. src/core/townmenu.h:102-105
- Plunder award site FUN_004DCF20 at 0x004DD01F: amount from memory ([EDX]), plunder 0x00869AB4 += amount, running total 0x00861FF8 incremented alongside, pending [EDX] cleared. 0x00861FF8 rises only when the player EARNS (payment at 0x00451910 subtracts plunder but never writes it); FUN_00404220 writes it (assumed reset on new career). The game's message: "@NUM gold pieces plundered!". src/core/loot.h:8-39, 136-138
- Hall of Champions FUN_00453A20 reads globals at stride 0x1C from 0x00861FF8 (slot 0 = gold plundered; other slot mapping unknown). src/core/morale.h:153-169
- Crew is lost in many unmapped places; PEMF samples the crew count instead. src/core/crewwatch.h:10-21
- "Divide the Plunder" = town menu id 4. src/core/crewmorale.h:227-230

### Crew morale [JOURNAL and other docs]
- No morale variable; GetMoraleLevel 0x00404810: expect = ((worldTerm)^2/4) - 4*[0x869B27] clamped 1..999; level = ((plunder+500)/(crew term))/expect clamped 0..4. 0x00869B27 has exactly one xref (the read) and no writer; saved in player record. Measured: predicted == actual every sample; expectation base 4 with A and B zero; byte has full authority 0..4 but ~four usable notches (-8..0); level 3 unreachable at tested wealth; at 55 crew and no gold mid-range unreachable (docs/CREW_AND_OFFICERS.md:25-52, :240-245, :284). Unidentified inputs 0x0085A158, 0x00869A76, 0x00869B34 (CREW_AND_OFFICERS.md:332).
- Engine deserts crew on long voyages at low morale (0x006F5898) (CREW_AND_OFFICERS.md:65). "Morale +@NUM" sites 0x00437A5B, 0x00437CA6 (docs/DEVELOPER.md:441).
- Crew count does not reset to zero at the main menu (docs/ARCHITECTURE_REVIEW.md:443).

## Known bugs in the original

### Known bugs / hazards in the original [src/core/game.h]
- FUN_004600A0 strcpy's into the 256-byte notice text from the 4096-byte compose buffer unbounded: latent overflow (src/core/game.h:225).
- The role-3 ship builder FUN_004154F0 reads its port from global 0x722A08, unset in a fresh career; it builds ships at a null city, map position (1,2), and some of those crashed the game (src/core/game.h:1075).
- The hunter-stays test reads the damage word at absolute 0x81431A, i.e. slot 0's (the player's), not the hunter's own (src/core/game.h:1741).

### Bugs in the original (stated) [town, market, crew, suspicion, session, proxy]
- Morale level 3 can be unreachable at some wealth/crew combinations (granularity of the formula). src/core/crewmorale.h:34-35
- Role-3 builder / leash / etc. are in game.h (not this slice).

### Bugs in the original noted here [re/ experiments and scripts]
- The notice strip strcpy from the 4096-byte buffer into char[256] is unbounded (re/out/offsets.json:127).
- `@ITEM` is not bounds checked (trade_goods/README.md:80).
- FUN_004154F0 does not validate the 0x00722A08 home port and builds ships at (1,2) (shipyard/README.md:155-167).

## Verification methods and tooling

### Verification methods used (game.h) [src/core/game.h]
- Struct field offsets derived from absolute addresses in disassembly; an arithmetic slip (+0x22 vs 0x2A) made a live test read the neighbouring field (src/core/game.h:1183).
- Screen signatures recorded from a session visiting every screen (2026-07-28) as evidence; the framework learns the overworld signature at runtime from ticks where the ship moved (src/core/game.h:471).
- Player nation measured across four careers under four crowns (src/core/game.h:421).
- Signed divide recognised from magic constant: imul 0x66666667 + sar edx,1 = /5 (sar 2 would be /10) (src/core/game.h:1388).

### Verification methods [docs/GAME_API.md 1330-3428]
- Confidence banners per section (decompiled-not-run vs verified-in-game) (1943, 2040, 2178, 2283, 2627, 2780).
- Live intervention counting (1354-1356); position logging without intervention (1415-1428); A/B with control target -1 (1627-1636); probe recomputing morale formula vs GetMoraleLevel (2692-2694); temporary shim logging own vs engine lookup (3328-3340); xref scan for buffer capacity (2068-2074); Verified vs Unverified table (3109-3142).

### Verification methods used [widescreen / render slice]
- Every patch site checked at runtime (E8 opcode + rel32 target, byte signatures for 0x00533D10 entry and the 17-byte conversions, operand == 0x008DC30C) before writing; all-or-nothing (WS:646-658; HC:404-431).
- NiFrustum identified against the Gamebryo source and the startup call's constants (W:59-61). Store-instruction search proved 0x0072637C/0x00726380 never written (W:29-30). Constant search across the image found the eight UI operand sites (W:108-109).
- Diagnostics: per-call-site frustum log (NoteSite), per-click log, Ctrl+Shift+D one-frame draw trace (bounds, texture, projections, scissor, viewport), Ctrl+Shift+X screenshots (WS:216-233, 425-440, 1068-1177).
- Steam checked statically: exactly 24 E8 calls to 0x004CCE40, all listed (steam README:63).

### Verification methods used [JOURNAL and other docs]
- REA 6.5.0 driving Ghidra 12.1.2 headless; full GOG analysis 522 s (docs/JOURNAL.md:39-45); Java post-scripts because PyGhidra would not install on Python 3.14 (docs/DEVELOPER.md:310); capstone-based re/scripts (callers_of.py to decode conventions by register setup at every call site) (DEVELOPER.md:316-340).
- "Find a string, find its push, look at what is called next, cluster across strings" (docs/DEVELOPER.md:330-337). UI strings as route into enums (hover-label jump table) (ARCHITECTURE_REVIEW.md:627).
- Convention from callee's ret, not caller (MSVC defers add esp) (DEVELOPER.md:272).
- Offline patch-site check against the GOG image (51 draws, 13 keypad calls, 4 hover reads, 2 mouse conversions) (docs/JOURNAL.md:738); static Steam verification with verify_steam.py against an unpacked Steam image (JOURNAL.md:1068-1094).
- Draw trace of every indexed draw before PEMF changes (JOURNAL.md:408); comparing at 4:3 where PEMF changes nothing to separate stock from PEMF behaviour (JOURNAL.md:479).
- Data-file probe logging every open and failed open (docs/ASSETS.md:105, DEVELOPER.md:380).
- Subtract absolute addresses to get offsets and check against a known value (ARCHITECTURE_REVIEW.md:621).

### Methods (scripts) [re/ experiments and scripts]
- `xref_scan.py` is a dependency-free PE parser. It locates the presenter/formatter by finding @NUM/@HAPPY/@NAME template strings, locating the code that pushes each string's address, and clustering the call targets that follow. It also traces the mutiny anchors ("crew is mutinous", "your crew of", "morale +", "men are starving", "loot is divided") (re/scripts/xref_scan.py:1-10, :129-173).
- `callers_of.py` finds every E8 call to a target and dumps the register setup before it, to recover non-standard conventions. `disasm.py` is a capstone disassembler for a VA range. `iat_map.py`, `iat_refs.py` and `imports.py` cover IAT slots, names and reference counts. `exports.py` verifies the version.dll proxy exports.
- `find_choice_api.py` clusters the calls after yes/no prompts ("do you wish", "would you like", "will you be") and after leading-space option strings. `find_sound_api.py` clusters the calls after sound-name pushes ("snap", "cannon", "DivPlunder", …).
- `battle_recon.py` maps combat strings to their functions. `map_recon.py` and `map_switch_recon.py` count references to city tables and map globals.
- `DecompileTargets.java` is a Ghidra script that decompiles a target list and dumps the callers of both AddText wrappers. It still labels 0x004879F0 as a "ShowMessageCard candidate" and 0x00404810 as "GetCrewMoodString / morale score" (re/scripts/DecompileTargets.java:16-27).
- `diff_exe.py` compares gog-original with cp-base section by section and over critical windows: AddText0 0x004F6090 (16 B), AddText1 0x004F60B0 (16), Formatter_core 0x004F60D0 (64), WrapText 0x004879F0 (32), ShowMessage 0x00410C50 (64), GetMoraleLevel 0x00404810 (96) (re/scripts/diff_exe.py:12-19).
- Function starts in trace_sound2 are inferred from the byte after 0xCC padding. trace_sound walks back to a `55 8B EC` prologue instead (trace_sound2.py:18-34; trace_sound.py:17-23).
- Experiment practice:
  - Temporary probes are armed by marker files (`PEMF\screenprobe.on`, `PEMF\fileprobe.on`).
  - Each probe includes a control: index 7 of @ITEM is read before any change.
  - Offsets are verified against known values, such as crew 40 and gold 600.
  - Measurements are repeated across four careers under four crowns.
  - Signatures are learned at runtime rather than hardcoded.
  
  (trade_goods/README.md:60-73, :99-104; screen_state/README.md:52-57, :113-124; nations/README.md:150-160.)

## Other

### GAME_API.md lines 1330-3428 (api2 slice) [docs/GAME_API.md 1330-3428]
Note: GAME_API.md is 3428 lines (the parent's 2657 count skipped blank lines); this slice covers 1330 to the true end.

### Reentrancy [docs/GAME_API.md 1330-3428]
- ShowMessage / ShowDialogDirect are modal; their loops call timeGetTime which re-enters the IAT hook; ~610 recursions in 0.2 s killed the process; guards: edge state first, reentrancy flag, cooldown (3095-3105).

### PEMF prose findings (docs slice: JOURNAL, CREW, ASSETS, SUSPICION, ARCH_REVIEW, DEVELOPER, README, ROADMAP, TROUBLESHOOTING, release notes, tools/fpk.py, content/*.ini) [JOURNAL and other docs]
Addresses are GOG VAs unless marked. Evidence markers used by JOURNAL: observed / decompiled / reference / inferred (docs/JOURNAL.md:13).

## Self-contradictions and stale statements in PEMF (per slice)

### Self-contradictions in game.h [src/core/game.h]
- WrapText: "stdcall(width, mode)" (src/core/game.h:36) vs cdecl with proof (src/core/game.h:653).
- ShowMessage ecx: background-art index (src/core/game.h:37, 680) vs city index (src/core/game.h:747).
- City flags: "Records: stride 0x20, flags at +0" (src/core/game.h:323) vs "City flags live at +0x08 of the 32-byte city record" with CityFlags = 0x860B70 (src/core/game.h:1290). GAME_API.md puts the settlement block (save serializer) at 0x860B68, which makes 0x860B70 = +0x08 and supports line 1290.
- 0x860B74: nation, signed byte (src/core/game.h:335, 345) vs settlement type 0..6 (src/core/game.h:751).
- 0x85A268: "the screen width" (src/core/game.h:360) vs ScreenH (src/core/game.h:160).
- 0x85A11C has two names: WorldTextSize (src/core/game.h:103) and HudTextStyle (src/core/game.h:512).
- kShipDestCity / kShipHomeCity named the wrong way round (src/core/game.h:1717); ship +0x2A called role, actually hunter strength (src/core/game.h:1278).
- Steam "cannot be verified from the file at all", DRM-packed (src/core/game.h:2049) vs the later static verification (re/experiments/steam_static_verification/README.md), packer PECompact 2.
- WorldTextTilt 0x713600 is GOG-only; on Steam the double is at 0x7135F8 (re/experiments/steam_static_verification/README.md).

### Self-contradictions seen in this slice [docs/GAME_API.md 1330-3428]
- Role-3 builder flags: 0x1C00 (1705) vs 0x1400 in the flag-bits list (1869) and game.h:1019.
- +0x2A: "second classifier, meaning unknown" (1854) vs game.h "strength".
- +0x3E/+0x40: "destination city / next waypoint" (1576-1577) vs "returns to / bound for" (1857-1858) vs "home city" (1833).
- Encounter spawner says role field at +0x22 (1886, 1894) while 1861 says +0x22 was a subtraction error for +0x2A.
- 0x00860B80: "settlement type" (2345) vs "meaning open" (2604-2611).
- 0x00860B7C: "wealth" (1932) vs "population or size figure" (2613).
- Verified table still says ShowMessage ecx = background-art index (3128) though 2550 says it is the city index.
- Useful Call Sites: 0x0041191E "polled form in use" (3091) while 2475 puts the polled call at 0x004119DF and 0x0041191E is the blocking present.
- Damage: fleet ship damage at 0x00814318 (+0x20) (1511) vs damage word at 0x0081431A (+0x22) (1565).

### Self-contradictions spotted in this slice [town, market, crew, suspicion, session, proxy]
- state.h:26-28 says "The game zeroes crew count outside an active career ... crew=0 at the menu"; session.h:175-180 says the crew count does NOT go back to zero at the main menu (measured).
- nations.h:12-13 says at the start of a career exactly one rank is non-zero; core.cpp:1250-1251 says no rank is granted at character creation (only governors increment it).
- core.cpp:2188 logs hunter strength as "2 - rep/10"; game.h corrects it to /5 and suspicion.ini:112 says /5.
- townmenu.h:325 reads the village/mission type 5/6 from 0x00860B80 (LocType); game.h:751 says FUN_00410BF0 reads settlement type 5/6 from 0x00860B74 (the nation byte); sdk/pemf_sdk.h:92-97 also puts 5/6 in the nation byte.
- flagtrader.h:10-11 indexes an owned/level byte array 0x00869B20[item] with item 0..16, which would cover 0x00869B27 (MoraleByte), which crewmorale.h:26 says has exactly one xref and no writer.
- triggers.h:63 lists Load/Save as 0x0FFBE770/0x0FFBE750; the 2026-08-12 re-measurement (triggers.h:138) lists only 0x0FFBE750.
- core.cpp:3239-3242 says the Steam exe "cannot be checked from the file at all" and calls the packer a DRM wrapper; superseded by the later static verification (PECompact 2) outside this slice.
- check_install.ps1:100 mentions three shipped builds but lists two sizes.

### Self-contradictions / stale statements in this slice [JOURNAL and other docs]
- Steam packer: SteamStub (JOURNAL.md:1007) vs PECompact 2 (RELEASE_NOTES_0.3.0.md:63).
- Present: "never calls Present" (DEVELOPER.md:116, README.md:258) vs screenshots taken at Present (JOURNAL.md:193, :227).
- Stock storms purely visual (ROADMAP.md:166, storms.ini:3) vs storm push/damage rules (JOURNAL.md:268).
- No code patching (ROADMAP.md:52, RELEASE_NOTES_0.2.0.md:95) vs code patched since 0.2.1 (JOURNAL.md:121, RELEASE_NOTES_0.2.3.md:34).
- Widescreen "Not started" (docs/README.md:211) vs verified (JOURNAL.md:235, ROADMAP.md:207).
- build.ps1 never overwrites tuning files (SUSPICION.md:434) vs now refreshes untouched ones (JOURNAL.md:1039, README.md:67).
- Ship +0x3E/+0x40 meanings flipped (JOURNAL.md:359 vs :545).
- Ship damage at 0x00814318 (+0x20) (JOURNAL.md:275) vs damage word 0x0081431A (+0x22) (JOURNAL.md:542).
- Nation cache "never an index" (JOURNAL.md:899) corrected (JOURNAL.md:984).
- Steam = GOG once unpacked (JOURNAL.md:53, ROADMAP.md:516) corrected (JOURNAL.md:1085).
- Device: PEMF [[0x00727C30]+0x60] vs Unbound *(0x008EA08C)+0x60, unreconciled (JOURNAL.md:91).
- flagOfferChance: shipped ini 35 vs code default 60 (JOURNAL.md:1054); suspicion.ini at JOURNAL.md:709 also 35.
- Ghidra full analysis ~400 s (DEVELOPER.md:299) vs 522 s (JOURNAL.md:43) (different runs/machines; not necessarily a conflict).

### Disagreements and oddities found in this slice [re/ experiments and scripts]
1. Role of FUN_00414FC0: the table at shipyard/README.md:58 says role 3, but the same README's log (:73) and game.h:1017 say role 0.
2. Flags of FUN_004154F0: shipyard/README.md:60 and the log at :140 say 0x1C00; game.h:1019 says 0x1400.
3. Meaning of +0x3E and +0x40: offsets.json:189-198 has +0x3E = dest_city and +0x40 = home_city. game.h:1717-1726 says they are the other way round: +0x3E is the return port, +0x40 is bound-for.
4. 0x00404810: offsets.json:72 calls it GetCrewMoodString, returning const char* (the @HAPPY string). game.h:140 calls it GetMoraleLevel, returning int 0..4.
5. WrapText convention: offsets.json:78 says cdecl, while the game.h:36 comment says stdcall. The game.h shim itself says CDECL.
6. City record base: map_recon.py:7 uses 0x00860B70 with flags at +0. The serializer block is 0x00860B68 (nations/README.md:206). game.h says the flags are at +0x08 of the 32-byte record, which agrees with a base of 0x00860B68.
7. UI constants: WIDESCREEN.md:20 lists "1024 × 768 … 0x007135C8 / 0x007135C4" (C8 first), while steam README:78 lists the 1024 and 768 constants as C4 / C8. The README does not say which address holds which value.
8. Citation errors in the verifier:
   - verify_steam treats JOURNAL.md:1096 and WIDESCREEN.md:20 citations of 0x007135BC/C0 as GOG addresses, but the docs give them as the Steam addresses, so the "moved" flags on them are artefacts.
   - signatures.json cites game.h lines 2009-2011, but game.h has 1942 lines. The results may predate the current game.h.
9. The text.ini copy has [ITEM] with 8 values including Rum, while the README probe found 7.
10. offsets.json's `_comment` says 0x00869AB4 is "slot 0 of the 7-entry cargo-hold array". Gold sits at player-record +0x44 per shipyard/README.md:150, which is consistent with 0x00869A70 + 0x44.

