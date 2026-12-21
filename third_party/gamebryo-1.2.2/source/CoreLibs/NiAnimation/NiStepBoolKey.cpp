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

#include "NiInterpScalar.h"
#include "NiStepBoolKey.h"
#include <NiRTLib.h>
#include <NiStream.h>

NiImplementAnimationStream(NiStepBoolKey,BOOLKEY,STEPKEY);

//---------------------------------------------------------------------------
void NiStepBoolKey::RegisterSupportedFunctions(KeyContent eContent,
    KeyType eType)
{
    SetCurvatureFunction(eContent, eType, NULL);
    SetInterpFunction(eContent, eType, Interpolate);
    SetInterpD1Function(eContent, eType, NULL);
    SetInterpD2Function(eContent, eType, NULL);
    SetEqualFunction(eContent, eType, Equal);
    SetFillDerivedValsFunction(eContent, eType, FillDerivedVals);
    SetInsertFunction(eContent, eType, Insert);
}
//---------------------------------------------------------------------------
void NiStepBoolKey::Interpolate (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    const NiStepBoolKey* pStep0 = (const NiStepBoolKey*) pKey0;
    const NiStepBoolKey* pStep1 = (const NiStepBoolKey*) pKey1;
    if (fTime < 1.0f)
        *(bool*)pResult = pStep0->GetBool();
    else
        *(bool*)pResult = pStep1->GetBool();
}
//---------------------------------------------------------------------------
void NiStepBoolKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiStepBoolKey* pkNewStep = (NiStepBoolKey*) pkNewKey;
    NiStepBoolKey* pkOrigStep = (NiStepBoolKey*) pkOrigKey;

    pkNewStep->m_fTime = pkOrigStep->m_fTime;
    pkNewStep->m_bBool = pkOrigStep->m_bBool;
}
//---------------------------------------------------------------------------
NiAnimationKey* NiStepBoolKey::CreateArray(unsigned int uiNumKeys)
{
    return new NiStepBoolKey[uiNumKeys];
}
//---------------------------------------------------------------------------
void NiStepBoolKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiStepBoolKey* pkStepBoolKeyArray = (NiStepBoolKey*) pkKeyArray;
    delete[] pkStepBoolKeyArray;
}
//---------------------------------------------------------------------------
bool NiStepBoolKey::Insert(float fTime, NiAnimationKey*& pkKeys, 
    unsigned int& uiNumKeys)
{
    NiStepBoolKey* pkStepBoolKeys = (NiStepBoolKey*) pkKeys;

    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkStepBoolKeys, uiNumKeys, uiInsertAt,
        sizeof(NiStepBoolKey)))
    {
        NiStepBoolKey* pkNewKeys = new NiStepBoolKey[uiNumKeys + 1];
        memcpy(pkNewKeys, pkStepBoolKeys, uiInsertAt * sizeof(NiStepBoolKey));
        if (uiNumKeys > uiInsertAt)
        {
            memcpy(&pkNewKeys[uiInsertAt + 1], &pkStepBoolKeys[uiInsertAt],
                (uiNumKeys - uiInsertAt) * sizeof(NiStepBoolKey));
        }

        bool b = NiBoolKey::GenInterpDefault(fTime, pkStepBoolKeys,
            STEPKEY, uiNumKeys,sizeof(NiStepBoolKey));

        NiStepBoolKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_bBool = b;

        uiNumKeys++;
        delete[] pkStepBoolKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys,sizeof(NiStepBoolKey));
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
NiAnimationKey* NiStepBoolKey::CreateFromStream (NiStream& stream,
    unsigned int uiNumKeys)
{
    NiStepBoolKey* pkStepBoolKeys = new NiStepBoolKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkStepBoolKeys[ui].LoadBinary(stream);
    }
    return pkStepBoolKeys;
}
//---------------------------------------------------------------------------
void NiStepBoolKey::LoadBinary (NiStream& stream)
{
    NiBoolKey::LoadBinary(stream);
}
//---------------------------------------------------------------------------
void NiStepBoolKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys,
    unsigned int uiNumKeys)
{
    NiStepBoolKey* pkStepBoolKeys = (NiStepBoolKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkStepBoolKeys[ui]);
    }
}
//---------------------------------------------------------------------------
void NiStepBoolKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiBoolKey::SaveBinary(stream, pkKey);
}
//---------------------------------------------------------------------------
