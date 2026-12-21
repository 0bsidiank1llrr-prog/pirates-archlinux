# Microsoft Developer Studio Project File - Name="NiCollision" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiCollision - Win32 PS2 EE Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiCollision.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiCollision.mak" CFG="NiCollision - Win32 PS2 EE Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiCollision - Win32 PS2 EE Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCollision - Win32 PS2 EE Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCollision - Win32 PS2 EE NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCollision - Win32 PS2 EE SnProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiCollision - Win32 PS2 EE DebugMemory" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=snCl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiCollision - Win32 PS2 EE Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiCollision___Win32_PS2_EE_Debug"
# PROP BASE Intermediate_Dir "NiCollision___Win32_PS2_EE_Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugGNU"
# PROP Intermediate_Dir "DebugGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /GZ /c
# ADD CPP /nologo /Od /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "_DEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\DebugGNU\NiCollision.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCollision headers to SDK
PostBuild_Cmds=if     exist     "..\..\..\sdk\PS2\Include"     (attrib     /S     -R     ..\..\..\sdk\PS2\Include\*)     ELSE     mkdir      "..\..\..\sdk\PS2\Include"    	copy      ..\Ni*.h      ..\..\..\sdk\PS2\Include\     	copy      ..\Ni*.inl      ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCollision - Win32 PS2 EE Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiCollision___Win32_PS2_EE_Release"
# PROP BASE Intermediate_Dir "NiCollision___Win32_PS2_EE_Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseGNU"
# PROP Intermediate_Dir "ReleaseGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /GZ /c
# ADD CPP /nologo /O2 /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\ReleaseGNU\NiCollision.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCollision headers to SDK
PostBuild_Cmds=if     exist     "..\..\..\sdk\PS2\Include"     (attrib     /S     -R     ..\..\..\sdk\PS2\Include\*)     ELSE     mkdir      "..\..\..\sdk\PS2\Include"    	copy      ..\Ni*.h      ..\..\..\sdk\PS2\Include\     	copy      ..\Ni*.inl      ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCollision - Win32 PS2 EE NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiCollision___Win32_PS2_EE_NiProfile"
# PROP BASE Intermediate_Dir "NiCollision___Win32_PS2_EE_NiProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "NiProfileGNU"
# PROP Intermediate_Dir "NiProfileGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /D "NIPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\NiProfileGNU\NiCollision.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\NiProfileGNU\NiCollision.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCollision headers to SDK
PostBuild_Cmds=if     exist     "..\..\..\sdk\PS2\Include"     (attrib     /S     -R     ..\..\..\sdk\PS2\Include\*)     ELSE     mkdir      "..\..\..\sdk\PS2\Include"    	copy      ..\Ni*.h      ..\..\..\sdk\PS2\Include\     	copy      ..\Ni*.inl      ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCollision - Win32 PS2 EE SnProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiCollision___Win32_PS2_EE_SnProfile"
# PROP BASE Intermediate_Dir "NiCollision___Win32_PS2_EE_SnProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "SnProfileGNU"
# PROP Intermediate_Dir "SnProfileGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /D "SNPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /debug /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\SnProfileGNU\NiCollision.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\SnProfileGNU\NiCollision.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCollision headers to SDK
PostBuild_Cmds=if     exist     "..\..\..\sdk\PS2\Include"     (attrib     /S     -R     ..\..\..\sdk\PS2\Include\*)     ELSE     mkdir      "..\..\..\sdk\PS2\Include"    	copy      ..\Ni*.h      ..\..\..\sdk\PS2\Include\     	copy      ..\Ni*.inl      ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiCollision - Win32 PS2 EE DebugMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiCollision___Win32_PS2_EE_DebugMemory"
# PROP BASE Intermediate_Dir "NiCollision___Win32_PS2_EE_DebugMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryGNU"
# PROP Intermediate_Dir "DebugMemoryGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /Od /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "_DEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /Od /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NI_USE_MEMORY_MANAGEMENT" /D "_DEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\DebugGNU\NiCollision.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\DebugMemoryGNU\NiCollision.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiCollision headers to SDK
PostBuild_Cmds=if     exist     "..\..\..\sdk\PS2\Include"     (attrib     /S     -R     ..\..\..\sdk\PS2\Include\*)     ELSE     mkdir      "..\..\..\sdk\PS2\Include"    	copy      ..\Ni*.h      ..\..\..\sdk\PS2\Include\     	copy      ..\Ni*.inl      ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiCollision - Win32 PS2 EE Debug"
# Name "NiCollision - Win32 PS2 EE Release"
# Name "NiCollision - Win32 PS2 EE NiProfile"
# Name "NiCollision - Win32 PS2 EE SnProfile"
# Name "NiCollision - Win32 PS2 EE DebugMemory"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\NiBoundingVolume.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBox.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBoxBV.cpp
# End Source File
# Begin Source File

SOURCE=..\NiCapsule.cpp
# End Source File
# Begin Source File

SOURCE=..\NiCapsuleBV.cpp
# End Source File
# Begin Source File

SOURCE=..\NiCollision.cpp
# End Source File
# Begin Source File

SOURCE=..\NiCollisionData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiCollisionGroup.cpp
# End Source File
# Begin Source File

SOURCE=..\NiCollisionSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\NiCollisionTraversals.cpp
# End Source File
# Begin Source File

SOURCE=..\NiCollisionUtils.cpp
# End Source File
# Begin Source File

SOURCE=..\NiDistPntPgm.cpp
# End Source File
# Begin Source File

SOURCE=..\NiDistPntPpd.cpp
# End Source File
# Begin Source File

SOURCE=..\NiDistPntSeg.cpp
# End Source File
# Begin Source File

SOURCE=..\NiDistPntTri.cpp
# End Source File
# Begin Source File

SOURCE=..\NiDistSegPgm.cpp
# End Source File
# Begin Source File

SOURCE=..\NiDistSegPpd.cpp
# End Source File
# Begin Source File

SOURCE=..\NiDistSegSeg.cpp
# End Source File
# Begin Source File

SOURCE=..\NiDistSegTri.cpp
# End Source File
# Begin Source File

SOURCE=..\NiDistTriPgm.cpp
# End Source File
# Begin Source File

SOURCE=..\NiDistTriTri.cpp
# End Source File
# Begin Source File

SOURCE=..\NiDrawableBV.cpp
# End Source File
# Begin Source File

SOURCE=..\NiHalfSpaceBV.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMinimize.cpp
# End Source File
# Begin Source File

SOURCE=..\NiOBBLeaf.cpp
# End Source File
# Begin Source File

SOURCE=..\NiOBBNode.cpp
# End Source File
# Begin Source File

SOURCE=..\NiOBBox.cpp
# End Source File
# Begin Source File

SOURCE=..\NiOBBRoot.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParallelepiped.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParallelogram.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPick.cpp
# End Source File
# Begin Source File

SOURCE=..\NiSegment.cpp
# End Source File
# Begin Source File

SOURCE=..\NiSphere.cpp
# End Source File
# Begin Source File

SOURCE=..\NiSphereBV.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTrigon.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTriIntersect.cpp
# End Source File
# Begin Source File

SOURCE=..\NiUnionBV.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\NiBoundingVolume.h
# End Source File
# Begin Source File

SOURCE=..\NiBox.h
# End Source File
# Begin Source File

SOURCE=..\NiBoxBV.h
# End Source File
# Begin Source File

SOURCE=..\NiBoxBVMacros.h
# End Source File
# Begin Source File

SOURCE=..\NiCapsule.h
# End Source File
# Begin Source File

SOURCE=..\NiCapsuleBV.h
# End Source File
# Begin Source File

SOURCE=..\NiCollision.h
# End Source File
# Begin Source File

SOURCE=..\NiCollisionData.h
# End Source File
# Begin Source File

SOURCE=..\NiCollisionGroup.h
# End Source File
# Begin Source File

SOURCE=..\NiCollisionLibType.h
# End Source File
# Begin Source File

SOURCE=..\NiCollisionSDM.h
# End Source File
# Begin Source File

SOURCE=..\NiCollisionTraversals.h
# End Source File
# Begin Source File

SOURCE=..\NiCollisionUtils.h
# End Source File
# Begin Source File

SOURCE=..\NiDrawableBV.h
# End Source File
# Begin Source File

SOURCE=..\NiHalfSpaceBV.h
# End Source File
# Begin Source File

SOURCE=..\NiMinimize.h
# End Source File
# Begin Source File

SOURCE=..\NiOBBLeaf.h
# End Source File
# Begin Source File

SOURCE=..\NiOBBNode.h
# End Source File
# Begin Source File

SOURCE=..\NiOBBox.h
# End Source File
# Begin Source File

SOURCE=..\NiOBBRoot.h
# End Source File
# Begin Source File

SOURCE=..\NiParallelepiped.h
# End Source File
# Begin Source File

SOURCE=..\NiParallelogram.h
# End Source File
# Begin Source File

SOURCE=..\NiPick.h
# End Source File
# Begin Source File

SOURCE=..\NiSegment.h
# End Source File
# Begin Source File

SOURCE=..\NiSphere.h
# End Source File
# Begin Source File

SOURCE=..\NiSphereBV.h
# End Source File
# Begin Source File

SOURCE=..\NiSqrDistance.h
# End Source File
# Begin Source File

SOURCE=..\NiTrigon.h
# End Source File
# Begin Source File

SOURCE=..\NiTriIntersect.h
# End Source File
# Begin Source File

SOURCE=..\NiUnionBV.h
# End Source File
# Begin Source File

SOURCE=.\PS2_in_VC.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\NiBoundingVolume.inl
# End Source File
# Begin Source File

SOURCE=..\NiBoxBV.inl
# End Source File
# Begin Source File

SOURCE=..\NiCapsuleBV.inl
# End Source File
# Begin Source File

SOURCE=..\NiCollisionData.inl
# End Source File
# Begin Source File

SOURCE=..\NiHalfSpaceBV.inl
# End Source File
# Begin Source File

SOURCE=..\NiOBBLeaf.inl
# End Source File
# Begin Source File

SOURCE=..\NiOBBNode.inl
# End Source File
# Begin Source File

SOURCE=..\NiOBBox.inl
# End Source File
# Begin Source File

SOURCE=..\NiOBBRoot.inl
# End Source File
# Begin Source File

SOURCE=..\NiPick.inl
# End Source File
# Begin Source File

SOURCE=..\NiSphereBV.inl
# End Source File
# Begin Source File

SOURCE=..\NiSqrDistance.inl
# End Source File
# Begin Source File

SOURCE=..\NiUnionBV.inl
# End Source File
# End Group
# End Target
# End Project
