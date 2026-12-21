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

#include "NiPSysData.h"

NiImplementRTTI(NiPSysData, NiParticlesData);

const unsigned short NiPSysData::INVALID_PARTICLE = (unsigned short) -1;

//---------------------------------------------------------------------------
NiPSysData::NiPSysData(unsigned short usMaxNumParticles,
    NiPoint3* pkPositions, NiColorA* pkColors, NiQuaternion* pkRotations,
    NiParticleInfo* pkParticleInfo) : NiParticlesData(usMaxNumParticles,
    pkPositions, NULL, pkColors, pkRotations),
    m_pkParticleInfo(pkParticleInfo), m_usNumAddedParticles(0),
    m_usAddedParticlesBase(0)
{
    m_usActive = 0;
}
//---------------------------------------------------------------------------
NiPSysData::NiPSysData() : m_pkParticleInfo(NULL),
    m_usNumAddedParticles(0), m_usAddedParticlesBase(0)
{
}
//---------------------------------------------------------------------------
NiPSysData::~NiPSysData()
{
    delete[] m_pkParticleInfo;
}
//---------------------------------------------------------------------------
void NiPSysData::RemoveParticle(unsigned short usParticle)
{
    unsigned short usLastParticle = m_usActive - 1;

    NiParticlesData::RemoveParticle(usParticle);

    assert(m_pkParticleInfo);
    m_pkParticleInfo[usParticle] = m_pkParticleInfo[usLastParticle];
}
//---------------------------------------------------------------------------
void NiPSysData::ResolveAddedParticles()
{
    if (m_usActive < m_usAddedParticlesBase)
    {
        // Some particles were removed; fill array so that it is packed.
        unsigned short usIndex = m_usActive;
        m_usActive = m_usAddedParticlesBase + m_usNumAddedParticles;
        while (usIndex < m_usAddedParticlesBase &&
            m_usActive > m_usAddedParticlesBase)
        {
            RemoveParticle(usIndex++);
        }

        // If more particles were removed than were added, adjust number
        // of particles appropriately.
        if (usIndex < m_usAddedParticlesBase)
        {
            m_usActive = usIndex;
        }
    }
    else
    {
        // m_usActive should never be greater than m_usAddedParticlesBase.
        assert(m_usActive == m_usAddedParticlesBase);
        m_usActive += m_usNumAddedParticles;
    }

    m_usNumAddedParticles = 0;
    m_usAddedParticlesBase = m_usActive;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiPSysData::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysData* pkClone = new NiPSysData;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiPSysData::CopyMembers(NiPSysData* pkDest, NiCloningProcess& kCloning)
{
    NiParticlesData::CopyMembers(pkDest, kCloning);

    // NiGeometryData does not implement this function, so copy its data here.
    NiPoint3* pkVertex = new NiPoint3[m_usVertices];
    memcpy(pkVertex, m_pkVertex, m_usVertices * sizeof(*pkVertex));
    NiPoint3* pkNormal = NULL;
    if (m_pkNormal)
    {
        pkNormal = new NiPoint3[m_usVertices];
        memcpy(pkNormal, m_pkNormal, m_usVertices * sizeof(*pkNormal));
    }
    NiColorA* pkColor = NULL;
    if (m_pkColor)
    {
        pkColor = new NiColorA[m_usVertices];
        memcpy(pkColor, m_pkColor, m_usVertices * sizeof(*pkColor));
    }
    ((NiGeometryData*) pkDest)->Replace(m_usVertices, pkVertex, pkNormal,
        pkColor, NULL, 0, NiGeometryData::NBT_METHOD_NONE);

    // NiParticlesData does not implement this function, so copy its data
    // here.
    NiQuaternion* pkRotations = NULL;
    if (m_pkRotations)
    {
        pkRotations = new NiQuaternion[m_usVertices];
        memcpy(pkRotations, m_pkRotations, m_usVertices *
            sizeof(*pkRotations));
    }
    ((NiParticlesData*) pkDest)->ReplaceRotations(pkRotations);
    float* pfSizes = new float[m_usVertices];
    memcpy(pfSizes, m_pfSizes, m_usVertices * sizeof(*pfSizes));
    ((NiParticlesData*) pkDest)->ReplaceSizes(pfSizes);
    float* pfRadii = new float[m_usVertices];
    memcpy(pfRadii, m_pfRadii, m_usVertices * sizeof(*pfSizes));
    ((NiParticlesData*) pkDest)->ReplaceRadii(pfRadii);
    pkDest->m_usActive = m_usActive;

    // Copy data for NiPSysData here.
    NiParticleInfo* pkParticleInfo = NULL;
    if (m_pkParticleInfo)
    {
        pkParticleInfo = new NiParticleInfo[m_usVertices];
        memcpy(pkParticleInfo, m_pkParticleInfo, m_usVertices *
            sizeof(*pkParticleInfo));
    }
    pkDest->Replace(pkParticleInfo);
    pkDest->m_usNumAddedParticles = m_usNumAddedParticles;
    pkDest->m_usAddedParticlesBase = m_usAddedParticlesBase;
    pkDest->m_kBound = m_kBound;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiPSysData::CreateObject()
{
    return new NiPSysData;
}
//---------------------------------------------------------------------------
void NiPSysData::LoadBinary(NiStream& kStream)
{
    NiParticlesData::LoadBinary(kStream);

    m_pkParticleInfo = new NiParticleInfo[m_usVertices];
    for (unsigned short us = 0; us < m_usVertices; us++)
    {
        m_pkParticleInfo[us].LoadBinary(kStream);
    }

    NiStreamLoadBinary(kStream, m_usNumAddedParticles);
    NiStreamLoadBinary(kStream, m_usAddedParticlesBase);
}
//---------------------------------------------------------------------------
void NiPSysData::LinkObject(NiStream& kStream)
{
    NiParticlesData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiPSysData::RegisterStreamables(NiStream& kStream)
{
    return NiParticlesData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPSysData::SaveBinary(NiStream& kStream)
{
    NiParticlesData::SaveBinary(kStream);

    assert(m_pkParticleInfo);
    for (unsigned short us = 0; us < m_usVertices; us++)
    {
        m_pkParticleInfo[us].SaveBinary(kStream);
    }

    NiStreamSaveBinary(kStream, m_usNumAddedParticles);
    NiStreamSaveBinary(kStream, m_usAddedParticlesBase);
}
//---------------------------------------------------------------------------
bool NiPSysData::IsEqual(NiObject* pkObject)
{
    if (!NiParticlesData::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysData* pkDest = (NiPSysData*) pkObject;

    for (unsigned short us = 0; us < m_usActive; us++)
    {
        if (!m_pkParticleInfo[us].IsEqual(pkDest->m_pkParticleInfo[us]))
        {
            return false;
        }
    }

    if (m_usNumAddedParticles != pkDest->m_usNumAddedParticles ||
        m_usAddedParticlesBase != pkDest->m_usAddedParticlesBase)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer strings
//---------------------------------------------------------------------------
void NiPSysData::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiParticlesData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysData::m_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("NumAddedParticles",
        m_usNumAddedParticles));
    pkStrings->Add(NiGetViewerString("AddedParticlesBase",
        m_usAddedParticlesBase));
}
//---------------------------------------------------------------------------
