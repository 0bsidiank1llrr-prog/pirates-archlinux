// FInterfaceAccumulator's members (the class is declared with the widgets that use it, ui/FxWidgets.h).
#include "ui/FxWidgets.h"

#include <new>

#include "game/GameGlobals.h"
#include "render/Renderer.h"

NiImplementRTTI(FInterfaceAccumulator, NiAlphaAccumulator);

FInterfaceAccumulator::~FInterfaceAccumulator() {
    if (m_pClipRects != NULL) {
        delete[] m_pClipRects;
    }
}

void FInterfaceAccumulator::FinishAccumulating() {
    if (m_pkCamera == NULL) {
        return;
    }
    Sort();
    m_iCurrItem = m_iNumItems - 1;
    NiGeometry* object = m_iCurrItem >= 0 ? m_ppkItems[m_iCurrItem] : NULL;
    NiRenderer* renderer = m_pkCamera->GetRenderer();
    while (object != NULL) {
        if (m_pClipRects[m_iCurrItem].right != 0) {
            Renderer::Get()->GetDevice()->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
            Renderer::Get()->GetDevice()->SetScissorRect(&m_pClipRects[m_iCurrItem]);
        } else {
            Renderer::Get()->GetDevice()->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
        }
        object->RenderImmediate(renderer);
        m_iCurrItem--;
        object = m_iCurrItem >= 0 ? m_ppkItems[m_iCurrItem] : NULL;
    }
    Renderer::Get()->GetDevice()->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
    m_kItems.RemoveAll();
    for (unsigned int i = 0; i < m_clipRects.GetSize(); i++) {
        if (m_clipRects.GetAt(i) != NULL) {
            delete m_clipRects.GetAt(i);
        }
    }
    m_clipRects.RemoveAll();
    NiAccumulator::FinishAccumulating();
}

void FInterfaceAccumulator::Sort() {
    m_iNumItems = m_kItems.GetSize();
    if (m_iNumItems == 0) {
        return;
    }
    if (m_iNumItems > m_iMaxItems) {
        delete[] m_ppkItems;
        if (m_pClipRects != NULL) {
            delete[] m_pClipRects;
        }
        m_iMaxItems = m_iNumItems;
        m_ppkItems = new NiGeometry*[m_iMaxItems];
        m_pClipRects = new RECT[m_iMaxItems];
        delete[] m_pfDepths;
        m_pfDepths = new float[m_iMaxItems];
    }
    NiPoint3 viewDirection = m_pkCamera->GetWorldDirection();
    NiTListIterator pos = m_kItems.GetHeadPos();
    for (int i = 0; i < m_iNumItems; i++) {
        m_ppkItems[i] = m_kItems.GetNext(pos);
        m_pClipRects[i] = *m_clipRects.GetAt(i);
        m_pfDepths[i] = m_ppkItems[i]->GetWorldBound().GetCenter() * viewDirection;
    }
    SortObjectsByDepth(0, m_iNumItems - 1);
}

void FInterfaceAccumulator::SortObjectsByDepth(int l, int r) {
    while (r > l) {
        int i = l - 1;
        int j = r + 1;
        float pivot = ChoosePivot(l, r);
        for (;;) {
            do {
                j--;
            } while (pivot < m_pfDepths[j]);
            do {
                i++;
            } while (m_pfDepths[i] < pivot);
            if (i < j) {
                NiGeometry* object = m_ppkItems[i];
                m_ppkItems[i] = m_ppkItems[j];
                m_ppkItems[j] = object;
                RECT clipRect = m_pClipRects[i];
                m_pClipRects[i] = m_pClipRects[j];
                m_pClipRects[j] = clipRect;
                float depth = m_pfDepths[i];
                m_pfDepths[i] = m_pfDepths[j];
                m_pfDepths[j] = depth;
            } else {
                break;
            }
        }
        if (j == r) {
            r = j - 1;
        } else {
            SortObjectsByDepth(l, j);
            l = j + 1;
        }
    }
}

bool FInterfaceAccumulator::RegisterObject(NiGeometry* object) {
    RECT* clipRect = new RECT;
    m_kItems.AddTail(object);
    clipRect->left = g_interfaceClipRect[0];
    clipRect->top = g_interfaceClipRect[1];
    clipRect->right = g_interfaceClipRect[2];
    clipRect->bottom = g_interfaceClipRect[3];
    m_clipRects.Add(clipRect);
    return true;
}
