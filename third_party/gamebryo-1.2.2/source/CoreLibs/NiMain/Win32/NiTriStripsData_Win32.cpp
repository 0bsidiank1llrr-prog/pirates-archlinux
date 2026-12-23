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

#include "NiTriStripsData.h"

//---------------------------------------------------------------------------
void NiTriStripsData::CalculateNormals ()
{
    CreateNormals(true);
    
    unsigned short ui0, ui1, ui2;
    NiPoint3 e1;
    NiPoint3 e2;
    NiPoint3 normal;
    const unsigned short *pStripLists = m_pusStripLists;
    

    //  Cycle through all the strips
    for ( unsigned short ii = 0; ii < m_usStrips; ii++ )
    {
        for ( unsigned short jj = 2; jj < m_pusStripLengths[ii]; jj++ )
        {
            // get indices to triangle vertices (depends on curr tri)
            if ( ( jj % 2 ) == 0 )
            {
                ui0 = pStripLists[jj - 2];
                ui1 = pStripLists[jj - 1];
                ui2 = pStripLists[jj - 0];
            }
            else
            {
                ui0 = pStripLists[jj - 2];
                ui1 = pStripLists[jj - 0];
                ui2 = pStripLists[jj - 1];
            }
            // compute normal vector
            e1 = m_pkVertex[ui1] - m_pkVertex[ui0];
            e2 = m_pkVertex[ui2] - m_pkVertex[ui1];
            normal = e1.Cross(e2);

            NiPoint3::UnitizeVector(normal);
    
            // update the running sum of normals at the various vertices
            m_pkNormal[ui0] += normal;
            m_pkNormal[ui1] += normal;
            m_pkNormal[ui2] += normal;
        }
        
        pStripLists += m_pusStripLengths[ii];
    }
    
    NiPoint3::UnitizeVectors(m_pkNormal, m_usVertices, sizeof(m_pkNormal[0]));
    MarkAsChanged(NORMAL_MASK);
}
//---------------------------------------------------------------------------
