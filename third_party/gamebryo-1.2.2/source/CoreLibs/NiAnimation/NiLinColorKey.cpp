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

#include "NiLinColorKey.h"

NiImplementAnimationStream(NiLinColorKey,COLORKEY,LINKEY);

//---------------------------------------------------------------------------
void NiLinColorKey::RegisterSupportedFunctions(KeyContent eContent,
    KeyType eType)
{
    SetCurvatureFunction(eContent, eType, NULL);
    SetInterpFunction(eContent, eType, Interpolate);
    SetInterpD1Function(eContent, eType, NULL);
    SetInterpD2Function(eContent, eType, NULL);
    SetEqualFunction(eContent, eType, Equal);
    SetFillDerivedValsFunction(eContent, eType, NULL);
    SetInsertFunction(eContent, eType, Insert);
}
//---------------------------------------------------------------------------
void NiLinColorKey::Copy(NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiLinColorKey* pkNewColor = (NiLinColorKey*) pkNewKey;
    NiLinColorKey* pkOrigColor = (NiLinColorKey*) pkOrigKey;

    pkNewColor->m_fTime = pkOrigColor->m_fTime;
    pkNewColor->m_Color = pkOrigColor->m_Color;
}
//---------------------------------------------------------------------------
NiAnimationKey* NiLinColorKey::CreateArray(unsigned int uiNumKeys)
{
    return new NiLinColorKey[uiNumKeys];
}
//---------------------------------------------------------------------------
void NiLinColorKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiLinColorKey* pkLinColorKeyArray = (NiLinColorKey*) pkKeyArray;
    delete[] pkLinColorKeyArray;
}
//---------------------------------------------------------------------------
void NiLinColorKey::Interpolate(float fTime, const NiAnimationKey* pkKey0,
    const NiAnimationKey* pkKey1, void* pvResult)
{
    NiColorKey* pkColorKey0 = (NiColorKey*)pkKey0;
    NiColorKey* pkColorKey1 = (NiColorKey*)pkKey1;

    *(NiColorA*)pvResult = fTime*pkColorKey1->GetColor() + 
        (1.0f-fTime)*pkColorKey0->GetColor();
}
//---------------------------------------------------------------------------
bool NiLinColorKey::Insert(float fTime, NiAnimationKey*& pkKeys, 
    unsigned int& uiNumKeys)
{
    NiLinColorKey* pkLinColorKeys = (NiLinColorKey*) pkKeys;

    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkLinColorKeys, uiNumKeys, uiInsertAt,
        sizeof(NiLinColorKey)))
    {
        NiLinColorKey* pkNewKeys = new NiLinColorKey[uiNumKeys + 1];
        memcpy(pkNewKeys, pkLinColorKeys, uiInsertAt * sizeof(NiLinColorKey));
        if (uiNumKeys > uiInsertAt)
        {
            memcpy(&pkNewKeys[uiInsertAt + 1], &pkLinColorKeys[uiInsertAt],
                (uiNumKeys - uiInsertAt) * sizeof(NiLinColorKey));
        }

        NiColorA kColor = NiColorKey::GenInterpDefault(fTime, pkLinColorKeys,
                LINKEY, uiNumKeys, sizeof(NiLinColorKey));

        NiLinColorKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_Color = kColor;

        uiNumKeys++;
        delete[] pkLinColorKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiAnimationKey* NiLinColorKey::CreateFromStream(NiStream& kStream,
    unsigned int uiNumKeys)
{
    NiLinColorKey* pkLinColorKeys = new NiLinColorKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkLinColorKeys[ui].LoadBinary(kStream);
    }
    return pkLinColorKeys;
}
//---------------------------------------------------------------------------
void NiLinColorKey::LoadBinary(NiStream& kStream)
{
    NiColorKey::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiLinColorKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys,
    unsigned int uiNumKeys)
{
    NiLinColorKey* pkLinColorKeys = (NiLinColorKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkLinColorKeys[ui]);
    }
}
//---------------------------------------------------------------------------
void NiLinColorKey::SaveBinary(NiStream& kStream, NiAnimationKey* pkKey)
{
    NiColorKey::SaveBinary(kStream, pkKey);
}
//---------------------------------------------------------------------------

