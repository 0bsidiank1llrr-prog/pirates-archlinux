#ifndef MENU_PAUSEMENU_H
#define MENU_PAUSEMENU_H

#include <NiTexture.h>

#include "game/GameTypes.h"
#include "render/HudDraw.h"
#include "ui/FxWidgets.h"

class FFont;

// The pause menu's button slots: 1..10 the page tabs (ePauseMenuPage), 12 "ReturnToGame", 15..38 the buttons the
// pages add themselves (their positions are in 640 x 480 units), 39..42 the treasure maps' tabs.
const int PAUSE_MENU_BUTTON_COUNT = 43;
const int PAUSE_MENU_TAB_COUNT = 15;          // ids below this are tabs
const int PAUSE_MENU_PAGE_BUTTONS = 15;       // the first id a page adds
const int PAUSE_MENU_PAGE_BUTTONS_END = 39;
const int PAUSE_MENU_MAP_BUTTONS = 39;        // + eMapQuestType
const int PAUSE_MENU_MAP_BUTTONS_END = 43;

// The menus' colours (ARGB), and the bar behind the chosen line: a DrawHudQuad that fades out to the right.
const unsigned int MENU_GOLD_COLOUR = 0xffffcc00;      // the line under the cursor or chosen; the picker's labels
const unsigned int MENU_DISABLED_COLOUR = 0x80ffffff;  // a line that cannot be chosen
const unsigned int MENU_BAR_COLOUR = 0xc0204080;
const int MENU_BAR_FLAGS = HQF_NO_ALPHA_BOTTOM_RIGHT | HQF_NO_ALPHA_TOP_RIGHT;

// What the menus and the pause menu's pages act on in GetInput("Menu") / GetPauseMenuInput: the characters of the
// "Menu" input map as they are, and GetPauseMenuInput's page change. Other keys come as INPUT_KEY_VIRTUAL + the
// virtual key, clicks as INPUT_KEY_REGION + the screen's own click region id (input/Input.h).
enum eMenuInput {
    MI_None = 0,
    MI_PageChanged = 1,  // GetPauseMenuInput: a tab clicked or a page key; the page loop runs the menu's page next
    MI_Backspace = '\b',
    MI_Enter = '\r',
    MI_Escape = 0x1b,
    MI_Space = ' ',
};

// The pages (and the ids of their tabs).
enum ePauseMenuPage {
    PMP_None = -1,
    PMP_Status = 1,
    PMP_Fleet = 2,
    PMP_Player = 3,
    PMP_Log = 4,
    PMP_TreasureMaps = 5,
    PMP_Map = 6,
    PMP_TopTen = 7,
    PMP_Pedia = 8,
    PMP_Options = 9,
    PMP_Files = 10,
    PMP_ReturnToGame = 12,
};

// A button of the pause menu, which can be disabled: a disabled one ignores its events and keys. Only the pause menu
// makes these; every other FxButton is the plain class.
class PauseMenuButton : public FxButton {
public:
    PauseMenuButton(const char* name, const char* modelPath, float x, float y, float z)
        : FxButton(name, modelPath, x, y, z) {
        m_enabled = true;
    }

    bool m_enabled;
};

// Reports the pause menu's buttons' events to the menu (g_pPauseMenu); one object, the menu's m_listener.
class PauseMenuListener : public FxWidgetListener {
public:
    virtual bool OnEvent(FxWidget* widget, int event, int arg1, int arg2);
};

// The pause menu: the frame with a tab per page (status, map, log, ...) around the page shown. One object,
// g_pPauseMenu (game/GameGlobals.h), made with the world scene.
class PauseMenu {
public:
    PauseMenu();
    ~PauseMenu();

    // Shows the menu on the page (-1: the last one) and runs its pages until it is left; then closes it.
    // filesEnabled: the Files tab can be used, and is passed to the fleet and options pages; playerEnabled: the
    // player's page can be; pauseAudio: the game and its sounds are paused meanwhile.
    void Run(int page, bool filesEnabled, bool playerEnabled, bool pauseAudio);
    // The tabs, the backdrop and the fonts; nothing when the menu is open already.
    void Open(bool filesEnabled, bool playerEnabled, bool pauseAudio);
    void Close();
    // Switches to the page: its tab gets the focus, and the page loop runs it next.
    void SetPage(int page);
    // A function key (F1..F10 a page, F11 / F12 or End / Page Down the previous / next tab): with the menu open it
    // switches the page, otherwise it runs the menu on that page. True when it did.
    bool HandleKey(int key, bool filesEnabled, bool playerEnabled, bool pauseAudio);

    // NULL for an id out of range or a slot without a button.
    PauseMenuButton* GetButton(int id) const {
        return id >= 0 && id < PAUSE_MENU_BUTTON_COUNT ? m_buttons[id] : NULL;
    }
    // The id of the button, -1 for a widget that is not one of the menu's.
    int FindButton(FxWidget* widget) const {
        for (int id = 0; id < PAUSE_MENU_BUTTON_COUNT; id++) {
            if (widget == m_buttons[id]) {
                return id;
            }
        }
        return -1;
    }

    int m_page;                  // ePauseMenuPage
    int m_shownPage;             // the page whose tab is drawn as the current one
    int m_hoveredButton;         // the button under the mouse, -1 for none
    bool m_open;
    bool m_pausedGame;           // Open set GF_Paused itself; Close clears it again
    FxWidgetManager* m_widgets;  // a page's own widgets are added here
    PauseMenuListener* m_listener;
    NiPointer<PauseMenuButton> m_buttons[PAUSE_MENU_BUTTON_COUNT];
    bool m_buttonShown[PAUSE_MENU_BUTTON_COUNT];  // added to m_widgets and attached
    bool m_pageChanged;          // the page loop runs m_page (again)
    DWORD m_tabClickTime;        // timeGetTime of a page key; the page changes 250 ms later
    int m_treasureMap;           // the map page's map (eMapQuestType)
    NiTexturePtr m_spBackdrop;   // "pauseMenuBG.dds"
    NiObjectPtr m_spUnusedFC;    // nothing sets it; only the destructor releases it
    bool m_playerEnabled;        // Open's playerEnabled
};

// The menu fonts (g_fonts, game/GameGlobals.h) by index, loaded from g_menuFontFiles.
enum eMenuFont {
    MENU_FONT_HEADING = 0,      // "capt kidd 30pt.fnt"
    MENU_FONT_TITLE = 1,        // "capt kidd 48pt.fnt": the pages' titles
    MENU_FONT_HANDWRITING = 2,  // "piratesHand.fnt"
    MENU_FONT_COUNT = 3,
};
extern const char* g_menuFontFiles[MENU_FONT_COUNT];

// Takes the button off the screen, keeping it (RemovePauseMenuButton does this, then releases it).
inline void HidePauseMenuButton(PauseMenu* menu, int id)
{
    if (menu->m_buttons[id] != NULL && menu->m_buttonShown[id]) {
        if (menu->m_hoveredButton == id) {
            menu->m_hoveredButton = -1;
        }
        menu->m_widgets->DetachWidget(menu->m_buttons[id]);
        menu->m_buttonShown[id] = false;
    }
}

// Hides the menu's widgets (the tabs and a page's own controls) while a message box is over the page, or shows them
// again.
inline void SetPauseMenuWidgetsHidden(PauseMenu* menu, bool hidden)
{
    NiPointer<FxWidget> spRoot = menu->m_widgets->m_root;
    spRoot->SetAppCulled(hidden);
}

// A button of the pause menu's widgets, named name, from the .kfm model at (x, y, z), shown; for the pages' ids
// (x, y) is in the interface's 640 x 480 units and scaled to 1024 x 768. The current page's tab plays its "down"
// sequence.
PauseMenuButton* AddPauseMenuButton(PauseMenu* menu, int id, const char* name, const char* model, int x, int y, int z);
// Hides the button and releases it.
void RemovePauseMenuButton(PauseMenu* menu, int id);
// Adds the button to the menu's widgets and attaches it under their root, when it is not shown.
void ShowPauseMenuButton(PauseMenu* menu, int id);
// Loads the menu font of that index (g_fonts) from its file name, replacing the one loaded before.
void LoadMenuFont(int index);
void LoadMenuFonts();
// Deletes the menu fonts.
void FreeMenuFonts();
// The pause menu's backdrop (the paper quad over the whole screen), its tabs' labels and, unless noTitle, the page's
// "@PAUSEMENU" title: the frame of the screens opened from the pause menu.
void DrawPauseMenuBackdrop(PauseMenu* menu, bool noTitle);
// Renders the frame and returns the key of the "Menu" input map pressed this frame (0: none), as the pause menu
// screens read it; 1 when the page is to change (a tab clicked or a page key).
int GetPauseMenuInput(PauseMenu* menu, bool keepHud);

#endif
