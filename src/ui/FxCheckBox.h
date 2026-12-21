#ifndef UI_FXCHECKBOX_H
#define UI_FXCHECKBOX_H

#include "render/FAnimation.h"
#include "ui/FxWidgetBase.h"

// A check box (the image names the class "FxCheckBox"): a .kfm model that plays one sequence when it is checked and
// another when it is cleared; a click on it toggles it. The sequences are not set by the constructor: the caller
// sets them.
class FxCheckBox : public FxWidget {
    NiDeclareRTTI;

public:
    FxCheckBox(const char* name, const char* modelPath, float x, float y, float z, float scale, FxWidget* parent);
    virtual ~FxCheckBox() {
    }

    static NiObject* CreateObject();
    virtual void LoadBinary(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool OnEvent(FxWidget* widget, int event, int arg1, int arg2);

    // Plays the sequence of the new state.
    void SetChecked(int checked) {
        if (m_checked != checked) {
            m_checked = checked;
            m_animation->Play(m_sequence[checked], 1.0f, 0, 0, 1.0f);
        }
    }

    int m_checked;      // 1 when checked; saved
    int m_sequence[2];  // played on clearing, on checking; saved

protected:
    FxCheckBox() : FxWidget((const char*)-1, NULL, 0.0f, 0.0f, 0.0f, 1.0f, NULL) {
    }
};
typedef NiPointer<FxCheckBox> FxCheckBoxPtr;

#endif
