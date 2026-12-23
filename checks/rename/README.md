# The shared vocabulary's rename map

`shared.tsv` renames every placeholder in `game/GameTypes.h` and `game/GameGlobals.h` (266 of 266: run
`python tools/quality/apply_renames.py --placeholders`), plus the database leftovers named in lane headers
(`kHudModel`, `kHudQuad`, `kKeypad`, `kRegion*`, the raw scene-node aliases) and the enumerator prefix clashes.
`tools/quality/apply_renames.py` applies it; the per-kind rules are in its docstring.

```
python tools/quality/apply_renames.py --dry-run        # counts, collisions, unresolved sites
python tools/quality/apply_renames.py --diff           # the whole change as a unified diff, nothing written
python tools/quality/apply_renames.py                  # apply (about 30 s)
python tools/quality/apply_renames.py --root <copy>    # apply to a copy of the tree (src/ and checks/)
```

It was applied to a copy of the tree on 2026-11-13. All 165 `.cpp` files compiled with cl 13.10 under the gate's
flags (`build/rename_scratch/clcopy.py`), and a second run changed nothing. No string literal changes. The
rename is not gated function by function yet: run `tools/gate/progress.py` after applying.

## What the apply also does

- **`checks/claims`:** the symbols follow. `?kHudModel@@` becomes `?DrawHudModel@@`, and a type inside a
  decorated name follows too (`PAUship@@` becomes `PAUShip@@`, `W4eGameFlags2@@` becomes `W4ePlayerGameFlags@@`).
- **`checks/names/*.tsv`:** the name column follows. The last column (the old name) is kept.
- **`checks/names/rename.tsv` (new):** 43 data rows for the renamed globals. The gate names the original's globals
  by the Ghidra facts, which hold the database's names, so without these rows it would report `?g_textFormatter`.
  The rva comes from the facts' `symbols.tsv` or from the address comment on the declaration.
- **`checks/provisional_names.tsv`:** the 70 thin rows are appended, quoting the old name.
- **Left alone:** `checks/lanes/` and `NOTES.md`, which are history.

## Conventions applied

- **Types:** `PascalCase` (`Ship`, `CityStats`, `VillainQuest` with the spelling fixed).
  - `city` becomes `Town` because the code already pairs `CityStats& stats` with `city& town`. `g_cities` keeps its
    name; renaming it to `g_towns` is a follow-up if wanted.
  - `stringp` becomes `NameRecord`, which is what core/TextFormat.h calls it.
  - `gamepadState` / `gamepads` become `GamepadInput` / `GamepadInputs`, because `GamepadState` is a file-local
    struct in platform/Gamepad.cpp and the unity build would clash.
  - `normalShipStock` / `topPirateShipStock` become `CargoStock` / `TopPirateStock`.
  - `oldLogEvent` becomes `LandmarkRecord` (thin).
- **Enum type names:** the `e`-prefixed names stay (`eShipFlags`); that is the established project convention and
  the lanes' new enums follow it. Only `eGameFlags2` changes, to `ePlayerGameFlags`.
- **Enumerators:** they keep their enum's prefix.
  - `eResetPlayer` moves to `RST_`, so `RP_` stays with eRomanceProgress.
  - eDanceScore's `DS_PassThreshold` becomes `DANCE_PASS_SCORE`, since `DS_` is eDuelingSkill's.
  - The duel moves `DS_HighChop` ... `DS_QuickThrust` are named after text.ini [DUELINGSKILL].
- **Globals:** `g_name` with the existing Hungarian `g_b` / `g_p` / `g_sp`. `k*` leftovers become `g_*`, or verbs
  for functions.
- **Fields:** plain `camelCase` in the plain data structs.
  - A field nothing in `src/` reads is `unusedXX`, where XX is its hex offset. That means unused in the transcribed
    code, not proven over the image, so these are all thin.
  - Alignment padding `_pad_XX` stays: it is honest layout, not a placeholder.
- **Coordinate units:** Lo / Med / Hi are kept as the family word (`xPosMed`, `g_stormXMed`). Renaming the scale
  words is a family-wide change, not part of this map.
- **Disagreeing uses:** where the uses disagree, the evidence column says so. Examples are `g_sceneAnimationTimeMs`,
  which counts milliseconds in TownScene but frames in PlunderScene, and the `g_spCutsceneRoot` / `g_spActorRoot`
  contents.

## What the script cannot do mechanically (by hand, after applying)

1. **The raw scene-pointer twins of the `NiPointer` globals.** They get matching names (`g_pSetRoot` /
   `g_spSetRoot`, `g_pActorRoot`, `g_pCutsceneRoot`, `g_pWaterRoot`, `g_pSceneRoot`, `g_pBattleModelParent`; also
   `g_pCamera` / `g_spCamera`). Merging each pair is a retype, not a rename. The duplicate declarations are in
   GameGlobals.h, render/SceneLighting.h and battle/BattleShipMotion.h.
2. **`g_clickRegionCount`** (was `kRegionN`) is declared in both GameGlobals.h and input/Input.h. That is legal,
   but drop one.
3. **Two empty enums** are left after the alias rows delete their enumerators: `eTimeConst` (its `TC_*` values now
   read `TICKS_PER_MONTH` and expressions of it) and `eConst` (`C_TurnRateToHeading` has no uses; it becomes
   `ANGLE_DEGREES(10)`). Delete both enums.
4. **`MM_3h_eFileMode = 3`** in eFileMode is a database artefact that duplicates `FM_ReadWrite`. Delete it.
5. **Comment-only mentions of a field name that two structs share** are not renamed:
   - game/GameTypes.h, LandmarkRecord's comments: `field_0` (now `kind`), twice.
   - ui/CareerScreen.cpp:60: `g_cities[].field_0` (now `romanceFlags`).
6. **Header comments that the new name contradicts.** These were not rewritten:
   - `SF_Rumoured`: "the ship carries less gold".
   - `CF_ChangedHands` / `CF_PlayerInstalledGovernor`: "set when the player changes the government".
   - `GF_Unknown5`'s question.
   - Delete or fix them when touching GameTypes.h.
7. **`InitUnusedGeneratorLimits`** (sailing/WorldLocations.cpp) is file-local, so it has no names row and none is
   needed.

## Open questions in the map (decide, or leave thin)

- **`Town::romanceFlags` (was `city.field_0`):** only ui/CareerScreen.cpp reads it (`& 8` for "(Married)"), and
  nothing writes it. It is probably a transcription slip for `g_cityStats[].flags & CF_MarriedDaughter`. Check the
  asm; if it is a slip, the field is `unused00`.
- **`CargoStock::goods` / `luxuries`:** these disagree with eGoodType (`GT_Luxuries` = 2 lands on `goods`). One side
  is swapped; settle it against the trade screen's column order.
- **Two names the code contradicts but not renamed:**
  - `CF_VisitedRecently` is set when a relic, seedlings or immigrants are lost.
  - `CF_HasPort` picks `nav_<n>_small` when set and `nav_puerto_<n>` when clear.
- **`SF_InPort`:** no use in `src/`, and its name is unverified.
- **`C_FloridaChannel = 44`:** sailing/LandingParty uses index 44 as Montalban's hideout.
- **`*_UnusedN` enumerators:** `GF_Unused0/1/4/31`, `MT_Unused16` and `MFE_Unused1` have no use anywhere in `src/`.
  Delete them if they are still unused when the image is fully transcribed.
- **Thin rows (70, listed in `shared.tsv`):** mostly globals or fields that are written and never read in `src/`,
  so they are named from their writers. `GF_HalfScale` and `SBO_PlayerWentAshore` are named from their readers
  only.

## To do: additions (not renames)

These are not in the apply run. Each changes declarations the lead owns, and several want a gate check.

### Flag operators (GameTypes.h)

There are about 260 casts into game enums in `src/`: `eShipFlags` 52, `eCityFlags` 49, `eBattleShipFlags` 18,
`ePlayerGameFlags` 5 and more. One macro, checked with cl 13.10 at /W4:

```cpp
// Flags enums combine without casts. The operators work on the enum's bits as unsigned int.
#define DEFINE_FLAG_OPERATORS(E) \
    inline E operator|(E a, E b) { return (E)((unsigned int)a | (unsigned int)b); } \
    inline E operator&(E a, E b) { return (E)((unsigned int)a & (unsigned int)b); } \
    inline E operator~(E a) { return (E)~(unsigned int)a; } \
    inline E& operator|=(E& a, E b) { return a = a | b; } \
    inline E& operator&=(E& a, E b) { return a = a & b; }
DEFINE_FLAG_OPERATORS(eGameFlags)       DEFINE_FLAG_OPERATORS(ePlayerGameFlags)  DEFINE_FLAG_OPERATORS(eShipFlags)
DEFINE_FLAG_OPERATORS(eCityFlags)       DEFINE_FLAG_OPERATORS(eTopPirateFlags)   DEFINE_FLAG_OPERATORS(eShipUpgrades)
DEFINE_FLAG_OPERATORS(eSpecialists)     DEFINE_FLAG_OPERATORS(eVillainQuestFlags) DEFINE_FLAG_OPERATORS(eMapQuestFlag)
DEFINE_FLAG_OPERATORS(eHintFlags)       DEFINE_FLAG_OPERATORS(eNationMask)       DEFINE_FLAG_OPERATORS(eBattleShipFlags)
DEFINE_FLAG_OPERATORS(eMapFlags)
```

- **Not in static tables:** an overloaded `|` is not a constant expression in C++03. Combinations in static tables
  (`g_defaultCityStats`' `static_cast<eCityFlags>(6)`) keep the builtin form, or they become dynamic
  initialisation.
- **Gate first:** test one file first; battle/BattleCannon.cpp has 17 casts.

### Retypes that the operators enable

- **Same size, can take the enum:**
  - `g_gameFlags` (`unsigned int`) becomes `eGameFlags`, and so do its 21 `savedFlags` copies.
  - `g_hintFlags` (`int`) becomes `eHintFlags`. Its initialiser 65535 needs a name or the OR of its bits; bits
    2..11 are unknown.
  - `mapQuest::flags` becomes `eMapQuestFlag`.
  - `playerData::specialists` becomes `eSpecialists`.
  - `g_lastAutoSave` (was `g_bUnkShipBattleStarted`) becomes `eAutoSave`.
- **Must keep their width** (16 or 8 bits):
  - `ship::upgrades`, `type`, `nation`, `career`.
  - `villianQuest::flags`, `logEntry::pleased` / `offended`, `g_mapFlags[]`, `cityStats::nation`.
  - Their casts stay, or move into one accessor per field, such as `ShipUpgradesOf(const Ship&)`.
- **Should be `unsigned int`:** `GamepadChannel::pressTimeMs` / `releaseTimeMs` / `nextRepeatMs`.
- **Should be `eNameGender`:** `NameRecord::gender`.

### Sentinel and zero enumerators

The five that the `rewrite` rows need are added by the `addenum` rows (`MT_Any`, `V_None`, `NM_All`, `NAT_None`,
`TPF_None`). Still to add:

```cpp
GF_None = 0, HF_None = 0, PGF_None = 0, SF_None = 0, CF_None = 0, MQF_None = 0, VQF_None = 0, BSF_None = 0,
SU_None = 0, MF_None = 0,
ST_None = -1,          // a free g_ships slot: replaces `g_ships[i].type != -1` / `>= 0`
AUTOSAVE_None = -1,    // eAutoSave: g_lastAutoSave's initial value
DS_Idle = 0, DS_Taunt = 9,   // eDuelingSkill: the duel's other moves (text.ini [DUELINGSKILL])
```

- **`SP_None` collides:** `SP_` is used by both eSpecialists and platform/MovieAndGamepad.h. One of them needs
  another prefix before an `SP_None` can exist.
- **Named enums proposed by the forks:**
  - `eStormLevel { STORM_Clear, STORM_Near, STORM_Inside, STORM_Eye }` for `g_flagshipStormLevel`.
  - `eClickButton { CB_None = 0, CB_Left = 1, CB_Right = 2, CB_Middle = 4 }` for `g_clickButton`.
  - `eSneakDestination { SD_LeftTown = -1, SD_GovernorsMansion = 0, SD_Tavern = 1 }` for `g_sneakDestination`.

### Shared constants

The `constant` rows in `shared.tsv` are additions. The exact declarations are in `build/rename_scratch/notes_F.md`;
the main blocks are summarised here.

- **GameTypes.h, one `enum { }` after eShipType and eCity:**
  - Map size: `MAP_WIDTH`, `MAP_HEIGHT`, `MAP_CELL_COUNT`.
  - Coordinate scales: `MED_PER_LO`, `HI_PER_MED`, `HI_PER_LO`.
  - Table sizes: `SHIP_COUNT`, `FLEET_SIZE`, `SHIP_TYPE_COUNT`, `SHIP_KINDS`, `SHIP_TIERS`, `CITY_COUNT`,
    `MAJOR_CITY_COUNT`, `FIXED_PLACE_COUNT`, `NATION_SLOTS`, `MISSION_COUNT`, `DELIVERY_MISSION_COUNT`,
    `VILLAIN_QUEST_COUNT`, `EVENT_LOG_CAPACITY`, `OLD_EVENT_LOG_SIZE`, `BATTLE_SHIP_COUNT`, `CANNONBALLS_PER_SHIP`,
    `CANNON_BALL_COUNT`.
  - Time: `TICKS_PER_MONTH`, `TICKS_PER_YEAR`.
  - Most of these exist today in game/GameState.h, ShipSpawn.h, quest/*.h, EventLog.h and BattleShipMotion.h,
    where GameGlobals.h cannot see them. Move them, then declare the arrays with them.
- **core/Angles.h:**
  - `ANGLE_EIGHTH_TURN`, `ANGLE_QUARTER_TURN`, `ANGLE_HALF_TURN`, `ANGLE_THREE_QUARTER_TURN`.
  - `ANGLE_UNITS_PER_DEGREE` (moved from core/MathUtil.h) and `ANGLE_UNITS_TO_RADIANS`.
  - `#define ANGLE_DEGREES(d) ((int)((d) * (4294967296.0 / 360.0)))`, which reproduces every degree literal and
    was checked with cl 13.10.
  - `inline int DirectionToHeading(int)` for the 22 `<< 29` sites.
  - These replace 41 file-local turn constants and about 20 degree constants.
- **render/HudDraw.h:** `DESIGN_WIDTH` / `DESIGN_HEIGHT` (1024 x 768) and `LAYOUT_WIDTH` / `LAYOUT_HEIGHT`
  (640 x 480). These replace the file-local backdrop sizes; delete those, because the unity build would clash.
- **render/GameCamera.h:** `WIDESCREEN_ASPECT = 16.0f / 9.0f` and `STANDARD_ASPECT = 4.0f / 3.0f` (16 sites).
- **platform/WinMain.h:** `FRAME_MS = 31` (likely).
- **Not named:** 333 and 800000 mean different things in different files, so they get no shared constant.

## Landed (game lane, 2026-11-13)

Everything above under "To do: additions" is in, with these differences:

- **Flag operators** are `__forceinline` (plain `inline` left a one-instruction difference in ui/MapScreen's
  `flags & (CF_DetailsKnown | CF_LocationKnown)`), and the macro also gives `^` / `^=`. A combination a constant needs
  is an enumerator of the flags enum, never `const int X = A | B` (that becomes a run-time global with cl 13.10):
  `CF_Unreachable` (Invisible | NoHarbour | Inland), `CF_HiddenOrInland` (Invisible | Inland), `SU_GunUpgrades`,
  `SU_AllUpgrades`, `MQF_MissingPieces`. A single-site constant keeps the builtin form with a leading `(int)`.
- **Sentinels:** all the `*_None` of the list, plus `ST_None = -1` (audio's eScriptType moved to `SCR_`),
  `SP_None` (platform's eSubtitlePhase moved to `SUB_`), `AUTOSAVE_None` (g_lastAutoSave is `eAutoSave` now),
  `GF_NoFrameLimit = 8` (sneak's `s_sneakUnlimitedFrames`), `DS_Idle` / `DS_Taunt`.
- **eStormLevel** is `STORM_Clear / Near / Inside / Core` (not `Eye`: level 3 is where the fleet's sails take damage,
  the opposite of an eye). eClickButton and eSneakDestination as proposed; the globals keep their int / char types.
- **Shared constants** as proposed, plus `SPECIALIST_COUNT` (GameTypes.h; town/Tavern's copy deleted) and
  `ANY_DISTANCE = 9999` (game/CityQueries.h, beside ALL_NATIONS / ANY_CITY_TYPE) for the city searches' "no limit".
- **Not done (for the owners):** the file-local copies listed above (`s_hiPerLo` ..., backdrop sizes, angle copies,
  `MAP_LABEL_CITIES` now `= MAJOR_CITY_COUNT`) are still in their files; the retypes of g_gameFlags / g_hintFlags /
  PlayerData::specialists / MapQuest::flags (each needs its int-typed writers changed in other directories).
- **For input/:** menu sound ids are eScript2D values in audio/AudioScripts.h (`S2D_Generic_IFMouseOver` = 54, ...):
  use those rather than a new enum.
- **For ui/MessageBox.h:** SetMessagePicture's nation 4 is `NAT_Pirate`; if the box really draws no flag for it, a
  `MESSAGE_PICTURE_NO_FLAG = NAT_Pirate` there says so.

### Settled questions

- `City::romanceFlags`: not a slip. The original reads `g_cities[i]` byte 0 & 8 (stride 0x94) on the career page;
  nothing sets it (InitializeGameData zeroes it, the save loads it); the marriage sets `CityStats::flags |=
  CF_MarriedDaughter`. So "(Married)" never shows on the career page: an original bug (ui/CareerScreen owns a fix).
- `CargoStock::goods` / `luxuries` were swapped: text.ini [ITEM] is Gold, Food, Luxuries, Goods, Spice, Sugar, and
  sailing/MoveShip adds the field at offset 4 to `shopGoods[GT_Luxuries]`. The names are swapped tree-wide (same
  offsets). quest/Missions' `RemoveExcessGoodsFoodAndCannon` and `s_*Goods` now drop / load luxuries: rename there.
- `CF_VisitedRecently` is `CF_Cooldown` (thin). `CF_HasPort` stays: the 41 coastal major cities and every generated
  place have it, the inland ones not (the `nav_puerto` model is the inland one's). `SF_InPort`, `GF_Unused*`,
  `MT_Unused16`, `MFE_Unused1`: no use in src/ or the listings; deleted. `C_FloridaChannel` is CityNames' own
  "Florida Chan."; it stays, with a comment for the hideout battle.
