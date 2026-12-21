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

#include "NiPlanarCollider.h"
#include "NiParticleSystemController.h"
#include <NiMatrix3.h>

NiImplementRTTI(NiPlanarCollider,NiParticleCollider);

//---------------------------------------------------------------------------
NiPlanarCollider::NiPlanarCollider() 
    :
    m_kPosition(NiPoint3::ZERO), 
    m_kXAxis(NiPoint3::ZERO),
    m_kYAxis(NiPoint3::ZERO)
{
    m_fHeight = 1.0f;
    m_fWidth = 1.0f;
    m_kPlane.SetConstant(0);
    m_kPlane.SetNormal(NiPoint3::ZERO);
}
//---------------------------------------------------------------------------
NiParticleCollider* NiPlanarCollider::Resolve(float fInitialTime, 
    float& fCollisionTime, NiPerParticleData* pkCurrentParticle)
{
    const float fEpsilon = 0.001f;
    bool bCollision = false;

    NiPoint3* pkParticlePos = m_pkTarget->GetParticlePosition(
        pkCurrentParticle->m_usIndex);

    float fDistToPlane = m_kPlane.Distance(*pkParticlePos);
    if (fDistToPlane < fEpsilon && -fDistToPlane < fEpsilon)
    {
#if 1
        // Initially colliding with plane
        m_fCollisionTime = fCollisionTime = fInitialTime;
        m_kCollisionPoint = *pkParticlePos;

        // No other collisions can occur before this one
        return this;
#else
        // Do nothing - particle was likely spawned here
#endif
    }
    else
    {
        float fDeltaTime = fCollisionTime - fInitialTime;
        NiPoint3 kTravelDisplacement = 
            fDeltaTime * pkCurrentParticle->m_kVelocity;
        float fTravelDistAlongNormal = m_kPlane.GetNormal() * 
            kTravelDisplacement;
        if (fDistToPlane * (fDistToPlane + fTravelDistAlongNormal) < 0.0f)
        {
            // Collision with plane - test rectangle
            float fTimeToPlane = -fDistToPlane * fDeltaTime / 
                fTravelDistAlongNormal;

            assert (fTimeToPlane > 0.0f && fTimeToPlane < fDeltaTime);

            NiPoint3 kCollisionPoint = *pkParticlePos + 
                fTimeToPlane * pkCurrentParticle->m_kVelocity;

            // Make sure collision point is on same side of plane
            while (m_kPlane.Distance(kCollisionPoint) * fDistToPlane < 0.0f)
            {
                if (fDistToPlane < 0.0f)
                    kCollisionPoint -= fEpsilon * m_kPlane.GetNormal();
                else
                    kCollisionPoint += fEpsilon * m_kPlane.GetNormal();
            }

            // Make sure collision point is inside rectangle
            NiPoint3 kDisplacementFromCenter = kCollisionPoint - m_kPosition;
            NiPoint3 kXComponent = 
                (m_kXAxis * kDisplacementFromCenter) * m_kXAxis;
            NiPoint3 kYComponent = 
                (m_kYAxis * kDisplacementFromCenter) * m_kYAxis;

            if (kXComponent.SqrLength() < m_fWidth * m_fWidth * 0.5f &&
                kYComponent.SqrLength() < m_fHeight * m_fHeight * 0.5f)
            {
                bCollision = true;

                m_fCollisionTime = fCollisionTime = 
                    fInitialTime + fTimeToPlane;
                m_kCollisionPoint = kCollisionPoint;
            }
        }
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
bool NiPlanarCollider::Update(float fTime, 
    NiPerParticleData* pkCurrentParticle)
{
    const float fEpsilon = 0.001f;

    // Update velocity
    float fDot = pkCurrentParticle->m_kVelocity * m_kPlane.GetNormal();
    NiPoint3 kOffset = fDot * m_kPlane.GetNormal();

    // If initially colliding, check velocity in direction of normal
    // If it's too low, eliminate the velocity in that direction.
    if (m_fCollisionTime == fTime && fDot < fEpsilon)
    {
        pkCurrentParticle->m_kVelocity -= kOffset;
    }
    else
    {
        pkCurrentParticle->m_kVelocity -= kOffset + kOffset;
        pkCurrentParticle->m_kVelocity *= m_fBounce;
    }

    return NiParticleCollider::Update(fTime, pkCurrentParticle);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiPlanarCollider::CreateClone(
    NiCloningProcess& kCloning)
{
    NiPlanarCollider* pkCollider = new NiPlanarCollider;
    assert(pkCollider);
    CopyMembers(pkCollider, kCloning);
    return pkCollider;
}
//---------------------------------------------------------------------------
void NiPlanarCollider::CopyMembers(NiPlanarCollider* pkDest,
    NiCloningProcess& kCloning)
{
    NiParticleCollider::CopyMembers(pkDest, kCloning);
    
    pkDest->m_fHeight = m_fHeight;
    pkDest->m_fWidth = m_fWidth;

    pkDest->m_kPosition = m_kPosition;
    pkDest->m_kXAxis = m_kXAxis;
    pkDest->m_kYAxis = m_kYAxis;
    pkDest->m_kPlane = m_kPlane;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiPlanarCollider::CreateObject()
{
    return new NiPlanarCollider;
}
//---------------------------------------------------------------------------
void NiPlanarCollider::LoadBinary (NiStream& kStream)
{
    NiParticleCollider::LoadBinary(kStream);

    NiStreamLoadBinary(kStream,m_fHeight);
    NiStreamLoadBinary(kStream,m_fWidth);
    m_kPosition.LoadBinary(kStream);
    m_kXAxis.LoadBinary(kStream);
    m_kYAxis.LoadBinary(kStream);
    m_kPlane.LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiPlanarCollider::LinkObject (NiStream& kStream)
{
    NiParticleCollider::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiPlanarCollider::RegisterStreamables (NiStream& kStream)
{
    return NiParticleCollider::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPlanarCollider::SaveBinary (NiStream& kStream)
{
    NiParticleCollider::SaveBinary(kStream);

    NiStreamSaveBinary(kStream,m_fHeight);
    NiStreamSaveBinary(kStream,m_fWidth);
    m_kPosition.SaveBinary(kStream);
    m_kXAxis.SaveBinary(kStream);
    m_kYAxis.SaveBinary(kStream);
    m_kPlane.SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiPlanarCollider::IsEqual (NiObject* pkObject)
{
    if (!NiParticleCollider::IsEqual(pkObject))
        return false;

    NiPlanarCollider* pkCollider = (NiPlanarCollider*) pkObject;

    if (m_kPlane != pkCollider->m_kPlane ||
        m_fHeight != pkCollider->m_fHeight ||
        m_fWidth != pkCollider->m_fWidth ||
        m_kPosition != pkCollider->m_kPosition ||
        m_kXAxis != pkCollider->m_kXAxis ||
        m_kYAxis != pkCollider->m_kYAxis)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

