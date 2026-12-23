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

#include "NiPSysModifier.h"
#include <NiStream.h>
#include "NiParticleSystem.h"
#include <NiCloningProcess.h>

NiImplementRTTI(NiPSysModifier, NiObject);

const float NiPSysModifier::ms_fEpsilon = 0.0001f;

//---------------------------------------------------------------------------
NiPSysModifier::NiPSysModifier(const char* pcName, unsigned int uiOrder) :
    m_pcName(NULL), m_uiOrder(uiOrder), m_pkTarget(NULL), m_bActive(true)
{
    SetName(pcName);
}
//---------------------------------------------------------------------------
NiPSysModifier::NiPSysModifier() : m_pcName(NULL), m_uiOrder(0),
    m_pkTarget(NULL), m_bActive(true)
{
}
//---------------------------------------------------------------------------
NiPSysModifier::~NiPSysModifier()
{
    delete[] m_pcName;
}
//---------------------------------------------------------------------------
void NiPSysModifier::Initialize(NiPSysData* pkData,
    unsigned short usNewParticle)
{
    // Default implementation does nothing.
}
//---------------------------------------------------------------------------
void NiPSysModifier::HandleReset()
{
    // Default implementation does nothing.
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Cloning
//---------------------------------------------------------------------------
void NiPSysModifier::CopyMembers(NiPSysModifier* pkDest,
    NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    pkDest->SetName(m_pcName);
    pkDest->m_uiOrder = m_uiOrder;
    pkDest->m_bActive = m_bActive;
}
//---------------------------------------------------------------------------
void NiPSysModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiObject::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiPSysModifier* pkDest = (NiPSysModifier*) pkClone;

    bCloned = kCloning.m_pkCloneMap->GetAt(m_pkTarget, pkClone);
    assert(bCloned);
    pkDest->m_pkTarget = (NiParticleSystem*) pkClone;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
void NiPSysModifier::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    kStream.LoadCString(m_pcName);
    NiStreamLoadBinary(kStream, m_uiOrder);
    kStream.ReadLinkID();   // m_pkTarget
    NiBool bActive;
    NiStreamLoadBinary(kStream, bActive);
    m_bActive = (bActive == 0) ? false : true;
}
//---------------------------------------------------------------------------
void NiPSysModifier::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);

    kStream.GetObjectFromLinkID();  // m_pkTarget
}
//---------------------------------------------------------------------------
bool NiPSysModifier::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiPSysModifier::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    assert(m_pcName);
    kStream.SaveCString(m_pcName);
    NiStreamSaveBinary(kStream, m_uiOrder);
    kStream.SaveLinkID(m_pkTarget);
    NiStreamSaveBinary(kStream, NiBool(m_bActive));
}
//---------------------------------------------------------------------------
bool NiPSysModifier::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysModifier* pkDest = (NiPSysModifier*) pkObject;
    if (!m_pcName || !pkDest->m_pcName ||
        (m_pcName && pkDest->m_pcName &&
            strcmp(m_pcName, pkDest->m_pcName) != 0))
    {
        return false;
    }

    if (m_uiOrder != pkDest->m_uiOrder ||
        m_bActive != pkDest->m_bActive)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Viewer strings
//---------------------------------------------------------------------------
void NiPSysModifier::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysModifier::m_RTTI.GetName()));

    assert(m_pcName);
    pkStrings->Add(NiGetViewerString("Name", m_pcName));
    pkStrings->Add(NiGetViewerString("Order", m_uiOrder));
    pkStrings->Add(NiGetViewerString("Active", m_bActive));
}
//---------------------------------------------------------------------------
