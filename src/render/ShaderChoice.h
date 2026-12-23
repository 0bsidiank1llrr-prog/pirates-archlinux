#ifndef RENDER_SHADERCHOICE_H
#define RENDER_SHADERCHOICE_H

#include <NiGeometry.h>

// The shader a kind of surface uses, chosen by the device's capabilities when it is made (one vtable for the four
// kinds below). InitEngine makes one of each into g_shaderChoices, in this order; deleted without a destructor.
class ShaderChoice {
public:
    ShaderChoice() : m_shaderName(NULL) {
    }

    // False when there is no shader for the device.
    virtual bool Attach(NiGeometry* geometry, unsigned int implementation);
    // To the geometry under object.
    virtual bool AttachAll(NiAVObject* object, unsigned int implementation);
    // Only when the geometry has this shader and implementation.
    virtual bool Detach(NiGeometry* geometry, unsigned int implementation);
    virtual bool DetachAll(NiAVObject* object, unsigned int implementation);

    const char* m_shaderName;  // NULL for none
};
// "SailShaderNSF", or "SailShaderNSF_MultiPass" below 4 texture stages.
class SailShaderChoice : public ShaderChoice {
public:
    SailShaderChoice();
};
// "TOceanWater_11" / "_14" / "_20" by the pixel shader version.
class OceanWaterShaderChoice : public ShaderChoice {
public:
    OceanWaterShaderChoice();
};
// "TShipHull_11", or none below pixel shader 1.0.
class ShipHullShaderChoice : public ShaderChoice {
public:
    ShipHullShaderChoice();
};
// "EnvironmentMapNSF", or "EnvMapMultiPassNSF" below 3 texture stages.
class EnvironmentMapShaderChoice : public ShaderChoice {
public:
    EnvironmentMapShaderChoice();
};
enum {
    SHADER_CHOICE_SAIL = 0,
    SHADER_CHOICE_OCEAN_WATER = 1,
    SHADER_CHOICE_SHIP_HULL = 2,
    SHADER_CHOICE_ENVIRONMENT_MAP = 3,
    SHADER_CHOICE_COUNT = 4,
};
extern ShaderChoice** g_shaderChoices;  // new[SHADER_CHOICE_COUNT]

#endif
