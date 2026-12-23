# Microsoft Developer Studio Project File - Name="NiMain" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102
# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiMain - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiMain.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiMain.mak" CFG="NiMain - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiMain - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiMain - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiMain - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiMain - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiMain - Win32 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiMain - Win32 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiMain - Win32 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiMain - Win32 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0

!IF  "$(CFG)" == "NiMain - Win32 Release"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MTd /W3 /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiMainPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409 /i "../../sdk/Win32"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\sdk\NiMainD.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiMain.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiMain headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMain - Win32 Debug"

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
# ADD BASE CPP /nologo /G5 /MTd /W3 /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "_DEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiMainPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\sdk\NiMainD.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiMain.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiMain headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMain - Win32 Release DLL"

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
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIMAINDLL_EXPORTS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "_MBCS" /D "_USRDLL" /D "NIMAIN_EXPORT" /D "NISYSTEM_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiMainPCH.h" /FD /c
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
# ADD LINK32 NiSystem12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiMain12VC60.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiMain12VC60.lib" /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiMain headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMain - Win32 Debug DLL"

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
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIMAINDLL_EXPORTS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "_DEBUG" /D "_MBCS" /D "_USRDLL" /D "NIMAIN_EXPORT" /D "NISYSTEM_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiMainPCH.h" /FD /GZ /c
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
# ADD LINK32 NiSystem12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiMain12VC60D.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiMain12VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiMain headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMain - Win32 Release NiMemory"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiMainPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /i "../../sdk/Win32"
# ADD RSC /l 0x409 /i "../../sdk/Win32"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiMain.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NiMain.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiMain headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMain - Win32 Debug NiMemory"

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
# ADD BASE CPP /nologo /G5 /MD /W3 /Zi /Od /I ".\\" /I "..\\" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "_DEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiMainPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\DebugLib\NiMain.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NiMain.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiMain headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMain - Win32 Release NiProfile"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "NIPROFILE" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiMainPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /i "../../sdk/Win32"
# ADD RSC /l 0x409 /i "../../sdk/Win32"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiMain.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NiMain.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiMain headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiMain - Win32 VTune"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "STRICT" /YX /Zl /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiMainPCH.h" /Zl /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /i "../../sdk/Win32"
# ADD RSC /l 0x409 /i "../../sdk/Win32"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiMain.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NiMain.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiMain headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiMain - Win32 Release"
# Name "NiMain - Win32 Debug"
# Name "NiMain - Win32 Release DLL"
# Name "NiMain - Win32 Debug DLL"
# Name "NiMain - Win32 Release NiMemory"
# Name "NiMain - Win32 Debug NiMemory"
# Name "NiMain - Win32 Release NiProfile"
# Name "NiMain - Win32 VTune"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\..\NiAccumulator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiAlphaAccumulator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiAlphaProperty.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiAmbientLight.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiAVObject.cpp
# End Source File
# Begin Source File

SOURCE=..\NiAVObject_Win32.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiAVObjectPalette.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBackToFrontAccumulator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBillboardNode.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBinaryExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBltSource.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBMPReader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBooleanExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBound.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBound_Win32.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBSPNode.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCamera.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionObject.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiColor.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiColorExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCompUtility.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDDSReader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDefaultAVObjectPalette.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDevImageConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDirectionalLight.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDitherProperty.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDynamicEffect.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDynamicEffectState.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatsExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFogProperty.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiFrustum.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometry.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiGeometryGroupManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiImageConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiIntegerExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiIntegersExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLight.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLines.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLinesData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLODData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiLODNode.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMainPCH.cpp
# ADD CPP /Yc"NiMainPCH.h"
# End Source File
# Begin Source File

SOURCE=..\..\NiMainSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMaterialProperty.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMath.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMatrix3.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiNIFImageReader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiNode.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiObject.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectGroup.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectNET.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPalette.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleMeshes.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleMeshesData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticles.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParticlesData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPixelData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPixelData_Win32.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPixelFormat.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPlane.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPoint2.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPoint3.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPoint3_Win32.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPointLight.cpp
# End Source File
# Begin Source File

SOURCE=..\NiProcessor.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiProfile.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiProperty.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPropertyState.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiQuaternion.cpp
# End Source File
# Begin Source File

SOURCE=..\NiQuaternion_Win32.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiRangeLODData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiRefObject.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiRenderedCubeMap.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiRenderedTexture.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiRenderer.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiRendererSpecificProperty.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiRTTI.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSCMExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenGeometry.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenGeometryData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenLODData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenPolygon.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenSpaceCamera.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenTexture.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSGIReader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiShadeProperty.cpp
# End Source File
# Begin Source File

SOURCE=..\NiShader.cpp
# End Source File
# Begin Source File

SOURCE=..\NiShaderAttributeDesc.cpp
# End Source File
# Begin Source File

SOURCE=..\NiShaderDesc.cpp
# End Source File
# Begin Source File

SOURCE=..\NiShaderDescBase.cpp
# End Source File
# Begin Source File

SOURCE=..\NiShaderFactory.cpp
# End Source File
# Begin Source File

SOURCE=..\NiShaderLibrary.cpp
# End Source File
# Begin Source File

SOURCE=..\NiShaderLibraryDesc.cpp
# End Source File
# Begin Source File

SOURCE=..\NiShaderRequirementDesc.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSkinData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSkinInstance.cpp
# End Source File
# Begin Source File

SOURCE=..\NiSkinInstance_Win32.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSkinPartition.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSortAdjustNode.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSourceCubeMap.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSourceTexture.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSpecularProperty.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSpotLight.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiStencilProperty.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiStream.cpp
# End Source File
# Begin Source File

SOURCE=..\NiStream_Win32.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiStringExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiStringsExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSwitchNode.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSwitchStringExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTexture.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureAccumulator.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureCodec.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureEffect.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureTransform.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTexturingProperty.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTGAReader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTimeController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTPointerAllocator.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# Begin Source File

SOURCE=..\..\NiTransform.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTriBasedGeom.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTriBasedGeomData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTriShape.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTriShapeData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTriShapeData_Win32.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTriShapeDynamicData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTriStrips.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTriStripsData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTriStripsData_Win32.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiVectorExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiVertexColorProperty.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiVertWeightsExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiViewerStrings.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiWireframeProperty.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiZBufferProperty.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\..\NiAccumulator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiAlphaAccumulator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiAlphaProperty.h
# End Source File
# Begin Source File

SOURCE=..\..\NiAmbientLight.h
# End Source File
# Begin Source File

SOURCE=..\..\NiAVObject.h
# End Source File
# Begin Source File

SOURCE=..\..\NiAVObjectPalette.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBackToFrontAccumulator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBillboardNode.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBinaryExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBltSource.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBMPReader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBool.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBooleanExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBound.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBSPNode.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCamera.h
# End Source File
# Begin Source File

SOURCE=..\..\NiClone.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCloningProcess.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionObject.h
# End Source File
# Begin Source File

SOURCE=..\..\NiColor.h
# End Source File
# Begin Source File

SOURCE=..\..\NiColorExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCompUtility.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDDSReader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDefaultAVObjectPalette.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDevImageConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDirectionalLight.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDitherProperty.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDynamicEffect.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDynamicEffectState.h
# End Source File
# Begin Source File

SOURCE=..\..\NiExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFlags.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatsExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFogProperty.h
# End Source File
# Begin Source File

SOURCE=..\..\NiFrustum.h
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometry.h
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryData.h
# End Source File
# Begin Source File

SOURCE=..\NiGeometryGroupManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiImageConverter.h
# End Source File
# Begin Source File

SOURCE=..\..\NiImageReader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiIntegerExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiIntegersExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLight.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLines.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLinesData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLODData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiLODNode.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMain.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMainLibType.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMainPCH.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMainSDM.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMaterialProperty.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMath.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMatrix3.h
# End Source File
# Begin Source File

SOURCE=..\..\NiNIFImageReader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiNode.h
# End Source File
# Begin Source File

SOURCE=..\..\NiObject.h
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectGroup.h
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectNET.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPalette.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleMeshes.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleMeshesData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticles.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParticlesData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPixelData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPixelFormat.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPlane.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPoint2.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPoint3.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPointLight.h
# End Source File
# Begin Source File

SOURCE=..\NiProcessor.h
# End Source File
# Begin Source File

SOURCE=..\..\NiProfile.h
# End Source File
# Begin Source File

SOURCE=..\..\NiProperty.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPropertyState.h
# End Source File
# Begin Source File

SOURCE=..\..\NiQuaternion.h
# End Source File
# Begin Source File

SOURCE=..\..\NiRangeLODData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiRect.h
# End Source File
# Begin Source File

SOURCE=..\..\NiRefObject.h
# End Source File
# Begin Source File

SOURCE=..\..\NiRenderedCubeMap.h
# End Source File
# Begin Source File

SOURCE=..\..\NiRenderedTexture.h
# End Source File
# Begin Source File

SOURCE=..\..\NiRenderer.h
# End Source File
# Begin Source File

SOURCE=..\..\NiRendererSpecificProperty.h
# End Source File
# Begin Source File

SOURCE=..\..\NiRTTI.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSCMExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenGeometry.h
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenGeometryData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenLODData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenPolygon.h
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenSpaceCamera.h
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenTexture.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSGIReader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiShadeProperty.h
# End Source File
# Begin Source File

SOURCE=..\NiShader.h
# End Source File
# Begin Source File

SOURCE=..\NiShaderAttributeDesc.h
# End Source File
# Begin Source File

SOURCE=..\NiShaderDesc.h
# End Source File
# Begin Source File

SOURCE=..\NiShaderDescBase.h
# End Source File
# Begin Source File

SOURCE=..\NiShaderError.h
# End Source File
# Begin Source File

SOURCE=..\NiShaderFactory.h
# End Source File
# Begin Source File

SOURCE=..\NiShaderLibrary.h
# End Source File
# Begin Source File

SOURCE=..\NiShaderLibraryDesc.h
# End Source File
# Begin Source File

SOURCE=..\NiShaderRequirementDesc.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSkinData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSkinInstance.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSkinPartition.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSmartPointer.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSortAdjustNode.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSourceCubeMap.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSourceTexture.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSpecularProperty.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSpotLight.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStencilProperty.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStopWatch.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStream.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStreamMacros.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStringExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStringsExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSwitchNode.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSwitchStringExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTAbstractPoolAllocator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTArray.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTDefaultAllocator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTexture.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureAccumulator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureCodec.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureEffect.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTexturePalette.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureTransform.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTexturingProperty.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTGAReader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTimeController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTList.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTListBase.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTMap.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTMapBase.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTObjectAllocator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTObjectList.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTPointerAllocator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTPointerList.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTPointerListBase.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTPointerMap.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTPool.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTQueue.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTransform.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTriBasedGeom.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTriBasedGeomData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTriShape.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTriShapeData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTriShapeDynamicData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTriStrips.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTriStripsData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTSet.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTStringMap.h
# End Source File
# Begin Source File

SOURCE=..\..\NiVectorExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiVertexColorProperty.h
# End Source File
# Begin Source File

SOURCE=..\..\NiVertWeightsExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiViewerStrings.h
# End Source File
# Begin Source File

SOURCE=..\..\NiWireframeProperty.h
# End Source File
# Begin Source File

SOURCE=..\..\NiZBufferProperty.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\..\NiAlphaAccumulator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiAlphaProperty.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiAmbientLight.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiAVObject.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBackToFrontAccumulator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBillboardNode.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBinaryExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBltSource.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBooleanExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBound.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBSPNode.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiCamera.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiColor.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiColorExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDefaultAVObjectPalette.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDevImageConverter.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDirectionalLight.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDitherProperty.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDynamicEffect.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDynamicEffectState.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiFloatsExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiFogProperty.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometry.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryData.inl
# End Source File
# Begin Source File

SOURCE=..\NiGeometryGroupManager.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiIntegerExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiIntegersExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiLight.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiLines.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiLinesData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiLODNode.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiMaterialProperty.inl
# End Source File
# Begin Source File

SOURCE=..\NiMath.inl
# End Source File
# Begin Source File

SOURCE=..\NiMatrix3.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiNode.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectGroup.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiObjectNET.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPalette.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleMeshes.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiParticleMeshesData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiParticles.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiParticlesData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPixelData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPixelFormat.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPlane.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPoint2.inl
# End Source File
# Begin Source File

SOURCE=..\NiPoint3.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPointLight.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiProperty.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPropertyState.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiQuaternion.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiRangeLODData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiRect.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiRefObject.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiRenderedCubeMap.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiRenderedTexture.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiRenderer.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiRendererSpecificProperty.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSCMExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenGeometry.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenGeometryData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenLODData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenPolygon.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenSpaceCamera.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiScreenTexture.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiShadeProperty.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSkinData.inl
# End Source File
# Begin Source File

SOURCE=..\NiSkinInstance.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSkinPartition.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSortAdjustNode.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSourceCubeMap.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSourceTexture.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSpecularProperty.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSpotLight.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiStencilProperty.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiStopWatch.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiStream.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiStringExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiStringsExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSwitchNode.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSwitchStringExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTAbstractPoolAllocator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTArray.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTexture.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureAccumulator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureEffect.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTexturePalette.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTextureTransform.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTexturingProperty.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTimeController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTListBase.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTMap.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTMapBase.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTObjectAllocator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTObjectList.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTPointerAllocator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTPointerListBase.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTPointerMap.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTPool.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTQueue.inl
# End Source File
# Begin Source File

SOURCE=..\NiTransform.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTriBasedGeom.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTriBasedGeomData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTriShape.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTriShapeData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTriShapeDynamicData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTriStripsData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTSet.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiTStringMap.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiVectorExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiVertexColorProperty.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiVertWeightsExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiWireframeProperty.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiZBufferProperty.inl
# End Source File
# End Group
# End Target
# End Project
