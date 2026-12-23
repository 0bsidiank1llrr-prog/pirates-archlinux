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

#include "NiStream.h"
#include "NiMemStream.h"
#include "NiSystem.h"
#include "NiTexture.h"
#include "NiTexturePalette.h"
#include "NiNode.h"
#include <NiFile.h>
#include <NiFilename.h>
#include <NiRTLib.h>
#include <NiSearchPath.h>
#include <NiShader.h>

//---------------------------------------------------------------------------
// Version Information
//
// Header for NIF.  First string in header has version number at the end of
// string.  The version number has format "d.d.d.d" where each '.' separated
// element is a number between 0 and 255.  The elements indicate: 
// * The first element is the major release version number.  
// * The second element is the minor release version number.
// * The third element is the patch release version number.
// * The fourth element is an NDL internal development revision number.

#include "NiVersion.h"

const unsigned int NiStream::ms_uiNifMinVersion =
    NiStream::GetVersion(3, 3, 0, 11);
const unsigned int NiStream::ms_uiNifMaxVersion = 
    NiStream::GetVersion(NIF_MAJOR_VERSION, NIF_MINOR_VERSION, NIF_PATCH_VERSION,
    NIF_INTERNAL_VERSION);
const unsigned int NiStream::ms_uiNifMinUserDefinedVersion =
    NiStream::GetVersion(0, 0, 0, 0);
const unsigned int NiStream::ms_uiNifMaxUserDefinedVersion = 
    NiStream::GetVersion(0, 0, 0, 0);
const unsigned int NiStream::NULL_LINKID = 0xffffffff;
NiCriticalSection NiStream::ms_kCleanupCriticalSection;

//---------------------------------------------------------------------------

// hash table for CreateObject functions
NiTStringPointerMap<NiStream::CreateFunction>* NiStream::ms_pkLoaders = 0;

// Array for post-processing functions.
NiTArray<NiStream::PostProcessFunction>* NiStream::ms_pkPostProcessFunctions =
    NULL;

// support for last error in streaming system
//*** SAS - 040225 - START
//unsigned int NiStream::ms_uiLastError;
//char NiStream::ms_acLastErrorMessage[256];

enum
{
    MAX_RTTI_LEN = 256
};

// last loaded RTTI string
//char NiStream::ms_acLastLoadedRTTI[MAX_RTTI_LEN];
//*** SAS - 040225 - END

//---------------------------------------------------------------------------
void NiStream::_SDMInit()
{
    // error initialization
//*** SAS - 040225 - START
    //ResetLastErrorInfo();
//*** SAS - 040225 - END

    // init create function map
    ms_pkLoaders = new NiTStringPointerMap<CreateFunction>(59, false);

    // Init post-processing function array.
    ms_pkPostProcessFunctions = new NiTArray<PostProcessFunction>(0, 3);
}
//---------------------------------------------------------------------------
void NiStream::_SDMShutdown()
{
    delete ms_pkLoaders;
    delete ms_pkPostProcessFunctions;
}
//---------------------------------------------------------------------------
NiStream::NiStream()
    :
    m_kObjects(0, 1024), m_kTopObjects(0), m_kGroups(0)
{
    //*** SAS - 040225 - START
    ResetLastErrorInfo();
    //*** SAS - 040225 - END

    // input and output streams
    m_pkIstr = 0;
    m_pkOstr = 0;

    // file version 
    m_uiNifFileVersion = 0;
    m_uiNifFileUserDefinedVersion = 0;

    // filename storage
    m_acFileName[0] = '\0';

    // image sharing
    m_spTexturePalette = new NiDefaultTexturePalette;

    // linking
    m_uiLinkIndex = 0;
    m_uiLinkBlockIndex = 0;

    m_pkSearchPath = new NiSearchPath;

    m_eBackgroundLoadStatus = IDLE;

#if defined(NGC) || defined(PS2)
	m_spGarbageBinShader = new NiShader();
#endif

#if defined(NGC)
    m_pkOSBackgroundThread = 0;
    m_pkOSBackgroundSema = 0;
#endif

    // error messages
    ResetLastErrorInfo();
}
//---------------------------------------------------------------------------
NiStream::~NiStream()
{
    delete m_pkIstr;
    delete m_pkOstr;

    RemoveAllObjects();

    m_spTexturePalette = 0;

    delete m_pkSearchPath;

    // If any background load was done, make sure it was properly shut down:
    assert(m_eBackgroundLoadStatus == IDLE);
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// top level object list
//---------------------------------------------------------------------------
void NiStream::InsertObject(NiObject* pkObject)
{
#ifdef _DEBUG
    assert(pkObject);

    for (unsigned int i = 0; i < m_kTopObjects.GetSize(); i++)
    {
        assert(pkObject != m_kTopObjects.GetAt(i));
    }
#endif
    
    m_kTopObjects.Add(pkObject);
}
//---------------------------------------------------------------------------
void NiStream::RemoveObject(NiObject* pkObject)
{
    for (unsigned int i = 0; i < m_kTopObjects.GetSize(); i++)
    {
        if (pkObject == m_kTopObjects.GetAt(i))
        {
            m_kTopObjects.RemoveAt(i);
            return;
        }
    }
}
//---------------------------------------------------------------------------
void NiStream::RemoveAllObjects()
{
    ms_kCleanupCriticalSection.Lock();
    assert(m_kRegisterMap.GetCount() == 0);

    m_kTopObjects.RemoveAll();
    ms_kCleanupCriticalSection.Unlock();
}
//---------------------------------------------------------------------------
bool NiStream::RegisterSaveObject(NiObject* pkObject)
{
    assert(pkObject);

    unsigned int uiLinkID;

    // return false if object is already registered.
   if (m_kRegisterMap.GetAt(pkObject, uiLinkID))
        return false;

    uiLinkID = m_kObjects.GetSize();
    m_kRegisterMap.SetAt(pkObject, uiLinkID);
    m_kObjects.Add(pkObject);
    return true;
}
//---------------------------------------------------------------------------
void NiStream::ChangeObject(NiObject* pkNewObject)
{
    //In 3.2 to 4.2.2 the first argument was m_kObjects.GetSize() -1.
    //This is not always the case in 5.0+ and has problems if a
    //background load has been cancelled on the stream.
    m_kObjects.SetAt(m_uiLoad, pkNewObject);
}
//---------------------------------------------------------------------------
void NiStream::ReadLinkID()
{
    unsigned int uiLinkID;
    NiStreamLoadBinary(*this, uiLinkID);
    m_kLinkIDs.Add(uiLinkID);
}
//---------------------------------------------------------------------------
NiObject* NiStream::ResolveLinkID()
{
    // As of NIF version 5.0.0.1, all objects are created before LoadBinary
    // is called for any object, so this function can be called by LoadBinary
    // to read a link id and immediately resolve it, rather than the process
    // of reading the link id with ReadLinkID in LoadBinary and then resolving
    // the link if by calling GetObjectFromLinkID in LinkObject
    
    assert(GetFileVersion() >= GetVersion(5, 0, 0, 1));

    unsigned int uiLinkID;
    NiStreamLoadBinary(*this, uiLinkID);

    if (uiLinkID == NULL_LINKID)
        return NULL;

    return m_kObjects.GetAt(uiLinkID);
}
//---------------------------------------------------------------------------
NiObject* NiStream::GetObjectFromLinkID()
{
    assert(m_uiLinkIndex < m_kLinkIDs.GetSize());

    unsigned int uiLinkID = m_kLinkIDs.GetAt(m_uiLinkIndex++);

    if (uiLinkID == NULL_LINKID)
        return NULL;

    assert(uiLinkID < m_kObjects.GetSize());
    return m_kObjects.GetAt(uiLinkID);
}
//---------------------------------------------------------------------------
unsigned int NiStream::ReadMultipleLinkIDs()
{
    unsigned int uiNum;
    NiStreamLoadBinary(*this, uiNum);
    m_kLinkIDBlocks.Add(uiNum);
    for (unsigned int ui = 0; ui < uiNum; ui++)
    {
        ReadLinkID();
    }
    return uiNum;
}
//---------------------------------------------------------------------------
unsigned int NiStream::GetNumberOfLinkIDs()
{
    assert(m_uiLinkBlockIndex < m_kLinkIDBlocks.GetSize());

    return m_kLinkIDBlocks.GetAt(m_uiLinkBlockIndex++);
}
//---------------------------------------------------------------------------
void NiStream::SetNumberOfLinkIDs(unsigned int uiLinks)
{
    m_kLinkIDBlocks.Add(uiLinks);
}
//---------------------------------------------------------------------------
unsigned int NiStream::GetLinkIDFromObject(const NiObject* pkObject) const
{
    if (pkObject == NULL)
        return NULL_LINKID;

    unsigned int uiLinkID = NULL_LINKID;
    bool bFound = m_kRegisterMap.GetAt(pkObject, uiLinkID);

    // This assertion verifies that pkObject has been registered. In the case
    // that is has not been registered, NULL_LINKID will be returned. This
    // assertion has been left in the code to warn users when this situation
    // occurs. However, since it is possible for this situation to occur
    // during normal and proper use of the engine, perhaps the assertion
    // should be removed.
    assert(bFound);

    return uiLinkID;
}
//---------------------------------------------------------------------------
// loading
//---------------------------------------------------------------------------
bool NiStream::LoadHeader()
{
    // read NIF file header
    const int iLineCount = 128;
    char acLine[iLineCount];

    m_pkIstr->GetLine(acLine, iLineCount);
    
    if (strstr(acLine, "File Format") == NULL)
    {
        m_uiLastError = NOT_NIF_FILE;
        strcpy(m_acLastErrorMessage, "Not a NIF file");
        return false;
    }

    NiStreamLoadBinary(*this, m_uiNifFileVersion);

    if (m_uiNifFileVersion <  ms_uiNifMinVersion)
    {
        m_uiLastError = OLDER_VERSION;
        strcpy(m_acLastErrorMessage, "NIF version is too old.");
        return false;
    }
    
    if (m_uiNifFileVersion > ms_uiNifMaxVersion)
    {
        m_uiLastError = LATER_VERSION;
        strcpy(m_acLastErrorMessage, "Unknown NIF version.");
        return false;
    }

    // Load the User Definded NIF Version
    if (m_uiNifFileVersion >= GetVersion(10, 0, 1, 8))
    {
        NiStreamLoadBinary(*this, m_uiNifFileUserDefinedVersion);
    }

    if (m_uiNifFileUserDefinedVersion < ms_uiNifMinUserDefinedVersion)
    {
        m_uiLastError = OLDER_VERSION;
        strcpy(m_acLastErrorMessage, "NIF user defined version is too old.");
        return false;
    }
    
    if (m_uiNifFileUserDefinedVersion > ms_uiNifMaxUserDefinedVersion)
    {
        m_uiLastError = LATER_VERSION;
        strcpy(m_acLastErrorMessage, "Unknown NIF user defined version.");
        return false;
    }


    unsigned int uiObjects;
    NiStreamLoadBinary(*this, uiObjects);
    m_kObjects.SetSize(uiObjects);

    return true;
}
//---------------------------------------------------------------------------
void NiStream::LoadTopLevelObjects()
{
    unsigned int uiTopObjects;

    assert(m_kTopObjects.GetSize() == 0);
    NiStreamLoadBinary(*this, uiTopObjects);
    m_kTopObjects.SetSize(uiTopObjects);
    for (unsigned int i = 0; i < uiTopObjects; i++)
    {
        unsigned int uiLinkID;
        NiStreamLoadBinary(*this, uiLinkID);
        NiObject* pkObject;
        if (uiLinkID == NULL_LINKID)
        {
            pkObject = NULL;
        }
        else
        {
            assert(uiLinkID < m_kObjects.GetSize());
            pkObject = m_kObjects.GetAt(uiLinkID);
        }
        m_kTopObjects.SetAt(i, pkObject);
    }
}
//---------------------------------------------------------------------------
void NiStream::RTTIError(const char* pcRTTI)
{
    // provide some hints to the user about the potential problems
    NiOutputDebugString(pcRTTI);
    NiOutputDebugString(": unable to find loader for class.\n"
        "* Make sure you are linking in the library "
        "that contains this class.\n"
        "* Make sure one of your source files "
        "includes the top level header file for that library\n\n");
    
    m_uiLastError = NO_CREATE_FUNCTION;
    strcpy(m_acLastErrorMessage, pcRTTI);
    strcat(m_acLastErrorMessage, ": cannot find create function.");
}
//---------------------------------------------------------------------------
NiObject* NiStream::CreateObjectByRTTI(const char* pcRTTI)
{
    CreateFunction pfnCreate;
    bool bFound = ms_pkLoaders->GetAt(pcRTTI, pfnCreate);
    if (!bFound)
        return NULL;

    return pfnCreate();
}
//---------------------------------------------------------------------------
bool NiStream::LoadRTTI()
{
    unsigned short usRTTICount;
    NiStreamLoadBinary(*this, usRTTICount);

    CreateFunction* ppfnCreate = new CreateFunction[usRTTICount];
    assert(ppfnCreate != NULL);

    unsigned int i;
    for (i = 0; i < usRTTICount; i++)
    {
        char aucRTTI[MAX_RTTI_LEN];

        LoadRTTIString(aucRTTI);

        bool bFound = ms_pkLoaders->GetAt(aucRTTI, ppfnCreate[i]);
        if (!bFound)
        {
            RTTIError(aucRTTI);
            delete[] ppfnCreate;
            return false;
        }
    }

    for (i = 0; i < m_kObjects.GetAllocatedSize(); i++)
    {
        unsigned short usRTTI;
     
        NiStreamLoadBinary(*this, usRTTI);
        assert(usRTTI < usRTTICount);
        NiObject* pkObject = ppfnCreate[usRTTI]();
        m_kObjects.Add(pkObject);
    }

    delete[] ppfnCreate;

    return true;
}
//---------------------------------------------------------------------------
bool NiStream::LoadObject()
{
    CreateFunction pfnCreate;
    char aucRTTI[MAX_RTTI_LEN];
    LoadRTTIString(aucRTTI);
    
    bool bFound = ms_pkLoaders->GetAt(aucRTTI, pfnCreate);
    if (!bFound)
    {
        RTTIError(aucRTTI);
        return false;
    }
    
    NiObject* pkObject = pfnCreate();
    m_kObjects.Add(pkObject);
    pkObject->LoadBinary(*this);
    return true;
}
//---------------------------------------------------------------------------
void NiStream::LoadObjectGroups()
{
    // load number of groups
    unsigned int uiNumGroups;
    NiStreamLoadBinary(*this, uiNumGroups);

    ++uiNumGroups; // add extra for null group at index 0
    m_kGroups.SetSize(uiNumGroups);
    m_kGroups.SetAt(0, 0); 
    for (unsigned int uiGroup = 1; uiGroup < uiNumGroups; uiGroup++)
    {
        unsigned int uiSize;
        NiStreamLoadBinary(*this, uiSize);
        NiObjectGroup* pkGroup = new NiObjectGroup(uiSize);
        m_kGroups.SetAt(uiGroup, pkGroup);
    }

}
//---------------------------------------------------------------------------
NiObjectGroup* NiStream::GetGroupFromID(unsigned int uiID) const
{
    return m_kGroups.GetAt(uiID);
}
//---------------------------------------------------------------------------
unsigned int NiStream::GetIDFromGroup(NiObjectGroup* pkGroup) const
{
    for (unsigned int uiGroup = 0; uiGroup < m_kGroups.GetSize(); uiGroup++)
    {
        if (pkGroup == m_kGroups.GetAt(uiGroup))
        {
            return uiGroup;
        }
    }
    return 0;
}
//---------------------------------------------------------------------------
bool NiStream::LoadStream()
{
    if (!LoadHeader())
        return false;

    // Initialize m_uiLoad, m_uiLink, and m_uiPostLink so that progress of
    // background loading thread can be estimated. This has to be postponed
    // until after the header has been read because 
    // m_kObjects.GetAllocatedSize is used in progress estimation.
    m_uiLoad = m_uiLink = m_uiPostLink = 0;

    //Removing all objects can release shared resources.  We must lock this
    //with the stream cleanup critical section.
    RemoveAllObjects();
    
    bool bNew = (GetFileVersion() >= GetVersion(5, 0, 0, 1));
    if (bNew)
    {
        if (!LoadRTTI())
            return false;
    }

    // read object groups
    if (GetFileVersion() >= GetVersion(5, 0, 0, 6))
    {
        LoadObjectGroups();
    }

    // read list of objects
    NiObject* pkObject;
    unsigned int uiObjects = m_kObjects.GetAllocatedSize();

    for ( ; m_uiLoad < uiObjects; m_uiLoad++)
    {
        if (m_eBackgroundLoadStatus == CANCELLING)
        {
            FreeLoadData();
            return false;
        }
        else if (m_eBackgroundLoadStatus == PAUSING)
        {
            DoThreadPause();
        }

        if (bNew)
        {
            pkObject = m_kObjects.GetAt(m_uiLoad);
            pkObject->LoadBinary(*this);
        }
        else
        {
            if (!LoadObject())
            {
                FreeLoadData();
                return false;
            }
        }
        CheckConsistency();
    }

    LoadTopLevelObjects();

    // linking phase
    for ( ; m_uiLink < uiObjects; m_uiLink++)
    {
        if (m_eBackgroundLoadStatus == PAUSING)
        {
            DoThreadPause();
        }
        pkObject = m_kObjects.GetAt(m_uiLink);
        pkObject->LinkObject(*this);
        CheckConsistency();
    }

    // post-link phase
    for ( ; m_uiPostLink < uiObjects; m_uiPostLink++)
    {
        if (m_eBackgroundLoadStatus == PAUSING)
        {
            DoThreadPause();
        }
        pkObject = m_kObjects.GetAt(m_uiPostLink);
        pkObject->PostLinkObject(*this);
        CheckConsistency();
    }

    if (m_eBackgroundLoadStatus == CANCELLING)
    {
        FreeLoadData();
        return false;
    }
    else if (m_eBackgroundLoadStatus == PAUSING)
    {
        DoThreadPause();
    }

    // Post-processing phase.
    if (ms_pkPostProcessFunctions->GetEffectiveSize() > 0)
    {
        for (unsigned int ui = 0; ui < m_kTopObjects.GetSize(); ui++)
        {
            NiObject* pkTopObject = m_kTopObjects.GetAt(ui);
            if (pkTopObject)
            {
                for (unsigned int uj = 0;
                    uj < ms_pkPostProcessFunctions->GetSize(); uj++)
                {
                    PostProcessFunction pfnFunc = ms_pkPostProcessFunctions
                        ->GetAt(uj);
                    if (pfnFunc)
                    {
                        pfnFunc(*this, pkTopObject);
                    }
                }
            }
        }
    }

    if (m_eBackgroundLoadStatus == CANCELLING)
    {
        FreeLoadData();
        return false;
    }

    SetSelectiveUpdateFlagsForOldVersions();

    FreeLoadData();

    return true;
}
//---------------------------------------------------------------------------
bool NiStream::Load(const char* pcFileName)
{
    // save filename & convert to Mac format if needed
    assert(pcFileName);

    strcpy(m_acFileName, pcFileName);
    NiStandardizeFilePath(m_acFileName);
    m_pkSearchPath->SetReferencePath(m_acFileName);

    // create new input file stream
    NiFile* kIst = NiFile::GetFile(m_acFileName, NiFile::READ_ONLY);
    if (!kIst || !*kIst)
    {
        delete kIst;
        m_uiLastError = FILE_NOT_LOADED;
        strcpy(m_acLastErrorMessage, "Cannot open file.");
        return false;
    }

    bool bResult = Load(kIst);
    delete kIst;

    return bResult;
}
//---------------------------------------------------------------------------
bool NiStream::Load(char* pcBuffer, int iBufferSize)
{
    // new input character stream
    NiMemStream kIstr(pcBuffer, iBufferSize);

    bool bResult = Load(&kIstr);

    return bResult;
}
//---------------------------------------------------------------------------
bool NiStream::Load(NiBinaryStream* pkIstr)
{
    assert(pkIstr != NULL);

    if (!*pkIstr)
    {
        m_pkIstr = 0;
        return false;
    }

    m_pkIstr = pkIstr;

    bool bResult = LoadStream();

    m_pkIstr = 0;

    return bResult;
}
//---------------------------------------------------------------------------
#if defined(NGC) || defined(PS2)
void NiStream::LoadShaderToGarbageBin()
{
	assert(m_spGarbageBinShader != 0);
	m_spGarbageBinShader->LoadBinary(*this);

	// Set name to NULL to free memory allocated for shader name. This also
	// prevents hitting an assert in LoadCString called by
	// NiShader::LoadBinary that checks for the name of the shader to be
	// NULL.
	m_spGarbageBinShader->SetName(NULL);
}
#endif
//---------------------------------------------------------------------------
// background loading
//---------------------------------------------------------------------------
void NiStream::BackgroundLoadBegin(const char *pcFileName)
{
    m_pkIstr = NULL;

    // Save the name. Don't even try to open the file at this point, since
    // that will cause a significant stall.
    assert(strlen(pcFileName) < 256);
    strcpy(m_acFileName, pcFileName);
    BackgroundLoadBegin();
}
//---------------------------------------------------------------------------
void NiStream::BackgroundLoadBegin(NiBinaryStream* pkIstr)
{
    m_pkIstr = pkIstr;
    BackgroundLoadBegin();
}
//---------------------------------------------------------------------------
void NiStream::BackgroundLoadEstimateProgress(LoadState& kLoadState)
{
    if (m_uiLoad == UINT_MAX)
    {
        // Background thread hasn't run far enough to even initialize
        // the variables that are used to estimate progress.
        kLoadState.m_fReadProgress = kLoadState.m_fLinkProgress = 0.0f;
    }
    else
    {
        unsigned int uiObjects = m_kObjects.GetAllocatedSize();
        kLoadState.m_fReadProgress = (float) m_uiLoad / uiObjects;
        kLoadState.m_fLinkProgress = (float) (m_uiLink + m_uiPostLink) /
            (2 * uiObjects);
    }
}
//---------------------------------------------------------------------------
void NiStream::BackgroundLoadOnExit()
{
    // The purpose of this virtual function is to serve as a callback that
    // can be overridden by derived classes to allow applications to run code
    // in the background loading thread without stealing cycles from the main 
    // thread and causing framerate hits. Typical chores that would be handled
    // by this function in derived classes include creating property and
    // effect states and precaching geometry for the loaded objects.

    // This function is called regardless of whether the background load
    // succeeded. Call BackgroundLoadGetExitStatus to determine whether
    // the background load succeeded (true -> success. false -> failure).
}
//---------------------------------------------------------------------------
int NiStream::RegisterLoader(const char* pcName, CreateFunction pfnFunc)
{    
#ifdef _DEBUG
    bool bRegistered;
    CreateFunction pfnExistingFunc;
    bRegistered = ms_pkLoaders->GetAt(pcName, pfnExistingFunc);
    assert(!bRegistered || pfnExistingFunc == pfnFunc);
#endif

    ms_pkLoaders->SetAt(pcName, pfnFunc);
    return 0;
}
//---------------------------------------------------------------------------
void NiStream::UnregisterLoader(const char* pcClassName)
{
    ms_pkLoaders->RemoveAt(pcClassName);
}
//---------------------------------------------------------------------------
void NiStream::RegisterPostProcessFunction(PostProcessFunction pfnFunc)
{
#ifdef _DEBUG
    // Assert that this function has not already been registered.
    for (unsigned int ui = 0; ui < ms_pkPostProcessFunctions->GetSize(); ui++)
    {
        PostProcessFunction pfnExistingFunc = ms_pkPostProcessFunctions
            ->GetAt(ui);
        assert(pfnExistingFunc != pfnFunc);
    }
#endif

    ms_pkPostProcessFunctions->AddFirstEmpty(pfnFunc);
}
//---------------------------------------------------------------------------
void NiStream::UnregisterPostProcessFunction(PostProcessFunction pfnFunc)
{
    for (unsigned int ui = 0; ui < ms_pkPostProcessFunctions->GetSize(); ui++)
    {
        PostProcessFunction pfnExistingFunc = ms_pkPostProcessFunctions
            ->GetAt(ui);
        if (pfnExistingFunc == pfnFunc)
        {
            ms_pkPostProcessFunctions->RemoveAt(ui);
            break;
        }
    }
}
//---------------------------------------------------------------------------
void NiStream::SetSelectiveUpdateFlagsTTTFRecursive(NiAVObject* pkAVObject)
{
    pkAVObject->SetSelectiveUpdate(true);
    pkAVObject->SetSelectiveUpdateTransforms(true);
    pkAVObject->SetSelectiveUpdatePropertyControllers(true);
    pkAVObject->SetSelectiveUpdateRigid(false);

    NiNode* pkNode = NiDynamicCast(NiNode, pkAVObject);
    if (pkNode)
    {
        for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
        {
            NiAVObject* pkChild = pkNode->GetAt(ui);
            if (pkChild)
                SetSelectiveUpdateFlagsTTTFRecursive(pkChild);
        }
    }
}
//---------------------------------------------------------------------------
void NiStream::SetSelectiveUpdateFlagsForOldVersions()
{
    // Set selective update flags
    if (GetFileVersion() < GetVersion(4, 1, 0, 12))
    {
        for (unsigned int i = 0; i < m_kObjects.GetSize(); i++)
        {
            NiObject* pkObject = m_kObjects.GetAt(i);

            if (NiIsKindOf(NiAVObject, pkObject))
            {
                NiAVObject* pkAVObject = (NiAVObject*) pkObject;

                if (pkAVObject->GetParent() == NULL)
                {
                    SetSelectiveUpdateFlagsTTTFRecursive(pkAVObject);
                }
            }
        }
    }
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// saving
//---------------------------------------------------------------------------
void NiStream::SaveHeader()
{
    assert(m_pkOstr);

    m_pkOstr->PutS("Gamebryo File Format, Version "
        GAMEBRYO_NIF_VERSION_STRING"\n");
    NiStreamSaveBinary(*this, ms_uiNifMaxVersion);
    NiStreamSaveBinary(*this, ms_uiNifMaxUserDefinedVersion);
    NiStreamSaveBinary(*this, m_kObjects.GetSize());
}
//---------------------------------------------------------------------------
void NiStream::SaveTopLevelObjects()
{
    unsigned int uiTopObjects = m_kTopObjects.GetSize();
    NiStreamSaveBinary(*this, uiTopObjects);

    for (unsigned int i = 0; i < uiTopObjects; i++)
    {
        SaveLinkID(m_kTopObjects.GetAt(i));
    }
}
//---------------------------------------------------------------------------
void NiStream::SaveRTTI()
{
    NiTStringPointerMap<unsigned short> kRTTIMap(37, false);

    unsigned int i;
    for (i = 0; i < m_kObjects.GetSize(); i++)
    {
        unsigned short usRTTI;
        NiObject* pkObject = m_kObjects.GetAt(i);
        const char* pcRTTI = pkObject->GetRTTI()->GetName();
        if (!kRTTIMap.GetAt(pcRTTI, usRTTI))
        {
            assert(kRTTIMap.GetCount() < USHRT_MAX);
            kRTTIMap.SetAt(pcRTTI, kRTTIMap.GetCount());
        }
    }

    unsigned short usRTTICount = kRTTIMap.GetCount();
    const char** ppcRTTI = new const char*[usRTTICount];
    assert(ppcRTTI != NULL);

    NiTMapIterator pos = kRTTIMap.GetFirstPos();

    while (pos)
    {
        const char* pcRTTI;
        unsigned short usRTTI;
        kRTTIMap.GetNext(pos, pcRTTI, usRTTI);
        ppcRTTI[usRTTI] = pcRTTI;
    }

    NiStreamSaveBinary(*this, usRTTICount);
    for (i = 0; i < usRTTICount; i++)
    {
        SaveCString(ppcRTTI[i]);
    }

    delete[] ppcRTTI;

    for (i = 0; i < m_kObjects.GetSize(); i++)
    {
        unsigned short usRTTI;
        const char *pcRTTI = m_kObjects.GetAt(i)->GetRTTI()->GetName();
        bool bFound = kRTTIMap.GetAt(pcRTTI, usRTTI);
        assert(bFound && usRTTI < usRTTICount);
        NiStreamSaveBinary(*this, usRTTI);
    }
}
//---------------------------------------------------------------------------
void NiStream::UpdateObjectGroups()
{
    // make array of object groups, and sum buffer size requirements for
    // each object in the group

    // first, create object group array, init buffer sizes to zero,
    m_kGroups.SetSize(1);
    m_kGroups.SetAt(0, 0);  // first entry is null group
    unsigned int i;
    for (i = 0; i < m_kObjects.GetSize(); i++)
    {
        NiObjectGroup* pkGroup = m_kObjects.GetAt(i)->GetGroup();
        if (pkGroup && !GetIDFromGroup(pkGroup))
        {
            m_kGroups.Add(pkGroup);
            pkGroup->SetSize(0);
        }
    }

    // sum up allocation requirements for each object belonging to a group
    for (i = 0; i < m_kObjects.GetSize(); i++)
    {
        NiObjectGroup* pkGroup = m_kObjects.GetAt(i)->GetGroup();
        if (pkGroup)
        {
            NiObject* pkObject = m_kObjects.GetAt(i);
            pkGroup->SetSize(pkObject->GetBlockAllocationSize() +
                pkGroup->GetSize());
        }
    }
}
//---------------------------------------------------------------------------
void NiStream::SaveObjectGroups()
{
    // save number of groups
    NiStreamSaveBinary(*this, m_kGroups.GetSize() - 1);

    // for each group
    for (unsigned int i = 1; i < m_kGroups.GetSize(); i++)
    {
        // save size
        NiStreamSaveBinary(*this, m_kGroups.GetAt(i)->GetSize());
    }
}
//---------------------------------------------------------------------------
void NiStream::RegisterObjects()
{
    for (unsigned int i = 0; i < m_kTopObjects.GetSize(); i++)
    {
        NiObject* pkObject = m_kTopObjects.GetAt(i);
        assert(pkObject);
        pkObject->RegisterStreamables(*this);
    }
}
//---------------------------------------------------------------------------
bool NiStream::SaveStream()
{
    assert(m_kObjects.GetSize() == 0);
    assert(m_kRegisterMap.GetCount() == 0);

    RegisterObjects();
    SaveHeader();
    SaveRTTI();

    {
        // recompute object groups
        UpdateObjectGroups();

        // save object groups
        SaveObjectGroups();
    }

    // save list of objects
    for (unsigned int i = 0; i < m_kObjects.GetSize(); i++)
    {
        NiObject* pkObject = m_kObjects.GetAt(i);
        pkObject->SaveBinary(*this);
    }

    // Saving linkids of top level objects at end of file makes it easier to
    // load them. By the time the linkids are read in at load time, all
    // objects will have been created, so the linkids can be resolved
    // immediately and don't to be stored.

    SaveTopLevelObjects();

    m_kObjects.RemoveAll();
    m_kRegisterMap.RemoveAll();

    return true;
}
//---------------------------------------------------------------------------
bool NiStream::Save(const char* pcFileName)
{
    assert(pcFileName != NULL);

    strcpy(m_acFileName, pcFileName);
    NiStandardizeFilePath(m_acFileName);
    m_pkSearchPath->SetReferencePath(m_acFileName);
    
    // create new output file stream
    NiFile* pkOstr = NiFile::GetFile(pcFileName, NiFile::WRITE_ONLY);
    
    if ((!pkOstr) || (!(*pkOstr)))
    {
        delete pkOstr;
        return false;
    }    

    bool bResult = Save(pkOstr);

    delete pkOstr;
    return bResult;
}
//---------------------------------------------------------------------------
bool NiStream::Save(char*& pcBuffer, int& iBufferSize)
{
    // create new output character stream
    NiMemStream kMemStream;

    bool bResult = Save(&kMemStream);

    iBufferSize = kMemStream.GetSize();
    pcBuffer = (char *) kMemStream.Str();

    return bResult;
}
//---------------------------------------------------------------------------
bool NiStream::Save(NiBinaryStream* pkOstr)
{
    assert(pkOstr != NULL);

    m_pkOstr = pkOstr;

    bool bResult = SaveStream();

    m_pkOstr = 0;

    return bResult;
}
//---------------------------------------------------------------------------
void NiStream::FreeLoadData()
{
    ms_kCleanupCriticalSection.Lock();
#ifndef NDEBUG
    // m_kObjects has a smart pointer reference to each of its objects.
    // There should be at least one more smart pointer reference to each 
    // object. If there isn't, then the object shouldn't be in the NIF file.

    NiTStringPointerMap<unsigned int> kTypeToCount;

    unsigned int i;
    for (i = 0; i < m_kObjects.GetSize(); i++)
    {
        if (m_kObjects.GetAt(i)->GetRefCount() == 1)
        {
            if (NiSourceTexture::GetDestroyAppDataFlag() &&
                NiSourceTexture::GetUsePreloading() &&
                NiIsKindOf(NiPixelData, m_kObjects.GetAt(i)))
            {
                // NiPixelData may have been released intentionally
                // when the NiSourceTexture was precached
                continue;
            }
            unsigned int uiCount;
            const char* pcRTTIName = m_kObjects.GetAt(i)->GetRTTI()
                ->GetName();
            if (kTypeToCount.GetAt(pcRTTIName, uiCount))
            {
                kTypeToCount.SetAt(pcRTTIName, uiCount + 1);
            }
            else
            {
                kTypeToCount.SetAt(pcRTTIName, 1);
            }
        }
    }
    char acMsg[2 * NI_MAX_PATH];
    NiTMapIterator pos = kTypeToCount.GetFirstPos();
    while (pos)
    {
        const char* pcRTTIName;
        unsigned int uiCount;
        kTypeToCount.GetNext(pos, pcRTTIName, uiCount);

        sprintf(acMsg, "Warning: %s contains %d unreferenced %s "
            "objects. These objects will be deleted. Re-exporting the NIF "
            "file will usually eliminate this warning.\n", m_acFileName,
            uiCount, pcRTTIName);
        NiOutputDebugString(acMsg);
    }
#endif

    m_kObjects.RemoveAll();
    m_kLinkIDs.RemoveAll();
    m_kLinkIDBlocks.RemoveAll();
    m_uiLinkIndex = 0;
    m_uiLinkBlockIndex = 0;
    ms_kCleanupCriticalSection.Unlock();
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// string handlers
//---------------------------------------------------------------------------
void NiStream::LoadCString(char*& pcString)
{
    assert(m_pkIstr && pcString == 0);

    int iLength;
    NiStreamLoadBinary(*this, iLength);
    if (iLength > 0)
    {
        pcString = new char[iLength + 1];
        assert(pcString);
        m_pkIstr->Read(pcString, iLength);
        pcString[iLength] = 0;
    }
    else
    {
        pcString = 0;
    }
}
//---------------------------------------------------------------------------
void NiStream::LoadRTTIString(char* pcString)
{
    // pcString should have space for MAX_RTTI_LEN characters.

    assert(m_pkIstr);

    unsigned int uiLength;
    NiStreamLoadBinary(*this, uiLength);
    assert(uiLength > 0 && uiLength < MAX_RTTI_LEN);
    m_pkIstr->Read(pcString, uiLength);
    pcString[uiLength] = 0;
}
//---------------------------------------------------------------------------
void NiStream::SaveCString(const char* pcString)
{
    assert(m_pkOstr);

    unsigned int uiLength = (pcString ? strlen(pcString) : 0);
    NiStreamSaveBinary(*this, uiLength);
    if (uiLength > 0)
    {
        m_pkOstr->Write(pcString, uiLength);
    }
}
//---------------------------------------------------------------------------
unsigned int NiStream::GetVersionFromString(const char* pcVersionString)
{
    // The version number has format "d.d.d.d" where each '.' 
    // separated element is a number between 0 and 255.  The elements 
    // indicate: 
    // * The first element is the major release version number.  
    // * The second element is the minor release version number.
    // * The third element is the patch release version number.
    // * The fourth element is an NDL internal development revision number.
    //

    enum
    {
        MAX_VERSION_LEN = 15 // "255.255.255.255"
    };

    char acVS[MAX_VERSION_LEN + 1];
    strcpy(acVS, pcVersionString);

    int iShift = 24;
    unsigned int uiVersion = 0;
    char* pcD = strtok(acVS, ".");
    assert(pcD);
    while (pcD) 
    {
        int iD = atoi(pcD);
        assert((iD >= 0) && (iD <= 255));
        assert(iShift >= 0);
        uiVersion |= (iD << iShift);
        iShift -= 8;
        pcD = strtok(NULL, ".");
    }

    return uiVersion;
}

//---------------------------------------------------------------------------
// image palette access
//---------------------------------------------------------------------------
void NiStream::SetTexturePalette(NiTexturePalette* pkTexturePalette)
{
    //since setting the palette can dec some pointers, we crit sec it.
    ms_kCleanupCriticalSection.Lock();
    m_spTexturePalette = pkTexturePalette;
    ms_kCleanupCriticalSection.Unlock();
}
//---------------------------------------------------------------------------
NiTexturePalette* NiStream::GetTexturePalette() const
{
    return m_spTexturePalette;
}
//---------------------------------------------------------------------------
void NiStream::SetTexture(char* pcURL, NiTexture* pkTexture)
{
    m_spTexturePalette->SetTexture(pcURL, pkTexture);
}
//---------------------------------------------------------------------------
NiTexture* NiStream::GetTexture(char* pcURL, NiTexture* pkSelf = NULL) const
{
    if (m_spTexturePalette)
        return m_spTexturePalette->GetTexture(pcURL, pkSelf);
    else
        return NULL;
}
//---------------------------------------------------------------------------
void NiStream::SetSearchPath(NiSearchPath* pkSearchPath)
{ 
    if (!pkSearchPath)
        return;

    delete m_pkSearchPath;

    m_pkSearchPath = pkSearchPath;
}
//---------------------------------------------------------------------------
