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

#include "NiParticleRotation.h"
#include "NiParticleSystemController.h"
#include <NiParticlesData.h>

NiImplementRTTI(NiParticleRotation,NiParticleModifier);

//---------------------------------------------------------------------------
NiParticleRotation::NiParticleRotation()
{
    m_bRandomInitialAxis = false;
    m_kInitialAxis = NiPoint3::UNIT_X;
    m_fRotationSpeed = 0.0f;
}
//---------------------------------------------------------------------------
bool NiParticleRotation::Update(float fTime, 
    NiPerParticleData* pkCurrentParticle)
{
    NiParticles* pkTarget = (NiParticles*)m_pkTarget->GetTarget();

    NiParticlesData* pkData = (NiParticlesData*) pkTarget->GetModelData();

    if (pkData)
    {
        NiQuaternion* pkRotations = pkData->GetRotations();

        if (pkRotations)
        {
            float fAngle;
            NiPoint3 kAxis; 
            pkRotations[pkCurrentParticle->m_usIndex].ToAngleAxis(fAngle, 
                kAxis);

            float fDeltaTime = fTime - pkCurrentParticle->m_fLastUpdate;
            fAngle += fDeltaTime * m_fRotationSpeed;

            // Make sure we don't accidently get in long loop
            static const float fTenPi = 10.0f * NI_PI;
            if (fAngle > fTenPi)
            {
                fAngle = 0.0f;
            }
            else
            {
                while (fAngle > NI_TWO_PI)
                    fAngle -= NI_TWO_PI;
            }

            pkRotations[pkCurrentParticle->m_usIndex].FromAngleAxis(fAngle, 
                pkCurrentParticle->m_kRotationAxis);
        }
    }

    return NiParticleModifier::Update(fTime, pkCurrentParticle);
}
//---------------------------------------------------------------------------
void NiParticleRotation::Initialize(NiPerParticleData* pkCurrentParticle)
{
    NiParticles* pkTarget = (NiParticles*)m_pkTarget->GetTarget();

    NiParticlesData* pkData = (NiParticlesData*) pkTarget->GetModelData();

    if (pkData)
    {
        NiQuaternion* pkRotations = pkData->GetRotations();

        if (pkRotations)
        {
            if (m_bRandomInitialAxis)
            {
                // This is the most random axis - is it most efficient?
                float fPhi = NiUnitRandom() * NI_PI;
                float fZ = NiCos(fPhi);
                float fHypot = NiSqrt(1.0f - fZ * fZ);
                float fTheta = NiUnitRandom() * NI_TWO_PI;
                pkCurrentParticle->m_kRotationAxis.x = fHypot * NiCos(fTheta);
                pkCurrentParticle->m_kRotationAxis.y = fHypot * NiSin(fTheta);
                pkCurrentParticle->m_kRotationAxis.z = fZ;
            }
            else
            {
                pkCurrentParticle->m_kRotationAxis = m_kInitialAxis;
            }

            pkRotations[pkCurrentParticle->m_usIndex].FromAngleAxis(0.0f, 
                pkCurrentParticle->m_kRotationAxis);
        }
    }

    NiParticleModifier::Initialize(pkCurrentParticle);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiParticleRotation::CreateClone(
    NiCloningProcess& kCloning)
{
    NiParticleRotation* pkModifier = new NiParticleRotation;
    CopyMembers(pkModifier, kCloning);
    return pkModifier;
}
//---------------------------------------------------------------------------
void NiParticleRotation::CopyMembers(NiParticleRotation* pkDest,
    NiCloningProcess& kCloning)
{
    NiParticleModifier::CopyMembers(pkDest, kCloning);

    pkDest->m_bRandomInitialAxis = m_bRandomInitialAxis;
    pkDest->m_kInitialAxis = m_kInitialAxis;
    pkDest->m_fRotationSpeed = m_fRotationSpeed;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiParticleRotation::CreateObject()
{
    return new NiParticleRotation;
}
//---------------------------------------------------------------------------
void NiParticleRotation::LoadBinary(NiStream& kStream)
{
    NiParticleModifier::LoadBinary(kStream);

    NiBool bRandomInitialAxis;
    NiStreamLoadBinary(kStream, bRandomInitialAxis);
    m_bRandomInitialAxis = (bRandomInitialAxis != 0);
    m_kInitialAxis.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fRotationSpeed);
}
//---------------------------------------------------------------------------
void NiParticleRotation::LinkObject(NiStream& kStream)
{
    NiParticleModifier::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiParticleRotation::RegisterStreamables(NiStream& kStream)
{
    return NiParticleModifier::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiParticleRotation::SaveBinary(NiStream& kStream)
{
    NiParticleModifier::SaveBinary(kStream);

    NiBool bRandomInitialAxis = m_bRandomInitialAxis;
    NiStreamSaveBinary(kStream, bRandomInitialAxis);
    m_kInitialAxis.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fRotationSpeed);
}
//---------------------------------------------------------------------------
bool NiParticleRotation::IsEqual(NiObject* pkObject)
{
    if (!NiParticleModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiParticleRotation* pkModifier = (NiParticleRotation*)pkObject;

    if (m_bRandomInitialAxis != pkModifier->m_bRandomInitialAxis ||
        m_kInitialAxis != pkModifier->m_kInitialAxis ||
        m_fRotationSpeed != pkModifier->m_fRotationSpeed)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

