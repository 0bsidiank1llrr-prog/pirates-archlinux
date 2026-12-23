#include "ui/FxDragAndDrop.h"

#include <NiStream.h>

#include "render/Renderer.h"
#include "ui/FxInputWidgets.h"
#include "ui/FxWidgets.h"

NiImplementRTTI(FxDragWidget, FxWidget);
NiImplementRTTI(FxDropDownBox, FxWidget);

void FxDragWidget::SetDragRange(const NiRect<float>& range) {
    NiPoint3 position = GetPosition();
    m_hasDragRange = true;
    SetPosition(range.m_left, range.m_top, position.z);
    m_dragY = 0.0f;
    m_dragX = 0.0f;
    m_dragRangeY = range.m_bottom - range.m_top;
    m_dragRangeX = range.m_right - range.m_left;
}

void FxDragWidget::SetStepX(int step) {
    if (m_hasDragRange && step <= m_stepCountX && step >= 0 && !m_pressed) {
        NiPoint3 position = GetPosition();
        float drag = (float)step / m_stepCountX * m_dragRangeX;
        SetPosition(drag - m_dragX + position.x, position.y, position.z);
        m_dragX = drag;
    }
}

void FxDragWidget::SetStepY(int step) {
    if (m_hasDragRange && step <= m_stepCountY && step >= 0 && !m_pressed) {
        NiPoint3 position = GetPosition();
        float drag = (float)step / m_stepCountY * m_dragRangeY;
        SetPosition(position.x, drag - m_dragY + position.y, position.z);
        m_dragY = drag;
    }
}

void FxDragWidget::StepForwardX() {
    SetStepX(GetStepX() + 1);
}

void FxDragWidget::StepBackX() {
    SetStepX(GetStepX() - 1);
}

void FxDragWidget::MoveToX(float offset) {
    if (offset < 0.0f) {
        offset = 0.0f;
    } else if (offset > m_dragRangeX) {
        offset = m_dragRangeX;
    }
    SetStepX((int)(offset / m_dragRangeX * m_stepCountX + (offset > m_dragX ? -0.5f : 0.5f)));
}

void FxDragWidget::MoveToY(float offset) {
    if (offset < 0.0f) {
        offset = 0.0f;
    } else if (offset > m_dragRangeY) {
        offset = m_dragRangeY;
    }
    SetStepY((int)(offset / m_dragRangeY * m_stepCountY + (offset > m_dragY ? -0.5f : 0.5f)));
}

void FxDragWidget::Drag(unsigned int x, unsigned int y) {
    float mouseX = (float)x / (int)g_spRenderer->GetBackbufferWidth() * FX_INTERFACE_WIDTH - m_grabX;
    float mouseY = (float)y / (int)g_spRenderer->GetBackbufferHeight() * FX_INTERFACE_HEIGHT - m_grabY;
    NiPoint3 position = GetPosition();
    float dragX;
    float dragY;
    int stepX;
    int stepY;
    if (m_hasDragRange) {
        dragX = mouseX - position.x + m_dragX;
        dragY = mouseY - position.y + m_dragY;
        stepX = GetStepX();
        stepY = GetStepY();
        if (dragY < 0.0f) {
            dragY = 0.0f;
        } else if (dragY > m_dragRangeY) {
            dragY = m_dragRangeY;
        }
        if (dragX < 0.0f) {
            dragX = 0.0f;
        } else if (dragX > m_dragRangeX) {
            dragX = m_dragRangeX;
        }
    }
    if (m_hasDragRange) {
        SetPosition(dragX - m_dragX + position.x, dragY - m_dragY + position.y, GetPosition().z);
        m_dragX = dragX;
        m_dragY = dragY;
    } else {
        SetPosition(mouseX, mouseY, GetPosition().z);
    }
    if (m_hasDragRange) {
        int stepsX = GetStepX() - stepX;
        int stepsY = GetStepY() - stepY;
        if (stepsX != 0) {
            FxWidget::OnEvent(this, FXE_StepX, stepsX, 0);
        }
        if (stepsY != 0) {
            FxWidget::OnEvent(this, FXE_StepY, stepsY, 0);
        }
    }
}

bool FxDragWidget::OnMouse(unsigned int x, unsigned int y, unsigned int flags) {
    bool wasPressed = m_pressed;
    bool result = FxWidget::OnMouse(x, y, flags);
    if (wasPressed != m_pressed) {
        float mouseX = (float)x / (int)g_spRenderer->GetBackbufferWidth() * FX_INTERFACE_WIDTH;
        float mouseY = (float)y / (int)g_spRenderer->GetBackbufferHeight() * FX_INTERFACE_HEIGHT;
        m_grabX = mouseX - GetPosition().x;
        m_grabY = mouseY - GetPosition().y;
    }
    if (m_pressed) {
        Drag(x, y);
    }
    return result;
}

// The pressed flag is saved and the range flag is not (a widget loaded with a range has m_hasDragRange unset).
void FxDragWidget::LoadBinary(NiStream& stream) {
    FxWidget::LoadBinary(stream);
    float version;
    stream.Istr().Read(&version, sizeof(version));
    stream.Istr().Read(&m_stepCountX, sizeof(m_stepCountX));
    stream.Istr().Read(&m_stepCountY, sizeof(m_stepCountY));
    stream.Istr().Read(&m_pressed, sizeof(m_pressed));
    stream.Istr().Read(&m_dragX, sizeof(m_dragX));
    stream.Istr().Read(&m_dragY, sizeof(m_dragY));
    stream.Istr().Read(&m_dragRangeX, sizeof(m_dragRangeX));
    stream.Istr().Read(&m_dragRangeY, sizeof(m_dragRangeY));
}

void FxDragWidget::SaveBinary(NiStream& stream) {
    FxWidget::SaveBinary(stream);
    float version = 1.0f;
    stream.Ostr().Write(&version, sizeof(version));
    stream.Ostr().Write(&m_stepCountX, sizeof(m_stepCountX));
    stream.Ostr().Write(&m_stepCountY, sizeof(m_stepCountY));
    stream.Ostr().Write(&m_pressed, sizeof(m_pressed));
    stream.Ostr().Write(&m_dragX, sizeof(m_dragX));
    stream.Ostr().Write(&m_dragY, sizeof(m_dragY));
    stream.Ostr().Write(&m_dragRangeX, sizeof(m_dragRangeX));
    stream.Ostr().Write(&m_dragRangeY, sizeof(m_dragRangeY));
}

void FxDropDownBox::Select(int index) {
    if (index < (int)m_list->m_items.GetEffectiveSize() && index >= 0) {
        char text[256];
        m_display->RemoveAll();
        m_list->GetItemText(index, text);
        m_display->AddItem(text, -1, NULL);
        m_list->SetAppCulled(true);
        m_list->Select(index);
    }
}

int FxDropDownBox::GetSelectedIndex() const {
    FxListBox* list = m_list;
    for (int i = 0; i < (int)list->m_items.GetSize(); i++) {
        FxText* item = list->m_items.GetAt(i);
        if (item != NULL && item == list->m_selected) {
            return i;
        }
    }
    return -1;
}

bool FxDropDownBox::OnEvent(FxWidget* widget, int event, int arg1, int arg2) {
    if (m_pListener != NULL) {
        bool handled = m_pListener->OnEvent(widget, event, arg1, arg2);
        if (handled) {
            return handled;
        }
    }
    if (widget == m_button && event == FXE_Click) {
        if (!m_list->GetAppCulled()) {
            m_list->SetAppCulled(true);
            m_manager->SetFocus(m_display);
            return true;
        }
        m_list->SetAppCulled(false);
        m_manager->SetFocus(m_list);
        return true;
    }
    if (widget == m_list || widget->GetParent() == m_list) {
        if (event != FXE_Select) {
            return false;
        }
        Select(arg1);
        m_manager->SetFocus(m_display);
    } else if (widget == m_display) {
        if (event == FXE_WheelUp) {
            Select(GetSelectedIndex() - 1);
        } else if (event == FXE_WheelDown) {
            Select(GetSelectedIndex() + 1);
        } else {
            return false;
        }
    } else {
        return FxWidget::OnEvent(widget, event, arg1, arg2);
    }
    return FxWidget::OnEvent(widget, FXE_Select, arg1, arg2);
}

bool FxDropDownBox::OnKey(int key, bool shift) {
    if (m_list != NULL && !m_list->GetAppCulled()) {
        return m_list->OnKey(key, shift);
    }
    return true;
}

void FxDropDownBox::SetEnabled(bool enabled) {
    FxWidget::SetEnabled(enabled);
    if (m_display != NULL) {
        m_display->SetEnabled(enabled);
    }
    if (m_list != NULL) {
        m_list->SetEnabled(enabled);
    }
    if (m_button != NULL) {
        m_button->SetEnabled(enabled);
    }
}

void FxDropDownBox::LoadBinary(NiStream& stream) {
    FxWidget::LoadBinary(stream);
    float version;
    stream.Istr().Read(&version, sizeof(version));
    stream.ReadLinkID();
    stream.ReadLinkID();
    stream.ReadLinkID();
}

void FxDropDownBox::SaveBinary(NiStream& stream) {
    FxWidget::SaveBinary(stream);
    float version = 1.0f;
    stream.Ostr().Write(&version, sizeof(version));
    stream.SaveLinkID(m_button);
    stream.SaveLinkID(m_display);
    stream.SaveLinkID(m_list);
}

void FxDropDownBox::LinkObject(NiStream& stream) {
    NiNode::LinkObject(stream);
    m_button = (FxButton*)stream.GetObjectFromLinkID();
    m_display = (FxListBox*)stream.GetObjectFromLinkID();
    m_list = (FxListBox*)stream.GetObjectFromLinkID();
}
