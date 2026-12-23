# Ship content domain audit

**Audited branch:** `main`  
**Audited commit:** `282fe870007686a96223c278aa4507fd6841458e`  
**Date:** 2026-12-22  
**Scope:** static source audit for a future data-driven ship-definition pilot. No runtime code or save format was changed.

## Executive summary

The current ship domain is not a single table that can be moved to a data file. It is a set of coupled representations:

1. 27 legacy ship type IDs, grouped into three tiers of nine hull families.
2. A 27-entry `ShipType` statistics/collision table.
3. Nine shared world-hull models and nine battle-hull models, selected by hull-family arithmetic.
4. Additional hull-family tables for sailing performance, sinking effects and wake effects.
5. C++ rules for ship selection/spawning, combat, movement, shipwright pricing and presentation.
6. Runtime ship instances stored in a fixed-size global array and serialized as raw structures.

**Recommendation:** begin with an immutable, data-backed definition layer for the existing 27 legacy types, but preserve every legacy numeric ID and every existing C++ rule. Treat hull-family/model selection and tier grouping as explicit compatibility mappings, not as accidental properties of a new content ID. Do not attempt to add new ship types in this first pilot.

## 1. Legacy type system

`src/game/GameTypes.h` defines `eShipType` with values 0–26, followed by `ST_None = -1`:

| Tier | Legacy IDs | Types |
|---|---:|---|
| Low | 0–8 | WarCanoe, Sloop, Brigantine, CoastalBarque, Fluyt, Merchantman, Frigate, FastGalleon, TradeGalleon |
| Middle | 9–17 | Pinnace, SloopOfWar, Brig, Barque, LargeFluyt, LargeMerchantman, LargeFrigate, WarGalleon, RoyalGalleon |
| Top | 18–26 | MailRunner, RoyalSloop, BrigOfWar, OceanBarque, WestIndiaman, EastIndiaman, ShipOfTheLine, FlagGalleon, TreasureGalleon |

The constants encode the layout:

- `SHIP_TYPE_COUNT = ST_TreasureGalleon + 1` → 27.
- `SHIP_KINDS = ST_Pinnace - ST_WarCanoe` → 9.
- `SHIP_TIERS = SHIP_TYPE_COUNT / SHIP_KINDS` → 3.
- `type % SHIP_KINDS` selects the hull family.
- `type / SHIP_KINDS` selects the tier.

These are active runtime contracts. For example, sailing speed indexes `g_pointsOfSail[shipType % SHIP_KINDS]`, while ship battle presentation derives scale from `shipType / SHIP_KINDS`.

**Consequence:** changing enum values, inserting a new value in the middle, or treating the 27 entries as unrelated IDs will break existing code and saved games.

## 2. Definition data

`src/game/GameGlobals.h` declares `g_shipTypes[SHIP_TYPE_COUNT]`; `src/game/GameGlobals.cpp` defines all 27 rows.

`ShipType` in `src/game/GameTypes.h` is 68 bytes and contains:

- size and handling;
- role (`eShipRole`: merchant, warship, or sloop);
- maximum crew, cannons and cargo;
- `fullModel`;
- collision extents and collision centre;
- four trailing fields documented as always 64 / unused.

The table is therefore more than balance values: its collision data is consumed by the ship-battle hit-test. `ShipBattleCore.cpp` uses the selected row to construct the hull collision box and to position damage-related geometry. The `Shipwright.cpp` uses the same stats for cargo/crew capacity, pricing and repair/upgrade calculations.

Do not infer semantics for the unused fields or `fullModel` from their current values. Preserve them exactly until their original meaning and all uses are established.

## 3. Models and hull families

`src/sailing/GameModels.cpp` loads exactly nine entries into `g_shipTypeModels`, indexed by hull family, and nine corresponding `g_shipBattleModels` entries. The world models include low-detail variants and nation/material setup. The battle models are separate assets with battle animations.

Representative mapping:

| Hull family index | World model | Low-detail model |
|---:|---|---|
| 0 | `tartane.kfm` | `tartane-lowend.kfm` |
| 1 | `sloop1.kfm` | `sloop1-lowend.kfm` |
| 2 | `ship_brigantine.kfm` | `ship_brigantine-lowend.kfm` |
| 3 | `barque.kfm` | `barque-lowend.kfm` |
| 4 | `fluyt.kfm` | `Fluyt-lowend.kfm` |
| 5 | `ship_merman.kfm` | `ship_merman-lowend.kfm` |
| 6 | `frigate.kfm` | `frigate-lowend.kfm` |
| 7 | `FastGalleon.kfm` | `FastGalleon-lowend.kfm` |
| 8 | `treasure_galleon.kfm` | `treasure_galleon-lowend.kfm` |

The shipwright clones a world model using `ship.type % SHIP_KINDS`; the map model cache in `MapShips.cpp` does the same. Ship battle selects the corresponding battle model. Nation-specific setup is also attached to some base models in C++.

**Consequence:** a future content definition may identify a world model and battle model, but the first bridge must retain the nine-family mapping and the existing model-loading lifecycle. A new arbitrary model per legacy type is not how the current engine is structured.

## 4. Other hull-family data

There are more tables keyed by the nine hull families than the model arrays:

- `g_pointsOfSail[9][16]` in `GameGlobals.cpp`: sailing speed by hull family and wind angle; read by `GetPointOfSailSpeed` in `BattleShipMotion.cpp`.
- `g_shipExplosionSizes[SHIP_KINDS]`: sinking explosion size.
- `g_bowFrothScales`, `g_sideFrothScales`, and `g_sideFrothDepths`: wake presentation.
- `g_sideFrothModels[9]`: family-specific wake assets.
- `g_traderShipTypes[32]` and `g_nationWarshipTypes[6][5]`: additional ship-type selection data.

These tables should be part of the pilot's dependency inventory. Moving only `g_shipTypes` would leave a split definition where some properties are data-backed and others remain silently coupled to numeric indices.

## 5. Runtime creation and gameplay rules

`src/game/ShipSpawn.cpp` obtains stats with `g_shipTypes[g_ships[shipIndex].type]`. Ship creation contains C++ rules that choose types based on nation, destination and city wealth. Special careers then override those choices:

- pirate hunters select from frigate / galleon / brig / sloop-of-war types and take the selected type's maximum crew and cannon values;
- privateers select a sloop or brigantine and derive crew, cannon and cargo values from its stats.

This is a good boundary for the principle **data describes entities; C++ implements rules and behaviour**. The first pilot should externalize the existing definition rows and their explicit mappings, not attempt to encode spawning algorithms as data.

Other reviewed consumers include:

- `src/sailing/MoveShip.cpp`: fleet handling, sailing speed, ship acceleration and combat behaviour use type stats or hull family.
- `src/battle/ShipBattleCore.cpp`: collision geometry, hull size, damage and battle visuals use type stats and tier/family arithmetic.
- `src/battle/BattleShipMotion.cpp`: point-of-sail speed uses hull family.
- `src/town/Shipwright.cpp`: display name, cargo, capacity, price, repair/upgrade and model selection use legacy type values and stats.
- `src/sailing/MapShips.cpp`: world-model cache is keyed by hull family.

The name lookup in `ShipSpawn.cpp` is also coupled to role and nation: it indexes the legacy ship-name table using `(ShipTypeOf(shipIndex).type + nation * 3) * 64 + nameIndex`. This is not a direct mapping from ship type ID to a unique display name.

## 6. Save-game and ABI boundary

`Ship` in `src/game/GameTypes.h` is asserted to be 1,116 bytes. It stores the ship type in a `short`; `g_ships` is a fixed `Ship[SHIP_COUNT]` array with `SHIP_COUNT = 256`.

`src/game/SaveGame.cpp` serializes `g_ships` with `LoadOrSaveData(g_ships, sizeof(g_ships))` as part of the legacy core payload. The modern `P64X` extension is a sequence of tagged, length-delimited chunks and skips unknown chunks, but that does **not** make changing the meaning or valid range of the saved `Ship::type` safe.

For the first pilot:

- keep `eShipType` numeric values unchanged;
- keep `Ship` layout and `g_ships` size unchanged;
- do not serialize content definitions or replace the saved type with a string ID;
- do not add new runtime type values;
- do not change the original save payload or matching build.

A future save extension may be useful for genuinely new per-instance state, but it is not a substitute for stable legacy type IDs and compatibility mappings.

## 7. Recommended first-pilot shape

The smallest useful pilot is a **read-only definition registry for the existing 27 ship types**, with no gameplay behaviour changes.

1. Define a stable content ID for each legacy type (for example, `ship.sloop`) and an explicit, reviewed mapping from that ID to the existing numeric `eShipType`.
2. Represent the complete current `ShipType` row, including collision geometry and currently unused fields, without silently normalizing or dropping values.
3. Represent tier and hull-family mapping explicitly. Do not derive compatibility from content-ID ordering.
4. Keep world model, low-detail model and battle model references in a separate hull-family mapping initially, because the current runtime shares those assets across three tiers.
5. Keep point-of-sail, explosion and wake tables in their existing C++ locations for the first parity step; include them in the audit/validator so omissions are visible. Consider data migration only after a parity harness exists.
6. Load and validate definitions before gameplay initialization; reject duplicate IDs, missing required fields, invalid legacy mappings, missing referenced assets and incomplete family coverage.
7. Expose immutable definitions to C++ through a narrow adapter. Existing code continues to use the legacy type and runtime state; the adapter resolves the corresponding definition.
8. Keep matching-build code and legacy global/struct layouts untouched. If the loader cannot be included in the matching build without changing reconstruction behaviour, guard it to the modern build.

The file format and schema should be chosen only after a concrete loader prototype and repository conventions are reviewed. This audit does not select JSON, YAML or TOML.

## 8. Parity and validation checklist

Before replacing any reads of `g_shipTypes`, capture a baseline and compare:

- all 27 legacy IDs map to exactly one definition, and each definition maps back to the same ID;
- every numeric field in every `ShipType` row matches the current table;
- all nine hull families have world, low-detail and battle model references;
- all nine point-of-sail rows and all family-sized effect arrays remain unchanged;
- spawn results for nation/destination/wealth and special careers remain unchanged, including random-call order;
- shipwright displayed names, capacities, costs, repairs, upgrades and models remain unchanged;
- map sailing, battle collision/hit tests, damage, sinking and wake presentation remain unchanged;
- old saves load with the same `Ship::type` values and produce the same ship presentation and behaviour;
- matching-build gates remain unaffected.

The repository's function gate and original-executable differential workflow should be used where a change touches reconstructed functions. A static table comparison is necessary but not sufficient for behavioural parity.

## 9. Audit boundaries and open questions

This is a source-level architecture audit, not a complete binary-to-source proof of every ship-related call site. Before implementation, do a final repository-wide reference pass for `eShipType`, `g_shipTypes`, `SHIP_KINDS`, `g_shipTypeModels`, `g_shipBattleModels`, and the family-indexed effect tables. In particular:

- establish the intended meaning and use of `ShipType::fullModel` and the trailing constant fields;
- trace every consumer of the trader/warship selection arrays;
- verify all ship-name table construction/loading paths and their localization/asset dependencies;
- inspect the complete shipwright model pose/button mapping and any pedia/UI type-index assumptions;
- determine whether any external tools or extracted asset manifests assume the current 0–26 ordering.

Until those checks are complete, the 27-entry definition table should be treated as a compatibility-preserving extraction, not as a new extensible ship catalogue.
