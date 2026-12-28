#!/usr/bin/env python3
"""Source-level contract for the narrowly scoped VisitMerchant refusal migration."""

from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
TOWN_MENU = (ROOT / "src/town/TownMenu.cpp").read_text(encoding="utf-8")
CHALLENGE = (ROOT / "src/game/Challenge.cpp").read_text(encoding="utf-8")
HARNESS = (ROOT / "linux/tests/townmenu_visit_utf8.cpp").read_text(encoding="utf-8")


def require(condition: bool, message: str) -> None:
    if not condition:
        raise SystemExit(message)


helper_start = TOWN_MENU.index("static bool PublishMerchantRefusalText(")
helper_end = TOWN_MENU.index("#ifndef PIRATES_TOWNMENU_VISIT_TESTING", helper_start)
helper = TOWN_MENU[helper_start:helper_end]

require("g_textFormatter.m_language == LANGUAGE_RUSSIAN" in helper,
        "the UTF-8 refusal path must remain Russian-only")
require("!g_bTalkLikeAPirateDay" in helper,
        "Pirate-Day text must continue through legacy OnTextFormatted")
require("TryFormatUtf8LiteralToBuffer(" in helper,
        "the selected refusal must be published through the existing literal buffer adapter")
require("g_textFormatter.SetText(refusal);" in helper,
        "UTF-8 failure must replay the already selected refusal through the legacy formatter")

visit_start = TOWN_MENU.index("void VisitMerchant(int cityIndex)")
visit_end = TOWN_MENU.index("void VisitShipwright(int cityIndex)", visit_start)
visit = TOWN_MENU[visit_start:visit_end]

for selected in (
    "g_player.specialItems[IT_IndianArtifact] == 0 ? g_textIndianNoHelp : g_textIndianCruel",
    "g_textPirateHunter",
    "g_textCaptainGrudge",
    "enemy ? g_textMerchantEnemy : g_textMerchantVillain",
):
    require(selected in visit, f"VisitMerchant refusal selection changed or disappeared: {selected}")
require("g_textIndianNoRisk" not in visit,
        "IndianNoRisk belongs to TownLeaders and must not be added to VisitMerchant")
require("if (g_bIndianRelations && g_cityStats[cityIndex].nation == NAT_Indian)" in visit,
        "the Indian-relations refusal guard must remain unchanged")
require("else if (g_bPirateHavenRelations && g_cityStats[cityIndex].nation == NAT_Pirate)" in visit,
        "the pirate-haven refusal guard must remain unchanged")
require("g_player.favorWithNations[NAT_Pirate] < HAVEN_HOSTILE_FAVOR_BELOW" in visit,
        "PirateHunter must retain priority below the existing hostile-favour threshold")
require("else if (g_bEnemyMerchantsRefuse && g_cityStats[cityIndex].nation >= NAT_Spanish" in visit,
        "the enemy-merchant refusal guard must remain unchanged")
require("g_warPeace[nation * NATION_SLOTS + g_player.allegiance] == WP_War" in visit,
        "the enemy-merchant war relation must remain unchanged")

publish = "PublishMerchantRefusalText(refusal, sizeof(g_strBuffer));"
wrap = "WordWrap(48, 0);"
box = "ShowMessageBox(g_hudWidth / 16, g_hudHeight / 16, \"\", 0, MESSAGE_BOX_NO_TIMEOUT, NULL, UpdateLeaderScene,"
require(publish in visit, "the selected refusal must use the new production publication helper")
require(visit.index(publish) < visit.index(wrap) < visit.index(box),
        "refusal publication, wrapping and MessageBox order must remain unchanged")

generic = "PublishMerchantNationalityRefusal((int)g_player.allegiance, sizeof(g_strBuffer));"
require(visit.count(generic) == 2,
        "both original generic NATIONALITY call sites must preserve the player's allegiance argument through the helper")
require("ShowMessageBox(g_hudWidth / 4, g_hudHeight / 12" in visit,
        "the generic NATIONALITY fallback must retain its original geometry")
require(visit.index("BeginLeaderScene(cityIndex, true);") < visit.index("TownMenuFadeOutScene();")
        < visit.index("EndLeaderScene();"),
        "leader-scene setup and cleanup order must remain unchanged")

for name, literal in (
    ("g_textIndianNoHelp", "'Your people have shown no understanding of ours, only cruelty. Why should I help you?'"),
    ("g_textIndianCruel", "'You may understand our ways, but you are no less cruel to us than your ignorant countrymen.'"),
    ("g_textPirateHunter", "'You're a filthy pirate-hunter! Get out of here!'"),
    ("g_textCaptainGrudge", "'Get out of here! The cap'n 'll have me neck if I'm caught helpin' you!'"),
    ("g_textMerchantEnemy", "'I'll not sell a single biscuit to the enemies of my King. Be off with you!'"),
    ("g_textMerchantVillain", "'Trade with villainous scum like you? Out of my shop before I call the guard, you black-hearted cutthroat!'"),
):
    require(name in visit, f"VisitMerchant no longer selects {name}")
    require(literal in CHALLENGE, f"the original source literal for {name} changed")


generic_helper = TOWN_MENU[TOWN_MENU.index("static bool PublishMerchantNationalityRefusal("):
                            TOWN_MENU.index("#ifndef PIRATES_TOWNMENU_VISIT_TESTING",
                                            TOWN_MENU.index("static bool PublishMerchantNationalityRefusal("))]
require("g_textFormatter.m_language == LANGUAGE_RUSSIAN" in generic_helper,
        "generic NATIONALITY UTF-8 formatting must remain Russian-only")
require("!g_bTalkLikeAPirateDay" in generic_helper,
        "generic NATIONALITY must retain Pirate-Day legacy formatting")
require("TryFormatUtf8TokensToBuffer(" in generic_helper and
        "Utf8FormatArgument::ListIndex(static_cast<size_t>(allegiance))" in generic_helper,
        "generic NATIONALITY must use the typed LIST_INDEX UTF-8 token API")
require("FormatUtf8Literal" not in generic_helper,
        "the tokenized generic refusal must not use the literal-only formatter")
require("g_textFormatter.SetText(s_merchantGenericNationalityRefusal, allegiance);" in generic_helper,
        "generic UTF-8 failure must replay the original SetText with the same allegiance")
require(TOWN_MENU.count("PublishMerchantNationalityRefusal((int)g_player.allegiance, sizeof(g_strBuffer));") == 2,
        "both original generic NATIONALITY call sites must use the shared typed helper")
require(visit.index("if (refusal != NULL)") < visit.index("PublishMerchantRefusalText(refusal, sizeof(g_strBuffer));") <
        visit.index("} else {") < visit.index("PublishMerchantNationalityRefusal((int)g_player.allegiance"),
        "selected-refusal failure must stay in its selected branch; generic fallback is only the refusal == NULL branch")
require("PublishMerchantNationalityRefusal((int)g_player.allegiance, sizeof(g_strBuffer));" in visit,
        "Modern generic fallback must use the typed helper")
legacy_start = visit.index("#else", visit.index("if (refusal != NULL)"))
require("PublishMerchantNationalityRefusal((int)g_player.allegiance, sizeof(g_strBuffer));" in visit[legacy_start:],
        "non-Modern generic fallback must use the helper's legacy-only implementation")



require("g_player.allegiance = NAT_English;" in HARNESS,
        "Russian NATIONALITY helper test must set a non-default player allegiance")
require("TestRussianMerchantNationalityCatalogueLookup" in HARNESS and "m_utf8Translations[hash]" in HARNESS,
        "Russian NATIONALITY coverage must exercise lookup by the expanded sentence hash")
require('else if (name == "merchant_refusal_russian_literals")' in HARNESS and
        "TestRussianMerchantNationalityCatalogueLookup();" in HARNESS,
        "Russian NATIONALITY coverage must extend the existing CTest scenario")
require('else if (name == "merchant_refusal_copy_failure") { TestRussianMerchantRefusalBufferCopyFallback(); TestMerchantNationalityPublicationFailure(); }' in HARNESS,
        "generic NATIONALITY publication failure must extend the existing CTest scenario")
require('else if (name == "merchant_refusal_utf8_failure") { TestRussianMerchantRefusalFormattingFallback(); TestRussianMerchantNationalityFormattingFallback(); }' in HARNESS,
        "generic formatting fallback must extend the existing CTest scenario")
require('else if (name == "merchant_refusal_non_russian") { TestNonRussianMerchantRefusalLegacyPath(); TestNonRussianMerchantNationalityLegacy(); }' in HARNESS,
        "non-Russian NATIONALITY coverage must extend the existing CTest scenario")
require('else if (name == "merchant_refusal_pirate_day") { TestRussianMerchantRefusalPirateDayLegacyPath(); TestPirateDayMerchantNationalityLegacy(); }' in HARNESS,
        "Pirate-Day NATIONALITY coverage must extend the existing CTest scenario")

print("VisitMerchant refusal source contract passed")
