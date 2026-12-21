// Layout of the pause menu and the widget types it uses, as the original's instructions address them (menu/PauseMenu:
// b1740, b17f0, b19e0, b2040). Compiles to nothing; a wrong offset is a compile error. 32-bit only.
#include <stddef.h>

#include "menu/PauseMenu.h"
#include "render/FAnimation.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(PauseMenuSize, sizeof(PauseMenu) == 0x104);
LAYOUT_CHECK(PauseMenuHovered, offsetof(PauseMenu, m_hoveredButton) == 0x8);
LAYOUT_CHECK(PauseMenuOpen, offsetof(PauseMenu, m_open) == 0xc);
LAYOUT_CHECK(PauseMenuPausedGame, offsetof(PauseMenu, m_pausedGame) == 0xd);
LAYOUT_CHECK(PauseMenuWidgets, offsetof(PauseMenu, m_widgets) == 0x10);
LAYOUT_CHECK(PauseMenuListener_, offsetof(PauseMenu, m_listener) == 0x14);
LAYOUT_CHECK(PauseMenuButtons, offsetof(PauseMenu, m_buttons) == 0x18);
LAYOUT_CHECK(PauseMenuButtonShown, offsetof(PauseMenu, m_buttonShown) == 0xc4);
LAYOUT_CHECK(PauseMenuPageChanged, offsetof(PauseMenu, m_pageChanged) == 0xef);
LAYOUT_CHECK(PauseMenuTabClickTime, offsetof(PauseMenu, m_tabClickTime) == 0xf0);
LAYOUT_CHECK(PauseMenuTreasureMap, offsetof(PauseMenu, m_treasureMap) == 0xf4);
LAYOUT_CHECK(PauseMenuBackdrop, offsetof(PauseMenu, m_spBackdrop) == 0xf8);
LAYOUT_CHECK(PauseMenuPlayerEnabled, offsetof(PauseMenu, m_playerEnabled) == 0x100);

LAYOUT_CHECK(FxWidgetDisabled, offsetof(FxWidget, m_disabled) == 0xf3);
LAYOUT_CHECK(FxWidgetListener_, offsetof(FxWidget, m_pListener) == 0xf8);
LAYOUT_CHECK(FxWidgetAnimation, offsetof(FxWidget, m_animation) == 0x23c);
LAYOUT_CHECK(FxButtonSize, sizeof(FxButton) == 0x290);
LAYOUT_CHECK(PauseMenuButtonSize, sizeof(PauseMenuButton) == 0x294);
LAYOUT_CHECK(PauseMenuButtonEnabled, offsetof(PauseMenuButton, m_enabled) == 0x290);
LAYOUT_CHECK(FxWidgetManagerSize, sizeof(FxWidgetManager) == 0x50);
LAYOUT_CHECK(FxWidgetManagerRoot, offsetof(FxWidgetManager, m_root) == 0x4);
LAYOUT_CHECK(FxWidgetManagerFocus, offsetof(FxWidgetManager, m_focus) == 0x8);
LAYOUT_CHECK(FAnimationQueue, offsetof(FAnimation, m_queue) == 0x14);
