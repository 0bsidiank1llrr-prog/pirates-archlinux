#include "ui/FxCheckBox.h"

#include <NiStream.h>

#include "render/FAnimation.h"

NiImplementRTTI(FxCheckBox, FxWidget);

FxCheckBox::FxCheckBox(const char* name, const char* modelPath, float x, float y, float z, float scale,
                       FxWidget* parent)
    : FxWidget(name, modelPath, x, y, z, scale, parent) {
#ifdef PIRATES_BUGFIX
    // SetChecked compares with m_checked, which nothing has set yet: a garbage value played a garbage sequence.
    m_checked = 0;
#endif
    SetChecked(0);
}

void FxCheckBox::LoadBinary(NiStream& stream) {
    FxWidget::LoadBinary(stream);
    float version;
    stream.Istr().Read(&version, sizeof(version));
    stream.Istr().Read(&m_checked, sizeof(m_checked));
    stream.Istr().Read(m_sequence, sizeof(m_sequence));
}

void FxCheckBox::SaveBinary(NiStream& stream) {
    FxWidget::SaveBinary(stream);
    float version = 1.0f;
    stream.Ostr().Write(&version, sizeof(version));
    stream.Ostr().Write(&m_checked, sizeof(m_checked));
    stream.Ostr().Write(m_sequence, sizeof(m_sequence));
}

// The listener sees each event twice: here and again in FxWidget::OnEvent.
bool FxCheckBox::OnEvent(FxWidget* widget, int event, int arg1, int arg2) {
    bool forward = true;
    if (m_pListener != NULL) {
        forward = m_pListener->OnEvent(widget, event, arg1, arg2);
    }
    if (widget == this && event == FXE_Click) {
        SetChecked(m_checked == 0);
    }
    if (forward) {
        return FxWidget::OnEvent(widget, event, arg1, arg2);
    }
    return false;
}
