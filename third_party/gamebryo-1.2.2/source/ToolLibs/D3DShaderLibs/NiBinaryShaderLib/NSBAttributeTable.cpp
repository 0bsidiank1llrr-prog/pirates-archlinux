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
#include "NiBinaryShaderLibPCH.h"

#include "NSBAttributeTable.h"
#include "NSBUtility.h"

#include <NiD3DUtility.h>

//---------------------------------------------------------------------------
NSBAttributeTable::NSBAttributeTable()
{
    m_kAttribList.RemoveAll();
}
//---------------------------------------------------------------------------
NSBAttributeTable::~NSBAttributeTable()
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
bool NSBAttributeTable::AddAttribDesc(NiShaderAttributeDesc* pkDesc)
{
    if (!pkDesc)
        return false;

    m_kAttribList.AddTail(pkDesc);

    return true;
}
//---------------------------------------------------------------------------
bool NSBAttributeTable::AddAttribDesc_Bool(char* pszName, char* pszDesc, 
    bool bHidden, bool bInitValue)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pszName);
    if (pkDesc)
        return false;

    pkDesc = NSBAttributeTable::CreateAttributeDesc(pszName, 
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
bool NSBAttributeTable::AddAttribDesc_String(char* pszName, char* pszDesc, 
    bool bHidden, char* pszInitValue, unsigned int uiMaxLen)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pszName);
    if (pkDesc)
        return false;

    pkDesc = NSBAttributeTable::CreateAttributeDesc(pszName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_STRING, bHidden);
    assert(pkDesc);

    pkDesc->SetValue_String(pszInitValue);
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
bool NSBAttributeTable::AddAttribDesc_UnsignedInt(char* pszName, 
    char* pszDesc, bool bHidden, unsigned int uiInitValue, 
    unsigned int uiLow, unsigned int uiHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pszName);
    if (pkDesc)
        return false;

    pkDesc = NSBAttributeTable::CreateAttributeDesc(pszName, 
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
bool NSBAttributeTable::AddAttribDesc_Float(char* pszName, char* pszDesc, 
    bool bHidden, float fInitValue, float fLow, float fHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pszName);
    if (pkDesc)
        return false;

    pkDesc = NSBAttributeTable::CreateAttributeDesc(pszName, 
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
bool NSBAttributeTable::AddAttribDesc_Point2(char* pszName, char* pszDesc, 
    bool bHidden, float* pfInitValue, float* pfLow, float* pfHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pszName);
    if (pkDesc)
        return false;

    pkDesc = NSBAttributeTable::CreateAttributeDesc(pszName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_POINT2, bHidden);
    assert(pkDesc);

    NiPoint2 kPtValue(pfInitValue[0], pfInitValue[1]);
    pkDesc->SetValue_Point2(kPtValue);
    if (pfHigh[0] == 0.0f && pfHigh[1] == 0.0f)
    {
        pkDesc->SetRanged(false);
    }
    else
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
bool NSBAttributeTable::AddAttribDesc_Point3(char* pszName, char* pszDesc, 
    bool bHidden, float* pfInitValue, float* pfLow, float* pfHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pszName);
    if (pkDesc)
        return false;

    pkDesc = NSBAttributeTable::CreateAttributeDesc(pszName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_POINT3, bHidden);
    assert(pkDesc);

    NiPoint3 kPtValue(pfInitValue[0], pfInitValue[1], pfInitValue[2]);
    pkDesc->SetValue_Point3(kPtValue);
    if (pfHigh[0] == 0.0f && pfHigh[1] == 0.0f && pfHigh[2] == 0.0f)
    {
        pkDesc->SetRanged(false);
    }
    else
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
bool NSBAttributeTable::AddAttribDesc_Point4(char* pszName, char* pszDesc, 
    bool bHidden, float* pfInitValue, float* pfLow, float* pfHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pszName);
    if (pkDesc)
        return false;

    pkDesc = NSBAttributeTable::CreateAttributeDesc(pszName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_POINT4, bHidden);
    assert(pkDesc);

    pkDesc->SetValue_Point4(pfInitValue);
    if (pfHigh[0] == 0.0f && pfHigh[1] == 0.0f && 
        pfHigh[2] == 0.0f && pfHigh[3] == 0.0f)
    {
        pkDesc->SetRanged(false);
    }
    else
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
bool NSBAttributeTable::AddAttribDesc_Matrix3(char* pszName, char* pszDesc, 
    bool bHidden, float* pfInitValue)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pszName);
    if (pkDesc)
        return false;

    pkDesc = NSBAttributeTable::CreateAttributeDesc(pszName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3, bHidden);
    assert(pkDesc);

    NiMatrix3 kMatValue;

    kMatValue.SetRow(0, &pfInitValue[0]);
    kMatValue.SetRow(1, &pfInitValue[3]);
    kMatValue.SetRow(2, &pfInitValue[6]);
    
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
bool NSBAttributeTable::AddAttribDesc_Matrix4(char* pszName, char* pszDesc,
    bool bHidden, float* pfInitValue)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pszName);
    if (pkDesc)
        return false;

    pkDesc = NSBAttributeTable::CreateAttributeDesc(pszName, 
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
bool NSBAttributeTable::AddAttribDesc_Color(char* pszName, char* pszDesc, 
    bool bHidden, float* pfInitValue, float* pfLow, float* pfHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pszName);
    if (pkDesc)
        return false;

    pkDesc = NSBAttributeTable::CreateAttributeDesc(pszName, 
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
bool NSBAttributeTable::AddAttribDesc_ColorA(char* pszName, char* pszDesc, 
    bool bHidden, float* pfInitValue, float* pfLow, float* pfHigh)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pszName);
    if (pkDesc)
        return false;

    pkDesc = NSBAttributeTable::CreateAttributeDesc(pszName, 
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
bool NSBAttributeTable::AddAttribDesc_Texture(char* pszName, char* pszDesc, 
    bool bHidden, unsigned int uiSlot, const char* pszDefault)
{
    NiShaderAttributeDesc* pkDesc;

    // See if it's in the table first...
    pkDesc = GetAttributeByName(pszName);
    if (pkDesc)
        return false;

    pkDesc = NSBAttributeTable::CreateAttributeDesc(pszName, 
        NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE, bHidden);
    assert(pkDesc);

    pkDesc->SetValue_Texture(uiSlot, pszDefault);
    if (!AddAttribDesc(pkDesc))
    {
        delete pkDesc;
        return false;
    }

    return true;
}
//---------------------------------------------------------------------------
unsigned int NSBAttributeTable::GetAttributeCount()
{
    return m_kAttribList.GetSize();
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc* NSBAttributeTable::GetFirstAttribute()
{
    m_kAttribListIter = m_kAttribList.GetHeadPos();
    if (m_kAttribListIter)
        return m_kAttribList.GetNext(m_kAttribListIter);
    return 0;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc* NSBAttributeTable::GetNextAttribute()
{
    if (m_kAttribListIter)
        return m_kAttribList.GetNext(m_kAttribListIter);
    return 0;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc* NSBAttributeTable::GetAttributeByName(char* pszName)
{
    NiShaderAttributeDesc* pkDesc = GetFirstAttribute();
    while (pkDesc)
    {
        if (stricmp(pkDesc->GetName(), pszName) == 0)
            return pkDesc;
        pkDesc = GetNextAttribute();
    }

    return 0;
}
//---------------------------------------------------------------------------
bool NSBAttributeTable::SaveBinary(NiBinaryStream& kStream)
{
    NiShaderAttributeDesc* pkAttribDesc;

    unsigned int uiCount = m_kAttribList.GetSize();

    if (!NiD3DUtility::WriteUInt(kStream, uiCount))
        return false;

    unsigned int uiTestCount = 0;

    m_kAttribListIter = m_kAttribList.GetHeadPos();
    while (m_kAttribListIter)
    {
        pkAttribDesc = m_kAttribList.GetNext(m_kAttribListIter);
        if (pkAttribDesc)
        {
            if (pkAttribDesc->SaveBinary(kStream))
                uiTestCount++;
        }
    }

    if (uiTestCount != uiCount)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NSBAttributeTable::LoadBinary(NiBinaryStream& kStream)
{
    NiShaderAttributeDesc* pkAttribDesc;

    unsigned int uiCount;

    if (!NiD3DUtility::ReadUInt(kStream, uiCount))
        return false;

    unsigned int uiTestCount = 0;

    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        pkAttribDesc = new NiShaderAttributeDesc();
        assert(pkAttribDesc);

        if (pkAttribDesc->LoadBinary(kStream))
            uiTestCount++;

        m_kAttribList.AddTail(pkAttribDesc);
    }

    if (uiTestCount != uiCount)
        return false;

    return true;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc* NSBAttributeTable::CreateAttributeDesc(char* pszName, 
    NiShaderAttributeDesc::AttributeType eType, bool bHidden)
{
    NiShaderAttributeDesc* pkDesc = new NiShaderAttributeDesc();
    if (!pkDesc)
        return 0;

    pkDesc->SetName(pszName);
    pkDesc->SetType(eType);
    pkDesc->SetHidden(bHidden);

    return pkDesc;
}
//---------------------------------------------------------------------------
#if defined(_DEBUG)
//---------------------------------------------------------------------------
void NSBAttributeTable::Dump(FILE* pf)
{
    NSBUtility::Dump(pf, true, "Attribute Table\n");
    NSBUtility::IndentInsert();
    NSBUtility::Dump(pf, true, "Count = %d\n", GetAttributeCount());
    NSBUtility::IndentInsert();

    NiShaderAttributeDesc* pkDesc = GetFirstAttribute();
    while (pkDesc)
    {
        DumpAttribDesc(pf, pkDesc);
        pkDesc = GetNextAttribute();
    }

    NSBUtility::IndentRemove();
    NSBUtility::IndentRemove();
}
//---------------------------------------------------------------------------
void NSBAttributeTable::DumpAttribDesc(FILE* pf, 
    NiShaderAttributeDesc* pkDesc)
{
    if (!pkDesc)
        return;

    NSBUtility::Dump(pf, true, "%32s - ", pkDesc->GetName());
    NiShaderAttributeDesc::AttributeType eType = pkDesc->GetType();
    switch (eType)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
        NSBUtility::Dump(pf, false, "BOOL     ");
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
        NSBUtility::Dump(pf, false, "STRING   ");
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        NSBUtility::Dump(pf, false, "UINT     ");
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        NSBUtility::Dump(pf, false, "FLOAT    ");
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
        NSBUtility::Dump(pf, false, "POINT2   ");
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
        NSBUtility::Dump(pf, false, "POINT3   ");
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        NSBUtility::Dump(pf, false, "POINT4   ");
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
        NSBUtility::Dump(pf, false, "MATRIX3  ");
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        NSBUtility::Dump(pf, false, "MATRIX4  ");
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        NSBUtility::Dump(pf, false, "COLOR    ");
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
        NSBUtility::Dump(pf, false, "TEXTURE  ");
        break;
    }

    if (pkDesc->IsHidden())
        NSBUtility::Dump(pf, false, "Hidden");
    else
        NSBUtility::Dump(pf, false, "Artist");

    if (pkDesc->IsRanged())
        NSBUtility::Dump(pf, false, "Ranged");
    NSBUtility::Dump(pf, false, "\n");
}
//---------------------------------------------------------------------------
#endif  //#if defined(_DEBUG)
//---------------------------------------------------------------------------
