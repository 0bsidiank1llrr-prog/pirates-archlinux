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
#include "NiOldParticlePCH.h"

#include "NiParticleMeshModifier.h"
#include "NiParticleSystemController.h"
#include <NiParticleMeshesData.h>

NiImplementRTTI(NiParticleMeshModifier,NiParticleModifier);

//---------------------------------------------------------------------------
NiParticleMeshModifier::~NiParticleMeshModifier()
{
    for (unsigned int i = 0; i < m_kMeshes.GetSize(); i++)
    {
        m_kMeshes.RemoveAt(i);
    }
}
//---------------------------------------------------------------------------
NiAVObjectPtr NiParticleMeshModifier::SetMeshAt(unsigned int uiIndex, 
    NiAVObject* pkMesh)
{
    if (m_kMeshes.GetSize() <= uiIndex)
    {
        m_kMeshes.SetAtGrow(uiIndex, pkMesh);
        return 0;
    }
    else
    {
        NiAVObjectPtr spFormerMesh = m_kMeshes.GetAt(uiIndex);
        m_kMeshes.SetAt(uiIndex, pkMesh);
        return spFormerMesh;
    }
}
//---------------------------------------------------------------------------
void NiParticleMeshModifier::Initialize(NiPerParticleData* pkCurrentParticle)
{
    NiParticles* pkTarget = (NiParticles*)m_pkTarget->GetTarget();

    NiParticleMeshesData* pkData = (NiParticleMeshesData*) 
        pkTarget->GetModelData();

    if (pkData)
    {
        unsigned short usGen = pkCurrentParticle->m_usGeneration;
        if (usGen >= m_kMeshes.GetSize())
            usGen = m_kMeshes.GetSize() - 1;

        NiAVObject* pkClone = (NiAVObject*) m_kMeshes.GetAt(usGen)->Clone();
        NiTimeController::StartAnimations(pkClone, 0.0f);
        pkData->SetMeshAt(pkCurrentParticle->m_usIndex, pkClone);
    }

    NiParticleModifier::Initialize(pkCurrentParticle);
}
//---------------------------------------------------------------------------
bool NiParticleMeshModifier::Update(float fTime, 
    NiPerParticleData* pkCurrentParticle)
{
    NiParticles* pkTarget = (NiParticles*)m_pkTarget->GetTarget();

    NiParticleMeshesData* pkData = (NiParticleMeshesData*) 
        pkTarget->GetModelData();

    if (pkData)
    {
        NiAVObject* pkParticle = pkData->GetMeshAt(pkCurrentParticle->m_usIndex);
        assert (pkParticle);

        pkParticle->Update(pkCurrentParticle->m_fAge);
    }

    return NiParticleModifier::Update(fTime, pkCurrentParticle);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiParticleMeshModifier::CreateClone(
    NiCloningProcess& kCloning)
{
    NiParticleMeshModifier* pkModifier = new NiParticleMeshModifier;
    CopyMembers(pkModifier, kCloning);
    return pkModifier;
}
//---------------------------------------------------------------------------
void NiParticleMeshModifier::CopyMembers(NiParticleMeshModifier* pkDest,
    NiCloningProcess& kCloning)
{
    NiParticleModifier::CopyMembers(pkDest, kCloning);

    for (unsigned int i = 0; i < m_kMeshes.GetSize(); i++)
    {
        NiAVObject* pkMesh = m_kMeshes.GetAt(i);
        if (pkMesh)
        {
            NiAVObject* pkClone = (NiAVObject*) pkMesh->CreateClone(
                kCloning);
            assert(pkClone);
            pkDest->SetMeshAt(i, pkClone);
        }
    }
}
//---------------------------------------------------------------------------
void NiParticleMeshModifier::ProcessClone(
    NiCloningProcess& kCloning)
{
    NiParticleModifier::ProcessClone(kCloning);

    for (unsigned int i = 0; i < m_kMeshes.GetSize(); i++)
    {
        NiAVObject *pkMesh = m_kMeshes.GetAt(i);
        if (pkMesh != NULL)
            pkMesh->ProcessClone(kCloning);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiParticleMeshModifier::CreateObject()
{
    return new NiParticleMeshModifier;
}
//---------------------------------------------------------------------------
void NiParticleMeshModifier::LoadBinary(NiStream& kStream)
{
    NiParticleModifier::LoadBinary(kStream);

    kStream.ReadMultipleLinkIDs();   // m_kMeshes
}
//---------------------------------------------------------------------------
void NiParticleMeshModifier::LinkObject(NiStream& kStream)
{
    NiParticleModifier::LinkObject(kStream);

    unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    m_kMeshes.SetSize(uiSize);
    for (unsigned int i = 0; i < uiSize; i++)
    {
        NiAVObject* pkMesh = (NiAVObject*)kStream.GetObjectFromLinkID();
        m_kMeshes.SetAt(i, pkMesh);
    }
}
//---------------------------------------------------------------------------
bool NiParticleMeshModifier::RegisterStreamables(NiStream& kStream)
{
    if (!NiParticleModifier::RegisterStreamables(kStream))
    {
        return false;
    }

    for (unsigned int i = 0; i < m_kMeshes.GetSize(); i++)
    {
        NiAVObject* pkMesh = m_kMeshes.GetAt(i);
        if (pkMesh)
            pkMesh->RegisterStreamables(kStream);
    }

    return true;
}
//---------------------------------------------------------------------------
void NiParticleMeshModifier::SaveBinary(NiStream& kStream)
{
    NiParticleModifier::SaveBinary(kStream);

    unsigned int uiListSize = m_kMeshes.GetSize();
    NiStreamSaveBinary(kStream, uiListSize);

    for (unsigned int i = 0; i < uiListSize; i++)
    {
        NiAVObject* pkMesh = m_kMeshes.GetAt(i);
        kStream.SaveLinkID(pkMesh);
    }
}
//---------------------------------------------------------------------------
bool NiParticleMeshModifier::IsEqual(NiObject* pkObject)
{
    if (!NiParticleModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiParticleMeshModifier* pkModifier = (NiParticleMeshModifier*)pkObject;

    if (m_kMeshes.GetSize() != pkModifier->m_kMeshes.GetSize())
    {
        return false;
    }

    for (unsigned int i = 0; i < m_kMeshes.GetSize(); i++)
    {
        NiAVObject* pkMesh1 = m_kMeshes.GetAt(i);
        NiAVObject* pkMesh2 = pkModifier->GetMeshAt(i);
        if (pkMesh1 && !pkMesh2 ||
            !pkMesh1 && pkMesh2)
        {
            return false;
        }
        if (pkMesh1 && !pkMesh1->IsEqual(pkMesh2))
        {
            return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------

