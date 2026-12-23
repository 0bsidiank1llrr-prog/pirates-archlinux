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

#include <NiAVObject.h>
#include "NiCollisionTraversals.h"
#include "NiPick.h"

//---------------------------------------------------------------------------
NiPick::NiPick()
{
    m_ePickType = FIND_ALL;
    m_eSortType = SORT;
    m_eIntersectType = TRIANGLE_INTERSECT;
    m_eCoordinateType = WORLD_COORDINATES;
    m_bFrontOnly = true;
    m_bObserveAppCullFlag = false;
    m_spRoot = 0;
    m_bReturnTexture = false;
    m_bReturnNormal = false;
    m_bReturnSmoothNormal = false;
    m_bReturnColor = false;
    m_pLastAddedRecord = 0;
}
//---------------------------------------------------------------------------
NiPick::~NiPick()
{
    ClearResultsArray();
}
//---------------------------------------------------------------------------
void NiPick::ClearResultsArray()
{
    if (m_pickResults.GetSize())
    {
        for (unsigned int i = 0; i < m_pickResults.GetSize(); i++)
            delete m_pickResults.RemoveAt(i);
    }
}
//---------------------------------------------------------------------------
bool NiPick::PickObjects(const NiPoint3 &kOrigin, const NiPoint3 &kDir,
    bool bAppend)
{
    // If not appending, clear earlier pick results.
    if (!bAppend)
        ClearResultsArray();

    // Find intersections.
    if (!NiCollisionTraversals::FindIntersections(kOrigin, kDir, *this,
        m_spRoot))
    {
        return false;
    }
    if (!m_pickResults.GetEffectiveSize())
        return false;

    // When using BOUND_INTERSECT, sort mode is ignored.
    if (m_eSortType == NO_SORT || m_eIntersectType == BOUND_INTERSECT)
        return true;

    if (m_pickResults.GetEffectiveSize() > 1)
    {
        unsigned int uiSize = m_pickResults.GetSize();
        unsigned int i;
        Record* pRecord0;
        Record* pRecord1;
        Record* pSave;

        if (m_ePickType == FIND_ALL)
        {
            // Sort array by intersection distance from viewer, closest to
            // farthest.  Uses bubble sort since number of intersections is
            // typically small.
            for (i = 0; i < uiSize; i++)
            {
                pRecord0 = m_pickResults.GetAt(i);
                if (!pRecord0)
                    continue;

                for (unsigned int j = i+1; j < uiSize; j++)
                {
                    pRecord1 = m_pickResults.GetAt(j);
                    if (!pRecord1)
                        continue;

                    if (pRecord1->GetDistance() < pRecord0->GetDistance())
                    {
                        pSave = pRecord0;
                        pRecord0 = pRecord1;
                        pRecord1 = pSave;
                        m_pickResults.SetAt(i,pRecord0);
                        m_pickResults.SetAt(j,pRecord1);
                    }
                }
            }
        }
        else 
        {
            // Sort array by intersection distance from viewer.  Eliminate all
            // but the closest intersected object.
            pRecord0 = m_pickResults.GetAt(0);
            assert(pRecord0);

            for (i = 1; i < uiSize; i++)
            {
                pRecord1 = m_pickResults.RemoveAt(i);
                if (pRecord1)
                {
                    if (pRecord1->GetDistance() < pRecord0->GetDistance())
                    {
                        pSave = pRecord0;
                        pRecord0 = pRecord1;
                        delete pSave;
                    }
                    else
                    {
                        delete pRecord1;
                    }
                }
            }
            m_pickResults.SetAt(0,pRecord0);
        }
    }

    return true;
}
//---------------------------------------------------------------------------
