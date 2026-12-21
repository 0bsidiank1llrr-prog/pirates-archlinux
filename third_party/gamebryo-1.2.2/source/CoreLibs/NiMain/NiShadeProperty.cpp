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

#include "NiBool.h"
#include "NiShadeProperty.h"

NiImplementRTTI(NiShadeProperty,NiProperty);

NiShadePropertyPtr NiShadeProperty::ms_spDefault;

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiShadeProperty::CreateClone(
     NiCloningProcess& kCloning)
{
    NiShadeProperty* pDest = new NiShadeProperty;
    CopyMembers(pDest, kCloning);
    return pDest;
}
//---------------------------------------------------------------------------
void NiShadeProperty::CopyMembers(NiShadeProperty* pDest,
    NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pDest, kCloning);
    pDest->m_uFlags = m_uFlags;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiShadeProperty::CreateObject()
{
    return new NiShadeProperty;
}
//---------------------------------------------------------------------------
void NiShadeProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);
// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        // Grab flag array
        m_uFlags = kStream.GetLastNiPropertyFlags();

        // Shift off bits used by NiProperty
        m_uFlags >>= NiProperty::MAX_POS;

        // Zero out bits unused by NiShadeProperty
        m_uFlags &= ((1 << MAX_POS) - 1);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }
// --- End NIF conversion code
}
//---------------------------------------------------------------------------
void NiShadeProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiShadeProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiShadeProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
}
//---------------------------------------------------------------------------
bool NiShadeProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiShadeProperty* pkShade = (NiShadeProperty*) pkObject;

    if (GetSmooth() != pkShade->GetSmooth())
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiShadeProperty::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiShadeProperty::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bSmooth",GetSmooth()));
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// NiStaticDataManager
//---------------------------------------------------------------------------
void NiShadeProperty::_SDMInit()
{
    ms_spDefault = new NiShadeProperty;
}
//---------------------------------------------------------------------------
    
void NiShadeProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}
//---------------------------------------------------------------------------
