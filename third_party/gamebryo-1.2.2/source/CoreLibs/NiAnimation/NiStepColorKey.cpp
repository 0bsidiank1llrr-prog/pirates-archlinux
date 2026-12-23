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

#include "NiStepColorKey.h"

NiImplementAnimationStream(NiStepColorKey,COLORKEY,STEPKEY);

//---------------------------------------------------------------------------
void NiStepColorKey::RegisterSupportedFunctions(KeyContent eContent,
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
void NiStepColorKey::Copy(NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiStepColorKey* pkNewColor = (NiStepColorKey*) pkNewKey;
    NiStepColorKey* pkOrigColor = (NiStepColorKey*) pkOrigKey;

    pkNewColor->m_fTime = pkOrigColor->m_fTime;
    pkNewColor->m_Color = pkOrigColor->m_Color;
}
//---------------------------------------------------------------------------
NiAnimationKey* NiStepColorKey::CreateArray(unsigned int uiNumKeys)
{
    return new NiStepColorKey[uiNumKeys];
}
//---------------------------------------------------------------------------
void NiStepColorKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiStepColorKey* pkStepColorKeyArray = (NiStepColorKey*) pkKeyArray;
    delete[] pkStepColorKeyArray;
}
//---------------------------------------------------------------------------
void NiStepColorKey::Interpolate(float fTime, const NiAnimationKey* pkKey0,
    const NiAnimationKey* pkKey1, void* pvResult)
{
    NiColorKey* pkColorKey0 = (NiColorKey*)pkKey0;
    NiColorKey* pkColorKey1 = (NiColorKey*)pkKey1;
    if (fTime < 1.0f)
        *(NiColorA*)pvResult = pkColorKey0->GetColor();
    else
        *(NiColorA*)pvResult = pkColorKey1->GetColor();
}
//---------------------------------------------------------------------------
bool NiStepColorKey::Insert(float fTime, NiAnimationKey*& pkKeys, 
    unsigned int& uiNumKeys)
{
    NiStepColorKey* pkStepColorKeys = (NiStepColorKey*) pkKeys;

    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkStepColorKeys, uiNumKeys, uiInsertAt,
        sizeof(NiStepColorKey)))
    {
        NiStepColorKey* pkNewKeys = new NiStepColorKey[uiNumKeys + 1];
        memcpy(pkNewKeys, pkStepColorKeys, uiInsertAt * sizeof(NiStepColorKey));
        if (uiNumKeys > uiInsertAt)
        {
            memcpy(&pkNewKeys[uiInsertAt + 1], &pkStepColorKeys[uiInsertAt],
                (uiNumKeys - uiInsertAt) * sizeof(NiStepColorKey));
        }

        NiColorA kColor = NiColorKey::GenInterpDefault(fTime, pkStepColorKeys,
                STEPKEY, uiNumKeys, sizeof(NiStepColorKey));

        NiStepColorKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_Color = kColor;

        uiNumKeys++;
        delete[] pkStepColorKeys;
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
NiAnimationKey* NiStepColorKey::CreateFromStream(NiStream& kStream,
    unsigned int uiNumKeys)
{
    NiStepColorKey* pkStepColorKeys = new NiStepColorKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkStepColorKeys[ui].LoadBinary(kStream);
    }
    return pkStepColorKeys;
}
//---------------------------------------------------------------------------
void NiStepColorKey::LoadBinary(NiStream& kStream)
{
    NiColorKey::LoadBinary(kStream);
}
//---------------------------------------------------------------------------
void NiStepColorKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys,
    unsigned int uiNumKeys)
{
    NiStepColorKey* pkStepColorKeys = (NiStepColorKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkStepColorKeys[ui]);
    }
}
//---------------------------------------------------------------------------
void NiStepColorKey::SaveBinary(NiStream& kStream, NiAnimationKey* pkKey)
{
    NiColorKey::SaveBinary(kStream, pkKey);
}
//---------------------------------------------------------------------------

