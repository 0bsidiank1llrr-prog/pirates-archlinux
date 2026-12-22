# Architecture

## Purpose and status

This document describes the current architecture of the reconstructed game and the direction in which it should evolve.

The goal is to make the game easier to maintain and extend with ships, characters, quests, locations, items and additional
languages, without rewriting the recovered game or changing its established behaviour. This is an architectural guide,
not a claim that the proposed content systems already exist.

The project has an unusual constraint: it reconstructs the C++ source of the 2004 *Sid Meier's Pirates!* from the
original executable. The source must remain readable and build the complete game while preserving the original game's
behaviour. New architecture must respect that constraint rather than treating the existing game as disposable legacy code.

This document complements, and does not replace:

- [CLAUDE.md](../CLAUDE.md): project goals, build modes and working rules.
- [STYLE.md](../STYLE.md): source layout and C++ rules.
- [LEDGER.md](../LEDGER.md): reconstruction status and unresolved work.
- [docs/engine_changes.md](engine_changes.md): differences between Firaxis's Gamebryo and the available engine source.
- [docs/features/DECISIONS.md](features/DECISIONS.md): accepted modern features and gameplay-fix decisions.
- [localization/README.md](../localization/README.md): current localization overlay layout.

## 1. Non-negotiable constraints

### Preserve the reconstructed game

The primary product is the reconstructed C++ source. A change to existing game logic must be justified by evidence,
not merely by a preference for a different implementation.

Do not rewrite working reconstructed code for stylistic reasons. Keep changes targeted and follow STYLE.md.

### Keep the two build roles distinct

The same game source tree has two important build roles:

- **Matching build**: the original 32-bit compiler and libraries. It is an oracle used to compare reconstructed functions
  with the original executable. It is not the complete runnable game.
- **Modern build**: the runnable game. It uses the modern x64 toolchain and a source-built, patched Gamebryo engine.

Linux and macOS ports add platform-specific build and runtime layers around the shared game source. Platform-specific
changes must remain isolated as described in CLAUDE.md.

The matching build must not acquire modern features or bug fixes. The existing conditional conventions remain:

- \`PIRATES_BUGFIX\` for fixes to original defects.
- \`PIRATES_MODERN\` for modern-only features and behaviour.

The detailed rules for deciding which kind of fix is appropriate are in STYLE.md.

### Treat recovered data layouts as compatibility boundaries

\`game/GameTypes.h\`, \`game/GameGlobals.h\`, their definitions, fixed-size arrays, enum values and save serialization
represent recovered properties of the original game. They are not general-purpose extension points.

In particular, do not casually:

- change the numeric values or ordering of existing enums;
- resize or repurpose original arrays;
- change the layout of recovered structures;
- change the order or meaning of fields in the original save payload;
- assume that a value used as an array index can be replaced by a string identifier.

A change to one of these areas needs a specific compatibility analysis and the relevant reconstruction checks.

## 2. Current architecture

The current source is organised by subsystem under \`src/\`. This is the intended organisation for recovered game code;
the original translation-unit boundaries are not known.

| Area | Responsibility |
|---|---|
| \`core/\` | Files and streams, asset indexing, text, strings, threading, common utilities |
| \`game/\` | Shared game data, world state, economy, ship creation, game progression and saves |
| \`sailing/\` | World map, navigation, ship movement, sea life and sailing loop |
| \`battle/\`, \`land/\`, \`duel/\` | Sea battles, land battles and fencing |
| \`quest/\` | Missions, delivery missions, treasure maps and villain quests |
| \`town/\`, \`scene/\` | Town interactions, interiors and other game scenes |
| \`render/\`, \`audio/\`, \`ui/\` | Presentation, sound and user interface |
| \`input/\`, \`menu/\`, \`pedia/\`, \`sneak/\`, \`terrain/\` | Other focused game systems |
| \`platform/\` | Application startup, platform integration, input devices and OS-facing code |

The broad separation is useful and should remain. The existence of separate directories does not mean the current code
has strict dependency boundaries: many systems still communicate through shared globals and include one another's
headers.

### Shared game state

\`game/GameGlobals.h\` exposes a large set of globals, and \`game/GameTypes.h\` contains recovered enums and data types.
This reflects the original program's structure and is used throughout the reconstructed source.

Do not attempt a wholesale conversion to a new object model. For existing reconstructed code, preserve the current
representation unless a specific task requires a change.

For new systems:

- give each subsystem a clear owner for its state;
- expose a small header/API for other systems to use;
- avoid adding new global variables merely for convenient access;
- keep presentation code from becoming the owner of gameplay rules;
- do not make new content definitions depend on UI, rendering or platform implementation details.

The long-term direction is to reduce unnecessary coupling incrementally, not to refactor all globals in one project-wide pass.

### Engine, platform and assets

The game uses Gamebryo, with a modern engine source tree and project-specific compatibility changes. Rendering, audio,
input and platform integration are separate concerns. The platform layer should adapt OS and device facilities; it
should not become the home of gameplay rules.

\`core/AssetIndex\` and \`AssetStream\` already provide access to loose files and original FPK archives. The modern
localization overlays are mounted as higher-priority loose-file resources. This is the existing resource-loading
foundation and should be reused.

The asset index answers **where a file can be found**. It is not a semantic registry of game entities. A future content
registry must not duplicate file loading or become a second asset manager.

## 3. Target architecture

The target is a set of clear responsibilities, not a requirement to physically rearrange all existing source files.

\`\`\`mermaid
flowchart TB
    Platform["Platform adapters"]
    Engine["Engine and shared infrastructure"]
    Runtime["Game runtime and recovered rules"]
    Content["Content definitions and registry"]
    Localization["Localization"]
    Assets["AssetIndex and game assets"]
    Saves["Save data"]

    Platform --> Engine
    Engine --> Runtime
    Content --> Runtime
    Localization --> Runtime
    Content --> Assets
    Runtime <--> Saves
    Assets --> Engine
\`\`\`

The intended responsibilities are:

- **Platform**: windowing, devices, OS services and platform-specific startup.
- **Engine and infrastructure**: Gamebryo, rendering, audio, resource I/O, common utilities and input plumbing.
- **Game runtime**: simulation, rules, world state, combat, economy and interaction flow.
- **Content**: definitions of supported game entities and references between them.
- **Localization**: lookup of player-facing text by stable keys, with legacy text paths retained where required.
- **Save data**: persistence of runtime state, independent of the source format used for content definitions.

These boundaries are a direction for new work. They are not a claim that every existing dependency follows this graph today.

## 4. Content architecture

### Separate definitions from behaviour

The central design rule is:

**Data describes entities; C++ implements rules and behaviour.**

A definition should hold values and references that can be expressed safely as data: identifiers, names, base statistics,
asset paths, availability, relationships and supported configuration options.

C++ remains responsible for algorithms, simulation, AI, combat rules, scene transitions and any behaviour that cannot
be represented by an already implemented generic rule.

A new variation of an existing supported ship should eventually be describable as data. A genuinely new mechanic still
requires implementation and tests. The content system must not hide arbitrary executable code in data files.

### Proposed content domains

The following is a target organisation. These directories do not exist yet and should be introduced when the first
domain is implemented, not created as empty scaffolding.

\`\`\`text
content/
  ships/
  characters/
  quests/
  items/
  locations/
  factions/
  dialogues/
\`\`\`

Each domain should contain small, independently reviewable definitions. The exact file format and schema are open
decisions; do not choose YAML, JSON or TOML until the first content pilot demonstrates the required features.

### Stable identifiers

New content must use stable, human-readable, namespaced identifiers, for example:

- \`ship.black_pearl\`
- \`character.blackbeard\`
- \`quest.rescue_captain\`
- \`location.port_royale\`

IDs are identity, not display text. Renaming a localized name or changing a file path must not silently change an entity's
identity.

IDs must be unique within the content catalogue. References between definitions must be validated before the game uses
them. IDs must not be derived from load order, array position, translated text or a model filename.

Existing numeric enums and indices remain intact. Where new content needs to interact with an old subsystem, use an
explicit compatibility mapping or adapter. Do not replace legacy numeric values with strings inside recovered
structures.

### Content registry and validation

A future content registry should:

1. load definitions from the project's content roots;
2. validate syntax and schema versions;
3. reject duplicate IDs;
4. validate references to other definitions;
5. validate referenced assets through the existing asset system;
6. validate required localization keys;
7. expose immutable definitions to runtime systems after loading.

Prefer fail-fast diagnostics that identify the file, entity ID and invalid field. A missing required model or invalid
reference should be reported clearly rather than turning into an unrelated crash later.

The registry is separate from runtime state. Loading a definition should not create a live ship, character or quest.
Game systems decide when and how instances are created.

The first implementation should favour startup loading and deterministic results. Hot reload, external packages and
runtime content installation are not requirements at this stage.

### Domain expectations

These are design goals, not already implemented schemas.

**Ships**

A ship definition may eventually include its stable ID, legacy mapping where applicable, hull or class, gameplay
statistics, localized text keys and references to its model, animations, portrait and interface assets.

The current game has a finite set of legacy ship types and code paths that depend on their numeric values, groupings and
model mappings. The first ship work must audit every such dependency before changing the representation. A registry
alone does not make an additional ship type safe to use in every subsystem.

**Characters**

A character definition may contain identity, faction, role, localized names and descriptions, model and portrait
references, dialogue references and a behaviour identifier.

A behaviour identifier selects C++ behaviour already supported by the runtime. A new AI or interaction mechanic still
needs C++ implementation.

**Quests**

Quest definitions may describe supported triggers, conditions, stages, dialogue keys, actions and rewards. The runtime
should execute a deliberately small, typed set of operations.

Special story sequences that cannot be expressed cleanly by those operations may continue to use dedicated C++ code.
The goal is to make common quest patterns inexpensive to add, not to invent a general-purpose scripting language.

**Other domains**

Items, locations, factions and dialogue sets should follow the same identity and reference rules. Add a domain only when
the game needs it; do not build a generic framework for hypothetical entity types.

## 5. Localization

New content must be localizable from its first implementation.

Definitions should refer to text keys rather than embedding player-facing English or Russian strings. For example:

- \`ships.black_pearl.name\`
- \`characters.blackbeard.description\`
- \`quests.rescue_captain.title\`

The localization system resolves those keys for the active language and can use a documented fallback language when a
translation is missing. The fallback policy for new content must be defined when the content loader is implemented.

Keep the existing localization implementation working:

- language overlays live under \`localization/<tag>/\`;
- locale files mirror the virtual resource paths requested by the game;
- the Russian source catalogues are edited as UTF-8 and validated by the existing tools;
- legacy code-embedded strings and original hash-based lookups remain supported.

The current game has legacy text and bitmap-font encoding constraints. Do not assume that all runtime text can be changed
to UTF-8 as part of adding a new catalogue. Any encoding conversion must be explicit and tested against the actual
renderer and fonts.

## 6. Save compatibility

A content definition is not a save-game instance.

Definitions describe what an entity is. Runtime state describes what happened to a particular instance: damage, crew,
ownership, quest stage, inventory, completed objectives and other mutable values.

For new persistent content state:

- store stable content IDs, not display names or transient registry indices;
- store only the mutable state needed to resume the game;
- define what happens when a save references content that is no longer available;
- keep new fields versioned and length-delimited;
- make loading tolerant of extension data it does not understand where safe.

The existing save code writes the original game payload and, in the modern build, supports a tagged extension identified
by the \`P64X\` marker. The loader skips unknown extension chunks. This is a useful compatibility mechanism for future
modern-only state.

Do not change the original payload layout just to store new content. Any new save data must be added through a deliberate
extension with tests for old saves, current saves, missing optional data and unknown chunks. The exact policy for saves
containing unavailable custom content remains an open decision.

## 7. Testing and verification

Architecture changes must be testable at the layer where they are introduced.

- **Recovered C++ functions**: use the per-function structural gate and strict checks. A source change must retain its
  claim and evidence.
- **Gameplay logic**: use the existing differential logic harness where the relevant scenario is covered. Its current
  scenarios include world generation, monthly updates, land battle, save round trips and sailing.
- **Engine and asset loading**: extend the focused engine/resource tests for the behaviour being changed.
- **Localization**: use the existing catalogue validators and localization tests.
- **Content definitions**: a future validator should run without launching the game and check IDs, schemas, references,
  assets and localization keys.
- **Compatibility**: test the matching build when recovered original code is touched, and test the modern build and
  relevant platform builds for runtime changes.

For the ship pilot, compare every existing ship definition against the current baseline and verify that the modern game
uses the same characteristics and asset mappings. Also test save loading; a successful compile alone is not evidence
of compatibility.

The full executable's behaviour is not yet covered by one comprehensive differential test. Do not treat the existing
focused checks as proof that every gameplay path is covered.

## 8. Source and build organisation

Recovered gameplay code remains under \`src/<subsystem>/\`, following STYLE.md. Do not move files simply to make the
directory tree look more layered.

When adding a new C++ subsystem:

- give it a focused public header and a clear owner;
- include only the interfaces it needs;
- keep platform-specific code behind the established platform guards;
- add source and header files to the project/build source lists using the repository's existing conventions;
- add tests and reconstruction evidence where applicable.

Content definitions belong outside recovered C++ structures and should not require one new C++ translation unit per
entity. Generated build files remain generated; update their source or generator rather than editing generated output.

## 9. Explicit non-goals

The architecture does not currently call for:

- rewriting the game or replacing Gamebryo;
- converting all legacy globals and structures into a new object model;
- introducing an ECS solely for its own sake;
- embedding Lua or another general-purpose scripting VM;
- building a public modding API, plugin marketplace or hot-reload framework;
- making every original game system data-driven;
- changing original gameplay while performing a structural refactor.

The project does not have a public modding API as a goal in CLAUDE.md. The proposed content catalogue is an internal
authoring and runtime boundary for this project. A future decision to support external mods would require a separate
security, compatibility, packaging and support design.

## 10. Implementation sequence

Proceed in small steps and keep the game runnable.

1. **Audit ships**: trace the current ship enum, statistics table, spawn logic, shipwright model/name mappings, battle
   assumptions, save representation and all other uses of ship type values.
2. **Choose the first schema**: use the ship audit to define only the fields the current game actually needs. Choose a
   human-readable format and schema version then, rather than designing a universal format in advance.
3. **Build the smallest content loader and validator**: stable IDs, schema validation, reference checks and clear errors.
4. **Bridge the ship runtime**: connect definitions to the existing game representation without shifting legacy enum
   values, changing save payloads or changing the matching build.
5. **Prove parity**: verify all existing ships, relevant game paths, old saves and modern platform builds.
6. **Expand by demonstrated need**: reuse the proven approach for characters and then for common quest patterns.

Do not start character, quest and item registries in parallel before the first domain has established a simple, working
pattern. The ship pilot is successful only when it reduces the cost of adding content without making the existing game
harder to understand or less faithful.
