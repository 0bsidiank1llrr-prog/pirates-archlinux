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
#include "NiSpecularProperty.h"

NiImplementRTTI(NiSpecularProperty,NiProperty);

NiSpecularPropertyPtr NiSpecularProperty::ms_spDefault;

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiSpecularProperty::CreateClone(
    NiCloningProcess& kCloning)
{
    NiSpecularProperty* pkDest = new NiSpecularProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}
//---------------------------------------------------------------------------
void NiSpecularProperty::CopyMembers(NiSpecularProperty* pkDest,
    NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiSpecularProperty::CreateObject()
{
    return new NiSpecularProperty;
}
//---------------------------------------------------------------------------
void NiSpecularProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);
// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        // Grab flag array
        m_uFlags = kStream.GetLastNiPropertyFlags();

        // Shift off bits used by NiProperty
        m_uFlags >>= NiProperty::MAX_POS;

        // Zero out bits unused by NiSpecularProperty
        m_uFlags &= ((1 << MAX_POS) - 1);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }
// --- End NIF conversion code
}
//---------------------------------------------------------------------------
void NiSpecularProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiSpecularProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiSpecularProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
}
//---------------------------------------------------------------------------
bool NiSpecularProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiSpecularProperty* pkSpecular = (NiSpecularProperty*) pkObject;

    if (GetSpecular() != pkSpecular->GetSpecular())
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiSpecularProperty::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiSpecularProperty::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bSpec", GetSpecular()));
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// NiStaticDataManager
//---------------------------------------------------------------------------
void NiSpecularProperty::_SDMInit()
{
    ms_spDefault = new NiSpecularProperty;
}
//---------------------------------------------------------------------------
    
void NiSpecularProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}
//---------------------------------------------------------------------------
