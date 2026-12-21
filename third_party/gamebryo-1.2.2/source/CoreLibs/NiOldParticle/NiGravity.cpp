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

#include "NiGravity.h"
#include "NiParticleSystemController.h"
#include <NiMatrix3.h>

NiImplementRTTI(NiGravity, NiParticleModifier);

//---------------------------------------------------------------------------
NiGravity::NiGravity() :
    m_kPosition(NiPoint3::ZERO), m_kDirection(NiPoint3::ZERO)
{
    m_eType = FORCE_PLANAR;
    m_fDecay = 0.0f;
    m_fStrength = 1.0f;
}
//---------------------------------------------------------------------------
bool NiGravity::Update(float fTime, NiPerParticleData* pkCurrentParticle)
{
    NiPoint3 kDeltaV = NiPoint3::ZERO;

    if (m_eType == FORCE_SPHERICAL)    
    {
        NiPoint3 kDir = m_kPosition - 
            *(m_pkTarget->GetParticlePosition(pkCurrentParticle->m_usIndex));

        float fDist = kDir.Length();

        if (fDist != 0.0f) 
            kDir /= fDist;

        float fDecay = 1.0f;
        if (m_fDecay != 0.0f) 
            fDecay = NiExp(-m_fDecay * fDist);

        kDeltaV = kDir * fDecay * m_fStrength * 1.6f * 
            (fTime - pkCurrentParticle->m_fLastUpdate);
    }
    else
    {
        float fDecay = 1.0f;

        if (m_fDecay != 0.0f)
        {
            NiPoint3 kDir = m_kPosition - 
                *(m_pkTarget->GetParticlePosition(
                pkCurrentParticle->m_usIndex));
            float fDist = m_kDirection * kDir;
            if (fDist < 0.0f)
                fDecay = NiExp(m_fDecay * fDist);
            else
                fDecay = NiExp(-m_fDecay * fDist);
        }

        kDeltaV = m_kDirection * fDecay * m_fStrength * 1.6f * 
            (fTime - pkCurrentParticle->m_fLastUpdate);
    }

    pkCurrentParticle->m_kVelocity += kDeltaV;

    return NiParticleModifier::Update(fTime, pkCurrentParticle);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiGravity::CreateClone(
    NiCloningProcess& kCloning)
{
    NiGravity *pkGravity = new NiGravity;
    CopyMembers(pkGravity, kCloning);
    return pkGravity;
}
//---------------------------------------------------------------------------
void NiGravity::CopyMembers(NiGravity* pkDest,
    NiCloningProcess& kCloning)
{
    NiParticleModifier::CopyMembers(pkDest, kCloning);

    pkDest->m_fDecay = m_fDecay;
    pkDest->m_fStrength = m_fStrength;
    pkDest->m_eType = m_eType;
    pkDest->m_kPosition = m_kPosition;
    pkDest->m_kDirection = m_kDirection;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiGravity::CreateObject()
{
    return new NiGravity;
}
//---------------------------------------------------------------------------
void NiGravity::LoadBinary(NiStream& kStream)
{
    float fFactor = 1.0f;

    NiParticleModifier::LoadBinary(kStream);

    NiStreamLoadBinary(kStream,m_fDecay);
    NiStreamLoadBinary(kStream,m_fStrength);
    NiStreamLoadEnum(kStream,m_eType);
    m_kPosition.LoadBinary(kStream);

    // old system reversed direction of gravity
    m_kDirection.LoadBinary(kStream);
    m_kDirection = m_kDirection * fFactor;
}
//---------------------------------------------------------------------------
void NiGravity::LinkObject(NiStream& kStream)
{
    NiParticleModifier::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiGravity::RegisterStreamables(NiStream& kStream)
{
    return NiParticleModifier::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiGravity::SaveBinary(NiStream& kStream)
{
    NiParticleModifier::SaveBinary(kStream);

    NiStreamSaveBinary(kStream,m_fDecay);
    NiStreamSaveBinary(kStream,m_fStrength);
    NiStreamSaveEnum(kStream,m_eType);
    m_kPosition.SaveBinary(kStream);
    m_kDirection.SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiGravity::IsEqual(NiObject* pkObject)
{
    if (!NiParticleModifier::IsEqual(pkObject))
        return false;

    NiGravity* pkGravity = (NiGravity*) pkObject;

    if (m_fDecay != pkGravity->m_fDecay ||
        m_fStrength != pkGravity->m_fStrength ||
        m_eType != pkGravity->m_eType ||
        m_kPosition != pkGravity->m_kPosition ||
        m_kDirection != pkGravity->m_kDirection)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

