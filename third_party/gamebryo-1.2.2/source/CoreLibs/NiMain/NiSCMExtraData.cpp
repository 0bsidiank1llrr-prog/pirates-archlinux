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

#include "NiSCMExtraData.h"

NiImplementRTTI(NiSCMExtraData, NiExtraData);

const unsigned int NiSCMExtraData::m_uiPassShift = 16;

//---------------------------------------------------------------------------
NiSCMExtraData::NiSCMExtraData(const char* pcName, 
    unsigned int uiNumVertexEntries, unsigned int uiNumPixelEntries)
{
    SetName(pcName);
    
    m_auiNumEntries[VERTEX] = uiNumVertexEntries;
    m_auiCurrentEntry[VERTEX] = 0;
    if (uiNumVertexEntries)
        m_apkEntries[VERTEX] = new SCMExtraDataEntry[uiNumVertexEntries];
    else 
        m_apkEntries[VERTEX] = 0;
    
    m_auiNumEntries[PIXEL] = uiNumPixelEntries;
    m_auiCurrentEntry[PIXEL] = 0;
    if (uiNumPixelEntries)
        m_apkEntries[PIXEL] = new SCMExtraDataEntry[uiNumPixelEntries];
    else
        m_apkEntries[PIXEL] = 0;
    
}
//---------------------------------------------------------------------------
NiSCMExtraData::~NiSCMExtraData()
{
    delete m_apkEntries[VERTEX];
    delete m_apkEntries[PIXEL];
}
//---------------------------------------------------------------------------

// By default we neither stream nor clone these extra data objects since
// they only exist to hold temporary cached values.

bool NiSCMExtraData::IsCloneable() const
{
    return false;
}
//---------------------------------------------------------------------------
bool NiSCMExtraData::IsStreamable() const
{
    return false;
}
//---------------------------------------------------------------------------
