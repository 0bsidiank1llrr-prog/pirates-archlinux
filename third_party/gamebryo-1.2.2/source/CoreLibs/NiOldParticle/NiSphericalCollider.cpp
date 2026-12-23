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

#include "NiSphericalCollider.h"
#include "NiParticleSystemController.h"
#include <NiMatrix3.h>

NiImplementRTTI(NiSphericalCollider,NiParticleCollider);

//---------------------------------------------------------------------------
NiSphericalCollider::NiSphericalCollider()
    :
    m_kPosition(NiPoint3::ZERO)
{
    m_fRadius = 1.0f;
    m_fRadiusSq = 1.0f;
    m_fBounce = 1.0f;
}
//---------------------------------------------------------------------------
NiParticleCollider* NiSphericalCollider::Resolve(float fInitialTime, 
    float& fCollisionTime, NiPerParticleData* pkCurrentParticle)
{
    const float fEpsilon = 0.001f;

    NiPoint3* pkParticlePos = m_pkTarget->GetParticlePosition(
        pkCurrentParticle->m_usIndex);

    bool bCollision = false;
    // Check for initial position
    NiPoint3 kCurrentDisplacement = *pkParticlePos - m_kPosition;
    float fCurrentDistSq = kCurrentDisplacement.SqrLength();
    float fDiff = fCurrentDistSq - m_fRadiusSq;
    bool bInsideSphere = -fDiff > fEpsilon;
    if (bInsideSphere || fDiff > fEpsilon)
    {
        // Initially inside or outside sphere
        float fTime = -(pkCurrentParticle->m_kVelocity * kCurrentDisplacement);

        if (bInsideSphere || fTime > 0)
        {
            float fSpeedSq = pkCurrentParticle->m_kVelocity.SqrLength();
            fTime /= fSpeedSq;

            NiPoint3 kClosestDisplacement = *pkParticlePos + 
                fTime * pkCurrentParticle->m_kVelocity - m_kPosition;

            float fClosestDistSq = kClosestDisplacement.SqrLength();
            if (bInsideSphere || fClosestDistSq < m_fRadiusSq)
            {
                float fHalfChordDistSq = m_fRadiusSq - fClosestDistSq;

                if (bInsideSphere)
                    fTime += NiSqrt(fHalfChordDistSq / fSpeedSq);
                else
                    fTime -= NiSqrt(fHalfChordDistSq / fSpeedSq);

                if (fTime < fCollisionTime - fInitialTime)
                {
                    bCollision = true;
                    m_fCollisionTime = fCollisionTime = fInitialTime + fTime;

                    // Calculate collision Point
                    m_kCollisionPoint = *pkParticlePos +
                        fTime * pkCurrentParticle->m_kVelocity;

                }
            }
        }
    }
    else
    {
#if 0
        // Initially colliding with plane
        m_fCollisionTime = fCollisionTime = fInitialTime;
        m_kCollisionPoint = *pkParticlePos;

        // No other collisions can occur before this one
        return this;
#else
        // Do nothing - particle was likely spawned here
#endif
    }

    NiParticleCollider* pkNext = NiDynamicCast(NiParticleCollider, m_spNext);
    if (pkNext)
    {
        // Test other collisions
        NiParticleCollider* pkResult = pkNext->Resolve(fInitialTime, 
            fCollisionTime, pkCurrentParticle);

        if (pkResult)
        {
            // Other collision happened first
            return pkResult;
        }
    }

    return (bCollision? this : 0);
}
//---------------------------------------------------------------------------
bool NiSphericalCollider::Update(float fTime, 
    NiPerParticleData* pkCurrentParticle)
{
    // Update velocity
    NiPoint3 kNormal = (m_kCollisionPoint - m_kPosition) / m_fRadius;

    float fDot = pkCurrentParticle->m_kVelocity * kNormal;
    NiPoint3 kOffset = fDot * kNormal;
    pkCurrentParticle->m_kVelocity -= kOffset + kOffset;
    pkCurrentParticle->m_kVelocity *= m_fBounce;

    return NiParticleCollider::Update(fTime, pkCurrentParticle);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiSphericalCollider::CreateClone(NiCloningProcess& kCloning)
{
    NiSphericalCollider *pkCollider = new NiSphericalCollider;
    CopyMembers(pkCollider, kCloning);
    return pkCollider;
}
//---------------------------------------------------------------------------
void NiSphericalCollider::CopyMembers(NiSphericalCollider* pkDest,
    NiCloningProcess& kCloning)
{
    NiParticleCollider::CopyMembers(pkDest, kCloning);
    
    pkDest->m_fRadius = m_fRadius;
    pkDest->m_fRadiusSq = m_fRadiusSq;
    pkDest->m_kPosition = m_kPosition;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiSphericalCollider::CreateObject()
{
    return new NiSphericalCollider;
}
//---------------------------------------------------------------------------
void NiSphericalCollider::LoadBinary(NiStream& kStream)
{
    NiParticleCollider::LoadBinary(kStream);

    NiStreamLoadBinary(kStream,m_fRadius);
    m_fRadiusSq = m_fRadius * m_fRadius;
    m_kPosition.LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiSphericalCollider::LinkObject(NiStream& kStream)
{
    NiParticleCollider::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiSphericalCollider::RegisterStreamables(NiStream& kStream)
{
    return NiParticleCollider::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiSphericalCollider::SaveBinary(NiStream& kStream)
{
    NiParticleCollider::SaveBinary(kStream);

    NiStreamSaveBinary(kStream,m_fRadius);
    m_kPosition.SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiSphericalCollider::IsEqual(NiObject* pkObject)
{
    if (!NiParticleCollider::IsEqual(pkObject))
        return false;

    NiSphericalCollider* pCollider = (NiSphericalCollider*) pkObject;

    if (m_fRadius != pCollider->m_fRadius ||
        m_fRadiusSq != pCollider->m_fRadiusSq)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

