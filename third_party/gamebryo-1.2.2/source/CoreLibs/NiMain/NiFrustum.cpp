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

#include "NiFrustum.h"
#include <NiRTLib.h>

//---------------------------------------------------------------------------
NiFrustum::NiFrustum(bool bOrtho) : m_bOrtho(bOrtho)
{
}
//---------------------------------------------------------------------------
NiFrustum::NiFrustum(float fLeft, float fRight, float fTop, float fBottom,
    float fNear, float fFar, bool bOrtho)
    :
    m_fLeft(fLeft),
    m_fRight(fRight),
    m_fTop(fTop),
    m_fBottom(fBottom),
    m_fNear(fNear),
    m_fFar(fFar),
    m_bOrtho(bOrtho)
{
}
//---------------------------------------------------------------------------
char* NiFrustum::GetViewerString(const char* pcPrefix) const
{
    char* pcString = new char[strlen(pcPrefix)+80];

    sprintf(pcString,"%s = (N=%g,F=%g,L=%g,R=%g,T=%g,B=%g,O=%u)",
        pcPrefix,m_fNear,m_fFar,m_fLeft,m_fRight,m_fTop,m_fBottom,m_bOrtho);

    return pcString;
}
//---------------------------------------------------------------------------
