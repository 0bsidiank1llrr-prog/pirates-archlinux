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

#ifdef NIPROFILE
#include "NiProfile.h"

#include "NiNode.h"
#include <NiSystem.h>

//---------------------------------------------------------------------------
void NiProfile::WriteAllStatisticsToLog(NiAVObject* pkObject)
{
    DisplayProfileHeader();
    DisplayProfileStatsRecursive(pkObject);
}
//---------------------------------------------------------------------------
void NiProfile::DisplaySortedUpdateDownTime(NiAVObject* pkObject)
{
    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedUpdateDownTime---------------\n");

    // create list of objects in scene graph sorted by number of
    // update calls
    NiSortedObjectList kObjectList;

    InsertObjectSorted(pkObject, kObjectList, 
        &NiAVObject::GetUpdateDownTime);

    DisplayProfileHeader();

    // display the list
    NiTListIterator kIter = kObjectList.GetHeadPos();
    while (kIter)
    {
        DisplayProfileStats(kObjectList.GetNext(kIter));
    }

    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedUpdateDownTime---------------\n");
}
//---------------------------------------------------------------------------
void NiProfile::DisplaySortedUpdateDownTimeCalls(NiAVObject* pkObject)
{
    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedUpdateDownTimeCalls----------\n");

    // create list of objects in scene graph sorted by number of
    // update calls
    NiSortedObjectList kObjectList;

    InsertObjectSorted(pkObject, kObjectList, 
        &NiAVObject::GetUpdateDownTimeCalls);

    DisplayProfileHeader();

    // display the list
    NiTListIterator kIter = kObjectList.GetHeadPos();
    while (kIter)
    {
        DisplayProfileStats(kObjectList.GetNext(kIter));
    }

    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedUpdateDownTimeCalls----------\n");
}
//---------------------------------------------------------------------------
void NiProfile::DisplaySortedUpdateDownTimeNoChildren(NiAVObject* pkObject)
{
    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedUpdateDownTimeNoChildren-----\n");

    // create list of objects in scene graph sorted by number of
    // update calls
    NiSortedObjectList kObjectList;

    DisplayProfileHeader();

    InsertObjectSorted(pkObject, kObjectList, 
        &NiAVObject::GetUpdateDownTimeNoChildren);

    // display the list
    NiTListIterator kIter = kObjectList.GetHeadPos();
    while (kIter)
    {
        DisplayProfileStats(kObjectList.GetNext(kIter));
    }

    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedUpdateDownTimeNoChildren-----\n");
}
//---------------------------------------------------------------------------
void NiProfile::DisplaySortedUpdateDownTimeCallsNoChildren(
    NiAVObject* pkObject)
{
    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedUpdateDownTimeCallsNoChildren\n");

    // create list of objects in scene graph sorted by number of
    // update calls
    NiSortedObjectList kObjectList;

    InsertObjectSorted(pkObject, kObjectList, 
        &NiAVObject::GetUpdateDownTimeCallsNoChildren);

    DisplayProfileHeader();

    // display the list
    NiTListIterator kIter = kObjectList.GetHeadPos();
    while (kIter)
    {
        DisplayProfileStats(kObjectList.GetNext(kIter));
    }

    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedUpdateDownTimeCallsNoChildren\n");
}
//---------------------------------------------------------------------------
void NiProfile::DisplaySortedUpdateUpTime(NiAVObject* pkObject)
{
    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedUpdateUpTime-----------------\n");

    // create list of objects in scene graph sorted by number of
    // update calls
    NiSortedObjectList kObjectList;

    InsertObjectSorted(pkObject, kObjectList, 
        &NiAVObject::GetUpdateUpTime);

    DisplayProfileHeader();

    // display the list
    NiTListIterator kIter = kObjectList.GetHeadPos();
    while (kIter)
    {
        DisplayProfileStats(kObjectList.GetNext(kIter));
    }

    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedUpdateUpTime-----------------\n");
}
//---------------------------------------------------------------------------
void NiProfile::DisplaySortedUpdateUpTimeCalls(NiAVObject* pkObject)
{
    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedUpdateUpTimeCalls------------\n");

    // create list of objects in scene graph sorted by number of
    // update calls
    NiSortedObjectList kObjectList;

    InsertObjectSorted(pkObject, kObjectList, 
        &NiAVObject::GetUpdateUpTimeCalls);

    DisplayProfileHeader();

    // display the list
    NiTListIterator kIter = kObjectList.GetHeadPos();
    while (kIter)
    {
        DisplayProfileStats(kObjectList.GetNext(kIter));
    }

    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedUpdateUpTimeCalls------------\n");
}
//---------------------------------------------------------------------------
void NiProfile::DisplaySortedDisplayTime(NiAVObject* pkObject)
{
    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedDisplayTime------------------\n");

    // create list of objects in scene graph sorted by number of
    // update calls
    NiSortedObjectList kObjectList;

    InsertObjectSorted(pkObject, kObjectList, 
        &NiAVObject::GetRenderTime);

    DisplayProfileHeader();

    // display the list
    NiTListIterator kIter = kObjectList.GetHeadPos();
    while (kIter)
    {
        DisplayProfileStats(kObjectList.GetNext(kIter));
    }

    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedRenderTime-------------------\n");
}
//---------------------------------------------------------------------------
void NiProfile::DisplaySortedDisplayTimeCalls(NiAVObject* pkObject)
{
    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedDisplayTimeCalls-------------\n");

    // create list of objects in scene graph sorted by number of
    // update calls
    NiSortedObjectList kObjectList;

    InsertObjectSorted(pkObject, kObjectList, 
        &NiAVObject::GetRenderTimeCalls);

    DisplayProfileHeader();

    // display the list
    NiTListIterator kIter = kObjectList.GetHeadPos();
    while (kIter)
    {
        DisplayProfileStats(kObjectList.GetNext(kIter));
    }

    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedRenderTimeCalls--------------\n");
}
//---------------------------------------------------------------------------
void NiProfile::DisplaySortedDisplayTimeNoChildren(NiAVObject* pkObject)
{
    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedDisplayTimeNoChildren--------\n");

    // create list of objects in scene graph sorted by number of
    // update calls
    NiSortedObjectList kObjectList;

    InsertObjectSorted(pkObject, kObjectList, 
        &NiAVObject::GetRenderTimeNoChildren);

    DisplayProfileHeader();

    // display the list
    NiTListIterator kIter = kObjectList.GetHeadPos();
    while (kIter)
    {
        DisplayProfileStats(kObjectList.GetNext(kIter));
    }

    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedRenderTimeNoChildren---------\n");
}
//---------------------------------------------------------------------------
void NiProfile::DisplaySortedDisplayTimeCallsNoChildren(NiAVObject* pkObject)
{
    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedDisplayTimeCallsNoChildren---\n");

    // create list of objects in scene graph sorted by number of
    // update calls
    NiSortedObjectList kObjectList;

    InsertObjectSorted(pkObject, kObjectList, 
        &NiAVObject::GetRenderTimeCallsNoChildren);

    DisplayProfileHeader();

    // display the list
    NiTListIterator kIter = kObjectList.GetHeadPos();
    while (kIter)
    {
        DisplayProfileStats(kObjectList.GetNext(kIter));
    }

    NILOG(NIMESSAGE_PROFILE_0, 
        "---DisplaySortedRenderTimeCallsNoChildren----\n");
}
//---------------------------------------------------------------------------
void NiProfile::InsertObjectSorted(NiAVObject* pkObject, 
     NiSortedObjectList& kObjectList, NiAVObjectSortKey pfSortKey)
{
    // does not check if the object is already in the list -- 
    // that shouldn't be necessary

    bool bInserted = false;
    
    if ((pkObject->*pfSortKey)() > 0)
    {
        NiTListIterator kIter = kObjectList.GetHeadPos();
        while (kIter)
        {
            NiAVObject* pkCurrent = kObjectList.GetNext(kIter);

            // insert before current object if it was slower
            if ((pkObject->*pfSortKey)() > 
                (pkCurrent->*pfSortKey)() )
            {
                if (kIter)
                {
                    kObjectList.InsertBefore(kObjectList.GetPrevPos(kIter), 
                        pkObject);
                }
                else
                {
                    kObjectList.InsertBefore(kObjectList.GetTailPos(), 
                        pkObject);
                }
                bInserted = true;
                break;
            }
        }
        // fastest so far, add at tail of list
        if (!bInserted)
        {
            kObjectList.AddTail(pkObject);
        }
    }

    // recurse over children
    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
    if (pkNode)
    {
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
            {
                InsertObjectSorted(pkChild, 
                    kObjectList, pfSortKey);
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiProfile::DisplayProfileHeader()
{
    NILOG(NIMESSAGE_PROFILE_0, "%-32s|\t%12s|\t%12s|\t%12s|\t%12s|\t%12s|"
        "\t%12s|\t%12s|\t%12s|\t%12s|\t%12s|\t%12s|\t%12s|\t%12s|\t%12s\n", 
        "Name", "UDCalls","UDTime","UDTimeCalls","UDTNC","UDTCNC","UUCalls",
        "UUTime","UUTC","FRendered","RTime","RTimeCalls","RTNC","RTCNC",
        "FCulled");
}
//---------------------------------------------------------------------------
void NiProfile::DisplayProfileStatsRecursive(NiAVObject* pkObject)
{
    DisplayProfileStats(pkObject);

    // recurse over children
    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
    if (pkNode)
    {
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                DisplayProfileStatsRecursive(pkChild);
        }
    }
}
//---------------------------------------------------------------------------
void NiProfile::DisplayProfileStats(NiAVObject* pkObject)
{
    // formatted for spreadsheet import

    NILOG(NIMESSAGE_PROFILE_0, "%-32s|\t%12u|\t%12u|\t%12u|\t%12u|\t%12u|"
        "\t%12u|\t%12u|\t%12u|\t%12u|\t%12u|\t%12u|\t%12u|\t%12u|\t%12u\n", 
        pkObject->GetName(),
        pkObject->GetUpdateDownCalls(),
        pkObject->GetUpdateDownTime(),
        pkObject->GetUpdateDownTimeCalls(),
        pkObject->GetUpdateDownTimeNoChildren(),
        pkObject->GetUpdateDownTimeCallsNoChildren(),
        pkObject->GetUpdateUpCalls(),
        pkObject->GetUpdateUpTime(),
        pkObject->GetUpdateUpTimeCalls(),
        pkObject->GetFramesRendered(),
        pkObject->GetRenderTime(),
        pkObject->GetRenderTimeCalls(),
        pkObject->GetRenderTimeNoChildren(),
        pkObject->GetRenderTimeCallsNoChildren(),
        pkObject->GetFramesCameraCulled());
}
//---------------------------------------------------------------------------
void NiProfile::ResetCallCounts(NiAVObject* pkObject)
{
    pkObject->ResetUpdateDownCalls();
    pkObject->ResetUpdateUpCalls();
    pkObject->ResetRenderCalls();

    // recurse over children
    NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
    if (pkNode)
    {
        for (unsigned int i = 0; i < pkNode->GetArrayCount(); i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
            {
                ResetCallCounts(pkChild);
            }
        }
    }
}
//---------------------------------------------------------------------------
void NiProfile::TestTimers()
{
    NILOG(NIMESSAGE_PROFILE_0, "Testing timer rollover time...\n");
    float fStartTime = NiGetCurrentTimeInSec();
    unsigned int uiStart = NiGetPerformanceCounter();

    float fCurrentTime = fStartTime;
    fStartTime += 1.0f;
    while (fCurrentTime <= fStartTime)
    {
        // wait
        fCurrentTime = NiGetCurrentTimeInSec();
    }
    unsigned int uiEnd = NiGetPerformanceCounter();
    unsigned int uiTicks;
    unsigned int uiMaxUnsignedInt = ~0u;
    if (uiStart < uiEnd)
    {
        uiTicks = uiEnd - uiStart;
    }
    else
    {
        // rollover actually occured during test
        uiTicks = uiEnd + (uiMaxUnsignedInt - uiStart);
    }
    float fMaxUnsignedInt = (float) uiMaxUnsignedInt;

    float fPredictedRollover = fMaxUnsignedInt / ((float) uiTicks);

    NILOG(NIMESSAGE_PROFILE_0, 
        "Predicted rollover, %.f secs best case, %.f secs average.\n",
        fPredictedRollover, fPredictedRollover * 0.5f);

}
//---------------------------------------------------------------------------

#endif  // #ifdef NIPROFILE
