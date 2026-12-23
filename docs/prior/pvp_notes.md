# DENYHAX sidmeierspirates-pvp: what it established

Source tree: `artifacts/prior/DENYHAX__sidmeierspirates-pvp`. Paths below are relative to it. Addresses are retail 1.02 (2005 compile) unless marked Steam. Proxy `version.dll`, mod v6.7-steam (`src/pvp.c:2348`).

## Executables

- Retail exe used for static analysis: 3,325,952 bytes, SHA-256 `ffb2cd92...fa18`, FileVersion 1.0.2.0 (30927), link time 2005-07-06 15:52:31 UTC, sections .text/.rdata/.data/.rsrc only, PE checksum 0, PDB `c:\Projects\branches\piratespcpatch\Pirates\Release\Pirates!.pdb`, no RTTI (`docs/DEVLOG.md:90-92,115-117`).
- Retail gate: SHA-256 of .text 0x401000, VirtualSize 0x2C05BA = `cac930ce...79ba` (`src/pvp.c:43-45`, `docs/DEVLOG.md:203`).
- Steam exe: 1,189,888 bytes, SHA-256 `5342209c...e2e7`, Valve Steam2 DRM wrapper (PECompact-based stub, EP `mov eax,0x8F3EC4; jmp eax`, loads steam.dll -> SteamStartup); code decompressed at runtime (`docs/DEVLOG.md:7-10,63-71`).
- Steam unpacked code is a different compile of the same 30927 source: all 705 pages differ; live .text hash not stable between runs (92fe610c / 2ecf23c9), so something writes .text at runtime (`docs/DEVLOG.md:160-162`). Missing in Steam: "Pirates!! Ship Battle Simulator." string and the disc prompt (`:163`), but the simulator code path itself is present (CALL_DIFFPROMPT resolves) (`:414-417`). Steam main menu text and case tables are byte-identical to retail (`:457-459`).
- Shift pattern retail -> Steam: .data -0x2000 uniformly; .text 0 below ~0x42C000, +0x30 at 0x42C000-0x430000, +0xA0 in 0x477000-0x481000, SetText/AppendText -0x15D0 (`docs/DEVLOG.md:404-413`). Live .text on Steam at 0x401000 size 0x4F0000, image base 0x400000 (`:403`).
- Signatures (`tools/siglib.py`, `tools/gen.py`): pattern = instruction bytes with in-image absolutes (0x400000-0x8FFFFF) and E8/E9/0F8x rel32 wildcarded; extended until unique in .text with >=14 kept bytes; data addresses resolved from the operand of a unique referencing instruction. 41 code + 24 data, each unique in retail and self-checked (`docs/DEVLOG.md:377-381,658`).

### Cross-check run during this extraction (derived, not in the project)

- Repo-root `Pirates!.exe` (retail05): 3,334,144 bytes, SHA-256 `ff63d5dc...153e`, TimeDateStamp 0x42CBFE3F = 2005-07-06 15:52:31 UTC (same as pvp's exe), extra 8 KB = the `.modCode`/`.modData` sections. Its .text hash over 0x2C05BA is `521082f5...` (not `cac930ce`), so .text is patched, but all 41+24 pvp signatures resolve to exactly the hardcoded retail addresses on it.
- GOG exe (`artifacts/target/gog`, SHA-256 `6e88b90e...`, TimeDateStamp 0x45D62C87 = 2007-02-16): all 65 signatures resolve uniquely, and every address equals what pvp logged for the Steam build (ShipMove 0x477500, SetText 0x4F6090, SHIP_BASE 0x8BC468, DIFFICULTY 0x85A158, ...). The GOG exe is the same compile as the Steam unpacked code. `gog_va=` in `pvp.tsv` notes comes from this run.

## Main menu and simulator entry

- `FUN_0042b810` builds a 7-item menu; choice index -> byte table 0x7273C0 `[0,7,13,11,12,14,8]` -> switch. A 14-item table at 0x7273D0 `[0,7,13,2,1,3,6,4,5,11,12,14,8,9]` exposes hidden cases whose text is not in the PC build. Case 3 = `ShipBattle(0)`, case 4 = dance practice loop, case 1 = `FUN_00419370` (Select Difficulty...), case 2 = `FUN_0048c040`, case 11 = Firaxis website (`docs/DEVLOG.md:121-124`).
- Menu text: `push 0x6FF1C8` at 0x42BAB2 (`68 C8 F1 6F 00`), the whole 7-item text; lines with a leading space are options (`docs/DEVLOG.md:201-202`, `src/pvp.c:2330`). The mod's patch: imm32 at 0x42BAB3 -> own text, byte 0x7273C3 11 -> 3 (`:184-187`). On Steam the patch is late because MainMenu builds its list once before the worker thread installs; it only takes effect on the next rebuild, fixed by patching as soon as the code decompresses (`:485-488,565-568`).
- Simulator flow: key help "Pirates!! Console Ship Battle" (wait-key call 0x47A1AD -> 0x42C4B0), then "Ship Battle Simulator. Select Difficulty..." (Dialog call 0x47A1F9, result in 0x85C158), then a 1v1 (`docs/DEVLOG.md:186-187,264,347`).

## Ship battle simulation

- `ShipBattle(int mode)` 0x479FA0, 23,753 bytes. mode 1 = campaign (from `FUN_0047fe60`), mode 0 = simulator (`docs/DEVLOG.md:125-128`).
- Ship table: 2 sides x 4 slots, 0x4A8 each, base 0x8BE468, index side*4+slot; layout in `pvp_structs.json` (`docs/DEVLOG.md:129-135`), confirmed live for +04/+08/+0C/+10/+18/+1C/+20/+30/+64 (`:188-189`).
- Frame loop: `timeGetTime`; for side 0..1, slot 0..3, if active: side != 0 -> `AIDecide(side,slot)` 0x478690 (returns -1/-2 to end the battle), then `ShipMove(side,slot,0)` 0x477460 (`docs/DEVLOG.md:136-137`). Single call sites: AIDecide 0x47B4C2, ShipMove 0x47BB2D, all cdecl caller-cleanup (`:204-207`).
- `ShipMove(side,slot,playerControlled)` reads player steering when side==0 or playerControlled!=0 via `FUN_0042d4d0(0x186,"Battle")` and `joyGetPosEx`, then wind/damage physics; the only caller passes 0 (`docs/DEVLOG.md:138-139`). Does not touch nationality (`:586`).
- `Fire(side,slot,x,y)` 0x477C10 picks the nearest target on the other side. `Fire(...,-1,-1)` only starts a broadside (sets +0x4C = cannons to fire); the battle loop then fires them one per frame through the call at 0x47E446 with `Fire(side,slot,x*100,y*100)` and a rand-based spread. Player Space -> `Fire(0,0,-1,-1)` at 0x47F25E; AI also calls with (-1,-1) at 0x479F49 (`docs/DEVLOG.md:140-141,206-207,288-291`).
- AIDecide also handles AI collision/boarding (sword duel), striking, and the hull>99 path with returns -1/-2 (`docs/DEVLOG.md:208-209`).
- Input: `FUN_0042e410()` returns the next key/UI event. Battle switch: 0x20 fire, 'c'/'g'/'r'/'q' shot type, 'p' pause (0x85C164 bit 2), Esc menu, keypad clicks 0x2C8-0x2D0 -> 0x121-0x128 (`docs/DEVLOG.md:142-143`). Raw input APIs used: GetAsyncKeyState, GetKeyState, GetKeyboardState, joyGetPosEx (`:239`).
- Wind: speed 0x85C0F8, random walk 4..20 via rand(); direction 0x7273BC / 0x727800. Battle origin 0x8BB9D4 / 0x8BB9D0 (`docs/DEVLOG.md:144`). Land test `FUN_00476090(x,y)` with map flag table 0x74FE48 (`:145`).
- Cannonball state (0x8BC668, 0x8BB9D8 blocks) and hit resolution were never mapped (`docs/PVP_DESIGN.md:73`).
- Coordinates are absolute; both PCs can treat themselves as side 0 and the friend as side 1 slot 0 with only a side swap, no mirroring (`docs/DEVLOG.md:148-150`).

### RNG and setup determinism

- Everything random in sim setup (0x47A280..0x47A5D7) comes from MSVCR71 `rand()` (srand also imported): wind direction, enemy type `rand%5`, nationality, crew, guns via difficulty 0x85C158; start positions from `FUN_004dcac0` are pure trig (`docs/DEVLOG.md:242-244`). Enemy nationality `DAT_008bf768 = rand & 3`; player nationality `_DAT_008be4c8` set to 4 then zeroed to 0 (Spanish) (`:588,615-616`).
- So `srand(seed)` + same difficulty before `FUN_004809e0` (called at 0x47A29D) gives identical setups on two PCs; verified: identical "setup ship" lines, seed 865394147, sloop at (0,0) h=330 vs type 7 Fast Galleon at (-3011,5208) h=150 (`docs/DEVLOG.md:285-286`), and again Steam vs retail with seed 2219313084 (`:523-524`).
- The broadside spread is rand-based per PC, so cannonballs differ slightly between PCs (`docs/DEVLOG.md:291-292`).
- `rand()` call sites: duel logic returns land in 0x41xxxx, render/battle in 0x48xxxx (`docs/DEVLOG.md:561-563`); the mod gives callers in 0x419000..0x42B000 a shared MS LCG (`*214013+2531011`, `>>16 & 0x7FFF`) (`src/pvp.c:803-813`).

### Boarding

- Counter 0x8BB9B0 counts frames of contact: distance < 200000 && `FUN_004c2120` collision && crews != 0 && hulls < 100; > 30 -> board (`docs/DEVLOG.md:302-303`).
- Sim (mode 0): SetText "The ships collide..." 0x47E5A7, AppendText "@NUM Pirates vs. @NUM crewmen" 0x47E638, verdict at 0x47E659: `cmp crew0*lvl0, crew1*lvl1; jle -> captured`, so a tie means both lose (`docs/DEVLOG.md:304-305`). Observed bug: both PCs showed "47 Pirates vs 47 ... you are captured" (`:301`).
- Campaign (mode 1) runs the swordfight `FUN_0041b1d0(result, crew0, lvl0, crew1, lvl1+1, nat, captain, ...)`; `FUN_00480c30` is only battle-scene cleanup (`docs/DEVLOG.md:306-308`).
- "Play again?" dialogs: calls at 0x478FA8, 0x4791A0, 0x4792A7 (AIDecide paths), 0x47CBEE, 0x47E6D7 (`docs/DEVLOG.md:309-310`).

### Sword duel FUN_0041b1d0

- 32,911 bytes, one function, called from 8 places (tavern, ship, rampart duels); Ghidra decompile timed out in 12.2, done in 11.4.2 (`docs/DEVLOG.md:306-307,319`).
- Call (campaign 0x47FC0B, AIDecide 0x479906): cdecl `(int *res, myCrew, myLvl, enemyCrew, enemyLvl+1, enemyNat, captain(-1), [0x7277FC], 0, 0)` + ECX = place (0 ship deck, 5/6 other places). res[0] = 1 fighter 0 won, -1 lost; res[1]/res[2] = crews after = fighter +0x40 (0x72ED18 / 0x72ED64) (`docs/DEVLOG.md:320-322`).
- Fighters 0x72ECD8 / 0x72ED24 (0x4C each); weapons 0x72ECB8/0x72ECBC: fighter 1 = `rand()%3`, fighter 0 from the weapon dialog at 0x41C997 only if difficulty != 0; 0x72EB4C = place (`docs/DEVLOG.md:323-325`).
- Time step: per frame `dt = (game ms diff)*2/5` clamped 5..20 at 0x41E969..0x41E97E, stored by `add eax,eax; mov [0x7288EC],eax` at 0x41E977; frame pacing >= 31 ms (`docs/DEVLOG.md:326`, `src/pvp.c:2457`).
- 0x8CC91C is an unused debug "two player" flag: fighter 1 reads input (device `[0x8CCBA8+4]`) instead of the AI and gets fighter 0's speed/parry rules (`docs/DEVLOG.md:327-328`).
- Player character bytes 0x86BB20..0x86BB2F are read by the duel; key/mouse events come from the call to 0x42E410 at 0x41F9BE; mouse-mode 0x86E35C changes the fighter-0 mapping (`docs/DEVLOG.md:332-334`, `src/pvp.c:731-746`).
- Labels: left crew label = text in 0x86BB48 at duel start (the campaign passes the enemy crew name this way); right label "Pirates" via SetText at 0x41ECAE; duel subtitle SetText at 0x41C8F8 (`docs/DEVLOG.md:341,359-361`).
- Background crew fight 0x41F077..0x41F235 weighs `(adv+100)*(10-difficulty)*crew0` vs `(180-adv)*crew1*enemyLvl`, asymmetric, so only one side's crew drops; the `je` at 0x41F0AF -> `jmp` disables it and the advantage drift (`docs/DEVLOG.md:356-359`).
- Which fighter is which: owner test showed fighter 0 (host) = the player-model captain on the RIGHT, fighter 1 = LEFT (`docs/DEVLOG.md:339`).
- Lockstep worked for 1116 and 1815 frames with desync=0 (FNV hash of both fighters + weapons + rand state each frame) (`docs/DEVLOG.md:338,561`, `src/pvp.c:638-647`).

### Flags and models

- HUD flag icon (2D) and the @NATIONALITY / crew-name text read ship +0x60 live each frame (`FUN_004bc130`, table `&DAT_008d9ad8 + nat*0x30`) (`docs/DEVLOG.md:584-585`).
- Flag textures built by `FUN_0043cd40` as `flag_<nation>_<side>.dds` (nation table `PTR_DAT_00727694`, 13 nations) (`:586-587`).
- Per-ship model loop 0x47A90E-0x47AC2E runs after post-setup 0x47A5D7, so the mast flag bakes from +0x60 at that point and never re-reads it. Its last step, `FUN_004afbe0` at 0x47AC2E, overrides only the player ship's "flag*" node (and sail emblems) with the local player's custom flag from 0x8EAFB4/B0/B8/BC (set in game init `FUN_00428fd0` from Config.ini via `FUN_00502020`) (`docs/DEVLOG.md:604-611,626-632,648-654`).
- Battle setup has two flag paths: `local_1f8==0` -> `FUN_004afbe0`; `local_1f8!=0` -> switch on the captain flag table `(&DAT_00816330)[cap*0x22e]` -> colors `_DAT_0086bb48...` (`docs/DEVLOG.md:633-634`). Sails always show the Pirate/skull emblem in the sim (`:611`).
- HUD names: my ship SetText at 0x47B56B ("Pirate @SHIPTYPE '@SHIPNAME'", type, 12-byte name); other ship at 0x47B52C ("@NATIONALITY @SHIPTYPE"); my flag icon index is `mov ecx,4` at 0x47B680 (`docs/DEVLOG.md:293-295`).

## Game UI primitives

- Dialog `FUN_00430160(x, y, pcx, disabledMask, timeoutMs(-1=none), cb6, cb7, -1, 0, noEsc)` cdecl, returns option index / -1 Esc / -2 timeout; `cb7(int sel)` called every frame (add esp,4 at 0x430B48) (`docs/DEVLOG.md:260-261`).
- Text: `FUN_004f7660(fmt,...)` cdecl, "@" tokens; it passes ESI through to `FUN_004f76a0`, which uses ESI as the text-formatter object (`lea eax,[esi+0x6c]`). The game does `mov esi,0x8EBF58` before 736 of its 745 calls; calling it from C with garbage ESI crashed (`docs/DEVLOG.md:262,274-277`). Sig bytes show SetText/AppendText are wrappers pushing 0/1 and calling the formatter (`src/sigdata.h:18-21`).
- Keys: WM_CHAR -> `FUN_0042c140` stores the char in 0x86E338; the dialog reads it via `FUN_0042e1a0`; 0x1B closes it (`docs/DEVLOG.md:263`). Screen size 0x85C26C (W) / 0x85C268 (H) (`:264`).
- These were checked as plain stack-argument functions (no register read before write): Dialog, Fire, AIDecide, ShipMove, ShipBattle, 0x4809E0 (`docs/DEVLOG.md:278-279`).

## Process / window behaviour

- Single instance: `FUN_004ff360` (caller `FUN_004f5620`): `CreateMutexA(name)` -> `ERROR_ALREADY_EXISTS` -> FindWindowA("WinClass_FXS") + SetForegroundWindow -> return 0 -> game exits. Not DRM (`docs/DEVLOG.md:225-227`).
- Focus loss pauses the game: wndproc 0x4F6090, WM_ACTIVATE inactive -> `app[+4]=0`, vtable+0x10 (deactivate) (`docs/DEVLOG.md:237`).
- Profile folder is `Documents\My Games\<name of the game folder>` (built from the current directory), with `Config.ini` (`FullScreen = 0`, 1024x768 used for windowed tests) (`docs/DEVLOG.md:157-159`).
- Disc check: five sites 0x4AB6C0, 0x4B16E0, 0x4CD2FF, 0x4DA9F0, 0x4DC16A decode an obfuscated file name, walk GetLogicalDriveStringsA, require GetDriveTypeA()==5, MessageBoxA 0x70E008 with retry/cancel; 0x4CD2FF first calls GetLocalTime and only checks from 2005-11-01 on (`docs/DEVLOG.md:105-109`).
- On Steam the PE import directory at 0x400000 is the wrapper's (one function per DLL) and inconsistent after unpacking; walking it faulted. The game reaches MSVCR71!rand through a wrapper thunk, so IAT patching by scanning found 0 slots (`docs/DEVLOG.md:461-468,542-544`).

## FPK

- Format guess that parsed all 10 tables: u32 version (2), u32 count, per entry u32 name_len, name (each byte +1, padded to 4), 16 bytes (FILETIME, size, offset). 15,116 entries; no script files, so all game logic is native (`docs/DEVLOG.md:36-41`).

## How they verified

- Static: Ghidra 12.2 headless on the retail exe (8038 functions) plus asm reading (`docs/DEVLOG.md:116`); signatures self-checked 39/39+24/24 then 41+24 (`:380-381,658`).
- Runtime: logs from the proxy DLL in test copies, owner-driven tests; Steam resolver probe ran twice with identical results (`:399-403`); retail path asserted resolved==hardcoded (`src/resolve.c:104-108`).
- Hooks are E8 rel32 call-site rewrites that check the opcode and original target first (`src/pvp.c:193-204`); byte patches check original bytes (`:173-191`).

## Hook / patch summary (retail)

| Site | Original | Replacement | Purpose |
|---|---|---|---|
| 0x42BAB3 | imm `0x6FF1C8` | own menu text | "PvP Sea Battle" label |
| 0x7273C3 | `0B` | `03` | 4th item -> simulator |
| 0x42BD81 | call ShipBattle | hook_ShipBattle | bracket battle, PvP menu loop |
| 0x47A1F9 | call Dialog | hook_DiffPrompt | guest takes host difficulty |
| 0x47A1AD | call 0x42C4B0 | help_wait_stub | skip key-help wait |
| 0x47A29D | call 0x4809E0 | pre_setup_stub | srand(seed), difficulty |
| 0x47A5D7 | `8B 2D D4 B9 8B 00` | `E8 rel32 90` | post_setup: mirror/swap, flags, nat |
| 0x47BB2D | call ShipMove | hook_ShipMove | puppet pose after ShipMove(1,0) |
| 0x47B4C2 | call AIDecide | hook_AIDecide | skip AI for puppet, distance call-off |
| 0x47AC2E | call 0x4AFBE0 | hook_PlayerFlag | skip custom flag in PvP |
| 0x479F49 | call Fire | hook_FireAI | block puppet AI fire |
| 0x47F25E | call Fire | hook_FirePlayer | send FIRE |
| 0x47B56B / 0x47B52C | call SetText | hud0/hud1 stubs | player names in HUD |
| 0x47B680 | `B9 04 00 00 00` | `B9 <flag>` | HUD flag icon |
| 0x47E5A7 | call SetText | collide_stub | boarding start |
| 0x47E638 | call AppendText | melee_stub | duel, then force verdict via levels |
| 5 play-again sites | call Dialog | hook_PlayAgain | own end screen |
| 0x41C997 | call Dialog | hook_WeaponDialog | exchange weapons |
| 0x41C8F8 / 0x41ECAE | call SetText | duel text stubs | labels |
| 0x41F9BE | call 0x42E410 | duel_input_stub | lockstep events, device 0 for both |
| 0x41E977 | `03 C0 A3 EC 88 72 00` | `E8 rel32 90 90` | per-frame barrier, fixed dt |
| 0x41F0AF | `0F 84 80 01 00 00` | `E9 81 01 00 00 90` | no background crew fight |
| IAT | CreateMutexA, GetAsyncKeyState, GetKeyState, GetKeyboardState, joyGetPosEx, MSVCR71!rand | | multi-instance, input only when foreground, shared rand |
| MSVCR71!rand entry | `E8 48 2A FE FF` | `E9 rel32` + trampoline | Steam fallback |

## Contradictions / stale statements

- Session 1 "a second copy started fine" was on Steam; on retail the mutex check quits the second copy (`docs/DEVLOG.md:157,227-228`).
- Session 1 "Steam build has no simulator branch" was later judged too pessimistic (`docs/DEVLOG.md:172,414-417`).
- `src/resolve.c:134-136` says the Steam menu has an extra "Hall Of Champions" item and differs; the Steam run found it byte-identical to retail (`docs/DEVLOG.md:457-459`), and the retail menu text itself contains "Visit The Hall Of Champions" (`src/pvp.c:2331`).
- Host side: `docs/DEVLOG.md:329` and the log string in `src/pvp.c:1015` say host = left fighter 0; the owner test found fighter 0 (host) = captain on the RIGHT (`docs/DEVLOG.md:339`) and the on-screen label in `src/pvp.c:981` says RIGHT for the host.
- `docs/DEVLOG.md:592` hypothesised the flag model bakes before post_setup; disassembly later showed the model loop runs after post_setup (`:648-650`).
- Design doc planned MinHook inline hooks and ENet (`docs/PVP_DESIGN.md:20,48`); implementation uses E8 call-site rewrites and a custom Winsock UDP protocol (`README.md:43-47`).
- `src/pvp.c:6` header says the mod does nothing unless the .text SHA matches retail; since v6.0 non-retail builds go through the Steam resolver (`src/pvp.c:2363-2371`).
- "thunk 0x317A4A" for CreateMutexA (`docs/DEVLOG.md:229`) is not an in-image VA; probably an RVA.
- Retail wndproc 0x4F6090 (`docs/DEVLOG.md:237`) has the same number as Steam/GOG FN_SETTEXT 0x4F6090 (`:413`); different images, not the same function.
- pvp's retail exe (3,325,952 bytes) is not byte-identical to the repo-root retail05 copy (3,334,144 bytes); see the cross-check above.
