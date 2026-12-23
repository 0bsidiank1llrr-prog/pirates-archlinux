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

#include <NiBool.h>
#include <NiPoint3.h>
#include "NiMorphData.h"
#include "NiFloatInterpolator.h"

NiImplementRTTI(NiMorphData,NiObject);

//---------------------------------------------------------------------------
// NiMorphData::MorphTarget
//---------------------------------------------------------------------------
NiMorphData::MorphTarget::MorphTarget()
{
    m_aTargetVerts = 0;
    m_pcName = NULL;
    m_fWeight = 0.0f;
}
//---------------------------------------------------------------------------
NiMorphData::MorphTarget::~MorphTarget()
{
    delete[] m_aTargetVerts;
    delete[] m_pcName;
}
//---------------------------------------------------------------------------
void NiMorphData::MorphTarget::ReplaceTargetVerts(NiPoint3* aTargetVerts)
{
    delete[] m_aTargetVerts;
    m_aTargetVerts = aTargetVerts;
}
//---------------------------------------------------------------------------
const char*  NiMorphData::MorphTarget::GetName()
{
    return m_pcName;
}
//---------------------------------------------------------------------------
void NiMorphData::MorphTarget::SetName(const char* pcName)
{
    delete[] m_pcName;

    if (pcName)
    {
        m_pcName = new char[strlen(pcName) + 1];
        assert(m_pcName);
        strcpy(m_pcName, pcName);
    }
    else
    {
        m_pcName = 0;
    }
}
//---------------------------------------------------------------------------
float NiMorphData::MorphTarget::GetWeight()
{
    return m_fWeight;
}
//---------------------------------------------------------------------------
void NiMorphData::MorphTarget::SetWeight(float fWeight)
{
    m_fWeight = fWeight;
}
//---------------------------------------------------------------------------
void NiMorphData::MorphTarget::LoadBinary(NiStream& kStream, 
    unsigned int uiNumVerts)
{
    kStream.LoadCString(m_pcName);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 104))
    {
        NiStreamLoadBinary(kStream, m_fWeight);
    }

    m_aTargetVerts = new NiPoint3[uiNumVerts];
#if defined(NGC)
    // Container elements must currently be loaded individually based
    // on the current code arrangement on NGC for byte-swapping.
    for (unsigned int uiIndex = 0; uiIndex < uiNumVerts; uiIndex++)
        m_aTargetVerts[uiIndex].LoadBinary(kStream);
#else   //#if defined(NGC)
    NiStreamLoadBinary(kStream, m_aTargetVerts, uiNumVerts);
#endif  //#if defined(NGC)
}
//---------------------------------------------------------------------------
void NiMorphData::MorphTarget::SaveBinary(NiStream& kStream, 
    unsigned int uiNumVerts)
{
    kStream.SaveCString(m_pcName);
    NiStreamSaveBinary(kStream, m_fWeight);
    for (unsigned int uiIndex = 0; uiIndex < uiNumVerts; uiIndex++)
        m_aTargetVerts[uiIndex].SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiMorphData::MorphTarget::IsEqual(NiMorphData::MorphTarget* pkOther, 
    unsigned int uiNumVerts)
{
    for (unsigned int uiJ = 0; uiJ < uiNumVerts; uiJ++)
    {
        if (GetTargetVert(uiJ) != pkOther->GetTargetVert(uiJ))
            return false;
    }

    if ((m_pcName == NULL) && (pkOther->m_pcName != NULL))
        return false;
    if ((m_pcName != NULL) && (pkOther->m_pcName == NULL))
        return false;
    if (NiStricmp(m_pcName, pkOther->m_pcName) != 0)
        return false;

    return true;
}
//---------------------------------------------------------------------------
NiInterpolator* NiMorphData::MorphTarget::GetLegacyInterpolator()
{
    return m_spLegacyInterpolator;
}
//---------------------------------------------------------------------------
void NiMorphData::MorphTarget::SetLegacyInterpolator(NiInterpolator* pkInterp)
{
    m_spLegacyInterpolator = pkInterp;
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// NiMorphData
//---------------------------------------------------------------------------
NiMorphData::NiMorphData ()
{    
    m_uiNumTargets = 0;
    m_uiNumVertsPerTarget = 0;
    m_aMorphTargets = 0;
    m_bRelativeTargets = false;
}
//---------------------------------------------------------------------------
NiMorphData::~NiMorphData ()
{
    delete[] m_aMorphTargets;
}
//---------------------------------------------------------------------------
void NiMorphData::ReplaceTargets (NiMorphData::MorphTarget* aMorphTargets, 
    unsigned int uiNumTargets, unsigned int uiNumVertsPerTarget)
{
    delete[] m_aMorphTargets;
    m_aMorphTargets = aMorphTargets;
    m_uiNumTargets = uiNumTargets;
    m_uiNumVertsPerTarget = uiNumVertsPerTarget;
}
//---------------------------------------------------------------------------
void NiMorphData::SetAndAdjustRelativeTargets (bool bRelativeTargets)
{
    if (m_bRelativeTargets == bRelativeTargets)
        return;

    SetRelativeTargets(bRelativeTargets);

    if (m_aMorphTargets == 0)
        return;

    NiPoint3* aBaseVerts = m_aMorphTargets[0].GetTargetVerts();

    if (m_bRelativeTargets)
    {
        for (unsigned int uiI = 1; uiI < m_uiNumTargets; uiI++)
        {
            NiPoint3* aTargetVerts = m_aMorphTargets[uiI].GetTargetVerts();
            for (unsigned int uiJ = 0; uiJ < m_uiNumVertsPerTarget; uiJ++)
            {
                aTargetVerts[uiJ] -= aBaseVerts[uiJ];
            }
        }
    }
    else
    {
        for (unsigned int uiI = 1; uiI < m_uiNumTargets; uiI++)
        {
            NiPoint3* aTargetVerts = m_aMorphTargets[uiI].GetTargetVerts();
            for (unsigned int uiJ = 0; uiJ < m_uiNumVertsPerTarget; uiJ++)
            {
                aTargetVerts[uiJ] += aBaseVerts[uiJ];
            }
        }
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
NiObject* NiMorphData::CreateObject()
{
    return new NiMorphData;
}
//---------------------------------------------------------------------------
void NiMorphData::LoadBinary (NiStream& stream)
{
    NiObject::LoadBinary(stream);

    NiStreamLoadBinary(stream, m_uiNumTargets);
    NiStreamLoadBinary(stream, m_uiNumVertsPerTarget);

    NiBool bRelativeTargets;
    NiStreamLoadBinary(stream, bRelativeTargets);
    m_bRelativeTargets = (bRelativeTargets == 1);

    assert (m_uiNumTargets && m_uiNumVertsPerTarget);
    m_aMorphTargets = new MorphTarget[m_uiNumTargets];
    
    for (unsigned int uiI = 0; uiI < m_uiNumTargets; uiI++)
    {
        if (stream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
        {
            char acString[256];
            unsigned int uiNumKeys;
            NiFloatKey::KeyType eType;
            NiStreamLoadBinary(stream, uiNumKeys);
            NiStreamLoadEnum(stream, eType);
            
            if (uiNumKeys > 0)
            {
                unsigned char ucSize = NiFloatKey::GetKeySize(eType);

                NiFloatKey::CreateFunction cf =
                    NiFloatKey::GetCreateFunction(eType);
     
                NiFloatKey* pkMorphKeys = (NiFloatKey*) cf(stream, uiNumKeys);

                NiFloatKey::FillDerivedValsFunction derived =
                    NiFloatKey::GetFillDerivedFunction(eType);
                derived((NiAnimationKey*) pkMorphKeys, uiNumKeys, ucSize);

                NiFloatInterpolator* pkInterp = new NiFloatInterpolator();
                pkInterp->ReplaceKeys(pkMorphKeys, uiNumKeys, eType);
                m_aMorphTargets[uiI].SetLegacyInterpolator(pkInterp);
                pkInterp->Collapse();
            }

            sprintf(acString, "MT %d", uiI);
            m_aMorphTargets[uiI].SetName(acString);

            NiPoint3* aTargetVerts = new NiPoint3[m_uiNumVertsPerTarget];
            for (unsigned int uiJ = 0; uiJ < m_uiNumVertsPerTarget; uiJ++)
                aTargetVerts[uiJ].LoadBinary(stream);

            m_aMorphTargets[uiI].ReplaceTargetVerts(aTargetVerts);
            continue;
        }

        m_aMorphTargets[uiI].LoadBinary(stream, m_uiNumVertsPerTarget);
    }
}
//---------------------------------------------------------------------------
void NiMorphData::LinkObject (NiStream& stream)
{
    NiObject::LinkObject(stream);
}
//---------------------------------------------------------------------------
bool NiMorphData::RegisterStreamables (NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}
//---------------------------------------------------------------------------
void NiMorphData::SaveBinary (NiStream& stream)
{
    NiObject::SaveBinary(stream);

    NiStreamSaveBinary(stream, m_uiNumTargets);
    NiStreamSaveBinary(stream, m_uiNumVertsPerTarget);

    NiBool bRelativeTargets = m_bRelativeTargets;
    NiStreamSaveBinary(stream, bRelativeTargets);

    for (unsigned int uiI = 0; uiI < m_uiNumTargets; uiI++)
    {
        m_aMorphTargets[uiI].SaveBinary(stream, m_uiNumVertsPerTarget);
    }

}
//---------------------------------------------------------------------------
bool NiMorphData::IsEqual (NiObject* pObject)
{
    if (!NiObject::IsEqual(pObject))
        return false;

    NiMorphData* pData = (NiMorphData*) pObject;

    if ( m_uiNumTargets != pData->m_uiNumTargets
    ||   m_uiNumVertsPerTarget != pData->m_uiNumVertsPerTarget
    ||   m_bRelativeTargets != pData->m_bRelativeTargets)
    {
        return false;
    }

    for (unsigned int uiI = 0; uiI < m_uiNumTargets; uiI++)
    {
        if (!GetTarget(uiI)->IsEqual(pData->GetTarget(uiI), 
            m_uiNumVertsPerTarget))
        {
            return false;
        }
    }

    return true;
}
//---------------------------------------------------------------------------
void NiMorphData::GetViewerStrings(NiTArray<char*>* pStrings)
{
    NiObject::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiMorphData::m_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiNumTargets",m_uiNumTargets));
    pStrings->Add(NiGetViewerString("m_uiNumVertsPerTarget",
        m_uiNumVertsPerTarget));

    pStrings->Add(NiGetViewerString("MorphTargets"));
    for (unsigned int ui = 0; ui < m_uiNumTargets; ui++)
    {
        NiMorphData::MorphTarget* pkTarget = GetTarget(ui);
        pStrings->Add(NiGetViewerString("m_pcName", pkTarget->GetName()));
    }

}
//---------------------------------------------------------------------------
