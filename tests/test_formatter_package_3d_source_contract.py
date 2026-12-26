#!/usr/bin/env python3
"""Static source contract for the Tavern formatter migration.

This supplements, but does not replace, production-linked dialogue/gameplay tests.
The Linux game target compiles the real Tavern.cpp; the 37-scenario runtime matrix
from docs/formatter-package-3d-tavern-audit.md remains a separate validation task.
"""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
TAVERN = (ROOT / "src/town/Tavern.cpp").read_text(encoding="utf-8")
ADAPTER = (ROOT / "src/town/TavernUtf8Chain.h").read_text(encoding="utf-8")
CHAIN = (ROOT / "src/town/TownUtf8Chain.h").read_text(encoding="utf-8")


def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)


def count(pattern: str, source: str) -> int:
    return len(re.findall(pattern, source))


# The accepted baseline has 84 original formatter operations (55 SetText,
# 29 AppendText). 79 original formatter operations are migrated; five owner chains remain direct legacy.
require(count(r"\btext\.SetText\s*\(", TAVERN) == 52,
        "expected 52 typed Tavern SetText operations")
require(count(r"\btext\.AppendText\s*\(", TAVERN) == 27,
        "expected 27 migrated AppendText operations (raw newline appends are asserted separately)")
require(count(r"\bg_textFormatter\.SetText\s*\(", TAVERN) == 3,
        "expected three retained legacy SetText calls (event intro x2 and bartender prefix)")
require(count(r"\bg_textFormatter\.AppendText\s*\(", TAVERN) == 2,
        "expected two retained legacy intro-tail AppendText calls")
require(52 + 27 + 3 + 2 == 84,
        "the migrated and retained operations must reconcile to the 84-call audit")

# Wrapping remains at the original 24 consumption boundaries.
require(count(r"\btext\.Wrap\s*\(", TAVERN) == 17,
        "expected 17 wrapped Tavern message boundaries")
require(count(r"\btext\.WrapToThreeLines\s*\(", TAVERN) == 7,
        "expected seven three-line Duel/daughter/prison text boundaries")
require(count(r"\b(?<![\w.])WordWrap(?:ToThreeLines)?\s*\(", TAVERN) == 0,
        "a raw WordWrap call bypasses atomic chain publication")
require(count(r"\btext\.PublishAndReset\s*\(", TAVERN) == 5,
        "expected five no-wrap/retry publication points")

# Side-effecting producers are deliberately not part of fallback callbacks.
compact = re.sub(r"\s+", " ", TAVERN)
require(compact.count("DescribeLogEvent(eventIndex)") == 1,
        "event-log helper must execute exactly once")
require(compact.count("DescribeNearbyDeliveryMission(cityIndex, s_tavernNearbyDistance, -1)") == 1,
        "delivery helper must execute exactly once")
require(compact.count("CommentAboutDaughterOrUpgradeOrGoods(cityIndex)") == 2,
        "preserve the original short-circuit helper call count")
require(compact.count("CreateRaymondoQuest()") == 1,
        "Raymondo quest producer must execute exactly once")
for helper in ("DescribeLogEvent", "DescribeNearbyDeliveryMission",
               "CommentAboutDaughterOrUpgradeOrGoods", "CreateRaymondoQuest"):
    require(helper not in ADAPTER,
            f"{helper} must never be replayed by a formatter fallback")

# The two formerly raw newline appends use the raw-buffer chain operation, not
# TextFormatter::AppendText, so no additional OnTextFormatted hook is introduced.
require(TAVERN.count('strcat(g_strBuffer, "\\n");') == 0,
        "raw newline strcat remains in Tavern")
require(TAVERN.count('text.AppendRawLiteral("\\n");') == 2,
        "expected two pure newline appends in the staged buffer")
require("m_chain.AppendLiteral(literal, [literal] { std::strcat(g_strBuffer, literal); })" in ADAPTER,
        "Modern raw newline append must use typed staging and raw-strcat fallback")
require("std::strcat(g_strBuffer, literal);" in ADAPTER,
        "Matching raw newline append must not call TextFormatter::AppendText")
require(count(r'strcat\s*\(\s*g_strBuffer\s*,\s*"! "\s*\)', TAVERN) == 1,
        "the legacy English EventLog terminator must remain unchanged")

# The empty-rumour retry checks the published buffer, not a stale staging buffer.
require("while ((text.PublishAndReset(), g_strBuffer[0] == '\\0'));" in compact,
        "rumour retry must publish before testing for an empty message")

# Every token family used by the source must have an explicit typed mapping.
used_tokens = set(re.findall(r"@([A-Z][A-Z0-9_]*)", TAVERN))
mapped_tokens = {
    "ANATIONALITY", "APROP1", "APROP2", "CHAR", "CITYNAME", "EVILNAME",
    "ITEM", "NATIONALITY", "NATION", "NPCADJECTIVE", "NPCNAME", "NUM",
    "ORDINAL", "PCNAME", "PROP1", "PROP2", "PROP3", "RANK", "RAREPROP1",
    "RAREPROP2", "RELATIVE", "SHIPNAME", "SHIPTYPE", "SPEC", "TOP10",
    "UPGRADE", "UPGRADED", "ARELATIVE", "SPECED",
}
require(used_tokens <= mapped_tokens,
        f"unmapped token family in Tavern: {sorted(used_tokens - mapped_tokens)}")
for token in sorted(used_tokens):
    require(f'token == "{token}"' in ADAPTER or
            token in ("ARELATIVE", "SPECED"),
            f"missing explicit typed argument handling for @{token}")

# UTF-8 names must preserve the authoritative player/city/fleet stores and
# grammatical metadata. Other NameRecords use strict code-page conversion.
require("EnsureUtf8NamesInitialized()" in ADAPTER and "GetUtf8Names()" in ADAPTER,
        "authoritative UTF-8 name store is not used")
require("Utf8FormatName::TryCreate(record)" in ADAPTER,
        "legacy NameRecord conversion must remain strict and metadata-aware")
require("record.gender" in ADAPTER and "record.plural" in ADAPTER,
        "NameRecord grammatical metadata is not validated/preserved")

# Chain API needed by Tavern: vector arguments, atomic wrapping, whole-chain
# fallback, and an explicit reset after each publication.
for symbol in ("SetTokenVector", "AppendTokenVector", "WrapToThreeLines", "Reset"):
    require(symbol in CHAIN, f"TownUtf8Chain is missing {symbol}")
require("Format(source, arguments, false)" in CHAIN and
        "Format(source, arguments, true)" in CHAIN,
        "vector-based typed formatter overloads are not connected")
require("m_legacyOperations" in CHAIN and "operation();" in CHAIN,
        "whole-chain legacy replay support is missing")

# Duel text snapshots, route title and farewell are published before consumers.
require("text.PublishAndReset(); DuelOutcome result;" in compact,
        "villain opponent label must be published before Duel")
require("text.PublishAndReset(); DuelOptions options;" in compact,
        "guard-captain label must be published before Duel")
require("text.PublishAndReset(); ShowShipRouteOnMap(g_strBuffer, shipToShow" in compact,
        "barmaid route title must be published before route UI")
require("text.PublishAndReset(); ShowTavernBox(g_hudWidth / 3" in compact,
        "farewell message must be published before its no-wrap UI consumer")

print("Package 3D Tavern source contract passed")
