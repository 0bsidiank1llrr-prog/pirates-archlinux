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

| File | Line | Operation | Containing function | Format expression | Remaining arguments | Tokens (see §4 for actual Type) | Format source | Initial disposition |
|---|---:|---|---|---|---|---|---|---|
| src/town/TownMenu.cpp | 285 | SetText | (global scope) | refusal |  | — | dynamic/conditional | candidate; consumer review |
| src/town/TownMenu.cpp | 290 | SetText | (global scope) | "We do not trade with @NATIONALITY heretics.\n" | (int)g_player.allegiance | @NATIONALITY | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 295 | SetText | (global scope) | "We do not trade with @NATIONALITY heretics.\n" | (int)g_player.allegiance | @NATIONALITY | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 380 | SetText | (global scope) | "With great anticipation, the loot is divided among the crew. " |  | — | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 405 | AppendText | (global scope) | shareText | crewShare | — | dynamic/conditional | chain-only |
| src/town/TownMenu.cpp | 418 | AppendText | (global scope) | "You'll be able to keep your flagship @SHIPNAME. " | g_playerShipNames[0] | @SHIPNAME | literal | chain-only |
| src/town/TownMenu.cpp | 419 | AppendText | (global scope) | "As @DIFFICULTY captain, your @SHARE percent share of the loot comes to @NUM \x01.\n" | g_difficulty, g_difficulty, playerShare | @DIFFICULTY, @SHARE, @NUM | literal | chain-only |
| src/town/TownMenu.cpp | 421 | AppendText | (global scope) | " OK, sounds good.\n Never mind, we'll divide later.\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 440 | SetText | (global scope) | "Your health is @HEALTH and as the months pass you quickly become bored with life on "
                              "land. " | age | @HEALTH | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 444 | SetText | (global scope) | "Though your health is @HEALTH, still as the months pass you quickly become bored with "
                              "life on land. " | age | @HEALTH | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 448 | AppendText | (global scope) | "And so your flagship is refit and a bold crew assembled as you prepare to set sail for "
                             "further adventures!\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 451 | AppendText | (global scope) | " Continue as @DIFFICULTY captain.\n" | g_difficulty | @DIFFICULTY | literal | chain-only |
| src/town/TownMenu.cpp | 452 | AppendText | (global scope) | " Advance to @DIFFICULTY captain.\n" | g_difficulty + 1 | @DIFFICULTY | literal | chain-only |
| src/town/TownMenu.cpp | 453 | AppendText | (global scope) | " Retire from pirating.\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 455 | AppendText | (global scope) | " Continue as @DIFFICULTY captain.\n" | g_difficulty | @DIFFICULTY | literal | chain-only |
| src/town/TownMenu.cpp | 456 | AppendText | (global scope) | " Revert to @DIFFICULTY captain.\n" | g_difficulty - 1 | @DIFFICULTY | literal | chain-only |
| src/town/TownMenu.cpp | 457 | AppendText | (global scope) | " Retire from pirating.\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 459 | AppendText | (global scope) | " Continue as @DIFFICULTY captain.\n" | g_difficulty | @DIFFICULTY | literal | chain-only |
| src/town/TownMenu.cpp | 460 | AppendText | (global scope) | " Retire from pirating.\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 464 | SetText | (global scope) | "Time and the ravages of the sea have taken their toll on your health. " |  | — | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 465 | AppendText | (global scope) | "After @NUM years of action and adventure, it is finally time to retire.\n" | g_elapsedYears | @NUM | literal | chain-only |
| src/town/TownMenu.cpp | 484 | SetText | (global scope) | "Are you sure you want to retire and end your career?\n No, adventure awaits.\n Yes, it is "
                          "time.\n" |  | — | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 506 | SetText | (global scope) | "@MONTH @NUM\n" | g_elapsedGameTicks / TICKS_PER_MONTH % s_monthsPerYear, g_eraStartYear + g_elapsedYears | @MONTH, @NUM | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 857 | SetText | (global scope) | description | (int)stats.nation, GetCityRank(cityIndex), g_cityNames[cityIndex], stats.populationLevel * s_townPeoplePerPopulationLevel | — | dynamic/conditional | candidate; consumer review |
| src/town/TownMenu.cpp | 860 | AppendText | (global scope) | "@UNIQUES" | cityIndex | @UNIQUES | literal | chain-only |
| src/town/TownMenu.cpp | 866 | AppendText | (global scope) | "\nDo you...\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 868 | AppendText | (global scope) | " Talk to the Captain\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 873 | AppendText | (global scope) | " Talk to @TOP10 (at sea)\n" | g_topPirateNames[pirateHere] | @TOP10 | literal | chain-only |
| src/town/TownMenu.cpp | 878 | AppendText | (global scope) | " Talk to @TOP10\n" | g_topPirateNames[pirateHere] | @TOP10 | literal | chain-only |
| src/town/TownMenu.cpp | 885 | AppendText | (global scope) | "\nDo you...\n Talk to the Chief\n Trade with the Chief\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 888 | AppendText | (global scope) | "\nDo you...\n Talk to the Abbot\n Trade with the Abbot\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 891 | AppendText | (global scope) | "\nDo you...\n Talk to the Mayor\n Visit the Tavern\n Trade with the Merchant\n "
                                     "Consult with the Shipwright\n Divide the Plunder\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 903 | AppendText | (global scope) | options |  | — | dynamic/conditional | chain-only |
| src/town/TownMenu.cpp | 911 | AppendText | (global scope) | " Check Status\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 931 | AppendText | (global scope) | leave |  | — | dynamic/conditional | chain-only |
| src/town/TownMenu.cpp | 1055 | SetText | (global scope) | "'Captain, there's a group of @NUM men back at the tavern eager to join our "
                                          "crew.'\n" | g_curRecruitableMen | @NUM | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 1059 | AppendText | (global scope) | " Let's sign them up.\n No matter, cast off!\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 1071 | SetText | (global scope) | "'@RANK @PCNAME, the governor requests the pleasure of your company!'\n" | (int)rank, g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 1074 | AppendText | (global scope) | " Very well, tell him I'm coming.\n No matter, cast off!\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 1089 | SetText | (global scope) | "'Captain, the merchant will offer a good price for those goods we're "
                                          "hauling.'\n" |  | — | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 1092 | AppendText | (global scope) | " Let's sell them then.\n No matter, cast off!\n" |  | — | literal | chain-only |
| src/town/TownMenu.cpp | 1107 | SetText | (global scope) | "The crew is mutinous after @NUM months of sailing. Roll call reveals that 1 "
                                          "crewman has deserted.\n" | (int)g_player.monthsAtSea | @NUM | literal | candidate; consumer review |
| src/town/TownMenu.cpp | 1111 | SetText | (global scope) | "The crew is mutinous after @NUM months of sailing. Roll call reveals that "
                                          "@NUM crewmen have deserted.\n" | (int)g_player.monthsAtSea, deserters | @NUM | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 461 | SetText | (global scope) | "Buy @ITEM for @NUM gold" | good, m_prices[good] | @ITEM, @NUM | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 463 | SetText | (global scope) | "Take @ITEM" | good | @ITEM | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 469 | SetText | (global scope) | "Sell @ITEM for @NUM gold" | good, m_prices[good] | @ITEM, @NUM | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 471 | SetText | (global scope) | "Drop @ITEM" | good | @ITEM | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 479 | SetText | (global scope) | "Sell all cargo for @NUM gold" | sellAllValue | @NUM | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 690 | SetText | (global scope) | "Take All!" |  | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 702 | SetText | (global scope) | "Sell All!" | sellAllValue | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 714 | SetText | (global scope) | "@PCNAME" | g_playerName | @PCNAME | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 719 | SetText | (global scope) | "@TRADER" | m_mode | @TRADER | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 761 | SetText | (global scope) | format | amount | — | dynamic/conditional | candidate; consumer review |
| src/town/TradeScreen.cpp | 777 | SetText | (global scope) | format | amount | — | dynamic/conditional | candidate; consumer review |
| src/town/TradeScreen.cpp | 804 | SetText | (global scope) | "(@NUM months)" | months | @NUM | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 811 | SetText | (global scope) | "@NUM gold" | m_prices[good] | @NUM | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 817 | SetText | (global scope) | "@ITEM" | good | @ITEM | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 828 | SetText | (global scope) | "Space in hold: @NUM tons" | space | @NUM | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 836 | SetText | (global scope) | m_mode == TM_Merchant ? "Total stock: @NUM tons" : "Total cargo: @NUM tons" | total | @NUM | dynamic/conditional | candidate; consumer review |
| src/town/TradeScreen.cpp | 876 | SetText | (global scope) | "@NUM gold pieces plundered!" | m_shownGold | @NUM | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 891 | SetText | (global scope) | "What shall we do with the enemy ship, Captain? " |  | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 892 | AppendText | (global scope) | "(@SHIPTYPE, @NUM tons)" | g_ships[m_prizeShip].type, g_shipTypes[g_ships[m_prizeShip].type].maxCargo | @SHIPTYPE, @NUM | literal | chain-only |
| src/town/TradeScreen.cpp | 896 | AppendText | (global scope) | " We are short @NUM crew to keep our fleet sailing at full speed.\n" | CalculateCrewRequirement(m_prizeShip) + fleetCrew - g_player.crew | @NUM | literal | chain-only |
| src/town/TradeScreen.cpp | 899 | AppendText | (global scope) | " We need @NUM of our @NUM available crew to keep her sailing.\n" | CalculateCrewRequirement(m_prizeShip), available | @NUM | literal | chain-only |
| src/town/TradeScreen.cpp | 908 | SetText | (global scope) | "Keep her" |  | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 915 | SetText | (global scope) | "Sink her" |  | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 923 | SetText | (global scope) | "Warning - Fleet speed reduced" |  | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 936 | SetText | (global scope) | "Hull Damage: @NUM%" | g_ships[m_prizeShip].hullDamage | @NUM | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 939 | SetText | (global scope) | "Sail Damage: @NUM%" | g_ships[m_prizeShip].sailDamage | @NUM | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 953 | SetText | (global scope) | "No Upgrades" |  | — | literal | candidate; consumer review |
| src/town/TradeScreen.cpp | 972 | SetText | (global scope) | "Your fleet is full." |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 251 | SetText | (global scope) | g_textPirateHunter |  | — | dynamic/conditional | candidate; consumer review |
| src/town/Tavern.cpp | 292 | SetText | (global scope) | "A motley collection of @CITYNAME's finest have gathered at the tavern this "
                                    "evening." | g_cityNames[cityIndex] | @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 315 | SetText | (global scope) | format | g_cityNames[cityIndex] | — | dynamic/conditional | candidate; consumer review |
| src/town/Tavern.cpp | 325 | AppendText | (global scope) | " Your inquiries here are completed.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 327 | AppendText | (global scope) | " Who would you like to talk to?\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 344 | SetText | (global scope) | "'Shhh, can't talk now. The captain of the guard'll lock me up for loose "
                                            "talk.'\n" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 352 | SetText | (global scope) | "The bartender motions you over, " |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 382 | AppendText | (global scope) | remark |  | — | dynamic/conditional | chain-only |
| src/town/Tavern.cpp | 402 | SetText | (global scope) | "The bartender motions you over, 'The @EVILNAME is hiding "
                                                            "in the back. If you wish, I will take you to him.'\n" | g_evilNames[villain - V_Mendoza] | @EVILNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 407 | SetText | (global scope) | "The bartender motions you over, 'The @NPCADJECTIVE "
                                                            "@CHAR. @NPCNAME is hiding in the back. If you wish, I "
                                                            "will take you to him.'\n" | villain - V_Chatterly, (char)(mission % CRIMINAL_LETTER_COUNT + 'A'), g_criminalNames[villain - V_Chatterly] | @NPCADJECTIVE, @CHAR, @NPCNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 415 | SetText | (global scope) | "The bartender motions you over, 'The @TOP10 is hiding in "
                                                            "the back. If you wish, I will take you to him.'\n" | g_topPirateNames[villain] | @TOP10 | literal | candidate; consumer review |
| src/town/Tavern.cpp | 420 | AppendText | (global scope) | " Yes, he must answer to me.\n No, the time is not right.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 430 | SetText | (global scope) | "'You have found me at last Mr. @PCNAME, but you will regret "
                                                        "crossing swords with me! En Garde!'\n" | g_playerName | @PCNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 435 | SetText | (global scope) | "'Guards, take this pathetic creature and escort him to the "
                                                        "prison. " |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 437 | AppendText | (global scope) | "Perhaps he will think twice before challenging a master "
                                                           "swordsman such as myself!'\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 443 | SetText | (global scope) | "'You are a master swordsman, sir. " |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 444 | AppendText | (global scope) | "I will return to face justice in @CITYNAME. " | g_cityNames[g_missions[mission].issuingCity] | @CITYNAME | literal | chain-only |
| src/town/Tavern.cpp | 451 | AppendText | (global scope) | "You have certainly earned your reward. (@NUM "
                                                                       "\x01)" | g_missions[mission].reward | @NUM | literal | chain-only |
| src/town/Tavern.cpp | 455 | AppendText | (global scope) | " But perhaps a gift of @RAREPROP1 will "
                                                                           "encourage you to overlook the overblown "
                                                                           "charges against me.'\n" | item | @RAREPROP1 | literal | chain-only |
| src/town/Tavern.cpp | 460 | AppendText | (global scope) | " But perhaps a gift of @RAREPROP2 will "
                                                                           "encourage you to overlook the overblown "
                                                                           "charges against me.'\n" | item | @RAREPROP2 | literal | chain-only |
| src/town/Tavern.cpp | 465 | AppendText | (global scope) | " No, you must stand trial.\n Excellent, I'll "
                                                                       "take it.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 468 | AppendText | (global scope) | "You have certainly earned your reward.' (@NUM "
                                                                       "\x01)" | g_missions[mission].reward | @NUM | literal | chain-only |
| src/town/Tavern.cpp | 480 | SetText | (global scope) | "'You are a master swordsman, sir. I will reveal to "
                                                                "you the truth that you seek. " |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 482 | AppendText | (global scope) | "Your @RELATIVE is held captive in a remote "
                                                                   "location. " | g_player.nRelativesFound | @RELATIVE | literal | chain-only |
| src/town/Tavern.cpp | 485 | AppendText | (global scope) | "This map should help you in your quest to restore "
                                                                   "your family.'\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 492 | SetText | (global scope) | "The evil Marquis leaps out of the window and "
                                                                "disappears. " |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 494 | AppendText | (global scope) | "Among the papers in his room is a fragment of a "
                                                                   "map showing the location of his secret hideout, "
                                                                   "deep in indian territory." |  | — | literal | chain-only |
| src/town/Tavern.cpp | 511 | SetText | (global scope) | "@EVILNAME" | g_evilNames[villainHere - V_Mendoza] | @EVILNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 513 | SetText | (global scope) | "Mr. @CHAR. @NPCNAME" | (char)(mission % CRIMINAL_LETTER_COUNT + 'A'), g_criminalNames[villainHere - V_Chatterly] | @CHAR, @NPCNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 518 | SetText | (global scope) | "@TOP10" | g_topPirateNames[villainHere] | @TOP10 | literal | candidate; consumer review |
| src/town/Tavern.cpp | 522 | SetText | (global scope) | "Mendoza" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 553 | SetText | (global scope) | "The governor's daughter is held hostage in a back "
                                                                "room. " |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 555 | AppendText | (global scope) | "'Oh dear @RANK @PCNAME, I dreamt every night that you would come to "
                                            "rescue me! " | (unsigned char)g_player.promotions[g_cityStats[daughterCity].nation], g_playerName | @RANK, @PCNAME | literal | chain-only |
| src/town/Tavern.cpp | 560 | AppendText | (global scope) | "Let us return to my father in @CITYNAME and speak "
                                                                   "of our future together.'\n" | g_cityNames[daughterCity] | @CITYNAME | literal | chain-only |
| src/town/Tavern.cpp | 587 | SetText | (global scope) | "You are arrested and locked away in the @CITYNAME prison.\n" | g_cityNames[cityIndex] | @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 616 | SetText | (global scope) | "The bartender motions you over, 'The evil "
                                                                    "@EVILNAME is on his way here, he set sail from "
                                                                    "@CITYNAME @NUM days ago.'\n" | g_evilNames[villain - V_Mendoza], g_cityNames[s.startingCity], daysAgo | @EVILNAME, @CITYNAME, @NUM | literal | candidate; consumer review |
| src/town/Tavern.cpp | 623 | SetText | (global scope) | "The bartender motions you over, 'The evil "
                                                                    "@NPCADJECTIVE @CHAR. @NPCNAME is on his way "
                                                                    "here, he set sail from @CITYNAME @NUM days "
                                                                    "ago.'\n" | villain - V_Chatterly, (char)(mission % CRIMINAL_LETTER_COUNT + 'A'), g_criminalNames[villain - V_Chatterly], g_cityNames[s.startingCity], daysAgo | @NPCADJECTIVE, @CHAR, @NPCNAME, @CITYNAME, @NUM | literal | candidate; consumer review |
| src/town/Tavern.cpp | 633 | SetText | (global scope) | "The bartender motions you over, 'The evil @TOP10 "
                                                                    "is on his way here, he set sail from @CITYNAME "
                                                                    "@NUM days ago.'\n" | g_topPirateNames[villain], g_cityNames[s.startingCity], daysAgo | @TOP10, @CITYNAME, @NUM | literal | candidate; consumer review |
| src/town/Tavern.cpp | 640 | AppendText | (global scope) | " I see. I'll note that in my log.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 663 | SetText | (global scope) | "The bartender motions you over, 'The evil "
                                                                    "@EVILNAME was seen in town, but set sail @NUM "
                                                                    "days ago in the direction of @CITYNAME.'\n" | g_evilNames[villain - V_Mendoza], daysAgo, g_cityNames[s.destinationCity] | @EVILNAME, @NUM, @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 670 | SetText | (global scope) | "The bartender motions you over, 'The evil "
                                                                    "@NPCADJECTIVE @NPCNAME was seen in town, but set "
                                                                    "sail @NUM days ago in the direction of "
                                                                    "@CITYNAME.'\n" | villain - V_Chatterly, g_criminalNames[villain - V_Chatterly], daysAgo, g_cityNames[s.destinationCity] | @NPCADJECTIVE, @NPCNAME, @NUM, @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 679 | SetText | (global scope) | "The bartender motions you over, 'The evil @TOP10 "
                                                                    "was seen in town, but set sail @NUM days ago in "
                                                                    "the direction of @CITYNAME.'\n" | g_topPirateNames[villain], daysAgo, g_cityNames[s.destinationCity] | @TOP10, @NUM, @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 686 | AppendText | (global scope) | " Hmmmm, I'll note that in my log.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 712 | SetText | (global scope) | "The bartender scratches his head, 'The evil "
                                                                    "@EVILNAME? Last I heard he had left @CITYNAME "
                                                                    "and was headed in the direction of @CITYNAME.'\n" | g_evilNames[villain - V_Mendoza], g_cityNames[s.startingCity], g_cityNames[s.destinationCity] | @EVILNAME, @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 720 | SetText | (global scope) | "The bartender scratches his head, 'The evil "
                                                                    "@NPCADJECTIVE @NPCNAME? Last I heard he had left "
                                                                    "@CITYNAME and was headed in the direction of "
                                                                    "@CITYNAME.'\n" | villain - V_Chatterly, g_criminalNames[villain - V_Chatterly], g_cityNames[s.startingCity], g_cityNames[s.destinationCity] | @NPCADJECTIVE, @NPCNAME, @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 730 | SetText | (global scope) | "The bartender scratches his head, 'The evil "
                                                                    "@TOP10? Last I heard he had left @CITYNAME and "
                                                                    "was headed in the direction of @CITYNAME.'\n" | g_topPirateNames[villain], g_cityNames[s.startingCity], g_cityNames[s.destinationCity] | @TOP10, @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 741 | SetText | (global scope) | "The bartender scratches his head, 'The evil "
                                                                    "@EVILNAME? Last I heard he was holed up in "
                                                                    "@CITYNAME.'\n" | g_evilNames[villain - V_Mendoza], g_cityNames[s.destinationCity] | @EVILNAME, @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 748 | SetText | (global scope) | "The bartender scratches his head, 'The evil "
                                                                    "@NPCADJECTIVE @NPCNAME? Last I heard he was "
                                                                    "holed up in @CITYNAME.'\n" | villain - V_Chatterly, g_criminalNames[villain - V_Chatterly], g_cityNames[s.destinationCity] | @NPCADJECTIVE, @NPCNAME, @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 756 | SetText | (global scope) | "The bartender scratches his head, 'The evil "
                                                                    "@TOP10? Last I heard he was holed up in "
                                                                    "@CITYNAME.'\n" | g_topPirateNames[villain], g_cityNames[s.destinationCity] | @TOP10, @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 764 | AppendText | (global scope) | " Well, I'll note that in my log.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 822 | SetText | (global scope) | "The barmaid is annoyed by the pushy captain of the guard. 'Buzz off you "
                                        "young whippersnapper or I'll run you through,' he threatens. You reply...\n" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 824 | AppendText | (global scope) | " Pardon my insolence, sir.\n I'll teach you some manners, knave!\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 839 | SetText | (global scope) | "Annoying Captain" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 861 | SetText | (global scope) | "'My, but you're a bold one. That quick sword of yours will come in handy "
                                            "around these parts. Looks like more men are looking to join your "
                                            "crew.'\n" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 886 | SetText | (global scope) | "The barmaid eyes you warmly, 'Congratulations "
                                                                "@PCNAME, I hear you've been given an @NATIONALITY "
                                                                "Letter of Marque. " | g_playerName, stats.nation | @PCNAME, @NATIONALITY | literal | candidate; consumer review |
| src/town/Tavern.cpp | 890 | AppendText | (global scope) | "I expect you'll be dripping in gold the next time "
                                                                   "you visit this tavern.'\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 893 | SetText | (global scope) | "The barmaid eyes you warmly, 'Congratulations "
                                                                "@PCNAME, I hear you've been promoted to @RANK.'\n" | g_playerName, (unsigned char)g_player.promotions[stats.nation] | @PCNAME, @RANK | literal | candidate; consumer review |
| src/town/Tavern.cpp | 897 | AppendText | (global scope) | "'Well, shucks', you reply modestly.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 923 | SetText | (global scope) | "'It's rumored that there's a skilled @SPEC on board the "
                                                            "'@SHIPNAME'. " | specialist, g_sTmpShipName | @SPEC, @SHIPNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 927 | AppendText | (global scope) | " I believe she's @ANATIONALITY @SHIPTYPE bound for "
                                                               "@CITYNAME', the barmaid whispers.\n" | s.nation, s.type, g_cityNames[s.destinationCity] | @ANATIONALITY, @SHIPTYPE, @CITYNAME | literal | chain-only |
| src/town/Tavern.cpp | 939 | SetText | (global scope) | "The barmaid notices you immediately, 'I tremble with "
                                                            "apprehension @PCNAME. It's said you're now the @ORDINAL "
                                                            "most notorious pirate on the entire Spanish Main.'\n" | g_playerName, g_topPirates[0].ordinal | @PCNAME, @ORDINAL | literal | candidate; consumer review |
| src/town/Tavern.cpp | 943 | AppendText | (global scope) | "'Fear not, madam', you reply graciously.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 954 | SetText | (global scope) | "'It's rumored that the Spanish Treasure Fleet is headed "
                                                            "for @CITYNAME with a fortune in gold bullion!'\n Indeed! "
                                                            "I'll note that in my log.\n" | g_cityNames[g_treasureShipCity] | @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1035 | SetText | (global scope) | "@TOP10, (the @ORDINAL most notorious pirate in the "
                                                            "Caribbean), sails out of the pirate haven '@CITYNAME' "
                                                            "near the city of @CITYNAME. " | g_topPirateNames[pirate], tp.ordinal, g_cityNames[tp.baseCity], g_cityNames[nearCity] | @TOP10, @ORDINAL, @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1040 | AppendText | (global scope) | "He's known to carry over @NUM gold doubloons!\n" | g_ships[pirateShip].stock.normal.gold / 100 * 100 | @NUM | literal | chain-only |
| src/town/Tavern.cpp | 1067 | SetText | (global scope) | "'It's rumored the @NATIONALITY have put a price on "
                                                                "your head of @NUM,000 gold pieces', the barmaid "
                                                                "whispers.\n" | bountyNation, -leastFavor | @NATIONALITY, @NUM | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1078 | SetText | (global scope) | "It's pretty quiet around here, sweetie.\n" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1106 | SetText | (global scope) | "'It's rumored that the '@SHIPNAME' bound for @CITYNAME "
                                                            "is carrying over @NUM in gold!" | g_sTmpShipName, g_cityNames[s.destinationCity], gold / 100 * 100 | @SHIPNAME, @CITYNAME, @NUM | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1110 | AppendText | (global scope) | " I believe she's @ANATIONALITY @SHIPTYPE', the "
                                                               "barmaid whispers.\n" | s.nation, s.type | @ANATIONALITY, @SHIPTYPE | literal | chain-only |
| src/town/Tavern.cpp | 1131 | SetText | (global scope) | "@NATIONALITY @SHIPTYPE headed for @CITYNAME" | s.nation, s.type, g_cityNames[s.destinationCity] | @NATIONALITY, @SHIPTYPE, @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1162 | SetText | (global scope) | "Times are tough in @CITYNAME. A hardy band of @NUM men offers to "
                                                "join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n" | g_cityNames[cityIndex], men, g_player.crew | @CITYNAME, @NUM | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1168 | SetText | (global scope) | "Jobs are scarce in @CITYNAME. An experienced band of @NUM men offers "
                                                "to join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n" | g_cityNames[cityIndex], men, g_player.crew | @CITYNAME, @NUM | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1174 | SetText | (global scope) | "The locals are mostly content, yet a eager band of @NUM men offers "
                                                "to join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n" | men, g_player.crew | @NUM | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1180 | SetText | (global scope) | "Despite the booming economy, an adventurous band of @NUM men offers "
                                                "to join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n" | men, g_player.crew | @NUM | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1240 | SetText | (global scope) | "A mysterious traveler offers to sell you part of a secret map "
                                                "showing the location of the pirate @TOP10's buried treasure for @NUM "
                                                "\x01.\n I'll take it.\n No, thanks.\n" | g_topPirateNames[g_mapQuests[MQ_BuriedTreasure].topPirate], mapPrice | @TOP10, @NUM | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1245 | SetText | (global scope) | "A mysterious traveler offers to sell you an additional part of a "
                                                "secret map showing the location of @TOP10's buried treasure for @NUM "
                                                "\x01.\n I'll take it.\n No, thanks.\n" | g_topPirateNames[g_mapQuests[MQ_BuriedTreasure].topPirate], mapPrice | @TOP10, @NUM | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1302 | SetText | (global scope) | "A mysterious traveler offers to sell you @APROP1. '@PCNAME, "
                                                    "@PROP3 and can be yours for only @NUM gold pieces.' " | item, g_playerName, item, cost | @APROP1, @PCNAME, @PROP3, @NUM | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1306 | SetText | (global scope) | "A mysterious traveler offers to sell you @APROP2. '@PCNAME, "
                                                    "@PROP3 and can be yours for only @NUM gold pieces.' " | item, g_playerName, item, cost | @APROP2, @PCNAME, @PROP3, @NUM | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1311 | AppendText | (global scope) | "Unfortunately you only have @NUM gold pieces.\n" | g_player.stock[GT_Gold] | @NUM | literal | chain-only |
| src/town/Tavern.cpp | 1314 | AppendText | (global scope) | "(You currently have @NUM \x01.)\n" | g_player.stock[GT_Gold] | @NUM | literal | chain-only |
| src/town/Tavern.cpp | 1315 | AppendText | (global scope) | " I'll take it.\n That's too much for me.\n" |  | — | literal | chain-only |
| src/town/Tavern.cpp | 1344 | SetText | (global scope) | "A mysterious traveler offers to share with you information from his "
                                            "recent visit to @CITYNAME.\n Sure, tell me more.\n Not interested.\n" | g_cityNames[newsCity] | @CITYNAME | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1364 | SetText | (global scope) | "I have heard amazing news of your family which I will reveal to you for "
                                            "1000 \x01.\n Tell me more.\n I'm not interested.\n" |  | — | literal | candidate; consumer review |
| src/town/Tavern.cpp | 1412 | SetText | (global scope) | "'Good day, lads.'\n" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 272 | SetText | (global scope) | "'Father, brave @RANK @PCNAME has rescued me from the evil Colonel Mendoza!'\n" | RankWith(stats.nation), g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 282 | SetText | (global scope) | "'I have an amazing story to tell you, my love. " |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 283 | AppendText | (global scope) | "While held captive I managed to obtain this piece of a map to the legendary lost "
                                 "city of the @LOSTCITY! " | (int)g_player.nLostCitiesFound | @LOSTCITY | literal | chain-only |
| src/town/Governor.cpp | 286 | AppendText | (global scope) | "I will trust it to you for safekeeping.'\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 295 | SetText | (global scope) | "'Father, I have much to tell you. However, I believe when @RANK @PCNAME returns he will "
                              "have a very important question to ask you!'\n" | RankWith(stats.nation), g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 309 | SetText | (global scope) | "My dear @RANK @PCNAME, please come in...\n" | RankWith(stats.nation), g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 329 | SetText | (global scope) | format |  | — | dynamic/conditional | candidate; consumer review |
| src/town/Governor.cpp | 345 | AppendText | (global scope) | " and " |  | — | literal | chain-only |
| src/town/Governor.cpp | 352 | AppendText | (global scope) | "the evil Spanish" |  | — | literal | chain-only |
| src/town/Governor.cpp | 355 | AppendText | (global scope) | "the perfidious English" |  | — | literal | chain-only |
| src/town/Governor.cpp | 358 | AppendText | (global scope) | "the slimy French" |  | — | literal | chain-only |
| src/town/Governor.cpp | 361 | AppendText | (global scope) | "the greedy Dutch" |  | — | literal | chain-only |
| src/town/Governor.cpp | 369 | SetText | (global scope) | "You may be interested to know that we are at peace with our neighbors." |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 371 | SetText | (global scope) | "As you know we are at peace with our neighbors." |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 389 | AppendText | (global scope) | " We have a peace treaty with " |  | — | literal | chain-only |
| src/town/Governor.cpp | 391 | AppendText | (global scope) | " and " |  | — | literal | chain-only |
| src/town/Governor.cpp | 397 | AppendText | (global scope) | "We have a peace treaty with:" |  | — | literal | chain-only |
| src/town/Governor.cpp | 401 | AppendText | (global scope) | "the @NATIONALITY" | other | @NATIONALITY | literal | chain-only |
| src/town/Governor.cpp | 434 | SetText | (global scope) | "I understand that recently " |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 436 | SetText | (global scope) | "I understand that recently:\n" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 447 | AppendText | (global scope) | " and " |  | — | literal | chain-only |
| src/town/Governor.cpp | 482 | AppendText | (global scope) | "Excellent! The King will be pleased." |  | — | literal | chain-only |
| src/town/Governor.cpp | 486 | AppendText | (global scope) | " Someday you might be promoted to @RANK." | rank + 1 | @RANK | literal | chain-only |
| src/town/Governor.cpp | 488 | AppendText | (global scope) | " You're well on your way to the rank of @RANK." | rank + 1 | @RANK | literal | chain-only |
| src/town/Governor.cpp | 490 | AppendText | (global scope) | " Soon you will be promoted to @RANK." | rank + 1 | @RANK | literal | chain-only |
| src/town/Governor.cpp | 513 | SetText | (global scope) | format |  | — | dynamic/conditional | candidate; consumer review |
| src/town/Governor.cpp | 521 | AppendText | (global scope) | " and " |  | — | literal | chain-only |
| src/town/Governor.cpp | 531 | AppendText | (global scope) | " Such offenses will not go unpunished!\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 568 | SetText | (global scope) | "I am pleased to offer a Letter of Marque which authorizes you to plunder and sink the ships "
                          "of our enemies!" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 573 | AppendText | (global scope) | " A discreet payment of @NUM gold pieces will allow us to forgive your previous "
                                 "offenses against the @NATIONALITY crown.\n 'That seems reasonable.'\n 'I'll pass.'\n" | cost, (int)stats.nation | @NUM, @NATIONALITY | literal | chain-only |
| src/town/Governor.cpp | 584 | AppendText | (global scope) | " The cost of this valuable document is a mere @NUM gold pieces.\n 'That seems "
                                     "reasonable.'\n 'I'll pass.'" | cost | @NUM | literal | chain-only |
| src/town/Governor.cpp | 618 | SetText | (global scope) | "In recognition of your service to the @NATIONALITY crown, I am pleased to promote you "
                              "to the rank of @RANK, Congratulations! " | (int)stats.nation, (int)g_player.promotions[stats.nation] | @NATIONALITY, @RANK | literal | candidate; consumer review |
| src/town/Governor.cpp | 622 | AppendText | (global scope) | "(@RANKBONUS in @NATIONALITY ports)\n" | RankWith(stats.nation), (int)stats.nation | @RANKBONUS, @NATIONALITY | literal | chain-only |
| src/town/Governor.cpp | 654 | SetText | (global scope) | "I am also pleased to grant you an estate of @NUM acres on the outskirts of town.\n" | standing * s_governorAcresPerFavor | @NUM | literal | candidate; consumer review |
| src/town/Governor.cpp | 657 | SetText | (global scope) | "I am happy to increase the size of your estate by @NUM acres.\n" | standing * s_governorAcresPerFavor | @NUM | literal | candidate; consumer review |
| src/town/Governor.cpp | 684 | SetText | (global scope) | "@RANK @PCNAME, your deeds have not gone unnoticed at court. Would you swear your "
                                "allegiance to the @NATIONALITY crown?\n I would be honored.\n Perhaps another time.\n" | RankWith(stats.nation), g_playerName, (int)stats.nation | @RANK, @PCNAME, @NATIONALITY | literal | candidate; consumer review |
| src/town/Governor.cpp | 703 | SetText | (global scope) | "As this map will show, the nearest enemy city is the @NATIONALITY city of @CITYNAME, "
                              "which lies a short distance to the @DIRECTION.\n" | (int)enemy.nation, g_cityNames[enemyCity], direction | @NATIONALITY, @CITYNAME, @DIRECTION | literal | candidate; consumer review |
| src/town/Governor.cpp | 707 | SetText | (global scope) | "As this map will show, the nearest enemy city is the @NATIONALITY city of @CITYNAME, "
                              "which lies a long distance to the @DIRECTION.\n" | (int)enemy.nation, g_cityNames[enemyCity], direction | @NATIONALITY, @CITYNAME, @DIRECTION | literal | candidate; consumer review |
| src/town/Governor.cpp | 714 | SetText | (global scope) | "Nearest Enemy City: @CITYNAME" | g_cityNames[enemyCity] | @CITYNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 739 | SetText | (global scope) | "I am about to send the Brig '@SHIPNAME' to blockade @CITYNAME. Perhaps you would "
                                  "like to tag along and pluck a few @NATIONALITY prizes!\n" | g_sTmpShipName, g_cityNames[enemyCity], (int)enemy.nation | @SHIPNAME, @CITYNAME, @NATIONALITY | literal | candidate; consumer review |
| src/town/Governor.cpp | 765 | SetText | (global scope) | "In fact a juicy @NATIONALITY @SHIPTYPE was seen this morning headed in that "
                                  "direction!\n" | (int)trader.nation, (int)trader.type | @NATIONALITY, @SHIPTYPE | literal | candidate; consumer review |
| src/town/Governor.cpp | 787 | SetText | (global scope) | "I see by the scar on your cheek that you have been wounded in battle. Perhaps a brief "
                          "session with my fencing master will sharpen your skills." |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 789 | AppendText | (global scope) | "\n No, it is but a scratch.\n Well, practice makes perfect.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 799 | SetText | (global scope) | "Instructor" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 844 | SetText | (global scope) | "The governor's @BEAUTY daughter enters the room, 'My Mr. @PCNAME, you are quite a "
                                  "handsome young ruffian. Perhaps when you have achieved the rank of @RANK, you could "
                                  "escort me to the grand ball!'\n" | beauty, g_playerName, danceRank | @BEAUTY, @PCNAME, @RANK | literal | candidate; consumer review |
| src/town/Governor.cpp | 853 | SetText | (global scope) | "The governor's @BEAUTY daughter enters the room, she admires your stylish clothing and "
                              "invites you to this evening's grand ball. Do you...\n Accept her invitation.\n Beat a "
                              "hasty retreat.\n" | beauty | @BEAUTY | literal | candidate; consumer review |
| src/town/Governor.cpp | 858 | SetText | (global scope) | "The governor's @BEAUTY daughter enters the room, she seems quite taken with you and "
                              "invites you to this evening's grand ball. Do you...\n Accept her invitation.\n Beat a "
                              "hasty retreat.\n" | beauty | @BEAUTY | literal | candidate; consumer review |
| src/town/Governor.cpp | 867 | SetText | (global scope) | "'Darling! How wonderful to see you again. Surely you will accompany me to this evening's "
                              "grand ball.' Do you...\n Accept her invitation.\n Beat a hasty retreat.\n" | beauty | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 882 | SetText | (global scope) | "Excellent! Just follow my hand gestures and you'll do just fine.\n" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 906 | SetText | (global scope) | "Why, @RANK @PCNAME you are so witty and charming. However, I hope your seamanship "
                                  "is better than your terpsichory!\n" | RankWith(stats.nation), g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 958 | SetText | (global scope) | "The governor's @BEAUTY daughter enters the room, '@RANK @PCNAME, how nice to see you "
                          "again.'\n" | beauty, RankWith(stats.nation), g_playerName | @BEAUTY, @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 962 | SetText | (global scope) | "The governor's @BEAUTY daughter enters the room, 'Darling! How wonderful to see you "
                              "again.'\n" | beauty | @BEAUTY | literal | candidate; consumer review |
| src/town/Governor.cpp | 974 | SetText | (global scope) | "'@RANK @PCNAME, I understand you are quite a successful young swashbuckler. " | RankWith(stats.nation), g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 976 | AppendText | (global scope) | "I have always dreamt of wearing a flashing ruby ring or sparkling diamond necklace. "
                             "Perhaps you shall come upon one in your travels.'" |  | — | literal | chain-only |
| src/town/Governor.cpp | 979 | AppendText | (global scope) | "\n I hope that I shall, madam.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 982 | AppendText | (global scope) | "\n I just happen to have @APROP1!\n" | IT_Jewelry | @APROP1 | literal | chain-only |
| src/town/Governor.cpp | 985 | AppendText | (global scope) | "\n I just happen to have @APROP2!\n" | IT_Jewelry | @APROP2 | literal | chain-only |
| src/town/Governor.cpp | 987 | AppendText | (global scope) | " Ummm, I wouldn't know where to look.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 995 | SetText | (global scope) | "Oh my goodness, you shouldn't.\nWell OK. I'm overwhelmed!\n" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 1015 | SetText | (global scope) | "'@RANK @PCNAME, I was so hoping you would return. " | RankWith(stats.nation), g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 1016 | AppendText | (global scope) | "However, your generous gift has come to the attention of my fiance, a very jealous senior "
                             "lieutenant. " |  | — | literal | chain-only |
| src/town/Governor.cpp | 1018 | AppendText | (global scope) | "In fact, he has challenged you to a duel upon your next visit!\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1024 | SetText | (global scope) | "As much as I detest the thought of bloodshed, I do hope that you will prove yourself to be "
                          "a fearless swordsman upon your return.\n" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 1033 | SetText | (global scope) | "'@RANK @PCNAME, I knew that your courage would not desert you. " | RankWith(stats.nation), g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 1035 | AppendText | (global scope) | "My jealous fiance awaits you by the fountain. " |  | — | literal | chain-only |
| src/town/Governor.cpp | 1036 | AppendText | (global scope) | "I pray no harm will come to you.'\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1037 | AppendText | (global scope) | " Have no fear madam, I will deal with him quickly.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1038 | AppendText | (global scope) | " Oh darn, I forgot my sword.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1064 | SetText | (global scope) | "Fiance" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 1075 | SetText | (global scope) | "'My my, @RANK @PCNAME, I trust you are not seriously injured. " | RankWith(stats.nation), g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 1077 | AppendText | (global scope) | "Perhaps you would do well to meet my younger sister. Good bye.'\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1145 | SetText | (global scope) | "'@RANK @PCNAME, I believe you have a very important question to ask my father...'\n Sir, "
                          "I ask for your daughter's hand in marriage.\n Sorry, got to run.\n" | RankWith(stats.nation), g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 1152 | SetText | (global scope) | "'Oh @RANK @PCNAME, I am the luckiest woman in the Western Hemisphere!'\n" | RankWith(stats.nation), g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 1158 | SetText | (global scope) | "'I now pronounce you man and wife - you may kiss the bride.'\n" |  | — | literal | candidate; consumer review |
| src/town/Governor.cpp | 1201 | SetText | (global scope) | "I trust you will tend to the @SHIPTYPE '@SHIPNAME' which is delivering an ultimatum to "
                              "@CITYNAME.\n" | (int)g_ships[shipIndex].type, g_sTmpShipName, g_cityNames[g_ships[shipIndex].destinationCity] | @SHIPTYPE, @SHIPNAME, @CITYNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 1207 | SetText | (global scope) | "I trust you will tend to the @SHIPTYPE '@SHIPNAME' which is delivering a peace treaty to "
                              "@CITYNAME.\n" | (int)g_ships[shipIndex].type, g_sTmpShipName, g_cityNames[g_ships[shipIndex].destinationCity] | @SHIPTYPE, @SHIPNAME, @CITYNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 1241 | SetText | (global scope) | "The King has ordered me to dispatch an offer of peace to the @NATIONALITY city of "
                                  "@CITYNAME." | recipient, g_cityNames[target] | @NATIONALITY, @CITYNAME | literal | candidate; consumer review |
| src/town/Governor.cpp | 1244 | AppendText | (global scope) | " The offer will be carried by the @SHIPTYPE '@SHIPNAME'." | (int)g_ships[shipIndex].type, g_sTmpShipName | @SHIPTYPE, @SHIPNAME | literal | chain-only |
| src/town/Governor.cpp | 1248 | SetText | (global scope) | "The King has ordered me to dispatch an ultimatum to the @NATIONALITY city of "
                                  "@CITYNAME which will surely lead to war with @NATION." | recipient, g_cityNames[target], recipient | @NATIONALITY, @CITYNAME, @NATION | literal | candidate; consumer review |
| src/town/Governor.cpp | 1251 | AppendText | (global scope) | " The ultimatum will be carried by the @SHIPTYPE '@SHIPNAME'." | (int)g_ships[shipIndex].type, g_sTmpShipName | @SHIPTYPE, @SHIPNAME | literal | chain-only |
| src/town/Governor.cpp | 1255 | AppendText | (global scope) | " Please insure that this vessel arrives safely at it's destination.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1256 | AppendText | (global scope) | " I will escort it personally.\n I doubt an escort is necessary.\n" |  | — | literal | chain-only |
| src/town/Governor.cpp | 1284 | SetText | (global scope) | format | RankWith(stats.nation), g_playerName | — | dynamic/conditional | candidate; consumer review |
| src/town/Shipwright.cpp | 413 | SetText | (global scope) | refusal |  | — | dynamic/conditional | candidate; consumer review |
| src/town/Shipwright.cpp | 461 | SetText | (global scope) | "@SHIPTYPE (@NUM tons)" | type, g_shipTypes[type].maxCargo | @SHIPTYPE, @NUM | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 464 | SetText | (global scope) | "'@SHIPNAME'" | g_playerShipNames[s_shipwrightShip % FLEET_SIZE] | @SHIPNAME | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 469 | SetText | (global scope) | "You will need to dispose of @NUM tons of cargo if you sell this ship.\n" | abs(space - g_shipTypes[g_ships[s_shipwrightShip].type].maxCargo) | @NUM | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 476 | SetText | (global scope) | "Sail Damage: @NUM%" | sailDamage | @NUM | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 480 | SetText | (global scope) | "Hull Damage: @NUM%" | hullDamage | @NUM | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 487 | SetText | (global scope) | "The shipwright can upgrade your ships with @UPGRADE (@UPGRADED)." | m_upgrade, m_upgrade | @UPGRADE, @UPGRADED | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 490 | SetText | (global scope) | "The shipwright offers to upgrade your ship with @UPGRADE (@UPGRADED). " | m_upgrade, m_upgrade | @UPGRADE, @UPGRADED | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 493 | AppendText | (global scope) | "Unfortunately, you need @NUM gold." | upgradeCost | @NUM | literal | chain-only |
| src/town/Shipwright.cpp | 504 | SetText | (global scope) | "Gold: @NUM" | g_player.stock[GT_Gold] | @NUM | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 508 | SetText | (global scope) | "Space in hold: @NUM tons" | space | @NUM | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 517 | SetText | (global scope) | "@UPGRADE" | upgrade | @UPGRADE | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 548 | SetText | (global scope) | "Repair\n@NUM gold" | repairCost | @NUM | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 572 | SetText | (global scope) | "Sell\n@NUM gold" | salePrice | @NUM | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 594 | SetText | (global scope) | "Upgrade: @UPGRADE\n@NUM gold" | m_upgrade, upgradeCost | @UPGRADE, @NUM | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 660 | SetText | (global scope) | "Ship #@NUM" | slot + 1 | @NUM | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 731 | SetText | (global scope) | "Are you sure you want to sell this ship and dump @NUM tons of cargo and "
                                          "lose @NUM crew?\n 'Yes, I'm sure.'\n 'On second thought, no.'\n" | tons, crew | @NUM | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 735 | SetText | (global scope) | "Are you sure you want to sell this ship and dump @NUM tons of cargo?\n "
                                          "'Yes, I'm sure.'\n 'On second thought, no.'\n" | tons | @NUM | literal | candidate; consumer review |
| src/town/Shipwright.cpp | 740 | SetText | (global scope) | "Are you sure you want to sell this ship and lose @NUM crew?\n 'Yes, I'm "
                                      "sure.'\n 'On second thought, no.'\n" | crew | @NUM | literal | candidate; consumer review |
| src/town/TownGossip.cpp | 145 | AppendText | (global scope) | format | *name, g_cityNames[cityIndex], g_cityNames[villainShip.startingCity], daysAgo | — | dynamic/conditional | chain-only |
| src/town/TownGossip.cpp | 169 | AppendText | (global scope) | format | *name, g_cityNames[cityIndex], daysAgo, g_cityNames[villainShip.destinationCity] | — | dynamic/conditional | chain-only |
| src/town/TownGossip.cpp | 173 | AppendText | (global scope) | " Hmmmm, I'll note that in my log.\n" |  | — | literal | chain-only |
| src/town/TownGossip.cpp | 246 | SetText | (global scope) | format | good, g_cityNames[bestCity], g_cities[bestCity].goodPrices[good] | — | dynamic/conditional | candidate; consumer review |
| src/town/TownGossip.cpp | 267 | SetText | (global scope) | "'The shipwright in @CITYNAME can upgrade your ship with @UPGRADE if you like. " | g_cityNames[bestCity], GossipUpgradeOfferedIn(bestCity) | @CITYNAME, @UPGRADE | literal | candidate; consumer review |
| src/town/TownGossip.cpp | 269 | AppendText | (global scope) | "Your ship will @UPGRADED.'\n" | GossipUpgradeOfferedIn(bestCity) | @UPGRADED | literal | chain-only |
| src/town/TownGossip.cpp | 290 | SetText | (global scope) | "'I hear you've been introduced to the governor's daughter. Ain't she a real beauty!'" |  | — | literal | candidate; consumer review |
| src/town/TownGossip.cpp | 293 | SetText | (global scope) | "'I hear you've been introduced to the governor of @CITYNAME's daughter? Ain't she a real "
                             "beauty!'" | g_cityNames[bestCity] | @CITYNAME | literal | candidate; consumer review |
| src/town/TownGossip.cpp | 299 | SetText | (global scope) | "'Have you been introduced to the governor's daughter? They say she's a real beauty.'" |  | — | literal | candidate; consumer review |
| src/town/TownGossip.cpp | 302 | SetText | (global scope) | "'Have you been introduced to the governor of @CITYNAME's daughter? They say she's a real "
                         "beauty.'" | g_cityNames[bestCity] | @CITYNAME | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 126 | AppendText | (global scope) | oddLine | g_cityNames[city] | — | dynamic/conditional | chain-only |
| src/town/TownLeaders.cpp | 128 | AppendText | (global scope) | evenLine | g_cityNames[city] | — | dynamic/conditional | chain-only |
| src/town/TownLeaders.cpp | 165 | SetText | (global scope) | "'Since you were last here the men have set out to sea seeking plunder. They should "
                              "return in a few months.'\n" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 173 | SetText | (global scope) | g_textPirateHunter |  | — | dynamic/conditional | candidate; consumer review |
| src/town/TownLeaders.cpp | 175 | SetText | (global scope) | g_textHavenPlunder |  | — | dynamic/conditional | candidate; consumer review |
| src/town/TownLeaders.cpp | 180 | SetText | (global scope) | "My men have gambled away their last golden doubloons. It is time to take to the seas to "
                              "plunder and pillage! " |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 182 | AppendText | (global scope) | "Which city is most weakly defended?\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 187 | AppendText | (global scope) | " The time is not right, captain.\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 193 | SetText | (global scope) | "Very well, plunder awaits!\n" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 205 | SetText | (global scope) | "I understand you are now the @ORDINAL ranked pirate in the Caribbean. Well, I am not "
                          "impressed." | g_topPirates[0].ordinal | @ORDINAL | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 209 | SetText | (global scope) | "I am @TOP10, the @ORDINAL ranked pirate in the Caribbean, and you are not!" | g_topPirateNames[captain], g_topPirates[captain].ordinal | @TOP10, @ORDINAL | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 213 | SetText | (global scope) | "You'll soon regret stealing my buried treasure." |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 215 | AppendText | (global scope) | " Now go away you little pile of dog poop or I'll give you the Black Spot.\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 241 | SetText | (global scope) | "'I have been appointed as the new governor of @CITYNAME. " | g_cityNames[governorCity] | @CITYNAME | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 242 | AppendText | (global scope) | "I have big plans for economic growth. " |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 243 | AppendText | (global scope) | "@PCNAME, I assume you will protect my ship from harm as I travel to assume my new "
                                 "duties.'\n" | g_playerName | @PCNAME | literal | chain-only |
| src/town/TownLeaders.cpp | 263 | SetText | (global scope) | "Our farmers have developed a disease-resistant variety of sugar cane, which we gladly share "
                          "with our fellow colonists.\n" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 269 | AppendText | (global scope) | " I care little for agriculture.\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 278 | SetText | (global scope) | "We will send them at once, @PCNAME.\n" | g_playerName | @PCNAME | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 286 | SetText | (global scope) | "'So you have returned? Things here are much the same as last time you visited.'" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 298 | SetText | (global scope) | "'Back so soon? Not much has happened since your last visit.'" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 312 | SetText | (global scope) | "'Back so soon? Not much has happened since your last visit.'" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 322 | SetText | (global scope) | g_textAbbotNoHelp |  | — | dynamic/conditional | candidate; consumer review |
| src/town/TownLeaders.cpp | 359 | SetText | (global scope) | "A ship carrying refugees from Europe has arrived at our mission. " |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 360 | AppendText | (global scope) | "These hard-working immigrants seek a home in the New World, can you help "
                                     "them?\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 366 | AppendText | (global scope) | " Their problems do not concern me.\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 380 | SetText | (global scope) | "Godspeed, good captain @PCNAME.\n" | g_playerName | @PCNAME | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 394 | SetText | (global scope) | "'I see that the @NATIONALITY have put a price on your head, yet I sense that you are a "
                              "basically good person. " | g_cityStats[city].nation | @NATIONALITY | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 397 | AppendText | (global scope) | "If you wish I will send Brother Paolo to my friend, the Governor of @CITYNAME, and he "
                                 "will grant you amnesty upon my recommendation.'\n" | g_cityNames[city] | @CITYNAME | literal | chain-only |
| src/town/TownLeaders.cpp | 401 | AppendText | (global scope) | " I will escort Brother Paolo personally.\n No, I despise the @NATIONALITY.\n" | g_cityStats[city].nation | @NATIONALITY | literal | chain-only |
| src/town/TownLeaders.cpp | 411 | SetText | (global scope) | "Godspeed, good captain @PCNAME.\n" | g_playerName | @PCNAME | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 414 | SetText | (global scope) | "As you wish captain @PCNAME.\n" | g_playerName | @PCNAME | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 452 | SetText | (global scope) | refusal |  | — | dynamic/conditional | candidate; consumer review |
| src/town/TownLeaders.cpp | 463 | SetText | (global scope) | "Our warriors grow tired of the presence of the European colonists. Our war canoe is "
                          "prepared." |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 465 | AppendText | (global scope) | "Which city is weak and ripe for destruction?\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 470 | AppendText | (global scope) | " The time is not yet right, chief.\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 478 | SetText | (global scope) | "We will crush the weaklings, @PCNAME.\n" | g_playerName | @PCNAME | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 483 | SetText | (global scope) | "'Your face looks very familiar. Our war canoe is presently under repair.'" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 538 | SetText | (global scope) | "'I almost forgot, a recent visitor told wondrous tales of the fabled Lost City of "
                                  "the @LOSTCITY. " | g_player.nLostCitiesFound | @LOSTCITY | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 541 | AppendText | (global scope) | "I was able to make some quick notes - I will trust these to you for "
                                     "safekeeping.'\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 575 | SetText | (global scope) | "My, @RANK @PCNAME you are such a charming rogue. Perhaps you could use one of "
                                  "these items...\n " | (unsigned char)g_player.promotions[nation], g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 580 | AppendText | (global scope) | "@PROP1.\n " | items[i] | @PROP1 | literal | chain-only |
| src/town/TownLeaders.cpp | 582 | AppendText | (global scope) | "@PROP2.\n " | items[i] | @PROP2 | literal | chain-only |
| src/town/TownLeaders.cpp | 595 | SetText | (global scope) | "The @PROP1, apparently @PROP3." | item, item | @PROP1, @PROP3 | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 597 | SetText | (global scope) | "The @PROP2, apparently @PROP3." | item, item | @PROP2, @PROP3 | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 599 | AppendText | (global scope) | "\n I'll take it.\n What else have you got?\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 613 | SetText | (global scope) | "Please come back soon, I look forward to hearing more of your daring adventures.\n" |  | — | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 632 | SetText | (global scope) | "My, @RANK @PCNAME you are such a charming rogue. " | (unsigned char)g_player.promotions[nation], g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 634 | AppendText | (global scope) | "I believe I mentioned this to you earlier...\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 682 | SetText | (global scope) | "My, @RANK @PCNAME you are such a charming rogue. " | (unsigned char)g_player.promotions[nation], g_playerName | @RANK, @PCNAME | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 684 | AppendText | (global scope) | "I have information that may interest you...\n" |  | — | literal | chain-only |
| src/town/TownLeaders.cpp | 692 | SetText | (global scope) | "A 1000 gold reward is offered for a certain Mr. @CHAR. Chatterley who is wanted "
                                      "by the crown for indecency. " | letter | @CHAR | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 698 | SetText | (global scope) | "A 2000 gold reward is offered for a certain Mr. @CHAR. Farthingsworth who is "
                                      "wanted by the crown for embezzlement. " | letter | @CHAR | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 704 | SetText | (global scope) | "A 3000 gold reward is offered for a certain Mr. @CHAR. Connery who is wanted by "
                                      "the crown for espionage. " | letter | @CHAR | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 710 | SetText | (global scope) | "A 4000 gold reward is offered for a certain Mr. @CHAR. Shawshank who is wanted "
                                      "by the crown for blackmail. " | letter | @CHAR | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 716 | SetText | (global scope) | "A 5000 gold reward is offered for a certain Mr. @CHAR. Faulkes who is wanted by "
                                      "the crown for treason. " | letter | @CHAR | literal | candidate; consumer review |
| src/town/TownLeaders.cpp | 722 | AppendText | (global scope) | "I have reason to believe he is hiding in the city of @CITYNAME, the tavernkeeper "
                                 "there will assist you.\n" | g_cityNames[g_missions[mission].city] | @CITYNAME | literal | chain-only |
| src/town/TownLeaders.cpp | 725 | AppendText | (global scope) | " Excellent, I'll note that in my log.\n" |  | — | literal | chain-only |

*Function names are resolved from function definitions preceding the call; global-scope calls are marked explicitly. Control-flow nesting is still described separately in §6.*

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

### 6.2 Per-function SetText-to-AppendText groupings

These are grouped by enclosing function to avoid incorrectly connecting unrelated functions. Mutually exclusive branches remain candidates requiring control-flow analysis.

- src/town/TownMenu.cpp / (global scope): Set at 285 (refusal) → Append none.
- src/town/TownMenu.cpp / (global scope): Set at 290 ("We do not trade with @NATIONALITY heretics.\n") → Append none.
- src/town/TownMenu.cpp / (global scope): Set at 295 ("We do not trade with @NATIONALITY heretics.\n") → Append none.
- src/town/TownMenu.cpp / (global scope): Set at 380 ("With great anticipation, the loot is divided among the crew. ") → Append 405, 418, 419, 421.
- src/town/TownMenu.cpp / (global scope): Set at 440 ("Your health is @HEALTH and as the months pass you quickly become bored with life on "
                              "land. ") → Append none.
- src/town/TownMenu.cpp / (global scope): Set at 444 ("Though your health is @HEALTH, still as the months pass you quickly become bored with "
                              "life on land. ") → Append 448, 451, 452, 453, 455, 456, 457, 459, 460.
- src/town/TownMenu.cpp / (global scope): Set at 464 ("Time and the ravages of the sea have taken their toll on your health. ") → Append 465.
- src/town/TownMenu.cpp / (global scope): Set at 484 ("Are you sure you want to retire and end your career?\n No, adventure awaits.\n Yes, it is "
                          "time.\n") → Append none.
- src/town/TownMenu.cpp / (global scope): Set at 506 ("@MONTH @NUM\n") → Append none.
- src/town/TownMenu.cpp / (global scope): Set at 857 (description) → Append 860, 866, 868, 873, 878, 885, 888, 891, 903, 911, 931.
- src/town/TownMenu.cpp / (global scope): Set at 1055 ("'Captain, there's a group of @NUM men back at the tavern eager to join our "
                                          "crew.'\n") → Append 1059.
- src/town/TownMenu.cpp / (global scope): Set at 1071 ("'@RANK @PCNAME, the governor requests the pleasure of your company!'\n") → Append 1074.
- src/town/TownMenu.cpp / (global scope): Set at 1089 ("'Captain, the merchant will offer a good price for those goods we're "
                                          "hauling.'\n") → Append 1092.
- src/town/TownMenu.cpp / (global scope): Set at 1107 ("The crew is mutinous after @NUM months of sailing. Roll call reveals that 1 "
                                          "crewman has deserted.\n") → Append none.
- src/town/TownMenu.cpp / (global scope): Set at 1111 ("The crew is mutinous after @NUM months of sailing. Roll call reveals that "
                                          "@NUM crewmen have deserted.\n") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 461 ("Buy @ITEM for @NUM gold") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 463 ("Take @ITEM") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 469 ("Sell @ITEM for @NUM gold") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 471 ("Drop @ITEM") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 479 ("Sell all cargo for @NUM gold") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 690 ("Take All!") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 702 ("Sell All!") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 714 ("@PCNAME") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 719 ("@TRADER") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 761 (format) → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 777 (format) → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 804 ("(@NUM months)") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 811 ("@NUM gold") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 817 ("@ITEM") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 828 ("Space in hold: @NUM tons") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 836 (m_mode == TM_Merchant ? "Total stock: @NUM tons" : "Total cargo: @NUM tons") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 876 ("@NUM gold pieces plundered!") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 891 ("What shall we do with the enemy ship, Captain? ") → Append 892, 896, 899.
- src/town/TradeScreen.cpp / (global scope): Set at 908 ("Keep her") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 915 ("Sink her") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 923 ("Warning - Fleet speed reduced") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 936 ("Hull Damage: @NUM%") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 939 ("Sail Damage: @NUM%") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 953 ("No Upgrades") → Append none.
- src/town/TradeScreen.cpp / (global scope): Set at 972 ("Your fleet is full.") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 251 (g_textPirateHunter) → Append none.
- src/town/Tavern.cpp / (global scope): Set at 292 ("A motley collection of @CITYNAME's finest have gathered at the tavern this "
                                    "evening.") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 315 (format) → Append 325, 327.
- src/town/Tavern.cpp / (global scope): Set at 344 ("'Shhh, can't talk now. The captain of the guard'll lock me up for loose "
                                            "talk.'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 352 ("The bartender motions you over, ") → Append 382.
- src/town/Tavern.cpp / (global scope): Set at 402 ("The bartender motions you over, 'The @EVILNAME is hiding "
                                                            "in the back. If you wish, I will take you to him.'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 407 ("The bartender motions you over, 'The @NPCADJECTIVE "
                                                            "@CHAR. @NPCNAME is hiding in the back. If you wish, I "
                                                            "will take you to him.'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 415 ("The bartender motions you over, 'The @TOP10 is hiding in "
                                                            "the back. If you wish, I will take you to him.'\n") → Append 420.
- src/town/Tavern.cpp / (global scope): Set at 430 ("'You have found me at last Mr. @PCNAME, but you will regret "
                                                        "crossing swords with me! En Garde!'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 435 ("'Guards, take this pathetic creature and escort him to the "
                                                        "prison. ") → Append 437.
- src/town/Tavern.cpp / (global scope): Set at 443 ("'You are a master swordsman, sir. ") → Append 444, 451, 455, 460, 465, 468.
- src/town/Tavern.cpp / (global scope): Set at 480 ("'You are a master swordsman, sir. I will reveal to "
                                                                "you the truth that you seek. ") → Append 482, 485.
- src/town/Tavern.cpp / (global scope): Set at 492 ("The evil Marquis leaps out of the window and "
                                                                "disappears. ") → Append 494.
- src/town/Tavern.cpp / (global scope): Set at 511 ("@EVILNAME") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 513 ("Mr. @CHAR. @NPCNAME") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 518 ("@TOP10") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 522 ("Mendoza") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 553 ("The governor's daughter is held hostage in a back "
                                                                "room. ") → Append 555, 560.
- src/town/Tavern.cpp / (global scope): Set at 587 ("You are arrested and locked away in the @CITYNAME prison.\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 616 ("The bartender motions you over, 'The evil "
                                                                    "@EVILNAME is on his way here, he set sail from "
                                                                    "@CITYNAME @NUM days ago.'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 623 ("The bartender motions you over, 'The evil "
                                                                    "@NPCADJECTIVE @CHAR. @NPCNAME is on his way "
                                                                    "here, he set sail from @CITYNAME @NUM days "
                                                                    "ago.'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 633 ("The bartender motions you over, 'The evil @TOP10 "
                                                                    "is on his way here, he set sail from @CITYNAME "
                                                                    "@NUM days ago.'\n") → Append 640.
- src/town/Tavern.cpp / (global scope): Set at 663 ("The bartender motions you over, 'The evil "
                                                                    "@EVILNAME was seen in town, but set sail @NUM "
                                                                    "days ago in the direction of @CITYNAME.'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 670 ("The bartender motions you over, 'The evil "
                                                                    "@NPCADJECTIVE @NPCNAME was seen in town, but set "
                                                                    "sail @NUM days ago in the direction of "
                                                                    "@CITYNAME.'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 679 ("The bartender motions you over, 'The evil @TOP10 "
                                                                    "was seen in town, but set sail @NUM days ago in "
                                                                    "the direction of @CITYNAME.'\n") → Append 686.
- src/town/Tavern.cpp / (global scope): Set at 712 ("The bartender scratches his head, 'The evil "
                                                                    "@EVILNAME? Last I heard he had left @CITYNAME "
                                                                    "and was headed in the direction of @CITYNAME.'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 720 ("The bartender scratches his head, 'The evil "
                                                                    "@NPCADJECTIVE @NPCNAME? Last I heard he had left "
                                                                    "@CITYNAME and was headed in the direction of "
                                                                    "@CITYNAME.'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 730 ("The bartender scratches his head, 'The evil "
                                                                    "@TOP10? Last I heard he had left @CITYNAME and "
                                                                    "was headed in the direction of @CITYNAME.'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 741 ("The bartender scratches his head, 'The evil "
                                                                    "@EVILNAME? Last I heard he was holed up in "
                                                                    "@CITYNAME.'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 748 ("The bartender scratches his head, 'The evil "
                                                                    "@NPCADJECTIVE @NPCNAME? Last I heard he was "
                                                                    "holed up in @CITYNAME.'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 756 ("The bartender scratches his head, 'The evil "
                                                                    "@TOP10? Last I heard he was holed up in "
                                                                    "@CITYNAME.'\n") → Append 764.
- src/town/Tavern.cpp / (global scope): Set at 822 ("The barmaid is annoyed by the pushy captain of the guard. 'Buzz off you "
                                        "young whippersnapper or I'll run you through,' he threatens. You reply...\n") → Append 824.
- src/town/Tavern.cpp / (global scope): Set at 839 ("Annoying Captain") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 861 ("'My, but you're a bold one. That quick sword of yours will come in handy "
                                            "around these parts. Looks like more men are looking to join your "
                                            "crew.'\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 886 ("The barmaid eyes you warmly, 'Congratulations "
                                                                "@PCNAME, I hear you've been given an @NATIONALITY "
                                                                "Letter of Marque. ") → Append 890.
- src/town/Tavern.cpp / (global scope): Set at 893 ("The barmaid eyes you warmly, 'Congratulations "
                                                                "@PCNAME, I hear you've been promoted to @RANK.'\n") → Append 897.
- src/town/Tavern.cpp / (global scope): Set at 923 ("'It's rumored that there's a skilled @SPEC on board the "
                                                            "'@SHIPNAME'. ") → Append 927.
- src/town/Tavern.cpp / (global scope): Set at 939 ("The barmaid notices you immediately, 'I tremble with "
                                                            "apprehension @PCNAME. It's said you're now the @ORDINAL "
                                                            "most notorious pirate on the entire Spanish Main.'\n") → Append 943.
- src/town/Tavern.cpp / (global scope): Set at 954 ("'It's rumored that the Spanish Treasure Fleet is headed "
                                                            "for @CITYNAME with a fortune in gold bullion!'\n Indeed! "
                                                            "I'll note that in my log.\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 1035 ("@TOP10, (the @ORDINAL most notorious pirate in the "
                                                            "Caribbean), sails out of the pirate haven '@CITYNAME' "
                                                            "near the city of @CITYNAME. ") → Append 1040.
- src/town/Tavern.cpp / (global scope): Set at 1067 ("'It's rumored the @NATIONALITY have put a price on "
                                                                "your head of @NUM,000 gold pieces', the barmaid "
                                                                "whispers.\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 1078 ("It's pretty quiet around here, sweetie.\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 1106 ("'It's rumored that the '@SHIPNAME' bound for @CITYNAME "
                                                            "is carrying over @NUM in gold!") → Append 1110.
- src/town/Tavern.cpp / (global scope): Set at 1131 ("@NATIONALITY @SHIPTYPE headed for @CITYNAME") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 1162 ("Times are tough in @CITYNAME. A hardy band of @NUM men offers to "
                                                "join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 1168 ("Jobs are scarce in @CITYNAME. An experienced band of @NUM men offers "
                                                "to join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 1174 ("The locals are mostly content, yet a eager band of @NUM men offers "
                                                "to join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 1180 ("Despite the booming economy, an adventurous band of @NUM men offers "
                                                "to join your current crew of @NUM.\n Welcome aboard mates!\n Sorry "
                                                "lads, we're full.\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 1240 ("A mysterious traveler offers to sell you part of a secret map "
                                                "showing the location of the pirate @TOP10's buried treasure for @NUM "
                                                "\x01.\n I'll take it.\n No, thanks.\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 1245 ("A mysterious traveler offers to sell you an additional part of a "
                                                "secret map showing the location of @TOP10's buried treasure for @NUM "
                                                "\x01.\n I'll take it.\n No, thanks.\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 1302 ("A mysterious traveler offers to sell you @APROP1. '@PCNAME, "
                                                    "@PROP3 and can be yours for only @NUM gold pieces.' ") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 1306 ("A mysterious traveler offers to sell you @APROP2. '@PCNAME, "
                                                    "@PROP3 and can be yours for only @NUM gold pieces.' ") → Append 1311, 1314, 1315.
- src/town/Tavern.cpp / (global scope): Set at 1344 ("A mysterious traveler offers to share with you information from his "
                                            "recent visit to @CITYNAME.\n Sure, tell me more.\n Not interested.\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 1364 ("I have heard amazing news of your family which I will reveal to you for "
                                            "1000 \x01.\n Tell me more.\n I'm not interested.\n") → Append none.
- src/town/Tavern.cpp / (global scope): Set at 1412 ("'Good day, lads.'\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 272 ("'Father, brave @RANK @PCNAME has rescued me from the evil Colonel Mendoza!'\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 282 ("'I have an amazing story to tell you, my love. ") → Append 283, 286.
- src/town/Governor.cpp / (global scope): Set at 295 ("'Father, I have much to tell you. However, I believe when @RANK @PCNAME returns he will "
                              "have a very important question to ask you!'\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 309 ("My dear @RANK @PCNAME, please come in...\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 329 (format) → Append 345, 352, 355, 358, 361.
- src/town/Governor.cpp / (global scope): Set at 369 ("You may be interested to know that we are at peace with our neighbors.") → Append none.
- src/town/Governor.cpp / (global scope): Set at 371 ("As you know we are at peace with our neighbors.") → Append 389, 391, 397, 401.
- src/town/Governor.cpp / (global scope): Set at 434 ("I understand that recently ") → Append none.
- src/town/Governor.cpp / (global scope): Set at 436 ("I understand that recently:\n") → Append 447, 482, 486, 488, 490.
- src/town/Governor.cpp / (global scope): Set at 513 (format) → Append 521, 531.
- src/town/Governor.cpp / (global scope): Set at 568 ("I am pleased to offer a Letter of Marque which authorizes you to plunder and sink the ships "
                          "of our enemies!") → Append 573, 584.
- src/town/Governor.cpp / (global scope): Set at 618 ("In recognition of your service to the @NATIONALITY crown, I am pleased to promote you "
                              "to the rank of @RANK, Congratulations! ") → Append 622.
- src/town/Governor.cpp / (global scope): Set at 654 ("I am also pleased to grant you an estate of @NUM acres on the outskirts of town.\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 657 ("I am happy to increase the size of your estate by @NUM acres.\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 684 ("@RANK @PCNAME, your deeds have not gone unnoticed at court. Would you swear your "
                                "allegiance to the @NATIONALITY crown?\n I would be honored.\n Perhaps another time.\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 703 ("As this map will show, the nearest enemy city is the @NATIONALITY city of @CITYNAME, "
                              "which lies a short distance to the @DIRECTION.\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 707 ("As this map will show, the nearest enemy city is the @NATIONALITY city of @CITYNAME, "
                              "which lies a long distance to the @DIRECTION.\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 714 ("Nearest Enemy City: @CITYNAME") → Append none.
- src/town/Governor.cpp / (global scope): Set at 739 ("I am about to send the Brig '@SHIPNAME' to blockade @CITYNAME. Perhaps you would "
                                  "like to tag along and pluck a few @NATIONALITY prizes!\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 765 ("In fact a juicy @NATIONALITY @SHIPTYPE was seen this morning headed in that "
                                  "direction!\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 787 ("I see by the scar on your cheek that you have been wounded in battle. Perhaps a brief "
                          "session with my fencing master will sharpen your skills.") → Append 789.
- src/town/Governor.cpp / (global scope): Set at 799 ("Instructor") → Append none.
- src/town/Governor.cpp / (global scope): Set at 844 ("The governor's @BEAUTY daughter enters the room, 'My Mr. @PCNAME, you are quite a "
                                  "handsome young ruffian. Perhaps when you have achieved the rank of @RANK, you could "
                                  "escort me to the grand ball!'\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 853 ("The governor's @BEAUTY daughter enters the room, she admires your stylish clothing and "
                              "invites you to this evening's grand ball. Do you...\n Accept her invitation.\n Beat a "
                              "hasty retreat.\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 858 ("The governor's @BEAUTY daughter enters the room, she seems quite taken with you and "
                              "invites you to this evening's grand ball. Do you...\n Accept her invitation.\n Beat a "
                              "hasty retreat.\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 867 ("'Darling! How wonderful to see you again. Surely you will accompany me to this evening's "
                              "grand ball.' Do you...\n Accept her invitation.\n Beat a hasty retreat.\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 882 ("Excellent! Just follow my hand gestures and you'll do just fine.\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 906 ("Why, @RANK @PCNAME you are so witty and charming. However, I hope your seamanship "
                                  "is better than your terpsichory!\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 958 ("The governor's @BEAUTY daughter enters the room, '@RANK @PCNAME, how nice to see you "
                          "again.'\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 962 ("The governor's @BEAUTY daughter enters the room, 'Darling! How wonderful to see you "
                              "again.'\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 974 ("'@RANK @PCNAME, I understand you are quite a successful young swashbuckler. ") → Append 976, 979, 982, 985, 987.
- src/town/Governor.cpp / (global scope): Set at 995 ("Oh my goodness, you shouldn't.\nWell OK. I'm overwhelmed!\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 1015 ("'@RANK @PCNAME, I was so hoping you would return. ") → Append 1016, 1018.
- src/town/Governor.cpp / (global scope): Set at 1024 ("As much as I detest the thought of bloodshed, I do hope that you will prove yourself to be "
                          "a fearless swordsman upon your return.\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 1033 ("'@RANK @PCNAME, I knew that your courage would not desert you. ") → Append 1035, 1036, 1037, 1038.
- src/town/Governor.cpp / (global scope): Set at 1064 ("Fiance") → Append none.
- src/town/Governor.cpp / (global scope): Set at 1075 ("'My my, @RANK @PCNAME, I trust you are not seriously injured. ") → Append 1077.
- src/town/Governor.cpp / (global scope): Set at 1145 ("'@RANK @PCNAME, I believe you have a very important question to ask my father...'\n Sir, "
                          "I ask for your daughter's hand in marriage.\n Sorry, got to run.\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 1152 ("'Oh @RANK @PCNAME, I am the luckiest woman in the Western Hemisphere!'\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 1158 ("'I now pronounce you man and wife - you may kiss the bride.'\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 1201 ("I trust you will tend to the @SHIPTYPE '@SHIPNAME' which is delivering an ultimatum to "
                              "@CITYNAME.\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 1207 ("I trust you will tend to the @SHIPTYPE '@SHIPNAME' which is delivering a peace treaty to "
                              "@CITYNAME.\n") → Append none.
- src/town/Governor.cpp / (global scope): Set at 1241 ("The King has ordered me to dispatch an offer of peace to the @NATIONALITY city of "
                                  "@CITYNAME.") → Append 1244.
- src/town/Governor.cpp / (global scope): Set at 1248 ("The King has ordered me to dispatch an ultimatum to the @NATIONALITY city of "
                                  "@CITYNAME which will surely lead to war with @NATION.") → Append 1251, 1255, 1256.
- src/town/Governor.cpp / (global scope): Set at 1284 (format) → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 413 (refusal) → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 461 ("@SHIPTYPE (@NUM tons)") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 464 ("'@SHIPNAME'") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 469 ("You will need to dispose of @NUM tons of cargo if you sell this ship.\n") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 476 ("Sail Damage: @NUM%") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 480 ("Hull Damage: @NUM%") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 487 ("The shipwright can upgrade your ships with @UPGRADE (@UPGRADED).") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 490 ("The shipwright offers to upgrade your ship with @UPGRADE (@UPGRADED). ") → Append 493.
- src/town/Shipwright.cpp / (global scope): Set at 504 ("Gold: @NUM") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 508 ("Space in hold: @NUM tons") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 517 ("@UPGRADE") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 548 ("Repair\n@NUM gold") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 572 ("Sell\n@NUM gold") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 594 ("Upgrade: @UPGRADE\n@NUM gold") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 660 ("Ship #@NUM") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 731 ("Are you sure you want to sell this ship and dump @NUM tons of cargo and "
                                          "lose @NUM crew?\n 'Yes, I'm sure.'\n 'On second thought, no.'\n") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 735 ("Are you sure you want to sell this ship and dump @NUM tons of cargo?\n "
                                          "'Yes, I'm sure.'\n 'On second thought, no.'\n") → Append none.
- src/town/Shipwright.cpp / (global scope): Set at 740 ("Are you sure you want to sell this ship and lose @NUM crew?\n 'Yes, I'm "
                                      "sure.'\n 'On second thought, no.'\n") → Append none.
- src/town/TownGossip.cpp / (global scope): Append at 145 has no earlier SetText in this function; trace caller-owned formatter state.
- src/town/TownGossip.cpp / (global scope): Append at 169 has no earlier SetText in this function; trace caller-owned formatter state.
- src/town/TownGossip.cpp / (global scope): Append at 173 has no earlier SetText in this function; trace caller-owned formatter state.
- src/town/TownGossip.cpp / (global scope): Set at 246 (format) → Append none.
- src/town/TownGossip.cpp / (global scope): Set at 267 ("'The shipwright in @CITYNAME can upgrade your ship with @UPGRADE if you like. ") → Append 269.
- src/town/TownGossip.cpp / (global scope): Set at 290 ("'I hear you've been introduced to the governor's daughter. Ain't she a real beauty!'") → Append none.
- src/town/TownGossip.cpp / (global scope): Set at 293 ("'I hear you've been introduced to the governor of @CITYNAME's daughter? Ain't she a real "
                             "beauty!'") → Append none.
- src/town/TownGossip.cpp / (global scope): Set at 299 ("'Have you been introduced to the governor's daughter? They say she's a real beauty.'") → Append none.
- src/town/TownGossip.cpp / (global scope): Set at 302 ("'Have you been introduced to the governor of @CITYNAME's daughter? They say she's a real "
                         "beauty.'") → Append none.
- src/town/TownLeaders.cpp / (global scope): Append at 126 has no earlier SetText in this function; trace caller-owned formatter state.
- src/town/TownLeaders.cpp / (global scope): Append at 128 has no earlier SetText in this function; trace caller-owned formatter state.
- src/town/TownLeaders.cpp / (global scope): Set at 165 ("'Since you were last here the men have set out to sea seeking plunder. They should "
                              "return in a few months.'\n") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 173 (g_textPirateHunter) → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 175 (g_textHavenPlunder) → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 180 ("My men have gambled away their last golden doubloons. It is time to take to the seas to "
                              "plunder and pillage! ") → Append 182, 187.
- src/town/TownLeaders.cpp / (global scope): Set at 193 ("Very well, plunder awaits!\n") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 205 ("I understand you are now the @ORDINAL ranked pirate in the Caribbean. Well, I am not "
                          "impressed.") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 209 ("I am @TOP10, the @ORDINAL ranked pirate in the Caribbean, and you are not!") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 213 ("You'll soon regret stealing my buried treasure.") → Append 215.
- src/town/TownLeaders.cpp / (global scope): Set at 241 ("'I have been appointed as the new governor of @CITYNAME. ") → Append 242, 243.
- src/town/TownLeaders.cpp / (global scope): Set at 263 ("Our farmers have developed a disease-resistant variety of sugar cane, which we gladly share "
                          "with our fellow colonists.\n") → Append 269.
- src/town/TownLeaders.cpp / (global scope): Set at 278 ("We will send them at once, @PCNAME.\n") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 286 ("'So you have returned? Things here are much the same as last time you visited.'") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 298 ("'Back so soon? Not much has happened since your last visit.'") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 312 ("'Back so soon? Not much has happened since your last visit.'") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 322 (g_textAbbotNoHelp) → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 359 ("A ship carrying refugees from Europe has arrived at our mission. ") → Append 360, 366.
- src/town/TownLeaders.cpp / (global scope): Set at 380 ("Godspeed, good captain @PCNAME.\n") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 394 ("'I see that the @NATIONALITY have put a price on your head, yet I sense that you are a "
                              "basically good person. ") → Append 397, 401.
- src/town/TownLeaders.cpp / (global scope): Set at 411 ("Godspeed, good captain @PCNAME.\n") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 414 ("As you wish captain @PCNAME.\n") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 452 (refusal) → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 463 ("Our warriors grow tired of the presence of the European colonists. Our war canoe is "
                          "prepared.") → Append 465, 470.
- src/town/TownLeaders.cpp / (global scope): Set at 478 ("We will crush the weaklings, @PCNAME.\n") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 483 ("'Your face looks very familiar. Our war canoe is presently under repair.'") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 538 ("'I almost forgot, a recent visitor told wondrous tales of the fabled Lost City of "
                                  "the @LOSTCITY. ") → Append 541.
- src/town/TownLeaders.cpp / (global scope): Set at 575 ("My, @RANK @PCNAME you are such a charming rogue. Perhaps you could use one of "
                                  "these items...\n ") → Append 580, 582.
- src/town/TownLeaders.cpp / (global scope): Set at 595 ("The @PROP1, apparently @PROP3.") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 597 ("The @PROP2, apparently @PROP3.") → Append 599.
- src/town/TownLeaders.cpp / (global scope): Set at 613 ("Please come back soon, I look forward to hearing more of your daring adventures.\n") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 632 ("My, @RANK @PCNAME you are such a charming rogue. ") → Append 634.
- src/town/TownLeaders.cpp / (global scope): Set at 682 ("My, @RANK @PCNAME you are such a charming rogue. ") → Append 684.
- src/town/TownLeaders.cpp / (global scope): Set at 692 ("A 1000 gold reward is offered for a certain Mr. @CHAR. Chatterley who is wanted "
                                      "by the crown for indecency. ") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 698 ("A 2000 gold reward is offered for a certain Mr. @CHAR. Farthingsworth who is "
                                      "wanted by the crown for embezzlement. ") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 704 ("A 3000 gold reward is offered for a certain Mr. @CHAR. Connery who is wanted by "
                                      "the crown for espionage. ") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 710 ("A 4000 gold reward is offered for a certain Mr. @CHAR. Shawshank who is wanted "
                                      "by the crown for blackmail. ") → Append none.
- src/town/TownLeaders.cpp / (global scope): Set at 716 ("A 5000 gold reward is offered for a certain Mr. @CHAR. Faulkes who is wanted by "
                                      "the crown for treason. ") → Append 722, 725.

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