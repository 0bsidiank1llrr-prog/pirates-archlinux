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

#include "NiObjectGroup.h"

//---------------------------------------------------------------------------
NiObjectGroup::NiObjectGroup(unsigned int uiBytes)
{
    m_uiSize = uiBytes;

    if (uiBytes)
        m_pvBuffer = new char[uiBytes];
    else
        m_pvBuffer = 0;

    m_pvFree = m_pvBuffer;
    m_uiRefCount = 0;
}
//---------------------------------------------------------------------------
NiObjectGroup::~NiObjectGroup()
{
    delete[] (char*) m_pvBuffer;
}
//---------------------------------------------------------------------------
