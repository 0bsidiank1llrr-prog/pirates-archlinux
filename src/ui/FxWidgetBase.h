#ifndef UI_FXWIDGETBASE_H
#define UI_FXWIDGETBASE_H

#include <NiNode.h>
#include <NiPoint3.h>
#include <NiRect.h>

#include "game/GameTypes.h"

class FAnimation;
class FxBoundingBox;
class FxWidget;
class FxWidgetManager;
class NiCamera;

// What a widget reports to its listener (FxWidget::OnEvent). Provisional names except where a reader is cited.
enum eFxWidgetEvent {
    FXE_Click = 0,        // left button released over it, or the right or middle button released
    FXE_DoubleClick = 1,  // any button double-clicked
    FXE_Press = 2,        // a button plays its "down" sequence (1)
    FXE_Release = 3,      // and its normal one (0) again
    FXE_Enter = 4,        // the mouse came over it
    FXE_Leave = 5,
    FXE_Key = 6,          // a key while it has the focus (the key is the event's first argument)
    FXE_WheelUp = 7,      // a scrollbar steps back
    FXE_WheelDown = 8,    // and forward
    FXE_StepX = 9,        // a drag widget was dragged past steps (the count, negative back, is the first argument)
    FXE_StepY = 10,
    FXE_Select = 11,      // a list's line was chosen (its index is the first argument)
    FXE_MouseMove = 13,
    FXE_MouseWheel = 14,
    FXE_XButtonDown = 15,
};

// The mouse input a widget gets (FxWidget::OnMouse): one bit for the window message, 0x1000 << (message -
// WM_MOUSEFIRST), or'ed with the low 12 bits of its wParam (the MK_ button and key state).
enum eFxMouseFlags {
    FXM_KeyStateMask = 0xfff,
    FXM_RightHeld = 0x2,  // MK_RBUTTON
    FXM_Move = 0x1000,
    FXM_LeftDown = 0x2000,
    FXM_LeftUp = 0x4000,
    FXM_LeftDoubleClick = 0x8000,
    FXM_RightDown = 0x10000,
    FXM_RightUp = 0x20000,
    FXM_RightDoubleClick = 0x40000,
    FXM_MiddleDown = 0x80000,
    FXM_MiddleUp = 0x100000,
    FXM_MiddleDoubleClick = 0x200000,
    FXM_Wheel = 0x400000,
    FXM_XDown = 0x800000,
};

// FxWidget::m_state, what the widget's model is showing; each state has a sequence of the model's .kfm in
// FxWidget::m_sequences (-1: none). Provisional names, from what sets each one.
enum eFxWidgetState {
    FXS_None = -1,
    FXS_Normal = 0,
    FXS_Focused = 1,
    FXS_Unfocused = 2,
    FXS_Pressed = 3,
    FXS_Released = 4,
    FXS_RightHeld = 5,
    FXS_RightReleased = 6,
    FXS_Highlighted = 7,
    FXS_Unhighlighted = 8,
    FXS_Disabled = 9,
};

// The interface's size in its own units: the widget manager's camera shows this much at the root's distance.
const float FX_INTERFACE_WIDTH = 1024.0f;
const float FX_INTERFACE_HEIGHT = 768.0f;

// Receives a widget's events (FxWidget::m_pListener); the vtable has the destructor and OnEvent.
class FxWidgetListener {
public:
    virtual ~FxWidgetListener() {
    }
    // event: eFxWidgetEvent. false stops the event from going on to the widget's parent.
    virtual bool OnEvent(FxWidget* widget, int event, int arg1, int arg2) = 0;
};

// The game's UI element (the image names the class "FxWidget"): a scene node, optionally with a model loaded from
// a .nif or a .kfm, registered by name with a FxWidgetManager while it is shown. Every Fx* control derives from it.
//
// Positions are in interface units: x to the right, y down, z the depth. The node's translate is (x, z, -y); the
// manager's root widget sits at (-512, -384) and its camera shows 1024 x 768 units around the origin, so a widget
// under the root at (x, y) is at (x, y) on a 1024 x 768 screen whatever the window's size.
class FxWidget : public NiNode {
    NiDeclareRTTI;

public:
    // name: registered with the manager (-1: none, 0: a generated one); modelPath: a .nif, a .kfm (an animated
    // model) or a .dds, or 0. With a parent, the widget is attached to it.
    FxWidget(const char* name, const char* modelPath, float x, float y, float z, float scale, FxWidget* parent);
    virtual ~FxWidget();

    static NiObject* CreateObject();
    virtual void LoadBinary(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    // Loads the .kfm the widget was saved with and binds it to the model.
    virtual void PostLinkObject(NiStream& stream);
    // Plays the idle sequence of the state (normal or highlighted) when the model has nothing playing; nothing at
    // all while the widget is culled.
    virtual void UpdateDownwardPass(float time, bool updateControllers);

    // Child widgets draw themselves, other children are displayed; the interface's clip rectangle is cleared first.
    virtual void Draw(NiCamera* camera);
    virtual void SetEnabled(bool enabled);
    // Three empty slots: no Fx class overrides them and nothing calls them.
    virtual void Unused35(int) {
    }
    virtual void Unused36() {
    }
    virtual void Unused37() {
    }
    // Moves the widget so that it is at offset from the anchor's screen position.
    virtual void PlaceAt(const NiPoint3& offset, FxWidget* anchor);
    // MSVC puts overloaded virtuals in the vtable in reverse order: (const NiPoint3&) is the earlier slot.
    virtual void SetPosition(float x, float y, float z);
    virtual void SetPosition(const NiPoint3& position);
    virtual void Move(const NiPoint3& delta);
    virtual void AttachWidget(FxWidget* child) {
        child->AttachTo(this);
    }
    // x, y: the mouse in window pixels; flags: eFxMouseFlags. Always false.
    virtual bool OnMouse(unsigned int x, unsigned int y, unsigned int flags);
    virtual void SetMouseOver(bool over);
    // Shows or hides the highlight, gives the event to the listener and, unless it refuses it, to the parent.
    virtual bool OnEvent(FxWidget* widget, int event, int arg1, int arg2);
    virtual bool OnKey(int key, bool shift);
    virtual void SetFocus(bool focus);
    // After the manager added the widget, before it removed it.
    virtual void OnAdded() {
    }
    virtual void OnRemoved() {
    }

    // The position (the local translate) and the position on the screen (the world translate), in interface units.
    NiPoint3 GetPosition() const {
        NiPoint3 translate = GetTranslate();
        return NiPoint3(translate.x, -translate.z, translate.y);
    }
    NiPoint3 GetScreenPosition() const {
        NiPoint3 translate = GetWorldTranslate();
        return NiPoint3(translate.x, -translate.z, translate.y);
    }
    // Attaches the widget to the parent and registers it with the parent's manager.
    void AttachTo(FxWidget* parent);
    // Detaches it from its parent (and unregisters it); false when it has no parent.
    bool Detach();
    // Renames the widget (re-registering it with its manager): a generated name (from CoCreateGuid), or the name.
    void SetGeneratedName();
    void Rename(const char* name);
    // True when (x, y), in window pixels, is inside the clip rectangle of the scrollable area the widget is in (or it
    // is in none).
    bool IsInScrollClip(int x, int y);
    // The model's bounding box in interface axes (x, z, y): the box's max then its min.
    static FxBoundingBox GetBounds(NiAVObject* object);
    // Makes every light under root light target instead of what it lit (the model's lights light the widget).
    void AttachLights(NiNode* root, NiNode* target);

    int m_id;  // -1 from the constructor; saved with the widget (the map's filters set 21..24)
    bool m_passThrough;  // the hit test looks past the widget (text labels); saved
    bool m_mouseOver;
    bool m_pressed;   // the left button went down on it and has not come up; it keeps the mouse meanwhile
    bool m_disabled;  // takes no focus and only mouse moves; the pause menu plays no sounds for it; saved
    int m_state;      // eFxWidgetState
    FxWidgetListener* m_pListener;  // its events go here; the manager lists the widgets that have one
    FxWidgetManager* m_manager;     // set while the widget is registered
    // Cleared by the constructor and read nowhere in the Fx code.
    int m_unused100;
    NiPoint3 m_unused104;
    // A text label that passes its mouse input on to this widget (FxText's OnMouse / SetMouseOver); nothing in the
    // image sets it.
    FxWidget* m_label;
    int m_unused114;
    NiPoint3 m_unused118;
    NiAVObject* m_highlight;  // shown (not app-culled) while the mouse is over the widget
    // For a scrollable area: what of it shows, in pixels; the backbuffer's size from the constructor.
    NiRect<float> m_clipRect;
    float m_unused138;  // 1.0 from the constructor
    char m_kfmPath[256];       // the .kfm the model came from, without its directory once saved
    FAnimation* m_animation;   // the .kfm model's sequences
    int m_sequences[20];       // by eFxWidgetState: the .kfm sequence to play, -1 for none; saved
};
typedef NiPointer<FxWidget> FxWidgetPtr;

#endif
