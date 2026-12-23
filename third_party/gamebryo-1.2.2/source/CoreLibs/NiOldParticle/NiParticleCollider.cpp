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

#include "NiParticleCollider.h"
#include "NiParticleSystemController.h"
#include <NiMatrix3.h>

NiImplementRTTI(NiParticleCollider, NiParticleModifier);

//---------------------------------------------------------------------------
NiParticleCollider::NiParticleCollider()
{
    m_fBounce = 1.0f;

    m_bSpawnOnCollide = false;
    m_bDieOnCollide = false;
    
    m_kCollisionPoint = NiPoint3::ZERO;
    m_fCollisionTime = 0.0f;
}
//---------------------------------------------------------------------------
void NiParticleCollider::AddToTarget(NiParticleSystemController* pkTarget)
{
    m_pkTarget = pkTarget;

    // Make sure it's not already on the list;
    NiParticleCollider* pkList = m_pkTarget->m_spParticleColliders;
    while (pkList)
    {
        if (pkList == this)
        {
            return;
        }

        pkList = (NiParticleCollider*)pkList->GetNext();
    }

    // Prepend the collider to the list
    m_spNext = m_pkTarget->m_spParticleColliders;
    m_pkTarget->m_spParticleColliders = this;
}
//---------------------------------------------------------------------------
void NiParticleCollider::RemoveFromTarget(NiParticleSystemController* pkTarget)
{
    NiParticleCollider* pkList = m_pkTarget->m_spParticleColliders;
    if (!pkList)
    {
        return;
    }

    if (pkList == this)
    {
        NiParticleColliderPtr spTemp = pkList;
        m_pkTarget->m_spParticleColliders = 
            (NiParticleCollider*)pkList->GetNext();
        spTemp = 0;
        return;
    }

    NiParticleCollider* pkNext = (NiParticleCollider*)pkList->GetNext();
    while (pkNext)
    {
        if (pkNext == this)
        {
            NiParticleColliderPtr spTemp = pkNext;
            pkList->SetNext(pkNext->GetNext());
            spTemp = 0;
            return;
        }

        pkList = pkNext;
        pkNext = (NiParticleCollider*)pkList->GetNext();
    }
}
//---------------------------------------------------------------------------
bool NiParticleCollider::Update(float fTime, 
    NiPerParticleData* pkCurrentParticle)
{
    // Update position
    NiPoint3* pkParticlePos = m_pkTarget->GetParticlePosition(
        pkCurrentParticle->m_usIndex);
    *pkParticlePos = m_kCollisionPoint;

    if (m_bSpawnOnCollide)
    {
        m_pkTarget->SpawnParticles(fTime, m_fCollisionTime, pkCurrentParticle);
    }

    if (m_bDieOnCollide)
    {
        m_pkTarget->RemoveParticle(pkCurrentParticle);
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
void NiParticleCollider::CopyMembers(NiParticleCollider* pkDest,
    NiCloningProcess& kCloning)
{
    NiParticleModifier::CopyMembers(pkDest, kCloning);
    
    pkDest->m_fBounce = m_fBounce;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiParticleCollider::LoadBinary(NiStream& kStream)
{
    NiParticleModifier::LoadBinary(kStream);

    NiStreamLoadBinary(kStream,m_fBounce);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(4, 2, 0, 2))
    {
        NiBool bSpawnOnCollide = m_bSpawnOnCollide;
        NiBool bDieOnCollide = m_bDieOnCollide;
        NiStreamLoadBinary(kStream, bSpawnOnCollide);
        NiStreamLoadBinary(kStream, bDieOnCollide);
        m_bSpawnOnCollide = (bSpawnOnCollide != 0);
        m_bDieOnCollide = (bDieOnCollide != 0);
    }
}
//---------------------------------------------------------------------------
void NiParticleCollider::LinkObject(NiStream& kStream)
{
    NiParticleModifier::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiParticleCollider::RegisterStreamables(NiStream& kStream)
{
    return NiParticleModifier::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiParticleCollider::SaveBinary(NiStream& kStream)
{
    NiParticleModifier::SaveBinary(kStream);

    NiStreamSaveBinary(kStream,m_fBounce);
    NiBool bSpawnOnCollide = m_bSpawnOnCollide;
    NiBool bDieOnCollide = m_bDieOnCollide;
    NiStreamSaveBinary(kStream, bSpawnOnCollide);
    NiStreamSaveBinary(kStream, bDieOnCollide);
}
//---------------------------------------------------------------------------
bool NiParticleCollider::IsEqual(NiObject* pkObject)
{
    if (!NiParticleModifier::IsEqual(pkObject))
        return false;

    NiParticleCollider* pkCollider = (NiParticleCollider*) pkObject;

    if (m_fBounce != pkCollider->m_fBounce)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

