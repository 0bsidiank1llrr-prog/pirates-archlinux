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

#include "NiParticleMeshesData.h"

NiImplementRTTI(NiParticleMeshesData,NiParticlesData);

//---------------------------------------------------------------------------
NiParticleMeshesData::NiParticleMeshesData(unsigned short usVertices, 
    NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor,
    NiQuaternion* pkRots)
    :
    NiParticlesData(usVertices,pkVertex,pkNormal,pkColor, pkRots)
{
    m_spParticleMeshes = new NiNode();
    m_bNeedsPropertyEffectUpdate = false;
}
//---------------------------------------------------------------------------
NiParticleMeshesData::NiParticleMeshesData()
{
    m_spParticleMeshes = new NiNode();
    m_bNeedsPropertyEffectUpdate = false;
}
//---------------------------------------------------------------------------
NiParticleMeshesData::~NiParticleMeshesData()
{
    m_spParticleMeshes = 0;
}
//---------------------------------------------------------------------------
void NiParticleMeshesData::SetMeshAt(unsigned short usIndex, 
    NiAVObject* pkMesh)
{
    assert(usIndex < m_usVertices);

    m_spParticleMeshes->SetAt(usIndex, pkMesh);
    m_bNeedsPropertyEffectUpdate = true;
}
//---------------------------------------------------------------------------
void NiParticleMeshesData::SetActiveVertexCount(unsigned short usActive)
{
    for (unsigned short i = usActive; i < m_usActive; i++)
    {
        m_spParticleMeshes->DetachChildAt(i);
    }

    NiParticlesData::SetActiveVertexCount(usActive);
}
//---------------------------------------------------------------------------
void NiParticleMeshesData::RemoveParticle(unsigned short usParticle)
{
    unsigned short usLastParticle = m_usActive - 1;
    if (usParticle == usLastParticle)
    {
        m_spParticleMeshes->DetachChildAt(usLastParticle);
    }
    else
    {
        NiAVObjectPtr spLastMesh = 
            m_spParticleMeshes->DetachChildAt(usLastParticle);
        m_spParticleMeshes->DetachChildAt(usParticle);
        m_spParticleMeshes->SetAt(usParticle, spLastMesh);
        spLastMesh = 0;
    }

    NiParticlesData::RemoveParticle(usParticle);
}
//---------------------------------------------------------------------------
void NiParticleMeshesData::UpdateParticles()
{
    for (unsigned int i = 0; i < m_usActive; i++)
    {
        NiAVObject* pkMesh = m_spParticleMeshes->GetAt(i);
        if (pkMesh)
        {
            pkMesh->SetTranslate(m_pkVertex[i]);
            if (m_pkRotations)
                pkMesh->SetRotate(m_pkRotations[i]);
            pkMesh->SetScale(m_pfSizes[i] * m_pfRadii[i]);
        }
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiParticleMeshesData::CreateObject()
{
#ifndef T3D_NO_NIF_CONVERSION
// We now create an NiParticlesData object when in the old system, we
// would have created an NiRotatingParticlesData object
// Because the NiRotatingParticlesData added an optional array of 
// rotations, we need to flag the new NiParticlesData object inside a
// new creation function, so that inside of NiParticlesData::LoadBinary,
// we can look for the optional array of quaternions.
    NiParticleMeshesData* pkData = new NiParticleMeshesData;
    pkData->m_bIsOldRotatingParticlesObject = true;

    return pkData;
#else
    return new NiParticleMeshesData;
#endif
}
//---------------------------------------------------------------------------
void NiParticleMeshesData::LoadBinary (NiStream& kStream)
{
    NiParticlesData::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_spParticleMeshes    
}
//---------------------------------------------------------------------------
void NiParticleMeshesData::LinkObject(NiStream& kStream)
{
    NiParticlesData::LinkObject(kStream);

    m_spParticleMeshes = (NiNode*) kStream.GetObjectFromLinkID();
}
//---------------------------------------------------------------------------
bool NiParticleMeshesData::RegisterStreamables(NiStream& kStream)
{
    if (!NiParticlesData::RegisterStreamables(kStream))
    {
        return false;
    }

    m_spParticleMeshes->RegisterStreamables(kStream);

    return true;
}
//---------------------------------------------------------------------------
void NiParticleMeshesData::SaveBinary(NiStream& kStream)
{
    NiParticlesData::SaveBinary(kStream);

    NiNode* pkNode = m_spParticleMeshes;
    kStream.SaveLinkID(pkNode);
}
//---------------------------------------------------------------------------
bool NiParticleMeshesData::IsEqual(NiObject* pkObject)
{
    if (!NiParticlesData::IsEqual(pkObject))
        return false;

    NiParticleMeshesData* pkPart = (NiParticleMeshesData*) pkObject;

    if (!m_spParticleMeshes->IsEqual(pkPart->m_spParticleMeshes))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiParticleMeshesData::GetViewerStrings (NiTArray<char*>* pkStrings)
{
    NiParticlesData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiParticleMeshesData::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
