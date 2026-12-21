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

#include "NiRendererSpecificProperty.h"

NiImplementRTTI(NiRendererSpecificProperty, NiProperty);

NiRendererSpecificPropertyPtr NiRendererSpecificProperty::ms_spDefault;

//---------------------------------------------------------------------------
NiRendererSpecificProperty::RendererData::~RendererData()
{
    /* */
}
//---------------------------------------------------------------------------
NiRendererSpecificProperty::NiRendererSpecificProperty()
{
    m_pkRendererData = NULL;
}
//---------------------------------------------------------------------------
NiRendererSpecificProperty::~NiRendererSpecificProperty()
{
    delete m_pkRendererData;
}
//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiRendererSpecificProperty::CreateClone(
    NiCloningProcess& kCloning)
{
    NiRendererSpecificProperty* pkDest = new NiRendererSpecificProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}
//---------------------------------------------------------------------------
void NiRendererSpecificProperty::CopyMembers(
    NiRendererSpecificProperty* pkDest,
    NiCloningProcess& kCloning)
{
    if (m_pkRendererData)
    {
        pkDest->m_pkRendererData = m_pkRendererData->CreateClone(
            kCloning);
    }
    else
    {
        pkDest->m_pkRendererData = 0;
    }

    NiProperty::CopyMembers(pkDest, kCloning);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiRendererSpecificProperty::CreateObject()
{
    return new NiRendererSpecificProperty;
}
//---------------------------------------------------------------------------
void NiRendererSpecificProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiRendererSpecificProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiRendererSpecificProperty::RegisterStreamables(NiStream& kStream)
{
    if (!NiProperty::RegisterStreamables(kStream))
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiRendererSpecificProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiRendererSpecificProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    return true;
}
//---------------------------------------------------------------------------
void NiRendererSpecificProperty::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiRendererSpecificProperty::m_RTTI.GetName()));
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// NiStaticDataManager
//---------------------------------------------------------------------------
void NiRendererSpecificProperty::_SDMInit()
{
    ms_spDefault = new NiRendererSpecificProperty;
}
//---------------------------------------------------------------------------
    
void NiRendererSpecificProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}
//---------------------------------------------------------------------------
