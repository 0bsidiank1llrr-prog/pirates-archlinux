# Microsoft Developer Studio Project File - Name="NiAnimation" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiAnimation - Win32 PS2 EE Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiAnimation.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiAnimation.mak" CFG="NiAnimation - Win32 PS2 EE Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiAnimation - Win32 PS2 EE Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiAnimation - Win32 PS2 EE Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiAnimation - Win32 PS2 EE NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiAnimation - Win32 PS2 EE SnProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiAnimation - Win32 PS2 EE DebugMemory" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=snCl.exe
RSC=rc.exe

!IF  "$(CFG)" == "NiAnimation - Win32 PS2 EE Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiAnimation___Win32_PS2_EE_Debug"
# PROP BASE Intermediate_Dir "NiAnimation___Win32_PS2_EE_Debug"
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
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\DebugGNU\NiAnimation.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAnimation headers to SDK
PostBuild_Cmds=if         exist         "..\..\..\sdk\PS2\Include"         (attrib         /S         -R         ..\..\..\sdk\PS2\Include\*)         ELSE         mkdir          "..\..\..\sdk\PS2\Include"        	copy          ..\Ni*.h          ..\..\..\sdk\PS2\Include\         	copy          ..\Ni*.inl          ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiAnimation - Win32 PS2 EE Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiAnimation___Win32_PS2_EE_Release"
# PROP BASE Intermediate_Dir "NiAnimation___Win32_PS2_EE_Release"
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
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\ReleaseGNU\NiAnimation.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAnimation headers to SDK
PostBuild_Cmds=if         exist         "..\..\..\sdk\PS2\Include"         (attrib         /S         -R         ..\..\..\sdk\PS2\Include\*)         ELSE         mkdir          "..\..\..\sdk\PS2\Include"        	copy          ..\Ni*.h          ..\..\..\sdk\PS2\Include\         	copy          ..\Ni*.inl          ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiAnimation - Win32 PS2 EE NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiAnimation___Win32_PS2_EE_NiProfile"
# PROP BASE Intermediate_Dir "NiAnimation___Win32_PS2_EE_NiProfile"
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
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\NiProfileGNU\NiAnimation.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\NiProfileGNU\NiAnimation.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAnimation headers to SDK
PostBuild_Cmds=if         exist         "..\..\..\sdk\PS2\Include"         (attrib         /S         -R         ..\..\..\sdk\PS2\Include\*)         ELSE         mkdir          "..\..\..\sdk\PS2\Include"        	copy          ..\Ni*.h          ..\..\..\sdk\PS2\Include\         	copy          ..\Ni*.inl          ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiAnimation - Win32 PS2 EE SnProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiAnimation___Win32_PS2_EE_SnProfile"
# PROP BASE Intermediate_Dir "NiAnimation___Win32_PS2_EE_SnProfile"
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
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\SnProfileGNU\NiAnimation.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\SnProfileGNU\NiAnimation.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAnimation headers to SDK
PostBuild_Cmds=if         exist         "..\..\..\sdk\PS2\Include"         (attrib         /S         -R         ..\..\..\sdk\PS2\Include\*)         ELSE         mkdir          "..\..\..\sdk\PS2\Include"        	copy          ..\Ni*.h          ..\..\..\sdk\PS2\Include\         	copy          ..\Ni*.inl          ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiAnimation - Win32 PS2 EE DebugMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NiAnimation___Win32_PS2_EE_DebugMemory"
# PROP BASE Intermediate_Dir "NiAnimation___Win32_PS2_EE_DebugMemory"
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
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\PS2\DebugGNU\NiAnimation.lib" /D:SN_TARGET_PS2
# ADD LIB32 /nologo /out:"..\..\..\sdk\PS2\Lib\DebugMemoryGNU\NiAnimation.lib" /D:SN_TARGET_PS2
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiAnimation headers to SDK
PostBuild_Cmds=if         exist         "..\..\..\sdk\PS2\Include"         (attrib         /S         -R         ..\..\..\sdk\PS2\Include\*)         ELSE         mkdir          "..\..\..\sdk\PS2\Include"        	copy          ..\Ni*.h          ..\..\..\sdk\PS2\Include\         	copy          ..\Ni*.inl          ..\..\..\sdk\PS2\Include\ 
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiAnimation - Win32 PS2 EE Debug"
# Name "NiAnimation - Win32 PS2 EE Release"
# Name "NiAnimation - Win32 PS2 EE NiProfile"
# Name "NiAnimation - Win32 PS2 EE SnProfile"
# Name "NiAnimation - Win32 PS2 EE DebugMemory"
# Begin Group "Source Files"

# PROP Default_Filter "cpp"
# Begin Source File

SOURCE=..\NiActorManager.cpp
# End Source File
# Begin Source File

SOURCE=..\NiAlphaController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiAnimationKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiAnimationPCH.cpp
# End Source File
# Begin Source File

SOURCE=..\NiAnimationSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBezFloatKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBezPosKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBezRotKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBlendAccumTransformInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBlendBoolInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBlendColorInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBlendFloatInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBlendInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBlendPoint3Interpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBlendQuaternionInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBlendTransformInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBoneLODController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBoolData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBoolInterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBoolInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBoolKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBoolTimelineInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBSplineBasisData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBSplineColorInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBSplineCompColorInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBSplineCompFloatInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBSplineCompPoint3Interpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBSplineCompTransformInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBSplineData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBSplineFloatInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBSplineInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBSplinePoint3Interpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiBSplineTransformInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiColorData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiColorExtraDataController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiColorInterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiColorInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiColorKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiControllerManager.cpp
# End Source File
# Begin Source File

SOURCE=..\NiControllerSequence.cpp
# End Source File
# Begin Source File

SOURCE=..\NiEulerRotKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiExtraDataController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiFlipController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiFloatController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiFloatData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiFloatExtraDataController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiFloatInterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiFloatInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiFloatKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiFloatsExtraDataController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiGeomMorpherController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiInterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiInterpScalar.cpp
# End Source File
# Begin Source File

SOURCE=..\NiKeyBasedInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiKeyframeManager.cpp
# End Source File
# Begin Source File

SOURCE=..\NiKFMTool.cpp
# End Source File
# Begin Source File

SOURCE=..\NiLightColorController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiLinColorKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiLinFloatKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiLinPosKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiLinRotKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiLookAtController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiLookAtInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMaterialColorController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMorphData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiMultiTargetTransformController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiOldAnimationConverter.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPathController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPathInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPoint3InterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPoint3Interpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPosData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiPosKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiQuaternionInterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiQuaternionInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiQuatTransform.cpp
# End Source File
# Begin Source File

SOURCE=..\NiRollController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiRotData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiRotKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiSequence.cpp
# End Source File
# Begin Source File

SOURCE=..\NiSequenceStreamHelper.cpp
# End Source File
# Begin Source File

SOURCE=..\NiSingleInterpController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiStepBoolKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiStepColorKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiStepFloatKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiStepPosKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiStepRotKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiStringPalette.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTCBFloatKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTCBPosKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTCBRotKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTextKey.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTextKeyExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTextureTransformController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTransformController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTransformData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiTransformInterpolator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiUVController.cpp
# End Source File
# Begin Source File

SOURCE=..\NiUVData.cpp
# End Source File
# Begin Source File

SOURCE=..\NiVisController.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h"
# Begin Source File

SOURCE=..\NiActorManager.h
# End Source File
# Begin Source File

SOURCE=..\NiAlphaController.h
# End Source File
# Begin Source File

SOURCE=..\NiAnimation.h
# End Source File
# Begin Source File

SOURCE=..\NiAnimationKey.h
# End Source File
# Begin Source File

SOURCE=..\NiAnimationKeyMacros.h
# End Source File
# Begin Source File

SOURCE=..\NiAnimationLibType.h
# End Source File
# Begin Source File

SOURCE=..\NiAnimationPCH.h
# End Source File
# Begin Source File

SOURCE=..\NiAnimationSDM.h
# End Source File
# Begin Source File

SOURCE=..\NiBezFloatKey.h
# End Source File
# Begin Source File

SOURCE=..\NiBezPosKey.h
# End Source File
# Begin Source File

SOURCE=..\NiBezRotKey.h
# End Source File
# Begin Source File

SOURCE=..\NiBlendAccumTransformInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBlendBoolInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBlendColorInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBlendFloatInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBlendInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBlendPoint3Interpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBlendQuaternionInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBlendTransformInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBoneLODController.h
# End Source File
# Begin Source File

SOURCE=..\NiBoolData.h
# End Source File
# Begin Source File

SOURCE=..\NiBoolInterpController.h
# End Source File
# Begin Source File

SOURCE=..\NiBoolInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBoolKey.h
# End Source File
# Begin Source File

SOURCE=..\NiBoolTimelineInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBSplineBasis.h
# End Source File
# Begin Source File

SOURCE=..\NiBSplineBasisData.h
# End Source File
# Begin Source File

SOURCE=..\NiBSplineColorInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBSplineCompColorInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBSplineCompFloatInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBSplineCompPoint3Interpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBSplineCompTransformInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBSplineData.h
# End Source File
# Begin Source File

SOURCE=..\NiBSplineFit.h
# End Source File
# Begin Source File

SOURCE=..\NiBSplineFloatInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBSplineInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBSplinePoint3Interpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiBSplineTransformInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiColorData.h
# End Source File
# Begin Source File

SOURCE=..\NiColorExtraDataController.h
# End Source File
# Begin Source File

SOURCE=..\NiColorInterpController.h
# End Source File
# Begin Source File

SOURCE=..\NiColorInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiColorKey.h
# End Source File
# Begin Source File

SOURCE=..\NiControllerManager.h
# End Source File
# Begin Source File

SOURCE=..\NiControllerSequence.h
# End Source File
# Begin Source File

SOURCE=..\NiEulerRotKey.h
# End Source File
# Begin Source File

SOURCE=..\NiExtraDataController.h
# End Source File
# Begin Source File

SOURCE=..\NiFlipController.h
# End Source File
# Begin Source File

SOURCE=..\NiFloatController.h
# End Source File
# Begin Source File

SOURCE=..\NiFloatData.h
# End Source File
# Begin Source File

SOURCE=..\NiFloatExtraDataController.h
# End Source File
# Begin Source File

SOURCE=..\NiFloatInterpController.h
# End Source File
# Begin Source File

SOURCE=..\NiFloatInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiFloatKey.h
# End Source File
# Begin Source File

SOURCE=..\NiFloatsExtraDataController.h
# End Source File
# Begin Source File

SOURCE=..\NiGeomMorpherController.h
# End Source File
# Begin Source File

SOURCE=..\NiInterpController.h
# End Source File
# Begin Source File

SOURCE=..\NiInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiInterpScalar.h
# End Source File
# Begin Source File

SOURCE=..\NiKeyBasedInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiKeyframeManager.h
# End Source File
# Begin Source File

SOURCE=..\NiKFMTool.h
# End Source File
# Begin Source File

SOURCE=..\NiLightColorController.h
# End Source File
# Begin Source File

SOURCE=..\NiLinColorKey.h
# End Source File
# Begin Source File

SOURCE=..\NiLinFloatKey.h
# End Source File
# Begin Source File

SOURCE=..\NiLinPosKey.h
# End Source File
# Begin Source File

SOURCE=..\NiLinRotKey.h
# End Source File
# Begin Source File

SOURCE=..\NiLookAtController.h
# End Source File
# Begin Source File

SOURCE=..\NiLookAtInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiMaterialColorController.h
# End Source File
# Begin Source File

SOURCE=..\NiMorphData.h
# End Source File
# Begin Source File

SOURCE=..\NiMultiTargetTransformController.h
# End Source File
# Begin Source File

SOURCE=..\NiOldAnimationConverter.h
# End Source File
# Begin Source File

SOURCE=..\NiPathController.h
# End Source File
# Begin Source File

SOURCE=..\NiPathInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiPoint3InterpController.h
# End Source File
# Begin Source File

SOURCE=..\NiPoint3Interpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiPosData.h
# End Source File
# Begin Source File

SOURCE=..\NiPosKey.h
# End Source File
# Begin Source File

SOURCE=..\NiQuaternionInterpController.h
# End Source File
# Begin Source File

SOURCE=..\NiQuaternionInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiQuatTransform.h
# End Source File
# Begin Source File

SOURCE=..\NiRollController.h
# End Source File
# Begin Source File

SOURCE=..\NiRotData.h
# End Source File
# Begin Source File

SOURCE=..\NiRotKey.h
# End Source File
# Begin Source File

SOURCE=..\NiSequence.h
# End Source File
# Begin Source File

SOURCE=..\NiSequenceStreamHelper.h
# End Source File
# Begin Source File

SOURCE=..\NiSingleInterpController.h
# End Source File
# Begin Source File

SOURCE=..\NiSpline.h
# End Source File
# Begin Source File

SOURCE=..\NiStepBoolKey.h
# End Source File
# Begin Source File

SOURCE=..\NiStepColorKey.h
# End Source File
# Begin Source File

SOURCE=..\NiStepFloatKey.h
# End Source File
# Begin Source File

SOURCE=..\NiStepPosKey.h
# End Source File
# Begin Source File

SOURCE=..\NiStepRotKey.h
# End Source File
# Begin Source File

SOURCE=..\NiStringPalette.h
# End Source File
# Begin Source File

SOURCE=..\NiTCBFloatKey.h
# End Source File
# Begin Source File

SOURCE=..\NiTCBPosKey.h
# End Source File
# Begin Source File

SOURCE=..\NiTCBRotKey.h
# End Source File
# Begin Source File

SOURCE=..\NiTextKey.h
# End Source File
# Begin Source File

SOURCE=..\NiTextKeyExtraData.h
# End Source File
# Begin Source File

SOURCE=..\NiTextureTransformController.h
# End Source File
# Begin Source File

SOURCE=..\NiTransformController.h
# End Source File
# Begin Source File

SOURCE=..\NiTransformData.h
# End Source File
# Begin Source File

SOURCE=..\NiTransformInterpolator.h
# End Source File
# Begin Source File

SOURCE=..\NiUVController.h
# End Source File
# Begin Source File

SOURCE=..\NiUVData.h
# End Source File
# Begin Source File

SOURCE=..\NiVisController.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\NiActorManager.inl
# End Source File
# Begin Source File

SOURCE=..\NiAnimationKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiBezFloatKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiBezPosKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiBezRotKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiBlendAccumTransformInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\NiBlendInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\NiBoneLODController.inl
# End Source File
# Begin Source File

SOURCE=..\NiBoolData.inl
# End Source File
# Begin Source File

SOURCE=..\NiBoolInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\NiBoolKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiBSplineBasis.inl
# End Source File
# Begin Source File

SOURCE=..\NiBSplineFit.inl
# End Source File
# Begin Source File

SOURCE=..\NiColorData.inl
# End Source File
# Begin Source File

SOURCE=..\NiColorInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\NiColorKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiControllerManager.inl
# End Source File
# Begin Source File

SOURCE=..\NiControllerSequence.inl
# End Source File
# Begin Source File

SOURCE=..\NiEulerRotKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiExtraDataController.inl
# End Source File
# Begin Source File

SOURCE=..\NiFlipController.inl
# End Source File
# Begin Source File

SOURCE=..\NiFloatController.inl
# End Source File
# Begin Source File

SOURCE=..\NiFloatData.inl
# End Source File
# Begin Source File

SOURCE=..\NiFloatInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\NiFloatKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiFloatsExtraDataController.inl
# End Source File
# Begin Source File

SOURCE=..\NiGeomMorpherController.inl
# End Source File
# Begin Source File

SOURCE=..\NiInterpController.inl
# End Source File
# Begin Source File

SOURCE=..\NiInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\NiKFMTool.inl
# End Source File
# Begin Source File

SOURCE=..\NiLightColorController.inl
# End Source File
# Begin Source File

SOURCE=..\NiLinColorKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiLinFloatKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiLinPosKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiLinRotKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiLookAtController.inl
# End Source File
# Begin Source File

SOURCE=..\NiLookAtInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\NiMaterialColorController.inl
# End Source File
# Begin Source File

SOURCE=..\NiMorphData.inl
# End Source File
# Begin Source File

SOURCE=..\NiMultiTargetTransformController.inl
# End Source File
# Begin Source File

SOURCE=..\NiPathController.inl
# End Source File
# Begin Source File

SOURCE=..\NiPathInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\NiPoint3Interpolator.inl
# End Source File
# Begin Source File

SOURCE=..\NiPosData.inl
# End Source File
# Begin Source File

SOURCE=..\NiPosKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiQuaternionInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\NiQuatTransform.inl
# End Source File
# Begin Source File

SOURCE=..\NiRollController.inl
# End Source File
# Begin Source File

SOURCE=..\NiRotData.inl
# End Source File
# Begin Source File

SOURCE=..\NiRotKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiSequence.inl
# End Source File
# Begin Source File

SOURCE=..\NiStepBoolKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiStepColorKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiStepFloatKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiStepPosKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiStepRotKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiStringPalette.inl
# End Source File
# Begin Source File

SOURCE=..\NiTCBFloatKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiTCBPosKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiTCBRotKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiTextKey.inl
# End Source File
# Begin Source File

SOURCE=..\NiTextKeyExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\NiTextureTransformController.inl
# End Source File
# Begin Source File

SOURCE=..\NiTransformData.inl
# End Source File
# Begin Source File

SOURCE=..\NiTransformInterpolator.inl
# End Source File
# Begin Source File

SOURCE=..\NiUVController.inl
# End Source File
# Begin Source File

SOURCE=..\NiUVData.inl
# End Source File
# End Group
# End Target
# End Project
