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

#include "NiCamera.h"
#include "NiRangeLODData.h"
#include "NiMath.h"
#include "NiLODNode.h"

NiImplementRTTI(NiRangeLODData, NiLODData);

//---------------------------------------------------------------------------
NiRangeLODData::NiRangeLODData()
{
    m_kCenter = NiPoint3::ZERO;
    m_uiNumRanges = 0;
    m_pkRanges = NULL;
}
//---------------------------------------------------------------------------
NiRangeLODData::~NiRangeLODData()
{
    delete[] m_pkRanges;
}
//---------------------------------------------------------------------------
void NiRangeLODData::UpdateWorldData(NiLODNode* pkLOD)
{
    assert(pkLOD);

    const NiTransform& kWorld = pkLOD->GetWorldTransform();

    // Update the World Center
    m_kWorldCenter = kWorld.m_Rotate * (kWorld.m_fScale * m_kCenter) + 
        kWorld.m_Translate;

    for (unsigned int i = 0; i < m_uiNumRanges; i++)
    {
        m_pkRanges[i].m_fWorldNear = kWorld.m_fScale * 
            m_pkRanges[i].m_fNear;

        m_pkRanges[i].m_fWorldFar = kWorld.m_fScale * 
            m_pkRanges[i].m_fFar;
    }
}
//---------------------------------------------------------------------------
NiLODData* NiRangeLODData::Duplicate()
{
    NiRangeLODData* pkData = new NiRangeLODData;
    assert(pkData);

    pkData->SetCenter(m_kCenter);

    pkData->SetNumRanges(m_uiNumRanges);

    memcpy(pkData->m_pkRanges, m_pkRanges,
        sizeof(m_pkRanges[0]) * m_uiNumRanges);
   
    return (NiLODData*)pkData;
}
//---------------------------------------------------------------------------
void NiRangeLODData::SetNumRanges(unsigned int uiNumRanges)
{
    // Check to see if the ranges has changed
    if (uiNumRanges == m_uiNumRanges)
        return;

    // Check for 0 ranges;
    if (uiNumRanges == 0)
    {
        delete[] m_pkRanges;
        m_pkRanges = NULL;
        m_uiNumRanges = 0;
        return;
    }

    // Allocate the new ranges
    Range* pkNewRanges = new Range[uiNumRanges];


    assert(pkNewRanges);

    // Copy over the old range Values
    if (m_pkRanges)
    {
        memcpy(pkNewRanges, m_pkRanges, sizeof(pkNewRanges[0]) * 
            NiMin((int)m_uiNumRanges, (int)uiNumRanges));
    }

    // Delete the old ranges
    delete[] m_pkRanges;

    m_pkRanges = pkNewRanges;
    m_uiNumRanges = uiNumRanges;
}
//---------------------------------------------------------------------------
int NiRangeLODData::GetLODLevel(NiCamera* pkCamera, 
    NiLODNode* pkLOD) const
{
    assert(pkCamera);
    assert(pkLOD);

   
    NiPoint3 kDiff = m_kWorldCenter - pkCamera->GetWorldLocation();

    float fDist = NiAbs(pkCamera->GetWorldDirection().Dot(kDiff) * 
        pkCamera->GetLODAdjust());

    for (unsigned int uiIndex = 0; uiIndex < m_uiNumRanges; uiIndex++)
    {
        if ((fDist >= m_pkRanges[uiIndex].m_fWorldNear) &&
            (fDist < m_pkRanges[uiIndex].m_fWorldFar))
        {
            return uiIndex;
        }
    }

    return -1;
}

//---------------------------------------------------------------------------
int NiRangeLODData::GetLODIndex(int iLODLevel) const
{
    iLODLevel = NiMax(iLODLevel, 0);
    iLODLevel = NiMin(iLODLevel, m_uiNumRanges - 1);

    float fMinDistance = -NI_INFINITY;
    int iLastIndex = -1;

    // Loop once for each LOD Level you want
    for (int iLLoop = 0; iLLoop <= iLODLevel; iLLoop++)
    {
        float fMinNear = NI_INFINITY;

        // Find the Minimum LOD that is greater then the last LOD
        for(int iRLoop = 0; iRLoop < (int)m_uiNumRanges; iRLoop++)
        {
            if ((m_pkRanges[iRLoop].m_fNear > fMinDistance) &&
                (m_pkRanges[iRLoop].m_fNear <= fMinNear))
            {
                fMinDistance = m_pkRanges[iRLoop].m_fNear;
                fMinNear = m_pkRanges[iRLoop].m_fNear;
                iLastIndex = iRLoop;
            }
        }
    }

    return iLastIndex;
}
//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiRangeLODData::CreateClone(
    NiCloningProcess& kCloning)
{
    NiRangeLODData* pData = new NiRangeLODData;
    assert(pData);
    CopyMembers(pData, kCloning);
    return pData;
}
//---------------------------------------------------------------------------
void NiRangeLODData::CopyMembers(NiRangeLODData* pkDest, 
    NiCloningProcess& kCloning)
{
    assert(pkDest);

    // Set the Center use for all LOD Levels
    pkDest->m_kCenter = m_kCenter;
 
    pkDest->m_kWorldCenter = m_kWorldCenter;

    // Duplicate the Ranges
    pkDest->SetNumRanges(m_uiNumRanges);

    memcpy(pkDest->m_pkRanges, m_pkRanges,
        sizeof(m_pkRanges[0]) * m_uiNumRanges);

}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiRangeLODData::CreateObject()
{
    return new NiRangeLODData;
}
//---------------------------------------------------------------------------
void NiRangeLODData::LoadBinary(NiStream& kStream)
{
    NiLODData::LoadBinary(kStream);

    m_kCenter.LoadBinary(kStream);

    unsigned int uiRanges;
    NiStreamLoadBinary(kStream, uiRanges);

    SetNumRanges(uiRanges);

    for (unsigned int i = 0; i < uiRanges; i++)
    {
        NiStreamLoadBinary(kStream, m_pkRanges[i].m_fNear);
        NiStreamLoadBinary(kStream, m_pkRanges[i].m_fFar);
    }
}
//---------------------------------------------------------------------------
void NiRangeLODData::LinkObject(NiStream& kStream)
{
    NiLODData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiRangeLODData::RegisterStreamables(NiStream& kStream)
{
    return NiLODData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiRangeLODData::SaveBinary(NiStream& kStream)
{
    NiLODData::SaveBinary(kStream);

    m_kCenter.SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiNumRanges);

    for (unsigned int i = 0; i < m_uiNumRanges; i++)
    {
        NiStreamSaveBinary(kStream, m_pkRanges[i].m_fNear);
        NiStreamSaveBinary(kStream, m_pkRanges[i].m_fFar);
    }
}
//---------------------------------------------------------------------------
bool NiRangeLODData::IsEqual(NiObject* pkObject)
{
    NiRangeLODData* pkLOD = (NiRangeLODData*) pkObject;

    if (m_uiNumRanges != pkLOD->m_uiNumRanges)
        return false;

    for (unsigned int i = 0; i < m_uiNumRanges; i++)
    {
        if ((pkLOD->m_pkRanges[i].m_fNear != m_pkRanges[i].m_fNear) ||
            (pkLOD->m_pkRanges[i].m_fFar != m_pkRanges[i].m_fFar))
        {
            return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------
void NiRangeLODData::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    pkStrings->Add(NiGetViewerString(NiRangeLODData::m_RTTI.GetName()));

    pkStrings->Add(m_kCenter.GetViewerString("m_kCenter"));

    pkStrings->Add(m_kWorldCenter.GetViewerString("m_kWorldCenter"));

    for (unsigned int i = 0; i < m_uiNumRanges; i++)
    {
        char* pcString = new char[128];

        sprintf(pcString, "range[%d] = %g   %g", i, m_pkRanges[i].m_fNear, 
            m_pkRanges[i].m_fFar);
        pkStrings->Add(pcString);
    }
}
//---------------------------------------------------------------------------
