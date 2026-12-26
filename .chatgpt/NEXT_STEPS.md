# Next steps

**Current phase: Package 3D Tavern implementation on a feature branch; Linux/Arch validation pending.**

Before starting a task, read PROJECT_STATE.md and audits/INDEX.md. Revalidate the current source baseline and relevant PR head. Package 3C is merged in PR #135; reuse its `TownUtf8Chain` contract and do not reopen it without a concrete source discrepancy.

## 0. Formatter Package 3C — complete, merged in PR #135

The 68-operation TownLeaders + TownGossip migration is complete in upstream PR #135. The PR contains the production changes, `formatter_package_3c_check`, static catalogue/source-scope contracts and related documentation. Both current-head CI jobs were green before the PR was merged.

Package 3C no longer has a pending implementation gate. Preserve its merged source/tests as the dependency for Package 3D.


## 1. Package 3D — Tavern (84 original operations): implementation in progress

The read-only audit and follow-up are recorded in [the full Tavern report](../docs/formatter-package-3d-tavern-audit.md), [the provenance supplement](../docs/deliverymission-provenance-audit.md) and [digest](audits/formatter-package-3d-tavern.md). B1 is closed for unmodified stock gameplay: invasion creates a `Mission`, not a `DeliveryMission`. Do not fabricate a vanilla fixture or repeat the accepted 84-call inventory. External edited/modded records remain outside the established field contract.

Implementation branch: `feat/formatter-package3d-tavern`, based on fork main after safe sync with upstream main following merged PR #135.
- 84/84 original formatter operations migrated: 55 `SetText` + 29 `AppendText`; no direct legacy formatter calls remain in `VisitTavern`.
- Two additional raw newline appends use `AppendRawLiteral` (typed staging in Modern; raw `strcat` in Matching). All 17 `WordWrap` and seven `WordWrapToThreeLines` sites publish atomically.
- `DescribeLogEvent`, `DescribeNearbyDeliveryMission` and `CreateRaymondoQuest` now write through optional sinks; their gameplay/RNG/state side effects stay in the one-shot producer. Gossip helper short-circuit and owner-buffer semantics remain unchanged.
- Added `TavernUtf8Chain.h`, registered it in `pirates.vcxproj`, and registered `game.formatter_package_3d.source_contract`. The real `Tavern.cpp` is part of the Linux game build.
- The accepted 37-scenario production-linked runtime matrix remains unimplemented. Python/tool/localization/catalogue CI passed on current head; Linux build/native CTest remain pending. No local build or Tavern runtime scenario/visual check is claimed.
- Next: verify current branch source and run CI `./build.sh` plus `ctest --test-dir build/linux --output-on-failure -R '^game\\.formatter_package_3d\\.'`. Do not mark complete until green.


## 2. Package 3E — Governor (83 operations): audit accepted

The full read-only audit and digest are recorded in [the full report](../docs/formatter-package-3e-governor-audit.md) and [digest](audits/formatter-package-3e-governor.md). Do not repeat the O01–O83 inventory or reopen accepted findings without a concrete source discrepancy.

Implementation constraints that must remain visible:
- Shared B1: the MT_NationAttacksTown DeliveryMission case is stock-game-unreachable; preserve it defensively only for nonstandard edited/modded records. The helper's side-effect/replay constraint remains independent.
- B14: retain conditional O75/O76 replacement and unconditional active-mission WordWrap/ShowGovernorBox/route consumer; unknown detailedType can display carried-forward buffer text.
- Keep DescribeNearbyDeliveryMission, CreateMendozaQuest and ReceiveGiftFromDaughter owner chains legacy until one-shot side-effect / pure-text replay boundaries exist.
- G3E-01–G3E-35 are proposed only; no tests, build, runtime or visual validation were executed.
- Acceptance of this audit does not authorize implementation.

## 3. Package 3F — exceptional dialogue chains (33 operations): accepted

The read-only audit is accepted and recorded in [the full report](../docs/formatter-package-3f-exceptional-dialogues-audit.md) and [digest](audits/formatter-package-3f-exceptional-dialogues.md). Do not repeat the 33-operation audit without a concrete discrepancy. It is not implemented and does not authorize implementation.

Two separately scoped residual operations remain in the raw inventory:
- TradeScreen "Your fleet is full" (1): read-only audit complete; accepted as a UTF-8 migration candidate using the existing literal helper. The HUD test belongs in the existing Headless Package 3A target. See [the focused report](../docs/formatter-package-3-trade-fleet-full-audit.md). No implementation has started.
- Shipwright refusal (1): read-only audit accepts a UTF-8 literal candidate with a legacy guard for `g_bTalkLikeAPirateDay`; see [the focused report](../docs/formatter-package-3-shipwright-refusal-audit.md). The separate Headless=false helper-test design is documented, but no helper, target or test is implemented.

Both residuals now have technical candidate dispositions, not implementation authorization. Russian translations for the shared refusal literals are deferred outside the UTF-8 migration; the current English-source fallback remains unchanged. They can be reviewed as a separate localization task after the technical migration.

## 4. UTF-8 migration preparation and implementation gate

The read-only Package 3 work is consolidated in [docs/formatter-analytical-closure.md](../docs/formatter-analytical-closure.md). The original 325-operation inventory is reconciled. PRs #131/#133 merged 55, PR #135 merged 68, and the active Package 3D branch migrates all 84 Tavern operations; 118 original operations remain unmigrated (Governor 83, Package 3F 33, residuals 2).

The six historical formatter-core gaps now have individual dispositions in [docs/formatter-core-six-gap-disposition.md](../docs/formatter-core-six-gap-disposition.md):
- Require complete UTF-8 buffer publication, SetText/AppendText semantics, wrapping order and atomic whole-chain fallback in each migrated consumer's production-linked tests.
- Use FormatUtf8Literal only for pure-ASCII source literals without @; use FormatUtf8(source, {}, output) for non-ASCII source text.
- Keep English/non-Russian paths on the legacy formatter until hook and language-table behavior are explicitly addressed.
- Defer reusable global parity, broad hook/legacy-quirk characterization and the CP1251 0x98 negative list fixture until their relevant expansion/retirement/input-domain gates.

Russian translations for the nine shared refusal literals are not part of the UTF-8 migration. Do not add catalogue rows in these formatter tasks; preserve the current English-source fallback. Translation can be reviewed separately after the technical migration.

Package 3D currently has only a static source-scope contract; its 37-scenario production-linked runtime matrix remains outstanding. Package 3E/3F and the two residual groups remain unimplemented and still need their production-linked tests built and run with their own authorized implementation tasks.

**Implementation guardrail:** Package 3C is complete and merged in PR #135. Package 3D is explicitly authorized by the user's implementation task and is proceeding on `feat/formatter-package3d-tavern`. Do not extend this authorization to Package 3E/3F or separate residuals. Do not commit directly to main or merge the Package 3D PR.
