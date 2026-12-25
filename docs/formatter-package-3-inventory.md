# Formatter Package 3 — source inventory and migration audit

**Status:** read-only source audit. No game code or runtime behavior was changed.

- Repository: knightofflamingsword-beep/pirates-archlinux
- Exact audited baseline: d25baaae555ede05294f90f3c19cca7d2d2b918a
- Branch: audit/formatter-package-3-inventory
- Scope: seven complete source files.
- Platform scope: Linux/Arch; Windows-specific work excluded.

## 1. Audit method and limitations

All seven source files were fetched at the immutable baseline. A lexical scan enumerated every g_textFormatter.SetText( and AppendText( occurrence, parsed balanced call parentheses and top-level argument expressions, and recorded source line numbers. Counts were recomputed from source and match the supplied raw counts.

Token definitions were read from localization/ru/text.ini. The argument model and production implementation were checked in src/core/TextFormat.h and src/core/TextFormat.cpp. The compatibility contract was checked in docs/formatter-compatibility-audit.md.

This is static source inspection. It does not prove runtime reachability, actual rendering, or visual parity. A lexical count is not an independently migratable operation. Chain groups are lexical source-order candidates, not a control-flow proof. Function labels are best-effort; verify the exact enclosing declaration where multiline signatures or nested constructs make it ambiguous.

## 2. Per-file inventory and exact counts

| Complete source file | SetText | AppendText | Raw total |
|---|---:|---:|---:|
| src/town/TownMenu.cpp | 15 | 28 | 43 |
| src/town/TradeScreen.cpp | 25 | 3 | 28 |
| src/town/Tavern.cpp | 55 | 29 | 84 |
| src/town/Governor.cpp | 45 | 38 | 83 |
| src/town/Shipwright.cpp | 18 | 1 | 19 |
| src/town/TownGossip.cpp | 6 | 4 | 10 |
| src/town/TownLeaders.cpp | 36 | 22 | 58 |
| **Total** | **200** | **125** | **325** |

## 3. Line-by-line call-site inventory

Every lexical occurrence is listed. Format expressions and argument expressions are preserved in source order. Token kinds are taken from the RU text.ini, not inferred from token names.

| File | Line | Operation | Containing function* | Format expression | Remaining arguments | Tokens / actual Type | Format source | Initial disposition |
|---|---:|---|---|---|---|---|---|---|
| src/town/TownMenu.cpp | 285 | SetText | verify enclosing function | refusal |  | — | dynamic/conditional | candidate; consumer review |
| src/town/TownMenu.cpp | 290 | SetText | verify enclosing function | "We do not trade with @NATIONALITY heretics.\n" | (int)g_player.allegiance | @NATIONALITY=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 295 | SetText | verify enclosing function | "We do not trade with @NATIONALITY heretics.\n" | (int)g_player.allegiance | @NATIONALITY=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 380 | SetText | verify enclosing function | "With great anticipation, the loot is divided among the crew. " |  | — | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 405 | AppendText | verify enclosing function | shareText | crewShare | — | dynamic/conditional | chain-only |
| src/town/TownMenu.cpp | 418 | AppendText | verify enclosing function | "You'll be able to keep your flagship @SHIPNAME. " | g_playerShipNames[0] | @SHIPNAME=__PER (Name(gender,singular)) | literal | chain-only |
| src/town/TownMenu.cpp | 419 | AppendText | verify enclosing function | "As @DIFFICULTY captain, your @SHARE percent share of the loot comes to @NUM \x01.\n" | g_difficulty, g_difficulty, playerShare | @DIFFICULTY=__VAR (ListIndex); @SHARE=__VAR (ListIndex); @NUM=__NUM (Number(int)) | literal | chain-only |
| src/town/TownMenu.cpp | 421 | AppendText | verify enclosing function | " OK, sounds good.\n Never mind, we'll divide later.\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 440 | SetText | verify enclosing function | "Your health is @HEALTH and as the months pass you quickly become bored with life on "
                              "land. " | age | @HEALTH=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 444 | SetText | verify enclosing function | "Though your health is @HEALTH, still as the months pass you quickly become bored with "
                              "life on land. " | age | @HEALTH=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 448 | AppendText | verify enclosing function | "And so your flagship is refit and a bold crew assembled as you prepare to set sail for "
                             "further adventures!\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 451 | AppendText | verify enclosing function | " Continue as @DIFFICULTY captain.\n" | g_difficulty | @DIFFICULTY=__VAR (ListIndex) | literal | chain-only |
| src/town/TownMenu.cpp | 452 | AppendText | verify enclosing function | " Advance to @DIFFICULTY captain.\n" | g_difficulty + 1 | @DIFFICULTY=__VAR (ListIndex) | literal | chain-only |
| src/town/TownMenu.cpp | 453 | AppendText | verify enclosing function | " Retire from pirating.\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 455 | AppendText | verify enclosing function | " Continue as @DIFFICULTY captain.\n" | g_difficulty | @DIFFICULTY=__VAR (ListIndex) | literal | chain-only |
| src/town/TownMenu.cpp | 456 | AppendText | verify enclosing function | " Revert to @DIFFICULTY captain.\n" | g_difficulty - 1 | @DIFFICULTY=__VAR (ListIndex) | literal | chain-only |
| src/town/TownMenu.cpp | 457 | AppendText | verify enclosing function | " Retire from pirating.\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 459 | AppendText | verify enclosing function | " Continue as @DIFFICULTY captain.\n" | g_difficulty | @DIFFICULTY=__VAR (ListIndex) | literal | chain-only |
| src/town/TownMenu.cpp | 460 | AppendText | verify enclosing function | " Retire from pirating.\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 464 | SetText | verify enclosing function | "Time and the ravages of the sea have taken their toll on your health. " |  | — | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 465 | AppendText | verify enclosing function | "After @NUM years of action and adventure, it is finally time to retire.\n" | g_elapsedYears | @NUM=__NUM (Number(int)) | literal | chain-only |
| src/town/TownMenu.cpp | 484 | SetText | verify enclosing function | "Are you sure you want to retire and end your career?\n No, adventure awaits.\n Yes, it is "
                          "time.\n" |  | — | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 506 | SetText | verify enclosing function | "@MONTH @NUM\n" | g_elapsedGameTicks / TICKS_PER_MONTH % s_monthsPerYear, g_eraStartYear + g_elapsedYears | @MONTH=__VAR (ListIndex); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 857 | SetText | verify enclosing function | description | (int)stats.nation, GetCityRank(cityIndex), g_cityNames[cityIndex], stats.populationLevel * s_townPeoplePerPopulationLevel | — | dynamic/conditional | candidate; consumer review |
| src/town/TownMenu.cpp | 860 | AppendText | verify enclosing function | "@UNIQUES" | cityIndex | @UNIQUES=__VAR (ListIndex) | literal | chain-only |
| src/town/TownMenu.cpp | 866 | AppendText | verify enclosing function | "\nDo you...\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 868 | AppendText | verify enclosing function | " Talk to the Captain\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 873 | AppendText | verify enclosing function | " Talk to @TOP10 (at sea)\n" | g_topPirateNames[pirateHere] | @TOP10=__MALE (Name(fixed male singular)) | literal | chain-only |
| src/town/TownMenu.cpp | 878 | AppendText | verify enclosing function | " Talk to @TOP10\n" | g_topPirateNames[pirateHere] | @TOP10=__MALE (Name(fixed male singular)) | literal | chain-only |
| src/town/TownMenu.cpp | 885 | AppendText | verify enclosing function | "\nDo you...\n Talk to the Chief\n Trade with the Chief\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 888 | AppendText | verify enclosing function | "\nDo you...\n Talk to the Abbot\n Trade with the Abbot\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 891 | AppendText | verify enclosing function | "\nDo you...\n Talk to the Mayor\n Visit the Tavern\n Trade with the Merchant\n "
                                     "Consult with the Shipwright\n Divide the Plunder\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 903 | AppendText | verify enclosing function | options |  | — | dynamic/conditional | chain-only |
| src/town/TownMenu.cpp | 911 | AppendText | verify enclosing function | " Check Status\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 931 | AppendText | verify enclosing function | leave |  | — | dynamic/conditional | chain-only |
| src/town/TownMenu.cpp | 1055 | SetText | verify enclosing function | "'Captain, there's a group of @NUM men back at the tavern eager to join our "
                                          "crew.'\n" | g_curRecruitableMen | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 1059 | AppendText | verify enclosing function | " Let's sign them up.\n No matter, cast off!\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 1071 | SetText | verify enclosing function | "'@RANK @PCNAME, the governor requests the pleasure of your company!'\n" | (int)rank, g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 1074 | AppendText | verify enclosing function | " Very well, tell him I'm coming.\n No matter, cast off!\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 1089 | SetText | verify enclosing function | "'Captain, the merchant will offer a good price for those goods we're "
                                          "hauling.'\n" |  | — | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 1092 | AppendText | verify enclosing function | " Let's sell them then.\n No matter, cast off!\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 1107 | SetText | verify enclosing function | "The crew is mutinous after @NUM months of sailing. Roll call reveals that 1 "
                                          "crewman has deserted.\n" | (int)g_player.monthsAtSea | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 1111 | SetText | verify enclosing function | "The crew is mutinous after @NUM months of sailing. Roll call reveals that "
                                          "@NUM crewmen have deserted.\n" | (int)g_player.monthsAtSea, deserters | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 461 | SetText | verify enclosing function | "Buy @ITEM for @NUM gold" | good, m_prices[good] | @ITEM=__VAR (ListIndex); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 463 | SetText | verify enclosing function | "Take @ITEM" | good | @ITEM=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 469 | SetText | verify enclosing function | "Sell @ITEM for @NUM gold" | good, m_prices[good] | @ITEM=__VAR (ListIndex); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 471 | SetText | verify enclosing function | "Drop @ITEM" | good | @ITEM=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 479 | SetText | verify enclosing function | "Sell all cargo for @NUM gold" | sellAllValue | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 690 | SetText | verify enclosing function | "Take All!" |  | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 702 | SetText | verify enclosing function | "Sell All!" | sellAllValue | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 714 | SetText | verify enclosing function | "@PCNAME" | g_playerName | @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 719 | SetText | verify enclosing function | "@TRADER" | m_mode | @TRADER=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 761 | SetText | verify enclosing function | format | amount | — | dynamic/conditional | candidate; consumer review |
| src/town/TradeScreen.cpp | 777 | SetText | verify enclosing function | format | amount | — | dynamic/conditional | candidate; consumer review |
| src/town/TradeScreen.cpp | 804 | SetText | verify enclosing function | "(@NUM months)" | months | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 811 | SetText | verify enclosing function | "@NUM gold" | m_prices[good] | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 817 | SetText | verify enclosing function | "@ITEM" | good | @ITEM=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 828 | SetText | verify enclosing function | "Space in hold: @NUM tons" | space | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 836 | SetText | verify enclosing function | m_mode == TM_Merchant ? "Total stock: @NUM tons" : "Total cargo: @NUM tons" | total | @NUM=__NUM (Number(int)) | dynamic/conditional | candidate; consumer review |
| src/town/TradeScreen.cpp | 876 | SetText | verify enclosing function | "@NUM gold pieces plundered!" | m_shownGold | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 891 | SetText | verify enclosing function | "What shall we do with the enemy ship, Captain? " |  | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 892 | AppendText | verify enclosing function | "(@SHIPTYPE, @NUM tons)" | g_ships[m_prizeShip].type, g_shipTypes[g_ships[m_prizeShip].type].maxCargo | @SHIPTYPE=__VAR (ListIndex); @NUM=__NUM (Number(int)) | literal | chain-only |
| src/town/TradeScreen.cpp | 896 | AppendText | verify enclosing function | " We are short @NUM crew to keep our fleet sailing at full speed.\n" | CalculateCrewRequirement(m_prizeShip) + fleetCrew - g_player.crew | @NUM=__NUM (Number(int)) | literal | chain-only |
| src/town/TradeScreen.cpp | 899 | AppendText | verify enclosing function | " We need @NUM of our @NUM available crew to keep her sailing.\n" | CalculateCrewRequirement(m_prizeShip), available | @NUM=__NUM (Number(int)) | literal | chain-only |
| src/town/TradeScreen.cpp | 908 | SetText | verify enclosing function | "Keep her" |  | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 915 | SetText | verify enclosing function | "Sink her" |  | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 923 | SetText | verify enclosing function | "Warning - Fleet speed reduced" |  | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 936 | SetText | verify enclosing function | "Hull Damage: @NUM%" | g_ships[m_prizeShip].hullDamage | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 939 | SetText | verify enclosing function | "Sail Damage: @NUM%" | g_ships[m_prizeShip].sailDamage | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 953 | SetText | verify enclosing function | "No Upgrades" |  | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 972 | SetText | verify enclosing function | "Your fleet is full." |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 251 | SetText | verify enclosing function | g_textPirateHunter |  | — | dynamic/conditional | candidate; consumer review |
| src/town/Tavern.cpp | 292 | SetText | verify enclosing function | "A motley collection of @CITYNAME's finest have gathered at the tavern this "
                                    "evening." | g_cityNames[cityIndex] | @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 315 | SetText | verify enclosing function | format | g_cityNames[cityIndex] | — | dynamic/conditional | candidate; consumer review |
| src/town/Tavern.cpp | 325 | AppendText | verify enclosing function | " Your inquiries here are completed.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 327 | AppendText | verify enclosing function | " Who would you like to talk to?\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 344 | SetText | verify enclosing function | "'Shhh, can't talk now. The captain of the guard'll lock me up for loose "
                                            "talk.'\n" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 352 | SetText | verify enclosing function | "The bartender motions you over, " |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 382 | AppendText | verify enclosing function | remark |  | — | dynamic/conditional | chain-only |
| src/town/Tavern.cpp | 402 | SetText | verify enclosing function | "The bartender motions you over, 'The @EVILNAME is hiding "
                                                            "in the back. If you wish, I will take you to him.'\n" | g_evilNames[villain - V_Mendoza] | @EVILNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 407 | SetText | verify enclosing function | "The bartender motions you over, 'The @NPCADJECTIVE "
                                                            "@CHAR. @NPCNAME is hiding in the back. If you wish, I "
                                                            "will take you to him.'\n" | villain - V_Chatterly, (char)(mission % CRIMINAL_LETTER_COUNT + 'A'), g_criminalNames[villain - V_Chatterly] | @NPCADJECTIVE=__VAR (ListIndex); @CHAR=__CHAR (Character(char)); @NPCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 415 | SetText | verify enclosing function | "The bartender motions you over, 'The @TOP10 is hiding in "
                                                            "the back. If you wish, I will take you to him.'\n" | g_topPirateNames[villain] | @TOP10=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 420 | AppendText | verify enclosing function | " Yes, he must answer to me.\n No, the time is not right.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 430 | SetText | verify enclosing function | "'You have found me at last Mr. @PCNAME, but you will regret "
                                                        "crossing swords with me! En Garde!'\n" | g_playerName | @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 435 | SetText | verify enclosing function | "'Guards, take this pathetic creature and escort him to the "
                                                        "prison. " |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 437 | AppendText | verify enclosing function | "Perhaps he will think twice before challenging a master "
                                                           "swordsman such as myself!'\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 443 | SetText | verify enclosing function | "'You are a master swordsman, sir. " |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 444 | AppendText | verify enclosing function | "I will return to face justice in @CITYNAME. " | g_cityNames[g_missions[mission].issuingCity] | @CITYNAME=__PER (Name(gender,singular)) | literal | chain-only |
| src/town/Tavern.cpp | 451 | AppendText | verify enclosing function | "You have certainly earned your reward. (@NUM "
                                                                       "\x01)" | g_missions[mission].reward | @NUM=__NUM (Number(int)) | literal | chain-only |
| src/town/Tavern.cpp | 455 | AppendText | verify enclosing function | " But perhaps a gift of @RAREPROP1 will "
                                                                           "encourage you to overlook the overblown "
                                                                           "charges against me.'\n" | item | @RAREPROP1=__VAR (ListIndex) | literal | chain-only |
| src/town/Tavern.cpp | 460 | AppendText | verify enclosing function | " But perhaps a gift of @RAREPROP2 will "
                                                                           "encourage you to overlook the overblown "
                                                                           "charges against me.'\n" | item | @RAREPROP2=__VAR (ListIndex) | literal | chain-only |
| src/town/Tavern.cpp | 465 | AppendText | verify enclosing function | " No, you must stand trial.\n Excellent, I'll "
                                                                       "take it.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 468 | AppendText | verify enclosing function | "You have certainly earned your reward.' (@NUM "
                                                                       "\x01)" | g_missions[mission].reward | @NUM=__NUM (Number(int)) | literal | chain-only |
| src/town/Tavern.cpp | 480 | SetText | verify enclosing function | "'You are a master swordsman, sir. I will reveal to "
                                                                "you the truth that you seek. " |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 482 | AppendText | verify enclosing function | "Your @RELATIVE is held captive in a remote "
                                                                   "location. " | g_player.nRelativesFound | @RELATIVE=__VAR (ListIndex) | literal | chain-only |
| src/town/Tavern.cpp | 485 | AppendText | verify enclosing function | "This map should help you in your quest to restore "
                                                                   "your family.'\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 492 | SetText | verify enclosing function | "The evil Marquis leaps out of the window and "
                                                                "disappears. " |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 494 | AppendText | verify enclosing function | "Among the papers in his room is a fragment of a "
                                                                   "map showing the location of his secret hideout, "
                                                                   "deep in indian territory." |  | — | literal | chain-only |
| src/town/Tavern.cpp | 511 | SetText | verify enclosing function | "@EVILNAME" | g_evilNames[villainHere - V_Mendoza] | @EVILNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 513 | SetText | verify enclosing function | "Mr. @CHAR. @NPCNAME" | (char)(mission % CRIMINAL_LETTER_COUNT + 'A'), g_criminalNames[villainHere - V_Chatterly] | @CHAR=__CHAR (Character(char)); @NPCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 518 | SetText | verify enclosing function | "@TOP10" | g_topPirateNames[villainHere] | @TOP10=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 522 | SetText | verify enclosing function | "Mendoza" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 553 | SetText | verify enclosing function | "The governor's daughter is held hostage in a back "
                                                                "room. " |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 555 | AppendText | verify enclosing function | "'Oh dear @RANK @PCNAME, I dreamt every night that you would come to "
                                            "rescue me! " | (unsigned char)g_player.promotions[g_cityStats[daughterCity].nation], g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | chain-only |
| src/town/Tavern.cpp | 560 | AppendText | verify enclosing function | "Let us return to my father in @CITYNAME and speak "
                                                                   "of our future together.'\n" | g_cityNames[daughterCity] | @CITYNAME=__PER (Name(gender,singular)) | literal | chain-only |
| src/town/Tavern.cpp | 587 | SetText | verify enclosing function | "You are arrested and locked away in the @CITYNAME prison.\n" | g_cityNames[cityIndex] | @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 616 | SetText | verify enclosing function | "The bartender motions you over, 'The evil "
                                                                    "@EVILNAME is on his way here, he set sail from "
                                                                    "@CITYNAME @NUM days ago.'\n" | g_evilNames[villain - V_Mendoza], g_cityNames[s.startingCity], daysAgo | @EVILNAME=__MALE (Name(fixed male singular)); @CITYNAME=__PER (Name(gender,singular)); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 623 | SetText | verify enclosing function | "The bartender motions you over, 'The evil "
                                                                    "@NPCADJECTIVE @CHAR. @NPCNAME is on his way "
                                                                    "here, he set sail from @CITYNAME @NUM days "
                                                                    "ago.'\n" | villain - V_Chatterly, (char)(mission % CRIMINAL_LETTER_COUNT + 'A'), g_criminalNames[villain - V_Chatterly], g_cityNames[s.startingCity], daysAgo | @NPCADJECTIVE=__VAR (ListIndex); @CHAR=__CHAR (Character(char)); @NPCNAME=__MALE (Name(fixed male singular)); @CITYNAME=__PER (Name(gender,singular)); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 633 | SetText | verify enclosing function | "The bartender motions you over, 'The evil @TOP10 "
                                                                    "is on his way here, he set sail from @CITYNAME "
                                                                    "@NUM days ago.'\n" | g_topPirateNames[villain], g_cityNames[s.startingCity], daysAgo | @TOP10=__MALE (Name(fixed male singular)); @CITYNAME=__PER (Name(gender,singular)); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 640 | AppendText | verify enclosing function | " I see. I'll note that in my log.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 663 | SetText | verify enclosing function | "The bartender motions you over, 'The evil "
                                                                    "@EVILNAME was seen in town, but set sail @NUM "
                                                                    "days ago in the direction of @CITYNAME.'\n" | g_evilNames[villain - V_Mendoza], daysAgo, g_cityNames[s.destinationCity] | @EVILNAME=__MALE (Name(fixed male singular)); @NUM=__NUM (Number(int)); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 670 | SetText | verify enclosing function | "The bartender motions you over, 'The evil "
                                                                    "@NPCADJECTIVE @NPCNAME was seen in town, but set "
                                                                    "sail @NUM days ago in the direction of "
                                                                    "@CITYNAME.'\n" | villain - V_Chatterly, g_criminalNames[villain - V_Chatterly], daysAgo, g_cityNames[s.destinationCity] | @NPCADJECTIVE=__VAR (ListIndex); @NPCNAME=__MALE (Name(fixed male singular)); @NUM=__NUM (Number(int)); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 679 | SetText | verify enclosing function | "The bartender motions you over, 'The evil @TOP10 "
                                                                    "was seen in town, but set sail @NUM days ago in "
                                                                    "the direction of @CITYNAME.'\n" | g_topPirateNames[villain], daysAgo, g_cityNames[s.destinationCity] | @TOP10=__MALE (Name(fixed male singular)); @NUM=__NUM (Number(int)); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 686 | AppendText | verify enclosing function | " Hmmmm, I'll note that in my log.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 712 | SetText | verify enclosing function | "The bartender scratches his head, 'The evil "
                                                                    "@EVILNAME? Last I heard he had left @CITYNAME "
                                                                    "and was headed in the direction of @CITYNAME.'\n" | g_evilNames[villain - V_Mendoza], g_cityNames[s.startingCity], g_cityNames[s.destinationCity] | @EVILNAME=__MALE (Name(fixed male singular)); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 720 | SetText | verify enclosing function | "The bartender scratches his head, 'The evil "
                                                                    "@NPCADJECTIVE @NPCNAME? Last I heard he had left "
                                                                    "@CITYNAME and was headed in the direction of "
                                                                    "@CITYNAME.'\n" | villain - V_Chatterly, g_criminalNames[villain - V_Chatterly], g_cityNames[s.startingCity], g_cityNames[s.destinationCity] | @NPCADJECTIVE=__VAR (ListIndex); @NPCNAME=__MALE (Name(fixed male singular)); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 730 | SetText | verify enclosing function | "The bartender scratches his head, 'The evil "
                                                                    "@TOP10? Last I heard he had left @CITYNAME and "
                                                                    "was headed in the direction of @CITYNAME.'\n" | g_topPirateNames[villain], g_cityNames[s.startingCity], g_cityNames[s.destinationCity] | @TOP10=__MALE (Name(fixed male singular)); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 741 | SetText | verify enclosing function | "The bartender scratches his head, 'The evil "
                                                                    "@EVILNAME? Last I heard he was holed up in "
                                                                    "@CITYNAME.'\n" | g_evilNames[villain - V_Mendoza], g_cityNames[s.destinationCity] | @EVILNAME=__MALE (Name(fixed male singular)); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 748 | SetText | verify enclosing function | "The bartender scratches his head, 'The evil "
                                                                    "@NPCADJECTIVE @NPCNAME? Last I heard he was "
                                                                    "holed up in @CITYNAME.'\n" | villain - V_Chatterly, g_criminalNames[villain - V_Chatterly], g_cityNames[s.destinationCity] | @NPCADJECTIVE=__VAR (ListIndex); @NPCNAME=__MALE (Name(fixed male singular)); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 756 | SetText | verify enclosing function | "The bartender scratches his head, 'The evil "
                                                                    "@TOP10? Last I heard he was holed up in "
                                                                    "@CITYNAME.'\n" | g_topPirateNames[villain], g_cityNames[s.destinationCity] | @TOP10=__MALE (Name(fixed male singular)); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 764 | AppendText | verify enclosing function | " Well, I'll note that in my log.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 822 | SetText | verify enclosing function | "The barmaid is annoyed by the pushy captain of the guard. 'Buzz off you "
                                        "young whippersnapper or I'll run you through,' he threatens. You reply...\n" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 824 | AppendText | verify enclosing function | " Pardon my insolence, sir.\n I'll teach you some manners, knave!\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 839 | SetText | verify enclosing function | "Annoying Captain" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 861 | SetText | verify enclosing function | "'My, but you're a bold one. That quick sword of yours will come in handy "
                                            "around these parts. Looks like more men are looking to join your "
                                            "crew.'\n" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 886 | SetText | verify enclosing function | "The barmaid eyes you warmly, 'Congratulations "
                                                                "@PCNAME, I hear you've been given an @NATIONALITY "
                                                                "Letter of Marque. " | g_playerName, stats.nation | @PCNAME=__MALE (Name(fixed male singular)); @NATIONALITY=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 890 | AppendText | verify enclosing function | "I expect you'll be dripping in gold the next time "
                                                                   "you visit this tavern.'\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 893 | SetText | verify enclosing function | "The barmaid eyes you warmly, 'Congratulations "
                                                                "@PCNAME, I hear you've been promoted to @RANK.'\n" | g_playerName, (unsigned char)g_player.promotions[stats.nation] | @PCNAME=__MALE (Name(fixed male singular)); @RANK=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 897 | AppendText | verify enclosing function | "'Well, shucks', you reply modestly.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 923 | SetText | verify enclosing function | "'It's rumored that there's a skilled @SPEC on board the "
                                                            "'@SHIPNAME'. " | specialist, g_sTmpShipName | @SPEC=__VAR (ListIndex); @SHIPNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 927 | AppendText | verify enclosing function | " I believe she's @ANATIONALITY @SHIPTYPE bound for "
                                                               "@CITYNAME', the barmaid whispers.\n" | s.nation, s.type, g_cityNames[s.destinationCity] | @ANATIONALITY=__VAR (ListIndex); @SHIPTYPE=__VAR (ListIndex); @CITYNAME=__PER (Name(gender,singular)) | literal | chain-only |
| src/town/Tavern.cpp | 939 | SetText | verify enclosing function | "The barmaid notices you immediately, 'I tremble with "
                                                            "apprehension @PCNAME. It's said you're now the @ORDINAL "
                                                            "most notorious pirate on the entire Spanish Main.'\n" | g_playerName, g_topPirates[0].ordinal | @PCNAME=__MALE (Name(fixed male singular)); @ORDINAL=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 943 | AppendText | verify enclosing function | "'Fear not, madam', you reply graciously.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 954 | SetText | verify enclosing function | "'It's rumored that the Spanish Treasure Fleet is headed "
                                                            "for @CITYNAME with a fortune in gold bullion!'\n Indeed! "
                                                            "I'll note that in my log.\n" | g_cityNames[g_treasureShipCity] | @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1035 | SetText | verify enclosing function | "@TOP10, (the @ORDINAL most notorious pirate in the "
                                                            "Caribbean), sails out of the pirate haven '@CITYNAME' "
                                                            "near the city of @CITYNAME. " | g_topPirateNames[pirate], tp.ordinal, g_cityNames[tp.baseCity], g_cityNames[nearCity] | @TOP10=__MALE (Name(fixed male singular)); @ORDINAL=__VAR (ListIndex); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1040 | AppendText | verify enclosing function | "He's known to carry over @NUM gold doubloons!\n" | g_ships[pirateShip].stock.normal.gold / 100 * 100 | @NUM=__NUM (Number(int)) | literal | chain-only |
| src/town/Tavern.cpp | 1067 | SetText | verify enclosing function | "'It's rumored the @NATIONALITY have put a price on "
                                                                "your head of @NUM,000 gold pieces', the barmaid "
                                                                "whispers.\n" | bountyNation, -leastFavor | @NATIONALITY=__VAR (ListIndex); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1078 | SetText | verify enclosing function | "It's pretty quiet around here, sweetie.\n" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1106 | SetText | verify enclosing function | "'It's rumored that the '@SHIPNAME' bound for @CITYNAME "
                                                            "is carrying over @NUM in gold!" | g_sTmpShipName, g_cityNames[s.destinationCity], gold / 100 * 100 | @SHIPNAME=__PER (Name(gender,singular)); @CITYNAME=__PER (Name(gender,singular)); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1110 | AppendText | verify enclosing function | " I believe she's @ANATIONALITY @SHIPTYPE', the "
                                                               "barmaid whispers.\n" | s.nation, s.type | @ANATIONALITY=__VAR (ListIndex); @SHIPTYPE=__VAR (ListIndex) | literal | chain-only |
| src/town/Tavern.cpp | 1131 | SetText | verify enclosing function | "@NATIONALITY @SHIPTYPE headed for @CITYNAME" | s.nation, s.type, g_cityNames[s.destinationCity] | @NATIONALITY=__VAR (ListIndex); @SHIPTYPE=__VAR (ListIndex); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1162 | SetText | verify enclosing function | "Times are tough in @CITYNAME. A hardy band of @NUM men offers to "
                                                "join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n" | g_cityNames[cityIndex], men, g_player.crew | @CITYNAME=__PER (Name(gender,singular)); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1168 | SetText | verify enclosing function | "Jobs are scarce in @CITYNAME. An experienced band of @NUM men offers "
                                                "to join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n" | g_cityNames[cityIndex], men, g_player.crew | @CITYNAME=__PER (Name(gender,singular)); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1174 | SetText | verify enclosing function | "The locals are mostly content, yet a eager band of @NUM men offers "
                                                "to join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n" | men, g_player.crew | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1180 | SetText | verify enclosing function | "Despite the booming economy, an adventurous band of @NUM men offers "
                                                "to join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n" | men, g_player.crew | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1240 | SetText | verify enclosing function | "A mysterious traveler offers to sell you part of a secret map "
                                                "showing the location of the pirate @TOP10's buried treasure for @NUM "
                                                "\x01.\n I'll take it.\n No, thanks.\n" | g_topPirateNames[g_mapQuests[MQ_BuriedTreasure].topPirate], mapPrice | @TOP10=__MALE (Name(fixed male singular)); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1245 | SetText | verify enclosing function | "A mysterious traveler offers to sell you an additional part of a "
                                                "secret map showing the location of @TOP10's buried treasure for @NUM "
                                                "\x01.\n I'll take it.\n No, thanks.\n" | g_topPirateNames[g_mapQuests[MQ_BuriedTreasure].topPirate], mapPrice | @TOP10=__MALE (Name(fixed male singular)); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1302 | SetText | verify enclosing function | "A mysterious traveler offers to sell you @APROP1. '@PCNAME, "
                                                    "@PROP3 and can be yours for only @NUM gold pieces.' " | item, g_playerName, item, cost | @APROP1=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)); @PROP3=__VAR (ListIndex); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1306 | SetText | verify enclosing function | "A mysterious traveler offers to sell you @APROP2. '@PCNAME, "
                                                    "@PROP3 and can be yours for only @NUM gold pieces.' " | item, g_playerName, item, cost | @APROP2=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)); @PROP3=__VAR (ListIndex); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1311 | AppendText | verify enclosing function | "Unfortunately you only have @NUM gold pieces.\n" | g_player.stock[GT_Gold] | @NUM=__NUM (Number(int)) | literal | chain-only |
| src/town/Tavern.cpp | 1314 | AppendText | verify enclosing function | "(You currently have @NUM \x01.)\n" | g_player.stock[GT_Gold] | @NUM=__NUM (Number(int)) | literal | chain-only |
| src/town/Tavern.cpp | 1315 | AppendText | verify enclosing function | " I'll take it.\n That's too much for me.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 1344 | SetText | verify enclosing function | "A mysterious traveler offers to share with you information from his "
                                            "recent visit to @CITYNAME.\n Sure, tell me more.\n Not interested.\n" | g_cityNames[newsCity] | @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1364 | SetText | verify enclosing function | "I have heard amazing news of your family which I will reveal to you for "
                                            "1000 \x01.\n Tell me more.\n I'm not interested.\n" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1412 | SetText | verify enclosing function | "'Good day, lads.'\n" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 272 | SetText | verify enclosing function | "'Father, brave @RANK @PCNAME has rescued me from the evil Colonel Mendoza!'\n" | RankWith(stats.nation), g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 282 | SetText | verify enclosing function | "'I have an amazing story to tell you, my love. " |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 283 | AppendText | verify enclosing function | "While held captive I managed to obtain this piece of a map to the legendary lost "
                                 "city of the @LOSTCITY! " | (int)g_player.nLostCitiesFound | @LOSTCITY=__VAR (ListIndex) | literal | chain-only |
| src/town/Governor.cpp | 286 | AppendText | verify enclosing function | "I will trust it to you for safekeeping.'\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 295 | SetText | verify enclosing function | "'Father, I have much to tell you. However, I believe when @RANK @PCNAME returns he will "
                              "have a very important question to ask you!'\n" | RankWith(stats.nation), g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 309 | SetText | verify enclosing function | "My dear @RANK @PCNAME, please come in...\n" | RankWith(stats.nation), g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 329 | SetText | verify enclosing function | format |  | — | dynamic/conditional | candidate; consumer review |
| src/town/Governor.cpp | 345 | AppendText | verify enclosing function | " and " |  | — | literal | chain-only |
| src/town/Governor.cpp | 352 | AppendText | verify enclosing function | "the evil Spanish" |  | — | literal | chain-only |
| src/town/Governor.cpp | 355 | AppendText | verify enclosing function | "the perfidious English" |  | — | literal | chain-only |
| src/town/Governor.cpp | 358 | AppendText | verify enclosing function | "the slimy French" |  | — | literal | chain-only |
| src/town/Governor.cpp | 361 | AppendText | verify enclosing function | "the greedy Dutch" |  | — | literal | chain-only |
| src/town/Governor.cpp | 369 | SetText | verify enclosing function | "You may be interested to know that we are at peace with our neighbors." |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 371 | SetText | verify enclosing function | "As you know we are at peace with our neighbors." |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 389 | AppendText | verify enclosing function | " We have a peace treaty with " |  | — | literal | chain-only |
| src/town/Governor.cpp | 391 | AppendText | verify enclosing function | " and " |  | — | literal | chain-only |
| src/town/Governor.cpp | 397 | AppendText | verify enclosing function | "We have a peace treaty with:" |  | — | literal | chain-only |
| src/town/Governor.cpp | 401 | AppendText | verify enclosing function | "the @NATIONALITY" | other | @NATIONALITY=__VAR (ListIndex) | literal | chain-only |
| src/town/Governor.cpp | 434 | SetText | verify enclosing function | "I understand that recently " |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 436 | SetText | verify enclosing function | "I understand that recently:\n" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 447 | AppendText | verify enclosing function | " and " |  | — | literal | chain-only |
| src/town/Governor.cpp | 482 | AppendText | verify enclosing function | "Excellent! The King will be pleased." |  | — | literal | chain-only |
| src/town/Governor.cpp | 486 | AppendText | verify enclosing function | " Someday you might be promoted to @RANK." | rank + 1 | @RANK=__VAR (ListIndex) | literal | chain-only |
| src/town/Governor.cpp | 488 | AppendText | verify enclosing function | " You're well on your way to the rank of @RANK." | rank + 1 | @RANK=__VAR (ListIndex) | literal | chain-only |
| src/town/Governor.cpp | 490 | AppendText | verify enclosing function | " Soon you will be promoted to @RANK." | rank + 1 | @RANK=__VAR (ListIndex) | literal | chain-only |
| src/town/Governor.cpp | 513 | SetText | verify enclosing function | format |  | — | dynamic/conditional | candidate; consumer review |
| src/town/Governor.cpp | 521 | AppendText | verify enclosing function | " and " |  | — | literal | chain-only |
| src/town/Governor.cpp | 531 | AppendText | verify enclosing function | " Such offenses will not go unpunished!\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 568 | SetText | verify enclosing function | "I am pleased to offer a Letter of Marque which authorizes you to plunder and sink the ships "
                          "of our enemies!" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 573 | AppendText | verify enclosing function | " A discreet payment of @NUM gold pieces will allow us to forgive your previous "
                                 "offenses against the @NATIONALITY crown.\n 'That seems reasonable.'\n 'I'll pass.'\n" | cost, (int)stats.nation | @NUM=__NUM (Number(int)); @NATIONALITY=__VAR (ListIndex) | literal | chain-only |
| src/town/Governor.cpp | 584 | AppendText | verify enclosing function | " The cost of this valuable document is a mere @NUM gold pieces.\n 'That seems "
                                     "reasonable.'\n 'I'll pass.'" | cost | @NUM=__NUM (Number(int)) | literal | chain-only |
| src/town/Governor.cpp | 618 | SetText | verify enclosing function | "In recognition of your service to the @NATIONALITY crown, I am pleased to promote you "
                              "to the rank of @RANK, Congratulations! " | (int)stats.nation, (int)g_player.promotions[stats.nation] | @NATIONALITY=__VAR (ListIndex); @RANK=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Governor.cpp | 622 | AppendText | verify enclosing function | "(@RANKBONUS in @NATIONALITY ports)\n" | RankWith(stats.nation), (int)stats.nation | @RANKBONUS=__VAR (ListIndex); @NATIONALITY=__VAR (ListIndex) | literal | chain-only |
| src/town/Governor.cpp | 654 | SetText | verify enclosing function | "I am also pleased to grant you an estate of @NUM acres on the outskirts of town.\n" | standing * s_governorAcresPerFavor | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 657 | SetText | verify enclosing function | "I am happy to increase the size of your estate by @NUM acres.\n" | standing * s_governorAcresPerFavor | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 684 | SetText | verify enclosing function | "@RANK @PCNAME, your deeds have not gone unnoticed at court. Would you swear your "
                                "allegiance to the @NATIONALITY crown?\n I would be honored.\n Perhaps another time.\n" | RankWith(stats.nation), g_playerName, (int)stats.nation | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)); @NATIONALITY=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Governor.cpp | 703 | SetText | verify enclosing function | "As this map will show, the nearest enemy city is the @NATIONALITY city of @CITYNAME, "
                              "which lies a short distance to the @DIRECTION.\n" | (int)enemy.nation, g_cityNames[enemyCity], direction | @NATIONALITY=__VAR (ListIndex); @CITYNAME=__PER (Name(gender,singular)); @DIRECTION=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Governor.cpp | 707 | SetText | verify enclosing function | "As this map will show, the nearest enemy city is the @NATIONALITY city of @CITYNAME, "
                              "which lies a long distance to the @DIRECTION.\n" | (int)enemy.nation, g_cityNames[enemyCity], direction | @NATIONALITY=__VAR (ListIndex); @CITYNAME=__PER (Name(gender,singular)); @DIRECTION=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Governor.cpp | 714 | SetText | verify enclosing function | "Nearest Enemy City: @CITYNAME" | g_cityNames[enemyCity] | @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 739 | SetText | verify enclosing function | "I am about to send the Brig '@SHIPNAME' to blockade @CITYNAME. Perhaps you would "
                                  "like to tag along and pluck a few @NATIONALITY prizes!\n" | g_sTmpShipName, g_cityNames[enemyCity], (int)enemy.nation | @SHIPNAME=__PER (Name(gender,singular)); @CITYNAME=__PER (Name(gender,singular)); @NATIONALITY=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Governor.cpp | 765 | SetText | verify enclosing function | "In fact a juicy @NATIONALITY @SHIPTYPE was seen this morning headed in that "
                                  "direction!\n" | (int)trader.nation, (int)trader.type | @NATIONALITY=__VAR (ListIndex); @SHIPTYPE=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Governor.cpp | 787 | SetText | verify enclosing function | "I see by the scar on your cheek that you have been wounded in battle. Perhaps a brief "
                          "session with my fencing master will sharpen your skills." |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 789 | AppendText | verify enclosing function | "\n No, it is but a scratch.\n Well, practice makes perfect.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 799 | SetText | verify enclosing function | "Instructor" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 844 | SetText | verify enclosing function | "The governor's @BEAUTY daughter enters the room, 'My Mr. @PCNAME, you are quite a "
                                  "handsome young ruffian. Perhaps when you have achieved the rank of @RANK, you could "
                                  "escort me to the grand ball!'\n" | beauty, g_playerName, danceRank | @BEAUTY=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)); @RANK=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Governor.cpp | 853 | SetText | verify enclosing function | "The governor's @BEAUTY daughter enters the room, she admires your stylish clothing and "
                              "invites you to this evening's grand ball. Do you...\n Accept her invitation.\n Beat a "
                              "hasty retreat.\n" | beauty | @BEAUTY=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Governor.cpp | 858 | SetText | verify enclosing function | "The governor's @BEAUTY daughter enters the room, she seems quite taken with you and "
                              "invites you to this evening's grand ball. Do you...\n Accept her invitation.\n Beat a "
                              "hasty retreat.\n" | beauty | @BEAUTY=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Governor.cpp | 867 | SetText | verify enclosing function | "'Darling! How wonderful to see you again. Surely you will accompany me to this evening's "
                              "grand ball.' Do you...\n Accept her invitation.\n Beat a hasty retreat.\n" | beauty | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 882 | SetText | verify enclosing function | "Excellent! Just follow my hand gestures and you'll do just fine.\n" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 906 | SetText | verify enclosing function | "Why, @RANK @PCNAME you are so witty and charming. However, I hope your seamanship "
                                  "is better than your terpsichory!\n" | RankWith(stats.nation), g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 958 | SetText | verify enclosing function | "The governor's @BEAUTY daughter enters the room, '@RANK @PCNAME, how nice to see you "
                          "again.'\n" | beauty, RankWith(stats.nation), g_playerName | @BEAUTY=__VAR (ListIndex); @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 962 | SetText | verify enclosing function | "The governor's @BEAUTY daughter enters the room, 'Darling! How wonderful to see you "
                              "again.'\n" | beauty | @BEAUTY=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Governor.cpp | 974 | SetText | verify enclosing function | "'@RANK @PCNAME, I understand you are quite a successful young swashbuckler. " | RankWith(stats.nation), g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 976 | AppendText | verify enclosing function | "I have always dreamt of wearing a flashing ruby ring or sparkling diamond necklace. "
                             "Perhaps you shall come upon one in your travels.'" |  | — | literal | chain-only |
| src/town/Governor.cpp | 979 | AppendText | verify enclosing function | "\n I hope that I shall, madam.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 982 | AppendText | verify enclosing function | "\n I just happen to have @APROP1!\n" | IT_Jewelry | @APROP1=__VAR (ListIndex) | literal | chain-only |
| src/town/Governor.cpp | 985 | AppendText | verify enclosing function | "\n I just happen to have @APROP2!\n" | IT_Jewelry | @APROP2=__VAR (ListIndex) | literal | chain-only |
| src/town/Governor.cpp | 987 | AppendText | verify enclosing function | " Ummm, I wouldn't know where to look.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 995 | SetText | verify enclosing function | "Oh my goodness, you shouldn't.\nWell OK. I'm overwhelmed!\n" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 1015 | SetText | verify enclosing function | "'@RANK @PCNAME, I was so hoping you would return. " | RankWith(stats.nation), g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 1016 | AppendText | verify enclosing function | "However, your generous gift has come to the attention of my fiance, a very jealous senior "
                             "lieutenant. " |  | — | literal | chain-only |
| src/town/Governor.cpp | 1018 | AppendText | verify enclosing function | "In fact, he has challenged you to a duel upon your next visit!\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1024 | SetText | verify enclosing function | "As much as I detest the thought of bloodshed, I do hope that you will prove yourself to be "
                          "a fearless swordsman upon your return.\n" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 1033 | SetText | verify enclosing function | "'@RANK @PCNAME, I knew that your courage would not desert you. " | RankWith(stats.nation), g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 1035 | AppendText | verify enclosing function | "My jealous fiance awaits you by the fountain. " |  | — | literal | chain-only |
| src/town/Governor.cpp | 1036 | AppendText | verify enclosing function | "I pray no harm will come to you.'\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1037 | AppendText | verify enclosing function | " Have no fear madam, I will deal with him quickly.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1038 | AppendText | verify enclosing function | " Oh darn, I forgot my sword.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1064 | SetText | verify enclosing function | "Fiance" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 1075 | SetText | verify enclosing function | "'My my, @RANK @PCNAME, I trust you are not seriously injured. " | RankWith(stats.nation), g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 1077 | AppendText | verify enclosing function | "Perhaps you would do well to meet my younger sister. Good bye.'\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1145 | SetText | verify enclosing function | "'@RANK @PCNAME, I believe you have a very important question to ask my father...'\n Sir, "
                          "I ask for your daughter's hand in marriage.\n Sorry, got to run.\n" | RankWith(stats.nation), g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 1152 | SetText | verify enclosing function | "'Oh @RANK @PCNAME, I am the luckiest woman in the Western Hemisphere!'\n" | RankWith(stats.nation), g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 1158 | SetText | verify enclosing function | "'I now pronounce you man and wife - you may kiss the bride.'\n" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 1201 | SetText | verify enclosing function | "I trust you will tend to the @SHIPTYPE '@SHIPNAME' which is delivering an ultimatum to "
                              "@CITYNAME.\n" | (int)g_ships[shipIndex].type, g_sTmpShipName, g_cityNames[g_ships[shipIndex].destinationCity] | @SHIPTYPE=__VAR (ListIndex); @SHIPNAME=__PER (Name(gender,singular)); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 1207 | SetText | verify enclosing function | "I trust you will tend to the @SHIPTYPE '@SHIPNAME' which is delivering a peace treaty to "
                              "@CITYNAME.\n" | (int)g_ships[shipIndex].type, g_sTmpShipName, g_cityNames[g_ships[shipIndex].destinationCity] | @SHIPTYPE=__VAR (ListIndex); @SHIPNAME=__PER (Name(gender,singular)); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 1241 | SetText | verify enclosing function | "The King has ordered me to dispatch an offer of peace to the @NATIONALITY city of "
                                  "@CITYNAME." | recipient, g_cityNames[target] | @NATIONALITY=__VAR (ListIndex); @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Governor.cpp | 1244 | AppendText | verify enclosing function | " The offer will be carried by the @SHIPTYPE '@SHIPNAME'." | (int)g_ships[shipIndex].type, g_sTmpShipName | @SHIPTYPE=__VAR (ListIndex); @SHIPNAME=__PER (Name(gender,singular)) | literal | chain-only |
| src/town/Governor.cpp | 1248 | SetText | verify enclosing function | "The King has ordered me to dispatch an ultimatum to the @NATIONALITY city of "
                                  "@CITYNAME which will surely lead to war with @NATION." | recipient, g_cityNames[target], recipient | @NATIONALITY=__VAR (ListIndex); @CITYNAME=__PER (Name(gender,singular)); @NATION=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Governor.cpp | 1251 | AppendText | verify enclosing function | " The ultimatum will be carried by the @SHIPTYPE '@SHIPNAME'." | (int)g_ships[shipIndex].type, g_sTmpShipName | @SHIPTYPE=__VAR (ListIndex); @SHIPNAME=__PER (Name(gender,singular)) | literal | chain-only |
| src/town/Governor.cpp | 1255 | AppendText | verify enclosing function | " Please insure that this vessel arrives safely at it's destination.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1256 | AppendText | verify enclosing function | " I will escort it personally.\n I doubt an escort is necessary.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1284 | SetText | verify enclosing function | format | RankWith(stats.nation), g_playerName | — | dynamic/conditional | candidate; consumer review |
| src/town/Shipwright.cpp | 413 | SetText | verify enclosing function | refusal |  | — | dynamic/conditional | candidate; consumer review |
| src/town/Shipwright.cpp | 461 | SetText | verify enclosing function | "@SHIPTYPE (@NUM tons)" | type, g_shipTypes[type].maxCargo | @SHIPTYPE=__VAR (ListIndex); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 464 | SetText | verify enclosing function | "'@SHIPNAME'" | g_playerShipNames[s_shipwrightShip % FLEET_SIZE] | @SHIPNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 469 | SetText | verify enclosing function | "You will need to dispose of @NUM tons of cargo if you sell this ship.\n" | abs(space - g_shipTypes[g_ships[s_shipwrightShip].type].maxCargo) | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 476 | SetText | verify enclosing function | "Sail Damage: @NUM%" | sailDamage | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 480 | SetText | verify enclosing function | "Hull Damage: @NUM%" | hullDamage | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 487 | SetText | verify enclosing function | "The shipwright can upgrade your ships with @UPGRADE (@UPGRADED)." | m_upgrade, m_upgrade | @UPGRADE=__VAR (ListIndex); @UPGRADED=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 490 | SetText | verify enclosing function | "The shipwright offers to upgrade your ship with @UPGRADE (@UPGRADED). " | m_upgrade, m_upgrade | @UPGRADE=__VAR (ListIndex); @UPGRADED=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 493 | AppendText | verify enclosing function | "Unfortunately, you need @NUM gold." | upgradeCost | @NUM=__NUM (Number(int)) | literal | chain-only |
| src/town/Shipwright.cpp | 504 | SetText | verify enclosing function | "Gold: @NUM" | g_player.stock[GT_Gold] | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 508 | SetText | verify enclosing function | "Space in hold: @NUM tons" | space | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 517 | SetText | verify enclosing function | "@UPGRADE" | upgrade | @UPGRADE=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 548 | SetText | verify enclosing function | "Repair\n@NUM gold" | repairCost | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 572 | SetText | verify enclosing function | "Sell\n@NUM gold" | salePrice | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 594 | SetText | verify enclosing function | "Upgrade: @UPGRADE\n@NUM gold" | m_upgrade, upgradeCost | @UPGRADE=__VAR (ListIndex); @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 660 | SetText | verify enclosing function | "Ship #@NUM" | slot + 1 | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 731 | SetText | verify enclosing function | "Are you sure you want to sell this ship and dump @NUM tons of cargo and "
                                          "lose @NUM crew?\n 'Yes, I'm sure.'\n 'On second thought, no.'\n" | tons, crew | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 735 | SetText | verify enclosing function | "Are you sure you want to sell this ship and dump @NUM tons of cargo?\n "
                                          "'Yes, I'm sure.'\n 'On second thought, no.'\n" | tons | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 740 | SetText | verify enclosing function | "Are you sure you want to sell this ship and lose @NUM crew?\n 'Yes, I'm "
                                      "sure.'\n 'On second thought, no.'\n" | crew | @NUM=__NUM (Number(int)) | literal | candidate; consumer review |
| src/town/TownGossip.cpp | 145 | AppendText | verify enclosing function | format | *name, g_cityNames[cityIndex], g_cityNames[villainShip.startingCity], daysAgo | — | dynamic/conditional | chain-only |
| src/town/TownGossip.cpp | 169 | AppendText | verify enclosing function | format | *name, g_cityNames[cityIndex], daysAgo, g_cityNames[villainShip.destinationCity] | — | dynamic/conditional | chain-only |
| src/town/TownGossip.cpp | 173 | AppendText | verify enclosing function | " Hmmmm, I'll note that in my log.\n" |  | — | literal | chain-only |
| src/town/TownGossip.cpp | 246 | SetText | verify enclosing function | format | good, g_cityNames[bestCity], g_cities[bestCity].goodPrices[good] | — | dynamic/conditional | candidate; consumer review |
| src/town/TownGossip.cpp | 267 | SetText | verify enclosing function | "'The shipwright in @CITYNAME can upgrade your ship with @UPGRADE if you like. " | g_cityNames[bestCity], GossipUpgradeOfferedIn(bestCity) | @CITYNAME=__PER (Name(gender,singular)); @UPGRADE=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TownGossip.cpp | 269 | AppendText | verify enclosing function | "Your ship will @UPGRADED.'\n" | GossipUpgradeOfferedIn(bestCity) | @UPGRADED=__VAR (ListIndex) | literal | chain-only |
| src/town/TownGossip.cpp | 290 | SetText | verify enclosing function | "'I hear you've been introduced to the governor's daughter. Ain't she a real beauty!'" |  | — | literal | candidate; consumer review |
| src/town/TownGossip.cpp | 293 | SetText | verify enclosing function | "'I hear you've been introduced to the governor of @CITYNAME's daughter? Ain't she a real "
                             "beauty!'" | g_cityNames[bestCity] | @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/TownGossip.cpp | 299 | SetText | verify enclosing function | "'Have you been introduced to the governor's daughter? They say she's a real beauty.'" |  | — | literal | candidate; consumer review |
| src/town/TownGossip.cpp | 302 | SetText | verify enclosing function | "'Have you been introduced to the governor of @CITYNAME's daughter? They say she's a real "
                         "beauty.'" | g_cityNames[bestCity] | @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 126 | AppendText | verify enclosing function | oddLine | g_cityNames[city] | — | dynamic/conditional | chain-only |
| src/town/TownLeaders.cpp | 128 | AppendText | verify enclosing function | evenLine | g_cityNames[city] | — | dynamic/conditional | chain-only |
| src/town/TownLeaders.cpp | 165 | SetText | verify enclosing function | "'Since you were last here the men have set out to sea seeking plunder. They should "
                              "return in a few months.'\n" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 173 | SetText | verify enclosing function | g_textPirateHunter |  | — | dynamic/conditional | candidate; consumer review |
| src/town/TownLeaders.cpp | 175 | SetText | verify enclosing function | g_textHavenPlunder |  | — | dynamic/conditional | candidate; consumer review |
| src/town/TownLeaders.cpp | 180 | SetText | verify enclosing function | "My men have gambled away their last golden doubloons. It is time to take to the seas to "
                              "plunder and pillage! " |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 182 | AppendText | verify enclosing function | "Which city is most weakly defended?\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 187 | AppendText | verify enclosing function | " The time is not right, captain.\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 193 | SetText | verify enclosing function | "Very well, plunder awaits!\n" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 205 | SetText | verify enclosing function | "I understand you are now the @ORDINAL ranked pirate in the Caribbean. Well, I am not "
                          "impressed." | g_topPirates[0].ordinal | @ORDINAL=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 209 | SetText | verify enclosing function | "I am @TOP10, the @ORDINAL ranked pirate in the Caribbean, and you are not!" | g_topPirateNames[captain], g_topPirates[captain].ordinal | @TOP10=__MALE (Name(fixed male singular)); @ORDINAL=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 213 | SetText | verify enclosing function | "You'll soon regret stealing my buried treasure." |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 215 | AppendText | verify enclosing function | " Now go away you little pile of dog poop or I'll give you the Black Spot.\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 241 | SetText | verify enclosing function | "'I have been appointed as the new governor of @CITYNAME. " | g_cityNames[governorCity] | @CITYNAME=__PER (Name(gender,singular)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 242 | AppendText | verify enclosing function | "I have big plans for economic growth. " |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 243 | AppendText | verify enclosing function | "@PCNAME, I assume you will protect my ship from harm as I travel to assume my new "
                                 "duties.'\n" | g_playerName | @PCNAME=__MALE (Name(fixed male singular)) | literal | chain-only |
| src/town/TownLeaders.cpp | 263 | SetText | verify enclosing function | "Our farmers have developed a disease-resistant variety of sugar cane, which we gladly share "
                          "with our fellow colonists.\n" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 269 | AppendText | verify enclosing function | " I care little for agriculture.\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 278 | SetText | verify enclosing function | "We will send them at once, @PCNAME.\n" | g_playerName | @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 286 | SetText | verify enclosing function | "'So you have returned? Things here are much the same as last time you visited.'" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 298 | SetText | verify enclosing function | "'Back so soon? Not much has happened since your last visit.'" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 312 | SetText | verify enclosing function | "'Back so soon? Not much has happened since your last visit.'" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 322 | SetText | verify enclosing function | g_textAbbotNoHelp |  | — | dynamic/conditional | candidate; consumer review |
| src/town/TownLeaders.cpp | 359 | SetText | verify enclosing function | "A ship carrying refugees from Europe has arrived at our mission. " |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 360 | AppendText | verify enclosing function | "These hard-working immigrants seek a home in the New World, can you help "
                                     "them?\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 366 | AppendText | verify enclosing function | " Their problems do not concern me.\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 380 | SetText | verify enclosing function | "Godspeed, good captain @PCNAME.\n" | g_playerName | @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 394 | SetText | verify enclosing function | "'I see that the @NATIONALITY have put a price on your head, yet I sense that you are a "
                              "basically good person. " | g_cityStats[city].nation | @NATIONALITY=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 397 | AppendText | verify enclosing function | "If you wish I will send Brother Paolo to my friend, the Governor of @CITYNAME, and he "
                                 "will grant you amnesty upon my recommendation.'\n" | g_cityNames[city] | @CITYNAME=__PER (Name(gender,singular)) | literal | chain-only |
| src/town/TownLeaders.cpp | 401 | AppendText | verify enclosing function | " I will escort Brother Paolo personally.\n No, I despise the @NATIONALITY.\n" | g_cityStats[city].nation | @NATIONALITY=__VAR (ListIndex) | literal | chain-only |
| src/town/TownLeaders.cpp | 411 | SetText | verify enclosing function | "Godspeed, good captain @PCNAME.\n" | g_playerName | @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 414 | SetText | verify enclosing function | "As you wish captain @PCNAME.\n" | g_playerName | @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 452 | SetText | verify enclosing function | refusal |  | — | dynamic/conditional | candidate; consumer review |
| src/town/TownLeaders.cpp | 463 | SetText | verify enclosing function | "Our warriors grow tired of the presence of the European colonists. Our war canoe is "
                          "prepared." |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 465 | AppendText | verify enclosing function | "Which city is weak and ripe for destruction?\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 470 | AppendText | verify enclosing function | " The time is not yet right, chief.\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 478 | SetText | verify enclosing function | "We will crush the weaklings, @PCNAME.\n" | g_playerName | @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 483 | SetText | verify enclosing function | "'Your face looks very familiar. Our war canoe is presently under repair.'" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 538 | SetText | verify enclosing function | "'I almost forgot, a recent visitor told wondrous tales of the fabled Lost City of "
                                  "the @LOSTCITY. " | g_player.nLostCitiesFound | @LOSTCITY=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 541 | AppendText | verify enclosing function | "I was able to make some quick notes - I will trust these to you for "
                                     "safekeeping.'\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 575 | SetText | verify enclosing function | "My, @RANK @PCNAME you are such a charming rogue. Perhaps you could use one of "
                                  "these items...\n " | (unsigned char)g_player.promotions[nation], g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 580 | AppendText | verify enclosing function | "@PROP1.\n " | items[i] | @PROP1=__VAR (ListIndex) | literal | chain-only |
| src/town/TownLeaders.cpp | 582 | AppendText | verify enclosing function | "@PROP2.\n " | items[i] | @PROP2=__VAR (ListIndex) | literal | chain-only |
| src/town/TownLeaders.cpp | 595 | SetText | verify enclosing function | "The @PROP1, apparently @PROP3." | item, item | @PROP1=__VAR (ListIndex); @PROP3=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 597 | SetText | verify enclosing function | "The @PROP2, apparently @PROP3." | item, item | @PROP2=__VAR (ListIndex); @PROP3=__VAR (ListIndex) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 599 | AppendText | verify enclosing function | "\n I'll take it.\n What else have you got?\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 613 | SetText | verify enclosing function | "Please come back soon, I look forward to hearing more of your daring adventures.\n" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 632 | SetText | verify enclosing function | "My, @RANK @PCNAME you are such a charming rogue. " | (unsigned char)g_player.promotions[nation], g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 634 | AppendText | verify enclosing function | "I believe I mentioned this to you earlier...\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 682 | SetText | verify enclosing function | "My, @RANK @PCNAME you are such a charming rogue. " | (unsigned char)g_player.promotions[nation], g_playerName | @RANK=__VAR (ListIndex); @PCNAME=__MALE (Name(fixed male singular)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 684 | AppendText | verify enclosing function | "I have information that may interest you...\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 692 | SetText | verify enclosing function | "A 1000 gold reward is offered for a certain Mr. @CHAR. Chatterley who is wanted "
                                      "by the crown for indecency. " | letter | @CHAR=__CHAR (Character(char)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 698 | SetText | verify enclosing function | "A 2000 gold reward is offered for a certain Mr. @CHAR. Farthingsworth who is "
                                      "wanted by the crown for embezzlement. " | letter | @CHAR=__CHAR (Character(char)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 704 | SetText | verify enclosing function | "A 3000 gold reward is offered for a certain Mr. @CHAR. Connery who is wanted by "
                                      "the crown for espionage. " | letter | @CHAR=__CHAR (Character(char)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 710 | SetText | verify enclosing function | "A 4000 gold reward is offered for a certain Mr. @CHAR. Shawshank who is wanted "
                                      "by the crown for blackmail. " | letter | @CHAR=__CHAR (Character(char)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 716 | SetText | verify enclosing function | "A 5000 gold reward is offered for a certain Mr. @CHAR. Faulkes who is wanted by "
                                      "the crown for treason. " | letter | @CHAR=__CHAR (Character(char)) | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 722 | AppendText | verify enclosing function | "I have reason to believe he is hiding in the city of @CITYNAME, the tavernkeeper "
                                 "there will assist you.\n" | g_cityNames[g_missions[mission].city] | @CITYNAME=__PER (Name(gender,singular)) | literal | chain-only |
| src/town/TownLeaders.cpp | 725 | AppendText | verify enclosing function | " Excellent, I'll note that in my log.\n" |  | — | literal | chain-only |

*Function labels are best-effort lexical context. Confirm against source before implementation. No lexical call was omitted.

## 4. Token and argument semantics

### 4.1 Production type model

The production eTextTokenKind enum distinguishes:
- TTK_NUMBER / __NUM: Number(int).
- TTK_CHAR / __CHAR: Character(char).
- TTK_LIST / __VAR: index into that token's configured Value list.
- TTK_STRING / __STR: String(char*).
- TTK_GENERIC, TTK_PERSON, fixed-gender variants, TTK_SINGULAR and TTK_PLURAL: NameRecord-like text plus gender/plural metadata as dictated by the kind.

### 4.2 Token definitions referenced by Package 3

| Token | RU text.ini Type | Typed meaning |
|---|---|---|
| @ANATIONALITY | __VAR | ListIndex |
| @APROP1 | __VAR | ListIndex |
| @APROP2 | __VAR | ListIndex |
| @BEAUTY | __VAR | ListIndex |
| @CHAR | __CHAR | Character(char) |
| @CITYNAME | __PER | Name(gender,singular) |
| @DIFFICULTY | __VAR | ListIndex |
| @DIRECTION | __VAR | ListIndex |
| @EVILNAME | __MALE | Name(fixed male singular) |
| @HEALTH | __VAR | ListIndex |
| @ITEM | __VAR | ListIndex |
| @LOSTCITY | __VAR | ListIndex |
| @MONTH | __VAR | ListIndex |
| @NATION | __VAR | ListIndex |
| @NATIONALITY | __VAR | ListIndex |
| @NPCADJECTIVE | __VAR | ListIndex |
| @NPCNAME | __MALE | Name(fixed male singular) |
| @NUM | __NUM | Number(int) |
| @ORDINAL | __VAR | ListIndex |
| @PCNAME | __MALE | Name(fixed male singular) |
| @PROP1 | __VAR | ListIndex |
| @PROP2 | __VAR | ListIndex |
| @PROP3 | __VAR | ListIndex |
| @RANK | __VAR | ListIndex |
| @RANKBONUS | __VAR | ListIndex |
| @RAREPROP1 | __VAR | ListIndex |
| @RAREPROP2 | __VAR | ListIndex |
| @RELATIVE | __VAR | ListIndex |
| @SHARE | __VAR | ListIndex |
| @SHIPNAME | __PER | Name(gender,singular) |
| @SHIPTYPE | __VAR | ListIndex |
| @SPEC | __VAR | ListIndex |
| @TOP10 | __MALE | Name(fixed male singular) |
| @TRADER | __VAR | ListIndex |
| @UNIQUES | __VAR | ListIndex |
| @UPGRADE | __VAR | ListIndex |
| @UPGRADED | __VAR | ListIndex |

### 4.3 Required semantic distinctions

- @NUM → Number(int), never a list index.
- @CHAR → Character(char32_t); source sites often explicitly cast to char because mission letters are ASCII.
- @RELATIVE, @QUAYLE, @NATIONALITY, @ANATIONALITY and all other __VAR tokens → ListIndex(size_t), not String.
- @TOP10, @NPCNAME, @EVILNAME and @PCNAME use configured fixed-gender semantics. In this RU resource they are __MALE: use fixed male singular Name metadata; do not infer gender from runtime character.
- @CITYNAME and @SHIPNAME are __PER: Name with gender-sensitive singular metadata.
- @RANK, @SHIPTYPE, @UPGRADE, @UPGRADED, @ITEM, property tokens, @DIFFICULTY, @ORDINAL, @BEAUTY, @SPEC and @TRADER must follow their actual text.ini Type and Value order. Where Type is __VAR, pass ListIndex even if the displayed result looks like a string.
- UPGRADE/UPGRADED and property families have Link relationships. Keep paired indices aligned; never independently choose their strings.
- Repeated tokens remain positional. Verify order against expansion and translated placeholders, not only argument count.

### 4.4 Site-specific semantic hotspots

- @RANK receives RankWith(...), promotion-array bytes and rank variables. Confirm rank-to-list offset and valid range at each producer.
- @SHIPTYPE receives ship-type enum/index values; preserve exact enum-to-list mapping.
- @UPGRADE/@UPGRADED paired indices must remain aligned in Shipwright and TownGossip.
- @CHAR letter arguments are mission-derived characters, not numeric display values or list indices.
- @TRADER receives m_mode, an enum/index. Validate mode values against the TRADER list order.
- @HEALTH, @MONTH, @SHARE, @LOSTCITY, @RELATIVE and less obvious tokens require explicit bounds and source-type checks.

## 5. Dynamic format sources and producer tracing

Dynamic expressions are not assumed to be literals. Local producers visible in the seven files are identified here; globals and caller-supplied values remain cross-file dependencies.

| Site | Dynamic source | Producer / branch semantics | Required treatment |
|---|---|---|---|
| TownMenu.cpp:285 | refusal | Modern relation logic selects g_textIndianNoHelp, g_textIndianCruel, g_textPirateHunter, g_textCaptainGrudge, g_textMerchantEnemy or g_textMerchantVillain; otherwise a Spanish-heretic literal is used. | Trace global declarations, initialization and encoding; not a simple literal. |
| TownMenu.cpp:405 | shareText | Five literal narrative variants selected by shareStep; each contains @NUM and control byte 0x01. | Five-branch format family; preserve Number argument and control marker. |
| TownMenu.cpp:857 | description | Five wealth-level branches; all use @NATIONALITY, @CITYTYPE, @CITYNAME and @NUM. | Branch matrix; nation/city type are list indices, city is Name, population is Number. |
| TownMenu.cpp:903 | options | Town type selects pirate haven, Indian village, Jesuit mission or colony options; some branches jump to colonyOptions. | Preserve branch selection, disabled-option flags and choice-index mapping. |
| TownMenu.cpp:931 | leave | Landing-party town type chooses Leave Pirate Haven/Village/Mission/Town; otherwise Sail away. | Preserve town-card choice order. |
| TradeScreen.cpp:761, 777 | format | Goods loop selects @NUM gold, @NUM guns or @NUM tons; amount is calculated separately from stock. | Dynamic finite set; keep amount and format branch coupled. |
| TradeScreen.cpp:836 | conditional format | Merchant selects Total stock; other mode selects Total cargo. | Preserve mode condition and numeric argument. |
| Tavern.cpp:315 | format | Branch-selected tavern introduction using current city NameRecord. | Enumerate all assignments at the preceding branch; do not assume one literal. |
| Tavern.cpp:382 | remark | Dynamic bartender remark appended after bartender lead-in. | Trace all producers and determine raw format vs already-formatted text. |
| Governor.cpp | local format families | Multiple formats selected by diplomatic state, list lengths, reward/standing and narrative branches. | Each producer family needs its own token-signature and argument matrix. |
| TownGossip.cpp:145, 169 | format + name | Villain class selects EVILNAME, NPCNAME or TOP10 and matching NameRecord pointer. The two quest-state formats differ in argument order. | Preserve three-way pairing, Name metadata and exact positional order. |
| TownGossip.cpp:246 | format | Selected in goods/daughter/upgrade gossip logic; arguments include good, best-city NameRecord and price. | Trace each assignment and validate each token signature. |
| TownLeaders.cpp:126, 128 | oddLine/evenLine | Parameters to ListNearbyColonies; selected by nation parity and supplied by callers. | Inspect every caller; confirm each supplied format accepts one city Name. |
| TownLeaders.cpp:452 | refusal | Selected from Indian-relations/artifact/favor refusal text globals. | Trace global declaration, resource source, encoding and initialization. |
| Multiple files | shared refusal globals | Same relation/refusal strings appear in TownMenu, Shipwright and TownLeaders. | Cross-file encoding and token audit mandatory. |

## 6. Append-chain inventory

### 6.1 Rule

Legacy SetText resets formatter output; AppendText extends it. A UTF-8 migration must produce each complete logical chain in one encoding domain. Never append legacy CP1251 output to an already UTF-8 buffer. A failed later fragment must not leave a half-published UTF-8 prefix followed by legacy suffix bytes.

### 6.2 Lexical SetText-to-AppendText groupings

These groups are formed by source order within each file. Branches may make several SetText calls mutually exclusive, skip appends, or continue caller-owned output.

- src/town/TownMenu.cpp:285 Set(refusal) → Append lines: none.
- src/town/TownMenu.cpp:290 Set("We do not trade with @NATIONALITY heretics.\n") → Append lines: none.
- src/town/TownMenu.cpp:295 Set("We do not trade with @NATIONALITY heretics.\n") → Append lines: none.
- src/town/TownMenu.cpp:380 Set("With great anticipation, the loot is divided among the crew. ") → Append lines: 405, 418, 419, 421.
- src/town/TownMenu.cpp:440 Set("Your health is @HEALTH and as the months pass you quickly become bored with life on "
                              "land. ") → Append lines: none.
- src/town/TownMenu.cpp:444 Set("Though your health is @HEALTH, still as the months pass you quickly become bored with "
                              "life on land. ") → Append lines: 448, 451, 452, 453, 455, 456, 457, 459, 460.
- src/town/TownMenu.cpp:464 Set("Time and the ravages of the sea have taken their toll on your health. ") → Append lines: 465.
- src/town/TownMenu.cpp:484 Set("Are you sure you want to retire and end your career?\n No, adventure awaits.\n Yes, it is "
                          "time.\n") → Append lines: none.
- src/town/TownMenu.cpp:506 Set("@MONTH @NUM\n") → Append lines: none.
- src/town/TownMenu.cpp:857 Set(description) → Append lines: 860, 866, 868, 873, 878, 885, 888, 891, 903, 911, 931.
- src/town/TownMenu.cpp:1055 Set("'Captain, there's a group of @NUM men back at the tavern eager to join our "
                                          "crew.'\n") → Append lines: 1059.
- src/town/TownMenu.cpp:1071 Set("'@RANK @PCNAME, the governor requests the pleasure of your company!'\n") → Append lines: 1074.
- src/town/TownMenu.cpp:1089 Set("'Captain, the merchant will offer a good price for those goods we're "
                                          "hauling.'\n") → Append lines: 1092.
- src/town/TownMenu.cpp:1107 Set("The crew is mutinous after @NUM months of sailing. Roll call reveals that 1 "
                                          "crewman has deserted.\n") → Append lines: none.
- src/town/TownMenu.cpp:1111 Set("The crew is mutinous after @NUM months of sailing. Roll call reveals that "
                                          "@NUM crewmen have deserted.\n") → Append lines: none.
- src/town/TradeScreen.cpp:461 Set("Buy @ITEM for @NUM gold") → Append lines: none.
- src/town/TradeScreen.cpp:463 Set("Take @ITEM") → Append lines: none.
- src/town/TradeScreen.cpp:469 Set("Sell @ITEM for @NUM gold") → Append lines: none.
- src/town/TradeScreen.cpp:471 Set("Drop @ITEM") → Append lines: none.
- src/town/TradeScreen.cpp:479 Set("Sell all cargo for @NUM gold") → Append lines: none.
- src/town/TradeScreen.cpp:690 Set("Take All!") → Append lines: none.
- src/town/TradeScreen.cpp:702 Set("Sell All!") → Append lines: none.
- src/town/TradeScreen.cpp:714 Set("@PCNAME") → Append lines: none.
- src/town/TradeScreen.cpp:719 Set("@TRADER") → Append lines: none.
- src/town/TradeScreen.cpp:761 Set(format) → Append lines: none.
- src/town/TradeScreen.cpp:777 Set(format) → Append lines: none.
- src/town/TradeScreen.cpp:804 Set("(@NUM months)") → Append lines: none.
- src/town/TradeScreen.cpp:811 Set("@NUM gold") → Append lines: none.
- src/town/TradeScreen.cpp:817 Set("@ITEM") → Append lines: none.
- src/town/TradeScreen.cpp:828 Set("Space in hold: @NUM tons") → Append lines: none.
- src/town/TradeScreen.cpp:836 Set(m_mode == TM_Merchant ? "Total stock: @NUM tons" : "Total cargo: @NUM tons") → Append lines: none.
- src/town/TradeScreen.cpp:876 Set("@NUM gold pieces plundered!") → Append lines: none.
- src/town/TradeScreen.cpp:891 Set("What shall we do with the enemy ship, Captain? ") → Append lines: 892, 896, 899.
- src/town/TradeScreen.cpp:908 Set("Keep her") → Append lines: none.
- src/town/TradeScreen.cpp:915 Set("Sink her") → Append lines: none.
- src/town/TradeScreen.cpp:923 Set("Warning - Fleet speed reduced") → Append lines: none.
- src/town/TradeScreen.cpp:936 Set("Hull Damage: @NUM%") → Append lines: none.
- src/town/TradeScreen.cpp:939 Set("Sail Damage: @NUM%") → Append lines: none.
- src/town/TradeScreen.cpp:953 Set("No Upgrades") → Append lines: none.
- src/town/TradeScreen.cpp:972 Set("Your fleet is full.") → Append lines: none.
- src/town/Tavern.cpp:251 Set(g_textPirateHunter) → Append lines: none.
- src/town/Tavern.cpp:292 Set("A motley collection of @CITYNAME's finest have gathered at the tavern this "
                                    "evening.") → Append lines: none.
- src/town/Tavern.cpp:315 Set(format) → Append lines: 325, 327.
- src/town/Tavern.cpp:344 Set("'Shhh, can't talk now. The captain of the guard'll lock me up for loose "
                                            "talk.'\n") → Append lines: none.
- src/town/Tavern.cpp:352 Set("The bartender motions you over, ") → Append lines: 382.
- src/town/Tavern.cpp:402 Set("The bartender motions you over, 'The @EVILNAME is hiding "
                                                            "in the back. If you wish, I will take you to him.'\n") → Append lines: none.
- src/town/Tavern.cpp:407 Set("The bartender motions you over, 'The @NPCADJECTIVE "
                                                            "@CHAR. @NPCNAME is hiding in the back. If you wish, I "
                                                            "will take you to him.'\n") → Append lines: none.
- src/town/Tavern.cpp:415 Set("The bartender motions you over, 'The @TOP10 is hiding in "
                                                            "the back. If you wish, I will take you to him.'\n") → Append lines: 420.
- src/town/Tavern.cpp:430 Set("'You have found me at last Mr. @PCNAME, but you will regret "
                                                        "crossing swords with me! En Garde!'\n") → Append lines: none.
- src/town/Tavern.cpp:435 Set("'Guards, take this pathetic creature and escort him to the "
                                                        "prison. ") → Append lines: 437.
- src/town/Tavern.cpp:443 Set("'You are a master swordsman, sir. ") → Append lines: 444, 451, 455, 460, 465, 468.
- src/town/Tavern.cpp:480 Set("'You are a master swordsman, sir. I will reveal to "
                                                                "you the truth that you seek. ") → Append lines: 482, 485.
- src/town/Tavern.cpp:492 Set("The evil Marquis leaps out of the window and "
                                                                "disappears. ") → Append lines: 494.
- src/town/Tavern.cpp:511 Set("@EVILNAME") → Append lines: none.
- src/town/Tavern.cpp:513 Set("Mr. @CHAR. @NPCNAME") → Append lines: none.
- src/town/Tavern.cpp:518 Set("@TOP10") → Append lines: none.
- src/town/Tavern.cpp:522 Set("Mendoza") → Append lines: none.
- src/town/Tavern.cpp:553 Set("The governor's daughter is held hostage in a back "
                                                                "room. ") → Append lines: 555, 560.
- src/town/Tavern.cpp:587 Set("You are arrested and locked away in the @CITYNAME prison.\n") → Append lines: none.
- src/town/Tavern.cpp:616 Set("The bartender motions you over, 'The evil "
                                                                    "@EVILNAME is on his way here, he set sail from "
                                                                    "@CITYNAME @NUM days ago.'\n") → Append lines: none.
- src/town/Tavern.cpp:623 Set("The bartender motions you over, 'The evil "
                                                                    "@NPCADJECTIVE @CHAR. @NPCNAME is on his way "
                                                                    "here, he set sail from @CITYNAME @NUM days "
                                                                    "ago.'\n") → Append lines: none.
- src/town/Tavern.cpp:633 Set("The bartender motions you over, 'The evil @TOP10 "
                                                                    "is on his way here, he set sail from @CITYNAME "
                                                                    "@NUM days ago.'\n") → Append lines: 640.
- src/town/Tavern.cpp:663 Set("The bartender motions you over, 'The evil "
                                                                    "@EVILNAME was seen in town, but set sail @NUM "
                                                                    "days ago in the direction of @CITYNAME.'\n") → Append lines: none.
- src/town/Tavern.cpp:670 Set("The bartender motions you over, 'The evil "
                                                                    "@NPCADJECTIVE @NPCNAME was seen in town, but set "
                                                                    "sail @NUM days ago in the direction of "
                                                                    "@CITYNAME.'\n") → Append lines: none.
- src/town/Tavern.cpp:679 Set("The bartender motions you over, 'The evil @TOP10 "
                                                                    "was seen in town, but set sail @NUM days ago in "
                                                                    "the direction of @CITYNAME.'\n") → Append lines: 686.
- src/town/Tavern.cpp:712 Set("The bartender scratches his head, 'The evil "
                                                                    "@EVILNAME? Last I heard he had left @CITYNAME "
                                                                    "and was headed in the direction of @CITYNAME.'\n") → Append lines: none.
- src/town/Tavern.cpp:720 Set("The bartender scratches his head, 'The evil "
                                                                    "@NPCADJECTIVE @NPCNAME? Last I heard he had left "
                                                                    "@CITYNAME and was headed in the direction of "
                                                                    "@CITYNAME.'\n") → Append lines: none.
- src/town/Tavern.cpp:730 Set("The bartender scratches his head, 'The evil "
                                                                    "@TOP10? Last I heard he had left @CITYNAME and "
                                                                    "was headed in the direction of @CITYNAME.'\n") → Append lines: none.
- src/town/Tavern.cpp:741 Set("The bartender scratches his head, 'The evil "
                                                                    "@EVILNAME? Last I heard he was holed up in "
                                                                    "@CITYNAME.'\n") → Append lines: none.
- src/town/Tavern.cpp:748 Set("The bartender scratches his head, 'The evil "
                                                                    "@NPCADJECTIVE @NPCNAME? Last I heard he was "
                                                                    "holed up in @CITYNAME.'\n") → Append lines: none.
- src/town/Tavern.cpp:756 Set("The bartender scratches his head, 'The evil "
                                                                    "@TOP10? Last I heard he was holed up in "
                                                                    "@CITYNAME.'\n") → Append lines: 764.
- src/town/Tavern.cpp:822 Set("The barmaid is annoyed by the pushy captain of the guard. 'Buzz off you "
                                        "young whippersnapper or I'll run you through,' he threatens. You reply...\n") → Append lines: 824.
- src/town/Tavern.cpp:839 Set("Annoying Captain") → Append lines: none.
- src/town/Tavern.cpp:861 Set("'My, but you're a bold one. That quick sword of yours will come in handy "
                                            "around these parts. Looks like more men are looking to join your "
                                            "crew.'\n") → Append lines: none.
- src/town/Tavern.cpp:886 Set("The barmaid eyes you warmly, 'Congratulations "
                                                                "@PCNAME, I hear you've been given an @NATIONALITY "
                                                                "Letter of Marque. ") → Append lines: 890.
- src/town/Tavern.cpp:893 Set("The barmaid eyes you warmly, 'Congratulations "
                                                                "@PCNAME, I hear you've been promoted to @RANK.'\n") → Append lines: 897.
- src/town/Tavern.cpp:923 Set("'It's rumored that there's a skilled @SPEC on board the "
                                                            "'@SHIPNAME'. ") → Append lines: 927.
- src/town/Tavern.cpp:939 Set("The barmaid notices you immediately, 'I tremble with "
                                                            "apprehension @PCNAME. It's said you're now the @ORDINAL "
                                                            "most notorious pirate on the entire Spanish Main.'\n") → Append lines: 943.
- src/town/Tavern.cpp:954 Set("'It's rumored that the Spanish Treasure Fleet is headed "
                                                            "for @CITYNAME with a fortune in gold bullion!'\n Indeed! "
                                                            "I'll note that in my log.\n") → Append lines: none.
- src/town/Tavern.cpp:1035 Set("@TOP10, (the @ORDINAL most notorious pirate in the "
                                                            "Caribbean), sails out of the pirate haven '@CITYNAME' "
                                                            "near the city of @CITYNAME. ") → Append lines: 1040.
- src/town/Tavern.cpp:1067 Set("'It's rumored the @NATIONALITY have put a price on "
                                                                "your head of @NUM,000 gold pieces', the barmaid "
                                                                "whispers.\n") → Append lines: none.
- src/town/Tavern.cpp:1078 Set("It's pretty quiet around here, sweetie.\n") → Append lines: none.
- src/town/Tavern.cpp:1106 Set("'It's rumored that the '@SHIPNAME' bound for @CITYNAME "
                                                            "is carrying over @NUM in gold!") → Append lines: 1110.
- src/town/Tavern.cpp:1131 Set("@NATIONALITY @SHIPTYPE headed for @CITYNAME") → Append lines: none.
- src/town/Tavern.cpp:1162 Set("Times are tough in @CITYNAME. A hardy band of @NUM men offers to "
                                                "join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n") → Append lines: none.
- src/town/Tavern.cpp:1168 Set("Jobs are scarce in @CITYNAME. An experienced band of @NUM men offers "
                                                "to join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n") → Append lines: none.
- src/town/Tavern.cpp:1174 Set("The locals are mostly content, yet a eager band of @NUM men offers "
                                                "to join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n") → Append lines: none.
- src/town/Tavern.cpp:1180 Set("Despite the booming economy, an adventurous band of @NUM men offers "
                                                "to join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n") → Append lines: none.
- src/town/Tavern.cpp:1240 Set("A mysterious traveler offers to sell you part of a secret map "
                                                "showing the location of the pirate @TOP10's buried treasure for @NUM "
                                                "\x01.\n I'll take it.\n No, thanks.\n") → Append lines: none.
- src/town/Tavern.cpp:1245 Set("A mysterious traveler offers to sell you an additional part of a "
                                                "secret map showing the location of @TOP10's buried treasure for @NUM "
                                                "\x01.\n I'll take it.\n No, thanks.\n") → Append lines: none.
- src/town/Tavern.cpp:1302 Set("A mysterious traveler offers to sell you @APROP1. '@PCNAME, "
                                                    "@PROP3 and can be yours for only @NUM gold pieces.' ") → Append lines: none.
- src/town/Tavern.cpp:1306 Set("A mysterious traveler offers to sell you @APROP2. '@PCNAME, "
                                                    "@PROP3 and can be yours for only @NUM gold pieces.' ") → Append lines: 1311, 1314, 1315.
- src/town/Tavern.cpp:1344 Set("A mysterious traveler offers to share with you information from his "
                                            "recent visit to @CITYNAME.\n Sure, tell me more.\n Not interested.\n") → Append lines: none.
- src/town/Tavern.cpp:1364 Set("I have heard amazing news of your family which I will reveal to you for "
                                            "1000 \x01.\n Tell me more.\n I'm not interested.\n") → Append lines: none.
- src/town/Tavern.cpp:1412 Set("'Good day, lads.'\n") → Append lines: none.
- src/town/Governor.cpp:272 Set("'Father, brave @RANK @PCNAME has rescued me from the evil Colonel Mendoza!'\n") → Append lines: none.
- src/town/Governor.cpp:282 Set("'I have an amazing story to tell you, my love. ") → Append lines: 283, 286.
- src/town/Governor.cpp:295 Set("'Father, I have much to tell you. However, I believe when @RANK @PCNAME returns he will "
                              "have a very important question to ask you!'\n") → Append lines: none.
- src/town/Governor.cpp:309 Set("My dear @RANK @PCNAME, please come in...\n") → Append lines: none.
- src/town/Governor.cpp:329 Set(format) → Append lines: 345, 352, 355, 358, 361.
- src/town/Governor.cpp:369 Set("You may be interested to know that we are at peace with our neighbors.") → Append lines: none.
- src/town/Governor.cpp:371 Set("As you know we are at peace with our neighbors.") → Append lines: 389, 391, 397, 401.
- src/town/Governor.cpp:434 Set("I understand that recently ") → Append lines: none.
- src/town/Governor.cpp:436 Set("I understand that recently:\n") → Append lines: 447, 482, 486, 488, 490.
- src/town/Governor.cpp:513 Set(format) → Append lines: 521, 531.
- src/town/Governor.cpp:568 Set("I am pleased to offer a Letter of Marque which authorizes you to plunder and sink the ships "
                          "of our enemies!") → Append lines: 573, 584.
- src/town/Governor.cpp:618 Set("In recognition of your service to the @NATIONALITY crown, I am pleased to promote you "
                              "to the rank of @RANK, Congratulations! ") → Append lines: 622.
- src/town/Governor.cpp:654 Set("I am also pleased to grant you an estate of @NUM acres on the outskirts of town.\n") → Append lines: none.
- src/town/Governor.cpp:657 Set("I am happy to increase the size of your estate by @NUM acres.\n") → Append lines: none.
- src/town/Governor.cpp:684 Set("@RANK @PCNAME, your deeds have not gone unnoticed at court. Would you swear your "
                                "allegiance to the @NATIONALITY crown?\n I would be honored.\n Perhaps another time.\n") → Append lines: none.
- src/town/Governor.cpp:703 Set("As this map will show, the nearest enemy city is the @NATIONALITY city of @CITYNAME, "
                              "which lies a short distance to the @DIRECTION.\n") → Append lines: none.
- src/town/Governor.cpp:707 Set("As this map will show, the nearest enemy city is the @NATIONALITY city of @CITYNAME, "
                              "which lies a long distance to the @DIRECTION.\n") → Append lines: none.
- src/town/Governor.cpp:714 Set("Nearest Enemy City: @CITYNAME") → Append lines: none.
- src/town/Governor.cpp:739 Set("I am about to send the Brig '@SHIPNAME' to blockade @CITYNAME. Perhaps you would "
                                  "like to tag along and pluck a few @NATIONALITY prizes!\n") → Append lines: none.
- src/town/Governor.cpp:765 Set("In fact a juicy @NATIONALITY @SHIPTYPE was seen this morning headed in that "
                                  "direction!\n") → Append lines: none.
- src/town/Governor.cpp:787 Set("I see by the scar on your cheek that you have been wounded in battle. Perhaps a brief "
                          "session with my fencing master will sharpen your skills.") → Append lines: 789.
- src/town/Governor.cpp:799 Set("Instructor") → Append lines: none.
- src/town/Governor.cpp:844 Set("The governor's @BEAUTY daughter enters the room, 'My Mr. @PCNAME, you are quite a "
                                  "handsome young ruffian. Perhaps when you have achieved the rank of @RANK, you could "
                                  "escort me to the grand ball!'\n") → Append lines: none.
- src/town/Governor.cpp:853 Set("The governor's @BEAUTY daughter enters the room, she admires your stylish clothing and "
                              "invites you to this evening's grand ball. Do you...\n Accept her invitation.\n Beat a "
                              "hasty retreat.\n") → Append lines: none.
- src/town/Governor.cpp:858 Set("The governor's @BEAUTY daughter enters the room, she seems quite taken with you and "
                              "invites you to this evening's grand ball. Do you...\n Accept her invitation.\n Beat a "
                              "hasty retreat.\n") → Append lines: none.
- src/town/Governor.cpp:867 Set("'Darling! How wonderful to see you again. Surely you will accompany me to this evening's "
                              "grand ball.' Do you...\n Accept her invitation.\n Beat a hasty retreat.\n") → Append lines: none.
- src/town/Governor.cpp:882 Set("Excellent! Just follow my hand gestures and you'll do just fine.\n") → Append lines: none.
- src/town/Governor.cpp:906 Set("Why, @RANK @PCNAME you are so witty and charming. However, I hope your seamanship "
                                  "is better than your terpsichory!\n") → Append lines: none.
- src/town/Governor.cpp:958 Set("The governor's @BEAUTY daughter enters the room, '@RANK @PCNAME, how nice to see you "
                          "again.'\n") → Append lines: none.
- src/town/Governor.cpp:962 Set("The governor's @BEAUTY daughter enters the room, 'Darling! How wonderful to see you "
                              "again.'\n") → Append lines: none.
- src/town/Governor.cpp:974 Set("'@RANK @PCNAME, I understand you are quite a successful young swashbuckler. ") → Append lines: 976, 979, 982, 985, 987.
- src/town/Governor.cpp:995 Set("Oh my goodness, you shouldn't.\nWell OK. I'm overwhelmed!\n") → Append lines: none.
- src/town/Governor.cpp:1015 Set("'@RANK @PCNAME, I was so hoping you would return. ") → Append lines: 1016, 1018.
- src/town/Governor.cpp:1024 Set("As much as I detest the thought of bloodshed, I do hope that you will prove yourself to be "
                          "a fearless swordsman upon your return.\n") → Append lines: none.
- src/town/Governor.cpp:1033 Set("'@RANK @PCNAME, I knew that your courage would not desert you. ") → Append lines: 1035, 1036, 1037, 1038.
- src/town/Governor.cpp:1064 Set("Fiance") → Append lines: none.
- src/town/Governor.cpp:1075 Set("'My my, @RANK @PCNAME, I trust you are not seriously injured. ") → Append lines: 1077.
- src/town/Governor.cpp:1145 Set("'@RANK @PCNAME, I believe you have a very important question to ask my father...'\n Sir, "
                          "I ask for your daughter's hand in marriage.\n Sorry, got to run.\n") → Append lines: none.
- src/town/Governor.cpp:1152 Set("'Oh @RANK @PCNAME, I am the luckiest woman in the Western Hemisphere!'\n") → Append lines: none.
- src/town/Governor.cpp:1158 Set("'I now pronounce you man and wife - you may kiss the bride.'\n") → Append lines: none.
- src/town/Governor.cpp:1201 Set("I trust you will tend to the @SHIPTYPE '@SHIPNAME' which is delivering an ultimatum to "
                              "@CITYNAME.\n") → Append lines: none.
- src/town/Governor.cpp:1207 Set("I trust you will tend to the @SHIPTYPE '@SHIPNAME' which is delivering a peace treaty to "
                              "@CITYNAME.\n") → Append lines: none.
- src/town/Governor.cpp:1241 Set("The King has ordered me to dispatch an offer of peace to the @NATIONALITY city of "
                                  "@CITYNAME.") → Append lines: 1244.
- src/town/Governor.cpp:1248 Set("The King has ordered me to dispatch an ultimatum to the @NATIONALITY city of "
                                  "@CITYNAME which will surely lead to war with @NATION.") → Append lines: 1251, 1255, 1256.
- src/town/Governor.cpp:1284 Set(format) → Append lines: none.
- src/town/Shipwright.cpp:413 Set(refusal) → Append lines: none.
- src/town/Shipwright.cpp:461 Set("@SHIPTYPE (@NUM tons)") → Append lines: none.
- src/town/Shipwright.cpp:464 Set("'@SHIPNAME'") → Append lines: none.
- src/town/Shipwright.cpp:469 Set("You will need to dispose of @NUM tons of cargo if you sell this ship.\n") → Append lines: none.
- src/town/Shipwright.cpp:476 Set("Sail Damage: @NUM%") → Append lines: none.
- src/town/Shipwright.cpp:480 Set("Hull Damage: @NUM%") → Append lines: none.
- src/town/Shipwright.cpp:487 Set("The shipwright can upgrade your ships with @UPGRADE (@UPGRADED).") → Append lines: none.
- src/town/Shipwright.cpp:490 Set("The shipwright offers to upgrade your ship with @UPGRADE (@UPGRADED). ") → Append lines: 493.
- src/town/Shipwright.cpp:504 Set("Gold: @NUM") → Append lines: none.
- src/town/Shipwright.cpp:508 Set("Space in hold: @NUM tons") → Append lines: none.
- src/town/Shipwright.cpp:517 Set("@UPGRADE") → Append lines: none.
- src/town/Shipwright.cpp:548 Set("Repair\n@NUM gold") → Append lines: none.
- src/town/Shipwright.cpp:572 Set("Sell\n@NUM gold") → Append lines: none.
- src/town/Shipwright.cpp:594 Set("Upgrade: @UPGRADE\n@NUM gold") → Append lines: none.
- src/town/Shipwright.cpp:660 Set("Ship #@NUM") → Append lines: none.
- src/town/Shipwright.cpp:731 Set("Are you sure you want to sell this ship and dump @NUM tons of cargo and "
                                          "lose @NUM crew?\n 'Yes, I'm sure.'\n 'On second thought, no.'\n") → Append lines: none.
- src/town/Shipwright.cpp:735 Set("Are you sure you want to sell this ship and dump @NUM tons of cargo?\n "
                                          "'Yes, I'm sure.'\n 'On second thought, no.'\n") → Append lines: none.
- src/town/Shipwright.cpp:740 Set("Are you sure you want to sell this ship and lose @NUM crew?\n 'Yes, I'm "
                                      "sure.'\n 'On second thought, no.'\n") → Append lines: none.
- src/town/TownGossip.cpp:145 Append without lexical preceding SetText: trace caller-owned state.
- src/town/TownGossip.cpp:169 Append without lexical preceding SetText: trace caller-owned state.
- src/town/TownGossip.cpp:173 Append without lexical preceding SetText: trace caller-owned state.
- src/town/TownGossip.cpp:246 Set(format) → Append lines: none.
- src/town/TownGossip.cpp:267 Set("'The shipwright in @CITYNAME can upgrade your ship with @UPGRADE if you like. ") → Append lines: 269.
- src/town/TownGossip.cpp:290 Set("'I hear you've been introduced to the governor's daughter. Ain't she a real beauty!'") → Append lines: none.
- src/town/TownGossip.cpp:293 Set("'I hear you've been introduced to the governor of @CITYNAME's daughter? Ain't she a real "
                             "beauty!'") → Append lines: none.
- src/town/TownGossip.cpp:299 Set("'Have you been introduced to the governor's daughter? They say she's a real beauty.'") → Append lines: none.
- src/town/TownGossip.cpp:302 Set("'Have you been introduced to the governor of @CITYNAME's daughter? They say she's a real "
                         "beauty.'") → Append lines: none.
- src/town/TownLeaders.cpp:126 Append without lexical preceding SetText: trace caller-owned state.
- src/town/TownLeaders.cpp:128 Append without lexical preceding SetText: trace caller-owned state.
- src/town/TownLeaders.cpp:165 Set("'Since you were last here the men have set out to sea seeking plunder. They should "
                              "return in a few months.'\n") → Append lines: none.
- src/town/TownLeaders.cpp:173 Set(g_textPirateHunter) → Append lines: none.
- src/town/TownLeaders.cpp:175 Set(g_textHavenPlunder) → Append lines: none.
- src/town/TownLeaders.cpp:180 Set("My men have gambled away their last golden doubloons. It is time to take to the seas to "
                              "plunder and pillage! ") → Append lines: 182, 187.
- src/town/TownLeaders.cpp:193 Set("Very well, plunder awaits!\n") → Append lines: none.
- src/town/TownLeaders.cpp:205 Set("I understand you are now the @ORDINAL ranked pirate in the Caribbean. Well, I am not "
                          "impressed.") → Append lines: none.
- src/town/TownLeaders.cpp:209 Set("I am @TOP10, the @ORDINAL ranked pirate in the Caribbean, and you are not!") → Append lines: none.
- src/town/TownLeaders.cpp:213 Set("You'll soon regret stealing my buried treasure.") → Append lines: 215.
- src/town/TownLeaders.cpp:241 Set("'I have been appointed as the new governor of @CITYNAME. ") → Append lines: 242, 243.
- src/town/TownLeaders.cpp:263 Set("Our farmers have developed a disease-resistant variety of sugar cane, which we gladly share "
                          "with our fellow colonists.\n") → Append lines: 269.
- src/town/TownLeaders.cpp:278 Set("We will send them at once, @PCNAME.\n") → Append lines: none.
- src/town/TownLeaders.cpp:286 Set("'So you have returned? Things here are much the same as last time you visited.'") → Append lines: none.
- src/town/TownLeaders.cpp:298 Set("'Back so soon? Not much has happened since your last visit.'") → Append lines: none.
- src/town/TownLeaders.cpp:312 Set("'Back so soon? Not much has happened since your last visit.'") → Append lines: none.
- src/town/TownLeaders.cpp:322 Set(g_textAbbotNoHelp) → Append lines: none.
- src/town/TownLeaders.cpp:359 Set("A ship carrying refugees from Europe has arrived at our mission. ") → Append lines: 360, 366.
- src/town/TownLeaders.cpp:380 Set("Godspeed, good captain @PCNAME.\n") → Append lines: none.
- src/town/TownLeaders.cpp:394 Set("'I see that the @NATIONALITY have put a price on your head, yet I sense that you are a "
                              "basically good person. ") → Append lines: 397, 401.
- src/town/TownLeaders.cpp:411 Set("Godspeed, good captain @PCNAME.\n") → Append lines: none.
- src/town/TownLeaders.cpp:414 Set("As you wish captain @PCNAME.\n") → Append lines: none.
- src/town/TownLeaders.cpp:452 Set(refusal) → Append lines: none.
- src/town/TownLeaders.cpp:463 Set("Our warriors grow tired of the presence of the European colonists. Our war canoe is "
                          "prepared.") → Append lines: 465, 470.
- src/town/TownLeaders.cpp:478 Set("We will crush the weaklings, @PCNAME.\n") → Append lines: none.
- src/town/TownLeaders.cpp:483 Set("'Your face looks very familiar. Our war canoe is presently under repair.'") → Append lines: none.
- src/town/TownLeaders.cpp:538 Set("'I almost forgot, a recent visitor told wondrous tales of the fabled Lost City of "
                                  "the @LOSTCITY. ") → Append lines: 541.
- src/town/TownLeaders.cpp:575 Set("My, @RANK @PCNAME you are such a charming rogue. Perhaps you could use one of "
                                  "these items...\n ") → Append lines: 580, 582.
- src/town/TownLeaders.cpp:595 Set("The @PROP1, apparently @PROP3.") → Append lines: none.
- src/town/TownLeaders.cpp:597 Set("The @PROP2, apparently @PROP3.") → Append lines: 599.
- src/town/TownLeaders.cpp:613 Set("Please come back soon, I look forward to hearing more of your daring adventures.\n") → Append lines: none.
- src/town/TownLeaders.cpp:632 Set("My, @RANK @PCNAME you are such a charming rogue. ") → Append lines: 634.
- src/town/TownLeaders.cpp:682 Set("My, @RANK @PCNAME you are such a charming rogue. ") → Append lines: 684.
- src/town/TownLeaders.cpp:692 Set("A 1000 gold reward is offered for a certain Mr. @CHAR. Chatterley who is wanted "
                                      "by the crown for indecency. ") → Append lines: none.
- src/town/TownLeaders.cpp:698 Set("A 2000 gold reward is offered for a certain Mr. @CHAR. Farthingsworth who is "
                                      "wanted by the crown for embezzlement. ") → Append lines: none.
- src/town/TownLeaders.cpp:704 Set("A 3000 gold reward is offered for a certain Mr. @CHAR. Connery who is wanted by "
                                      "the crown for espionage. ") → Append lines: none.
- src/town/TownLeaders.cpp:710 Set("A 4000 gold reward is offered for a certain Mr. @CHAR. Shawshank who is wanted "
                                      "by the crown for blackmail. ") → Append lines: none.
- src/town/TownLeaders.cpp:716 Set("A 5000 gold reward is offered for a certain Mr. @CHAR. Faulkes who is wanted by "
                                      "the crown for treason. ") → Append lines: 722, 725.

### 6.3 Major branch-sensitive chains

- TownMenu / VisitTown: description → optional unique-town fragment → town-type-specific conversation choices → dynamic options → status → dynamic leave. Preserve option order, disabled-option mask and returned choice indices.
- TownMenu / DivideLoot: opening sentence → selected share sentence → flagship name → difficulty/share/amount → choice lines. Later retirement/continue branches reset the formatter for alternate prompts. Preserve morale side effects and choice enum mapping.
- TradeScreen / prize ship: initial question → ship type/cargo → one of two crew-shortage explanations. One dialog composition.
- Tavern: EVILNAME/NPCNAME/TOP10 alternatives, quest status, city/day data, rewards, optional rare-property offers, refusal/acceptance options and acknowledgements. Treat each dialogue state as a chain.
- Governor: war/treaty lists, standing/reward descriptions, daughter's dialogue and marriage sequence include long conditional chains and list-building loops.
- TownLeaders: nearby-colony helper appends caller-provided formats; determine reset ownership at every caller.
- TownGossip: villain-quest fragments are appended in a helper; determine whether the caller establishes initial buffer and whether previous output is retained.

### 6.4 Chain questions required before implementation

1. Does every path execute SetText before its first AppendText?
2. Which branches reset text and which continue it?
3. Is a prefix measured, wrapped, drawn or shown before later appends?
4. Is any dynamic fragment already formatted? Does it contain @ tokens or legacy bytes?
5. Does any chain mix g_strBuffer, local String, g_savedStrBuffer or direct concatenation?
6. Do branch alternatives preserve option-to-choice index mapping?
7. Are appends from loops bounded and ordered identically?

## 7. Compatibility hazards

The compatibility contract is docs/formatter-compatibility-audit.md. Relevant points:

### 7.1 g_strBuffer / g_savedStrBuffer lifetimes

- Legacy SetText/AppendText mutate formatter state and mirror to m_output when configured; consumers commonly read g_strBuffer.
- New UTF-8 APIs return owning Utf8Text and do not automatically update m_output or g_strBuffer.
- Trace each next WordWrap, MeasureText, MeasureTextScaled, DrawHudText, ShowMessageBox, ShowLeaderBox or helper that implicitly reads g_strBuffer.
- Check g_savedStrBuffer around nested town scenes, dialogs and redraws. Save/restore must not resurrect stale CP1251 bytes or overwrite caller output.
- Legacy char* results are formatter-owned and may be invalidated by later calls; copy before retaining. Utf8Text has different lifetime semantics.

### 7.2 OnTextFormatted and language behavior

- PiratesTextFormatter::OnTextFormatted performs Talk-Like-a-Pirate-Day word substitutions/interjections and Canadian-English ", eh?" decoration.
- New FormatUtf8Literal and FormatUtf8 do not invoke this legacy virtual hook.
- Russian does not receive these English-specific decorations, but English US/Canada behavior can change if any consumer uses the new path outside a Russian-only Modern gate.
- Verify language gates at the consumer; project RU focus does not prove every call is RU-only.

### 7.3 Hashing and lookup

- Legacy lookup hashes configured legacy-codepage source bytes with the established signed-byte recurrence. The typed UTF-8 formatter must preserve the CP1251/CP1252 lookup-key contract.
- FormatUtf8Literal has stricter literal constraints and is not interchangeable with token-aware FormatUtf8 for strings containing @ or non-ASCII source text. Confirm hashing semantics before choosing the API.
- Dynamic __VAR values contribute to lookup-key semantics; preserve token order, list index, linked variables and placeholder expansion order.
- Empty translation, missing translation, invalid token, invalid index and invalid encoding are distinct states.

### 7.4 Markup, control bytes and wrapping

- Preserve <A>, <B>, <LB> and other pad glyph tags verbatim; renderer-owned markup, not @ tokens.
- Preserve 0x01 currency markers, explicit newlines, leading spaces, quotes and apostrophes.
- Long narrative lines are wrapped after formatting. Verify UTF-8 byte length is not mistaken for code-point/glyph count downstream.
- Scan dynamic formats for stray @, malformed/trailing token prefixes, embedded NUL/control bytes and already-expanded placeholder forms.

### 7.5 Legacy-only and shared dependencies

- Save-related formatting and serialization boundaries remain legacy-only unless separately scoped and tested.
- Preserve Matching/frozen preprocessor branches and legacy .STR/STBL behavior.
- Do not change formatter core, String/WideString, resources, fonts, text.ini or save formats in Package 3.
- Global refusal/dialogue strings and helper-supplied formats are cross-file encoding dependencies; trace declaration, producer, lifetime and encoding.

## 8. Recommended implementation grouping

Package 3 implementation must wait until Package 2 integration is complete.

1. **3A — bounded independent labels:** TradeScreen labels and Shipwright labels/prompts. Keep prize-ship dialogue out of this group.
2. **3B — TownMenu town-card composition:** description/options/leave plus recruit, governor, merchant and mutiny notifications. Preserve choice order and branch semantics.
3. **3C — TownLeaders + TownGossip helpers:** nearby-colony lists, villain gossip, upgrade/property variants and caller-owned formatter state.
4. **3D — Tavern narrative state machines:** bartender, villain, quest, daughter and reward chains. Group by dialogue state, not line range.
5. **3E — Governor dialogue:** diplomatic lists, war/treaty, standing/reward, daughter and marriage sequences. Last due to branch density and side effects.

Each group must migrate complete chains, retain Matching fallback, explicitly publish UTF-8 output to the required consumer buffer, and add production-linked parity tests.

## 9. Production-linked test plan

Tests must compile and execute production formatter and consumer code. Source grep or synthetic reimplementations are insufficient.

| ID | Test | Production path / fixture | Required assertion |
|---|---|---|---|
| F3-01 | Legacy/UTF-8 parity | Same input and args through legacy SetText/AppendText and typed UTF-8 path | RU output parity; whitelist documented behavior differences |
| F3-02 | Token-kind contract | Real text.ini, every Package 3 token | Correct typed constructor; wrong kind and out-of-range index fail atomically |
| F3-03 | Name metadata | Production NameRecord and UTF-8 name bridge | CITYNAME/SHIPNAME preserve gender; TOP10/NPCNAME/EVILNAME/PCNAME use fixed male semantics |
| F3-04 | Rank/ship/upgrade mapping | Real rank, ship-type, upgrade and linked property lists | Enum offsets and linked permutations match legacy |
| F3-05 | Placeholder reorder/repeat | Real TSV translations with reordered and repeated placeholders | Correct argument association; repeated placeholders work as designed |
| F3-06 | Dynamic branch matrix | All description/options/leave/shareText/trade/gossip/governor variants | Each branch has valid token signature, argument count, order and bounds |
| F3-07 | Append-chain atomicity | Production chain adapter with TownMenu/Tavern/Governor/TownLeaders examples | Failure publishes neither partial chain nor mixed-encoding result |
| F3-08 | No mixed encoding | CP1251 fragment + UTF-8 fragment negative fixture | Mixed append is prevented/rejected |
| F3-09 | RU and EN behavior | RU TSV, English base and English Canada | RU parity; English hook behavior preserved or explicitly accepted |
| F3-10 | Buffer contract | Production g_strBuffer/g_savedStrBuffer consumers | Exact result published before measure/draw; nested save/restore preserves prior contents |
| F3-11 | Markup/control bytes | Pad tags, 0x01, line breaks, leading spaces and quotes | Byte-preserving markup/control output |
| F3-12 | Wrapping and measurement | Production WordWrap, measure and draw paths | Same line count/width for parity fixtures; visual layout separately reviewed |
| F3-13 | Dynamic globals | Actual initialized refusal/dialogue globals | Correct encoding, valid tokens, fallback and no double-formatting |
| F3-14 | Already-formatted fragments | Tavern remark and other prebuilt fragments | Distinguish raw format, expanded output and plain text; no double expansion |
| F3-15 | Choice parity | Town card, leader dialogs, trade and shipwright choices | Text option order aligns with returned choice indices and disabled masks |
| F3-16 | Intermediate consumption | Chains with WordWrap/ShowMessageBox/ShowLeaderBox between calls | Consumers observe same prefix at same point |
| F3-17 | Failure behavior | Invalid token, missing arg, bad metadata/index, malformed UTF-8 | Atomic failure; fallback at whole-chain boundary |

**Runtime/visual gate:** run the Arch/Linux game with representative town types and dialogue states; capture and review clipping, glyphs, wrapping and option layout. Source inspection and unit tests cannot prove visual correctness. CI must include native CTest, Linux build and localization validation.

## 10. Unresolved questions and confidence

| Question | Status | Confidence |
|---|---|---|
| Are all 325 operations runtime-reachable? | Not established; conditional branches/state machines need runtime coverage. | High that source scan alone cannot prove it |
| Which append sites continue caller-owned formatter state? | TownGossip/TownLeaders helper boundaries need caller tracing. | Medium |
| Are global refusal/dialogue strings UTF-8 or legacy bytes? | Definitions and initialization are outside this seven-file scope. | High that unresolved |
| Is Tavern remark raw format, preformatted output or plain text? | Producer and lifetime require tracing. | Medium |
| Are Governor dynamic formats signature-compatible across branches? | Several local format families; branch matrix needed. | Medium |
| Do any consumers require English pirate-day/Canadian decorations? | Hook known; per-consumer dependency needs runtime checks. | Medium |
| Are all g_strBuffer/g_savedStrBuffer consumers paired correctly? | Must be traced per call before migration. | High |
| Are any sites save/persistence boundaries? | None proven by lexical scan; consumers still need checking. | Medium |
| Can dynamic strings be represented as Utf8Text losslessly? | Depends on producer encoding and token contents. | Low–medium |

**Confidence summary:** High for raw counts, line inventory and token-kind definitions at the pinned baseline; medium for dynamic producer families and lexical append-chain groupings; low/medium for runtime reachability, caller-owned state, actual display parity and global encoding without runtime/cross-file tracing.

## 11. Conclusion

Package 3 contains **325 raw formatter operations**: **200 SetText** and **125 AppendText**. The principal migration risks are complete chain ownership, branch-dependent formats, correct list/name/character typing, dialogue choice semantics, and legacy output-buffer side effects.

This audit implements nothing and does not approve isolated AppendText migration. Package 3 work should begin only after Package 2 integration and after unresolved dynamic producers and caller-owned chains are resolved.