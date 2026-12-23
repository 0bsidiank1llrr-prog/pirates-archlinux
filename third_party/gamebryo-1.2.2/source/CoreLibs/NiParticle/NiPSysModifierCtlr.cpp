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

#include "NiPSysModifierCtlr.h"
#include <NiCloningProcess.h>

NiImplementRTTI(NiPSysModifierCtlr, NiSingleInterpController);

//---------------------------------------------------------------------------
NiPSysModifierCtlr::NiPSysModifierCtlr(const char* pcModifierName) :
    m_pcModifierName(NULL), m_pkModifier(NULL)
{
    SetModifierName(pcModifierName);
}
//---------------------------------------------------------------------------
NiPSysModifierCtlr::NiPSysModifierCtlr() : m_pcModifierName(NULL),
    m_pkModifier(NULL)
{
}
//---------------------------------------------------------------------------
NiPSysModifierCtlr::~NiPSysModifierCtlr()
{
    delete[] m_pcModifierName;
}
//---------------------------------------------------------------------------
void NiPSysModifierCtlr::SetTarget(NiObjectNET* pkTarget)
{
    // Clear the modifier pointer.
    m_pkModifier = NULL;

    // Call the base class SetTarget.
    NiSingleInterpController::SetTarget(pkTarget);

    // If the target was set to something other than NULL, retreive the
    // modifier pointer using the name.
    if (m_pTarget)
    {
        GetModifierPointerFromName();
    }
}
//---------------------------------------------------------------------------
void NiPSysModifierCtlr::HandleReset()
{
    // Default implementation does nothing.
}
//---------------------------------------------------------------------------
const char* NiPSysModifierCtlr::GetCtlrID() 
{
    return m_pcModifierName;
}
//---------------------------------------------------------------------------
bool NiPSysModifierCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) 
    const
{  
    if (!NiIsKindOf(NiParticleSystem, pkTarget) || !m_pcModifierName)
    {
        return false;
    }

    if (m_pTarget)
    {
        if (((NiParticleSystem*) pkTarget)->GetModifierByName(
            m_pcModifierName))
        {
            return true;
        }
    }

    return false;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
void NiPSysModifierCtlr::CopyMembers(NiPSysModifierCtlr* pkDest,
    NiCloningProcess& kCloning)
{
    NiSingleInterpController::CopyMembers(pkDest, kCloning);

    pkDest->SetModifierName(m_pcModifierName);
}
//---------------------------------------------------------------------------
void NiPSysModifierCtlr::ProcessClone(NiCloningProcess& kCloning)
{
    NiSingleInterpController::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bSuccess = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bSuccess);
    NiPSysModifierCtlr* pkDest = (NiPSysModifierCtlr*) pkClone;

    if (m_pTarget && pkDest->m_pTarget)
    {
        assert(m_pkModifier);

        bSuccess = kCloning.m_pkCloneMap->GetAt(m_pkModifier, pkClone);
        assert(bSuccess);

        pkDest->m_pkModifier = (NiPSysModifier*) pkClone;
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
void NiPSysModifierCtlr::LoadBinary(NiStream& kStream)
{
    NiSingleInterpController::LoadBinary(kStream);

    kStream.LoadCString(m_pcModifierName);
}
//---------------------------------------------------------------------------
void NiPSysModifierCtlr::LinkObject(NiStream& kStream)
{
    NiSingleInterpController::LinkObject(kStream);
}
//---------------------------------------------------------------------------
void NiPSysModifierCtlr::PostLinkObject(NiStream& kStream)
{
    NiSingleInterpController::PostLinkObject(kStream);

    if (m_pTarget)
    {
        GetModifierPointerFromName();
    }
}
//---------------------------------------------------------------------------
bool NiPSysModifierCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiSingleInterpController::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPSysModifierCtlr::SaveBinary(NiStream& kStream)
{
    NiSingleInterpController::SaveBinary(kStream);

    assert(m_pcModifierName);
    kStream.SaveCString(m_pcModifierName);
}
//---------------------------------------------------------------------------
bool NiPSysModifierCtlr::IsEqual(NiObject* pkObject)
{
    if (!NiSingleInterpController::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysModifierCtlr* pkDest = (NiPSysModifierCtlr*) pkObject;

    if ((m_pkModifier && !pkDest->m_pkModifier) ||
        (!m_pkModifier && pkDest->m_pkModifier) ||
        (m_pkModifier && pkDest->m_pkModifier && 
            !m_pkModifier->IsEqual(pkDest->m_pkModifier)))
    {
        return false;
    }

    if ((m_pcModifierName && !pkDest->m_pcModifierName) ||
        (!m_pcModifierName && pkDest->m_pcModifierName) ||
        (m_pcModifierName && pkDest->m_pcModifierName &&
            strcmp(m_pcModifierName, pkDest->m_pcModifierName) != 0))
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer strings
//---------------------------------------------------------------------------
void NiPSysModifierCtlr::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiSingleInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysModifierCtlr::m_RTTI.GetName()));

    assert(m_pcModifierName);
    pkStrings->Add(NiGetViewerString("Modifier Name", m_pcModifierName));
}
//---------------------------------------------------------------------------
