#include "render/FPropertyOverrideAccumulator.h"

#include <NiCamera.h>
#include <NiDynamicEffectState.h>

NiImplementRTTI(FPropertyOverrideAccumulator, NiAccumulator);

FPropertyOverrideAccumulator::~FPropertyOverrideAccumulator()
{
    while (m_properties.GetSize() != 0) {
        m_properties.RemoveHead();
    }
}

bool FPropertyOverrideAccumulator::RegisterObject(NiGeometry* object)
{
    m_objects.AddTail(object);
    return true;
}

void FPropertyOverrideAccumulator::FinishAccumulating()
{
    NiRenderer* renderer = m_pkCamera->GetRenderer();
    while (m_objects.GetSize() != 0) {
        NiGeometry* object = m_objects.RemoveHead();
        SwapProperties(object->GetPropertyState(), m_properties);
        NiDynamicEffectStatePtr spEffects = object->GetEffectState();
        object->SetEffectState(NULL);
        object->RenderImmediate(renderer);
        object->SetEffectState(spEffects);
        SwapProperties(object->GetPropertyState(), m_properties);
    }
    NiAccumulator::FinishAccumulating();
}

NiObject* FPropertyOverrideAccumulator::CreateClone(NiCloningProcess& cloning)
{
    FPropertyOverrideAccumulator* clone = new FPropertyOverrideAccumulator;
    CopyMembers(clone, cloning);
    return clone;
}

void FPropertyOverrideAccumulator::SwapProperties(NiPropertyState* state, NiTPointerList<NiPropertyPtr>& properties)
{
    if (properties.GetSize() == 0) {
        return;
    }
    NiTListIterator pos = properties.GetHeadPos();
    while (pos != NULL) {
        NiTListIterator current = pos;
        NiPropertyPtr spProperty = properties.GetNext(pos);
        int type = spProperty->Type();
        properties.InsertBefore(current, (*state)[type]);
        properties.RemovePos(current);
        (*state)[type] = spProperty;
    }
}
