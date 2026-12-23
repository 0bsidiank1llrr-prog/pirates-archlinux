#ifndef RENDER_FPROPERTYOVERRIDEACCUMULATOR_H
#define RENDER_FPROPERTYOVERRIDEACCUMULATOR_H

#include <NiAccumulator.h>
#include <NiGeometry.h>
#include <NiProperty.h>
#include <NiPropertyState.h>
#include <NiTPointerList.h>

// An accumulator that draws each object with some of its properties replaced by its own (the image names it in
// its type record). render/ShadowProjector draws its model with one: flat, light grey, untextured.
class FPropertyOverrideAccumulator : public NiAccumulator {
    NiDeclareRTTI;

public:
    FPropertyOverrideAccumulator() {}
    virtual ~FPropertyOverrideAccumulator();

    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Draws the objects in the order they came, each with the override properties swapped into its property state
    // and with no dynamic effects; then puts its properties and effects back.
    virtual void FinishAccumulating();
    virtual bool RegisterObject(NiGeometry* object);

    // Puts the property in front of the ones already added.
    void AddProperty(NiProperty* property) {
        m_properties.AddHead(property);
    }
    // Exchanges each property of the list with the state's property of the same type.
    static void SwapProperties(NiPropertyState* state, NiTPointerList<NiPropertyPtr>& properties);

    NiTPointerList<NiPropertyPtr> m_properties;
    NiTPointerList<NiGeometry*> m_objects;  // registered, not drawn yet
};
NiSmartPointer(FPropertyOverrideAccumulator);

#endif
