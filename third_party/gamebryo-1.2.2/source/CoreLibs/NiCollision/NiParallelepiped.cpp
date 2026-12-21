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
#include "NiCollisionPCH.h"

#include "NiParallelepiped.h"

//---------------------------------------------------------------------------
NiPoint3 NiParallelepiped::GetPoint(float fS0, float fS1, float fS2) const
{
    return m_kOrigin + fS0 * m_kEdge0 + fS1 * m_kEdge1 + fS2 * m_kEdge2;
}
//---------------------------------------------------------------------------
bool NiParallelepiped::operator==(const NiParallelepiped& kPpd) const
{
    return m_kOrigin == kPpd.m_kOrigin
        && m_kEdge0 == kPpd.m_kEdge0
        && m_kEdge1 == kPpd.m_kEdge1
        && m_kEdge2 == kPpd.m_kEdge2;
}
//---------------------------------------------------------------------------
bool NiParallelepiped::operator!=(const NiParallelepiped& kPpd) const
{
    return !operator==(kPpd);
}
//---------------------------------------------------------------------------
void NiParallelepiped::LoadBinary(NiStream& kStream)
{
    m_kOrigin.LoadBinary(kStream);
    m_kEdge0.LoadBinary(kStream);
    m_kEdge1.LoadBinary(kStream);
    m_kEdge2.LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiParallelepiped::SaveBinary(NiStream& kStream)
{
    m_kOrigin.SaveBinary(kStream);
    m_kEdge0.SaveBinary(kStream);
    m_kEdge1.SaveBinary(kStream);
    m_kEdge2.SaveBinary(kStream);
}
//---------------------------------------------------------------------------
