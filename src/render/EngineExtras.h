#ifndef RENDER_ENGINEEXTRAS_H
#define RENDER_ENGINEEXTRAS_H

#include <NiAVObject.h>
#include <NiCollisionData.h>
#include <NiD3DShaderDeclaration.h>
#include <NiDX9RenderTarget.h>
#include <NiDX9Renderer.h>
#include <NiDX9RenderedTextureData.h>
#include <NiDX9SourceTextureData.h>
#include <NiGeometryBufferData.h>
#include <NiParticleSystem.h>
#include <NiRefObject.h>
#include <NiRenderedTexture.h>

// What Firaxis added to the engine and the SDK headers lack (docs/engine_changes.md). Game code calls these through
// the inlines here, so that the calls name the added functions and not their nearest SDK relatives.

// NiAVObject's added virtual (slot 19, after UpdateDownwardPass, same signature): an update pass that does not
// descend into children that are app-culled.
inline void UpdateDownwardPassVisible(NiAVObject* obj, float time, bool updateControllers) {
#ifdef PIRATES_MODERN
    obj->UpdateDownwardPassVisible(time, updateControllers);  // the engine patch's virtual
#else
    // The SDK headers lack the virtual: this is UpdateDownwardPass, which also updates culled children.
    obj->UpdateDownwardPass(time, updateControllers);
#endif
}

// Drops a reference without deleting the object at zero. The game's loaders (render/Renderer's LoadNif and
// GameStream::BackgroundLoadOnExit) hold the scene across NiStream::RemoveAllObjects and give it back this way, so
// the scene leaves with no owner and the caller's smart pointer takes it. The image's code decrements the count
// directly; the SDK's NiRefObject declares it private and has no member that does this.
inline void DropReferenceKeepObject(NiRefObject* object) {
#ifdef PIRATES_MODERN
    object->DropReferenceKeepObject();  // the engine patch's member
#else
    // The count is reached by its offset, 4 (after the vtable), the same in the SDK and the image.
    --reinterpret_cast<unsigned int*>(object)[1];
#endif
}

// The size of a source texture's Direct3D texture (NiDX9SourceTextureData::m_uiFormattedSize, +0x50 in the SDK and
// the image), which render/Renderer's ListSourceTextures reads for any renderer data of a source texture. The image's
// headers let game code read it; the SDK's make it protected. Reached through a member pointer formed in a derived
// class, which C++ allows for protected members.
struct NiDX9SourceTextureDataAccess : public NiDX9SourceTextureData {
    static unsigned int NiDX9SourceTextureData::*FormattedSizeMember() {
        return &NiDX9SourceTextureDataAccess::m_uiFormattedSize;
    }
};
inline unsigned int GetFormattedSize(NiTexture::RendererData* data) {
#ifdef PIRATES_MODERN
    return static_cast<NiDX9SourceTextureData*>(data)->GetFormattedSize();  // the engine patch's getter
#else
    return static_cast<NiDX9SourceTextureData*>(data)->*NiDX9SourceTextureDataAccess::FormattedSizeMember();
#endif
}

// The Direct3D surface a rendered texture is drawn into (NiDX9RenderTarget::m_pkRenderTarget, +0xc in the SDK and
// the image, of the target its renderer data's GetTarget gives), which render/FShadowManager's BlurRenderedTexture
// stretches. The SDK makes the member protected; reached as GetFormattedSize is.
struct NiDX9RenderTargetAccess : public NiDX9RenderTarget {
    static LPDIRECT3DSURFACE9 NiDX9RenderTarget::*SurfaceMember() {
        return &NiDX9RenderTargetAccess::m_pkRenderTarget;
    }
};
inline LPDIRECT3DSURFACE9 GetRenderedTextureSurface(NiRenderedTexture* texture) {
    NiDX9RenderTarget* target = static_cast<NiDX9RenderedTextureData*>(texture->GetRendererData())->GetTarget();
#ifdef PIRATES_MODERN
    return target->GetTargetSurface();  // 1.2.2 has the public getter
#else
    return target->*NiDX9RenderTargetAccess::SurfaceMember();
#endif
}

// The earliest begin key time of the controllers of the particle systems at or under object, into time (when
// earlier than it). NiParticleSystem::FindMinBeginKeyTimeRecursive is a protected static in the SDK and 1.2.2; the
// image's game code calls it (render/SceneGraph's ParticleSystemFunctor). Reached through a derived class.
struct NiParticleSystemAccess : public NiParticleSystem {
    static void FindMinBeginKeyTime(NiAVObject* object, float& time) {
        FindMinBeginKeyTimeRecursive(object, time);
    }
};

// NiGeometryBufferData's start index (engine change 7): the first index of the index buffer the renderer draws the
// geometry's triangles from. terrain/FLandscapeCells' FTerrainTriShape is its only writer, with the first index of
// the level of detail it draws.
struct NiGeometryBufferDataAccess : public NiGeometryBufferData {
    static D3DPRIMITIVETYPE NiGeometryBufferData::*TypeMember() {
        return &NiGeometryBufferDataAccess::m_eType;
    }
};
inline void SetGeometryStartIndex(NiGeometryBufferData* buffer, unsigned int startIndex) {
#ifdef PIRATES_MODERN
    // The engine patch has no such field: 1.2.2 draws every index buffer from its first index. That is all the game
    // asks for: FTerrainTriShape's level is never changed from 0, whose first index is 0, and its render mode is
    // never chosen.
    (void)buffer;
    (void)startIndex;
#else
    // The SDK's header lacks the field; the game's engine has it where the SDK's has m_eType, which follows it.
    *reinterpret_cast<unsigned int*>(&(buffer->*NiGeometryBufferDataAccess::TypeMember())) = startIndex;
#endif
}

// ---- Vertex packing (engine change 8)

// NiD3DShaderDeclaration::PackingParameters as the game's engine has it: the SDK's members after one added first.
// The SDK's struct is one member short, so the game's packers take this one. checks/layout/Terrain.cpp pins the
// offsets.
#ifdef PIRATES_MODERN
// The engine patch adds m_eInput to the engine's own struct (and PackEntry sets it), so the packers take that one.
typedef NiD3DShaderDeclaration::PackingParameters PackingParameters;
typedef NiD3DShaderDeclaration::Packer PackingFunction;

inline PackingFunction RegisterPackingFunction(NiD3DShaderDeclaration::ShaderParameterType type,
                                               unsigned int dataType, PackingFunction packer) {
    return NiD3DShaderDeclaration::RegisterPackingFunction(type, dataType, packer);
}
#else
struct PackingParameters {
    // Added: the input of the register entry being packed (NiD3DShaderDeclaration::PackEntry copies it from
    // ShaderRegisterEntry::m_eInput). SHADERPARAM_NI_POSITION means m_pvInData is the geometry data's vertices.
    NiD3DShaderDeclaration::ShaderParameter m_eInput;
    NiD3DShaderDeclaration::ShaderParameterType m_ePackType;  // the output type
    unsigned int m_uiDataType;  // the input type, NiRendererExtraData::RED_NITYPE_*
    unsigned short m_usCount;   // vertices
    unsigned short* m_pusVertexMap;
    void* m_pvInData;
    unsigned int m_uiInSize;
    unsigned int m_uiInStride;  // bytes
    unsigned int m_uiOutSize;   // bytes per vertex; a packer returns their sum
    unsigned int m_uiOutStride;
    void* m_pvOutData;
};

// A packer: writes m_usCount vertices, returns the bytes written (m_usCount * m_uiOutSize).
typedef unsigned int (*PackingFunction)(PackingParameters& params);

// Installs the packer for an output type and an input type (RED_NITYPE_*) and returns the one it replaces; NULL
// puts the default back.
inline PackingFunction RegisterPackingFunction(NiD3DShaderDeclaration::ShaderParameterType type,
                                               unsigned int dataType, PackingFunction packer) {
    // The SDK's PackingParameters lacks m_eInput, so the SDK engine hands these packers a struct four bytes short
    // (the matching build only compiles this). RegisterPackingFunction itself is in the SDK's header and library.
    return reinterpret_cast<PackingFunction>(NiD3DShaderDeclaration::RegisterPackingFunction(
        type, dataType, reinterpret_cast<NiD3DShaderDeclaration::Packer>(packer)));
}
#endif

// NiCollisionData::SetPrecacheAttributes: the image's game code calls it (render/ModelCollision's SetCollisionBox);
// the SDK makes it protected. A derived class may call it.
struct NiCollisionDataAccess : public NiCollisionData {
    static void SetPrecacheAttributes(NiAVObject* object, CollisionMode mode) {
        // The engine patch makes it public (PIRATES_MODERN); the derived-class call works with both headers.
        NiCollisionData::SetPrecacheAttributes(object, mode);
    }
};

// NiDX9Renderer::SetD3DFilterMode: a static the image's engine has (its own function, next to GetD3DFilterMode) and
// the SDK lacks. It replaces the Direct3D filters a texturing property's filter mode stands for
// (ms_akD3DFilterMapping, protected in the SDK); render/Renderer's SetTrilinearFiltering calls it.
struct NiDX9RendererAccess : public NiDX9Renderer {
    static void SetD3DFilterMode(NiTexturingProperty::FilterMode mode, const FilterSettings& settings) {
        ms_akD3DFilterMapping[mode] = settings;
    }
};
inline void SetD3DFilterMode(NiTexturingProperty::FilterMode mode, const NiDX9Renderer::FilterSettings& settings) {
#ifdef PIRATES_MODERN
    NiDX9Renderer::SetD3DFilterMode(mode, settings);  // the engine patch's static
#else
    NiDX9RendererAccess::SetD3DFilterMode(mode, settings);
#endif
}

#endif
