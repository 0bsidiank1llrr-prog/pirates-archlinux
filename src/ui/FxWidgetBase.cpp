#include "ui/FxWidgetBase.h"

#include <math.h>
#include <objbase.h>
#include <stdio.h>
#include <string.h>

#include <NiDynamicEffect.h>
#include <NiKFMTool.h>
#include <NiLight.h>
#include <NiMessageBox.h>
#include <NiSearchPath.h>
#include <NiStream.h>

#include "core/AssetIndex.h"
#include "game/GameGlobals.h"
#include "render/FAnimation.h"
#include "render/Renderer.h"
#include "ui/FxPane.h"
#include "ui/FxWidgets.h"

NiImplementRTTI(FxWidget, NiNode);

static const int s_fxWidgetSequenceCount = sizeof(((FxWidget*)0)->m_sequences) / sizeof(int);

// Queues the state's sequence after the ones playing.
static __forceinline void QueueWidgetState(FxWidget* widget, int state) {
    widget->m_state = state;
    if (widget->m_animation != NULL && widget->m_sequences[state] != -1) {
        widget->m_animation->Queue(widget->m_sequences[state], 1.0f, 0, 0.0f, 1.0f);
    }
}

inline void FxWidget::Rename(const char* name) {
    FxWidgetManager* manager = m_manager;
    if (manager != NULL) {
        manager->RemoveWidget(this);
    }
    SetName(name);
    if (manager != NULL) {
        manager->AddWidget(this);
    }
}

FxWidget::FxWidget(const char* name, const char* modelPath, float x, float y, float z, float scale,
                   FxWidget* parent) {
    m_id = -1;
    m_passThrough = false;
    m_pListener = NULL;
    m_mouseOver = false;
    m_pressed = false;
    m_disabled = false;
    m_kfmPath[0] = '\0';
    m_manager = NULL;
    m_clipRect.m_left = 0.0f;
    m_clipRect.m_right = (float)Renderer::Get()->GetScreenWidth();
    m_clipRect.m_top = 0.0f;
    m_clipRect.m_bottom = (float)Renderer::Get()->GetScreenHeight();
    m_unused100 = 0;
    m_unused104 = NiPoint3::ZERO;
    m_label = NULL;
    m_unused114 = 0;
    m_unused118 = NiPoint3::ZERO;
    m_highlight = NULL;
    m_unused138 = 1.0f;
    for (int i = 0; i < s_fxWidgetSequenceCount; i++) {
        m_sequences[i] = -1;
    }
    m_state = FXS_None;
    m_animation = NULL;

    if (name == NULL) {
        SetGeneratedName();
    } else if (name != (const char*)-1) {
        Rename(name);
    }

    if (modelPath != NULL) {
        NiStream stream;
        size_t length = strlen(modelPath);
        if (_stricmp(&modelPath[length - 4], ".kfm") == 0) {
            strcpy(m_kfmPath, modelPath);
            m_animation = new FAnimation;
            m_animation->Load(m_kfmPath, 0, true);
            modelPath = m_animation->m_modelPath;
        }
        if (!stream.Load(modelPath)) {
#ifdef PIRATES_BUGFIX
            // The .kfm's model path is not the length of the .kfm's: the test read at the wrong place, past the end
            // of a shorter path.
            length = strlen(modelPath);
#endif
            if (_stricmp(&modelPath[length - 4], ".dds") != 0) {
                char message[512];
#ifdef PIRATES_MODERN
                // 1.1.2's static is the error of the last load, which is this stream's; 1.2.2 keeps it per stream.
                const char* error = stream.GetLastErrorMessage();
#else
                const char* error = NiStream::GetLastErrorMessage();
#endif
                sprintf(message, "Loading NIF.  %s: %s, kfm name:%s", error, modelPath, m_kfmPath);
                NiMessageBox(message, "FxWidget::FxWidget", NULL);
            }
            return;
        }
        NiNode* model = static_cast<NiNode*>(stream.GetObjectAt(0));
        if (m_animation != NULL) {
            m_animation->SetTarget(model->GetObjectByName(m_animation->m_pKFMTool->GetModelRoot()));
        }
        AttachChild(model, true);
        model->SetScale(NiAbs(scale));
        AttachLights(model, this);
    }
    SetPosition(x, y, z);
    UpdateProperties();
    UpdateEffects();
    Update(0.0f, true);
    if (parent != NULL) {
        AttachTo(parent);
    }
}

FxWidget::~FxWidget() {
    if (m_manager != NULL) {
        if (m_manager->m_focus == this) {
            m_manager->m_focus = NULL;
        }
        if (m_manager->m_hover == this) {
            m_manager->m_hover = NULL;
        }
    }
    if (m_animation != NULL) {
        delete m_animation;
        m_animation = NULL;
    }
}

void FxWidget::SetPosition(float x, float y, float z) {
    SetTranslate(NiPoint3(x, z, -y));
}

void FxWidget::SetPosition(const NiPoint3& position) {
    SetTranslate(NiPoint3(position.x, position.z, -position.y));
}

void FxWidget::PlaceAt(const NiPoint3& offset, FxWidget* anchor) {
    NiPoint3 anchorPosition = anchor->GetScreenPosition();
    NiPoint3 screenPosition = GetScreenPosition();
    NiPoint3 distance = screenPosition - anchorPosition;
    SetPosition(GetPosition() - distance + offset);
}

void FxWidget::Move(const NiPoint3& delta) {
    SetPosition(GetPosition() + delta);
}

void FxWidget::AttachTo(FxWidget* parent) {
    if (GetParent() != NULL && m_manager != NULL) {
        m_manager->RemoveWidget(this);
    }
    if (parent->m_manager != NULL) {
        parent->m_manager->AddWidget(this);
    }
    parent->AttachChild(this, true);
    UpdateProperties();
    UpdateEffects();
    Update(0.0f, true);
}

bool FxWidget::Detach() {
    if (GetParent() == NULL) {
        return false;
    }
    if (m_manager != NULL) {
        m_manager->DetachWidget(this);
        return true;
    }
    GetParent()->DetachChild(this);
    return true;
}

bool FxWidget::OnEvent(FxWidget* widget, int event, int arg1, int arg2) {
    if (m_mouseOver) {
        if (m_highlight != NULL && m_highlight->GetAppCulled()) {
            m_highlight->SetAppCulled(false);
        }
    } else {
        if (m_highlight != NULL && !m_highlight->GetAppCulled()) {
            m_highlight->SetAppCulled(true);
        }
    }
    if (m_pListener != NULL && !m_pListener->OnEvent(widget, event, arg1, arg2)) {
        return false;
    }
    if (GetParent() != NULL) {
        return static_cast<FxWidget*>(GetParent())->OnEvent(widget, event, arg1, arg2);
    }
    return true;
}

void FxWidget::SetEnabled(bool enabled) {
    if (enabled) {
        m_disabled = false;
        QueueWidgetState(this, FXS_Normal);
    } else {
        m_disabled = true;
        QueueWidgetState(this, FXS_Disabled);
    }
}

void FxWidget::SetMouseOver(bool over) {
    if (over) {
        m_mouseOver = true;
        if (m_animation != NULL) {
            int playing = m_animation->GetActiveSequence(0);
            if (playing == -1 || (playing != m_sequences[FXS_Pressed] && playing != m_sequences[FXS_Released])) {
                QueueWidgetState(this, FXS_Highlighted);
            }
        }
        OnEvent(this, FXE_Enter, 0, 0);
    } else {
        m_mouseOver = false;
        if (m_animation != NULL) {
            int playing = m_animation->GetActiveSequence(0);
            if (playing == -1 || (playing != m_sequences[FXS_Pressed] && playing != m_sequences[FXS_Released])) {
                QueueWidgetState(this, FXS_Unhighlighted);
            }
        }
        OnEvent(this, FXE_Leave, 0, 0);
    }
}

void FxWidget::SetFocus(bool focus) {
    int state = focus ? FXS_Focused : FXS_Unfocused;
    m_state = state;
    if (m_animation != NULL && m_sequences[state] != -1) {
        m_animation->Play(m_sequences[state], 1.0f, 1, 0, 1.0f);
    }
}

bool FxWidget::OnMouse(unsigned int x, unsigned int y, unsigned int flags) {
    int position = MAKELONG(x, y);
    if (m_disabled) {
        flags &= FXM_Move;
    }
    if (flags & FXM_LeftDown) {
        QueueWidgetState(this, FXS_Pressed);
        if (!m_pressed) {
            m_pressed = true;
        }
    } else if (flags & FXM_RightHeld) {
        QueueWidgetState(this, FXS_RightHeld);
    }
    unsigned int leftUp = flags & FXM_LeftUp;
    if (leftUp) {
        if (m_pressed) {
            QueueWidgetState(this, FXS_Released);
            m_pressed = false;
        }
    } else if (flags & FXM_RightUp) {
        QueueWidgetState(this, FXS_RightReleased);
    }
    if (leftUp || (flags & (FXM_RightUp | FXM_MiddleUp))) {
        OnEvent(this, FXE_Click, position, flags);
    }
    if (flags & (FXM_LeftDoubleClick | FXM_RightDoubleClick | FXM_MiddleDoubleClick)) {
        OnEvent(this, FXE_DoubleClick, position, flags);
    } else if (flags & FXM_Move) {
        OnEvent(this, FXE_MouseMove, position, flags);
    } else if (flags & FXM_Wheel) {
        OnEvent(this, FXE_MouseWheel, position, flags);
    } else if (flags & FXM_XDown) {
        OnEvent(this, FXE_XButtonDown, position, flags);
    }
    return false;
}

bool FxWidget::OnKey(int key, bool shift) {
    if (m_disabled) {
        return !m_passThrough;
    }
    return OnEvent(this, FXE_Key, key, 0);
}

void FxWidget::UpdateDownwardPass(float time, bool updateControllers) {
    if (GetAppCulled()) {
        return;
    }
    if (m_animation != NULL) {
        m_animation->Update(time, true);
        if (m_animation->GetActiveSequence(0) == -1) {
            if (m_mouseOver) {
                if (m_state != FXS_Highlighted) {
                    QueueWidgetState(this, FXS_Highlighted);
                }
            } else {
                QueueWidgetState(this, FXS_Normal);
            }
        }
    }
    NiNode::UpdateDownwardPass(time, updateControllers);
}

void FxWidget::AttachLights(NiNode* root, NiNode* target) {
    const NiDynamicEffectList& effects = root->GetEffectList();
    NiTListIterator pos = effects.GetHeadPos();
    while (pos != NULL) {
        NiDynamicEffect* effect = effects.GetNext(pos);
        if (effect != NULL && NiIsKindOf(NiLight, effect)) {
            effect->DetachAllAffectedNodes();
            effect->AttachAffectedNode(target);
        }
    }
    for (unsigned int i = 0; i < root->GetArrayCount(); i++) {
        NiAVObject* child = root->GetAt(i);
        if (child != NULL && NiIsKindOf(NiNode, child)) {
            AttachLights(static_cast<NiNode*>(root->GetAt(i)), target);
        }
    }
}

void FxWidget::SetGeneratedName() {
    GUID guid;
    char name[36];
    CoCreateGuid(&guid);
    sprintf(name, "%X%X%X%X", guid.Data1, guid.Data2, guid.Data3, guid.Data4);
    Rename(name);
}

FxBoundingBox FxWidget::GetBounds(NiAVObject* object) {
    FxBoundingBox box;
    box.AddObject(object, true);
    return FxBoundingBox(NiPoint3(box.m_max.x, box.m_max.z, box.m_max.y),
                         NiPoint3(box.m_min.x, box.m_min.z, box.m_min.y));
}

void FxWidget::LoadBinary(NiStream& stream) {
    NiNode::LoadBinary(stream);
    float version;
    stream.Istr().Read(&version, sizeof(version));
    stream.Istr().Read(&m_id, sizeof(m_id));
    stream.Istr().Read(&m_passThrough, sizeof(m_passThrough));
    stream.Istr().Read(&m_disabled, sizeof(m_disabled));
    stream.Istr().Read(m_sequences, sizeof(m_sequences));
    stream.Istr().Read(m_kfmPath, sizeof(m_kfmPath));
}

void FxWidget::SaveBinary(NiStream& stream) {
    NiNode::SaveBinary(stream);
    float version = 1.0f;
    stream.Ostr().Write(&version, sizeof(version));
    stream.Ostr().Write(&m_id, sizeof(m_id));
    stream.Ostr().Write(&m_passThrough, sizeof(m_passThrough));
    stream.Ostr().Write(&m_disabled, sizeof(m_disabled));
    stream.Ostr().Write(m_sequences, sizeof(m_sequences));
    // The .kfm is saved by its name only: loading looks for it along the stream's search path.
    int i;
    for (i = (int)strlen(m_kfmPath) - 1; i > 0; i--) {
        if (m_kfmPath[i] == '\\') {
            break;
        }
    }
    if (i != 0) {
#ifdef PIRATES_BUGFIX
        // strcpy within one buffer is undefined; the original's inlined copy ran forward.
        memmove(m_kfmPath, &m_kfmPath[i + 1], strlen(&m_kfmPath[i + 1]) + 1);
#else
        strcpy(m_kfmPath, &m_kfmPath[i + 1]);
#endif
    }
    stream.Ostr().Write(m_kfmPath, sizeof(m_kfmPath));
}

void FxWidget::PostLinkObject(NiStream& stream) {
    NiNode::PostLinkObject(stream);
    if (m_kfmPath[0] != '\0') {
        m_animation = new FAnimation;
        NiSearchPath* searchPath = stream.GetSearchPath();
        searchPath->SetFilePath(m_kfmPath);
        searchPath->Reset();
        char path[256];
        while (searchPath->GetNextSearchPath(path)) {
            if (AssetExists(path)) {
                m_animation->Load(path, 0, true);
                m_animation->SetTarget(GetObjectByName(m_animation->m_pKFMTool->GetModelRoot()));
                break;
            }
        }
    }
}

void FxWidget::Draw(NiCamera* camera) {
    g_interfaceClipRect[0] = 0;
    g_interfaceClipRect[2] = 0;
    g_interfaceClipRect[1] = 0;
    g_interfaceClipRect[3] = 0;
    if (GetAppCulled()) {
        return;
    }
    for (unsigned int i = 0; i < GetArrayCount(); i++) {
        NiAVObject* child = GetAt(i);
        if (child == NULL) {
            continue;
        }
        if (NiIsKindOf(FxScrollableArea, child)) {
            static_cast<FxScrollableArea*>(child)->Draw(camera);
        } else if (NiIsKindOf(FxWidget, child)) {
            static_cast<FxWidget*>(child)->Draw(camera);
        } else {
            child->Display(camera);
        }
    }
}

bool FxWidget::IsInScrollClip(int x, int y) {
    for (NiAVObject* object = this; object != NULL; object = object->GetParent()) {
        if (!NiIsKindOf(FxScrollableArea, object)) {
            continue;
        }
        FxScrollableArea* area = static_cast<FxScrollableArea*>(object);
        NiRect<float> clip = area->m_clipRect;
        if (this == area->m_scrollbars[1] || this == area->m_scrollbars[0] || GetParent() == area->m_scrollbars[1]
            || GetParent() == area->m_scrollbars[0]) {
            return true;
        }
        if (clip.m_right == 0.0f) {
            return true;
        }
        // The content's position is in interface units, the half screen and x, y in pixels: the two agree only
        // when the backbuffer is 1024 x 768.
        float left = Renderer::Get()->GetScreenWidth() / 2 + area->m_content->GetScreenPosition().x;
        float top = Renderer::Get()->GetScreenHeight() / 2 + area->m_content->GetScreenPosition().y;
        float pointX = (float)x;
        if (clip.m_left + left > pointX || left + clip.m_right < pointX) {
            return false;
        }
        float pointY = (float)y;
        if (clip.m_top + top > pointY || top + clip.m_bottom < pointY) {
            return false;
        }
        return true;
    }
    return true;
}
