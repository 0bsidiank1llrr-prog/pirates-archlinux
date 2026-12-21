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

#include "NiCamera.h"
#include "NiParticles.h"

NiImplementRTTI(NiParticles, NiGeometry);

//---------------------------------------------------------------------------
NiParticles::NiParticles(unsigned short usVertices, NiPoint3* pVertex, 
    NiPoint3* pNormal, NiColorA* pColor, NiQuaternion* pkRots) : 
    NiGeometry(new NiParticlesData(usVertices, pVertex, pNormal, pColor, 
    pkRots))
{
    /* */
}
//---------------------------------------------------------------------------
NiParticles::NiParticles(NiParticlesData* pModelData)
    : NiGeometry(pModelData)
{
    /* */
}
//---------------------------------------------------------------------------
NiParticles::NiParticles()
{
    /* */
}
//---------------------------------------------------------------------------
void NiParticles::RenderImmediate(NiRenderer* pkRenderer)
{
    NiGeometry::RenderImmediate(pkRenderer);

    // render the object
    pkRenderer->RenderPoints(this);
}
//---------------------------------------------------------------------------
void NiParticles::UpdateEffectsDownward(NiDynamicEffectState* pParentState)
{
    if(pParentState)
    {
        // Make sure NiLines and NiParticles only have lights
        if (pParentState->GetProjLightHeadPos() ||
            pParentState->GetProjShadowHeadPos() ||
            pParentState->GetEnvironmentMap() ||
            pParentState->GetFogMap())
        {
            m_spEffectState = new NiDynamicEffectState;
            NiDynEffectStateIter pIter = pParentState->GetLightHeadPos();

            while(pIter)
            {
                NiLight* pLight = pParentState->GetNextLight(pIter);
                m_spEffectState->AddEffect((NiDynamicEffect*)pLight);
            }
        }
        else
        {
            m_spEffectState = pParentState;
        }
    }
    else
    {
        // DO NOT change the cached effect state - there is no point in
        // ever having this be NULL - all NULL's are the same as-is
        m_spEffectState = NULL;   
    }
}
//---------------------------------------------------------------------------
void NiParticles::CalculateConsistency(bool bTool)
{
    m_spModelData->SetConsistency(NiGeometryData::VOLATILE);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiParticles::CreateClone(
    NiCloningProcess& kCloning)
{
    NiParticles* pParticles = new NiParticles;
    CopyMembers(pParticles, kCloning);
    return pParticles;
}
//---------------------------------------------------------------------------
void NiParticles::CopyMembers(NiParticles* pDest,
    NiCloningProcess& kCloning)
{
    NiGeometry::CopyMembers(pDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiParticles::CreateObject()
{
    return new NiParticles;
}
//---------------------------------------------------------------------------
void NiParticles::LoadBinary(NiStream& stream)
{
    NiGeometry::LoadBinary(stream);
}
//---------------------------------------------------------------------------
void NiParticles::LinkObject(NiStream& stream)
{
    NiGeometry::LinkObject(stream);
}
//---------------------------------------------------------------------------
bool NiParticles::RegisterStreamables(NiStream& stream)
{
    return NiGeometry::RegisterStreamables(stream);
}
//---------------------------------------------------------------------------
void NiParticles::SaveBinary(NiStream& stream)
{
    NiGeometry::SaveBinary(stream);
}
//---------------------------------------------------------------------------
bool NiParticles::IsEqual(NiObject* pObject)
{
    return NiGeometry::IsEqual(pObject);
}
//---------------------------------------------------------------------------
void NiParticles::GetViewerStrings(NiTArray<char*>* pStrings)
{
    NiGeometry::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiParticles::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
