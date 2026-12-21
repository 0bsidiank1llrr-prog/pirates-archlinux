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

#include "NiExtraDataController.h"
#include <NiCloningProcess.h>

NiImplementRTTI(NiExtraDataController, NiSingleInterpController);

//---------------------------------------------------------------------------
NiExtraDataController::NiExtraDataController(const char* pcExtraDataName) :
    m_pcExtraDataName(NULL)
{
    SetExtraDataName(pcExtraDataName);
}
//---------------------------------------------------------------------------
NiExtraDataController::NiExtraDataController() : m_pcExtraDataName(NULL)
{
}
//---------------------------------------------------------------------------
NiExtraDataController::~NiExtraDataController()
{
    delete[] m_pcExtraDataName;
}
//---------------------------------------------------------------------------
void NiExtraDataController::SetTarget(NiObjectNET* pkTarget)
{
    // Clear the extra data pointer.
    m_spExtraData = NULL;

    // Call the base class SetTarget.
    NiSingleInterpController::SetTarget(pkTarget);

    // If the target was set to something other than NULL, retreive the extra
    // data pointer using the name.
    if (m_pTarget)
    {
        GetExtraDataPointerFromName();
    }
}
//---------------------------------------------------------------------------
bool NiExtraDataController::InterpTargetIsCorrectType(NiObjectNET* pkTarget)
    const
{
    if (!NiIsKindOf(NiObjectNET, pkTarget) || !m_pcExtraDataName)
    {
        return false;
    }

    if (pkTarget)
    {
        for (unsigned int ui = 0 ; ui < pkTarget->GetExtraDataSize(); ui++)
        {
            NiExtraData* pkExtraData = pkTarget->GetExtraDataAt(ui);
            const char* pcExtraDataName = pkExtraData->GetName();

            if (pcExtraDataName &&
                strcmp(m_pcExtraDataName, pcExtraDataName) == 0)
            {
                return true;
            }
        }
    }

    return false;
}
//---------------------------------------------------------------------------
const char* NiExtraDataController::GetCtlrID()
{
    return m_pcExtraDataName;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
void NiExtraDataController::CopyMembers (NiExtraDataController* pkDest,
    NiCloningProcess& kCloning)
{
    NiSingleInterpController::CopyMembers(pkDest, kCloning);

    pkDest->SetExtraDataName(m_pcExtraDataName);
}
//---------------------------------------------------------------------------
void NiExtraDataController::ProcessClone(
    NiCloningProcess& kCloning)
{
    NiSingleInterpController::ProcessClone(kCloning);

    NiExtraDataController* pkClone;
    bool bSuccess = kCloning.m_pkCloneMap->GetAt(this, (NiObject*&) pkClone);
    assert(bSuccess);

    if (m_pTarget && pkClone->m_pTarget)
    {
        assert(m_spExtraData);

        NiExtraData* pkClonedExtraData;
        bSuccess = kCloning.m_pkCloneMap->GetAt(m_spExtraData, (NiObject*&)
            pkClonedExtraData);
        assert(bSuccess);

        pkClone->m_spExtraData = pkClonedExtraData;
    }
}
//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiExtraDataController::LoadBinary (NiStream& kStream)
{
    NiSingleInterpController::LoadBinary(kStream);

    kStream.LoadCString(m_pcExtraDataName);
}
//---------------------------------------------------------------------------
void NiExtraDataController::LinkObject (NiStream& kStream)
{
    NiSingleInterpController::LinkObject(kStream);
}
//---------------------------------------------------------------------------
void NiExtraDataController::PostLinkObject(NiStream& kStream)
{
    NiSingleInterpController::PostLinkObject(kStream);

    if (m_pTarget)
    {
        GetExtraDataPointerFromName();
    }
}
//---------------------------------------------------------------------------
bool NiExtraDataController::RegisterStreamables (NiStream& kStream)
{
    if (!NiSingleInterpController::RegisterStreamables(kStream))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiExtraDataController::SaveBinary (NiStream& kStream)
{
    NiSingleInterpController::SaveBinary(kStream);

    assert(m_pcExtraDataName);
    kStream.SaveCString(m_pcExtraDataName);
}
//---------------------------------------------------------------------------
bool NiExtraDataController::IsEqual(NiObject* pkObject)
{
    if (!NiSingleInterpController::IsEqual(pkObject))
    {
        return false;
    }

    NiExtraDataController* pkControl = (NiExtraDataController*) pkObject;

    if ((m_spExtraData && !pkControl->m_spExtraData) ||
        (!m_spExtraData && pkControl->m_spExtraData) ||
        (m_spExtraData && pkControl->m_spExtraData && 
            !m_spExtraData->IsEqual(pkControl->m_spExtraData)))
    {
        return false;
    }

    if ((m_pcExtraDataName && !pkControl->m_pcExtraDataName) ||
        (!m_pcExtraDataName && pkControl->m_pcExtraDataName) ||
        (m_pcExtraDataName && pkControl->m_pcExtraDataName &&
            strcmp(m_pcExtraDataName, pkControl->m_pcExtraDataName) != 0))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiExtraDataController::GetViewerStrings (NiTArray<char*>* pkStrings)
{
    NiSingleInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiExtraDataController::m_RTTI
        .GetName()));

    assert(m_pcExtraDataName);
    pkStrings->Add(NiGetViewerString("Extra Data Name", m_pcExtraDataName));
}
//---------------------------------------------------------------------------
