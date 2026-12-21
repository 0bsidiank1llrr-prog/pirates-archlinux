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
#include "NiAnimationPCH.h"

#include <NiRTLib.h>
#include <NiStream.h>
#include "NiTextKey.h"

//---------------------------------------------------------------------------
NiTextKey::NiTextKey (float fTime, char* pText)
{
    m_fTime = fTime;
    m_pText = 0;
    SetText(pText);
}
//---------------------------------------------------------------------------
NiTextKey::~NiTextKey()
{
    if (m_pText)
        delete [] m_pText;
}
//---------------------------------------------------------------------------
void NiTextKey::SetText (char* pText)
{
    if ( m_pText )
    {
        delete[] m_pText;
        m_pText = 0;
    }

    if ( pText )
    {
        m_pText = new char[strlen(pText)+1];
        assert( m_pText );
        strcpy(m_pText,pText);
    }
}
//---------------------------------------------------------------------------
NiTextKey* NiTextKey::Copy ()
{
    NiTextKey* pCopy = new NiTextKey();
    pCopy->SetTime(m_fTime);
    pCopy->SetText(m_pText);
    return pCopy;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiTextKey::LoadBinary (NiStream& stream)
{
    NiStreamLoadBinary(stream,m_fTime);
    stream.LoadCString(m_pText);
}
//---------------------------------------------------------------------------
void NiTextKey::SaveBinary (NiStream& stream)
{
    NiStreamSaveBinary(stream,m_fTime);
    stream.SaveCString(m_pText);
}
//---------------------------------------------------------------------------
