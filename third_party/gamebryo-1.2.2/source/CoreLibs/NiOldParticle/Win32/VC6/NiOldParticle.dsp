# Microsoft Developer Studio Project File - Name="NiOldParticle" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102
# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiOldParticle - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiOldParticle.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiOldParticle.mak" CFG="NiOldParticle - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiOldParticle - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiOldParticle - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiOldParticle - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiOldParticle - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiOldParticle - Win32 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiOldParticle - Win32 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiOldParticle - Win32 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiOldParticle - Win32 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0

!IF  "$(CFG)" == "NiOldParticle - Win32 Release"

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
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MTd /W3 /GX /Zi /Od /I "..\..\..\sdk" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "NDEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiOldParticlePCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\NiOldParticleD.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiOldParticle.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiOldParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOldParticle - Win32 Debug"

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
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MTd /W3 /GX /Zi /Od /I "..\..\..\sdk" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "_DEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiOldParticlePCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\NiOldParticleD.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiOldParticle.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiOldParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOldParticle - Win32 Release DLL"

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
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIOLDPARTICLEDLL_EXPORTS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "NDEBUG" /D "_MBCS" /D "_USRDLL" /D "NIOLDPARTICLE_EXPORT" /D "NIMAIN_IMPORT" /D "NISURFACE_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiOldParticlePCH.h" /FD /c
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
# ADD LINK32 NiSystem12VC60.lib NiMain12VC60.lib NiAnimation12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiOldParticle12VC60.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiOldParticle12VC60.lib" /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiOldParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOldParticle - Win32 Debug DLL"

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
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIOLDPARTICLEDLL_EXPORTS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "_DEBUG" /D "_MBCS" /D "_USRDLL" /D "NIOLDPARTICLE_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIANIMATION_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiOldParticlePCH.h" /FD /GZ /c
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
# ADD LINK32 NiSystem12VC60D.lib NiMain12VC60D.lib NiAnimation12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiOldParticle12VC60D.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiOldParticle12VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiOldParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOldParticle - Win32 Release NiMemory"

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
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "NDEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiOldParticlePCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\ReleaseLib\NiOldParticle.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NiOldParticle.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiOldParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOldParticle - Win32 Debug NiMemory"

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
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Zi /Od /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "_DEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiOldParticlePCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\DebugLib\NiOldParticle.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NiOldParticle.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiOldParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOldParticle - Win32 Release NiProfile"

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
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "NDEBUG" /D "NIPROFILE" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiOldParticlePCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\ReleaseLib\NiOldParticle.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NiOldParticle.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiOldParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOldParticle - Win32 VTune"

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
MTL=midl.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /I "..\..\..\NiAnimation" /D "NDEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiOldParticlePCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\..\sdk\Win32\ReleaseLib\NiOldParticle.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NiOldParticle.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiOldParticle headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiOldParticle - Win32 Release"
# Name "NiOldParticle - Win32 Debug"
# Name "NiOldParticle - Win32 Release DLL"
# Name "NiOldParticle - Win32 Debug DLL"
# Name "NiOldParticle - Win32 Release NiMemory"
# Name "NiOldParticle - Win32 Debug NiMemory"
# Name "NiOldParticle - Win32 Release NiProfile"
# Name "NiOldParticle - Win32 VTune"
# Begin Group "Source Files"

# PROP Default_Filter "*.cpp"
# Begin Source File

SOURCE=..\..\NiEmitterModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiGravity.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiOldParticlePCH.cpp
# ADD CPP /Yc"NiOldParticlePCH.h"
# End Source File
# Begin Source File

SOURCE=..\..\NiOldParticleSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleBomb.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleCollider.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleColorModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleGrowFade.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleMeshModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleRotation.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleSystemController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPlanarCollider.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSphericalCollider.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "*.h"
# Begin Source File

SOURCE=..\..\NiEmitterModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiGravity.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOldParticle.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOldParticleLibType.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOldParticlePCH.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOldParticleSDM.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleBomb.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleCollider.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleColorModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleGrowFade.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleMeshModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleModifier.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleRotation.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleSystemController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPerParticleData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPlanarCollider.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSphericalCollider.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "*.inl"
# Begin Source File

SOURCE=..\..\NiEmitterModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiGravity.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleBomb.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleCollider.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleColorModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleGrowFade.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleMeshModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleModifier.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleRotation.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleSystemController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPlanarCollider.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSphericalCollider.inl
# End Source File
# End Group
# End Target
# End Project
