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
#include "NiParticlePCH.h"

#include "NiPSysRotationModifier.h"
#include "NiParticleSystem.h"

NiImplementRTTI(NiPSysRotationModifier, NiPSysModifier);

//---------------------------------------------------------------------------
NiPSysRotationModifier::NiPSysRotationModifier(const char* pcName,
    float fRotationSpeed, bool bRandomInitialAxis, NiPoint3 kInitialAxis) :
    NiPSysModifier(pcName, ORDER_GENERAL), m_fRotationSpeed(fRotationSpeed),
    m_bRandomInitialAxis(bRandomInitialAxis), m_kInitialAxis(kInitialAxis)
{
}
//---------------------------------------------------------------------------
NiPSysRotationModifier::NiPSysRotationModifier() : m_fRotationSpeed(0.0f),
    m_bRandomInitialAxis(true), m_kInitialAxis(NiPoint3::UNIT_X)
{
}
//---------------------------------------------------------------------------
void NiPSysRotationModifier::Update(float fTime, NiPSysData* pkData)
{
    NiQuaternion* pkRotations = pkData->GetRotations();
    if (pkRotations)
    {
        for (unsigned short us = 0; us < pkData->GetNumParticles(); us++)
        {
            NiQuaternion* pkRotation = &pkRotations[us];
            NiParticleInfo* pkCurrentParticle =
                &pkData->GetParticleInfo()[us];

            float fAngle;
            NiPoint3 kAxis; 
            pkRotation->ToAngleAxis(fAngle, kAxis);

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
                {
                    fAngle -= NI_TWO_PI;
                }
            }

            pkRotation->FromAngleAxis(fAngle,
                pkCurrentParticle->m_kRotationAxis);
        }
    }
}
//---------------------------------------------------------------------------
void NiPSysRotationModifier::Initialize(NiPSysData* pkData,
    unsigned short usNewParticle)
{
    NiQuaternion* pkRotations = pkData->GetRotations();
    if (pkRotations)
    {
        NiParticleInfo* pkCurrentParticle =
            &pkData->GetParticleInfo()[usNewParticle];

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

        pkRotations[usNewParticle].FromAngleAxis(0.0f, 
            pkCurrentParticle->m_kRotationAxis);
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiPSysRotationModifier::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysRotationModifier* pkClone = new NiPSysRotationModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiPSysRotationModifier::CopyMembers(NiPSysRotationModifier* pkDest,
    NiCloningProcess& kCloning)
{
    NiPSysModifier::CopyMembers(pkDest, kCloning);

    pkDest->m_fRotationSpeed = m_fRotationSpeed;
    pkDest->m_bRandomInitialAxis = m_bRandomInitialAxis;
    pkDest->m_kInitialAxis = m_kInitialAxis;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiPSysRotationModifier::CreateObject()
{
    return new NiPSysRotationModifier;
}
//---------------------------------------------------------------------------
void NiPSysRotationModifier::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fRotationSpeed);
    NiBool bRandomInitialAxis;
    NiStreamLoadBinary(kStream, bRandomInitialAxis);
    m_bRandomInitialAxis = (bRandomInitialAxis == 0) ? false : true;
    m_kInitialAxis.LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiPSysRotationModifier::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysRotationModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPSysRotationModifier::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fRotationSpeed);
    NiStreamSaveBinary(kStream, NiBool(m_bRandomInitialAxis));
    m_kInitialAxis.SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysRotationModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysRotationModifier* pkDest = (NiPSysRotationModifier*) pkObject;

    if (pkDest->m_fRotationSpeed != m_fRotationSpeed ||
        pkDest->m_bRandomInitialAxis != m_bRandomInitialAxis ||
        pkDest->m_kInitialAxis != m_kInitialAxis)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer strings
//---------------------------------------------------------------------------
void NiPSysRotationModifier::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysRotationModifier::m_RTTI
        .GetName()));

    pkStrings->Add(NiGetViewerString("Rotation Speed", m_fRotationSpeed));
    pkStrings->Add(NiGetViewerString("Random Initial Axis",
        m_bRandomInitialAxis));
    pkStrings->Add(m_kInitialAxis.GetViewerString("Initial Axis"));
}
//---------------------------------------------------------------------------
