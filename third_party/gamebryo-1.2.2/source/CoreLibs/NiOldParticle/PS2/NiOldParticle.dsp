# Microsoft Developer Studio Project File - Name="NiOldParticle" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiOldParticle - Win32 PS2 EE Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiOldParticle.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiOldParticle.mak" CFG="NiOldParticle - Win32 PS2 EE Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiOldParticle - Win32 PS2 EE Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiOldParticle - Win32 PS2 EE Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiOldParticle - Win32 PS2 EE NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiOldParticle - Win32 PS2 EE SnProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiOldParticle - Win32 PS2 EE DebugMemory" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=snCl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiOldParticle - Win32 PS2 EE Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiOldParticle___Win32_PS2_EE_Debug"
# PROP BASE Intermediate_Dir "NiOldParticle___Win32_PS2_EE_Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugGNU"
# PROP Intermediate_Dir "DebugGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /GZ /c
# ADD CPP /nologo /Od /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "..\..\NiAnimation" /I "..\..\NiAnimation\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "_DEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\DebugGNU\NiOldParticle.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiOldParticle headers to SDK
PostBuild_Cmds=if          not          exist          "..\..\..\sdk\PS2\Include"          mkdir          "..\..\..\sdk\PS2\Include"         	attrib         /S         -R         ..\..\..\sdk\PS2\Include\*        	copy         ..\Ni*.h         ..\..\..\sdk\PS2\Include\        	copy         ..\Ni*.inl         ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOldParticle - Win32 PS2 EE Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiOldParticle___Win32_PS2_EE_Release"
# PROP BASE Intermediate_Dir "NiOldParticle___Win32_PS2_EE_Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ReleaseGNU"
# PROP Intermediate_Dir "ReleaseGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /GZ /c
# ADD CPP /nologo /O2 /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "..\..\NiAnimation" /I "..\..\NiAnimation\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\ReleaseGNU\NiOldParticle.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiOldParticle headers to SDK
PostBuild_Cmds=if          not          exist          "..\..\..\sdk\PS2\Include"          mkdir          "..\..\..\sdk\PS2\Include"         	attrib         /S         -R         ..\..\..\sdk\PS2\Include\*        	copy         ..\Ni*.h         ..\..\..\sdk\PS2\Include\        	copy         ..\Ni*.inl         ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOldParticle - Win32 PS2 EE NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiOldParticle___Win32_PS2_EE_NiProfile"
# PROP BASE Intermediate_Dir "NiOldParticle___Win32_PS2_EE_NiProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "NiProfileGNU"
# PROP Intermediate_Dir "NiProfileGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "..\..\NiAnimation" /I "..\..\NiAnimation\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /D "NIPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\NiProfileGNU\NiOldParticle.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\NiProfileGNU\NiOldParticle.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiOldParticle headers to SDK
PostBuild_Cmds=if          not          exist          "..\..\..\sdk\PS2\Include"          mkdir          "..\..\..\sdk\PS2\Include"         	attrib         /S         -R         ..\..\..\sdk\PS2\Include\*        	copy         ..\Ni*.h         ..\..\..\sdk\PS2\Include\        	copy         ..\Ni*.inl         ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOldParticle - Win32 PS2 EE SnProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiOldParticle___Win32_PS2_EE_SnProfile"
# PROP BASE Intermediate_Dir "NiOldParticle___Win32_PS2_EE_SnProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "SnProfileGNU"
# PROP Intermediate_Dir "SnProfileGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /O2 /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /O2 /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "..\..\NiAnimation" /I "..\..\NiAnimation\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NDEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /D "SNPROFILE" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division -fno-rtti -ffast-math -fopt-stack -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /debug /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\SnProfileGNU\NiOldParticle.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\SnProfileGNU\NiOldParticle.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiOldParticle headers to SDK
PostBuild_Cmds=if          not          exist          "..\..\..\sdk\PS2\Include"          mkdir          "..\..\..\sdk\PS2\Include"         	attrib         /S         -R         ..\..\..\sdk\PS2\Include\*        	copy         ..\Ni*.h         ..\..\..\sdk\PS2\Include\        	copy         ..\Ni*.inl         ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiOldParticle - Win32 PS2 EE DebugMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiOldParticle___Win32_PS2_EE_DebugMemory"
# PROP BASE Intermediate_Dir "NiOldParticle___Win32_PS2_EE_DebugMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryGNU"
# PROP Intermediate_Dir "DebugMemoryGNU"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /Od /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "C:\usr\local\sce\ee\include" /I "C:\usr\local\sce\common\include" /I ".." /D "_DEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD CPP /nologo /Od /I "..\..\NiSystem" /I "..\..\NiSystem\PS2" /I "..\..\NiMain" /I "..\..\NiMain\PS2" /I "..\..\NiAnimation" /I "..\..\NiAnimation\PS2" /I "$(PS2_DRIVE):\usr\local\sce\ee\include" /I "$(PS2_DRIVE):\usr\local\sce\common\include" /I ".." /D "NI_USE_MEMORY_MANAGEMENT" /D "_DEBUG" /D "SN_TARGET_PS2" /D "PS2" /D "NO_TIMELOCK" /FD -mvu0-use-vf0-vf31 -mno-check-zero-division /debug -fno-rtti -ffast-math -Wall -Wno-uninitialized -Wno-switch -Wno-reorder -Wno-parentheses -Wpromote-doubles -Wsoftware-math-library -G0 /c
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\DebugGNU\NiOldParticle.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\DebugMemoryGNU\NiOldParticle.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiOldParticle headers to SDK
PostBuild_Cmds=if          not          exist          "..\..\..\sdk\PS2\Include"          mkdir          "..\..\..\sdk\PS2\Include"         	attrib         /S         -R         ..\..\..\sdk\PS2\Include\*        	copy         ..\Ni*.h         ..\..\..\sdk\PS2\Include\        	copy         ..\Ni*.inl         ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiOldParticle - Win32 PS2 EE Debug"
# Name "NiOldParticle - Win32 PS2 EE Release"
# Name "NiOldParticle - Win32 PS2 EE NiProfile"
# Name "NiOldParticle - Win32 PS2 EE SnProfile"
# Name "NiOldParticle - Win32 PS2 EE DebugMemory"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\NiEmitterModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiGravity.cpp
# End Source File
# Begin Source File

SOURCE=..\NiOldParticlePCH.cpp
# End Source File
# Begin Source File

SOURCE=..\NiOldParticleSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParticleBomb.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParticleCollider.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParticleColorModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParticleGrowFade.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParticleMeshModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParticleModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParticleRotation.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParticleSystemController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPlanarCollider.cpp
# End Source File
# Begin Source File

SOURCE=..\NiSphericalCollider.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\NiEmitterModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiGravity.h
# End Source File
# Begin Source File

SOURCE=..\NiOldParticle.h
# End Source File
# Begin Source File

SOURCE=..\NiOldParticleLibType.h
# End Source File
# Begin Source File

SOURCE=..\NiOldParticlePCH.h
# End Source File
# Begin Source File

SOURCE=..\NiOldParticleSDM.h
# End Source File
# Begin Source File

SOURCE=..\NiParticleBomb.h
# End Source File
# Begin Source File

SOURCE=..\NiParticleCollider.h
# End Source File
# Begin Source File

SOURCE=..\NiParticleColorModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiParticleGrowFade.h
# End Source File
# Begin Source File

SOURCE=..\NiParticleMeshModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiParticleModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiParticleRotation.h
# End Source File
# Begin Source File

SOURCE=..\NiParticleSystemController.h
# End Source File
# Begin Source File

SOURCE=..\NiPerParticleData.h
# End Source File
# Begin Source File

SOURCE=..\NiPlanarCollider.h
# End Source File
# Begin Source File

SOURCE=..\NiSphericalCollider.h
# End Source File
# Begin Source File

SOURCE=.\PS2_in_VC.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\NiEmitterModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiGravity.inl
# End Source File
# Begin Source File

SOURCE=..\NiParticleBomb.inl
# End Source File
# Begin Source File

SOURCE=..\NiParticleCollider.inl
# End Source File
# Begin Source File

SOURCE=..\NiParticleColorModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiParticleGrowFade.inl
# End Source File
# Begin Source File

SOURCE=..\NiParticleMeshModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiParticleModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiParticleRotation.inl
# End Source File
# Begin Source File

SOURCE=..\NiParticleSystemController.inl
# End Source File
# Begin Source File

SOURCE=..\NiPlanarCollider.inl
# End Source File
# Begin Source File

SOURCE=..\NiSphericalCollider.inl
# End Source File
# End Group
# End Target
# End Project
