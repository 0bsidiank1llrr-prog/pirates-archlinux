# Microsoft Developer Studio Project File - Name="NiCollision" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102
# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiCollision - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiCollision.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiCollision.mak" CFG="NiCollision - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiCollision - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCollision - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCollision - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiCollision - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiCollision - Win32 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCollision - Win32 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCollision - Win32 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCollision - Win32 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0

!IF  "$(CFG)" == "NiCollision - Win32 Release"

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
CPP=cl.exe
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiCollisionPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiCollision.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCollision headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCollision - Win32 Debug"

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
# ADD BASE CPP /nologo /W3 /GX /Z7 /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "_DEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiCollisionPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiCollision.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCollision headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCollision - Win32 Release DLL"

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
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NICOLLISIONDLL_EXPORTS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "_MBCS" /D "_USRDLL" /D "NICOLLISION_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiCollisionPCH.h" /FD /c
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
# ADD LINK32 NiSystem12VC60.lib NiMain12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiCollision12VC60.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiCollision12VC60.lib" /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCollision headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCollision - Win32 Debug DLL"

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
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NICOLLISIONDLL_EXPORTS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "_DEBUG" /D "_MBCS" /D "_USRDLL" /D "NICOLLISION_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiCollisionPCH.h" /FD /GZ /c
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
# ADD LINK32 NiSystem12VC60D.lib NiMain12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiCollision12VC60D.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiCollision12VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCollision headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCollision - Win32 Release NiMemory"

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
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiCollisionPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiCollision.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NiCollision.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCollision headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCollision - Win32 Debug NiMemory"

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
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "_DEBUG" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiCollisionPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\DebugLib\NiCollision.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NiCollision.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCollision headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCollision - Win32 Release NiProfile"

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
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "NIPROFILE" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiCollisionPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiCollision.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NiCollision.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCollision headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCollision - Win32 VTune"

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
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "NI_USE_PCH" /D "WIN32" /D "_WINDOWS" /D "STRICT" /Yu"NiCollisionPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NiCollision.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NiCollision.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCollision headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiCollision - Win32 Release"
# Name "NiCollision - Win32 Debug"
# Name "NiCollision - Win32 Release DLL"
# Name "NiCollision - Win32 Debug DLL"
# Name "NiCollision - Win32 Release NiMemory"
# Name "NiCollision - Win32 Debug NiMemory"
# Name "NiCollision - Win32 Release NiProfile"
# Name "NiCollision - Win32 VTune"
# Begin Group "Source Files"

# PROP Default_Filter "*.cpp"
# Begin Source File

SOURCE=..\..\NiBoundingVolume.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBox.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiBoxBV.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCapsule.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCapsuleBV.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCollision.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionGroup.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionPCH.cpp
# ADD CPP /Yc"NiCollisionPCH.h"
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionTraversals.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionUtils.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDistPntPgm.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDistPntPpd.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDistPntSeg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDistPntTri.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDistSegPgm.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDistSegPpd.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDistSegSeg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDistSegTri.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDistTriPgm.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDistTriTri.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDrawableBV.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiHalfSpaceBV.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiMinimize.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiOBBLeaf.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiOBBNode.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiOBBox.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiOBBRoot.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParallelepiped.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiParallelogram.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiPick.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSegment.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSphere.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiSphereBV.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTrigon.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiTriIntersect.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiUnionBV.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "*.h"
# Begin Source File

SOURCE=..\..\NiBoundingVolume.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBox.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBoxBV.h
# End Source File
# Begin Source File

SOURCE=..\..\NiBoxBVMacros.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCapsule.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCapsuleBV.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCollision.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionGroup.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionLibType.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionPCH.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionSDM.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionTraversals.h
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionUtils.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDrawableBV.h
# End Source File
# Begin Source File

SOURCE=..\..\NiHalfSpaceBV.h
# End Source File
# Begin Source File

SOURCE=..\..\NiMinimize.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOBBLeaf.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOBBNode.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOBBox.h
# End Source File
# Begin Source File

SOURCE=..\..\NiOBBRoot.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParallelepiped.h
# End Source File
# Begin Source File

SOURCE=..\..\NiParallelogram.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPick.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSegment.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSphere.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSphereBV.h
# End Source File
# Begin Source File

SOURCE=..\..\NiSqrDistance.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTrigon.h
# End Source File
# Begin Source File

SOURCE=..\..\NiTriIntersect.h
# End Source File
# Begin Source File

SOURCE=..\..\NiUnionBV.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\..\NiBoundingVolume.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiBoxBV.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiCapsuleBV.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiCollisionData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiHalfSpaceBV.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiOBBLeaf.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiOBBNode.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiOBBox.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiOBBRoot.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiPick.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSphereBV.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiSqrDistance.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiUnionBV.inl
# End Source File
# End Group
# End Target
# End Project
