# Microsoft Developer Studio Project File - Name="NiSystem" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiSystem - Win32 PS2 EE Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiSystem.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiSystem.mak" CFG="NiSystem - Win32 PS2 EE Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiSystem - Win32 PS2 EE Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiSystem - Win32 PS2 EE Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiSystem - Win32 PS2 EE NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiSystem - Win32 PS2 EE SnProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiSystem - Win32 PS2 EE DebugMemory" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=snCl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiSystem - Win32 PS2 EE Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiSystem___Win32_PS2_EE_Debug"
# PROP BASE Intermediate_Dir "NiSystem___Win32_PS2_EE_Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugGNU"
# PROP Intermediate_Dir "DebugGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /GZ /c
# ADD CPP /nologo /Od /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "_DEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\DebugGNU\NiSystem.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiSystem headers to SDK
PostBuild_Cmds=if       exist       "..\..\..\sdk\PS2\Include"       (attrib       /S       -R       ..\..\..\sdk\PS2\Include\*)       ELSE       mkdir       "..\..\..\sdk\PS2\Include"      	copy        ..\Ni*.h        ..\..\..\sdk\PS2\Include\       	copy        Ni*.h        ..\..\..\sdk\PS2\Include\       	copy        ..\Ni*.inl        ..\..\..\sdk\PS2\Include\       	copy        Ni*.inl        ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiSystem - Win32 PS2 EE Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiSystem___Win32_PS2_EE_Release"
# PROP BASE Intermediate_Dir "NiSystem___Win32_PS2_EE_Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseGNU"
# PROP Intermediate_Dir "ReleaseGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /GZ /c
# ADD CPP /nologo /O2 /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\ReleaseGNU\NiSystem.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiSystem headers to SDK
PostBuild_Cmds=if       exist       "..\..\..\sdk\PS2\Include"       (attrib       /S       -R       ..\..\..\sdk\PS2\Include\*)       ELSE       mkdir       "..\..\..\sdk\PS2\Include"      	copy        ..\Ni*.h        ..\..\..\sdk\PS2\Include\       	copy        Ni*.h        ..\..\..\sdk\PS2\Include\       	copy        ..\Ni*.inl        ..\..\..\sdk\PS2\Include\       	copy        Ni*.inl        ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiSystem - Win32 PS2 EE NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiSystem___Win32_PS2_EE_NiProfile"
# PROP BASE Intermediate_Dir "NiSystem___Win32_PS2_EE_NiProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "NiProfileGNU"
# PROP Intermediate_Dir "NiProfileGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /D "NIPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\NiProfileGNU\NiSystem.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\NiProfileGNU\NiSystem.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiSystem headers to SDK
PostBuild_Cmds=if       exist       "..\..\..\sdk\PS2\Include"       (attrib       /S       -R       ..\..\..\sdk\PS2\Include\*)       ELSE       mkdir       "..\..\..\sdk\PS2\Include"      	copy        ..\Ni*.h        ..\..\..\sdk\PS2\Include\       	copy        Ni*.h        ..\..\..\sdk\PS2\Include\       	copy        ..\Ni*.inl        ..\..\..\sdk\PS2\Include\       	copy        Ni*.inl        ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiSystem - Win32 PS2 EE SnProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiSystem___Win32_PS2_EE_SnProfile"
# PROP BASE Intermediate_Dir "NiSystem___Win32_PS2_EE_SnProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "SnProfileGNU"
# PROP Intermediate_Dir "SnProfileGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /D "SNPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /debug /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\SnProfileGNU\NiSystem.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\SnProfileGNU\NiSystem.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiSystem headers to SDK
PostBuild_Cmds=if       exist       "..\..\..\sdk\PS2\Include"       (attrib       /S       -R       ..\..\..\sdk\PS2\Include\*)       ELSE       mkdir       "..\..\..\sdk\PS2\Include"      	copy        ..\Ni*.h        ..\..\..\sdk\PS2\Include\       	copy        Ni*.h        ..\..\..\sdk\PS2\Include\       	copy        ..\Ni*.inl        ..\..\..\sdk\PS2\Include\       	copy        Ni*.inl        ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiSystem - Win32 PS2 EE DebugMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiSystem___Win32_PS2_EE_DebugMemory"
# PROP BASE Intermediate_Dir "NiSystem___Win32_PS2_EE_DebugMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryGNU"
# PROP Intermediate_Dir "DebugMemoryGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /Od /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "_DEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /Od /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NI_USE_MEMORY_MANAGEMENT" /D "_DEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\DebugGNU\NiSystem.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\DebugMemoryGNU\NiSystem.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiSystem headers to SDK
PostBuild_Cmds=if       exist       "..\..\..\sdk\PS2\Include"       (attrib       /S       -R       ..\..\..\sdk\PS2\Include\*)       ELSE       mkdir       "..\..\..\sdk\PS2\Include"      	copy        ..\Ni*.h        ..\..\..\sdk\PS2\Include\       	copy        Ni*.h        ..\..\..\sdk\PS2\Include\       	copy        ..\Ni*.inl        ..\..\..\sdk\PS2\Include\       	copy        Ni*.inl        ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiSystem - Win32 PS2 EE Debug"
# Name "NiSystem - Win32 PS2 EE Release"
# Name "NiSystem - Win32 PS2 EE NiProfile"
# Name "NiSystem - Win32 PS2 EE SnProfile"
# Name "NiSystem - Win32 PS2 EE DebugMemory"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\NiBinaryStream.cpp
# End Source File
# Begin Source File

SOURCE=.\NiCriticalSection.cpp
# End Source File
# Begin Source File

SOURCE=..\NiFile.cpp
# End Source File
# Begin Source File

SOURCE=.\NiFile_PS2.cpp
# End Source File
# Begin Source File

SOURCE=.\NiFilename.cpp
# End Source File
# Begin Source File

SOURCE=..\NiLog.cpp
# End Source File
# Begin Source File

SOURCE=.\NiLog_PS2.cpp
# End Source File
# Begin Source File

SOURCE=..\NiLogBehavior.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMemManager.cpp
# End Source File
# Begin Source File

SOURCE=.\NiMemManager_PS2.cpp
# End Source File
# Begin Source File

SOURCE=.\NiMemStream.cpp
# End Source File
# Begin Source File

SOURCE=.\NiMessageBox.cpp
# End Source File
# Begin Source File

SOURCE=.\NiPS2Allocator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiSearchPath.cpp
# End Source File
# Begin Source File

SOURCE=..\NiStaticDataManager.cpp
# End Source File
# Begin Source File

SOURCE=.\NiSystem.cpp
# End Source File
# Begin Source File

SOURCE=..\NiSystemSDM.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=.\NiBinaryLoadSave.h
# End Source File
# Begin Source File

SOURCE=..\NiBinaryStream.h
# End Source File
# Begin Source File

SOURCE=..\NiCriticalSection.h
# End Source File
# Begin Source File

SOURCE=..\NiFile.h
# End Source File
# Begin Source File

SOURCE=..\NiFilename.h
# End Source File
# Begin Source File

SOURCE=..\NiLog.h
# End Source File
# Begin Source File

SOURCE=..\NiLogBehavior.h
# End Source File
# Begin Source File

SOURCE=..\NiMemManager.h
# End Source File
# Begin Source File

SOURCE=..\NiMemStream.h
# End Source File
# Begin Source File

SOURCE=..\NiMessageBox.h
# End Source File
# Begin Source File

SOURCE=..\NiNewRedef.h
# End Source File
# Begin Source File

SOURCE=..\NiNewUndef.h
# End Source File
# Begin Source File

SOURCE=.\NiOS.h
# End Source File
# Begin Source File

SOURCE=.\NiPS2Allocator.h
# End Source File
# Begin Source File

SOURCE=.\NiRTLib.h
# End Source File
# Begin Source File

SOURCE=..\NiSDMMacros.h
# End Source File
# Begin Source File

SOURCE=..\NiSearchPath.h
# End Source File
# Begin Source File

SOURCE=..\NiStaticDataManager.h
# End Source File
# Begin Source File

SOURCE=..\NiSystem.h
# End Source File
# Begin Source File

SOURCE=..\NiSystemLibType.h
# End Source File
# Begin Source File

SOURCE=..\NiSystemSDM.h
# End Source File
# Begin Source File

SOURCE=.\NiUniversalTypes.h
# End Source File
# Begin Source File

SOURCE=..\NiVersion.h
# End Source File
# Begin Source File

SOURCE=.\PS2_in_VC.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=.\NiCriticalSection.inl
# End Source File
# Begin Source File

SOURCE=.\NiFile.inl
# End Source File
# Begin Source File

SOURCE=..\NiLog.inl
# End Source File
# Begin Source File

SOURCE=..\NiMemManager.inl
# End Source File
# Begin Source File

SOURCE=..\NiMessageBox.inl
# End Source File
# Begin Source File

SOURCE=.\NiPS2Allocator.inl
# End Source File
# Begin Source File

SOURCE=..\NiSearchPath.inl
# End Source File
# Begin Source File

SOURCE=.\NiSystem.inl
# End Source File
# End Group
# End Target
# End Project
