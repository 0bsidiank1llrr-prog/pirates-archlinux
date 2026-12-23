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

#include "NiShaderAttributeDesc.h"

//---------------------------------------------------------------------------
// Description of an 'attribute' a shader exposes
//---------------------------------------------------------------------------
NiShaderAttributeDesc::NiShaderAttributeDesc() :
    NiShaderDescBase(),
    m_eType(ATTRIB_TYPE_UNDEFINED),  
    m_uiFlags(0), 
    m_uiValue(false), 
    m_uiLow(0), 
    m_uiHigh(0), 
    m_pszDefault(0)
{                                                                    
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::~NiShaderAttributeDesc()
{
    if (m_eType == ATTRIB_TYPE_STRING)
        delete [] m_pszValue;
    delete [] m_pszDefault;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType NiShaderAttributeDesc::GetType() const
{
    return m_eType;
}
//---------------------------------------------------------------------------
unsigned int NiShaderAttributeDesc::GetFlags() const
{
    return m_uiFlags;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetValue_Bool(bool& bValue) const
{
    if (m_eType != ATTRIB_TYPE_BOOL)
        return false;

    bValue = m_bValue;
    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetValue_String(const char*& pszValue) const
{
    if (m_eType != ATTRIB_TYPE_STRING)
        return false;

    pszValue = m_pszValue;
    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetValue_Texture(unsigned int& uiValue, 
    const char*& pszValue) const
{
    if (m_eType != ATTRIB_TYPE_TEXTURE)
        return false;

    pszValue = m_pszDefault;
    uiValue = m_uiValue;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetValue_UnsignedInt(unsigned int& uiValue) const
{
    if (m_eType != ATTRIB_TYPE_UNSIGNEDINT)
        return false;

    uiValue = m_uiValue;
    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetValue_Float(float& fValue) const
{
    if (m_eType != ATTRIB_TYPE_FLOAT)
        return false;

    fValue = m_aafValue[0][0];
    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetValue_Point2(NiPoint2& kPt2Value) const
{
    if (m_eType != ATTRIB_TYPE_POINT2)
        return false;

    kPt2Value.x = m_aafValue[0][0];
    kPt2Value.y = m_aafValue[0][1];
    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetValue_Point3(NiPoint3& kPtValue) const
{
    if (m_eType != ATTRIB_TYPE_POINT3)
        return false;

    kPtValue.x = m_aafValue[0][0];
    kPtValue.y = m_aafValue[0][1];
    kPtValue.z = m_aafValue[0][2];
    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetValue_Point4(float*& pafValue) const
{
    if (m_eType != ATTRIB_TYPE_POINT4)
        return false;

    pafValue[0] = m_aafValue[0][0];
    pafValue[1] = m_aafValue[0][1];
    pafValue[2] = m_aafValue[0][2];
    pafValue[3] = m_aafValue[0][3];
    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetValue_Matrix3(NiMatrix3& kMatValue) const
{
    if (m_eType != ATTRIB_TYPE_MATRIX3)
        return false;

    kMatValue.SetRow(0, m_aafValue[0]);
    kMatValue.SetRow(1, m_aafValue[1]);
    kMatValue.SetRow(2, m_aafValue[2]);
    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetValue_Matrix4(float*& pafValue) 
    const
{
    if (m_eType != ATTRIB_TYPE_MATRIX4)
        return false;

    memcpy((void*)pafValue, (const void*)m_aafValue, sizeof(float) * 16);

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetValue_Color(NiColor& kClrValue) const
{
    if (m_eType != ATTRIB_TYPE_COLOR)
        return false;

    kClrValue.r = m_aafValue[0][0];
    kClrValue.g = m_aafValue[0][1];
    kClrValue.b = m_aafValue[0][2];

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetValue_ColorA(NiColorA& kClrValue) const
{
    if (m_eType != ATTRIB_TYPE_COLOR)
        return false;

    kClrValue.r = m_aafValue[0][0];
    kClrValue.g = m_aafValue[0][1];
    kClrValue.b = m_aafValue[0][2];
    kClrValue.a = m_aafValue[0][3];

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::IsRanged() const
{
    if (m_uiFlags & ATTRIB_FLAGS_RANGED)
        return true;

    return false;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::IsHidden() const
{
    if ((m_uiFlags & ATTRIB_FLAGS_HIDDEN) == 0)
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetRange_UnsignedInt(unsigned int& uiLow, 
    unsigned int& uiHigh) const
{
    if (!IsRanged() ||
        ((m_eType != ATTRIB_TYPE_UNSIGNEDINT) && 
        (m_eType != ATTRIB_TYPE_STRING)))
    {
        return false;
    }

    uiLow = m_uiLow;
    uiHigh = m_uiHigh;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetRange_Float(float& fLow, float& fHigh) const
{
    if (m_eType != ATTRIB_TYPE_FLOAT)
        return false;

    fLow = m_aafLow[0][0];
    fHigh = m_aafHigh[0][0];

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetRange_Point2(NiPoint2& kPt2Low,
    NiPoint2& kPt2High) const
{
    if (m_eType != ATTRIB_TYPE_POINT2)
        return false;

    kPt2Low.x = m_aafLow[0][0];
    kPt2Low.y = m_aafLow[0][1];
    kPt2High.x = m_aafHigh[0][0];
    kPt2High.y = m_aafHigh[0][1];

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetRange_Point3(NiPoint3& kPtLow, 
    NiPoint3& kPtHigh) const
{
    if (m_eType != ATTRIB_TYPE_POINT3)
        return false;

    kPtLow.x = m_aafLow[0][0];
    kPtLow.y = m_aafLow[0][1];
    kPtLow.z = m_aafLow[0][2];
    kPtHigh.x = m_aafHigh[0][0];
    kPtHigh.y = m_aafHigh[0][1];
    kPtHigh.z = m_aafHigh[0][2];

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetRange_Floats(unsigned int uiCount, 
    float* pafLow, float* pafHigh) const
{
    if (m_eType != ATTRIB_TYPE_POINT4)
        return false;

    if (uiCount != 4)
        return false;

    pafLow[0] = m_aafLow[0][0];
    pafLow[1] = m_aafLow[0][1];
    pafLow[2] = m_aafLow[0][2];
    pafLow[3] = m_aafLow[0][3];
    pafHigh[0] = m_aafHigh[0][0];
    pafHigh[1] = m_aafHigh[0][1];
    pafHigh[2] = m_aafHigh[0][2];
    pafHigh[3] = m_aafHigh[0][3];

    return true;
}

//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetRange_Color(NiColor& kClrLow, 
    NiColor& kClrHigh)  const
{
    if (m_eType != ATTRIB_TYPE_COLOR)
        return false;

    kClrLow.r = m_aafLow[0][0];
    kClrLow.g = m_aafLow[0][1];
    kClrLow.b = m_aafLow[0][2];

    kClrHigh.r = m_aafHigh[0][0];
    kClrHigh.g = m_aafHigh[0][1];
    kClrHigh.b = m_aafHigh[0][2];

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::GetRange_ColorA(NiColorA& kClrLow, 
    NiColorA& kClrHigh) const
{
    if (m_eType != ATTRIB_TYPE_COLOR)
        return false;

    kClrLow.r = m_aafLow[0][0];
    kClrLow.g = m_aafLow[0][1];
    kClrLow.b = m_aafLow[0][2];
    kClrLow.a = m_aafLow[0][3];

    kClrHigh.r = m_aafHigh[0][0];
    kClrHigh.g = m_aafHigh[0][1];
    kClrHigh.b = m_aafHigh[0][2];
    kClrHigh.a = m_aafHigh[0][3];

    return true;
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetType(
    NiShaderAttributeDesc::AttributeType eType)
{
    m_eType = eType;
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetFlags(unsigned int uiFlags)
{
    m_uiFlags = uiFlags;
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetValue_Bool(bool bValue)
{
    SetType(ATTRIB_TYPE_BOOL);
    m_bValue = bValue;
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetValue_String(const char* pszValue)
{
    SetType(ATTRIB_TYPE_STRING);

    if (pszValue && strcmp(pszValue, ""))
    {
        // See if the length is OK
        if (m_pszValue && 
            (strlen(m_pszValue) <= strlen(pszValue)))
        {
            delete[] m_pszValue;
            m_pszValue = 0;
        }

        if (!m_pszValue)
            m_pszValue = new char[strlen(pszValue) + 1];

        strcpy(m_pszValue, pszValue);
    }
    else
    {
        delete [] m_pszValue;
        m_pszValue = 0;
    }
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetValue_UnsignedInt(unsigned int uiValue)
{
    SetType(ATTRIB_TYPE_UNSIGNEDINT);
    m_uiValue = uiValue;
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetValue_Float(float fValue)
{
    SetType(ATTRIB_TYPE_FLOAT);
    m_aafValue[0][0] = fValue;
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetValue_Point2(NiPoint2& kPt2Value)
{
    SetType(ATTRIB_TYPE_POINT2);
    m_aafValue[0][0] = kPt2Value.x;
    m_aafValue[0][1] = kPt2Value.y;
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetValue_Point3(NiPoint3& kPtValue)
{
    SetType(ATTRIB_TYPE_POINT3);
    m_aafValue[0][0] = kPtValue.x;
    m_aafValue[0][1] = kPtValue.y;
    m_aafValue[0][2] = kPtValue.z;
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetValue_Point4(float* pafValue)
{
    assert(pafValue);

    // Assumes that there are 4 floats!!!
    SetType(ATTRIB_TYPE_POINT4);
    memcpy((void*)m_aafValue, (const void*)pafValue, sizeof(float) * 4);
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetValue_Matrix3(NiMatrix3& kMatValue)
{
    SetType(ATTRIB_TYPE_MATRIX3);
    m_aafValue[0][0] = kMatValue.GetEntry(0,0);
    m_aafValue[0][1] = kMatValue.GetEntry(0,1);
    m_aafValue[0][2] = kMatValue.GetEntry(0,2);
    m_aafValue[1][0] = kMatValue.GetEntry(1,0);
    m_aafValue[1][1] = kMatValue.GetEntry(1,1);
    m_aafValue[1][2] = kMatValue.GetEntry(1,2);
    m_aafValue[2][0] = kMatValue.GetEntry(2,0);
    m_aafValue[2][1] = kMatValue.GetEntry(2,1);
    m_aafValue[2][2] = kMatValue.GetEntry(2,2);
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetValue_Matrix4(float* pafValue)
{
    assert(pafValue);

    // Assumes that there are 16 floats!!!
    SetType(ATTRIB_TYPE_MATRIX4);
    memcpy((void*)m_aafValue, (const void*)pafValue, sizeof(float) * 16);
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetValue_Color(NiColor& kClrValue)
{
    SetType(ATTRIB_TYPE_COLOR);
    m_aafValue[0][0] = kClrValue.r;
    m_aafValue[0][1] = kClrValue.g;
    m_aafValue[0][2] = kClrValue.b;
    m_aafValue[0][3] = 1.0f;
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetValue_ColorA(NiColorA& kClrValue)
{
    SetType(ATTRIB_TYPE_COLOR);
    m_aafValue[0][0] = kClrValue.r;
    m_aafValue[0][1] = kClrValue.g;
    m_aafValue[0][2] = kClrValue.b;
    m_aafValue[0][3] = kClrValue.a;
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetValue_Texture(unsigned int uiValue, 
    const char* pszValue)
{
    SetType(ATTRIB_TYPE_TEXTURE);

    if (pszValue && strcmp(pszValue, ""))
    {
        // See if the length is OK
        if (m_pszDefault && 
            (strlen(m_pszDefault) <= strlen(pszValue)))
        {
            delete[] m_pszDefault;
            m_pszDefault = 0;
        }

        if (!m_pszDefault)
            m_pszDefault = new char[strlen(pszValue) + 1];

        strcpy(m_pszDefault, pszValue);
    }
    else
    {
        delete [] m_pszDefault;
        m_pszDefault = 0;
    }

    m_uiValue = uiValue;
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetHidden(bool bHide)
{
    if (bHide)
        m_uiFlags |= ATTRIB_FLAGS_HIDDEN;
    else
        m_uiFlags &= ~ATTRIB_FLAGS_HIDDEN;
}
//---------------------------------------------------------------------------
void NiShaderAttributeDesc::SetRanged(bool bRanged)
{
    if (bRanged)
        m_uiFlags |= ATTRIB_FLAGS_RANGED;
    else
        m_uiFlags &= ~ATTRIB_FLAGS_RANGED;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SetRange_UnsignedInt(unsigned int uiLow, 
    unsigned int uiHigh)
{
    if ((m_eType != ATTRIB_TYPE_UNSIGNEDINT) &&
        (m_eType != ATTRIB_TYPE_STRING))
    {
        return false;
    }

    m_uiLow = uiLow;
    m_uiHigh = uiHigh;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SetRange_Float(float fLow, float fHigh)
{
    if (m_eType != ATTRIB_TYPE_FLOAT)
        return false;

    m_aafLow[0][0] = fLow;
    m_aafHigh[0][0] = fHigh;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SetRange_Point2(NiPoint2& kPt2Low, 
    NiPoint2& kPt2High)
{
    if (m_eType != ATTRIB_TYPE_POINT2)
        return false;

    m_aafLow[0][0] = kPt2Low.x;
    m_aafLow[0][1] = kPt2Low.y;
    m_aafHigh[0][0] = kPt2High.x;
    m_aafHigh[0][1] = kPt2High.y;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SetRange_Point3(NiPoint3& kPtLow, 
    NiPoint3& kPtHigh)
{
    if (m_eType != ATTRIB_TYPE_POINT3)
        return false;

    m_aafLow[0][0] = kPtLow.x;
    m_aafLow[0][1] = kPtLow.y;
    m_aafLow[0][2] = kPtLow.z;
    m_aafHigh[0][0] = kPtHigh.x;
    m_aafHigh[0][1] = kPtHigh.y;
    m_aafHigh[0][2] = kPtHigh.z;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SetRange_Point4(float* pafLow, float* pafHigh)
{
    if (m_eType != ATTRIB_TYPE_POINT4)
        return false;

    m_aafLow[0][0] = pafLow[0];
    m_aafLow[0][1] = pafLow[1];
    m_aafLow[0][2] = pafLow[2];
    m_aafLow[0][3] = pafLow[3];
    m_aafHigh[0][0] = pafHigh[0];
    m_aafHigh[0][1] = pafHigh[1];
    m_aafHigh[0][2] = pafHigh[2];
    m_aafHigh[0][3] = pafHigh[3];

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SetRange_Floats(unsigned int uiCount, 
    float* pafLow, float* pafHigh)
{
    if (m_eType != ATTRIB_TYPE_POINT4)
        return false;

    if (uiCount != 4)
        return false;

    m_aafLow[0][0] = pafLow[0];
    m_aafLow[0][1] = pafLow[1];
    m_aafLow[0][2] = pafLow[2];
    m_aafLow[0][3] = pafLow[3];
    m_aafHigh[0][0] = pafHigh[0];
    m_aafHigh[0][1] = pafHigh[1];
    m_aafHigh[0][2] = pafHigh[2];
    m_aafHigh[0][3] = pafHigh[3];

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SetRange_Color(NiColor& kClrLow, 
    NiColor& kClrHigh)
{
    if (m_eType != ATTRIB_TYPE_COLOR)
        return false;

    m_aafLow[0][0] = kClrLow.r;
    m_aafLow[0][1] = kClrLow.g;
    m_aafLow[0][2] = kClrLow.b;
    m_aafLow[0][3] = 1.0f;
    m_aafHigh[0][0] = kClrHigh.r;
    m_aafHigh[0][1] = kClrHigh.g;
    m_aafHigh[0][2] = kClrHigh.b;
    m_aafHigh[0][3] = 1.0f;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SetRange_ColorA(NiColorA& kClrLow, 
    NiColorA& kClrHigh)
{
    if (m_eType != ATTRIB_TYPE_COLOR)
        return false;

    m_aafLow[0][0] = kClrLow.r;
    m_aafLow[0][1] = kClrLow.g;
    m_aafLow[0][2] = kClrLow.b;
    m_aafLow[0][3] = kClrLow.a;
    m_aafHigh[0][0] = kClrHigh.r;
    m_aafHigh[0][1] = kClrHigh.g;
    m_aafHigh[0][2] = kClrHigh.b;
    m_aafHigh[0][3] = kClrHigh.a;

    return true;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc& NiShaderAttributeDesc::operator=(
    const NiShaderAttributeDesc& kSrcDesc)
{
    SetName(kSrcDesc.GetName());
    SetDescription(kSrcDesc.GetDescription());

    m_eType = kSrcDesc.m_eType;
    m_uiFlags = kSrcDesc.m_uiFlags;

    delete [] m_pszDefault;
    m_pszDefault = 0;

    switch (m_eType)
    {
    case ATTRIB_TYPE_BOOL:
        SetValue_Bool(kSrcDesc.m_bValue);
        break;
    case ATTRIB_TYPE_STRING:
        SetValue_String(kSrcDesc.m_pszValue);
        SetRange_UnsignedInt(kSrcDesc.m_uiLow, kSrcDesc.m_uiHigh);
        break;
    case ATTRIB_TYPE_UNSIGNEDINT:
        SetValue_UnsignedInt(kSrcDesc.m_uiValue);
        SetRange_UnsignedInt(kSrcDesc.m_uiLow, kSrcDesc.m_uiHigh);
        break;
    case ATTRIB_TYPE_FLOAT:
        SetValue_Float(kSrcDesc.m_aafValue[0][0]);
        SetRange_Float(kSrcDesc.m_aafLow[0][0], kSrcDesc.m_aafHigh[0][0]);
        break;
    case ATTRIB_TYPE_POINT2:
        {
            NiPoint2 kPt2;
            NiPoint2 kPt2_Low;
            NiPoint2 kPt2_High;
            
            kPt2.x = kSrcDesc.m_aafValue[0][0];
            kPt2.y = kSrcDesc.m_aafValue[0][1];
            SetValue_Point2(kPt2);
            kPt2_Low.x = kSrcDesc.m_aafLow[0][0];
            kPt2_Low.y = kSrcDesc.m_aafLow[0][1];
            kPt2_High.x = kSrcDesc.m_aafHigh[0][0];
            kPt2_High.y = kSrcDesc.m_aafHigh[0][1];
            SetRange_Point2(kPt2_Low, kPt2_High);
        }
        break;
    case ATTRIB_TYPE_POINT3:
        {
            NiPoint3 kPt3;
            NiPoint3 kPt3_Low;
            NiPoint3 kPt3_High;
            
            kPt3.x = kSrcDesc.m_aafValue[0][0];
            kPt3.y = kSrcDesc.m_aafValue[0][1];
            kPt3.z = kSrcDesc.m_aafValue[0][2];
            SetValue_Point3(kPt3);
            kPt3_Low.x = kSrcDesc.m_aafLow[0][0];
            kPt3_Low.y = kSrcDesc.m_aafLow[0][1];
            kPt3_Low.z = kSrcDesc.m_aafLow[0][2];
            kPt3_High.x = kSrcDesc.m_aafHigh[0][0];
            kPt3_High.y = kSrcDesc.m_aafHigh[0][1];
            kPt3_High.z = kSrcDesc.m_aafHigh[0][2];
            SetRange_Point3(kPt3_Low, kPt3_High);
        }
        break;
    case ATTRIB_TYPE_POINT4:
        {
            float* pfValue = (float*)(kSrcDesc.m_aafValue);
            float* pfLow = (float*)(kSrcDesc.m_aafLow);
            float* pfHigh = (float*)(kSrcDesc.m_aafHigh);

            SetValue_Point4(pfValue);
            SetRange_Point4(pfLow, pfHigh);
        }
        break;
    case ATTRIB_TYPE_MATRIX3:
        {
            NiMatrix3 kMat3;
            kMat3.SetRow(0, kSrcDesc.m_aafValue[0]);
            kMat3.SetRow(1, kSrcDesc.m_aafValue[1]);
            kMat3.SetRow(2, kSrcDesc.m_aafValue[2]);

            SetValue_Matrix3(kMat3);
        }
        break;
    case ATTRIB_TYPE_MATRIX4:
        {
            float* pfValue = (float*)(kSrcDesc.m_aafValue);
            SetValue_Matrix4(pfValue);
        }
        break;
    case ATTRIB_TYPE_COLOR:
        {
            NiColorA kClr;
            kClr.r = kSrcDesc.m_aafValue[0][0];
            kClr.g = kSrcDesc.m_aafValue[0][1];
            kClr.b = kSrcDesc.m_aafValue[0][2];
            kClr.a = kSrcDesc.m_aafValue[0][3];
            NiColorA kClr_Low;
            kClr_Low.r = kSrcDesc.m_aafLow[0][0];
            kClr_Low.g = kSrcDesc.m_aafLow[0][1];
            kClr_Low.b = kSrcDesc.m_aafLow[0][2];
            kClr_Low.a = kSrcDesc.m_aafLow[0][3];
            NiColorA kClr_High;
            kClr_High.r = kSrcDesc.m_aafHigh[0][0];
            kClr_High.g = kSrcDesc.m_aafHigh[0][1];
            kClr_High.b = kSrcDesc.m_aafHigh[0][2];
            kClr_High.a = kSrcDesc.m_aafHigh[0][3];

            SetValue_ColorA(kClr);
            SetRange_ColorA(kClr_Low, kClr_High);
        }
        break;
    case ATTRIB_TYPE_TEXTURE:
        SetValue_Texture(kSrcDesc.m_uiValue, kSrcDesc.m_pszDefault);
        break;
    }
    return *this;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SaveBinary(NiBinaryStream& kStream)
{
    if (!NiShaderDescBase::SaveBinary(kStream))
        return false;
    if (!WriteUInt(kStream, m_uiFlags))
        return false;
    if (!WriteUInt(kStream, (unsigned int)m_eType))
        return false;

    switch (m_eType)
    {
    case ATTRIB_TYPE_BOOL:
        if (!SaveBinary_Bool(kStream))
            return false;
        break;
    case ATTRIB_TYPE_STRING:
        if (!SaveBinary_String(kStream))
            return false;
        break;
    case ATTRIB_TYPE_UNSIGNEDINT:
        if (!SaveBinary_UnsignedInt(kStream))
            return false;
        break;
    case ATTRIB_TYPE_FLOAT:
        if (!SaveBinary_Float(kStream))
            return false;
        break;
    case ATTRIB_TYPE_POINT2:
        if (!SaveBinary_Point2(kStream))
            return false;
        break;
    case ATTRIB_TYPE_POINT3:
        if (!SaveBinary_Point3(kStream))
            return false;
        break;
    case ATTRIB_TYPE_POINT4:
        if (!SaveBinary_Point4(kStream))
            return false;
        break;
    case ATTRIB_TYPE_MATRIX3:
        if (!SaveBinary_Matrix3(kStream))
            return false;
        break;
    case ATTRIB_TYPE_MATRIX4:
        if (!SaveBinary_Matrix4(kStream))
            return false;
        break;
    case ATTRIB_TYPE_COLOR:
        if (!SaveBinary_Color(kStream))
            return false;
        break;
    case ATTRIB_TYPE_TEXTURE:
        if (!SaveBinary_Texture(kStream))
            return false;
        break;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::LoadBinary(NiBinaryStream& kStream)
{
    if (!NiShaderDescBase::LoadBinary(kStream))
        return false;
    if (!ReadUInt(kStream, m_uiFlags))
        return false;
    unsigned int uiType;
    if (!ReadUInt(kStream, uiType))
        return false;
    m_eType = (AttributeType)uiType;

    switch (m_eType)
    {
    case ATTRIB_TYPE_BOOL:
        if (!LoadBinary_Bool(kStream))
            return false;
        break;
    case ATTRIB_TYPE_STRING:
        if (!LoadBinary_String(kStream))
            return false;
        break;
    case ATTRIB_TYPE_UNSIGNEDINT:
        if (!LoadBinary_UnsignedInt(kStream))
            return false;
        break;
    case ATTRIB_TYPE_FLOAT:
        if (!LoadBinary_Float(kStream))
            return false;
        break;
    case ATTRIB_TYPE_POINT2:
        if (!LoadBinary_Point2(kStream))
            return false;
        break;
    case ATTRIB_TYPE_POINT3:
        if (!LoadBinary_Point3(kStream))
            return false;
        break;
    case ATTRIB_TYPE_POINT4:
        if (!LoadBinary_Point4(kStream))
            return false;
        break;
    case ATTRIB_TYPE_MATRIX3:
        if (!LoadBinary_Matrix3(kStream))
            return false;
        break;
    case ATTRIB_TYPE_MATRIX4:
        if (!LoadBinary_Matrix4(kStream))
            return false;
        break;
    case ATTRIB_TYPE_COLOR:
        if (!LoadBinary_Color(kStream))
            return false;
        break;
    case ATTRIB_TYPE_TEXTURE:
        if (!LoadBinary_Texture(kStream))
            return false;
        break;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SaveBinary_Bool(NiBinaryStream& kStream)
{
    if (!WriteUInt(kStream, (unsigned int)m_bValue))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SaveBinary_String(NiBinaryStream& kStream)
{
    if (!WriteString(kStream, m_pszValue))
        return false;

    if (IsRanged())
    {
        if (!WriteUInt(kStream, m_uiHigh))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SaveBinary_UnsignedInt(NiBinaryStream& kStream)
{
    if (!WriteUInt(kStream, m_uiValue))
        return false;

    if (IsRanged())
    {
        if (!WriteUInt(kStream, m_uiLow))
            return false;
        if (!WriteUInt(kStream, m_uiHigh))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SaveBinary_Float(NiBinaryStream& kStream)
{
    if (!WriteFloat(kStream, m_aafValue[0][0]))
        return false;

    if (IsRanged())
    {
        if (!WriteFloat(kStream, m_aafLow[0][0]))
            return false;
        if (!WriteFloat(kStream, m_aafHigh[0][0]))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SaveBinary_Point2(NiBinaryStream& kStream)
{
    if (!WriteFloats(kStream, m_aafValue[0], 2))
        return false;

    if (IsRanged())
    {
        if (!WriteFloats(kStream, m_aafLow[0], 2))
            return false;
        if (!WriteFloats(kStream, m_aafHigh[0], 2))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SaveBinary_Point3(NiBinaryStream& kStream)
{
    if (!WriteFloats(kStream, m_aafValue[0], 3))
        return false;

    if (IsRanged())
    {
        if (!WriteFloats(kStream, m_aafLow[0], 3))
            return false;
        if (!WriteFloats(kStream, m_aafHigh[0], 3))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SaveBinary_Point4(NiBinaryStream& kStream)
{
    if (!WriteFloats(kStream, m_aafValue[0], 4))
        return false;

    if (IsRanged())
    {
        if (!WriteFloats(kStream, m_aafLow[0], 4))
            return false;
        if (!WriteFloats(kStream, m_aafHigh[0], 4))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SaveBinary_Matrix3(NiBinaryStream& kStream)
{
    if (!WriteFloats(kStream, m_aafValue[0], 3))
        return false;
    if (!WriteFloats(kStream, m_aafValue[1], 3))
        return false;
    if (!WriteFloats(kStream, m_aafValue[2], 3))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SaveBinary_Matrix4(NiBinaryStream& kStream)
{
    if (!WriteFloats(kStream, m_aafValue[0], 16))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SaveBinary_Color(NiBinaryStream& kStream)
{
    if (!WriteFloats(kStream, m_aafValue[0], 4))
        return false;

    if (IsRanged())
    {
        if (!WriteFloats(kStream, m_aafLow[0], 4))
            return false;
        if (!WriteFloats(kStream, m_aafHigh[0], 4))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::SaveBinary_Texture(NiBinaryStream& kStream)
{
    if (!WriteUInt(kStream, m_uiValue))
        return false;
    if (!WriteString(kStream, m_pszDefault))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::LoadBinary_Bool(NiBinaryStream& kStream)
{
    unsigned int uiValue;
    if (!ReadUInt(kStream, uiValue))
        return false;

    m_bValue = uiValue ? true : false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::LoadBinary_String(NiBinaryStream& kStream)
{
    if (!AllocateAndReadString(kStream, m_pszValue))
        return false;

    if (IsRanged())
    {
        if (!ReadUInt(kStream, m_uiHigh))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::LoadBinary_UnsignedInt(NiBinaryStream& kStream)
{
    if (!ReadUInt(kStream, m_uiValue))
        return false;

    if (IsRanged())
    {
        if (!ReadUInt(kStream, m_uiLow))
            return false;
        if (!ReadUInt(kStream, m_uiHigh))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::LoadBinary_Float(NiBinaryStream& kStream)
{
    if (!ReadFloat(kStream, m_aafValue[0][0]))
        return false;

    if (IsRanged())
    {
        if (!ReadFloat(kStream, m_aafLow[0][0]))
            return false;
        if (!ReadFloat(kStream, m_aafHigh[0][0]))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::LoadBinary_Point2(NiBinaryStream& kStream)
{
    if (!ReadFloats(kStream, m_aafValue[0], 2))
        return false;

    if (IsRanged())
    {
        if (!ReadFloats(kStream, m_aafLow[0], 2))
            return false;
        if (!ReadFloats(kStream, m_aafHigh[0], 2))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::LoadBinary_Point3(NiBinaryStream& kStream)
{
    if (!ReadFloats(kStream, m_aafValue[0], 3))
        return false;

    if (IsRanged())
    {
        if (!ReadFloats(kStream, m_aafLow[0], 3))
            return false;
        if (!ReadFloats(kStream, m_aafHigh[0], 3))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::LoadBinary_Point4(NiBinaryStream& kStream)
{
    if (!ReadFloats(kStream, m_aafValue[0], 4))
        return false;

    if (IsRanged())
    {
        if (!ReadFloats(kStream, m_aafLow[0], 4))
            return false;
        if (!ReadFloats(kStream, m_aafHigh[0], 4))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::LoadBinary_Matrix3(NiBinaryStream& kStream)
{
    if (!ReadFloats(kStream, m_aafValue[0], 3))
        return false;
    if (!ReadFloats(kStream, m_aafValue[1], 3))
        return false;
    if (!ReadFloats(kStream, m_aafValue[2], 3))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::LoadBinary_Matrix4(NiBinaryStream& kStream)
{
    if (!ReadFloats(kStream, m_aafValue[0], 16))
        return false;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::LoadBinary_Color(NiBinaryStream& kStream)
{
    if (!ReadFloats(kStream, m_aafValue[0], 4))
        return false;

    if (IsRanged())
    {
        if (!ReadFloats(kStream, m_aafLow[0], 4))
            return false;
        if (!ReadFloats(kStream, m_aafHigh[0], 4))
            return false;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderAttributeDesc::LoadBinary_Texture(NiBinaryStream& kStream)
{
    if (!ReadUInt(kStream, m_uiValue))
        return false;
    if (!AllocateAndReadString(kStream, m_pszDefault))
        return false;

    return true;
}
//---------------------------------------------------------------------------
