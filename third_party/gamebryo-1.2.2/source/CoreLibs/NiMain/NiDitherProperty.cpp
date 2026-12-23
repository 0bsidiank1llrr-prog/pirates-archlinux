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
#include "NiDitherProperty.h"

NiImplementRTTI(NiDitherProperty,NiProperty);

NiDitherPropertyPtr NiDitherProperty::ms_spDefault;

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiDitherProperty::CreateClone(
    NiCloningProcess& kCloning)
{
    NiDitherProperty* pkDest = new NiDitherProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}
//---------------------------------------------------------------------------
void NiDitherProperty::CopyMembers(NiDitherProperty* pkDest,
    NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiDitherProperty::CreateObject()
{
    return new NiDitherProperty;
}
//---------------------------------------------------------------------------
void NiDitherProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);
// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        // Grab flag array
        m_uFlags = kStream.GetLastNiPropertyFlags();

        // Shift off bits used by NiProperty
        m_uFlags >>= NiProperty::MAX_POS;

        // Zero out bits unused by NiDitherProperty
        m_uFlags &= ((1 << MAX_POS) - 1);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }
// --- End NIF conversion code
}
//---------------------------------------------------------------------------
void NiDitherProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiDitherProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiDitherProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
}
//---------------------------------------------------------------------------
bool NiDitherProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiDitherProperty* pkDither = (NiDitherProperty*) pkObject;

    if (GetDithering() != pkDither->GetDithering())
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiDitherProperty::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiDitherProperty::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bDither", GetDithering()));
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// NiStaticDataManager
//---------------------------------------------------------------------------
void NiDitherProperty::_SDMInit()
{
    ms_spDefault = new NiDitherProperty;
}
//---------------------------------------------------------------------------
    
void NiDitherProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}
//---------------------------------------------------------------------------
