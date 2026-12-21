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

#include "NiStepPosKey.h"

NiImplementAnimationStream(NiStepPosKey,POSKEY,STEPKEY);

//---------------------------------------------------------------------------
void NiStepPosKey::RegisterSupportedFunctions(KeyContent eContent,
    KeyType eType)
{
    SetCurvatureFunction(eContent, eType, ComputeMaxCurvature);
    SetInterpFunction(eContent, eType, Interpolate);
    SetInterpD1Function(eContent, eType, InterpolateD1);
    SetInterpD2Function(eContent, eType, InterpolateD2);
    SetEqualFunction(eContent, eType, Equal);
    SetFillDerivedValsFunction(eContent, eType, FillDerivedVals);
    SetInsertFunction(eContent, eType, Insert);
}
//---------------------------------------------------------------------------
float NiStepPosKey::ComputeMaxCurvature (NiAnimationKey*, unsigned int)
{
    // curvature for a line segment is identically zero
    return 0.0f;
}
//---------------------------------------------------------------------------
void NiStepPosKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiStepPosKey* pkNewPos = (NiStepPosKey*) pkNewKey;
    NiStepPosKey* pkOrigPos = (NiStepPosKey*) pkOrigKey;

    pkNewPos->m_fTime = pkOrigPos->m_fTime;
    pkNewPos->m_Pos = pkOrigPos->m_Pos;
}
//---------------------------------------------------------------------------
NiAnimationKey* NiStepPosKey::CreateArray(unsigned int uiNumKeys)
{
    return new NiStepPosKey[uiNumKeys];
}
//---------------------------------------------------------------------------
void NiStepPosKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiStepPosKey* pkStepPosKeyArray = (NiStepPosKey*) pkKeyArray;
    delete[] pkStepPosKeyArray;
}
//---------------------------------------------------------------------------
void NiStepPosKey::Interpolate (float fTime, const NiAnimationKey* pkKey0,
    const NiAnimationKey* pkKey1, void* pvResult)
{
    NiPosKey* pkPosKey0 = (NiPosKey*)pkKey0;
    NiPosKey* pkPosKey1 = (NiPosKey*)pkKey1;
    if (fTime < 1.0f)
        *(NiPoint3*)pvResult = pkPosKey0->GetPos();
    else
        *(NiPoint3*)pvResult = pkPosKey1->GetPos();
}
//---------------------------------------------------------------------------
void NiStepPosKey::InterpolateD1 (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    NiPosKey* pPosKey0 = (NiPosKey*)pKey0;
    NiPosKey* pPosKey1 = (NiPosKey*)pKey1;

    // interpolate first derivative
    *(NiPoint3*)pResult = pPosKey0->GetPos() - pPosKey1->GetPos();
}
//---------------------------------------------------------------------------
void NiStepPosKey::InterpolateD2 (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    // interpolate second derivative
    *(NiPoint3*)pResult = NiPoint3::ZERO;
}
//---------------------------------------------------------------------------
bool NiStepPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, 
    unsigned int& uiNumKeys)
{
    NiStepPosKey* pkStepPosKeys = (NiStepPosKey*) pkKeys;

    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkStepPosKeys, uiNumKeys, uiInsertAt,
        sizeof(NiStepPosKey)))
    {
        NiStepPosKey* pkNewKeys = new NiStepPosKey[uiNumKeys + 1];
        memcpy(pkNewKeys, pkStepPosKeys, uiInsertAt * sizeof(NiStepPosKey));
        if (uiNumKeys > uiInsertAt)
        {
            memcpy(&pkNewKeys[uiInsertAt + 1], &pkStepPosKeys[uiInsertAt],
                (uiNumKeys - uiInsertAt) * sizeof(NiStepPosKey));
        }

        NiPoint3 kPt = NiPosKey::GenInterpDefault(fTime, pkStepPosKeys,
                STEPKEY, uiNumKeys,sizeof(NiStepPosKey));

        NiStepPosKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_Pos = kPt;

        uiNumKeys++;
        delete[] pkStepPosKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys,sizeof(NiStepPosKey));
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
NiAnimationKey* NiStepPosKey::CreateFromStream (NiStream& stream,
    unsigned int uiNumKeys)
{
    NiStepPosKey* pkStepPosKeys = new NiStepPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkStepPosKeys[ui].LoadBinary(stream);
    }
    return pkStepPosKeys;
}
//---------------------------------------------------------------------------
void NiStepPosKey::LoadBinary (NiStream& stream)
{
    NiPosKey::LoadBinary(stream);
}
//---------------------------------------------------------------------------
void NiStepPosKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys,
    unsigned int uiNumKeys)
{
    NiStepPosKey* pkStepPosKeys = (NiStepPosKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkStepPosKeys[ui]);
    }
}
//---------------------------------------------------------------------------
void NiStepPosKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiPosKey::SaveBinary(stream, pkKey);
}
//---------------------------------------------------------------------------
