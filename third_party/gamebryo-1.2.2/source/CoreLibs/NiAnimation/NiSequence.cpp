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

#include "NiSequence.h"
#include "NiSequenceStreamHelper.h"
#include <NiStringExtraData.h>

NiImplementRTTI(NiSequence, NiObject);

//---------------------------------------------------------------------------
NiSequence::NiSequence(const char* pcName, unsigned int uiInitSize,
    unsigned int uiGrowBy)
{
    if (pcName)
    {
        m_pcName = new char[strlen(pcName) + 1];
        strcpy(m_pcName, pcName);
    }
    else
    {
        m_pcName = NULL;
    }
    m_kObjectName.SetSize(uiInitSize);
    m_kObjectName.SetGrowBy(uiGrowBy);
    m_kCtrl.SetSize(uiInitSize);
    m_kCtrl.SetGrowBy(uiGrowBy);
    m_spTextKeys = 0;
    m_uiTextKeyReference = 0;
}
//---------------------------------------------------------------------------
NiSequence::~NiSequence()
{
    delete[] m_pcName;
    for (unsigned int i = 0; i < m_kCtrl.GetSize(); i++)
    {
        // There should be same number of items in m_kCtrl and m_kObjectName.
        m_kCtrl.RemoveAt(i) = 0;
        delete[] m_kObjectName.RemoveAt(i);
    }
}
//---------------------------------------------------------------------------
NiSequencePtr NiSequence::CreateFromKFFile(const char* pcSequenceFile,
    unsigned int uiIndex, const char* pcSequenceName)
{
    NiStream kStream;
    if (!kStream.Load(pcSequenceFile))
    {
        NiOutputDebugString("CreateFromKFFile Error: Unable to open KF "
            "file.\n");
        return NULL;
    }

    return CreateFromKFFile(kStream, uiIndex, pcSequenceName);    
}
//---------------------------------------------------------------------------
NiSequencePtr NiSequence::CreateFromKFFile(const NiStream& kStream,
    unsigned int uiIndex, const char* pcSequenceName)
{
    NiSequencePtr spSequence = 0;
    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 3))
    {
        spSequence = ConvertSequence(kStream, uiIndex, pcSequenceName);
    }
    else
    {
        if (uiIndex >= kStream.GetObjectCount())
        {
            NiOutputDebugString("CreateFromKFFile Error: The specified index "
                "is greater than the number of objects in the KF file.\n");
            return NULL;
        }
        spSequence = NiDynamicCast(NiSequence, kStream.GetObjectAt(uiIndex));
    }

    if (!spSequence)
    {
        NiOutputDebugString("CreateFromKFFile Error: Cannot load sequence "
            "from KF file.");
        return NULL;
    }

    if (pcSequenceName)
        spSequence->SetName(pcSequenceName);

    return spSequence;
}
//---------------------------------------------------------------------------
NiSequence* NiSequence::ConvertSequence(const NiStream& kStream,
    unsigned int uiIndex, const char* pcSequenceName)
{
    // NOTICE: This function should only be called on KF files with a file
    // version less than 4.1.0.3. It will return a null pointer if called on
    // a KF file with version 4.1.0.3 or greater. It is provided only for
    // backwards compatibility. New KF files should be loaded with NiStream
    // objects, and the NiSequence objects obtained directly from the stream.

    if (kStream.GetFileVersion() >= NiStream::GetVersion(4, 1, 0, 3))
    {
        NiOutputDebugString("ConvertSequence Error: ConvertSequence can only "
            "be called on KF files with versions less than 4.1.0.3.\n");
        return NULL;
    }

    // File exists, animation data kept in NiSequenceStreamHelper container

    // Check validity of uiIndex.
    if (uiIndex >= kStream.GetObjectCount())
    {
        NiOutputDebugString("ConvertSequence Error: The specified index is "
            "greater than the number of objects in the KF file.\n");
        return NULL;
    }

    // Get NiSequenceStreamHelper object.
    NiSequenceStreamHelper* pkContainer = NiDynamicCast(
        NiSequenceStreamHelper, kStream.GetObjectAt(uiIndex));
    if (!pkContainer)
    {
        NiOutputDebugString("ConvertSequence Error: The KF file is not "
            "valid.\n");
        return NULL;
    }

    // Create the new Sequence 
    if (!pcSequenceName)
        pcSequenceName = pkContainer->GetName();
    NiSequence* pkSequence = new NiSequence(pcSequenceName, 12, 12);

    // For now, this value is not stored in .kf files - assume it is 0.
    pkSequence->SetTextKeyReference(0);

    // Each NiSequenceStreamHelper object has exactly one NiTextKeyExtraData.
    //    Find it, set it in the NiSequence object, and remove it from the
    //    ExtraData.
    unsigned int i;
    for (i=0; i < pkContainer->GetExtraDataSize(); i++)
    {
        NiExtraData* pkExtra = pkContainer->GetExtraDataAt(i);

        NiTextKeyExtraData* pkTextKeys
                = NiDynamicCast(NiTextKeyExtraData, pkExtra);
        if (pkTextKeys)
        {
            pkSequence->SetTextKeys(pkTextKeys);
            if (!pkContainer->RemoveExtraDataAt(i))
            {
                NiOutputDebugString("Error:  Unsuccessful attempt to "
                        "remove extra data.\n");
            }

            break;
        }
    }

    NiStringExtraData* pkStringData = NULL;
    NiTransformController* pkController = NULL;
    NiTimeControllerPtr spTimeController = pkContainer->GetControllers();

    for (i=0; i < pkContainer->GetExtraDataSize(); i++)
    {
        NiExtraData* pkExtra = pkContainer->GetExtraDataAt(i);

        pkStringData = NiDynamicCast(NiStringExtraData, pkExtra);
        pkController = NiDynamicCast(NiTransformController, spTimeController);
        // assuming same number of names as there are controllers
        assert (pkStringData);
        assert (pkController);

        // Add the name and controller to the sequence
        pkSequence->AddNameControllerPair(pkStringData->GetValue(),
                pkController);

        NiTimeControllerPtr spNextTimeController =
                spTimeController->GetNext();
        spTimeController->SetNext(0);
        spTimeController = spNextTimeController;
    }

    pkContainer->RemoveAllExtraData();

    return pkSequence;
}
//---------------------------------------------------------------------------
unsigned int NiSequence::AddNameControllerPair(const char* pcName,
    NiTransformController* pkController)
{
    unsigned int uiIndex = m_kObjectName.GetSize();
    
    char* pcStoredName = new char[strlen(pcName) + 1];
    strcpy(pcStoredName, pcName);

    m_kObjectName.SetAtGrow(uiIndex, pcStoredName);
    m_kCtrl.SetAtGrow(uiIndex, pkController);

    return uiIndex;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Streaming
//---------------------------------------------------------------------------
bool NiSequence::RegisterStreamables(NiStream& kStream)
{
    assert(!"This object should never be streamed to disk.");
    return NiObject::RegisterStreamables(kStream);
}
//---------------------------------------------------------------------------
void NiSequence::SaveBinary(NiStream& kStream)
{
    assert(!"This object should never be streamed to disk.");
    NiObject::SaveBinary(kStream);
}
//---------------------------------------------------------------------------
NiObject* NiSequence::CreateObject()
{
    return new NiSequence(NULL, 12, 12);
}
//---------------------------------------------------------------------------
void NiSequence::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    m_pcName = NULL;
    kStream.LoadCString(m_pcName);
    NiStreamLoadBinary(kStream, m_uiTextKeyReference);
    kStream.ReadLinkID();   // m_spTextKeys

    unsigned int uiNumKeys;
    NiStreamLoadBinary(kStream, uiNumKeys);
    m_kObjectName.SetSize(uiNumKeys);

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        char* pcKeyName = NULL;
        kStream.LoadCString(pcKeyName);

        m_kObjectName.SetAt(ui, pcKeyName);

        kStream.ReadLinkID();   // m_kCtrl[ui]
    }
}
//---------------------------------------------------------------------------
void NiSequence::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
    
    m_spTextKeys = (NiTextKeyExtraData*) kStream.GetObjectFromLinkID();

    unsigned int uiSize = m_kObjectName.GetSize();
    m_kCtrl.SetSize(uiSize);
    for (unsigned int ui = 0; ui < uiSize; ui++)
    {
        m_kCtrl.SetAt(ui, 
            (NiTransformController*) kStream.GetObjectFromLinkID());
    }
}
//---------------------------------------------------------------------------
bool NiSequence::IsEqual(NiObject* pkObject)
{
    return NiObject::IsEqual(pkObject);
}
//---------------------------------------------------------------------------
