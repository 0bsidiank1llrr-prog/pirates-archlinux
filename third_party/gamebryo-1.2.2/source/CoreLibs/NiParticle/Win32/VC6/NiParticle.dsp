# Microsoft Developer Studio Project File - Name="NiParticle" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102
# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiParticle - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiParticle.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiParticle.mak" CFG="NiParticle - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiParticle - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiParticle - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiParticle - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiParticle - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiParticle - Win32 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiParticle - Win32 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiParticle - Win32 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiParticle - Win32 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0

!IF  "$(CFG)" == "NiParticle - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "ReleaseLib"
# PROP BASE Intermediate_Dir "ReleaseLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseLib"
# PROP Intermediate_Dir "ReleaseLib"
# PROP Target_Dir ""
LINK32=link.exe
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MTd /W3 /GX /Zi /Od /I "..\..\..\sdk" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "NDEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiParticlePCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\NiParticleD.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiParticle.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiParticle - Win32 Debug"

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
LINK32=link.exe
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MTd /W3 /GX /Zi /Od /I "..\..\..\sdk" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "_DEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiParticlePCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\NiParticleD.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiParticle.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiParticle - Win32 Release DLL"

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
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIPARTICLEDLL_EXPORTS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "NDEBUG" /D "_MBCS" /D "_USRDLL" /D "NIPARTICLE_EXPORT" /D "NIMAIN_IMPORT" /D "NISURFACE_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiParticlePCH.h" /FD /c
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
# ADD LINK32 NiSystem12VC60.lib NiMain12VC60.lib NiAnimation12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiParticle12VC60.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiParticle12VC60.lib" /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiParticle - Win32 Debug DLL"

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
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIPARTICLEDLL_EXPORTS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "_DEBUG" /D "_MBCS" /D "_USRDLL" /D "NIPARTICLE_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiParticlePCH.h" /FD /GZ /c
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
# ADD LINK32 NiSystem12VC60D.lib NiMain12VC60D.lib NiAnimation12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiParticle12VC60D.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiParticle12VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiParticle - Win32 Release NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "ReleaseMemoryLib"
# PROP BASE Intermediate_Dir "ReleaseMemoryLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseMemoryLib"
# PROP Intermediate_Dir "ReleaseMemoryLib"
# PROP Target_Dir ""
LINK32=link.exe
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "NDEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiParticlePCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\ReleaseLib\NiParticle.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NiParticle.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiParticle - Win32 Debug NiMemory"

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
LINK32=link.exe
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Zi /Od /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "_DEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiParticlePCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\DebugLib\NiParticle.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NiParticle.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiParticle - Win32 Release NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "ReleaseProfileLib"
# PROP BASE Intermediate_Dir "ReleaseProfileLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseProfileLib"
# PROP Intermediate_Dir "ReleaseProfileLib"
# PROP Target_Dir ""
LINK32=link.exe
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "NDEBUG" /D "NIPROFILE" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiParticlePCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\ReleaseLib\NiParticle.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NiParticle.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiParticle - Win32 VTune"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "VTuneLib"
# PROP BASE Intermediate_Dir "VTuneLib"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "VTuneLib"
# PROP Intermediate_Dir "VTuneLib"
# PROP Target_Dir ""
LINK32=link.exe
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "NDEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiParticlePCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\ReleaseLib\NiParticle.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NiParticle.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiParticle - Win32 Release"
# Name "NiParticle - Win32 Debug"
# Name "NiParticle - Win32 Release DLL"
# Name "NiParticle - Win32 Debug DLL"
# Name "NiParticle - Win32 Release NiMemory"
# Name "NiParticle - Win32 Debug NiMemory"
# Name "NiParticle - Win32 Release NiProfile"
# Name "NiParticle - Win32 VTune"
# Begin Group "Source Files"

# PROP Default_Filter "*.cpp"
# Begin Group "Source Files - Deprecated"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiPSysEmitterCtlrData.cpp
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiMeshParticleSystem.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMeshPSysData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleInfo.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticlePCH.cpp
# ADD CPP /Yc"NiParticlePCH.h"
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleSystem.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysAgeDeathModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysAirFieldAirFrictionCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysAirFieldInheritVelocityCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysAirFieldModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysAirFieldSpreadCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysBombModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysBoundUpdateModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysBoxEmitter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysCollider.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysColliderManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysColorModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysCylinderEmitter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysDragFieldModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysDragModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitterCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitterDeclinationCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitterInitialRadiusCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitterLifeSpanCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitterPlanarAngleCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitterSpeedCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysFieldAttenuationCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysFieldMagnitudeCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysFieldMaxDistanceCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysFieldModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysGravityFieldModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysGravityModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysGravityStrengthCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysGrowFadeModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysMeshEmitter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysMeshUpdateModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifierActiveCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifierBoolCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifierCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifierFloatCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysPlanarCollider.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysPositionModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysRadialFieldModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysResetOnLoopCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysRotationModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysSpawnModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysSphereEmitter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysSphericalCollider.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysTurbulenceFieldModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysUpdateCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysVolumeEmitter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysVortexFieldModifier.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "*.h"
# Begin Group "Header Files - Deprecated"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiPSysEmitterCtlrData.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiMeshParticleSystem.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMeshPSysData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticle.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleInfo.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleLibType.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticlePCH.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleSDM.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleSystem.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysAgeDeathModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysAirFieldAirFrictionCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysAirFieldInheritVelocityCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysAirFieldModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysAirFieldSpreadCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysBombModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysBoundUpdateModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysBoxEmitter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysCollider.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysColliderManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysColorModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysCylinderEmitter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysDragFieldModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysDragModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitterCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitterDeclinationCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitterInitialRadiusCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitterLifeSpanCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitterPlanarAngleCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitterSpeedCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysFieldAttenuationCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysFieldMagnitudeCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysFieldMaxDistanceCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysFieldModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysGravityFieldModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysGravityModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysGravityStrengthCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysGrowFadeModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysMeshEmitter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysMeshUpdateModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifierActiveCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifierBoolCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifierCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifierFloatCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysPlanarCollider.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysPositionModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysRadialFieldModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysResetOnLoopCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysRotationModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysSpawnModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysSphereEmitter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysSphericalCollider.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysTurbulenceFieldModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysUpdateCtlr.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysVolumeEmitter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysVortexFieldModifier.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "*.inl"
# Begin Group "Inline Files - Deprecated"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\NiPSysEmitterCtlrData.inl
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\NiMeshPSysData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleSystem.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysAgeDeathModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysAirFieldModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysBombModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysBoundUpdateModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysBoxEmitter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysCollider.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysColliderManager.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysColorModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysCylinderEmitter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysDragFieldModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysDragModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysEmitterCtlr.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysFieldModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysGravityFieldModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysGravityModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysGrowFadeModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysMeshEmitter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysMeshUpdateModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifierActiveCtlr.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifierBoolCtlr.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifierCtlr.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysModifierFloatCtlr.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysPlanarCollider.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysRadialFieldModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysRotationModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysSpawnModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysSphereEmitter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysSphericalCollider.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysTurbulenceFieldModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysVolumeEmitter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPSysVortexFieldModifier.inl
# End Source File
# End Group
# End Target
# End Project
