#include "render/ShaderChoice.h"

#include <string.h>

#include <NiDX9Renderer.h>
#include <NiShaderFactory.h>

#include "render/Renderer.h"
#include "render/SceneGraph.h"

ShaderChoice** g_shaderChoices;

bool ShaderChoice::Attach(NiGeometry* geometry, unsigned int implementation) {
    if (m_shaderName == NULL) {
        return false;
    }
    return NiShaderFactory::AttachShader(geometry, m_shaderName, implementation);
}

bool ShaderChoice::AttachAll(NiAVObject* object, unsigned int implementation) {
    if (m_shaderName == NULL) {
        return false;
    }
    return AttachShaderTree(m_shaderName, implementation, object);
}

bool ShaderChoice::Detach(NiGeometry* geometry, unsigned int implementation) {
    NiShader* shader = geometry->GetShader();
    if (shader != NULL && strcmp(shader->GetName(), m_shaderName) == 0 &&
        shader->GetImplementation() == implementation) {
        return NiShaderFactory::DetachShader(geometry);
    }
    return false;
}

bool ShaderChoice::DetachAll(NiAVObject* object, unsigned int implementation) {
    return DetachShaderTree(m_shaderName, implementation, object);
}

// The device's number of texture stages a pass can use; a renderer that is not Direct3D 9 counts as enough.
static __forceinline bool HasTextureStages(unsigned int stages) {
    NiDX9Renderer* renderer = NiDynamicCast(NiDX9Renderer, g_spRenderer);
    return renderer == NULL || renderer->GetDeviceCaps()->MaxSimultaneousTextures >= stages;
}

EnvironmentMapShaderChoice::EnvironmentMapShaderChoice() {
    m_shaderName = HasTextureStages(3) ? "EnvironmentMapNSF" : "EnvMapMultiPassNSF";
}

ShipHullShaderChoice::ShipHullShaderChoice() {
    unsigned int vertexShader;
    unsigned int pixelShader;
    Renderer::Get();
    GetSupportedShaderVersions(&vertexShader, &pixelShader);
    m_shaderName = pixelShader >= 10 ? "TShipHull_11" : NULL;
}

OceanWaterShaderChoice::OceanWaterShaderChoice() {
    unsigned int vertexShader;
    unsigned int pixelShader;
    Renderer::Get();
    GetSupportedShaderVersions(&vertexShader, &pixelShader);
    if (pixelShader < 14) {
        m_shaderName = "TOceanWater_11";
    } else if (pixelShader < 20) {
        m_shaderName = "TOceanWater_14";
    } else {
        m_shaderName = "TOceanWater_20";
    }
}

SailShaderChoice::SailShaderChoice() {
    m_shaderName = HasTextureStages(4) ? "SailShaderNSF" : "SailShaderNSF_MultiPass";
}
