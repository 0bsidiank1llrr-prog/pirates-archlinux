#include "ui/StatusScreen.h"

#include "audio/AudioScripts.h"
#include "audio/GameAudio.h"
#include "core/String.h"
#include "core/TextFormat.h"
#include "core/TextWrap.h"
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "input/Input.h"
#include "menu/PauseMenu.h"
#include "render/HudDraw.h"
#include "render/SceneModel.h"
#include "ui/FxWidgets.h"
#include "ui/MessageBox.h"
#ifdef PIRATES_MODERN
#include "ui/PadLegend.h"
#endif
#ifdef PIRATES_MODERN
#include "ui/PadLegend.h"
#endif

// Special items listed at once; with more, the page gets a scrollbar.
static const int s_statusVisibleItems = 5;
static const int s_statusStartingAge = 18;
// @ERAS takes the era as (start year - 1600) / 20.
static const int s_statusEraYearOrigin = 1600;
static const int s_statusYearsPerEra = 20;
// Food lasts (stock * 10 + loose tenths) / ((crew + 1) / 2) months, (crew + 1) / 3 eating with a cooper aboard;
// this many with no one eating.
static const int s_statusMonthsWithoutEaters = 12;
static const int s_statusDescriptionWidth = 350;
static const unsigned int s_statusTextColour = 0xffffffff;

// GetPauseMenuInput: a tab was clicked; and the "Menu" input map's keys (characters as they are, other keys as
// 0x100 + the virtual key).

void ShowStatusScreen()
{
    // [0][item]: the item's model, [1][item]: its second kind's; made when first shown.
    SceneModelPtr itemModels[2][SPECIAL_ITEM_COUNT];
    bool done = false;
    int itemCount = 0;
    for (int item = 0; item < SPECIAL_ITEM_COUNT; ++item) {
        itemCount += g_player.specialItems[item] != 0;
    }
    NiPointer<FxScrollbar> scroller;
    if (itemCount > s_statusVisibleItems) {
        scroller = new FxScrollbar("StatusScroller", "ScrollBarTile.tga", "ScrollBarThumb.nif", "ScrollBarUP.nif",
                                   "ScrollBarDOWN.nif", 880.0f, 428.0f, -10.0f, 360.0f, 16.0f, -1.0f, 0, true);
        FxWidgetManager* widgets = g_pPauseMenu->m_widgets;
        widgets->AddWidget(scroller);
        widgets->m_root->AttachChild(scroller, true);
        scroller->UpdateProperties();
        scroller->Update(0.0f);
        scroller->SetStepCount(itemCount - s_statusVisibleItems);
        scroller->SetStep(0);
    }

    int first = 0;
#ifdef PIRATES_MODERN
    DismissKeys dismiss;
    // The pad's legend, over the page's (menu/PauseMenu.cpp): the scrolling only when the special items take more
    // than the page.
    PadLegendScope legend(scroller ? "<DPADUP> <DPADDOWN> Scroll   <B> Resume"
                                   : "<B> Resume");
#endif
    do {
        if (g_bQuitting) {
            done = true;
        }
        DrawPauseMenuBackdrop(g_pPauseMenu, false);
        g_clickRegionCount = 0;
        if (scroller) {
            bool scrolled = false;
            if (g_zoomLevel > 0) {
                if (first < itemCount - s_statusVisibleItems) {
                    ++first;
                    scrolled = true;
                    QueuePlayOrResume2D(&g_menuHighlightSound, S2D_Generic_IFMouseOver, -1, -1, -1, -1.0f, -1);
                }
            } else if (g_zoomLevel < 0 && first != 0) {
                --first;
                scrolled = true;
                QueuePlayOrResume2D(&g_menuHighlightSound, S2D_Generic_IFMouseOver, -1, -1, -1, -1.0f, -1);
            }
            g_zoomLevel = 0;
            if (!scrolled) {
                first = scroller->GetStep();
            }
            scroller->SetStep(first);
        }

        g_textFormatter.SetText("The Illustrious Captain @PCNAME", g_playerName);
        g_hudTextSize = 100;
        DrawHudText(g_fonts[MENU_FONT_HEADING], g_strBuffer, g_infoColumnX[0], g_infoRowY[1] - 30, g_hudTextSize,
                    s_statusTextColour, HUD_ALIGN_LEFT, -1, 0);
        g_textFormatter.SetText("You started your career in @ERAS as @ANATIONALITY captain. ",
                          (g_eraStartYear - s_statusEraYearOrigin) / s_statusYearsPerEra, g_player.allegiance);
        g_textFormatter.AppendText("You are currently @ADIFFICULTY captain with @SPECIALSKILL. ", g_difficulty,
                             g_playerSkill);
        g_textFormatter.AppendText("You are now @NUM years old and in @HEALTH health. ",
                             g_elapsedYears + s_statusStartingAge, GetAgeLevel());
        if (g_player.monthsAtSea > 1) {
            g_textFormatter.AppendText("You've been at sea for @NUM months. ", g_player.monthsAtSea);
        }
        g_textFormatter.AppendText("Your crew of @NUM is @HAPPY.", g_player.crew, GetCrewHappiness());
        WordWrap(100, 0);
        DrawHudText(NULL, g_strBuffer, g_infoColumnX[0], g_infoRowY[1], 67, s_statusTextColour, HUD_ALIGN_LEFT, -1,
                    0);

        int x = g_infoColumnX[0];
        int y = g_infoRowY[2];
        g_textFormatter.SetText("Fleet stores");
        g_hudTextSize = 80;
        DrawHudText(NULL, g_strBuffer, x, y - 2, g_hudTextSize, s_statusTextColour, HUD_ALIGN_LEFT, -1, 0);
        y += 29;
        for (int good = 0; good < GOOD_TYPE_COUNT; ++good) {
            g_textFormatter.SetText("@ITEM: @NUM", good, g_player.stock[good]);
            g_hudTextSize = 80;
            DrawHudText(NULL, g_strBuffer, x + 64, y, g_hudTextSize, s_statusTextColour, HUD_ALIGN_LEFT, -1,
                        0);
            DrawHudModel(&g_goodIcons[good], 89, y + 9, 48.0f, 0.0f);
            if (good == GT_Food) {
                int eaters = (g_player.crew + 1) / (((g_player.specialists & SP_Cooper) | 8) >> 2);
                int months = eaters != 0 ? (g_nFoodTenthTonsExtra + g_player.stock[GT_Food] * 10) / eaters
                                         : s_statusMonthsWithoutEaters;
                g_textFormatter.SetText("(@NUM months)", months);
                g_hudTextSize = 50;
                DrawHudText(NULL, g_strBuffer, x + 64, y + 16, g_hudTextSize, s_statusTextColour,
                            HUD_ALIGN_LEFT, -1, 0);
            }
            y += 32;
            if (good == GT_Gold) {
                y += 4;
            }
        }

        x = g_infoColumnX[1];
        y = g_infoRowY[2];
        WordWrap(40, 0);
        g_textFormatter.SetText("Special items");
        g_hudTextSize = 80;
        DrawHudText(NULL, g_strBuffer, x + 12, y - 2, g_hudTextSize, s_statusTextColour, HUD_ALIGN_LEFT, -1,
                    0);
        y += 29;
        // An item counts once for each kind the player has (1: the first, 2 and up: the second); the first `first`
        // of those are scrolled away.
        int shown = 0;
        int listed = 0;
        for (int item = 0; item < SPECIAL_ITEM_COUNT; ++item) {
            if (shown >= s_statusVisibleItems || shown >= itemCount) {
                continue;
            }
            if (g_player.specialItems[item] == 1 && listed++ >= first) {
                g_textFormatter.SetText("@PROP1", item);
                g_hudTextSize = 80;
                DrawHudText(NULL, g_strBuffer, x + 70, y, g_hudTextSize, s_statusTextColour,
                            HUD_ALIGN_LEFT, -1, 0);
                y += 17;
                g_textFormatter.SetText("@PROP3", item);
                g_hudTextSize = 50;
                DrawHudText(NULL, g_strBuffer, x + 70, y, g_hudTextSize, s_statusTextColour,
                            HUD_ALIGN_WRAP | HUD_ALIGN_LEFT, s_statusDescriptionWidth, 0);
                itemModels[0][item] = CreateSpecialItemModel(item);
                DrawSceneModelScaled(itemModels[0][item], x + 45, y + 1, 17.0f);
                y += 29;
                ++shown;
            }
            if (g_player.specialItems[item] >= 2 && listed++ >= first && shown < s_statusVisibleItems) {
                g_textFormatter.SetText("@PROP2.\n ", item);
                String name(g_strBuffer);
                name.TrimEnd(".\n ");
                g_hudTextSize = 80;
                DrawHudText(NULL, name.m_chars, x + 70, y, g_hudTextSize, s_statusTextColour,
                            HUD_ALIGN_LEFT, -1, 0);
                y += 17;
                g_textFormatter.SetText("@PROP3", item);
                g_hudTextSize = 50;
                DrawHudText(NULL, g_strBuffer, x + 70, y, g_hudTextSize, s_statusTextColour,
                            HUD_ALIGN_WRAP | HUD_ALIGN_LEFT, s_statusDescriptionWidth, 0);
                itemModels[0][item] = CreateSpecialItemModel(item);
                DrawSceneModelScaled(itemModels[0][item], x + 18, y + 5, 12.0f);
                itemModels[1][item] = CreateSpecialItemModel(item + SPECIAL_ITEM_COUNT);
                DrawSceneModelScaled(itemModels[1][item], x + 45, y + 1, 20.0f);
                y += 29;
                ++shown;
            }
        }
        if (shown == 0) {
            g_textFormatter.SetText("none");
            g_hudTextSize = 80;
            DrawHudText(NULL, g_strBuffer, x + 62, y, g_hudTextSize, s_statusTextColour, HUD_ALIGN_LEFT, -1,
                        0);
        }

        int input = GetPauseMenuInput(g_pPauseMenu, false);
#ifdef PIRATES_MODERN
        // Enter (the message boxes' keys) leaves too; the original takes Escape, Space and the tabs.
        if (dismiss.Accepts(input)) {
            input = MI_Escape;
        }
#endif
        if (input == MI_PageChanged || input == MI_Escape || input == MI_Space) {
            done = true;
        }
        if (input == INPUT_KEY_VIRTUAL + VK_UP) {
            if (first != 0) {
                --first;
                scroller->SetStep(first);
                QueuePlayOrResume2D(&g_menuHighlightSound, S2D_Generic_IFMouseOver, -1, -1, -1, -1.0f, -1);
            }
        } else if (input == INPUT_KEY_VIRTUAL + VK_DOWN && first < itemCount - s_statusVisibleItems) {
            ++first;
            scroller->SetStep(first);
            QueuePlayOrResume2D(&g_menuHighlightSound, S2D_Generic_IFMouseOver, -1, -1, -1, -1.0f, -1);
        }
    } while (!done);

    if (scroller) {
        g_pPauseMenu->m_widgets->RemoveWidget(scroller);
        scroller->GetParent()->DetachChild(scroller);
    }
}
