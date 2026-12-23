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
#include "NiMainPCH.h"

#include "NiParticlesData.h"
#include "NiBool.h"

NiImplementRTTI(NiParticlesData, NiGeometryData);

//---------------------------------------------------------------------------
NiParticlesData::NiParticlesData (unsigned short usVertices,
    NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor,
    NiQuaternion* pkRots) :
    NiGeometryData(usVertices, pkVertex, pkNormal, pkColor, NULL, 0, 
        NiGeometryData::NBT_METHOD_NONE)
{
    // Particles data must have room for at least one particle.
    assert(usVertices > 0);

    m_pkRotations = pkRots;
    m_pfRadii = new float[usVertices];
    m_usActive = usVertices;
    m_pfSizes = new float[usVertices];
    for (unsigned short us = 0; us < usVertices; us++)
    {
        m_pfRadii[us] = 1.0f;
        m_pfSizes[us] = 1.0f;
    }

#ifndef T3D_NO_NIF_CONVERSION
    // We now create an NiParticlesData object when in the old system, we
    // would have created an NiRotatingParticlesData object
    // Because the NiRotatingParticlesData added an optional array of 
    // rotations, we need to flag the new NiParticlesData object inside a
    // new creation function, so that inside of NiParticlesData::LoadBinary,
    // we can look for the optional array of quaternions.
    m_bIsOldRotatingParticlesObject = false;
#endif
    SetConsistency(NiGeometryData::VOLATILE);
}
//---------------------------------------------------------------------------
NiParticlesData::NiParticlesData ()
{
    m_pfRadii = 0;
    m_usActive = 0;
    m_pfSizes = 0;
    m_pkRotations = 0;

#ifndef T3D_NO_NIF_CONVERSION
    // We now create an NiParticlesData object when in the old system, we
    // would have created an NiRotatingParticlesData object
    // Because the NiRotatingParticlesData added an optional array of 
    // rotations, we need to flag the new NiParticlesData object inside a
    // new creation function, so that inside of NiParticlesData::LoadBinary,
    // we can look for the optional array of quaternions.
    m_bIsOldRotatingParticlesObject = false;
#endif
    SetConsistency(NiGeometryData::VOLATILE);
}
//---------------------------------------------------------------------------
NiParticlesData::~NiParticlesData ()
{
    delete[] m_pfRadii;
    delete[] m_pfSizes;
    delete[] m_pkRotations;
}
//---------------------------------------------------------------------------
void NiParticlesData::ReplaceRadii(float* pfRadii)
{
    delete[] m_pfRadii;
    m_pfRadii = pfRadii;
}
//---------------------------------------------------------------------------
void NiParticlesData::ReplaceSizes(float* pfSizes)
{
    delete[] m_pfSizes;
    m_pfSizes = pfSizes;
}
//---------------------------------------------------------------------------
void NiParticlesData::ReplaceRotations(NiQuaternion* pkRotations)
{
    delete[] m_pkRotations;
    m_pkRotations = pkRotations;
}
//---------------------------------------------------------------------------
void NiParticlesData::RemoveParticle(unsigned short usParticle)
{
    unsigned short usLastParticle = m_usActive - 1;
    if (usParticle != usLastParticle)
    {
        m_pkVertex[usParticle] = m_pkVertex[usLastParticle];
        if (m_pkColor)
        {
            m_pkColor[usParticle] = m_pkColor[usLastParticle];
        }
        if (m_pkNormal)
        {
            m_pkNormal[usParticle] = m_pkNormal[usLastParticle];
        }
        if (m_pfRadii)
        {
            m_pfRadii[usParticle] = m_pfRadii[usLastParticle];
        }
        if (m_pfSizes)
        {
            m_pfSizes[usParticle] = m_pfSizes[usLastParticle];
        }
        if (m_pkRotations)
        {
            m_pkRotations[usParticle] = m_pkRotations[usLastParticle];
        }
    }

    m_usActive--;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiParticlesData::CreateObject()
{
    return new NiParticlesData;
}
//---------------------------------------------------------------------------
#ifndef T3D_NO_NIF_CONVERSION
// We now create an NiParticlesData object when in the old system, we
// would have created an NiRotatingParticlesData object
// Because the NiRotatingParticlesData added an optional array of 
// rotations, we need to flag the new NiParticlesData object inside a
// new creation function, so that inside of NiParticlesData::LoadBinary,
// we can look for the optional array of quaternions.
NiObject* NiParticlesData::CreateOldRotatingParticlesObject()
{
    NiParticlesData* pkData = new NiParticlesData;
    pkData->m_bIsOldRotatingParticlesObject = true;

    return pkData;
}
#endif
//---------------------------------------------------------------------------
void NiParticlesData::LoadBinary(NiStream& kStream)
{
    NiGeometryData::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 7))
    {
        unsigned short usTriangles;
        NiStreamLoadBinary(kStream, usTriangles);
    }

    m_pfRadii = new float[m_usVertices];
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 13))
    {
        float fRadius;
        NiStreamLoadBinary(kStream, fRadius);
        for (unsigned short us = 0; us < m_usVertices; us++)
        {
            m_pfRadii[us] = fRadius;
        }
    }
    else
    {
        NiBool bRadii;
        NiStreamLoadBinary(kStream, bRadii);
        if (bRadii)
        {
            NiStreamLoadBinary(kStream, m_pfRadii, m_usVertices);
        }
        else
        {
            for (unsigned short us = 0; us < m_usVertices; us++)
            {
                m_pfRadii[us] = 1.0f;
            }
        }
    }

    NiStreamLoadBinary(kStream,m_usActive);

    NiBool bSize;
    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 7))
    {
        NiStreamLoadBinary(kStream, m_pfSizes);
        bSize = (m_pfSizes != NULL);
    }
    else
    {
        NiStreamLoadBinary(kStream, bSize);
    }

    m_pfSizes = new float[m_usVertices];

    if (bSize)
    {
        NiStreamLoadBinary(kStream,m_pfSizes,m_usVertices);
    }
    else
    {
        for (unsigned short i = 0; i < m_usVertices; i++)
            m_pfSizes[i] = 1.0f;
    }

#ifndef T3D_NO_NIF_CONVERSION
    if (m_bIsOldRotatingParticlesObject)
    {
        NiBool bHasRotation;
        if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 0))
        {
            NiStreamLoadBinary(kStream, m_pkRotations);
            bHasRotation = (m_pkRotations != NULL);
        }
        else
        {
            NiStreamLoadBinary(kStream, bHasRotation);
        }

        m_pkRotations = new NiQuaternion[m_usVertices];

        if (bHasRotation)
        {
            for (unsigned int i = 0; i < m_usVertices; i++)
                m_pkRotations[i].LoadBinary(kStream);
        }
        else
        {
            for (unsigned int i = 0; i < m_usVertices; i++)
                m_pkRotations[i] = NiQuaternion::IDENTITY;
        }
    }
    else
#endif
    if (kStream.GetFileVersion() >= NiStream::GetVersion(5, 0, 0, 8))
    {
        NiBool bHasRotation;
        NiStreamLoadBinary(kStream, bHasRotation);

        m_pkRotations = new NiQuaternion[m_usVertices];

        if (bHasRotation)
        {
            for (unsigned int i = 0; i < m_usVertices; i++)
                m_pkRotations[i].LoadBinary(kStream);
        }
    }
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 16))
        SetConsistency(NiGeometryData::VOLATILE);
}
//---------------------------------------------------------------------------
void NiParticlesData::LinkObject(NiStream& kStream)
{
    NiGeometryData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiParticlesData::RegisterStreamables(NiStream& kStream)
{
    return NiGeometryData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiParticlesData::SaveBinary(NiStream& kStream)
{
    NiGeometryData::SaveBinary(kStream);

    NiBool bRadii = (m_pfRadii != NULL);
    NiStreamSaveBinary(kStream, bRadii);
    if (bRadii)
    {
        NiStreamSaveBinary(kStream, m_pfRadii, m_usVertices);
    }

    NiStreamSaveBinary(kStream,m_usActive);

    NiBool bSize = (m_pfSizes != NULL);
    NiStreamSaveBinary(kStream, bSize);
    if (bSize)
    {
        NiStreamSaveBinary(kStream, m_pfSizes, m_usVertices);
    }

    NiBool bHasRotation = (m_pkRotations != NULL);
    NiStreamSaveBinary(kStream, bHasRotation);
    if (bHasRotation)
    {
        for (unsigned int i = 0; i < m_usVertices; i++)
            m_pkRotations[i].SaveBinary(kStream);
    }
}
//---------------------------------------------------------------------------
bool NiParticlesData::IsEqual(NiObject* pkObject)
{
    if (!NiGeometryData::IsEqual(pkObject))
        return false;

    NiParticlesData* pkPart = (NiParticlesData*) pkObject;

    if ((m_pfRadii && !pkPart->m_pfRadii) ||
        (!m_pfRadii && pkPart->m_pfRadii))
    {
        return false;
    }
    if (m_pfRadii)
    {
        for (unsigned short us = 0; us < m_usVertices; us++)
        {
            if (m_pfRadii[us] != pkPart->m_pfRadii[us])
            {
                return false;
            }
        }
    }

    if (m_usActive != pkPart->m_usActive)
        return false;

    if ((m_pfSizes && !pkPart->m_pfSizes) || (!m_pfSizes && pkPart->m_pfSizes))
        return false;

    if (m_pfSizes)
    {
        for (unsigned short i = 0; i < m_usVertices; i++)
        {
            if (m_pfSizes[i] != pkPart->m_pfSizes[i])
                return false;
        }
    }

    if ((m_pkRotations && !pkPart->m_pkRotations) || 
        (!m_pkRotations && pkPart->m_pkRotations))
    {
        return false;
    }

    if (m_pkRotations)
    {
        for (unsigned int i = 0; i < m_usVertices; i++)
        {
            if (m_pkRotations[i] != pkPart->m_pkRotations[i])
                return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------
void NiParticlesData::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiGeometryData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiParticlesData::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_pfRadii", m_pfRadii));
    pkStrings->Add(NiGetViewerString("m_usActive",m_usActive));
    pkStrings->Add(NiGetViewerString("m_pfSizes",m_pfSizes));
}
//---------------------------------------------------------------------------
