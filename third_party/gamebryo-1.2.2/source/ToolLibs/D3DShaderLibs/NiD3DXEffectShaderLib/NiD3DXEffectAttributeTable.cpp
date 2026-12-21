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
//---------------------------------------------------------------------------
// Precompiled Header
#include "NiD3DXEffectShaderLibPCH.h"

#include "NiD3DXEffectAttributeTable.h"

#include <NiD3DUtility.h>

//---------------------------------------------------------------------------
NiD3DXEffectAttributeTable::NiD3DXEffectAttributeTable()
{
    m_kAttribList.RemoveAll();
}
//---------------------------------------------------------------------------
NiD3DXEffectAttributeTable::~NiD3DXEffectAttributeTable()
{
    // Need to walk the list and delete all refs in it.
    NiShaderAttributeDesc* pkDesc;

    m_kAttribListIter = m_kAttribList.GetHeadPos();
    while (m_kAttribListIter)
    {
        pkDesc = m_kAttribList.GetNext(m_kAttribListIter);
        if (pkDesc)
            delete pkDesc;
    }
    m_kAttribList.RemoveAll();
}
//---------------------------------------------------------------------------
bool NiD3DXEffectAttributeTable::AddAttribDesc(
    NiShaderAttributeDesc* pkDesc)
{
    if (!pkDesc)
        return false;

    m_kAttribList.AddTail(pkDesc);

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectAttributeTable::AddAttribDesc_Bool(const char* pcName, 
    bool bHidden, bool bInitValue)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pcName);
    if (pkDesc)
        return false;

    pkDesc = NiD3DXEffectAttributeTable::CreateAttributeDesc(pcName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_BOOL, bHidden);
    assert(pkDesc);

    pkDesc->SetValue_Bool(bInitValue);

    if (!AddAttribDesc(pkDesc))
    {
        delete pkDesc;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectAttributeTable::AddAttribDesc_String(const char* pcName, 
    bool bHidden, char* pcInitValue, unsigned int uiMaxLen)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pcName);
    if (pkDesc)
        return false;

    pkDesc = NiD3DXEffectAttributeTable::CreateAttributeDesc(pcName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_STRING, bHidden);
    assert(pkDesc);

    pkDesc->SetValue_String(pcInitValue);
    if (uiMaxLen != 0)
    {
        pkDesc->SetRange_UnsignedInt(0, uiMaxLen);
        pkDesc->SetRanged(true);
    }

    if (!AddAttribDesc(pkDesc))
    {
        delete pkDesc;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectAttributeTable::AddAttribDesc_UnsignedInt(const char* pcName, 
    bool bHidden, unsigned int uiInitValue, unsigned int uiLow, 
    unsigned int uiHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pcName);
    if (pkDesc)
        return false;

    pkDesc = NiD3DXEffectAttributeTable::CreateAttributeDesc(pcName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT, bHidden);
    assert(pkDesc);

    pkDesc->SetValue_UnsignedInt(uiInitValue);
    if (uiHigh != 0)
    {
        pkDesc->SetRange_UnsignedInt(uiLow, uiHigh);
        pkDesc->SetRanged(true);
    }

    if (!AddAttribDesc(pkDesc))
    {
        delete pkDesc;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectAttributeTable::AddAttribDesc_Float(const char* pcName, 
    bool bHidden, float fInitValue, float fLow, float fHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pcName);
    if (pkDesc)
        return false;

    pkDesc = NiD3DXEffectAttributeTable::CreateAttributeDesc(pcName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT, bHidden);
    assert(pkDesc);

    pkDesc->SetValue_Float(fInitValue);
    if (fHigh != 0.0f)
    {
        pkDesc->SetRange_Float(fLow, fHigh);
        pkDesc->SetRanged(true);
    }

    if (!AddAttribDesc(pkDesc))
    {
        delete pkDesc;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectAttributeTable::AddAttribDesc_Point2(const char* pcName, 
    bool bHidden, float* pfInitValue, float* pfLow, float* pfHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pcName);
    if (pkDesc)
        return false;

    pkDesc = NiD3DXEffectAttributeTable::CreateAttributeDesc(pcName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_POINT2, bHidden);
    assert(pkDesc);

    NiPoint2 kPtValue(pfInitValue[0], pfInitValue[1]);
    pkDesc->SetValue_Point2(kPtValue);
    if (pfHigh != 0)
    {
        NiPoint2 kPtLow(pfLow[0], pfLow[1]);
        NiPoint2 kPtHigh(pfHigh[0], pfHigh[1]);
        pkDesc->SetRange_Point2(kPtLow, kPtHigh);
        pkDesc->SetRanged(true);
    }

    if (!AddAttribDesc(pkDesc))
    {
        delete pkDesc;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectAttributeTable::AddAttribDesc_Point3(const char* pcName, 
    bool bHidden, float* pfInitValue, float* pfLow, float* pfHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pcName);
    if (pkDesc)
        return false;

    pkDesc = NiD3DXEffectAttributeTable::CreateAttributeDesc(pcName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_POINT3, bHidden);
    assert(pkDesc);

    NiPoint3 kPtValue(pfInitValue[0], pfInitValue[1], pfInitValue[2]);
    pkDesc->SetValue_Point3(kPtValue);
    if (pfHigh != 0)
    {
        NiPoint3 kPtLow(pfLow[0], pfLow[1], pfLow[2]);
        NiPoint3 kPtHigh(pfHigh[0], pfHigh[1], pfHigh[2]);
        pkDesc->SetRange_Point3(kPtLow, kPtHigh);
        pkDesc->SetRanged(true);
    }

    if (!AddAttribDesc(pkDesc))
    {
        delete pkDesc;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectAttributeTable::AddAttribDesc_Point4(const char* pcName, 
    bool bHidden, float* pfInitValue, float* pfLow, float* pfHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pcName);
    if (pkDesc)
        return false;

    pkDesc = NiD3DXEffectAttributeTable::CreateAttributeDesc(pcName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_POINT4, bHidden);
    assert(pkDesc);

    pkDesc->SetValue_Point4(pfInitValue);
    if (pfHigh != 0)
    {
        pkDesc->SetRange_Point4(pfLow, pfHigh);
        pkDesc->SetRanged(true);
    }

    if (!AddAttribDesc(pkDesc))
    {
        delete pkDesc;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectAttributeTable::AddAttribDesc_Matrix3(const char* pcName, 
    bool bHidden, float* pfInitValue)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pcName);
    if (pkDesc)
        return false;

    pkDesc = NiD3DXEffectAttributeTable::CreateAttributeDesc(pcName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3, bHidden);
    assert(pkDesc);

    NiMatrix3 kMatValue;

    kMatValue.SetRow(0, &pfInitValue[0]);
    kMatValue.SetRow(1, &pfInitValue[4]);
    kMatValue.SetRow(2, &pfInitValue[8]);
    
    pkDesc->SetValue_Matrix3(kMatValue);
    pkDesc->SetRanged(false);

    if (!AddAttribDesc(pkDesc))
    {
        delete pkDesc;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectAttributeTable::AddAttribDesc_Matrix4(const char* pcName, 
    bool bHidden, float* pfInitValue)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pcName);
    if (pkDesc)
        return false;

    pkDesc = NiD3DXEffectAttributeTable::CreateAttributeDesc(pcName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4, bHidden);
    assert(pkDesc);

    pkDesc->SetValue_Matrix4(pfInitValue);
    pkDesc->SetRanged(false);

    if (!AddAttribDesc(pkDesc))
    {
        delete pkDesc;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectAttributeTable::AddAttribDesc_Color(const char* pcName, 
    bool bHidden, float* pfInitValue, float* pfLow, float* pfHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pcName);
    if (pkDesc)
        return false;

    pkDesc = NiD3DXEffectAttributeTable::CreateAttributeDesc(pcName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_COLOR, bHidden);
    assert(pkDesc);

    NiColor kClrValue;

    kClrValue.r = pfInitValue[0];
    kClrValue.g = pfInitValue[1];
    kClrValue.b = pfInitValue[2];
    
    pkDesc->SetValue_Color(kClrValue);
    if (pfHigh != 0)
    {
        NiColor kClrLow;
        NiColor kClrHigh;

        kClrLow.r = pfLow[0];
        kClrLow.g = pfLow[1];
        kClrLow.b = pfLow[2];

        kClrHigh.r = pfHigh[0];
        kClrHigh.g = pfHigh[1];
        kClrHigh.b = pfHigh[2];

        pkDesc->SetRange_Color(kClrLow, kClrHigh);
        pkDesc->SetRanged(true);
    }

    if (!AddAttribDesc(pkDesc))
    {
        delete pkDesc;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectAttributeTable::AddAttribDesc_ColorA(const char* pcName, 
    bool bHidden, float* pfInitValue, float* pfLow, float* pfHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pcName);
    if (pkDesc)
        return false;

    pkDesc = NiD3DXEffectAttributeTable::CreateAttributeDesc(pcName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_COLOR, bHidden);
    assert(pkDesc);

    NiColorA kClrValue;

    kClrValue.r = pfInitValue[0];
    kClrValue.g = pfInitValue[1];
    kClrValue.b = pfInitValue[2];
    kClrValue.a = pfInitValue[3];
    
    pkDesc->SetValue_ColorA(kClrValue);
    if (pfHigh != 0)
    {
        NiColorA kClrLow;
        NiColorA kClrHigh;

        kClrLow.r = pfLow[0];
        kClrLow.g = pfLow[1];
        kClrLow.b = pfLow[2];
        kClrLow.a = pfLow[3];

        kClrHigh.r = pfHigh[0];
        kClrHigh.g = pfHigh[1];
        kClrHigh.b = pfHigh[2];
        kClrHigh.a = pfHigh[3];

        pkDesc->SetRange_ColorA(kClrLow, kClrHigh);
        pkDesc->SetRanged(true);
    }

    if (!AddAttribDesc(pkDesc))
    {
        delete pkDesc;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiD3DXEffectAttributeTable::AddAttribDesc_Texture(const char* pcName, 
    bool bHidden, unsigned int uiSlot, const char* pcDefault)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pcName);
    if (pkDesc)
        return false;

    pkDesc = NiD3DXEffectAttributeTable::CreateAttributeDesc(pcName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE, bHidden);
    assert(pkDesc);

    pkDesc->SetValue_Texture(uiSlot, pcDefault);
    if (!AddAttribDesc(pkDesc))
    {
        delete pkDesc;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
unsigned int NiD3DXEffectAttributeTable::GetAttributeCount()
{
    return m_kAttribList.GetSize();
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc* NiD3DXEffectAttributeTable::GetFirstAttribute()
{
    m_kAttribListIter = m_kAttribList.GetHeadPos();
    if (m_kAttribListIter)
        return m_kAttribList.GetNext(m_kAttribListIter);
    return 0;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc* NiD3DXEffectAttributeTable::GetNextAttribute()
{
    if (m_kAttribListIter)
        return m_kAttribList.GetNext(m_kAttribListIter);
    return 0;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc* NiD3DXEffectAttributeTable::GetAttributeByName(
    const char* pcName)
{
    NiShaderAttributeDesc* pkDesc = GetFirstAttribute();
    while (pkDesc)
    {
        if (stricmp(pkDesc->GetName(), pcName) == 0)
            return pkDesc;
        pkDesc = GetNextAttribute();
    }

    return 0;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc* NiD3DXEffectAttributeTable::CreateAttributeDesc(
    const char* pcName, NiShaderAttributeDesc::AttributeType eType, 
    bool bHidden)
{
    NiShaderAttributeDesc* pkDesc = new NiShaderAttributeDesc();
    if (!pkDesc)
        return 0;

    pkDesc->SetName(pcName);
    pkDesc->SetType(eType);
    pkDesc->SetHidden(bHidden);

    return pkDesc;
}
//---------------------------------------------------------------------------
