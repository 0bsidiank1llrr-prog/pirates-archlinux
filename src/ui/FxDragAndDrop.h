#ifndef UI_FXDRAGANDDROP_H
#define UI_FXDRAGANDDROP_H

#include <NiRect.h>

#include "game/GameTypes.h"
#include "ui/FxWidgetBase.h"

class FxButton;
class FxListBox;

// A widget the player can drag (the image names the class "FxDragWidget"), within a range from where it was laid
// out. The range can be divided into steps on each axis: a scrollbar's thumb is one, with one step per position.
// While dragged it reports each step it passes to its listener and parent: FXE_StepX / FXE_StepY with the number of
// steps (negative: back).
class FxDragWidget : public FxWidget {
    NiDeclareRTTI;

public:
    // Inline at its callers (the options page's sliders, the scrollbar): one step on each axis, no range yet.
    FxDragWidget(const char* name, const char* modelPath, float x, float y, float z, float scale, FxWidget* parent)
        : FxWidget(name, modelPath, x, y, z, scale, parent) {
        m_hasDragRange = false;
        m_stepCountX = 1;
        m_stepCountY = 1;
    }
    virtual ~FxDragWidget() {
    }

    static NiObject* CreateObject();
    virtual void LoadBinary(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    // A press grabs it (where the mouse is against its position); while it is pressed it follows the mouse.
    virtual bool OnMouse(unsigned int x, unsigned int y, unsigned int flags);

    // The widget can be dragged from where it is now over the rectangle's width and height (interface units).
    void SetDragRange(const NiRect<float>& range);
    // Moves to the step along the axis (0 .. the axis's step count); ignored without a range, out of range or while it
    // is being dragged.
    void SetStepX(int step);
    void SetStepY(int step);
    // One step right / left (ignored past either end).
    void StepForwardX();
    void StepBackX();
    // Moves to the step nearest to the offset (interface units from the start of the range, clamped to it), rounding
    // towards where it is now.
    void MoveToX(float offset);
    void MoveToY(float offset);

    // The step nearest to where the widget is.
    int GetStepX() const { return (int)(m_dragX / m_dragRangeX * m_stepCountX + 0.5f); }
    int GetStepY() const { return (int)(m_dragY / m_dragRangeY * m_stepCountY + 0.5f); }

    int m_stepCountX;
    int m_stepCountY;
    // Where the mouse grabbed it, against its position (interface units).
    float m_grabX;
    float m_grabY;
    // The offset from the start of the range and the length of the range, in interface units.
    float m_dragX;
    float m_dragY;
    float m_dragRangeX;
    float m_dragRangeY;
    bool m_hasDragRange;

protected:
    FxDragWidget() : FxWidget((const char*)-1, NULL, 0.0f, 0.0f, 0.0f, 1.0f, NULL) {
    }

private:
    // Follows the mouse at the window pixel (x, y) and reports the steps passed.
    void Drag(unsigned int x, unsigned int y);
};

// A drop-down list (the image names the class "FxDropDownBox"): a one-line list box showing the selection, a button
// that shows and hides the list, and the list. Its parts are loaded with it (nothing in the game constructs one).
class FxDropDownBox : public FxWidget {
    NiDeclareRTTI;

public:
    virtual ~FxDropDownBox() {
    }
    static NiObject* CreateObject();
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    // And the parts' too.
    virtual void SetEnabled(bool enabled);
    // The listener first: when it takes the event (true) that is all. The button shows / hides the list, a selection
    // in the list (FXE_Select) is shown and hides it, the wheel over the shown selection moves it.
    virtual bool OnEvent(FxWidget* widget, int event, int arg1, int arg2);
    // To the list while it is shown.
    virtual bool OnKey(int key, bool shift);

    FxButton* m_button;
    FxListBox* m_display;  // one line: the selected item
    FxListBox* m_list;     // shown (not app-culled) while open

protected:
    FxDropDownBox() : FxWidget((const char*)-1, NULL, 0.0f, 0.0f, 0.0f, 1.0f, NULL) {
    }

private:
    // Selects the item and hides the list; nothing for an index out of range.
    void Select(int index);
    // The index of the list's selected item, -1 for none.
    int GetSelectedIndex() const;
};

#endif
