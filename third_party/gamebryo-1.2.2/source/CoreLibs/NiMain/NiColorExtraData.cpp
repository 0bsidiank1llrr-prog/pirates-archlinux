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

#include "NiColorExtraData.h"

NiImplementRTTI(NiColorExtraData,NiExtraData);


//---------------------------------------------------------------------------
NiColorExtraData::NiColorExtraData(const NiColorA kColorA)
{
    SetValue(kColorA);
}
//---------------------------------------------------------------------------
NiColorExtraData::NiColorExtraData(const NiColor kColor)
{
    SetValue(kColor);
    m_kColorA.a = 1.0f;
}
//---------------------------------------------------------------------------
void NiColorExtraData::SetValue(const NiColorA kColorA)
{
    m_kColorA = kColorA;
}
//---------------------------------------------------------------------------
void NiColorExtraData::SetValue(const NiColor kColor)
{
    m_kColorA.r = kColor.r;
    m_kColorA.g = kColor.g;
    m_kColorA.b = kColor.b;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiColorExtraData::CreateClone(
    NiCloningProcess& kCloning)
{
    NiColorExtraData* pExtra = new NiColorExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}
//---------------------------------------------------------------------------
void NiColorExtraData::CopyMembers(NiColorExtraData* pDest,
    NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    pDest->m_kColorA = m_kColorA;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiColorExtraData::CreateObject()
{
    return new NiColorExtraData;
}
//---------------------------------------------------------------------------
void NiColorExtraData::LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 14))
    {
        NiColor kTmpColor;
        kTmpColor.LoadBinary(kStream);

        m_kColorA.r = kTmpColor.r;
        m_kColorA.g = kTmpColor.g;
        m_kColorA.b = kTmpColor.b;
        m_kColorA.a = 1.0f;
    }
    else
    {
        m_kColorA.LoadBinary(kStream);
    }
}
//---------------------------------------------------------------------------
void NiColorExtraData::LinkObject(NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiColorExtraData::RegisterStreamables(NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiColorExtraData::SaveBinary(NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);
    m_kColorA.SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiColorExtraData::IsEqual(NiObject* pObject)
{
    if (!pObject)
    {
        return false;
    }

    NiColorExtraData* pExtra = (NiColorExtraData*) pObject;

    if (m_kColorA != pExtra->m_kColorA)
    {
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
void NiColorExtraData::GetViewerStrings(NiTArray<char*>* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiColorExtraData::m_RTTI.GetName()));
    pStrings->Add(m_kColorA.GetViewerString("Color = "));
}
//---------------------------------------------------------------------------
