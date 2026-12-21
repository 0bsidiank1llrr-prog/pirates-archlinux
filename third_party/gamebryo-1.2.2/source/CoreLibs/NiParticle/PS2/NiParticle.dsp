# Microsoft Developer Studio Project File - Name="NiParticle" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiParticle - Win32 PS2 EE Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiParticle.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiParticle.mak" CFG="NiParticle - Win32 PS2 EE Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiParticle - Win32 PS2 EE Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiParticle - Win32 PS2 EE Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiParticle - Win32 PS2 EE NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiParticle - Win32 PS2 EE SnProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiParticle - Win32 PS2 EE DebugMemory" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=snCl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiParticle - Win32 PS2 EE Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiParticle___Win32_PS2_EE_Debug"
# PROP BASE Intermediate_Dir "NiParticle___Win32_PS2_EE_Debug"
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
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\DebugGNU\NiParticle.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiParticle headers to SDK
PostBuild_Cmds=if                   not                   exist                   "..\..\..\sdk\PS2\Include"                   mkdir                   "..\..\..\sdk\PS2\Include"                  	attrib                  /S                  -R                  ..\..\..\sdk\PS2\Include\*                 	copy                  ..\Ni*.h                  ..\..\..\sdk\PS2\Include\                 	copy                  ..\Ni*.inl                  ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiParticle - Win32 PS2 EE Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiParticle___Win32_PS2_EE_Release"
# PROP BASE Intermediate_Dir "NiParticle___Win32_PS2_EE_Release"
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
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\ReleaseGNU\NiParticle.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiParticle headers to SDK
PostBuild_Cmds=if                   not                   exist                   "..\..\..\sdk\PS2\Include"                   mkdir                   "..\..\..\sdk\PS2\Include"                  	attrib                  /S                  -R                  ..\..\..\sdk\PS2\Include\*                 	copy                  ..\Ni*.h                  ..\..\..\sdk\PS2\Include\                 	copy                  ..\Ni*.inl                  ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiParticle - Win32 PS2 EE NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiParticle___Win32_PS2_EE_NiProfile"
# PROP BASE Intermediate_Dir "NiParticle___Win32_PS2_EE_NiProfile"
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
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\NiProfileGNU\NiParticle.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\NiProfileGNU\NiParticle.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiParticle headers to SDK
PostBuild_Cmds=if                   not                   exist                   "..\..\..\sdk\PS2\Include"                   mkdir                   "..\..\..\sdk\PS2\Include"                  	attrib                  /S                  -R                  ..\..\..\sdk\PS2\Include\*                 	copy                  ..\Ni*.h                  ..\..\..\sdk\PS2\Include\                 	copy                  ..\Ni*.inl                  ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiParticle - Win32 PS2 EE SnProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiParticle___Win32_PS2_EE_SnProfile"
# PROP BASE Intermediate_Dir "NiParticle___Win32_PS2_EE_SnProfile"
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
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\SnProfileGNU\NiParticle.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\SnProfileGNU\NiParticle.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiParticle headers to SDK
PostBuild_Cmds=if                   not                   exist                   "..\..\..\sdk\PS2\Include"                   mkdir                   "..\..\..\sdk\PS2\Include"                  	attrib                  /S                  -R                  ..\..\..\sdk\PS2\Include\*                 	copy                  ..\Ni*.h                  ..\..\..\sdk\PS2\Include\                 	copy                  ..\Ni*.inl                  ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiParticle - Win32 PS2 EE DebugMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiParticle___Win32_PS2_EE_DebugMemory"
# PROP BASE Intermediate_Dir "NiParticle___Win32_PS2_EE_DebugMemory"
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
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\DebugGNU\NiParticle.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\DebugMemoryGNU\NiParticle.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiParticle headers to SDK
PostBuild_Cmds=if                   not                   exist                   "..\..\..\sdk\PS2\Include"                   mkdir                   "..\..\..\sdk\PS2\Include"                  	attrib                  /S                  -R                  ..\..\..\sdk\PS2\Include\*                 	copy                  ..\Ni*.h                  ..\..\..\sdk\PS2\Include\                 	copy                  ..\Ni*.inl                  ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiParticle - Win32 PS2 EE Debug"
# Name "NiParticle - Win32 PS2 EE Release"
# Name "NiParticle - Win32 PS2 EE NiProfile"
# Name "NiParticle - Win32 PS2 EE SnProfile"
# Name "NiParticle - Win32 PS2 EE DebugMemory"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\NiMeshParticleSystem.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMeshPSysData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParticleInfo.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParticlePCH.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParticleSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\NiParticleSystem.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysAgeDeathModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysAirFieldAirFrictionCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysAirFieldInheritVelocityCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysAirFieldModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysAirFieldSpreadCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysBombModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysBoundUpdateModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysBoxEmitter.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysCollider.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysColliderManager.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysColorModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysCylinderEmitter.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysDragFieldModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysDragModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitter.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterCtlrData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterDeclinationCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterInitialRadiusCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterLifeSpanCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterPlanarAngleCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterSpeedCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysFieldAttenuationCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysFieldMagnitudeCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysFieldMaxDistanceCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysFieldModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysGravityFieldModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysGravityModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysGravityStrengthCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysGrowFadeModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysMeshEmitter.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysMeshUpdateModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifierActiveCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifierBoolCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifierCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifierFloatCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysPlanarCollider.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysPositionModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysRadialFieldModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysResetOnLoopCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysRotationModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysSpawnModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysSphereEmitter.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysSphericalCollider.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysTurbulenceFieldModifier.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysUpdateCtlr.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysVolumeEmitter.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPSysVortexFieldModifier.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\NiMeshParticleSystem.h
# End Source File
# Begin Source File

SOURCE=..\NiMeshPSysData.h
# End Source File
# Begin Source File

SOURCE=..\NiParticle.h
# End Source File
# Begin Source File

SOURCE=..\NiParticleInfo.h
# End Source File
# Begin Source File

SOURCE=..\NiParticleLibType.h
# End Source File
# Begin Source File

SOURCE=..\NiParticlePCH.h
# End Source File
# Begin Source File

SOURCE=..\NiParticleSDM.h
# End Source File
# Begin Source File

SOURCE=..\NiParticleSystem.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysAgeDeathModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysAirFieldAirFrictionCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysAirFieldInheritVelocityCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysAirFieldModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysAirFieldSpreadCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysBombModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysBoundUpdateModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysBoxEmitter.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysCollider.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysColliderManager.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysColorModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysCylinderEmitter.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysData.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysDragFieldModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysDragModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitter.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterCtlrData.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterDeclinationCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterInitialRadiusCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterLifeSpanCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterPlanarAngleCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterSpeedCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysFieldAttenuationCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysFieldMagnitudeCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysFieldMaxDistanceCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysFieldModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysGravityFieldModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysGravityModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysGravityStrengthCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysGrowFadeModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysMeshEmitter.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysMeshUpdateModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifierActiveCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifierBoolCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifierCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifierFloatCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysPlanarCollider.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysPositionModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysRadialFieldModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysResetOnLoopCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysRotationModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysSpawnModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysSphereEmitter.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysSphericalCollider.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysTurbulenceFieldModifier.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysUpdateCtlr.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysVolumeEmitter.h
# End Source File
# Begin Source File

SOURCE=..\NiPSysVortexFieldModifier.h
# End Source File
# Begin Source File

SOURCE=.\PS2_in_VC.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\NiMeshPSysData.inl
# End Source File
# Begin Source File

SOURCE=..\NiParticleSystem.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysAgeDeathModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysAirFieldModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysBombModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysBoundUpdateModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysBoxEmitter.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysCollider.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysColliderManager.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysColorModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysCylinderEmitter.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysData.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysDragFieldModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysDragModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitter.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterCtlr.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysEmitterCtlrData.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysFieldModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysGravityFieldModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysGravityModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysGrowFadeModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysMeshEmitter.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysMeshUpdateModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifierActiveCtlr.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifierBoolCtlr.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifierCtlr.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysModifierFloatCtlr.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysPlanarCollider.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysRadialFieldModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysRotationModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysSpawnModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysSphereEmitter.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysSphericalCollider.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysTurbulenceFieldModifier.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysVolumeEmitter.inl
# End Source File
# Begin Source File

SOURCE=..\NiPSysVortexFieldModifier.inl
# End Source File
# End Group
# End Target
# End Project
