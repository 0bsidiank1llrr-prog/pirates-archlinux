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

#include "NiAlphaAccumulator.h"
#include "NiCamera.h"

NiImplementRTTI(NiAlphaAccumulator, NiBackToFrontAccumulator);

//---------------------------------------------------------------------------
NiAlphaAccumulator::NiAlphaAccumulator() :
    m_bObserveNoSortHint(true),
    m_bSortByClosestPoint(false)
{ /* */ }
//---------------------------------------------------------------------------
NiAlphaAccumulator::~NiAlphaAccumulator ()
{ /* */ }
//---------------------------------------------------------------------------
void NiAlphaAccumulator::Sort ()
{
    m_iNumItems = m_kItems.GetSize();
    if (!m_iNumItems)
        return;

    if (m_iNumItems > m_iMaxItems)
    {
        delete[] m_ppkItems;

        m_iMaxItems = m_iNumItems;

        m_ppkItems = new NiGeometry*[m_iMaxItems];
        assert(m_ppkItems);

        delete[] m_pfDepths;
        m_pfDepths = new float[m_iMaxItems];
        assert(m_pfDepths);
    }

    NiTListIterator pkPos = m_kItems.GetHeadPos();

    NiPoint3 kViewDir = m_pkCamera->GetWorldDirection();

    if (m_bSortByClosestPoint)
    {
        for (int i = 0; i < m_iNumItems; i++)
        {
            m_ppkItems[i] = m_kItems.GetNext(pkPos);
            m_pfDepths[i] = 
                m_ppkItems[i]->GetWorldBound().GetCenter() * kViewDir - 
                m_ppkItems[i]->GetWorldBound().GetRadius();
        }
    }
    else
    {
        for (int i = 0; i < m_iNumItems; i++)
        {
            m_ppkItems[i] = m_kItems.GetNext(pkPos);
            m_pfDepths[i] = 
                m_ppkItems[i]->GetWorldBound().GetCenter() * kViewDir;
        }
    }

    SortObjectsByDepth(0, m_iNumItems - 1);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
NiObject* NiAlphaAccumulator::CreateClone(
    NiCloningProcess& kCloning)
{
    NiAlphaAccumulator* pkAccum = new NiAlphaAccumulator;
    CopyMembers(pkAccum, kCloning);
    return pkAccum;
}
//---------------------------------------------------------------------------
void NiAlphaAccumulator::CopyMembers(NiAlphaAccumulator* pkDest,
    NiCloningProcess& kCloning)
{
    NiBackToFrontAccumulator::CopyMembers(pkDest, kCloning);

    pkDest->m_bObserveNoSortHint = m_bObserveNoSortHint;
    pkDest->m_bSortByClosestPoint = m_bSortByClosestPoint;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiAlphaAccumulator::CreateObject()
{
    return new NiAlphaAccumulator;
}
//---------------------------------------------------------------------------
void NiAlphaAccumulator::LoadBinary(NiStream& kStream)
{
    NiBackToFrontAccumulator::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiAlphaAccumulator::LinkObject(NiStream& kStream)
{
    NiBackToFrontAccumulator::LinkObject(kStream);
}
//---------------------------------------------------------------------------
bool NiAlphaAccumulator::RegisterStreamables (NiStream& kStream)
{
    return NiBackToFrontAccumulator::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiAlphaAccumulator::SaveBinary (NiStream& kStream)
{
    NiBackToFrontAccumulator::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiAlphaAccumulator::IsEqual (NiObject* pkObject)
{
    if (!NiBackToFrontAccumulator::IsEqual(pkObject))
        return false;

    return true;
}
//---------------------------------------------------------------------------
