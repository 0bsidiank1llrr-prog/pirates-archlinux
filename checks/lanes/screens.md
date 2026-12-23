# Lane: screens (handoff)

The pause menu's information pages that sit in `src/ui/` beside the ui lane's widget classes: the log, the fleet,
the career page and its fame points; next the retirement screen and the hall of fame.

## u028 ui/CareerScreen, u026 ui/FleetStatusScreen, u025 ui/LogScreen, u027 ui/StatusScreenSmall, 2026-11-13

State: 4 functions, all written whole. match 1, open 3 (explained below), not written 0. u038 / u037 not started.

| rva | function | file | verdict |
|---|---|---|---|
| 3ffc0 | ShowCareerScreen | ui/CareerScreen.cpp | open, inlining only (below) |
| 3e550 | ShowFleetScreen(bool editable) | ui/FleetStatusScreen.cpp | open: calls and globals agree; constants are the original's stepwise y offsets (y + 15, then -25 / +2 from it); sim 0.26 |
| 3cde0 | ShowLogScreen | ui/LogScreen.cpp | open: FxScrollbar's ctor and alloca's probe have names here that the gate does not map yet; the rest agrees |
| 3fd70 | GetFamePoints | ui/StatusScreenSmall.cpp | match |

ShowCareerScreen differs only where the original and ours inline different things: the original inlines
AudioManager::PushScene / PopScene (the queue wait with Sleep, the scene vector), TurnOffWorldLights (inside
PushWorldLightsOff: the lights' +0xb4 and DetachAffectedNode), SceneModel::SetUnk4000 (flags |= 0x4000, the
thread test), and calls String's operator= (12ec0 / 12f10), AudioManager::Pause, QueuePlayMusic / IfIdle and
ReleaseSound2D (88d90 / 88df0 / 89130) and DuelOptions' destructor (a610) out of line, where our headers have them
the other way round. Those helpers are other lanes' (audio, render, core, duel); move them only with their owners.

### What the pages are

- **Career page** (pause menu page 3): wealth / land / wealth points, the four nations' ranks (insignia per rank
  from CreateRankModel, a letter of marque, or the bounty in gold icons), pirates defeated and treasures found,
  the lost relatives' and lost cities' quests (the map pieces "smallMap_UL/UR/LR/LL.dds"), the best romance, the
  villains (Montalban). Each icon is a click region (ids: 4 Montalban, 5..8 relatives, 9..17 pirates, 18..26
  treasures, 27 romance, 28..31 lost cities, 199 - 10 * nation - rank for ranks); a click replays the scene. The
  replays rebuild the duel stage the way duel/Duel.cpp does and call FUN_00425ad0 (the duel's win scene).
- **Fleet page** (page 2, `editable` = the menu's filesEnabled): per ship the make-flagship / abandon / rename
  buttons (pause menu ids 15 + 3 * ship), selection by mouse row or Up / Down, abandon asks first; "Specialists".
- **Log page** (page 4): the log entries of the shown types, scrolled ("LogScroller"); the fame icon and the pleased
  nations' flags beside an entry, with tooltips; "International Relations" (pairs at war or with a treaty). With
  backdrop 0 it forwards to ShowLogbookPage (ShowMap's use).
- **GetFamePoints**: the sum the HUD and the career page show.

### Header changes outside my own

- ui/HallOfFame.h (u037, provisional): FUN_00456b20 -> `SceneModel* CreateRankModel(int rank)`, FUN_00457100 ->
  `String GetDaughterIconPath(int city)` (names rows in u028.tsv).
- game/GameGlobals.h: `g_mapPieceCorners[4]` (3270ac), `g_skyDomeHeight` (3255f8, 550.0f), `g_pirateFlagIcons[9]`
  (4d5798), `g_mapIcon` (4d4058).
- game/GameTypes.h: eTopPirateFlags TPF_DuelAtSunset 8, TPF_DuelAtNight 0x10, TPF_DeckAtSunset 0x40,
  TPF_DeckAtNight 0x80 (provisional).
- audio/AudioManager.h: inline `int GetScene() const` (the current audio scene, -1 for none).
- core/String.h: inline `Right(count)` (Mid(Length() - count, count); the log page inlines it).
- game/EventLog.h / .cpp: ShowLogbookPage takes `const char*`.
- render/Sky.h: FUN_004d9af0 takes `(UnkSkyDome*, float)`. town/TownScene.h: FUN_00488df0's a4 / a5 were ints (the
  audio lane has since moved both to audio/GameAudio.h as QueuePlayMusic / QueuePlayMusicIfIdle).
- Meanwhile other workers renamed the town audio helpers (GameAudio.h), WordWrap / WordWrapToThreeLines /
  TruncateTextToWidth (core/TextWrap.h), FUN_004af680 -> LoadCharacterModel, g_bUnkSceneLightsAttached ->
  g_bUpdateEffects: my files follow. LoadCharacterModel, StopPreparedMusic, Start/StopSailingSounds, FAnimation's
  Play and FxScrollbar's ctor still lack names rows on their owners' side, so the gate lists them as differences.
- buildcheck: ui/HallOfFame.h, CareerScreen.h, FleetStatusScreen.h, LogScreen.h, StatusScreenSmall.h clean;
  game/EventLog.h and render/Sky.h fail only in CityQueries.cpp, MonthlyUpdate.cpp, SailingLoop.cpp, CrewModels.cpp
  on names other workers are changing now (FUN_004a2c20, FUN_004a2d50, g_unkPortEntryTable, g_bUnkSceneLightsAttached).

### Forwarders left

- ui/CareerScreen.h `FUN_0043ffc0`, ui/FleetStatusScreen.h `FUN_0043e550`, ui/LogScreen.h `FUN_0043cde0`: for
  menu/PauseMenu.cpp (and ui/MapScreen.cpp for the log), in progress / another lane's.

### Bugs and oddities

None fixed. Left alone (NOTES 2026-11-13, screens lane): the career page leaves on a click on a rank below 2
(unreachable); its pirate and treasure replays read the hovered region, not the input; the career page recomputes
the wealth points per city (same result); a dead morale computation; the fleet page's 'r' key does not rename the
flagship; the log page's sixth argument is never read. The career page tests the audio scene for 3 (AS_DuelDeck0)
and then stops and restarts the *sailing* sounds: the scene enum or the reading is off (provisional row).

### Names unsure

TPF_* above, g_mapIcon, the career page's `inDuelScene`: rows in checks/provisional_names.tsv. The file names are
the plan's: ui/StatusScreenSmall holds only GetFamePoints (a "game/FamePoints" would fit; renaming breaks
sailing/OverworldHud.cpp's include, left), ui/FleetStatusScreen is the fleet page.

### Next in this lane

u038 RetirementScreen (57190, 11.7 KB, one function): it has the career page's callee list almost exactly (the same
replays, CreateRankModel, GetDaughterIconPath, GetFamePoints): write it beside ui/CareerScreen.cpp as a model.
Then u037 HallOfFame (9 functions; CreateRankModel 56b20 and GetDaughterIconPath 57100 are already declared and
named there).

## u038 ui/RetirementScreen, then u037 ui/HallOfFame (+ the lane's loose ends), 2026-11-13

State: u038 1 function written whole: open 1 (inlining only). u037 9 functions: match 5, inlined 2, open 1
(inlining only), not written 1 (ShowCredits).

| rva | function | file | verdict |
|---|---|---|---|
| 57190 | ShowRetirementScreen | ui/RetirementScreen.cpp | open: inlining only (below) |
| 544e0 | ComputeChampionRecord(record) | ui/HallOfFame.cpp | match |
| 547d0 | AddChampion(record, name) | ui/HallOfFame.cpp | inlined (String's Clear) |
| 54a30 | ClearChampions | ui/HallOfFame.cpp | inlined (String's Clear) |
| 54af0 | ShowHallOfChampions | ui/HallOfFame.cpp | open: the original calls String's operator= (12f10) and inlines String(const char*); the rest are the optimiser's constants (input - 27 against 0x1ee, the button regions' LEAs) |
| 55ca0 | ShowCredits | - | not written (below) |
| 56990 | GetRetirementPortraitPath(job) | ui/HallOfFame.cpp | match |
| 56b20 | CreateRankModel(rank) | ui/HallOfFame.cpp | match |
| 56dd0 | FormatRetirementText(record) | ui/HallOfFame.cpp | match |
| 57100 | GetDaughterIconPath(city) | ui/HallOfFame.cpp | match |

ShowRetirementScreen differs where the original inlines LoadMenuFonts (the FFont ctor, its globals 31779c..3177a8,
8cad20), TurnOffWorldLights (in PushWorldLightsOff), AudioManager::PopScene, and calls QueuePlayMusic, String's
operator= and ~DuelOptions out of line; and in loop shapes (pointer-walked icon arrays, 0x21c - input for the dig's
gold). Calls in order, branches and constants otherwise agree.

### What the code showed

- **ChampionRecord** (ui/HallOfFame.h), the 44-byte record champ.ion keeps ten of with their names (stringp): fame,
  wealth / rank / pirate / treasure / romance / quest points, the profession (0..18, @QUAYLE: fame * 3 / 2 counted off
  in steps 1, 2, 3, ...), the romance city, the city retired in (g_lastCityVisited), the difficulty.
- **The retirement screen** (DivideLoot's retirement): see NOTES 2026-11-13 (screens lane, u038). Its click regions
  are by nation (0..3) and by top pirate (8 + pirate, 17 + pirate), unlike the career page's by place in the list.
- **The career page's "duel scene" test is the last loaded sound context == SC_Sailing** (NOTES): the reading was
  off, not the enum. AudioManager::GetScene is GetLastLoadedContext; the page's flag is `atSea`.
- The hall of champions screen loads the menu fonts one by one (LoadMenuFont in a loop) and frees them on leaving;
  "Clear Entries" asks with a message box and calls ClearChampions. The hover texts are the headings' two-line names
  put on one line.

### Edges, files

- u037's range is the hall of champions, the retirement record and text, and the credits (55ca0): ShowCredits sits in
  the same object; it stays in ui/HallOfFame until it is written and its own home is clear.
- **GetFamePoints moved to ui/CareerScreen** (3fd70 sits right before the career page, 3ffc0; same object by
  adjacency): ui/StatusScreenSmall.cpp deleted, its claim in checks/claims/CareerScreen.tsv, units.tsv u027 ->
  ui/CareerScreen. ui/StatusScreenSmall.h is a forwarding include for sailing/SailingLoop.cpp (TODO(handoff)).

### Header changes outside my own

- audio/AudioManager.h: `GetScene()` -> `GetLastLoadedContext()` (m_loadedContexts.back()).
- game/GameGlobals.h: `g_famePointsFrame` (4d38d8, famepointsframe.dds).
- game/SaveGame.h / .cpp: LoadChampions / SaveChampions take `const char*`.
- scene/PirateCaptainEncounter.h: dropped its TOP_PIRATE_COUNT (someone added the same to game/GameTypes.h; every
  file including both failed).
- ui/LogScreen.h, ui/CareerScreen.h, ui/FleetStatusScreen.h: forwarders FUN_0043cde0 / FUN_0043ffc0 / FUN_0043e550
  dropped; menu/PauseMenu.cpp and ui/MapScreen.cpp call ShowLogScreen / ShowFleetScreen. CareerScreen.cpp uses the
  current names (PlayDuelVictory, SetTimeOfDay, SkyDome members, PlayWeddingScene / PlayLostCityScene,
  AttachEffectToDummies / RemoveEffectFromDummies).
- buildcheck: ui/CareerScreen.h, ui/StatusScreenSmall.h, ui/LogScreen.h, ui/FleetStatusScreen.h, ui/RetirementScreen.h,
  ui/HallOfFame.h, game/SaveGame.h, audio/AudioManager.h, scene/PirateCaptainEncounter.h: the only failures are
  terrain/FLandscape.h's missing render/ShadowProjector.h (another lane, in flight).

### Forwarders left

- ui/RetirementScreen.h `FUN_00457190` for town/TownMenu.cpp (town lane in progress).
- ui/StatusScreenSmall.h (the whole header) for sailing/SailingLoop.cpp.
- RetirementScreen and CareerScreen pass `(MessageBoxSceneFn)DrawTownScene` (as the messagebox lane wrote it):
  DrawTownScene returns an unsigned int nobody reads; scene/TownInterior should make it void.

### Bugs

Fixed under PIRATES_BUGFIX (NOTES 2026-11-13, screens lane u038): the career page's pirate and treasure replays take
the region under the cursor instead of the click's (and read g_topPirates[10] with none under it); the fleet page's
'r' key skips the flagship. Both change play (the second visibly). Settled: the log page's sixth argument is read by
neither function. Left: the retirement screen's dead `input != ' '`; a rank click without a rank stays on the
retirement screen where the career page leaves (both as in the original).

### Names unsure

ShowCredits (strings only, provisional row); ChampionRecord's field names are from the hall's headings ("Total
Score", "Gold Plundered", "Rank Gained", "Pirates Retired", "Treasures Found", "Romances Acquired", "Career
Entered", "Name & Difficulty").

### Next in this lane

ShowCredits (55ca0, 3302 bytes, 970 asm lines): sets a cursor (decompiler: LoadCursorA(0, IDC_WAIT) when
g_hInstance is 0; check the listing), stops the music, posts a PlayMusic command (type 0x10, built on the stack, when
the queue is not disabled), reads the credits from a .txt
(string helpers f1840 / f18c0 / f1930 / f31c0, strchr, _stricmp against the font names "capt kidd 30pt",
"capt kidd 48pt", "piratesHand", "signupfont_48pt", new FFont 108120 / 108670 / 108340), draws on pauseMenuBG.dds
with PediaAlpha2.dds and "meow.tga", and uses u039's 59f80 / 5a050 and FFont 1096b0. Read it end to end first.

## u037 ShowCredits (+ loose ends), 2026-11-13

State: u037 complete: 10 functions, match 5, inlined 2, open 3 (inlining only), not written 0.

| rva | function | file | verdict |
|---|---|---|---|
| 55ca0 | ShowCredits | ui/HallOfFame.cpp | open: inlining only (the original inlines AudioManager::PlayMusic, the closing QueueStopAllMusic, LoadMenuFonts twice of three times, String::Delete) |

### What the code showed

- Credits<_LANG>.txt (g_struct1.GetLanguageCode()) read with ReadTextAssetLines. A line may start with
  `|size;font;red;green;blue|`: cut off the line and read from the front as far as it goes (default size 67, the default
  font, white). Fonts: "capt kidd 30pt" / "capt kidd 48pt" / "piratesHand" are g_fonts[0..2] (LoadMenuFonts once,
  FreeMenuFonts at the end); "signupfont_48pt" is a FFont of its own loaded on first use. Colour is
  `((0xffffff00 | r) << 8 | g) << 8 | b`.
- Screen 0x700; the text rises one unit every 16 ms from h - h/8, drawn centred while above h - h/8, then meow.tga
  after the last line, with PediaAlpha2.dds as a frame on top; ends on any input, quitting, or when the picture has
  risen to h/8. The credits music is script 1 (posted through AudioManager::PlayMusic directly, not
  QueuePlayMusic's initialised test).
- **Nothing in the image calls it or holds its address** (facts: no call, no data reference). Dead in the shipped game,
  or reached in a way the facts do not show.

### Header changes

- game/ShipSpawn.h: WaitCursor::Show() (the wait cursor again after Restore; the credits free their fonts under it).
- game/GameTypes.h: TPF_DuelAtSunset / TPF_DuelAtNight aliases removed; duel/Duel.h: DuelOptions' `unk20` union
  member removed (`int pirateEnding` alone). ui/RetirementScreen.cpp updated to TPF_PirateEnding2/3, pirateEnding,
  s_retirePirateEnding3. provisional_names row trimmed to TPF_DeckAt*; ShowCredits' provisional row removed (body
  confirms it).
- ui/HallOfFame.cpp calls LoadInterfaceTexture (no longer includes scene/TownScenery.h).
- buildcheck game/GameTypes.h: 153 files, the only failures are AudioManager.cpp (MakeSoundFileName) and
  ShipShaders.cpp (SetCameraNearFar), other lanes' work in progress.

### Loose ends skipped (files in progress)

- DrawTownScene void + the MessageBoxSceneFn casts: scene/TownInterior.cpp is the scene lane's (u035 in progress), and
  the casts are in the town lane's files (u005 in progress); CareerScreen / RetirementScreen keep their casts until
  DrawTownScene changes.
- ui/RetirementScreen.h `FUN_00457190` (town/TownMenu.cpp, town lane in progress).
- ui/StatusScreenSmall.h forwarding include (sailing/SailingLoop.cpp, sailing lane in progress).

### Next in this lane

Nothing is left unwritten. The three forwarders above go when their lanes finish.
