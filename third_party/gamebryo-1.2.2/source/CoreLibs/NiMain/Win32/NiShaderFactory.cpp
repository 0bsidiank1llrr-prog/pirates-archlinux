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

#include "NiShaderFactory.h"
#include "NiShader.h"
#include "NiShaderLibrary.h"
#include "NiGeometry.h"

//---------------------------------------------------------------------------
NiShaderFactory* NiShaderFactory::ms_pkShaderFactory = 0;
//---------------------------------------------------------------------------
NiShaderFactory::NiShaderFactory() :
    m_pfnClassCreate(0), 
    m_pfnRunParser(0),
    m_pfnErrorCallback(0)
{
}
//---------------------------------------------------------------------------
NiShaderFactory::~NiShaderFactory()
{
    ReleaseAllShaders();
    UnregisterAllLibraries();
}
//---------------------------------------------------------------------------
void NiShaderFactory::Shutdown()
{
    delete ms_pkShaderFactory;
    ms_pkShaderFactory = 0;
}
//---------------------------------------------------------------------------
NiShaderFactory* NiShaderFactory::GetInstance()
{
    return ms_pkShaderFactory;
}
//---------------------------------------------------------------------------
bool NiShaderFactory::AttachShader(NiGeometry* pkGeometry, 
    const char* pacName, unsigned int uiImplementation)
{
    if (!pkGeometry)
        return false;

    if (!ms_pkShaderFactory)
        return false;

    return ms_pkShaderFactory->Geometry_AttachShader(pkGeometry, pacName, 
        uiImplementation);
}
//---------------------------------------------------------------------------
bool NiShaderFactory::AttachShader(NiGeometry* pkGeometry, NiShader* pkShader)
{
    if (!pkGeometry)
        return false;

    if (!ms_pkShaderFactory)
        return false;

    if (!pkShader)
        return false;

    return ms_pkShaderFactory->Geometry_AttachShader(pkGeometry, pkShader);
}
//---------------------------------------------------------------------------
bool NiShaderFactory::DetachShader(NiGeometry* pkGeometry)
{
    if (!pkGeometry)
        return false;

    if (!ms_pkShaderFactory)
        return false;

    return ms_pkShaderFactory->Geometry_DetachShader(pkGeometry);
}
//---------------------------------------------------------------------------
void NiShaderFactory::ReleaseAllShaders()
{
    if (!ms_pkShaderFactory)
        return;

    ms_pkShaderFactory->RemoveAllShaders();
}
//---------------------------------------------------------------------------
void NiShaderFactory::RegisterLibrary(NiShaderLibrary* pkLibrary)
{
    if (!pkLibrary || !ms_pkShaderFactory)
        return;

    // Make sure it is not already in the map
    NiShaderLibraryPtr spLibrary = ms_pkShaderFactory->FindLibrary(
        pkLibrary->GetName());
    if (spLibrary)
    {
        // It is already in the map...
        if (spLibrary != pkLibrary)
        {
            // They are different!
            assert(!"RegisterLibrary> Two different libraries w/ the "
                "same name!");
        }
    }

    ms_pkShaderFactory->InsertLibrary(pkLibrary);
}
//---------------------------------------------------------------------------
void NiShaderFactory::UnregisterLibrary(NiShaderLibrary* pkLibrary)
{
    if (!ms_pkShaderFactory || !pkLibrary)
        return;

    ms_pkShaderFactory->RemoveLibrary(pkLibrary->GetName());
}
//---------------------------------------------------------------------------
void NiShaderFactory::UnregisterAllLibraries()
{
    if (!ms_pkShaderFactory)
        return;

    ms_pkShaderFactory->RemoveAllLibraries();
}
//---------------------------------------------------------------------------
bool NiShaderFactory::RegisterClassCreationCallback(
    NISHADERFACTORY_CLASSCREATIONCALLBACK pfnCallback)
{
    if (!ms_pkShaderFactory)
        return false;

    ms_pkShaderFactory->m_pfnClassCreate = pfnCallback;

    return true;
}
//---------------------------------------------------------------------------
bool NiShaderFactory::LoadAndRegisterShaderLibrary(const char* pacLibName,
    int iDirectoryCount, char* pacDirectories[], bool bRecurseSubFolders)
{
    if (!ms_pkShaderFactory)
        return false;

    NiShaderFactory* pkFactory = ms_pkShaderFactory;


    if (pkFactory->m_pfnClassCreate == 0)
    {
        ReportError(NISHADERERR_UNKNOWN, false, 
            "LoadAndRegisterShaderLibrary: No valid ClassCreate call\n");
        return false;
    }

    NiShaderLibrary* pkLibrary = NULL;
    bool bSuccess = pkFactory->m_pfnClassCreate(pacLibName, 
        NiRenderer::GetRenderer(), iDirectoryCount, pacDirectories, 
        bRecurseSubFolders, &pkLibrary);

    if (bSuccess && pkLibrary)
    {
        pkFactory->InsertLibrary(pkLibrary);
    }

    return bSuccess;
}
//---------------------------------------------------------------------------
bool NiShaderFactory::RegisterRunParserCallback(
    NISHADERFACTORY_RUNPARSERCALLBACK pfnCallback)
{
    if (!ms_pkShaderFactory)
        return false;

    ms_pkShaderFactory->m_pfnRunParser = pfnCallback;

    return true;
}
//---------------------------------------------------------------------------
unsigned int NiShaderFactory::LoadAndRunParserLibrary(
    const char* pacLibName, const char* pacDirectory, 
    bool bRecurseSubFolders)
{
    if (!ms_pkShaderFactory)
    {
        return 0;
    }

    if (ms_pkShaderFactory->m_pfnRunParser == 0)
    {
        NiShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "LoadAndRegisterShaderLibrary: No valid RunParser call\n");
        return 0;
    }

    unsigned int uiNumParsedFiles = ms_pkShaderFactory->m_pfnRunParser(
        pacLibName, NiRenderer::GetRenderer(), pacDirectory, 
        bRecurseSubFolders);
    
    return uiNumParsedFiles;
}
//---------------------------------------------------------------------------
bool NiShaderFactory::RegisterErrorCallback(
    NISHADERFACTORY_ERRORCALLBACK pfnCallback)
{
    if (!ms_pkShaderFactory)
        return false;

    ms_pkShaderFactory->m_pfnErrorCallback = pfnCallback;

    return true;
}
//---------------------------------------------------------------------------
unsigned int NiShaderFactory::ReportError(NiShaderError eError, 
    bool bRecoverable, const char* pacFmt, ...)
{
    if (!ms_pkShaderFactory)
        return false;

    char acError[2048];
    va_list args;
    va_start(args, pacFmt);
    vsprintf(acError, pacFmt, args);
    va_end(args);

    if (ms_pkShaderFactory->m_pfnErrorCallback)
    {
        return ms_pkShaderFactory->m_pfnErrorCallback(acError, eError, 
            bRecoverable);
    }

    // Not defined... just log it via NiOutputDebugString
    NiOutputDebugString("ERROR: ");
    NiOutputDebugString(acError);
    NiOutputDebugString("Error is ");
    if (!bRecoverable)
        NiOutputDebugString("NOT ");
    NiOutputDebugString("recoverable!\n");

    return 0;
}
//---------------------------------------------------------------------------
bool NiShaderFactory::Geometry_AttachShader(NiGeometry* pkGeometry, 
    const char* pacName, unsigned int uiImplementation)
{
    // Default does nothing - but don't fail
    return true;
}
//---------------------------------------------------------------------------
bool NiShaderFactory::Geometry_AttachShader(NiGeometry* pkGeometry, 
    NiShader* pkShader)
{
    // Default does nothing - but don't fail
    return true;
}
//---------------------------------------------------------------------------
bool NiShaderFactory::Geometry_DetachShader(NiGeometry* pkGeometry)
{
    // Default does nothing - but don't fail
    return true;
}
//---------------------------------------------------------------------------
NiShader* NiShaderFactory::RetrieveShader(const char* pacName, 
    unsigned int uiImplementation, bool bReportNotFound)
{
    // Base does nothing
    return 0;
}
//---------------------------------------------------------------------------
void NiShaderFactory::InsertShader(NiShader* pkShader, 
    unsigned int uiImplementation)
{
    // The base implementation does nothing...
}
//---------------------------------------------------------------------------
NiShader* NiShaderFactory::FindShader(const char* pacName, 
    unsigned int uiImplementation)
{
    return 0;
}
//---------------------------------------------------------------------------
void NiShaderFactory::RemoveShader(const char* pacName, 
    unsigned int uiImplementation)
{
}
//---------------------------------------------------------------------------
void NiShaderFactory::RemoveAllShaders()
{
}
//---------------------------------------------------------------------------
void NiShaderFactory::InsertLibrary(NiShaderLibrary* pkLibrary)
{
    // The base implementation does nothing...
}
//---------------------------------------------------------------------------
NiShaderLibrary* NiShaderFactory::FindLibrary(const char* pacName)
{
    return 0;
}
//---------------------------------------------------------------------------
void NiShaderFactory::RemoveLibrary(const char* pacName)
{
}
//---------------------------------------------------------------------------
void NiShaderFactory::RemoveAllLibraries()
{
}
//---------------------------------------------------------------------------
NiShaderLibrary* NiShaderFactory::GetFirstLibrary()
{
    return 0;
}
//---------------------------------------------------------------------------
NiShaderLibrary* NiShaderFactory::GetNextLibrary()
{
    return 0;
}
//---------------------------------------------------------------------------
const char* NiShaderFactory::GetFirstShaderProgramFileDirectory(
    NiTListIterator& kIter)
{
    if (ms_pkShaderFactory)
    {
        return ms_pkShaderFactory->GetFirstShaderProgramFileDirectory(kIter);
    }
    return NULL;
}
//---------------------------------------------------------------------------
const char* NiShaderFactory::GetNextShaderProgramFileDirectory(
    NiTListIterator& kIter)
{
    if (ms_pkShaderFactory)
    {
        return ms_pkShaderFactory->GetNextShaderProgramFileDirectory(kIter);
    }
    return NULL;
}
//---------------------------------------------------------------------------
void NiShaderFactory::AddShaderProgramFileDirectory(const char* pacDirectory)
{
    if (ms_pkShaderFactory)
        ms_pkShaderFactory->AddProgramDirectory(pacDirectory);
}
//---------------------------------------------------------------------------
void NiShaderFactory::RemoveShaderProgramFileDirectory(
    const char* pacDirectory)
{
    if (ms_pkShaderFactory)
        ms_pkShaderFactory->RemoveProgramDirectory(pacDirectory);
}
//---------------------------------------------------------------------------
void NiShaderFactory::RemoveAllShaderProgramFileDirectories()
{
    if (ms_pkShaderFactory)
        ms_pkShaderFactory->RemoveAllProgramDirectories();
}
//---------------------------------------------------------------------------
