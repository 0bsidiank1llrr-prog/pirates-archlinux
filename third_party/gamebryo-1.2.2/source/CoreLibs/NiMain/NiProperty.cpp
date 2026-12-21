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

#include "NiProperty.h"
#include "NiTimeController.h"

NiImplementRTTI(NiProperty,NiObjectNET);

//---------------------------------------------------------------------------
void NiProperty::Update(float fTime)
{
    NiTimeController* pkControl = GetControllers();
    for (/**/; pkControl; pkControl = pkControl->GetNext())
        pkControl->Update(fTime);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
void NiProperty::CopyMembers(NiProperty* pkDest,
    NiCloningProcess& kCloning)
{
    NiObjectNET::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiProperty::LoadBinary(NiStream& kStream)
{
    NiObjectNET::LoadBinary(kStream);

// --- Begin NIF conversion code
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        // Save flag array for derived classes to use
        unsigned short usFlags;
        NiStreamLoadBinary(kStream, usFlags);
        kStream.SetLastNiPropertyFlags(usFlags);
    }
// --- End NIF conversion code
}
//---------------------------------------------------------------------------
void NiProperty::LinkObject(NiStream& kStream)
{
    NiObjectNET::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiProperty::RegisterStreamables(NiStream& kStream)
{
    return NiObjectNET::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiProperty::SaveBinary(NiStream& kStream)
{
    NiObjectNET::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiProperty::IsEqual(NiObject* pkObject)
{
    return NiObjectNET::IsEqual(pkObject);
}
//---------------------------------------------------------------------------
void NiProperty::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiObjectNET::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiProperty::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------
