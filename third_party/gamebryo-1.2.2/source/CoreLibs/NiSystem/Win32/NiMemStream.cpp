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
#include "NiSystemPCH.h"

#include "NiRTLib.h"
#include "NiMemStream.h"

//---------------------------------------------------------------------------
NiMemStream::NiMemStream(const void* pBuffer, unsigned int uiSize)
{
    m_pBuffer = (char *) pBuffer;
    m_uiRead = 0;
    m_uiWrite = uiSize;
    m_uiAllocSize = 0;
    m_bFreeze = false;
}

//---------------------------------------------------------------------------
NiMemStream::NiMemStream()
{
    m_pBuffer = new char[m_uiAllocSize = 1024];
    assert(m_pBuffer != NULL);
    m_uiRead = m_uiWrite = 0;
    m_bFreeze = false;
}

//---------------------------------------------------------------------------
NiMemStream::~NiMemStream()
{
    if (m_uiAllocSize > 0 && !m_bFreeze)
    {
        delete[] m_pBuffer;
    }
}

//---------------------------------------------------------------------------
NiMemStream::operator bool() const
{
    return true;
}

//---------------------------------------------------------------------------
unsigned int NiMemStream::Read(void* pBuffer, unsigned int uiBytes)
{
    unsigned int uiUnreadBytes;

    uiUnreadBytes = m_uiWrite - m_uiRead;
    if (uiBytes > uiUnreadBytes)
    {
        uiBytes = uiUnreadBytes;
    }
    
    memcpy(pBuffer, &m_pBuffer[m_uiRead], uiBytes);
    m_uiRead += uiBytes;
    return uiBytes;
}

//---------------------------------------------------------------------------
unsigned int NiMemStream::Write(const void* pBuffer, unsigned int uiBytes)
{
    // can't write to a stream created with a user-specified buffer
    if (m_uiAllocSize == 0)
        return 0;

    unsigned int uiUnwrittenBytes = m_uiAllocSize - m_uiWrite;

    if (uiBytes > uiUnwrittenBytes)
    {
        // If doubling buffer size would make enough room, do that. 
        // Otherwise allocate exactly enough room for the write

        unsigned int uiNewSize = 
            (uiBytes <= uiUnwrittenBytes + m_uiAllocSize) ?
            (2 * m_uiAllocSize) : 
            (m_uiAllocSize + uiBytes - uiUnwrittenBytes);

        char *pNewBuffer = new char[uiNewSize];
        assert(pNewBuffer != NULL);

        memcpy(pNewBuffer, m_pBuffer, m_uiWrite);
        delete[] m_pBuffer;
        m_pBuffer = pNewBuffer;
        m_uiAllocSize = uiNewSize;
    }

    memcpy(&m_pBuffer[m_uiWrite], pBuffer, uiBytes);
    m_uiWrite += uiBytes;
    return uiBytes;
}

//---------------------------------------------------------------------------
void* NiMemStream::Str()
{
    m_bFreeze = true;
    return m_pBuffer;
}

//---------------------------------------------------------------------------
void NiMemStream::Freeze(bool bFreeze)
{
    m_bFreeze = bFreeze;
}

//---------------------------------------------------------------------------
