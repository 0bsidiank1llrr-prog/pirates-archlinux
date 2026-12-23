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

#include "NiParticleColorModifier.h"
#include "NiParticleSystemController.h"
#include <NiParticlesData.h>

NiImplementRTTI(NiParticleColorModifier,NiParticleModifier);

//---------------------------------------------------------------------------
NiParticleColorModifier::NiParticleColorModifier()
{
    m_spColorData = 0;
    m_fLoKeyTime = 0.0f;
    m_fHiKeyTime = 0.0f;
}
//---------------------------------------------------------------------------
bool NiParticleColorModifier::Update(float fTime, 
    NiPerParticleData* pkCurrentParticle)
{
    NiParticles* pkTarget = (NiParticles*)m_pkTarget->GetTarget();

    NiParticlesData* pkData = (NiParticlesData*) pkTarget->GetModelData();

    if (pkData)
    {
        NiColorA* pkColor = pkData->GetColors();

        if (pkColor)
        {
            float fScaledAge = pkCurrentParticle->m_fAge / 
                pkCurrentParticle->m_fLifeSpan;

            // clamp within keyframe range
            fScaledAge = NiMax(fScaledAge, m_fLoKeyTime);
            fScaledAge = NiMin(fScaledAge, m_fHiKeyTime);

            unsigned int uiNumKeys, uiLastIdx = 0;
            NiAnimationKey::KeyType eType;
            unsigned char ucSize;
            NiColorKey* pkKeys = m_spColorData->GetAnim(uiNumKeys,
                eType, ucSize);

            NiColorA kColor = NiColorKey::GenInterp(fScaledAge, pkKeys, eType,
                uiNumKeys, uiLastIdx, ucSize);

            if (kColor.r < 0.0f)
                kColor.r = 0.0f;
            else if (kColor.r > 1.0f)
                kColor.r = 1.0f;

            if (kColor.g < 0.0f)
                kColor.g = 0.0f;
            else if (kColor.g > 1.0f)
                kColor.g = 1.0f;

            if (kColor.b < 0.0f)
                kColor.b = 0.0f;
            else if (kColor.b > 1.0f)
                kColor.b = 1.0f;

            if (kColor.a < 0.0f)
                kColor.a = 0.0f;
            else if (kColor.a > 1.0f)
                kColor.a = 1.0f;

            pkColor[pkCurrentParticle->m_usIndex] = kColor;
        }
    }

    return NiParticleModifier::Update(fTime, pkCurrentParticle);
}
//---------------------------------------------------------------------------
void NiParticleColorModifier::ResetKeyTimeExtrema()
{
    m_fLoKeyTime = 0.0f;
    m_fHiKeyTime = 0.0f;

    if (m_spColorData)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiColorKey* pkKeys = m_spColorData->GetAnim(uiNumKeys,
            eType, ucSize);

        if (uiNumKeys)
        {
            m_fLoKeyTime = pkKeys->GetKeyAt(0, ucSize)->GetTime();
            m_fHiKeyTime = pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetTime();
        }
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiParticleColorModifier::CreateClone(
    NiCloningProcess& kCloning)
{
    NiParticleColorModifier* pkModifier = new NiParticleColorModifier;
    CopyMembers(pkModifier, kCloning);
    return pkModifier;
}
//---------------------------------------------------------------------------
void NiParticleColorModifier::CopyMembers(NiParticleColorModifier* pkDest,
    NiCloningProcess& kCloning)
{
    NiParticleModifier::CopyMembers(pkDest, kCloning);

    pkDest->SetColorData(m_spColorData);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiParticleColorModifier::CreateObject()
{
    return new NiParticleColorModifier;
}
//---------------------------------------------------------------------------
void NiParticleColorModifier::LoadBinary(NiStream& kStream)
{
    NiParticleModifier::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_spColorData
}
//---------------------------------------------------------------------------
void NiParticleColorModifier::LinkObject(NiStream& kStream)
{
    NiParticleModifier::LinkObject(kStream);

    SetColorData((NiColorData*) kStream.GetObjectFromLinkID());
}
//---------------------------------------------------------------------------
bool NiParticleColorModifier::RegisterStreamables(NiStream& kStream)
{
    if (!NiParticleModifier::RegisterStreamables(kStream))
        return false;

    if (m_spColorData)
        return m_spColorData->RegisterStreamables(kStream);

    return true;
}
//---------------------------------------------------------------------------
void NiParticleColorModifier::SaveBinary(NiStream& kStream)
{
    NiParticleModifier::SaveBinary(kStream);

    kStream.SaveLinkID(m_spColorData);
}
//---------------------------------------------------------------------------
bool NiParticleColorModifier::IsEqual(NiObject* pkObject)
{
    if (!NiParticleModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiParticleColorModifier* pkModifier = (NiParticleColorModifier*)pkObject;

    if (!m_spColorData->IsEqual(pkModifier->m_spColorData))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

