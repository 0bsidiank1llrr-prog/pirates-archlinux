#ifndef UI_FXWIDGETS_H
#define UI_FXWIDGETS_H

#include <NiAlphaAccumulator.h>
#include <NiCamera.h>
#include <NiTArray.h>
#include <NiTPointerList.h>
#include <NiTStringMap.h>
#include <windows.h>

#include "core/PathFinder.h"
#include "game/GameTypes.h"
#include "render/FAnimation.h"
#include "render/GameCamera.h"
#include "ui/FxCheckBox.h"
#include "ui/FxDragAndDrop.h"
#include "ui/FxWidgetBase.h"

class FEntity;

// A push button (the image names the class "FxButton").
// The sequences of a button's .kfm (FAnimation::Play's event codes; provisional names from the pause menu's use).
enum eFxButtonSequence {
    FXB_Normal = 0,
    FXB_Down = 1,       // the current tab, a button held down
    FXB_Clicked = 3,    // the sign-up sheet's Continue when chosen
    FXB_Highlight = 7,  // under the mouse
    FXB_Disabled = 9,
};

class FxButton : public FxWidget {
    NiDeclareRTTI;

public:
    FxButton(const char* name, const char* modelPath, float x, float y, float z, FxWidget* parent = NULL)
        : FxWidget(name, modelPath, x, y, z, 1.0f, parent) {
    }
    // At a size (the shipwright's buttons).
    FxButton(const char* name, const char* modelPath, float x, float y, float z, float scale, FxWidget* parent)
        : FxWidget(name, modelPath, x, y, z, scale, parent) {
    }
    virtual ~FxButton() {
    }

    static NiObject* CreateObject();
    // FxWidget's data and a version (1.0), which is not read back.
    virtual void LoadBinary(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);

protected:
    FxButton() : FxWidget((const char*)-1, NULL, 0.0f, 0.0f, 0.0f, 1.0f, NULL) {
    }
};

// A scrollbar (the image names the class "FxScrollbar"): a track of tiled panes, a thumb to drag and a button at each
// end. The position is a step of the thumb along the bar's axis.
class FxScrollbar : public FxWidget {
    NiDeclareRTTI;

public:
    // The files are the track's tile texture and the thumb's and the two buttons' models. height and width are the
    // bar's size in interface units; tileLength the length of one track tile along the bar, < 0 for the texture's
    // own size.
    FxScrollbar(const char* name, const char* trackTexture, const char* thumbModel, const char* upModel,
                const char* downModel, float x, float y, float z, float height, float width, float tileLength,
                FxWidget* parent, bool vertical);
    virtual ~FxScrollbar() {
    }

    static NiObject* CreateObject();
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    // The buttons step it, the thumb's steps and a click on the track move it; each step goes to the listener as
    // FXE_WheelUp / FXE_WheelDown.
    virtual bool OnEvent(FxWidget* widget, int event, int arg1, int arg2);
    // Up, Page Up and Home step back, Down, Page Down and End forward.
    virtual bool OnKey(int key, bool shift);

    // count + 1 positions, 0 .. count; the other axis has one step.
    void SetStepCount(int count);
    // The thumb's step.
    int GetStep() const;
    // One step forward / back (the thumb's step + 1 / - 1).
    void StepForward();
    void StepBack();
    void SetStep(int step) {
        if (m_vertical) {
            m_thumb->SetStepY(step);
        } else {
            m_thumb->SetStepX(step);
        }
    }

    // Children of the bar's node, which holds their references.
    FxButton* m_upButton;
    FxButton* m_downButton;
    FxDragWidget* m_thumb;
    bool m_vertical;

protected:
    FxScrollbar() : FxWidget((const char*)-1, NULL, 0.0f, 0.0f, 0.0f, 1.0f, NULL) {
    }

private:
    // Lays the track's tiles over the rectangle (interface units, around the bar's centre).
    void AddTrack(const char* texturePath, const NiRect<float>& rect, float tileLength);
    // Moves the thumb to where the track was clicked (window pixels).
    void OnTrackClick(int x, int y);
};

// The interface's sorter (the image names it "FInterfaceAccumulator"): an NiAlphaAccumulator that also keeps the
// interface's clip rectangle (g_interfaceClipRect) as it was when each object was collected, and draws each object
// with that rectangle as the device's scissor rectangle (none when its right edge is 0). Members in
// render/FInterfaceAccumulator.cpp.
class FInterfaceAccumulator : public NiAlphaAccumulator {
    NiDeclareRTTI;

public:
    FInterfaceAccumulator() : m_pClipRects(0) {
    }
    virtual ~FInterfaceAccumulator();

    virtual void FinishAccumulating();
    virtual bool RegisterObject(NiGeometry* object);
    virtual void Sort();

    // NiBackToFrontAccumulator's, moving the clip rectangles with the objects.
    void SortObjectsByDepth(int l, int r);

    NiTArray<RECT*> m_clipRects;  // per object collected, in m_kItems' order
    RECT* m_pClipRects;           // per sorted object (m_ppkItems' order)
};

// Keeps the widgets of a screen by name, gives them the mouse and draws them (a provisional name: the image names
// only FInterface, which holds one). A widget is added once built, attached under m_root by the caller, and removed
// before it is detached. Adding and removing take the widget's child widgets along. The root's camera shows the
// 1024 x 768 interface (FxWidgetBase.h).
class FxWidgetManager {
public:
    // A 45 degree camera at (0, -1024, 0) looking along +y, its frustum (-0.5 .. 0.5) x (-0.375 .. 0.375) at distance 1
    // (so 1024 x 768 units at the root's distance), near 921.6 and far 1536; the root "FullScreen" at (-512, -384).
    FxWidgetManager();
    ~FxWidgetManager();

    void AddWidget(FxWidget* widget);
    void RemoveWidget(FxWidget* widget);
    // RemoveWidget, then detaches the widget from its parent.
    void DetachWidget(FxWidget* widget);
    // Gives the widget the focus (its name must be registered; not for a disabled widget).
    void SetFocus(FxWidget* widget);
    // A left button press moves the focus to the widget under the mouse.
    void UpdateFocus(FxWidget* widget, unsigned int flags);
    // The widget under the window pixel (x, y), or NULL.
    FxWidget* HitTest(unsigned int x, unsigned int y);
    // The mouse at the window pixel (x, y); flags: eFxMouseFlags. True when it is over a widget.
    bool OnMouse(unsigned int x, unsigned int y, unsigned int flags);
    // Draws the root's widgets with the camera, the interface's sorter in place of the renderer's; clearMode (the
    // camera's Clear flags) 0 clears nothing.
    void Render(unsigned int clearMode);
    void Update(float deltaTime);

    GameCameraPtr m_spCamera;
    FxWidgetPtr m_root;  // "FullScreen", at (-512, -384); the pause menu gives it its listener
    FxWidget* m_focus;
    FxWidget* m_hover;       // the widget under the mouse
    FxWidget* m_leftDown;    // where each button went down: it gets the button's release
    FxWidget* m_middleDown;
    FxWidget* m_rightDown;
    NiTStringPointerMap<FxWidget*>* m_widgetsByName;
    NiTPointerList<FxWidgetListener*> m_listeners;  // of the registered widgets that have one
    NiTPointerList<void*> m_unused30;
    float m_time;  // the sum of Update's deltas
#ifdef PIRATES_MODERN
    double m_timeSum;  // m_time's sum kept in double (Update)
#endif
    // A model drawn with its own camera before the widgets, its animation looped; nothing in the image sets either.
    FEntity* m_pBackdropEntity;
    NiCamera* m_pBackdropCamera;  // its scene is the entity's
    NiPointer<NiAccumulator> m_spAccumulator;  // an FInterfaceAccumulator, swapped into the renderer while drawing
};

// The interface (the image names it in "FInterface::Render" / "FInterface::Update"): constructing it registers the
// Fx widget classes' loaders with NiStream. One instance, g_pInterface; the pedia makes it when it is missing and
// gives it the pause menu's widget manager.
class FInterface {
public:
    FInterface();

    // The mouse message (lParam the client position; for the wheel the screen position) to the widgets.
    bool OnMouse(UINT msg, WPARAM wParam, LPARAM lParam);
    void Render(unsigned int clearMode);
    void Update(float deltaTime);

    FxWidgetManager* m_widgets;
};

extern FInterface* g_pInterface;

#endif
