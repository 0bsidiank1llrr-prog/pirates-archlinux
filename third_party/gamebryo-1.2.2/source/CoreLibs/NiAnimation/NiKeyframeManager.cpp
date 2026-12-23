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

#include "NiKeyframeManager.h"
#include <NiBool.h>
#include "NiSequence.h"

NiImplementRTTI(NiKeyframeManager, NiTimeController);

NiKeyframeManager::LinkRecord* NiKeyframeManager::ms_pkLinkRecord = 0;

//---------------------------------------------------------------------------
NiKeyframeManager::NiKeyframeManager() : m_kMap(37, false)
{
}
//---------------------------------------------------------------------------
bool NiKeyframeManager::TargetIsRequiredType() const
{
    return NiIsKindOf(NiAVObject,m_pTarget);
}
//---------------------------------------------------------------------------
bool NiKeyframeManager::Add(const char* pcSequenceFile,
    const char* pcSequenceName, unsigned int uiIndex)
{
    NiSequencePtr spSequence = NiSequence::CreateFromKFFile(pcSequenceFile,
        uiIndex, pcSequenceName);

    if (!spSequence)
    {
        NiOutputDebugString(
            "Error adding sequence: Couldn't load sequence from file.\n");
        return false;
    }
    
    if (pcSequenceName)
        spSequence->SetName(pcSequenceName);

    return Add(spSequence);
}
//---------------------------------------------------------------------------
bool NiKeyframeManager::Add(NiSequence* pkSequence)
{
    const char* pcName = pkSequence->GetName();
    m_kMap.SetAt(pcName, pkSequence);
    return true;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
NiObject* NiKeyframeManager::CreateObject()
{
    return new NiKeyframeManager;
}
//---------------------------------------------------------------------------
void NiKeyframeManager::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 3))
    {
        // Handle loading old files here.

        unsigned int uiNumSequences;
        NiStreamLoadBinary(kStream, uiNumSequences);

        while (uiNumSequences--)
        {
            NiBool bSaveURL;
            NiStreamLoadBinary(kStream, bSaveURL);

            char* pcName = NULL;
            kStream.LoadCString(pcName);

            if (bSaveURL)
            {
                char* pcFileName = 0;
                kStream.LoadCString(pcFileName);

                unsigned int uiFileNum;
                NiStreamLoadBinary(kStream, uiFileNum);

                bool bSuccess = Add(pcFileName, pcName, uiFileNum);
                assert(bSuccess);
                delete[] pcFileName;
                delete[] pcName;
            }
            else
            {
                ms_pkLinkRecord = new LinkRecord;

                ms_pkLinkRecord->m_kSequenceNames.Add(pcName);

                unsigned int uiTextKeyReference;
                NiStreamLoadBinary(kStream, uiTextKeyReference);
                ms_pkLinkRecord->m_kTextKeyReferences.Add(uiTextKeyReference);

                kStream.ReadLinkID();   // TextKeys

                unsigned int uiNumKeys;
                NiStreamLoadBinary(kStream, uiNumKeys);
                ms_pkLinkRecord->m_kNumSequenceKeys.Add(uiNumKeys);

                while (uiNumKeys--)
                {
                    char* pcKeyName = 0;
                    kStream.LoadCString(pcKeyName);
                    ms_pkLinkRecord->m_kObjectName.Add(pcKeyName);

                    kStream.ReadLinkID();   // m_kCtrl
                }
            }
        }

        return;
    }
    
    unsigned int uiNumLinkIDs = 0;

    unsigned int uiNumSequences;
    NiStreamLoadBinary(kStream, uiNumSequences);
    while (uiNumSequences--)
    {
        NiBool bSaveURL;
        NiStreamLoadBinary(kStream, bSaveURL);
        if (bSaveURL)
        {
            char* pcName = NULL;
            kStream.LoadCString(pcName);

            char* pcFileName = NULL;
            kStream.LoadCString(pcFileName);

            unsigned int uiFileNum;
            NiStreamLoadBinary(kStream, uiFileNum);

            bool bSuccess = Add(pcFileName, pcName, uiFileNum);
            assert(bSuccess);
            delete[] pcName;
            delete[] pcFileName;
        }
        else
        {
            kStream.ReadLinkID();
            uiNumLinkIDs++;
        }
    }
    kStream.SetNumberOfLinkIDs(uiNumLinkIDs);

}
//---------------------------------------------------------------------------
void NiKeyframeManager::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);
    
    unsigned int ui;

    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 3))
    {
        // Handle linking old files here.

        unsigned int uiNumSequences =
            ms_pkLinkRecord->m_kNumSequenceKeys.GetSize();
        unsigned int uj;
        for (ui = 0, uj = 0; ui < uiNumSequences; ui++)
        {
            char* pcName = ms_pkLinkRecord->m_kSequenceNames.GetAt(ui);
            NiSequence* pkSequence = new NiSequence(pcName, 12, 12);
            delete[] pcName;

            pkSequence->SetTextKeyReference(
                ms_pkLinkRecord->m_kTextKeyReferences.GetAt(ui));

            NiTextKeyExtraData* pkTextKeys = (NiTextKeyExtraData*)
                kStream.GetObjectFromLinkID();
            pkSequence->SetTextKeys(pkTextKeys);

            unsigned int uiNumKeys =
                ms_pkLinkRecord->m_kNumSequenceKeys.GetAt(ui);
            while (uiNumKeys--)
            {
                char* pcKeyName = ms_pkLinkRecord->m_kObjectName.GetAt(uj++);
                NiTransformController* pkKFController =
                    (NiTransformController*) kStream.GetObjectFromLinkID();
                pkSequence->AddNameControllerPair(pcKeyName, pkKFController);
                delete[] pcKeyName;
            }
            bool bSuccess = Add(pkSequence);
            assert(bSuccess);
        }
        delete ms_pkLinkRecord;
        ms_pkLinkRecord = 0;
    }
    else
    {
        unsigned int uiSize = kStream.GetNumberOfLinkIDs();
        for (ui = 0; ui < uiSize; ui++)
        {
            NiSequence* pkSequence =
                (NiSequence*) kStream.GetObjectFromLinkID();
            bool bSuccess = Add(pkSequence);
            assert(bSuccess);
        }
    }
}
//---------------------------------------------------------------------------
bool NiKeyframeManager::RegisterStreamables(NiStream& kStream)
{
    assert(!"This object should never be streamed to disk.");
    return NiTimeController::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiKeyframeManager::SaveBinary(NiStream& kStream)
{
    assert(!"This object should never be streamed to disk.");
    NiTimeController::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
bool NiKeyframeManager::IsEqual(NiObject* pkObject)
{
    return NiTimeController::IsEqual(pkObject);
}
//---------------------------------------------------------------------------
