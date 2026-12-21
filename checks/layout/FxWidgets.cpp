// Layout of the Fx widget classes as the original's instructions address them (FxWidget's constructor, LoadBinary
// and SaveBinary; FxCheckBox's members; the widget manager; FxScrollbar, FxDragWidget, FxDropDownBox, FxPane, the
// input widgets). Compiles to nothing; a wrong offset is a
// compile error.
#include <stddef.h>

#include "render/FAnimation.h"
#include "menu/PauseMenu.h"
#include "ui/FxCheckBox.h"
#include "ui/FxDragAndDrop.h"
#include "ui/FxInputWidgets.h"
#include "ui/FxPane.h"
#include "ui/FxWidgetBase.h"
#include "ui/FxWidgets.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(NiNodeSize, sizeof(NiNode) == 0xec);
LAYOUT_CHECK(FxWidgetId, offsetof(FxWidget, m_id) == 0xec);
LAYOUT_CHECK(FxWidgetPassThrough, offsetof(FxWidget, m_passThrough) == 0xf0);
LAYOUT_CHECK(FxWidgetMouseOver, offsetof(FxWidget, m_mouseOver) == 0xf1);
LAYOUT_CHECK(FxWidgetPressed, offsetof(FxWidget, m_pressed) == 0xf2);
LAYOUT_CHECK(FxWidgetDisabled, offsetof(FxWidget, m_disabled) == 0xf3);
LAYOUT_CHECK(FxWidgetState, offsetof(FxWidget, m_state) == 0xf4);
LAYOUT_CHECK(FxWidgetListener_, offsetof(FxWidget, m_pListener) == 0xf8);
LAYOUT_CHECK(FxWidgetManager_, offsetof(FxWidget, m_manager) == 0xfc);
LAYOUT_CHECK(FxWidgetUnused100, offsetof(FxWidget, m_unused100) == 0x100);
LAYOUT_CHECK(FxWidgetUnused104, offsetof(FxWidget, m_unused104) == 0x104);
LAYOUT_CHECK(FxWidgetLabel, offsetof(FxWidget, m_label) == 0x110);
LAYOUT_CHECK(FxWidgetUnused114, offsetof(FxWidget, m_unused114) == 0x114);
LAYOUT_CHECK(FxWidgetUnused118, offsetof(FxWidget, m_unused118) == 0x118);
LAYOUT_CHECK(FxWidgetHighlight, offsetof(FxWidget, m_highlight) == 0x124);
LAYOUT_CHECK(FxWidgetClipRect, offsetof(FxWidget, m_clipRect) == 0x128);
LAYOUT_CHECK(FxWidgetUnused138, offsetof(FxWidget, m_unused138) == 0x138);
LAYOUT_CHECK(FxWidgetKfmPath, offsetof(FxWidget, m_kfmPath) == 0x13c);
LAYOUT_CHECK(FxWidgetAnimation, offsetof(FxWidget, m_animation) == 0x23c);
LAYOUT_CHECK(FxWidgetSequences, offsetof(FxWidget, m_sequences) == 0x240);
LAYOUT_CHECK(FxWidgetSize, sizeof(FxWidget) == 0x290);

LAYOUT_CHECK(FxCheckBoxChecked, offsetof(FxCheckBox, m_checked) == 0x290);
LAYOUT_CHECK(FxCheckBoxSequence, offsetof(FxCheckBox, m_sequence) == 0x294);
LAYOUT_CHECK(FxCheckBoxSize, sizeof(FxCheckBox) == 0x29c);

LAYOUT_CHECK(FxScrollableAreaScrollbars, offsetof(FxScrollableArea, m_scrollbars) == 0x2b0);
LAYOUT_CHECK(FxScrollableAreaContent, offsetof(FxScrollableArea, m_content) == 0x2b8);
LAYOUT_CHECK(FxBoundingBoxSize, sizeof(FxBoundingBox) == 0x18);

LAYOUT_CHECK(FAnimationKfmPath, offsetof(FAnimation, m_kfmPath) == 0x4);
LAYOUT_CHECK(FAnimationModelPath, offsetof(FAnimation, m_modelPath) == 0x8);
LAYOUT_CHECK(FAnimationQueue, offsetof(FAnimation, m_queue) == 0x14);
LAYOUT_CHECK(FAnimationKFMTool, offsetof(FAnimation, m_pKFMTool) == 0x58);
LAYOUT_CHECK(FAnimationSize, sizeof(FAnimation) == 0x8c);

// FxButton::CreateObject and every FxButton constructor call allocate 0x290; the pause menu's buttons 0x294 and set
// +0x290 (PauseMenuButton).
LAYOUT_CHECK(FxButtonSize, sizeof(FxButton) == 0x290);
LAYOUT_CHECK(PauseMenuButtonEnabled, offsetof(PauseMenuButton, m_enabled) == 0x290);
LAYOUT_CHECK(PauseMenuButtonSize, sizeof(PauseMenuButton) == 0x294);
LAYOUT_CHECK(FxScrollbarUp, offsetof(FxScrollbar, m_upButton) == 0x290);
LAYOUT_CHECK(FxScrollbarThumb, offsetof(FxScrollbar, m_thumb) == 0x298);
LAYOUT_CHECK(FxScrollbarVertical, offsetof(FxScrollbar, m_vertical) == 0x29c);
LAYOUT_CHECK(FxScrollbarSize, sizeof(FxScrollbar) == 0x2a0);
LAYOUT_CHECK(FxDropDownBoxDisplay, offsetof(FxDropDownBox, m_display) == 0x294);
LAYOUT_CHECK(FxDropDownBoxList, offsetof(FxDropDownBox, m_list) == 0x298);
LAYOUT_CHECK(FxDropDownBoxSize, sizeof(FxDropDownBox) == 0x29c);

LAYOUT_CHECK(FxDragWidgetStepCountX, offsetof(FxDragWidget, m_stepCountX) == 0x290);
LAYOUT_CHECK(FxDragWidgetGrabX, offsetof(FxDragWidget, m_grabX) == 0x298);
LAYOUT_CHECK(FxDragWidgetDragX, offsetof(FxDragWidget, m_dragX) == 0x2a0);
LAYOUT_CHECK(FxDragWidgetRangeY, offsetof(FxDragWidget, m_dragRangeY) == 0x2ac);
LAYOUT_CHECK(FxDragWidgetHasRange, offsetof(FxDragWidget, m_hasDragRange) == 0x2b0);
LAYOUT_CHECK(FxDragWidgetSize, sizeof(FxDragWidget) == 0x2b4);

LAYOUT_CHECK(FxPaneRect, offsetof(FxPane, m_rect) == 0x290);
LAYOUT_CHECK(FxPaneTexturing, offsetof(FxPane, m_spTexturing) == 0x2a0);
LAYOUT_CHECK(FxPaneTexture, offsetof(FxPane, m_spTexture) == 0x2a4);
LAYOUT_CHECK(FxPaneMaterial, offsetof(FxPane, m_spMaterial) == 0x2a8);
LAYOUT_CHECK(FxPaneQuad, offsetof(FxPane, m_spQuad) == 0x2ac);
LAYOUT_CHECK(FxPaneShown, offsetof(FxPane, m_shown) == 0x2b0);
LAYOUT_CHECK(FxPaneColor, offsetof(FxPane, m_color) == 0x2b4);
LAYOUT_CHECK(FxPaneSize, sizeof(FxPane) == 0x2c4);

LAYOUT_CHECK(FxListBoxRect, offsetof(FxListBox, m_rect) == 0x290);
LAYOUT_CHECK(FxListBoxSelectedColor, offsetof(FxListBox, m_selectedColor) == 0x2b0);
LAYOUT_CHECK(FxListBoxFirstShown, offsetof(FxListBox, m_firstShown) == 0x2c8);
LAYOUT_CHECK(FxListBoxFont, offsetof(FxListBox, m_pFont) == 0x2cc);
LAYOUT_CHECK(FxListBoxScrollbar, offsetof(FxListBox, m_scrollbar) == 0x2d4);
LAYOUT_CHECK(FxListBoxItems, offsetof(FxListBox, m_items) == 0x2d8);
LAYOUT_CHECK(FxListBoxLoaded, offsetof(FxListBox, m_loadedItemCount) == 0x2f0);
LAYOUT_CHECK(FxListBoxSize, sizeof(FxListBox) == 0x2f4);

LAYOUT_CHECK(FxEditBoxRect, offsetof(FxEditBox, m_rect) == 0x294);
LAYOUT_CHECK(FxEditBoxTextOffset, offsetof(FxEditBox, m_textOffset) == 0x2a4);
LAYOUT_CHECK(FxEditBoxCursorOffset, offsetof(FxEditBox, m_cursorOffset) == 0x2b0);
LAYOUT_CHECK(FxEditBoxFont, offsetof(FxEditBox, m_pFont) == 0x2bc);
LAYOUT_CHECK(FxEditBoxPassword, offsetof(FxEditBox, m_passwordChar) == 0x2c8);
LAYOUT_CHECK(FxEditBoxText, offsetof(FxEditBox, m_text) == 0x2cc);
LAYOUT_CHECK(FxEditBoxSize, sizeof(FxEditBox) == 0x2d0);

LAYOUT_CHECK(FxRadioButtonGroup, offsetof(FxRadioButton, m_group) == 0x29c);
LAYOUT_CHECK(FxRadioButtonLoaded, offsetof(FxRadioButton, m_loadedGroupCount) == 0x2ac);
LAYOUT_CHECK(FxRadioButtonSize, sizeof(FxRadioButton) == 0x2b0);

LAYOUT_CHECK(FInterfaceAccumulatorClipRects, offsetof(FInterfaceAccumulator, m_clipRects) == 0x38);
LAYOUT_CHECK(FInterfaceAccumulatorSize, sizeof(FInterfaceAccumulator) == 0x54);

LAYOUT_CHECK(FxWidgetManagerCamera, offsetof(FxWidgetManager, m_spCamera) == 0x0);
LAYOUT_CHECK(FxWidgetManagerRoot, offsetof(FxWidgetManager, m_root) == 0x4);
LAYOUT_CHECK(FxWidgetManagerFocus, offsetof(FxWidgetManager, m_focus) == 0x8);
LAYOUT_CHECK(FxWidgetManagerHover, offsetof(FxWidgetManager, m_hover) == 0xc);
LAYOUT_CHECK(FxWidgetManagerLeftDown, offsetof(FxWidgetManager, m_leftDown) == 0x10);
LAYOUT_CHECK(FxWidgetManagerRightDown, offsetof(FxWidgetManager, m_rightDown) == 0x18);
LAYOUT_CHECK(FxWidgetManagerByName, offsetof(FxWidgetManager, m_widgetsByName) == 0x1c);
LAYOUT_CHECK(FxWidgetManagerListeners, offsetof(FxWidgetManager, m_listeners) == 0x20);
LAYOUT_CHECK(FxWidgetManagerUnused30, offsetof(FxWidgetManager, m_unused30) == 0x30);
LAYOUT_CHECK(FxWidgetManagerBackdropEntity, offsetof(FxWidgetManager, m_pBackdropEntity) == 0x44);
LAYOUT_CHECK(FxWidgetManagerBackdropCamera, offsetof(FxWidgetManager, m_pBackdropCamera) == 0x48);
LAYOUT_CHECK(FxWidgetManagerTime, offsetof(FxWidgetManager, m_time) == 0x40);
LAYOUT_CHECK(FxWidgetManagerAccumulator, offsetof(FxWidgetManager, m_spAccumulator) == 0x4c);
LAYOUT_CHECK(FxWidgetManagerSize, sizeof(FxWidgetManager) == 0x50);

LAYOUT_CHECK(PathNodeSize, sizeof(PathNode) == 0x28);
LAYOUT_CHECK(PathNodeState, offsetof(PathNode, state) == 0x1c);
LAYOUT_CHECK(PathNodeNext, offsetof(PathNode, next) == 0x24);
LAYOUT_CHECK(PathFinderOpen, offsetof(PathFinder, m_open) == 0x3c);
LAYOUT_CHECK(PathFinderColumns, offsetof(PathFinder, m_columns) == 0x48);
