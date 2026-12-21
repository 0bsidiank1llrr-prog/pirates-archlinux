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

#include "NiObjectNET.h"
#include "NiCloningProcess.h"
#include "NiVertWeightsExtraData.h"
#include <NiSystem.h>

NiImplementRTTI(NiObjectNET, NiObject);

NiObjectNET::CopyType NiObjectNET::ms_eCopyType = NiObjectNET::COPY_NONE;
char NiObjectNET::ms_cAppendCharacter = '$';

//---------------------------------------------------------------------------
NiObjectNET::NiObjectNET()
{
    m_pcName = 0;

    m_ppkExtra = NULL;
    m_uiExtraDataSize = m_uiMaxSize = 0;
}
//---------------------------------------------------------------------------
NiObjectNET::~NiObjectNET()
{
    delete[] m_pcName;
    RemoveAllExtraData();
}

//---------------------------------------------------------------------------
// cloning
//---------------------------------------------------------------------------
void NiObjectNET::CopyMembers(NiObjectNET* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    // copy object names
    if (kCloning.m_eCopyType == COPY_EXACT)
    {
        pkDest->SetName(GetName());
    }
    else if (kCloning.m_eCopyType == COPY_UNIQUE)
    {
        if (GetName())
        {
            int iQuantity = strlen(GetName()) + 2;
            char* pcNamePlus = new char[iQuantity];
            assert(pcNamePlus);
            strcpy(pcNamePlus, GetName());
            pcNamePlus[iQuantity - 2] = kCloning.m_cAppendChar;
            pcNamePlus[iQuantity - 1] = 0;
            pkDest->SetName(pcNamePlus);
            delete[] pcNamePlus;
        }
    }

    // clone extra data
    for (unsigned int i = 0; i < m_uiExtraDataSize; i++)
    {
        NiExtraData* pkExtra = GetExtraDataAt(i);

        if (pkExtra->IsCloneable())
        {   
            NiExtraData* pkNewExtra = (NiExtraData*)(pkExtra->CreateClone(
                kCloning));
            pkDest->AddExtraData(pkNewExtra);
        }
    }

    // clone time controllers
    if (m_spControllers)
    {
        // The TimeController's CreateClone call will clone the entire list
        pkDest->SetControllers(
            (NiTimeController*) m_spControllers->CreateClone(kCloning));
    }
}
//---------------------------------------------------------------------------
void NiObjectNET::ProcessClone(NiCloningProcess& kCloning)
{
    NiObject::ProcessClone(kCloning);

    // call process clone on the extra data
    for (unsigned int i = 0; i < m_uiExtraDataSize; i++)
    {
        NiExtraData* pkExtra = GetExtraDataAt(i);
        pkExtra->ProcessClone(kCloning);
    }

    // call process clone on the time controllers.
    if (m_spControllers)
    {
        m_spControllers->ProcessClone(kCloning);
    }
}

//---------------------------------------------------------------------------
// names
//---------------------------------------------------------------------------
void NiObjectNET::SetName(const char* pcName)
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
// Extra Data - INTERNAL use.
//---------------------------------------------------------------------------
void NiObjectNET::DeleteExtraData(unsigned int uiExtraDataIndex)
{
    if (uiExtraDataIndex >= m_uiExtraDataSize)  // Sanity check.
    {
        return;
    }

    if (m_ppkExtra[uiExtraDataIndex])
    {
        m_ppkExtra[uiExtraDataIndex]->DecRefCount();
    }

    // Shuffle downward.
    for (unsigned int i = uiExtraDataIndex; i < (m_uiExtraDataSize - 1); i++)
    {
        m_ppkExtra[i] = m_ppkExtra[i + 1];
    }

    m_uiExtraDataSize--;
    m_ppkExtra[m_uiExtraDataSize] = NULL;
}
//---------------------------------------------------------------------------

// Bias toward fast retrieval time (binary search) at the expense of insertion
//    time performance.

bool NiObjectNET::InsertExtraData(NiExtraData* pkExtra)
{
    if (!pkExtra)
    {
        return false;
    }

    pkExtra->IncRefCount();

    if (m_uiMaxSize < 1)
    {
        m_uiExtraDataSize = m_uiMaxSize = 1;
        m_ppkExtra = new NiExtraData*[m_uiMaxSize];
        m_ppkExtra[0] = pkExtra;
        return true;
    }
    else if (m_uiExtraDataSize == m_uiMaxSize) // Array is full. Increase size.
    {
        m_uiMaxSize = (m_uiMaxSize * 2) + 1; // Balance memory fragmentation
                                             //    with storage efficiency.
        NiExtraData** ppkNewExtra = new NiExtraData*[m_uiMaxSize];

        memcpy(ppkNewExtra, m_ppkExtra, m_uiExtraDataSize *
            sizeof(NiExtraData*));

        delete[] m_ppkExtra;
        m_ppkExtra = ppkNewExtra;
    }

    unsigned int i;

    m_ppkExtra[m_uiExtraDataSize] = pkExtra;    // Insert new entry.
    m_uiExtraDataSize++;

    for (i = m_uiExtraDataSize; i < m_uiMaxSize; i++)
    {
        m_ppkExtra[i] = NULL;
    }

    for (i = (m_uiExtraDataSize - 1); i > 0; i--)   // Sort.
    {
        int iCompare = strcmp(m_ppkExtra[i - 1]->GetName(),
            m_ppkExtra[i]->GetName());

        if (iCompare == 0)  // Equal keys are a problem.  Reset.
        {
            NiOutputDebugString(
                "Error:  unsuccessful attempt to insert ExtraData with ");
            NiOutputDebugString(
                "same key (name) for same object.\n");

            DeleteExtraData(i);

            return false;
        }
        else if (iCompare > 0)  // Previous key is greater.  Swap.
        {
            NiExtraData* pkTmpED = m_ppkExtra[i - 1];
            m_ppkExtra[i - 1] = m_ppkExtra[i];
            m_ppkExtra[i] = pkTmpED;
        }
        else    // Array is sorted.  Discontinue processing.
        {
            break;
        }
    }

    return true;
}

//---------------------------------------------------------------------------
// Extra Data.
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Pre-allocate ExtraData array to a particular size when the size is known.
bool NiObjectNET::SetExtraDataSize(unsigned int uiSize)
{
    if (uiSize == 0)
    {
        return false;
    }

    assert(uiSize < 1000);

    if (m_uiMaxSize == 0)
    {
        m_uiMaxSize = uiSize;
        m_ppkExtra = new NiExtraData*[m_uiMaxSize];

        m_uiExtraDataSize = 0;  // Force current count to zero.
    }
    else
    {
        m_uiMaxSize = uiSize;

        NiExtraData** ppkNewExtra = new NiExtraData*[m_uiMaxSize];

        memcpy(ppkNewExtra, m_ppkExtra, m_uiExtraDataSize *
            sizeof(NiExtraData*));

        delete[] m_ppkExtra;
        m_ppkExtra = ppkNewExtra;
    }

    return true;
}
//---------------------------------------------------------------------------
bool NiObjectNET::AddExtraData(const char* pcKey, NiExtraData* pkExtra)
{
    if (!pcKey)
    {
        NiOutputDebugString(
                "Error:  Attempt to add ExtraData with null name.");
        return false;
    }

    if (!pkExtra)
    {
        NiOutputDebugString("Error:  Attempt to add null ExtraData.");
        return false;
    }
    
    if (!pkExtra->GetName())
    {
        pkExtra->SetName(pcKey);
    }
    else if (strcmp(pcKey, pkExtra->GetName()) != 0)
    {
        NiOutputDebugString(
            "Error:  Conflict between ExtraData key and ExtraData name");
        return false;
    }

    return InsertExtraData(pkExtra);
}
//---------------------------------------------------------------------------
bool NiObjectNET::AddExtraData(NiExtraData* pkExtra)
{
    if (!pkExtra)
    {
        NiOutputDebugString("Error:  Attempt to add null ExtraData.");
        return false;
    }
    
    if (!pkExtra->GetName())
    {
        // Generate a name.  It will be of the form "Ni<type>ED<seq#>", e.g.,
        //    NiBooleanED1, NiEnumED9, NiIntegerED17, etc., based on the
        //    RTTI name.  The 2-digit suffix is used only to guarantee
        //    uniqueness.
        const char* pcRTTI = pkExtra->GetRTTI()->GetName();

        if (pcRTTI && (strlen(pcRTTI) > 0))
        {
            assert(m_uiExtraDataSize < 1000);
            char pcSuffix[6];
            sprintf(pcSuffix, "ED%03d", m_uiExtraDataSize);

            const char* pcSubstr = strstr(pcRTTI, "ExtraData");
            unsigned int uiStrLength = 0;
            if (pcSubstr > pcRTTI)
                uiStrLength = pcSubstr - pcRTTI;

            char* pcGeneratedKey = new char[uiStrLength+strlen(pcSuffix)+1];

            strncpy(pcGeneratedKey, pcRTTI, uiStrLength);
            pcGeneratedKey[uiStrLength] = '\0';
            strcat(pcGeneratedKey, pcSuffix);

            pkExtra->SetName(pcGeneratedKey);

            delete[] pcGeneratedKey;
        }
        else
        {
            assert(0);
        }
    }

    return InsertExtraData(pkExtra);
}
//---------------------------------------------------------------------------

// Bias toward fast retrieval time (binary search) at the expense of insertion
//    time performance.
// This binary search has an average of:
//    2.4 string comparisons for 7 entries, and
//    3.3 string comparisons for 15 entries.

NiExtraData* NiObjectNET::GetExtraData(const char* pcKey) const
{
    int iBottom = 0;
    int iTop = (int) m_uiExtraDataSize - 1;
    int iMiddle = 0;

    if (!pcKey)
    {
        NiOutputDebugString(
            "Error:  Attempt to retrieve ExtraData with null name.");
        return NULL;
    }

    while (iBottom <= iTop)
    {
        iMiddle = (iTop + iBottom) >> 1; // Average to get the middle.

        int iCompare = strcmp(pcKey, m_ppkExtra[iMiddle]->GetName());

        if (iCompare == 0)  // Equal keys.  Return found extra data.
        {
            return m_ppkExtra[iMiddle];
        }
        else if (iCompare > 0)  // Search key is > "middle" key.
        {
            iBottom = iMiddle + 1;
        }
        else    // Search key is < "middle" key.
        {
            iTop = iMiddle - 1;
        }
    }

    return NULL;    // Couldn't find Extra Data for the given search key.
}
//---------------------------------------------------------------------------
bool NiObjectNET::RemoveExtraData(const char* pcKey)
{
    int iBottom = 0;
    int iTop = m_uiExtraDataSize - 1;
    int iMiddle = 0;

    if (!pcKey)
    {
        NiOutputDebugString(
            "Error:  Attempt to remove ExtraData using a null name.");
        return false;
    }

    while (iBottom <= iTop)
    {
        iMiddle = (iTop + iBottom) >> 1; // Average to get the middle.

        int iCompare = strcmp(pcKey, m_ppkExtra[iMiddle]->GetName());

        if (iCompare == 0)  // Equal keys.  Return found extra data.
        {
            DeleteExtraData(iMiddle);

            return true;
        }
        else if (iCompare > 0)  // Search key is > "middle" key.
        {
            iBottom = iMiddle + 1;
        }
        else    // Search key is < "middle" key.
        {
            iTop = iMiddle - 1;
        }
    }

    return false;    // Couldn't find Extra Data for the given search key.
}
//---------------------------------------------------------------------------
bool NiObjectNET::RemoveExtraDataAt(unsigned int uiExtraDataIndex)
{
    if (uiExtraDataIndex < m_uiExtraDataSize)
    {
        DeleteExtraData(uiExtraDataIndex);

        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
void NiObjectNET::RemoveAllExtraData()
{
    // Remove from end of list, to preserve validity of index for remaining
    //    entries.
    for (int i = (((int) m_uiExtraDataSize) - 1); i >= 0; i--)
    {
        DeleteExtraData((unsigned int) i);
    }

    delete[] m_ppkExtra;
    m_ppkExtra = NULL;
    m_uiExtraDataSize = m_uiMaxSize = 0;
}

//---------------------------------------------------------------------------
// time controllers
//---------------------------------------------------------------------------
void NiObjectNET::PrependController(NiTimeController* pkControl)
{
    // add controller to front of list
    assert(pkControl);

    if (pkControl)
    {
        pkControl->SetNext(m_spControllers);
        m_spControllers = pkControl;
    }
}
//---------------------------------------------------------------------------
void NiObjectNET::SetControllers(NiTimeController* pkControl)
{
#ifdef _DEBUG
    if (m_spControllers)
    {
        if (m_spControllers->GetRefCount() == 1)
        {
            NiOutputDebugString("WARNING.  SetControllers destroying list.\n");
        }
    }
#endif
    m_spControllers = pkControl;
}
//---------------------------------------------------------------------------
void NiObjectNET::RemoveController(NiTimeController* pkControl)
{
#ifdef _DEBUG
    static char s_pcWarning[] =
        "WARNING.  RemoveController is destroying a controller.\n";
#endif

    if (pkControl && m_spControllers)
    {
        if (m_spControllers == pkControl)
        {
            // control object at beginning of list, strip it off
            NiTimeControllerPtr spSave = pkControl;  // prevent early delete
            m_spControllers = pkControl->GetNext();
            pkControl->SetNext(NULL);

#ifdef _DEBUG
            // At this point if the reference count on pControl is 1, when
            // this function returns, spSave will destruct and decrement the
            // reference count on pControl to 0, causing it to be deleted.
            if (pkControl->GetRefCount() == 1)
                NiOutputDebugString(s_pcWarning);
#endif
        }
        else
        {
            // search for control object
            NiTimeController* pkPrev = m_spControllers;
            NiTimeController* pkCurr = pkPrev->GetNext();
            while (pkCurr && pkCurr != pkControl)
            {
                pkPrev = pkCurr;
                pkCurr = pkCurr->GetNext();
            }
            if (pkCurr)
            {
                // found the control, remove it
                NiTimeControllerPtr spSave = pkControl;
                pkPrev->SetNext(pkControl->GetNext());
                pkControl->SetNext(NULL);

#ifdef _DEBUG
                // At this point if the reference count on pControl is 1,
                // when this function returns, spSave will destruct and
                // decrement the reference count on pControl to 0, causing
                // it to be deleted.
                if (pkControl->GetRefCount() == 1)
                    NiOutputDebugString(s_pcWarning);
#endif
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiObjectNET::RemoveAllControllers()
{
    m_spControllers = NULL;
}
//---------------------------------------------------------------------------
NiTimeController* NiObjectNET::GetController(const NiRTTI* pkRTTI) const
{
    NiTimeController* pkCtrl;
    
    for (pkCtrl = m_spControllers; pkCtrl != NULL; pkCtrl = pkCtrl->GetNext())
    {
        if (pkCtrl->IsKindOf(pkRTTI))
        {
            return pkCtrl;
        }
    }

    return NULL;
}

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiObjectNET::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    kStream.LoadCString(m_pcName);

    if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 11))
    {
        kStream.ReadLinkID();   // Former m_spExtra, now stored in m_ppkExtra;
                                //    PostLink to resolve.
    }
    else
    {
        // Read ExtraData pointers.
        kStream.ReadMultipleLinkIDs();  // m_ppkExtra
    }

    kStream.ReadLinkID();   // m_spControllers
}
//---------------------------------------------------------------------------
void NiObjectNET::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
    
    if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 11))
    {
        // Get old style ExtraData linked list head (m_spExtra) from link ID,
        //    but store it (temporarily) in m_ppkExtra.
        m_ppkExtra = (NiExtraData**)(kStream.GetObjectFromLinkID());
    }
    else
    {
        // Link ExtraData pointers.
        unsigned int uiSize = kStream.GetNumberOfLinkIDs();
        SetExtraDataSize(uiSize);   // Preallocate exact size needed.

        for (unsigned int i = 0; i < uiSize; i++)
        {
            NiExtraData* pkNewExtra = 
                (NiExtraData*) (kStream.GetObjectFromLinkID());
            AddExtraData(pkNewExtra);
        }
    }

    m_spControllers = (NiTimeController*) kStream.GetObjectFromLinkID();
}
//---------------------------------------------------------------------------
bool NiObjectNET::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
    {
        return false;
    }

    // Register ExtraData.
    for (unsigned int i = 0; i < m_uiExtraDataSize; i++)
    {
        NiExtraData* pkExtra = m_ppkExtra[i];
        if (pkExtra && pkExtra->IsStreamable())
        {
            pkExtra->RegisterStreamables(kStream);
        }
    }

    if (m_spControllers)
    {
        m_spControllers->RegisterStreamables(kStream);
    }

    return true;
}
//---------------------------------------------------------------------------
void NiObjectNET::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    kStream.SaveCString(m_pcName);

    // Save ExtraData. The extra data size streamed may not be the same as
    // what exists in memory if some of the extra data is not streamable.
    unsigned int uiExtraDataSize = 0;
    for (unsigned int i = 0; i < m_uiExtraDataSize; i++)
    {
        NiExtraData* pkExtra = m_ppkExtra[i];
        if (pkExtra->IsStreamable())
            ++uiExtraDataSize;
    }
    NiStreamSaveBinary(kStream, uiExtraDataSize);

    for (unsigned int j = 0; j < m_uiExtraDataSize; j++)
    {
        NiExtraData* pkExtra = m_ppkExtra[j];
        if (pkExtra->IsStreamable())
            kStream.SaveLinkID(pkExtra);
    }

    // Ensure we save LinkID only for streamable NiTimeControllers
    NiTimeController* pkController = m_spControllers;
    while (pkController && !pkController->IsStreamable())
        pkController = pkController->GetNext();
    kStream.SaveLinkID(pkController);
}
//---------------------------------------------------------------------------
void NiObjectNET::PostLinkObject(NiStream& kStream)
{
    NiObject::PostLinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 11))
    {
        // Traverse the old style ExtraData linked list, clear the Name
        //    pointer, and add each ExtraData entry to the new style array.
        if (m_ppkExtra)
        {
            NiExtraData* pkExtra = (NiExtraData*)(m_ppkExtra);
            m_ppkExtra = NULL;

            NiExtraData* pkNextExtra = NULL;
 
            for (/**/; pkExtra; pkExtra = pkNextExtra)
            {
                pkNextExtra = (NiExtraData*)(pkExtra->GetName());
                pkExtra->ClearName();

                AddExtraData(pkExtra);
            }
        }
    }

    // Remove instances of deprecated NiVertWeightsExtraData class since they
    //    are no longer supported.  The NiVertWeightsExtraData class persists
    //    merely for successful streaming of legacy Nif files.
    for (int i = 0; (unsigned int)i < GetExtraDataSize(); i++)
    {
        NiExtraData* pkExtraData = GetExtraDataAt(i);
        if (NiIsExactKindOf(NiVertWeightsExtraData, pkExtraData))
        {
            RemoveExtraDataAt(i);
            i = -1;  //Reset to -1 since the loop increment will make it zero.
        }
    }
}
//---------------------------------------------------------------------------
bool NiObjectNET::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiObjectNET* pkNET = (NiObjectNET*) pkObject;

    // test for name equality
    if ((m_pcName && !pkNET->m_pcName) || (!m_pcName && pkNET->m_pcName))
    {
        return false;
    }
    
    if (m_pcName)
    {
        if (strcmp(m_pcName, pkNET->m_pcName) != 0)
            return false;
    }

    // test for extra data equality
    if (m_uiExtraDataSize != pkNET->GetExtraDataSize())
    {
        return false;
    }
    for (unsigned int i = 0; i < m_uiExtraDataSize; i++)
    {
        if (!GetExtraDataAt(i)->IsEqual(pkNET->GetExtraDataAt(i)))
        {
            return false;
        }
    }

    // test for controller equality
    NiTimeController* pkControl0 = m_spControllers;
    NiTimeController* pkControl1 = pkNET->m_spControllers;
    
    unsigned int uiControlCount0 = pkControl0 ? pkControl0->ItemsInList() : 0;
    unsigned int uiControlCount1 = pkControl1 ? pkControl1->ItemsInList() : 0;
    if (uiControlCount0 != uiControlCount1)
        return false;
    
    while (pkControl0 && pkControl1)
    {
        if (!pkControl0->IsEqual(pkControl1))
            return false;
        
        pkControl0 = pkControl0->GetNext();
        pkControl1 = pkControl1->GetNext();
    }

    return true;
}
//---------------------------------------------------------------------------
void NiObjectNET::GetViewerStrings(NiTArray<char*>* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiObjectNET::m_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_pcName",m_pcName));

    for (unsigned int i = 0; i < m_uiExtraDataSize; i++)
    {
        GetExtraDataAt(i)->GetViewerStrings(pkStrings);
    }

    if (m_spControllers)
    {
        NiTimeController* pkControl = m_spControllers;
        for (/**/; pkControl; pkControl = pkControl->GetNext())
            pkControl->GetViewerStrings(pkStrings);
    }
}
//---------------------------------------------------------------------------
