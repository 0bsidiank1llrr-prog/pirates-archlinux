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

#include "NiShaderDescBase.h"
#include <NiSystem.h>

//---------------------------------------------------------------------------
NiShaderDescBase::NiShaderDescBase() :
    m_pszName(0), 
    m_pszDesc(0)
{
}
//---------------------------------------------------------------------------
NiShaderDescBase::~NiShaderDescBase()
{
    delete [] m_pszName;
    delete [] m_pszDesc;
}
//---------------------------------------------------------------------------
const char* NiShaderDescBase::GetName() const
{
    return m_pszName;
}
//---------------------------------------------------------------------------
const char* NiShaderDescBase::GetDescription() const
{
    return m_pszDesc;
}
//---------------------------------------------------------------------------
void NiShaderDescBase::SetName(const char* pszName)
{
    delete [] m_pszName;
    m_pszName = 0;

    if (pszName && strcmp(pszName, ""))
    {
        m_pszName = new char[strlen(pszName) + 1];
        assert(m_pszName);
        strcpy(m_pszName, pszName);
    }
}
//---------------------------------------------------------------------------
void NiShaderDescBase::SetDescription(const char* pszDesc)
{
    delete [] m_pszDesc;
    m_pszDesc = 0;

    if (pszDesc && strcmp(pszDesc, ""))
    {
        m_pszDesc = new char[strlen(pszDesc) + 1];
        assert(m_pszDesc);
        strcpy(m_pszDesc, pszDesc);
    }
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::SaveBinary(NiBinaryStream& kStream)
{
    if (!WriteString(kStream, m_pszName))
        return false;
    if (!WriteString(kStream, m_pszDesc))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::LoadBinary(NiBinaryStream& kStream)
{
    if (!AllocateAndReadString(kStream, m_pszName))
        return false;
    if (!AllocateAndReadString(kStream, m_pszDesc))
        return false;
    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::WriteString(NiBinaryStream& kStream, 
    const char* pszString)
{
    unsigned int uiLen;
    
    if (!pszString)
        uiLen = 0;
    else
        uiLen = strlen(pszString);

    unsigned int uiSize = sizeof(unsigned int);
    unsigned int uiWrote = kStream.Write(&uiLen, uiSize);
    if (uiWrote != uiSize)
        return false;

    if (uiLen)
    {
        uiWrote = kStream.Write(pszString, uiLen);
        if (uiWrote != uiLen)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::WriteUInt(NiBinaryStream& kStream, 
    unsigned int uiValue)
{
    unsigned int uiSize = sizeof(unsigned int);
    unsigned int uiWrote = kStream.Write(&uiValue, uiSize);
    if (uiWrote != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::WriteUInts(NiBinaryStream& kStream, 
    unsigned int* puiValue, unsigned int uiCount)
{
    unsigned int uiSize = sizeof(unsigned int) * uiCount;

    unsigned int uiWrote = kStream.Write(puiValue, uiSize);
    if (uiWrote != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::WriteFloat(NiBinaryStream& kStream, float fValue)
{
    unsigned int uiSize = sizeof(float);
    unsigned int uiWrote = kStream.Write(&fValue, uiSize);
    if (uiWrote != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::WriteFloats(NiBinaryStream& kStream, float* pfValue, 
    unsigned int uiCount)
{
    unsigned int uiSize = sizeof(float) * uiCount;

    unsigned int uiWrote = kStream.Write(pfValue, uiSize);
    if (uiWrote != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::WriteData(NiBinaryStream& kStream, void* pvData, 
    unsigned int uiSize)
{
    if (!NiShaderDescBase::WriteUInt(kStream, uiSize))
        return false;

    if (uiSize)
    {
        unsigned int uiWrote = kStream.Write(pvData, uiSize);
        if (uiWrote != uiSize)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::ReadString(NiBinaryStream& kStream, char* pszString,
    unsigned int& uiMaxLen)
{
    unsigned int uiLen;
    
    unsigned int uiSize = sizeof(unsigned int);
    unsigned int uiRead = kStream.Read(&uiLen, uiSize);
    if (uiRead != uiSize)
        return false;

    if (uiLen >= (uiMaxLen + 1))
    {
        uiMaxLen = uiLen + 1;
        return false;
    }

    uiRead = kStream.Read(pszString, uiLen);
    pszString[uiLen] = 0;
    if (uiRead != uiLen)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::AllocateAndReadString(NiBinaryStream& kStream, 
    char*& pszString)
{
    unsigned int uiLen;
    
    unsigned int uiSize = sizeof(unsigned int);
    unsigned int uiRead = kStream.Read(&uiLen, uiSize);
    if (uiRead != uiSize)
        return false;

    if (uiLen)
    {
        delete [] pszString;
        pszString = new char[uiLen + 1];
        assert(pszString);

        uiRead = kStream.Read(pszString, uiLen);
        pszString[uiLen] = 0;
        if (uiRead != uiLen)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::ReadUInt(NiBinaryStream& kStream, 
    unsigned int& uiValue)
{
    unsigned int uiSize = sizeof(unsigned int);
    unsigned int uiRead = kStream.Read(&uiValue, uiSize);
    if (uiRead != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::ReadUInts(NiBinaryStream& kStream, 
    unsigned int* puiValue, unsigned int uiCount)
{
    unsigned int uiSize = sizeof(unsigned int) * uiCount;
    unsigned int uiRead = kStream.Read(puiValue, uiSize);
    if (uiRead != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::ReadFloat(NiBinaryStream& kStream, float& fValue)
{
    unsigned int uiSize = sizeof(float);
    unsigned int uiRead = kStream.Read(&fValue, uiSize);
    if (uiRead != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::ReadFloats(NiBinaryStream& kStream, float* pfValue, 
    unsigned int uiCount)
{
    unsigned int uiSize = sizeof(float) * uiCount;
    unsigned int uiRead = kStream.Read(pfValue, uiSize);
    if (uiRead != uiSize)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::ReadData(NiBinaryStream& kStream, void*& pvData,
    unsigned int& uiSize)
{
    unsigned int uiReadSize;
    if (!NiShaderDescBase::ReadUInt(kStream, uiReadSize))
        return false;

    if (uiReadSize > uiSize)
    {
        uiSize = uiReadSize;
        return false;
    }

    if (uiSize)
    {
        unsigned int uiRead = kStream.Read(pvData, uiSize);
        if (uiRead != uiSize)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderDescBase::AllocateAndReadData(NiBinaryStream& kStream, 
    void*& pvData)
{
    unsigned int uiSize;
    if (!NiShaderDescBase::ReadUInt(kStream, uiSize))
        return false;

    if (uiSize == 0)
    {
        pvData = 0;
    }
    else
    {
        pvData = new unsigned char[uiSize];
        assert(pvData);

        unsigned int uiRead = kStream.Read(pvData, uiSize);
        if (uiRead != uiSize)
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
