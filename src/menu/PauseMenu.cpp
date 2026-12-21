#include "menu/PauseMenu.h"

#include <new>
#include <string.h>

#include "audio/AudioManager.h"
#include "audio/AudioScripts.h"
#include "audio/GameAudio.h"
#include "core/String.h"
#include "core/TextFormat.h"
#include "game/Challenge.h"
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "input/Input.h"
#include "menu/LoadSaveMenu.h"
#include "menu/OptionsMenu.h"
#include "pedia/Pedia.h"
#include "platform/WinMain.h"
#include "quest/TreasureMaps.h"
#include "render/FAnimation.h"
#include "render/FrameRender.h"
#include "render/HudDraw.h"
#include "render/InterfaceTexture.h"
#include "render/TimedEffects.h"
#include "render/Water.h"
#include "render/Widescreen.h"
#include "scene/PirateCaptainEncounter.h"
#include "town/TownGossip.h"
#include "ui/CareerScreen.h"
#include "ui/FFont.h"
#include "ui/FleetStatusScreen.h"
#include "ui/LogScreen.h"
#include "ui/MapScreen.h"
#include "ui/StatusScreen.h"
#include "game/CityQueries.h"
#ifdef PIRATES_MODERN
#include "ui/PadGlyphs.h"
#include "ui/PadLegend.h"
#endif

const char* g_menuFontFiles[MENU_FONT_COUNT] = {"capt kidd 30pt.fnt", "capt kidd 48pt.fnt", "piratesHand.fnt"};

// g_screenId while the menu is open: these bits of the screen it covers are cleared; the backdrop sets the other.
static const int s_pauseMenuScreenClear = SCREEN_DRAW_SKY | SCREEN_DRAW_TERRAIN | SCREEN_DRAW_WATER |
                                         SCREEN_DRAW_CANOPY | SCREEN_DRAW_TRAILS | SCREEN_DRAW_WAKES |
                                         SCREEN_DRAW_TIMED_EFFECTS;

// The tabs: a page's tab is centred at page * 90 - 30 in 1024 x 768 units, along the bottom; "ReturnToGame" one
// place right of the last. The treasure maps' tabs are a 2 x 2 block over the treasure maps tab. A tab's label is
// kept 5 units inside the 640 units of the interface.
static const int s_tabSpacing = 90;
static const int s_firstTabX = -30;
static const int s_tabY = 707;
static const int s_tabZ = -10;
static const int s_returnTabX = PMP_Files * s_tabSpacing + s_firstTabX + s_tabSpacing;
static const int s_mapTabLeft = 400;
static const int s_mapTabRight = 440;
static const int s_mapTabTop = 691;
static const int s_mapTabBottom = 723;
static const int s_mapTabZ = -20;
static const int s_tabLabelY = 460;
static const int s_tabLabelSize = 67;
static const int s_tabLabelMargin = 5;

// A page key starts the page this long after it was read (GetPauseMenuInput).
static const DWORD s_pageChangeDelayMs = 250;

static inline int TabX(int page)
{
    return page * s_tabSpacing + s_firstTabX;
}

#ifdef PIRATES_MODERN
// The pad's legend on a page (ui/PadLegend.h): what the page takes, then the tabs and the way out, which every page
// shares.
#define PAUSE_MENU_LEGEND_TABS "<B> Resume"
static const char* GetPauseMenuPageLegend(int page)
{
    // The status, log, treasure maps and map pages put their own over this one while they run (what they take
    // depends on what they show: a scroll, another map, the city list).
    switch (page) {
    case PMP_Fleet:
        return "<A> Orders   " PAUSE_MENU_LEGEND_TABS;
    case PMP_Player:
        return "<A> Select   " PAUSE_MENU_LEGEND_TABS;
    case PMP_Map:
        return "<LS> Scroll   <RS> Zoom   <X> Cities   <Y> Panel   " PAUSE_MENU_LEGEND_TABS;
    case PMP_Pedia:
        return "<A> Open   <X> <Y> Entries   " PAUSE_MENU_LEGEND_TABS;
    case PMP_TopTen:
        return "<DPAD> Columns   " PAUSE_MENU_LEGEND_TABS;
    case PMP_Options:
    case PMP_Files:
        return "<A> Select   " PAUSE_MENU_LEGEND_TABS;
    }
    return PAUSE_MENU_LEGEND_TABS;
}
#endif

// The scrollbar the mouse wheel moves (FXE_WheelUp / FXE_WheelDown): the pedia article's, when it has one.
static NiPointer<FxScrollbar> GetWheelScrollbar()
{
    return g_pedia.m_spScrollbar;
}

bool PauseMenuListener::OnEvent(FxWidget* widget, int event, int arg1, int arg2)
{
    PauseMenu* menu = g_pPauseMenu;
    int id = menu->FindButton(widget);
    if (id != -1) {
        PauseMenuButton* button = menu->m_buttons[id];
        bool isCurrent = id == menu->m_page;
        if (!button->m_enabled) {
            return true;
        }
        switch (event) {
        case FXE_Click:
            if (isCurrent) {
                QueuePlayOrResume2D(&g_menuRefusedSound, S2D_Generic_IFError, -1, -1, -1, -1.0f, -1);
                return true;
            }
            if (id < PAUSE_MENU_TAB_COUNT) {
                PauseMenuButton* previous = menu->GetButton(menu->m_page);
                menu->SetPage(id);
                previous->m_animation->Play(FXB_Normal, 1.0f, 0, 0, 1.0f);
                if (id == PMP_ReturnToGame) {
                    QueuePlaySound2D(S2D_Generic_IFContinue, -1, -1, -1, NULL, -1.0f, -1);
                } else {
                    QueuePlaySound2D(S2D_Generic_IFSelect, -1, -1, -1, NULL, -1.0f, -1);
                }
                return true;
            }
            if (id >= PAUSE_MENU_MAP_BUTTONS) {
                menu->m_treasureMap = id - PAUSE_MENU_MAP_BUTTONS;
                menu->SetPage(PMP_TreasureMaps);
                return true;
            }
            button->m_animation->StopAll();
            button->m_animation->m_queue.RemoveAll();
            button->m_animation->Play(FXB_Down, 0.2f, 0, 0, 1.0f);
            return true;
        case FXE_Press:
            button->m_animation->Play(FXB_Down, 1.0f, 0, 0, 1.0f);
            return true;
        case FXE_Enter:
            menu->m_hoveredButton = id;
            if (isCurrent) {
                return true;
            }
            button->m_animation->Play(FXB_Highlight, 1.0f, 0, 0, 1.0f);
            QueuePlayOrResume2D(&g_menuHighlightSound, S2D_Generic_IFMouseOver, -1, -1, -1, -1.0f, -1);
            if (id >= PAUSE_MENU_MAP_BUTTONS && id <= PAUSE_MENU_MAP_BUTTONS_END - 1) {
                g_pPauseMenu->m_buttons[PMP_TreasureMaps]->m_enabled = true;
                g_pPauseMenu->m_hoveredButton = PMP_TreasureMaps;
            }
            return true;
        case FXE_Leave:
            menu->m_hoveredButton = -1;
            if (isCurrent) {
                return true;
            }
            // fall through
        case FXE_Release:
            button->m_animation->Play(FXB_Normal, 1.0f, 0, 0, 1.0f);
            return true;
        case FXE_WheelUp:
            if (GetWheelScrollbar() != NULL && GetWheelScrollbar() == widget) {
                GetWheelScrollbar()->StepBack();
            }
            return true;
        case FXE_WheelDown:
            if (GetWheelScrollbar() != NULL && GetWheelScrollbar() == widget) {
                GetWheelScrollbar()->StepForward();
            }
            return true;
        }
        return true;
    }
    if (!widget->m_disabled) {
        if (event == FXE_Click) {
            if (strcmp(widget->GetRTTI()->GetName(), "FxCheckBox") == 0) {
                QueuePlaySound2D(S2D_Generic_IFCheckBoxClick, -1, -1, -1, NULL, -1.0f, -1);
            }
        } else if (event == FXE_WheelUp || event == FXE_WheelDown) {
            PlayMenuSound(MNS_MouseOver);
        }
    }
    return true;
}

PauseMenu::PauseMenu()
{
    m_treasureMap = 0;
    m_hoveredButton = -1;
    m_listener = new PauseMenuListener;
    m_widgets = new FxWidgetManager;
    g_fonts[MENU_FONT_HEADING] = NULL;
    g_fonts[MENU_FONT_TITLE] = NULL;
    g_fonts[MENU_FONT_HANDWRITING] = NULL;
    NiPointer<FxWidget> spRoot = m_widgets->m_root;
    spRoot->m_pListener = m_listener;
    memset(m_buttonShown, 0, sizeof(m_buttonShown));
}

PauseMenuButton* AddPauseMenuButton(PauseMenu* menu, int id, const char* name, const char* model, int x, int y, int z)
{
    if (id >= PAUSE_MENU_PAGE_BUTTONS && id < PAUSE_MENU_PAGE_BUTTONS_END) {
        x = x * DESIGN_WIDTH / LAYOUT_WIDTH;
        y = y * DESIGN_HEIGHT / LAYOUT_HEIGHT;
    }
    PauseMenuButton* button = new PauseMenuButton(name, model, (float)x, (float)y, (float)z);
    menu->m_buttons[id] = button;
    ShowPauseMenuButton(menu, id);
    if (id == menu->m_page) {
        button->m_animation->StopAll();
        button->m_animation->m_queue.RemoveAll();
        button->m_animation->Play(FXB_Down, 0.2f, 0, 0, 1.0f);
        button->m_animation->Queue(FXB_Down, 1.0f, 0, 0.0f, 1.0f);
    } else {
        button->m_animation->Play(FXB_Normal, 1.0f, 0, 0, 1.0f);
    }
    return button;
}

void RemovePauseMenuButton(PauseMenu* menu, int id)
{
    HidePauseMenuButton(menu, id);
    menu->m_buttons[id] = NULL;
}

void ShowPauseMenuButton(PauseMenu* menu, int id)
{
    PauseMenuButton* button = menu->m_buttons[id];
    if (button != NULL && !menu->m_buttonShown[id]) {
        FxWidgetManager* widgets = menu->m_widgets;
        widgets->AddWidget(button);
        widgets->m_root->AttachChild(button, true);
        button->UpdateProperties();
        button->Update(0.0f, true);
        menu->m_buttonShown[id] = true;
    }
}

void PauseMenu::Open(bool filesEnabled, bool playerEnabled, bool pauseAudio)
{
    if (g_pScreenFlash != NULL) {
        g_pScreenFlash->elapsed = g_pScreenFlash->duration;
    }
    FlushInput();
    g_mouseButtons = 0;
    g_clickButton = 0;
    if (m_open) {
        return;
    }
    m_playerEnabled = playerEnabled;
    if (pauseAudio) {
        m_pausedGame = (g_gameFlags & GF_Paused) == 0;
        g_gameFlags |= GF_Paused;
        g_audioManager.Pause(true, true);
    } else {
        m_pausedGame = false;
    }
    QueuePlaySound2D(S2D_Generic_IFSelect, -1, -1, -1, NULL, -1.0f, -1);
    for (int i = 0; i < MENU_FONT_COUNT; i++) {
        LoadMenuFont(i);
    }
    m_hoveredButton = -1;
    int width = 1024;
    int height = 1024;
    m_spBackdrop = LoadInterfaceTexture("pauseMenuBG.dds", 0, 0, &width, &height);
    g_pInterface = new FInterface;
    g_pInterface->m_widgets = m_widgets;

    AddPauseMenuButton(this, PMP_Status, "MenuStatus", "button_GeneralStatus.kfm", TabX(PMP_Status), s_tabY, s_tabZ);
    AddPauseMenuButton(this, PMP_Fleet, "MenuFleet", "button_FleetStatus.kfm", TabX(PMP_Fleet), s_tabY, s_tabZ);
    AddPauseMenuButton(this, PMP_Player, "MenuPlayer", "button_personalStatus.kfm", TabX(PMP_Player), s_tabY, s_tabZ);
    AddPauseMenuButton(this, PMP_Log, "MenuLog", "button_Log.kfm", TabX(PMP_Log), s_tabY, s_tabZ);
    AddPauseMenuButton(this, PMP_TreasureMaps, "MenuTreasure", "button_TreasureMap.kfm", TabX(PMP_TreasureMaps),
                       s_tabY, s_tabZ);
    AddPauseMenuButton(this, PMP_Map, "MenuNav", "button_Maps.kfm", TabX(PMP_Map), s_tabY, s_tabZ);
    AddPauseMenuButton(this, PMP_TopTen, "MenuTop10", "button_top10.kfm", TabX(PMP_TopTen), s_tabY, s_tabZ);
    AddPauseMenuButton(this, PMP_Pedia, "MenuPedia", "button_pirateopedia.kfm", TabX(PMP_Pedia), s_tabY, s_tabZ);
    AddPauseMenuButton(this, PMP_Options, "MenuOptions", "button_systemOptions.kfm", TabX(PMP_Options), s_tabY, s_tabZ);
    AddPauseMenuButton(this, PMP_Files, "MenuFiles", "button_loadSave.kfm", TabX(PMP_Files), s_tabY, s_tabZ);
    if (g_mapQuests[MQ_BuriedTreasure].xPosLo != 0 && (g_mapQuests[MQ_BuriedTreasure].flags & MQF_Found) == 0) {
        AddPauseMenuButton(this, PAUSE_MENU_MAP_BUTTONS + MQ_BuriedTreasure, "MenuMapTop10", "button_tmap_top10.kfm",
                           s_mapTabLeft, s_mapTabTop, s_mapTabZ);
    }
    if (g_mapQuests[MQ_LostRelative].xPosLo != 0 && (g_mapQuests[MQ_LostRelative].flags & MQF_Found) == 0) {
        const char* name;
        const char* model;
        switch (g_player.nRelativesFound) {
        case 0:
            model = "button_tmap_sister.kfm";
            name = "MenuMapRelative1";
            break;
        case 1:
            model = "button_tmap_uncle.kfm";
            name = "MenuMapRelative2";
            break;
        case 2:
            model = "button_tmap_aunt.kfm";
            name = "MenuMapRelative3";
            break;
        case 3:
            model = "button_tmap_gfather.kfm";
            name = "MenuMapRelative4";
            break;
        default:
            goto noRelative;
        }
        AddPauseMenuButton(this, PAUSE_MENU_MAP_BUTTONS + MQ_LostRelative, name, model, s_mapTabRight, s_mapTabTop,
                           s_mapTabZ);
    }
noRelative:
    if (g_mapQuests[MQ_LostCity].xPosLo != 0 && (g_mapQuests[MQ_LostCity].flags & MQF_Found) == 0) {
        AddPauseMenuButton(this, PAUSE_MENU_MAP_BUTTONS + MQ_LostCity, "MenuLostCity", "button_tmap_lostcity.kfm",
                           s_mapTabLeft, s_mapTabBottom, s_mapTabZ);
    }
    if (g_mapQuests[MQ_MontalbansHideout].xPosLo != 0 && (g_mapQuests[MQ_MontalbansHideout].flags & MQF_Found) == 0) {
        AddPauseMenuButton(this, PAUSE_MENU_MAP_BUTTONS + MQ_MontalbansHideout, "MenuUbervill",
                           "button_tmap_ubervill.kfm", s_mapTabRight, s_mapTabBottom, s_mapTabZ);
    }
#ifdef PIRATES_MODERN
    // Iron-man: no loading or saving in the game.
    if ((!filesEnabled || g_bIronManCareer) && m_buttons[PMP_Files] != NULL) {
#else
    if (!filesEnabled && m_buttons[PMP_Files] != NULL) {
#endif
        PauseMenuButton* button = m_buttons[PMP_Files];
        button->m_animation->Play(FXB_Disabled, 1.0f, 0, 0, 1.0f);
        button->m_enabled = false;
    }
    if (!playerEnabled && m_buttons[PMP_Player] != NULL) {
        PauseMenuButton* button = m_buttons[PMP_Player];
        button->m_animation->Play(FXB_Disabled, 1.0f, 0, 0, 1.0f);
        button->m_enabled = false;
    }
    AddPauseMenuButton(this, PMP_ReturnToGame, "ReturnToGame", "button_continueExit.kfm", s_returnTabX, s_tabY, s_tabZ);
    m_open = true;
    m_pageChanged = true;
    m_tabClickTime = 0;
    if (m_page != PMP_None) {
        g_pPauseMenu->SetPage(m_page);
    }
    PushScreenState(g_screenId & ~s_pauseMenuScreenClear);
}

void PauseMenu::Close()
{
    if (m_open) {
        m_open = false;
        FreeMenuFonts();
        WriteConfigFile("Config.ini");
        for (int id = 0; id < PAUSE_MENU_BUTTON_COUNT; id++) {
            RemovePauseMenuButton(this, id);
        }
        m_spBackdrop = NULL;
        if (g_pInterface != NULL) {
            delete g_pInterface;
            g_pInterface = NULL;
        }
        if (!g_bQuitting) {
            g_audioManager.Resume(true);
        }
        if (m_pausedGame) {
            g_gameFlags &= ~GF_Paused;
        }
        PopScreenState();
        m_page = PMP_None;
        QueuePlaySound2D(S2D_Generic_IFBack, -1, -1, -1, NULL, -1.0f, -1);
    }
}

PauseMenu::~PauseMenu()
{
    if (m_widgets != NULL) {
        delete m_widgets;
        m_widgets = NULL;
    }
    if (m_listener != NULL) {
        delete m_listener;
        m_listener = NULL;
    }
    FreeMenuFonts();
}

void LoadMenuFont(int index)
{
    if (g_fonts[index] != NULL) {
        delete g_fonts[index];
        g_fonts[index] = NULL;
    }
    g_fonts[index] = new FFont;
    g_fonts[index]->Load(g_menuFontFiles[index]);
    g_fonts[index]->CreateGeometryGroup();
}

void LoadMenuFonts()
{
    for (int i = 0; i < MENU_FONT_COUNT; i++) {
        LoadMenuFont(i);
    }
}

void FreeMenuFonts()
{
    for (int i = 0; i < MENU_FONT_COUNT; i++) {
        if (g_fonts[i] != NULL) {
            delete g_fonts[i];
            g_fonts[i] = NULL;
        }
    }
}

void PauseMenu::Run(int page, bool filesEnabled, bool playerEnabled, bool pauseAudio)
{
    if (page > PMP_None) {
        m_page = page;
    }
    Open(filesEnabled, playerEnabled, pauseAudio);
#ifdef PIRATES_MODERN
    // The pad's legend for each page (ui/PadLegend.h, D37); a page's own states (a list opened over it, a message
    // box) put theirs over it.
    PadLegendScope legend(NULL);
#endif
    while (m_pageChanged) {
        m_pageChanged = false;
#ifdef PIRATES_MODERN
        legend.Set(GetPauseMenuPageLegend(m_page));
#endif
        if (m_shownPage != m_page) {
            if (m_buttons[m_shownPage]->m_enabled) {
                FAnimation* animation = m_buttons[m_shownPage]->m_animation;
                animation->StopAll();
                animation->m_queue.RemoveAll();
                m_buttons[m_shownPage]->m_animation->Play(FXB_Normal, 1.0f, 0, 0, 1.0f);
            }
            if (m_buttons[m_page]->m_enabled) {
                FAnimation* animation = m_buttons[m_page]->m_animation;
                animation->StopAll();
                animation->m_queue.RemoveAll();
                m_buttons[m_page]->m_animation->Play(FXB_Normal, 1.0f, 0, 0, 1.0f);
                m_buttons[m_page]->m_animation->Queue(FXB_Down, 0.2f, 0, 0.0f, 1.0f);
            }
        }
        m_shownPage = m_page;
        switch (m_page) {
        case PMP_Status:
            ShowStatusScreen();
            break;
        case PMP_Fleet:
            ShowFleetScreen(filesEnabled);
            break;
        case PMP_Player:
            ShowCareerScreen();
            break;
        case PMP_Log:
            ShowLogScreen(2, "shiplog.pcx", 0xff, 0, g_hudWidth / 6, 0xff000000);
            break;
        case PMP_TreasureMaps:
            g_pWater->Hide();
            ShowTreasureMapsPage(m_treasureMap);
            g_pWater->Show();
            break;
        case PMP_Map: {
            int x = g_playerXPosLo;
            int y = g_playerYPosLo;
            int city = GetClosestCity(x, y, -1, ANY_DISTANCE, CF_Invisible | CF_NoHarbour | CF_Inland);
            int zoomLevel = g_zoomLevel;
            g_strBuffer[0] = 0;
            int zoom;
            if (GetRoughDistanceToCity(city, 0) > 30) {
                zoom = 2;
            } else if (GetRoughDistanceToCity(city, 0) > 15) {
                zoom = 4;
            } else {
                zoom = 6;
            }
            ShowMap(x, y, zoom, 0, NULL, true, -1);
            g_zoomLevel = zoomLevel;
            break;
        }
        case PMP_TopTen:
            ShowTopTenPirates();
            break;
        case PMP_Pedia:
            g_pedia.Run();
            break;
        case PMP_Options:
            RunOptionsPage(filesEnabled);
            break;
        case PMP_Files:
            RunFilesPage(false);
            break;
        case PMP_ReturnToGame:
            m_pageChanged = false;
            break;
        }
    }
#ifdef PIRATES_MODERN
    // Opened from the sailing loop (filesEnabled), the menu is where Quit saves an Iron-man career: a window close
    // while it was open saves before the menu closes (game/Challenge.h).
    if (filesEnabled) {
        SaveIronManCareerOnClose();
    }
#endif
    Close();
    g_framesToSkip = 1;
}

#ifdef PIRATES_MODERN
// A page's name, in g_strBuffer: the game's own (@PAUSEMENU), but the treasure maps page is the Quests tab, which
// shows the villain quests after the maps (D53).
static void SetPauseMenuPageName(int page)
{
    if (page == PMP_TreasureMaps) {
        g_textFormatter.SetText("Quests");
    } else {
        g_textFormatter.SetText("@PAUSEMENU", page);
    }
}
#endif

void DrawPauseMenuBackdrop(PauseMenu* menu, bool noTitle){
    if (menu->m_spBackdrop != NULL) {
#if defined(PIRATES_MODERN) && WIDESCREEN_WIDE_MAP
        // Widescreen: the 4:3 backdrop centred with black bars; vanilla's fills a 4:3 screen. On the map page, whose
        // map reaches the screen's sides (ui/MapScreen.cpp), it is stretched across the whole screen instead.
        if (menu->m_shownPage == PMP_Map) {
            int screenX;
            int screenY;
            int screenWidth;
            int screenHeight;
            GetHudScreenRect(&screenX, &screenY, &screenWidth, &screenHeight);
            DrawHudQuad(menu->m_spBackdrop, 0, 0, DESIGN_WIDTH, DESIGN_HEIGHT, screenX, 0, screenWidth, g_hudHeight,
                        0xffffffff, HQF_BACKDROP);
        } else {
            DrawHudQuad(menu->m_spBackdrop, 0, 0, DESIGN_WIDTH, DESIGN_HEIGHT, 0, 0, g_hudWidth, g_hudHeight,
                        0xffffffff, HQF_BACKDROP);
            PillarboxFrame();
        }
#else
        DrawHudQuad(menu->m_spBackdrop, 0, 0, DESIGN_WIDTH, DESIGN_HEIGHT, 0, 0, g_hudWidth, g_hudHeight, 0xffffffff, HQF_BACKDROP);
#ifdef PIRATES_MODERN
        // Widescreen: the 4:3 backdrop centred with black bars; vanilla's fills a 4:3 screen.
        PillarboxFrame();
#endif
#endif
        g_screenId |= SCREEN_DRAW_BACKDROP;
#ifdef PIRATES_MODERN
        SetPauseMenuPageName(menu->m_shownPage);
#else
        g_textFormatter.SetText("@PAUSEMENU", menu->m_shownPage);
#endif
        if (!noTitle) {
            g_hudTextSize = 100;
            DrawHudText(g_fonts[MENU_FONT_TITLE], g_strBuffer, g_hudWidth / 2, g_infoRowY[0] - 48, 100, 0xffffffff,
                        HUD_ALIGN_CENTRED, -1, 0);
        }
    }
    for (int id = 0; id < PAUSE_MENU_TAB_COUNT; id++) {
        int x = TabX(id);
        if (x >= s_firstTabX && x < 3840 && menu->m_buttons[id] != NULL && id != menu->m_page
            && menu->m_buttons[id]->m_enabled
            && (menu->m_buttons[id]->m_animation->GetActiveSequence(0) == FXB_Highlight
                || id == menu->m_hoveredButton)) {
            int savedVariant = g_hudModelCount;
            String text;
            g_hudModelCount = 100;
#ifdef PIRATES_MODERN
            SetPauseMenuPageName(id);
#else
            g_textFormatter.SetText("@PAUSEMENU", id);
#endif
            int labelX = (int)(x * 0.625f);
            text = g_strBuffer;
            g_hudTextSize = s_tabLabelSize;
            int halfWidth = (int)((int)MeasureTextScaled(NULL, text.m_chars) * 0.5f + 0.5f);
            if (labelX - halfWidth < s_tabLabelMargin) {
                labelX = halfWidth + s_tabLabelMargin;
            } else if (halfWidth + labelX > LAYOUT_WIDTH - s_tabLabelMargin) {
                labelX = LAYOUT_WIDTH - s_tabLabelMargin - halfWidth;
            }
            g_hudTextSize = s_tabLabelSize;
            DrawHudText(NULL, g_strBuffer, labelX, s_tabLabelY, s_tabLabelSize, 0xffffffff, HUD_ALIGN_CENTRED, -1, 0);
            g_hudModelCount = savedVariant;
        }
    }
}

int GetPauseMenuInput(PauseMenu* menu, bool keepHud)
{
    bool playerEnabled = menu->m_open && menu->m_playerEnabled;
    RenderFrame(keepHud, 0.0f, NULL);
    int input = GetInput("Menu");
    if (menu->HandleKey(input, false, playerEnabled, true)) {
        menu->m_tabClickTime = timeGetTime();
        input = 0;
    }
    if (menu->m_tabClickTime != 0 && timeGetTime() - menu->m_tabClickTime > s_pageChangeDelayMs) {
        menu->m_tabClickTime = 0;
        menu->m_pageChanged = true;
    }
    return menu->m_pageChanged == true ? MI_PageChanged : input;
}

bool PauseMenu::HandleKey(int key, bool filesEnabled, bool playerEnabled, bool pauseAudio)
{
    if (m_open) {
        if (key == INPUT_KEY_VIRTUAL + VK_END) {
            key = INPUT_KEY_VIRTUAL + VK_F11;
        } else if (key == INPUT_KEY_VIRTUAL + VK_NEXT) {
            key = INPUT_KEY_VIRTUAL + VK_F12;
        }
#ifdef PIRATES_MODERN
        // The pad (D35): LB / RB the previous / next tab, as modern games page; Start back to the game.
        if (key == INPUT_KEY_GAMEPAD + GPAD_WHITE) {
            key = INPUT_KEY_VIRTUAL + VK_F11;
        } else if (key == INPUT_KEY_GAMEPAD + GPAD_BLACK) {
            key = INPUT_KEY_VIRTUAL + VK_F12;
        } else if (key == INPUT_KEY_GAMEPAD + GPAD_START) {
            QueuePlaySound2D(S2D_Generic_IFSelect, -1, -1, -1, NULL, -1.0f, -1);
            m_page = PMP_ReturnToGame;
            m_pageChanged = true;
            return true;
        }
#endif
    }
    // With the menu closed, F11 / F12 open it on page playerEnabled (the status page when the sailing loop calls).
    int page = playerEnabled;
    switch (key) {
    case INPUT_KEY_VIRTUAL + VK_F1:
        page = PMP_Status;
        break;
    case INPUT_KEY_VIRTUAL + VK_F2:
        page = PMP_Fleet;
        break;
    case INPUT_KEY_VIRTUAL + VK_F3: {
#ifdef PIRATES_BUGFIX
        // The player's page key tested (and could enable) the Files tab instead of the player's page's own tab.
        PauseMenuButton* tab = m_buttons[PMP_Player];
#else
        PauseMenuButton* tab = m_buttons[PMP_Files];
#endif
        if (tab != NULL) {
            if (playerEnabled && !tab->m_enabled) {
                tab->m_enabled = true;
            }
            if (!tab->m_enabled) {
                QueuePlaySound2D(S2D_Generic_IFBack, -1, -1, -1, NULL, -1.0f, -1);
                page = PMP_None;
                return page != PMP_None;
            }
        }
        page = PMP_Player;
        break;
    }
    case INPUT_KEY_VIRTUAL + VK_F4:
        page = PMP_Log;
        break;
    case INPUT_KEY_VIRTUAL + VK_F5:
        page = PMP_TreasureMaps;
        break;
    case INPUT_KEY_VIRTUAL + VK_F6:
        page = PMP_Map;
        break;
    case INPUT_KEY_VIRTUAL + VK_F7:
        page = PMP_TopTen;
        break;
    case INPUT_KEY_VIRTUAL + VK_F8:
        page = PMP_Pedia;
        break;
    case INPUT_KEY_VIRTUAL + VK_F9:
        page = PMP_Options;
        break;
    case INPUT_KEY_VIRTUAL + VK_F10:
#ifdef PIRATES_MODERN
        // Iron-man: the Files tab is off, also with the menu closed (its tab not yet made).
        if (g_bIronManCareer) {
            QueuePlaySound2D(S2D_Generic_IFBack, -1, -1, -1, NULL, -1.0f, -1);
            return false;
        }
#endif
        if (m_buttons[PMP_Files] != NULL && !m_buttons[PMP_Files]->m_enabled) {
            QueuePlaySound2D(S2D_Generic_IFBack, -1, -1, -1, NULL, -1.0f, -1);
            page = PMP_None;
            return page != PMP_None;
        }
        page = PMP_Files;
        break;
    case INPUT_KEY_VIRTUAL + VK_F11:
        if (m_open) {
            page = m_page - 1;
            if (page == PMP_Player) {
                if (m_buttons[PMP_Player] == NULL || !m_buttons[PMP_Player]->m_enabled) {
                    page--;
                }
            } else if (page > PMP_Files) {
                page = PMP_Files;
                break;
            }
            if (page < PMP_Status) {
                if (m_buttons[PMP_Files] != NULL && m_buttons[PMP_Files]->m_enabled) {
                    page = PMP_Files;
                } else {
                    page = PMP_Options;
                }
            }
        }
        if (page == PMP_None) {
            return page != PMP_None;
        }
        break;
    case INPUT_KEY_VIRTUAL + VK_F12:
        if (m_open) {
            page = m_page + 1;
            if (page == PMP_Files) {
                if (m_buttons[PMP_Files] == NULL || !m_buttons[PMP_Files]->m_enabled) {
                    page = PMP_Status;
                    break;
                }
            } else if (page > PMP_Files) {
                page = PMP_Status;
                break;
            }
            if (page == PMP_Player && (m_buttons[PMP_Player] == NULL || !m_buttons[PMP_Player]->m_enabled)) {
                page++;
            }
        }
        if (page == PMP_None) {
            return page != PMP_None;
        }
        break;
    default:
        return false;
    }
    if (m_page == page) {
        QueuePlayOrResume2D(&g_menuRefusedSound, S2D_Generic_IFError, -1, -1, -1, -1.0f, -1);
    } else {
        QueuePlaySound2D(S2D_Generic_IFSelect, -1, -1, -1, NULL, -1.0f, -1);
    }
    if (m_open) {
        if (page == m_page) {
            return false;
        }
        m_page = page;
        m_pageChanged = true;
        return page != PMP_None;
    }
    Run(page, filesEnabled, playerEnabled, pauseAudio);
    return page != PMP_None;
}

void PauseMenu::SetPage(int page)
{
    m_page = page;
    m_widgets->SetFocus(m_buttons[page]);
    m_pageChanged = true;
}
