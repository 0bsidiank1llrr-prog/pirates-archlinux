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
#include "NiSystemPCH.h"

#include "NiLog.h"

#ifndef NI_LOGGER_DISABLE

NiLogBehavior NiLogBehavior::ms_kDefault;
NiMemoryLogBehavior NiMemoryLogBehavior::ms_kMemoryDefault;
NiProfileLogBehavior NiProfileLogBehavior::ms_kProfileDefault;

#if defined(NIPROFILE)
NiLogBehavior* NiLogBehavior::ms_pkSingleton = 
    &NiProfileLogBehavior::ms_kProfileDefault;
#elif defined (NI_USE_MEMORY_MANAGEMENT)
NiLogBehavior* NiLogBehavior::ms_pkSingleton = 
    &NiMemoryLogBehavior::ms_kMemoryDefault;
#else
NiLogBehavior* NiLogBehavior::ms_pkSingleton = &NiLogBehavior::ms_kDefault;
#endif

//---------------------------------------------------------------------------
void NiLogBehavior::Set(NiLogBehavior* pkBehavior)
{
    if (pkBehavior)
        ms_pkSingleton = pkBehavior;
    else
        ms_pkSingleton = &ms_kDefault;
        
}
//---------------------------------------------------------------------------
NiLogBehavior* NiLogBehavior::Get()
{
    return ms_pkSingleton;
}
//---------------------------------------------------------------------------
void NiLogBehavior::Initialize()
{
#ifdef _DEBUG
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_GENERAL_0, true);
#endif
    // all other message types are ignored

}
//---------------------------------------------------------------------------
void NiMemoryLogBehavior::Initialize()
{
    NiLogBehavior::Initialize();

#ifndef NGC
#if defined(_XBOX)
    int iMemoryLogID = NiLogger::OpenLog("D:\\NiMemory.log", 
#else   //#if defined(_XBOX)
    int iMemoryLogID = NiLogger::OpenLog("NiMemory.log", 
#endif  //#if defined(_XBOX)
        NiLogger::OPEN_OVERWRITE, true);

    if (iMemoryLogID >= 0)
    {
        NiLogger::SetOutputToLogFile(NIMESSAGE_MEMORY_0, iMemoryLogID);
        NiLogger::SetOutputToLogFile(NIMESSAGE_MEMORY_1, iMemoryLogID);
        NiLogger::SetOutputToLogFile(NIMESSAGE_MEMORY_2, iMemoryLogID);
        NiLogger::SetOutputToLogFile(NIMESSAGE_MEMORY_TIMESTAMP, iMemoryLogID);
        NiLogger::SetPrependTimestamp(NIMESSAGE_MEMORY_TIMESTAMP, true);
    }
#else
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_MEMORY_0, true);
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_MEMORY_1, true);
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_MEMORY_2, true);
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_MEMORY_TIMESTAMP, 
        true);
    NiLogger::SetPrependTimestamp(NIMESSAGE_MEMORY_TIMESTAMP, true);
#endif
}
//---------------------------------------------------------------------------
void NiProfileLogBehavior::Initialize()
{
    NiLogBehavior::Initialize();

#ifndef NGC
#if defined(_XBOX)
    int iMemoryLogID = NiLogger::OpenLog("D:\\NiProfile.log", 
#else   //#if defined(_XBOX)
    int iMemoryLogID = NiLogger::OpenLog("NiProfile.log", 
#endif  //#if defined(_XBOX)
        NiLogger::OPEN_OVERWRITE, true);

    if (iMemoryLogID >= 0)
    {
        NiLogger::SetOutputToLogFile(NIMESSAGE_PROFILE_0, iMemoryLogID);
        NiLogger::SetOutputToLogFile(NIMESSAGE_PROFILE_1, iMemoryLogID);
        NiLogger::SetOutputToLogFile(NIMESSAGE_PROFILE_2, iMemoryLogID);
    }
#else
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_PROFILE_0, true);
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_PROFILE_1, true);
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_PROFILE_2, true);
#endif
}
//---------------------------------------------------------------------------

#endif // #ifndef NI_LOGGER_DISABLE
