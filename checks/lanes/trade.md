# Lane: trade (handoff)

The trade screen (the merchant's table and the loot of a prize) and, next, the shipwright. Both are reached from
town/TownMenu (VisitMerchant, VisitShipwright) and the loot screen also from game/GameState (ShowCapturedLootScreen).

## u099 `src/town/TradeScreen` + dfec0..e08cf of u100 (2026-11-13, wave 3)

**State:** 22 functions claimed: 0 identical / 16 match / 0 inlined / 6 open / 0 not written. At my last gate run
eight more show open only on `-UnkPlaySound1 -FUN_004889c0 -FUN_00488fc0 -FUN_004890c0 +QueuePlaySound2D
+QueuePlayOrResume2D +QueueStopSound2D +ForgetSound2D`: the audio rename (audio/GameAudio.h, applied to this file by
its worker) has no names rows yet. They return to match when it does. The FInterface rows have landed (Open's
`+0FInterface` is gone).

Open, each read through:
- `Run` (dd8f0): the constants are encodings of the same values (`add eax, -0x1e` vs `sub`, `-0xb`, `-5`, the copper
  bit's `and al, bl`); the original inlines CanBuy (tooltip, mouse buy) and Buy (take all), ours calls them; the
  FxText virtuals are +0xc4 / +0x9c in ours against +0xc8 / +0xa0 (the added scene-object virtual: FxWidget's slots
  are one too low in our headers, docs/engine_changes.md). Same calls, order and stores.
- `Open` (dd0c0): `-FUN_00502460 +0FInterface`, `-PTR_008cac40 +?g_pInterface`: u114's in-progress rename of
  FxWidgetLibrary to FInterface has no names rows yet. AttachChild +0x6c vs +0x70 (the added virtual).
- `Close` (dd5d0): the same g_pInterface names row.
- `SetKeepPrize` (e00d0): the original inlines FxCheckBox::SetChecked (`-FUN_00506040 +FUN_00506cd0`); its body is
  in ui/FxCheckBox.cpp (ui lane, in progress). Move it into the class (it is three lines) when that file is free.
- `DumpCargoToFit` (e0700): the original inlines Sell for four goods and calls it once for food / cannons (one call
  site shared); cl inlines all six.
- `CreateTradeButton` (dd760): `new FxButton` is 0x294 in ours, 0x290 in the original (see FxButton below).

**Edges:** u099 dcdb0..de1e0 + 1cde = 10 functions; u100's dfec0..e08cf (12) are the same screen's (the render lane
found this). dcdb0 is the listener's OnEvent (vtable 70f1bc slot 1). e0390 `GetShipHudModelPose` is defined here
(its first caller; also the shipwright's and quest/VillainQuests'), declared in render/Wake.h because
quest/VillainQuests.cpp includes that and is in progress: move the declaration to town/TradeScreen.h when the quest
lane is free. checks/units.tsv should say dfec0..e08cf is town/TradeScreen.

**What it is:** `TradeScreen` (0xe8, the IDA database's `shopData`, now gone from game/GameTypes.h): new'ed by the
callers, the constructor opens and runs it, the destructor closes it. Merchant mode draws the leader scene
(FUN_00486990 / FUN_004874e0 / FUN_00487850); loot mode the plunder scene by the time of day (+3 for a rich prize),
counts the loot's gold onto a pile, and offers the prize ship (keep / sink check boxes, crew needed, damage,
upgrades). Rows: 1..6 goods, 12..17 their icons, 18 sell all, 19 take all, 20 keep, 21 sink, 22 exit.

**Header and tree changes outside town/TradeScreen.h:**
- `game/GameTypes.h`: `struct shopData` removed (the class is TradeScreen). `typedef TradeScreen shopData` and
  forwarders `FUN_004dcf20` (placement new) / `FUN_004dd090` (destructor call) stay in town/TradeScreen.h,
  TODO(handoff), for town/TownMenu.cpp (VisitMerchant: write `delete new TradeScreen(false, cityIndex, TM_Merchant,
  g_curCityStock, g_curCityPrices, -1)`). game/GameState.cpp's ShowCapturedLootScreen updated.
- `game/GameGlobals.h`: g_unkLeaderSceneQueuedAnim (4be9c4), g_bLeaderSceneIsMission (4be9ce),
  g_bLeaderSceneIsVillage (4be9cf), g_unkTradeCoinSound (4c822c).
- `ui/FxText.h`: merged with u114's declaration (raced): the constructor, SetText (slot 50), SetColor, members.
  terrain/FLandscapeCells.h: FUN_00514090 / FUN_00514260 / FUN_00514430 replaced by a pointer to it.
- `ui/FFont.h`: `char* m_path` at +0 (FUN_005082d0 compares it); another worker then added m_scale around it.
- `render/Wake.h`: GetShipHudModelPose returns void.
- `pirates.vcxproj`: `src\town\TradeScreen.cpp`.
- It includes battle/ShipBattleCore.h for `PlunderSceneLight` (the same helper is a static in scene/PlunderScene.cpp):
  it belongs in scene/PlunderScene.h; move it there when the battle and scene lanes are free.

**FxButton is 0x290:** the pause menu's buttons (b1840, `new(0x294)`) are a subclass with `m_enabled` at +0x290 whose
vtable the linker folded into FxButton's; ui/FxWidgets.h puts m_enabled in FxButton. For the ui / menu lanes.

**Engine / library code in the range:** none. The listener's vtable slot 0 (4b9780) is a shared deleting destructor.

**Bugs fixed (PIRATES_BUGFIX, NOTES 2026-11-13 "the trade screen"):** Draw's highlight widths for Take All (reads
"Keep her"'s, uninitialised without a prize) and Sink her; NextRow sends the cursor to the missing sink box without
a prize (Enter there dereferences NULL); IsFleetSpeedReduced uses the prize's type for every ship's capacity.
**Left alone:** the missing comma in the button-name table; IsFleetSpeedReduced's dead redistribution loop (wrong
index) and its `extra =` instead of `+=`; DumpCargoToFit's unbounded loop (not reachable with loot prices of 0);
sell-all counting goods only when the luxuries' price is set; the loot gold awarded from the caller's stock[0] but
copied back from m_stock[0]. Nothing here touches the monthly shop stock "third".

**Names unsure:** checks/provisional_names.tsv (g_unkLeaderSceneQueuedAnim, g_unkTradeCoinSound,
IsFleetSpeedReduced, TM_Unk*, FxText's unknowns); names rows in checks/names/u099.tsv (also for u100's range).

**Next in this lane:** u096 `town/Shipwright` (not started): InteractWithShipwright d6600 + d8090..d93f0, with the
shipwright object's constructor / destructor d5a50 / d5b90 and d5910 from u095's range (VisitShipwrightCore is
declared in render/ShipShaders.h for TownMenu.cpp). It calls GetShipHudModelPose. `build/prep/u099/disasm_u099.py
rva:len` dumps exact byte ranges with capstone; `dumpdata.py p:|w:|d:rva:n` dumps pointer / word / double tables.

## u096 `src/town/Shipwright` + d5910..d65ff of u095 (2026-11-13, wave 3)

**State:** 21 functions claimed: 0 identical / 12 match / 4 inlined / 5 open / 0 not written.

Inlined (done): `Close` (d6330; ReleaseSound2D out of line in ours), `ShipwrightListener::OnEvent` (d5910), `Select`
(d84c0), `SelectShip` (d8570): the original inlines PlayMenuSound(3 / 4 / 5) to its QueuePlay... call.

Open, each read through:
- `Run` (d6600, 6.7 KB): every call of the original in order; the differences are PlayMenuSound and
  SceneModel::SetCopperPlating, inlined in the original (`-UnkPlaySound1 -FUN_004889c0 -FUN_004bc5c0`), and the click
  regions' bottoms written as top + n where the original adds 42 to the top.
- `Open` (d5bd0): the original inlines CreateCrewModel (calls CreateShipwrightModel 82560 itself, reads the pirate
  nation flag 725fdc), LoadMenuFonts, SetCopperPlating and FUN_0045a120; ours calls them.
- `MoveSelectionDown` / `MoveSelectionUp` (d8090 / d8270): the original inlines Select (with PlayMenuSound(5)) in
  some branches and calls it (d84c0) in others; cl inlines it in all.
- `DrawShipwrightScene` (d9040): the original inlines SafeGetAxisAlignedDistance (core/Angles.h, out of line) twice of
  four; -200 / -125 are `add` of a negative there, `sub` here.

**What it is:** `Shipwright` (0x64, the IDA database's `shipwright`, removed from game/GameTypes.h), new'ed by
VisitShipwright; the constructor (was VisitShipwrightCore) makes the listener, widget manager and FInterface, opens
the scene (Open), runs the loop (Run, was InteractWithShipwright) and frees the three; the destructor closes the
scene. +0xc the selected action (eShipwrightAction: 0 repair, 1 sell, 2 upgrade = click regions 0..2 and keys 0x200
+ n), +0x10 the city's upgrade bit, +0x15 the sea was shown, +0x18 / +0x1c the time of day and g_unkSceneTriple
saved, +0x28 / +0x2c widgets / listener, +0x30 twelve FxButtons (0..2 the actions, 3..10 a ship button per fleet
slot, 11 an exit button placed off screen), +0x60 the shown ship's clone. +0, +4, +0x14 are never touched. The yard's
models and the fleet's are file statics (4ea014: 8, 4ea034: 5), with the shown slot (3263c0, was g_unkShipIndex in
GameGlobals.h, used by nothing else), the player's animation (4cac48 / 4c) and the fleet's scroll (4cac50 / 54).

**Edges:** u096 is d6600..d941b; u095's d5910..d65ff is the same class (d65b4 is Close's tail, not a function).
checks/units.tsv should say d5910..d65ff of u095 is town/Shipwright. u095's d5860 / d58b0 (the screenshot writer)
stay render/ShipShaders'.

**Header and tree changes outside town/Shipwright.h:**
- town/TownMenu.cpp: VisitMerchant `delete new TradeScreen(...)`, VisitShipwright `delete new Shipwright(...)`;
  includes town/Shipwright.h. The forwarders `shopData` / FUN_004dcf20 / FUN_004dd090 are gone from
  town/TradeScreen.h; VisitShipwrightCore / FUN_004d5b90 from render/ShipShaders.h; `struct shipwright` from
  game/GameTypes.h; `g_unkShipIndex` from game/GameGlobals.h.
- ui/FxWidgets.h: a second FxButton constructor with a scale (the shipwright's buttons pass the FxWidget scale).
  FxButton is 0x290 again (the ui lane took m_enabled out): UpdateButtons' `new(0x290)` agrees.
- ui/MessageBox.h: town/TradeScreen.cpp calls DrawContinueButton now (dropped from the FUN_0042fee0 TODO list).
- checks/names/u096.tsv also has rows for render/ModelNodes' GetNodePosition / AttachEffectToDummies /
  RemoveEffectFromDummies (c1000 / c1080 / c1150): that rename landed without rows while I worked.
- buildcheck town/Shipwright.h, town/TradeScreen.h, render/ShipShaders.h, ui/FxWidgets.h, ui/MessageBox.h: the
  failures are other lanes' work in flight (MusicCue redefined in audio/Sound.h, FxWidgetLibrary removed, Duel,
  GameState's ShowMessageBox casts, ShipShaders.cpp's SetCameraNearFar), none from these changes.

**Trade screen (u099) rerun:** Buy, Sell, NextRow, PreviousRow, Draw, Open, OnEvent, SetKeepPrize and
CreateTradeButton are match (20 of 22). Open: DumpCargoToFit (as before) and Run, now also because input/Input.h's
GetInput became inline while the original calls it out of line here (`-GetInputWithMap1`, 2e440).

**Bugs fixed (PIRATES_BUGFIX, NOTES 2026-11-13 "trade lane, u096"):** the repair gives the fleet model g_ships[8]'s
damage (visible: the repaired ship shows another ship's damage until the screen is reopened); SelectShip tests the
action buttons' slot for the ship button it uses; UpdateButtons deletes a button through its smart pointer while it
is attached. None changes play. **Left alone:** the exit button placed with button 10's place scaled twice; the
listener's Enter comparing with `ship + button - 3`; the `>` / `>=` gold tests; the repair quad's offset.

**Engine / library code in the range:** none. The listener's vtable 70e9bc slot 0 is the shared deleting destructor
(b9780).

**Names unsure:** checks/provisional_names.tsv (m_unk0 / 4 / 14, the SPA_ animation names, UpdateButtons,
GetShipwrightButtonPlace, DrawShipwrightScene, the scroll statics).

**Next in this lane:** the lane is done but for loose ends: `PlunderSceneLight` still comes from
battle/ShipBattleCore.h (the scene lane is in progress; it belongs in scene/PlunderScene.h, which also has the
float-as-int UnkSceneTriple initialiser noted in NOTES); GetShipHudModelPose's declaration moves from render/Wake.h to
town/TradeScreen.h when the quest lane is free. `build/prep/u096/lookup.py rva...` prints a callee's names rows and
where src/ declares it.
