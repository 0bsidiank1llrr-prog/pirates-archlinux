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

#include "NiParticleGrowFade.h"
#include "NiParticleSystemController.h"
#include <NiParticlesData.h>

NiImplementRTTI(NiParticleGrowFade,NiParticleModifier);

//---------------------------------------------------------------------------
NiParticleGrowFade::NiParticleGrowFade()
{
    m_fGrowFor = 0.0f;
    m_fFadeFor = 0.0f;
}
//---------------------------------------------------------------------------
bool NiParticleGrowFade::Update(float fTime, 
    NiPerParticleData* pkCurrentParticle)
{
    static float fEpsilon = 0.0001f;

    NiParticles* pkTarget = (NiParticles*)m_pkTarget->GetTarget();

    NiParticlesData* pkData = (NiParticlesData*) pkTarget->GetModelData();

    if (pkData)
    {
        float* pfSizes = pkData->GetSizes();
        if (pfSizes)
        {
            float fGrow = 1.0f;
            // Only first generation affected by Grow
            if (pkCurrentParticle->m_usGeneration == 0 &&
                pkCurrentParticle->m_fAge < m_fGrowFor)
            {
                fGrow = pkCurrentParticle->m_fAge / m_fGrowFor;
            }

            float fFade = 1.0f;
            float fTimeLeft = pkCurrentParticle->m_fLifeSpan - 
                pkCurrentParticle->m_fAge;
            // Only last generation affected by Fade
            if (pkCurrentParticle->m_usGeneration == 
                m_pkTarget->GetNumSpawnGenerations() &&
                fTimeLeft < m_fFadeFor)
            {
                fFade = fTimeLeft / m_fFadeFor;
            }

            float fScale = (fFade > fGrow ? fGrow : fFade);
            if (fScale < fEpsilon)
                fScale = fEpsilon;
            pfSizes[pkCurrentParticle->m_usIndex] = fScale;
        }
    }

    return NiParticleModifier::Update(fTime, pkCurrentParticle);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiParticleGrowFade::CreateClone(
    NiCloningProcess& kCloning)
{
    NiParticleGrowFade* pkModifier = new NiParticleGrowFade;
    CopyMembers(pkModifier, kCloning);
    return pkModifier;
}
//---------------------------------------------------------------------------
void NiParticleGrowFade::CopyMembers(NiParticleGrowFade* pkDest,
    NiCloningProcess& kCloning)
{
    NiParticleModifier::CopyMembers(pkDest, kCloning);

    pkDest->m_fGrowFor = m_fGrowFor;
    pkDest->m_fFadeFor = m_fFadeFor;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiParticleGrowFade::CreateObject()
{
    return new NiParticleGrowFade;
}
//---------------------------------------------------------------------------
void NiParticleGrowFade::LoadBinary(NiStream& kStream)
{
    NiParticleModifier::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fGrowFor);
    NiStreamLoadBinary(kStream, m_fFadeFor);
}
//---------------------------------------------------------------------------
void NiParticleGrowFade::LinkObject(NiStream& kStream)
{
    NiParticleModifier::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiParticleGrowFade::RegisterStreamables(NiStream& kStream)
{
    return NiParticleModifier::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiParticleGrowFade::SaveBinary(NiStream& kStream)
{
    NiParticleModifier::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fGrowFor);
    NiStreamSaveBinary(kStream, m_fFadeFor);
}
//---------------------------------------------------------------------------
bool NiParticleGrowFade::IsEqual(NiObject* pkObject)
{
    if (!NiParticleModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiParticleGrowFade* pkModifier = (NiParticleGrowFade*)pkObject;

    if (m_fGrowFor != pkModifier->m_fGrowFor ||
        m_fFadeFor != pkModifier->m_fFadeFor)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

