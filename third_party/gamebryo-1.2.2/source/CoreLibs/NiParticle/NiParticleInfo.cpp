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

#include "NiParticleInfo.h"
#include <NiStream.h>

//---------------------------------------------------------------------------
NiParticleInfo::NiParticleInfo() : m_kVelocity(NiPoint3::ZERO),
    m_kRotationAxis(NiPoint3::UNIT_X), m_fAge(0.0f), m_fLifeSpan(0.0f),
    m_fLastUpdate(0.0f), m_usGeneration(0), m_usCode(0)
{
}
//---------------------------------------------------------------------------
void NiParticleInfo::LoadBinary(NiStream& kStream)
{
    m_kVelocity.LoadBinary(kStream);
    m_kRotationAxis.LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fAge);
    NiStreamLoadBinary(kStream, m_fLifeSpan);

    NiStreamLoadBinary(kStream, m_fLastUpdate);

    NiStreamLoadBinary(kStream, m_usGeneration);
    NiStreamLoadBinary(kStream, m_usCode);
}
//---------------------------------------------------------------------------
void NiParticleInfo::SaveBinary(NiStream& kStream)
{
    m_kVelocity.SaveBinary(kStream);
    m_kRotationAxis.SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fAge);
    NiStreamSaveBinary(kStream, m_fLifeSpan);

    NiStreamSaveBinary(kStream, m_fLastUpdate);

    NiStreamSaveBinary(kStream, m_usGeneration);
    NiStreamSaveBinary(kStream, m_usCode);
}
//---------------------------------------------------------------------------
bool NiParticleInfo::IsEqual(const NiParticleInfo& kData)
{
    if (m_kVelocity != kData.m_kVelocity ||
        m_kRotationAxis != kData.m_kRotationAxis ||
        m_fAge != kData.m_fAge ||
        m_fLifeSpan != kData.m_fLifeSpan ||
        m_fLastUpdate != kData.m_fLastUpdate ||
        m_usGeneration != kData.m_usGeneration ||
        m_usCode != kData.m_usCode)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
