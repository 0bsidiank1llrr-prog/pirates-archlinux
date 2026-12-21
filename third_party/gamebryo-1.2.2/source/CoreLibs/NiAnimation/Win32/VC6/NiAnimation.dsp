# Microsoft Developer Studio Project File - Name="NiAnimation" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102
# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiAnimation - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiAnimation.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiAnimation.mak" CFG="NiAnimation - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiAnimation - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiAnimation - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiAnimation - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiAnimation - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiAnimation - Win32 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiAnimation - Win32 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiAnimation - Win32 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiAnimation - Win32 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0

!IF  "$(CFG)" == "NiAnimation - Win32 Release"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MTd /W3 /GX /Zi /Od /I "..\..\..\sdk" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiAnimationPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiAnimation.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAnimation headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiAnimation - Win32 Debug"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MTd /W3 /GX /Zi /Od /I "..\..\..\sdk" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "_DEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiAnimationPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiAnimation.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAnimation headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiAnimation - Win32 Release DLL"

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
CPP=cl.exe
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIANIMATIONDLL_EXPORTS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "_MBCS" /D "_USRDLL" /D "NIANIMATION_EXPORT" /D "NIMAIN_IMPORT" /D "NISURFACE_IMPORT" /D "NISYSTEM_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiAnimationPCH.h" /FD /c
# SUBTRACT CPP /X
MTL=midl.exe
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386
# ADD LINK32 NiSystem12VC60.lib NiMain12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiAnimation12VC60.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiAnimation12VC60.lib" /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAnimation headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiAnimation - Win32 Debug DLL"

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
CPP=cl.exe
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIANIMATIONDLL_EXPORTS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "_DEBUG" /D "_MBCS" /D "_USRDLL" /D "NIANIMATION_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiAnimationPCH.h" /FD /GZ /c
MTL=midl.exe
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /pdbtype:sept
# ADD LINK32 NiSystem12VC60D.lib NiMain12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiAnimation12VC60D.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiAnimation12VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAnimation headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiAnimation - Win32 Release NiMemory"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiAnimationPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\ReleaseLib\NiAnimation.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NiAnimation.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAnimation headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiAnimation - Win32 Debug NiMemory"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Zi /Od /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "_DEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiAnimationPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\DebugLib\NiAnimation.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NiAnimation.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAnimation headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiAnimation - Win32 Release NiProfile"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "NIPROFILE" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiAnimationPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\ReleaseLib\NiAnimation.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NiAnimation.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAnimation headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiAnimation - Win32 VTune"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiAnimationPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\ReleaseLib\NiAnimation.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NiAnimation.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAnimation headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiAnimation - Win32 Release"
# Name "NiAnimation - Win32 Debug"
# Name "NiAnimation - Win32 Release DLL"
# Name "NiAnimation - Win32 Debug DLL"
# Name "NiAnimation - Win32 Release NiMemory"
# Name "NiAnimation - Win32 Debug NiMemory"
# Name "NiAnimation - Win32 Release NiProfile"
# Name "NiAnimation - Win32 VTune"
# Begin Group "Source Files"

# PROP Default_Filter "*.cpp"
# Begin Group "Source Files - AnimationKeys"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiAnimationKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBezFloatKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBezPosKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBezRotKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBoolKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiColorKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiEulerRotKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLinColorKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLinFloatKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLinPosKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLinRotKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPosKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiRotKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiStepBoolKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiStepColorKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiStepFloatKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiStepPosKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiStepRotKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTCBFloatKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTCBPosKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTCBRotKey.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTextKey.cpp
# End Source File
# End Group
# Begin Group "Source Files - AnimationData"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiBoolData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiColorData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMorphData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPosData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiRotData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTransformData.cpp
# End Source File
# End Group
# Begin Group "Source Files - Interpolators"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiBlendAccumTransformInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendBoolInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendColorInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendFloatInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendPoint3Interpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendQuaternionInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendTransformInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBoolInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBoolTimelineInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiColorInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiKeyBasedInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLookAtInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPathInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPoint3Interpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiQuaternionInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTransformInterpolator.cpp
# End Source File
# End Group
# Begin Group "Source Files - Controllers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiAlphaController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBoneLODController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBoolInterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiColorExtraDataController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiColorInterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiExtraDataController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFlipController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatExtraDataController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatInterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatsExtraDataController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiGeomMorpherController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiInterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLightColorController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMaterialColorController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMultiTargetTransformController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPoint3InterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiQuaternionInterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSingleInterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureTransformController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTransformController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiVisController.cpp
# End Source File
# End Group
# Begin Group "Source Files - Deprecated"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiFloatController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiKeyframeManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLookAtController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPathController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiRollController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSequence.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSequenceStreamHelper.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiUVController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiUVData.cpp
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiActorManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiAnimationPCH.cpp
# ADD CPP /Yc"NiAnimationPCH.h"
# End Source File
# Begin Source File

SOURCE=..\..\NiAnimationSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineBasisData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineColorInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineCompColorInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineCompFloatInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineCompPoint3Interpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineCompTransformInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineFloatInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplinePoint3Interpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineTransformInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiControllerManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiControllerSequence.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiInterpScalar.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiKFMTool.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiOldAnimationConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiQuatTransform.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiStringPalette.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTextKeyExtraData.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "*.h"
# Begin Group "Header Files - AnimationKeys"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiAnimationKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiAnimationKeyMacros.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBezFloatKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBezPosKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBezRotKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBoolKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiColorKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiEulerRotKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLinColorKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLinFloatKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLinPosKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLinRotKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPosKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiRotKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStepBoolKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStepColorKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStepFloatKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStepPosKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStepRotKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTCBFloatKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTCBPosKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTCBRotKey.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTextKey.h
# End Source File
# End Group
# Begin Group "Header Files - AnimationData"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiBoolData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiColorData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMorphData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPosData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiRotData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTransformData.h
# End Source File
# End Group
# Begin Group "Header Files - Interpolators"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiBlendAccumTransformInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendBoolInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendColorInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendFloatInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendPoint3Interpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendQuaternionInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendTransformInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBoolInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBoolTimelineInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiColorInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiKeyBasedInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLookAtInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPathInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPoint3Interpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiQuaternionInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTransformInterpolator.h
# End Source File
# End Group
# Begin Group "Header Files - Controllers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiAlphaController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBoneLODController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBoolInterpController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiColorExtraDataController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiColorInterpController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiExtraDataController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFlipController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatExtraDataController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatInterpController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatsExtraDataController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiGeomMorpherController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiInterpController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLightColorController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMaterialColorController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMultiTargetTransformController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPoint3InterpController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiQuaternionInterpController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSingleInterpController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureTransformController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTransformController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiVisController.h
# End Source File
# End Group
# Begin Group "Header Files - Deprecated"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiFloatController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiKeyframeManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLookAtController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPathController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiRollController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSequence.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSequenceStreamHelper.h
# End Source File
# Begin Source File

SOURCE=..\..\NiUVController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiUVData.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiActorManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiAnimation.h
# End Source File
# Begin Source File

SOURCE=..\..\NiAnimationLibType.h
# End Source File
# Begin Source File

SOURCE=..\..\NiAnimationPCH.h
# End Source File
# Begin Source File

SOURCE=..\..\NiAnimationSDM.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineBasis.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineBasisData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineColorInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineCompColorInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineCompFloatInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineCompPoint3Interpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineCompTransformInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineFit.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineFloatInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplinePoint3Interpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineTransformInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiControllerManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiControllerSequence.h
# End Source File
# Begin Source File

SOURCE=..\..\NiInterpScalar.h
# End Source File
# Begin Source File

SOURCE=..\..\NiKFMTool.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOldAnimationConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiQuatTransform.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSpline.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStringPalette.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTextKeyExtraData.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "*.inl"
# Begin Group "Inline Files - AnimationKeys"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiAnimationKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBezFloatKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBezPosKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBezRotKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBoolKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiColorKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiEulerRotKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiLinColorKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiLinFloatKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiLinPosKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiLinRotKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPosKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiRotKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiStepBoolKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiStepColorKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiStepFloatKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiStepPosKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiStepRotKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTCBFloatKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTCBPosKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTCBRotKey.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTextKey.inl
# End Source File
# End Group
# Begin Group "Inline Files - AnimationData"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiBoolData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiColorData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMorphData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPosData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiRotData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTransformData.inl
# End Source File
# End Group
# Begin Group "Inline Files - Interpolators"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiBlendAccumTransformInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBlendInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBoolInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiColorInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiLookAtInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPathInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPoint3Interpolator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiQuaternionInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTransformInterpolator.inl
# End Source File
# End Group
# Begin Group "Inline Files - Controllers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiBoneLODController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiExtraDataController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiFlipController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatsExtraDataController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiGeomMorpherController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiInterpController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiLightColorController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMaterialColorController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMultiTargetTransformController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureTransformController.inl
# End Source File
# End Group
# Begin Group "Inline Files - Deprecated"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiFloatController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiLookAtController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPathController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiRollController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSequence.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiUVController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiUVData.inl
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiActorManager.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineBasis.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBSplineFit.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiControllerManager.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiControllerSequence.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiKFMTool.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiQuatTransform.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiStringPalette.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTextKeyExtraData.inl
# End Source File
# End Group
# End Target
# End Project
