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
#include "NiAnimationPCH.h"

#include "NiFloatsExtraDataController.h"
#include <NiFloatsExtraData.h>
#include "NiBlendFloatInterpolator.h"
#include "NiFloatData.h"
#include "NiFloatInterpolator.h"

NiImplementRTTI(NiFloatsExtraDataController, NiExtraDataController);

//---------------------------------------------------------------------------
NiFloatsExtraDataController::NiFloatsExtraDataController(
    const char* pcFloatsExtraDataName, int iFloatsExtraDataIndex) :
    NiExtraDataController(pcFloatsExtraDataName),
    m_iFloatsExtraDataIndex(iFloatsExtraDataIndex), m_pcCtlrID(NULL)    
{
}
//---------------------------------------------------------------------------
NiFloatsExtraDataController::NiFloatsExtraDataController() :
    m_iFloatsExtraDataIndex(-1), m_pcCtlrID(NULL)
{
}
//---------------------------------------------------------------------------
NiFloatsExtraDataController::~NiFloatsExtraDataController()
{
    delete [] m_pcCtlrID;
}
//---------------------------------------------------------------------------
NiInterpolator* NiFloatsExtraDataController::CreatePoseInterpolator(
    unsigned short usIndex)
{
    assert(usIndex == 0);
    return new NiFloatInterpolator(NiSmartPointerCast(NiFloatsExtraData,
        m_spExtraData)->GetValue(m_iFloatsExtraDataIndex));
}
//---------------------------------------------------------------------------
void NiFloatsExtraDataController::SynchronizePoseInterpolator(NiInterpolator* 
    pkInterp, unsigned short usIndex)
{
    NiFloatInterpolator* pkFloatInterp = 
        NiDynamicCast(NiFloatInterpolator, pkInterp);

    assert(usIndex == 0);
    assert(pkFloatInterp);
    pkFloatInterp->SetPoseValue(NiSmartPointerCast(NiFloatsExtraData,
        m_spExtraData)->GetValue(m_iFloatsExtraDataIndex));
}   
//---------------------------------------------------------------------------
NiBlendInterpolator* NiFloatsExtraDataController::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
    assert(usIndex == 0);
    return new NiBlendFloatInterpolator(bManagerControlled, fWeightThreshold,
        ucArraySize);
}
//---------------------------------------------------------------------------
const char* NiFloatsExtraDataController::GetCtlrID()
{
    if (m_pcCtlrID != NULL)
        return m_pcCtlrID;

    delete [] m_pcCtlrID;
    m_pcCtlrID = NULL;
    const char* pcExtraDataName = GetExtraDataName();
    if (pcExtraDataName)
    {
        int iLength = strlen(pcExtraDataName) + 15;
        m_pcCtlrID = new char[ iLength];
        sprintf(m_pcCtlrID, "%s[%d]", pcExtraDataName, 
            m_iFloatsExtraDataIndex);
    }
    return m_pcCtlrID;
}  
//---------------------------------------------------------------------------
void NiFloatsExtraDataController::Update(float fTime)
{
    if (GetManagerControlled())
    {
        m_fScaledTime = INVALID_TIME;
    }
    else if (DontDoUpdate(fTime) &&
        (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate()))
    {
        return;
    }

    if (m_spInterpolator)
    {
        float fValue;
            
        if (m_spInterpolator->Update(m_fScaledTime, m_pTarget, fValue))
        {
            if (m_spExtraData)
            {
                assert(NiIsKindOf(NiFloatsExtraData, m_spExtraData));
                NiSmartPointerCast(NiFloatsExtraData, m_spExtraData)
                    ->SetValue(m_iFloatsExtraDataIndex, fValue);
            }
        }
    }
    
}
//---------------------------------------------------------------------------
bool NiFloatsExtraDataController::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator, unsigned short usIndex) const
{
    assert(usIndex == 0);
    return pkInterpolator->IsFloatValueSupported();
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
NiObject* NiFloatsExtraDataController::CreateClone(
    NiCloningProcess& kCloning)
{
    NiFloatsExtraDataController* pkClone = new NiFloatsExtraDataController;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
//---------------------------------------------------------------------------
void NiFloatsExtraDataController::CopyMembers(
    NiFloatsExtraDataController* pkDest, NiCloningProcess& kCloning)
{
    NiExtraDataController::CopyMembers(pkDest, kCloning);

    pkDest->m_iFloatsExtraDataIndex = m_iFloatsExtraDataIndex;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiFloatsExtraDataController::CreateObject()
{
    return new NiFloatsExtraDataController;
}
//---------------------------------------------------------------------------
void NiFloatsExtraDataController::LoadBinary(NiStream& kStream)
{
    NiExtraDataController::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_iFloatsExtraDataIndex);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        kStream.ReadLinkID();   // m_spFloatData
    }
}
//---------------------------------------------------------------------------
void NiFloatsExtraDataController::LinkObject(NiStream& kStream)
{
    NiExtraDataController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        NiFloatData* pkFloatData = (NiFloatData*)
            kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiFloatInterpolator(pkFloatData);
        m_spInterpolator->Collapse();
    }
}
//---------------------------------------------------------------------------
bool NiFloatsExtraDataController::RegisterStreamables(NiStream& kStream)
{
    return NiExtraDataController::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiFloatsExtraDataController::SaveBinary(NiStream& kStream)
{
    NiExtraDataController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_iFloatsExtraDataIndex);
}
//---------------------------------------------------------------------------
bool NiFloatsExtraDataController::IsEqual(NiObject* pkObject)
{
    if (!NiExtraDataController::IsEqual(pkObject))
    {
        return false;
    }

    NiFloatsExtraDataController* pkDest = (NiFloatsExtraDataController*)
        pkObject;

    if (m_iFloatsExtraDataIndex != pkDest->m_iFloatsExtraDataIndex)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer Strings
//---------------------------------------------------------------------------
void NiFloatsExtraDataController::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiExtraDataController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiFloatsExtraDataController::m_RTTI
        .GetName()));

    pkStrings->Add(NiGetViewerString("m_iFloatsExtraDataIndex",
        m_iFloatsExtraDataIndex));
}
//---------------------------------------------------------------------------
