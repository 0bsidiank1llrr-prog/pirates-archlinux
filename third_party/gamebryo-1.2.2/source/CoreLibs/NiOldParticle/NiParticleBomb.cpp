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

#include "NiParticleBomb.h"
#include "NiParticleSystemController.h"
#include <NiMatrix3.h>

NiImplementRTTI(NiParticleBomb, NiParticleModifier);

//---------------------------------------------------------------------------
NiParticleBomb::NiParticleBomb() :
    m_kPosition(NiPoint3::ZERO), m_kDirection(NiPoint3::ZERO)
{
    m_fDeltaV = 0.0f;
    m_fStart = 0.0f;
    m_eDecayType = NONE;
    m_eSymmType = SPHERICAL;
    m_fDecay = 0.0f;
    m_fDuration = 0.0f;
}
//---------------------------------------------------------------------------
bool NiParticleBomb::Update(float fTime, NiPerParticleData* pkCurrentParticle)
{
    float fStart = m_fStart;
    if (fStart < pkCurrentParticle->m_fLastUpdate)
        fStart = pkCurrentParticle->m_fLastUpdate;

    float fEnd = m_fStart + m_fDuration;
    if (fEnd > fTime)
        fEnd = fTime;

    if (fEnd > fStart)
    {
        float fActiveTime = fEnd - fStart;

        NiPoint3 kForce;
        
        NiPoint3 kDir = *(m_pkTarget->GetParticlePosition(
            pkCurrentParticle->m_usIndex)) - m_kPosition;

        float fDist = kDir.Length();
        
        if (m_eDecayType == NONE || (fDist <= m_fDecay))
        {
            if (m_eSymmType == SPHERICAL)
            {
                kForce = kDir / fDist;
            }
            else if (m_eSymmType == PLANAR)
            {
                fDist = m_kDirection * kDir;
                if (fDist < 0.0f)
                {
                    fDist = -fDist;
                    kForce = -m_kDirection;
                }
                else
                {
                    kForce = m_kDirection;
                }
            }
            else // CYLINDRICAL
            {
                // Subtract off the vector component along the cylinder axis
                fDist = m_kDirection * kDir;

                kForce = kDir - fDist * m_kDirection;

                fDist = kForce.Length();
                if (fDist != 0.0f)
                    kForce /= fDist;
            }

            float fDecay = 1.0f;
            if (m_eDecayType == LINEAR)
                fDecay = (m_fDecay - fDist) / m_fDecay;
            else if (m_eDecayType == EXPONENTIAL)
                fDecay = NiExp(-fDist / m_fDecay);

            pkCurrentParticle->m_kVelocity += 
                fDecay * m_fDeltaV * fActiveTime * kForce;
        }
    }

    return NiParticleModifier::Update(fTime, pkCurrentParticle);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiParticleBomb::CreateClone(
    NiCloningProcess& kCloning)
{
    NiParticleBomb *pkBomb = new NiParticleBomb;
    assert(pkBomb);

    CopyMembers(pkBomb, kCloning);
    return pkBomb;
}
//---------------------------------------------------------------------------
void NiParticleBomb::CopyMembers(NiParticleBomb* pkDest,
    NiCloningProcess& kCloning)
{
    NiParticleModifier::CopyMembers(pkDest, kCloning);

    pkDest->m_fDecay = m_fDecay;
    pkDest->m_fDuration = m_fDuration;
    pkDest->m_fDeltaV = m_fDeltaV;
    pkDest->m_fStart = m_fStart;
    pkDest->m_eDecayType = m_eDecayType;
    pkDest->m_eSymmType = m_eSymmType;
    pkDest->m_kDirection = m_kDirection;
    pkDest->m_kPosition = m_kPosition;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiParticleBomb::CreateObject()
{
    return new NiParticleBomb;
}
//---------------------------------------------------------------------------
void NiParticleBomb::LoadBinary(NiStream& kStream)
{
    NiParticleModifier::LoadBinary(kStream);

    NiStreamLoadBinary(kStream,m_fDecay);
    NiStreamLoadBinary(kStream,m_fDuration);
    NiStreamLoadBinary(kStream,m_fDeltaV);
    NiStreamLoadBinary(kStream,m_fStart);
    NiStreamLoadEnum(kStream,m_eDecayType);
    NiStreamLoadEnum(kStream,m_eSymmType);
    m_kPosition.LoadBinary(kStream);
    m_kDirection.LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiParticleBomb::LinkObject(NiStream& kStream)
{
    NiParticleModifier::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiParticleBomb::RegisterStreamables(NiStream& kStream)
{
    return NiParticleModifier::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiParticleBomb::SaveBinary(NiStream& kStream)
{
    NiParticleModifier::SaveBinary(kStream);

    NiStreamSaveBinary(kStream,m_fDecay);
    NiStreamSaveBinary(kStream,m_fDuration);
    NiStreamSaveBinary(kStream,m_fDeltaV);
    NiStreamSaveBinary(kStream,m_fStart);
    NiStreamSaveEnum(kStream,m_eDecayType);
    NiStreamSaveEnum(kStream,m_eSymmType);
    m_kPosition.SaveBinary(kStream);
    m_kDirection.SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiParticleBomb::IsEqual(NiObject* pkObject)
{
    if (!NiParticleModifier::IsEqual(pkObject))
        return false;

    NiParticleBomb* pkBomb = (NiParticleBomb*) pkObject;

    if (m_fDecay != pkBomb->m_fDecay ||
        m_fDuration != pkBomb->m_fDuration ||
        m_fDeltaV != pkBomb->m_fDeltaV ||
        m_fStart != pkBomb->m_fStart ||
        m_eDecayType != pkBomb->m_eDecayType ||
        m_eSymmType != pkBomb->m_eSymmType ||
        m_kPosition != pkBomb->m_kPosition ||
        m_kDirection != pkBomb->m_kDirection)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

