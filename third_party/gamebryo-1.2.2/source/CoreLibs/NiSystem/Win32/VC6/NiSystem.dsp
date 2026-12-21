# Microsoft Developer Studio Project File - Name="NiSystem" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102
# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiSystem - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiSystem.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiSystem.mak" CFG="NiSystem - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiSystem - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiSystem - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiSystem - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiSystem - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiSystem - Win32 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiSystem - Win32 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiSystem - Win32 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiSystem - Win32 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0

!IF  "$(CFG)" == "NiSystem - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseLib"
# PROP BASE Intermediate_Dir "ReleaseLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseLib"
# PROP Intermediate_Dir "ReleaseLib"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /D "NDEBUG" /D "STRICT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiSystemPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiSystem.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiSystem headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiSystem - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugLib"
# PROP BASE Intermediate_Dir "DebugLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugLib"
# PROP Intermediate_Dir "DebugLib"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /Od /I ".." /I "..\.." /D "_DEBUG" /D "STRICT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiSystemPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiSystem.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiSystem headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiSystem - Win32 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDLL"
# PROP BASE Intermediate_Dir "ReleaseDLL"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDLL"
# PROP Intermediate_Dir "ReleaseDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
CPP=snCl.exe
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NISYSTEMDLL_EXPORTS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /D "NDEBUG" /D "_MBCS" /D "_USRDLL" /D "NISYSTEM_EXPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiSystemPCH.h" /FD /c
MTL=midl.exe
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiSystem12VC60.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiSystem12VC60.lib"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiSystem headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiSystem - Win32 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLL"
# PROP BASE Intermediate_Dir "DebugDLL"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDLL"
# PROP Intermediate_Dir "DebugDLL"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
CPP=snCl.exe
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NISYSTEMDLL_EXPORTS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Zi /Od /I ".." /I "..\.." /D "_DEBUG" /D "_MBCS" /D "_USRDLL" /D "NISYSTEM_EXPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiSystemPCH.h" /FD /GZ /c
MTL=midl.exe
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiSystem12VC60D.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiSystem12VC60D.lib" /pdbtype:sept
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiSystem headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiSystem - Win32 Release NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseMemoryLib"
# PROP BASE Intermediate_Dir "ReleaseMemoryLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseMemoryLib"
# PROP Intermediate_Dir "ReleaseMemoryLib"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I "." /I ".." /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /D "NDEBUG" /D "STRICT" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiSystemPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiSystem.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NiSystem.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiSystem headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiSystem - Win32 Debug NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugMemoryLib"
# PROP BASE Intermediate_Dir "DebugMemoryLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryLib"
# PROP Intermediate_Dir "DebugMemoryLib"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Zi /Od /I "." /I ".." /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /Od /I ".." /I "..\.." /D "_DEBUG" /D "STRICT" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiSystemPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\DebugLib\NiSystem.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NiSystem.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiSystem headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiSystem - Win32 Release NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseProfileLib"
# PROP BASE Intermediate_Dir "ReleaseProfileLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseProfileLib"
# PROP Intermediate_Dir "ReleaseProfileLib"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I "." /I ".." /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /D "NDEBUG" /D "STRICT" /D "NIPROFILE" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiSystemPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiSystem.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NiSystem.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiSystem headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiSystem - Win32 VTune"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "VTuneLib"
# PROP BASE Intermediate_Dir "VTuneLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "VTuneLib"
# PROP Intermediate_Dir "VTuneLib"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I "." /I ".." /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /O2 /Ob2 /I ".." /I "..\.." /D "NDEBUG" /D "STRICT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /Yu"NiSystemPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiSystem.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NiSystem.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiSystem headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiSystem - Win32 Release"
# Name "NiSystem - Win32 Debug"
# Name "NiSystem - Win32 Release DLL"
# Name "NiSystem - Win32 Debug DLL"
# Name "NiSystem - Win32 Release NiMemory"
# Name "NiSystem - Win32 Debug NiMemory"
# Name "NiSystem - Win32 Release NiProfile"
# Name "NiSystem - Win32 VTune"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\NiBinaryStream.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFile.cpp
# End Source File
# Begin Source File

SOURCE=..\NiFile_Win32.cpp
# End Source File
# Begin Source File

SOURCE=..\NiFilename.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLog.cpp
# End Source File
# Begin Source File

SOURCE=..\NiLog_Win32.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLogBehavior.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMemManager.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMemManager_Win32.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMemStream.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMessageBox.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSearchPath.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiStaticDataManager.cpp
# End Source File
# Begin Source File

SOURCE=..\NiSystem.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSystemPCH.cpp
# ADD CPP /Yc"NiSystemPCH.h"
# End Source File
# Begin Source File

SOURCE=..\..\NiSystemSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\NiSystemTimelock.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm"
# Begin Source File

SOURCE=..\NiBinaryLoadSave.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBinaryStream.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCriticalSection.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFile.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFilename.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLog.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLogBehavior.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMemManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMemStream.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMessageBox.h
# End Source File
# Begin Source File

SOURCE=..\..\NiNewRedef.h
# End Source File
# Begin Source File

SOURCE=..\..\NiNewUndef.h
# End Source File
# Begin Source File

SOURCE=..\NiOS.h
# End Source File
# Begin Source File

SOURCE=..\NiRTLib.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSDMMacros.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSearchPath.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStaticDataManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSystem.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSystemLibType.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSystemPCH.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSystemSDM.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSystemTimelock.h
# End Source File
# Begin Source File

SOURCE=..\NiUniversalTypes.h
# End Source File
# Begin Source File

SOURCE=..\..\NiVersion.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "*.inl"
# Begin Source File

SOURCE=..\NiCriticalSection.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiLog.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMemManager.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMessageBox.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSearchPath.inl
# End Source File
# Begin Source File

SOURCE=..\NiSystem.inl
# End Source File
# End Group
# End Target
# End Project
