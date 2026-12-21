// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
//
// This software is supplied under the terms of a license agreement or
// nondisclosure agreement with Numerical Design Limited and may not 
// be copied or disclosed except in accordance with the terms of that 
// agreement.
//
//      Copyright (c) 1996-2005 Numerical Design Limited.
//      All Rights Reserved.
//
// Numerical Design Limited, Chapel Hill, North Carolina 27514
// http://www.ndl.com

// Precompiled Header
#include "NiMainPCH.h"

#include "NiAccumulator.h"
#include "NiAVObject.h"
#include "NiRenderer.h"
#include "NiMaterialProperty.h"
#include "NiCamera.h"
#include "NiGeometry.h"
#include "NiTriShape.h"
#include "NiTriStrips.h"

NiImplementRTTI(NiRenderer, NiObject);

char NiRenderer::ms_pcErrorString[256] = "";
NiRenderer* NiRenderer::ms_pkRenderer = NULL;

//---------------------------------------------------------------------------
NiRenderer::NiRenderer()
{
    m_spAccum = 0;
    assert(ms_pkRenderer == NULL);
    ms_pkRenderer = this;
    m_bBatchRendering = false;
}
//---------------------------------------------------------------------------
NiRenderer::~NiRenderer()
{
    ms_pkRenderer = NULL;
}
//---------------------------------------------------------------------------
void NiRenderer::RemoveEffect(NiDynamicEffect* pkEffect)
{
    if (ms_pkRenderer)
        ms_pkRenderer->PurgeEffect(pkEffect);
}
//---------------------------------------------------------------------------
void NiRenderer::RemoveGeometryData(NiGeometryData* pkData)
{
    if (ms_pkRenderer)
        ms_pkRenderer->PurgeGeometryData(pkData);
}
//---------------------------------------------------------------------------
void NiRenderer::RemoveMaterial(NiMaterialProperty* pkMaterial)
{
    if (ms_pkRenderer)
        ms_pkRenderer->PurgeMaterial(pkMaterial);
}
//---------------------------------------------------------------------------
void NiRenderer::RemoveScreenTextureRendererData(
    NiScreenTexture* pkScreenTexture)
{
    if (ms_pkRenderer)
        ms_pkRenderer->PurgeScreenTextureRendererData(pkScreenTexture);
}
//---------------------------------------------------------------------------
void NiRenderer::RemoveSkinPartitionRendererData(
    NiSkinPartition* pkSkinPartition)
{
    if (ms_pkRenderer)
        ms_pkRenderer->PurgeSkinPartitionRendererData(pkSkinPartition);
}
//---------------------------------------------------------------------------
void NiRenderer::RemoveSkinInstance(NiSkinInstance* pkSkinInstance)
{
    if (ms_pkRenderer)
        ms_pkRenderer->PurgeSkinInstance(pkSkinInstance);
}
//---------------------------------------------------------------------------
void NiRenderer::RemoveScreenPolygon(NiScreenPolygon* pkPoly)
{
    if (ms_pkRenderer)
        ms_pkRenderer->PurgeScreenPolygon(pkPoly);
}
//---------------------------------------------------------------------------
void NiRenderer::PurgeAllRendererData(NiAVObject* pkScene)
{
    PurgeAllTextures(true);
    if (pkScene)
        pkScene->PurgeRendererData(this);
};
//---------------------------------------------------------------------------
bool NiRenderer::MapWindowPointToBufferPoint(unsigned int uiX,
    unsigned int uiY, float& fX, float& fY)
{
    unsigned int uiXSize = GetBackbufferWidth();
    unsigned int uiYSize = GetBackbufferHeight();

    if (uiXSize && uiYSize)
    {
        fX = (float)(uiX) / (float)uiXSize;
        fY = 1.0f - (float)(uiY) / (float)uiYSize;

        return true;
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------
void NiRenderer::BeginBatch(NiPropertyState* pkPropertyState,
        NiDynamicEffectState* pkEffectState)
{
    m_bBatchRendering = true;
    SetPropertyState(pkPropertyState);
    SetEffectState(pkEffectState);
}
//---------------------------------------------------------------------------
void NiRenderer::EndBatch()
{
    m_bBatchRendering = false;
}
//---------------------------------------------------------------------------
void NiRenderer::BatchRenderShape(NiTriShape* pkTriShape)
{
    // Property and effect states need to be set before object is drawn
    SetPropertyState(pkTriShape->GetPropertyState());
    SetEffectState(pkTriShape->GetEffectState());

    RenderShape(pkTriShape);
}
//---------------------------------------------------------------------------
void NiRenderer::BatchRenderStrips(NiTriStrips* pkTriStrips)
{
    // Property and effect states need to be set before object is drawn
    SetPropertyState(pkTriStrips->GetPropertyState());
    SetEffectState(pkTriStrips->GetEffectState());

    RenderTristrips(pkTriStrips);
}
//---------------------------------------------------------------------------
unsigned int NiRenderer::GetPrecacheFlags(const NiTexturingProperty* pkTexProp)
{
    // Initialize uiFlags to indicate that all texture coordinates can be
    // biased towards 0. Then iterate through the texture property's maps and,
    // when a map is found that uses clamped texture coordinates or has a
    // texture transform, clear the bit corresponding to that set of texture
    // coordinates.

    unsigned int uiFlags = VERTEX_FLAG_WRAP_ALL;
    const NiTArray<NiTexturingProperty::Map*>& kMaps = pkTexProp->GetMaps();

    for (unsigned int m = 0; m < kMaps.GetSize(); m++)
    {
        const NiTexturingProperty::Map* pkMap = kMaps.GetAt(m);

        if (pkMap != NULL && 
            (pkMap->GetClampMode() != NiTexturingProperty::WRAP_S_WRAP_T ||
            pkMap->GetTextureTransform() != NULL))
        {
            uiFlags &= ~(VERTEX_FLAG_WRAP_TEXTURE0 <<
                pkMap->GetTextureIndex());
        }
    }

    assert((uiFlags & ~VERTEX_FLAG_WRAP_ALL) == 0);

    return uiFlags;
}
//---------------------------------------------------------------------------
void NiRenderer::GetGeometryStats(NiGeometryData* pkGeomData, 
    unsigned int& uiFlags)
{
    uiFlags = 0;
}
//---------------------------------------------------------------------------
void NiRenderer::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiRenderer::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
void NiRenderer::_SDMShutdown()
{
    ms_pkRenderer = NULL;
}
//---------------------------------------------------------------------------
