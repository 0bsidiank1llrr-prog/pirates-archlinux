# Microsoft Developer Studio Project File - Name="NSBShaderLib" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102
# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NSBShaderLib - Win32 DX8 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NSBShaderLib.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NSBShaderLib.mak" CFG="NSBShaderLib - Win32 DX8 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NSBShaderLib - Win32 DX8 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NSBShaderLib - Win32 DX8 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NSBShaderLib - Win32 DX8 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NSBShaderLib - Win32 DX8 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NSBShaderLib - Win32 DX8 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NSBShaderLib - Win32 DX8 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NSBShaderLib - Win32 DX8 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NSBShaderLib - Win32 DX8 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE "NSBShaderLib - Win32 DX9 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NSBShaderLib - Win32 DX9 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NSBShaderLib - Win32 DX9 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NSBShaderLib - Win32 DX9 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NSBShaderLib - Win32 DX9 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NSBShaderLib - Win32 DX9 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NSBShaderLib - Win32 DX9 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NSBShaderLib - Win32 DX9 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0

!IF  "$(CFG)" == "NSBShaderLib - Win32 DX8 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseLibDX8"
# PROP BASE Intermediate_Dir "ReleaseLibDX8"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseLibDX8"
# PROP Intermediate_Dir "ReleaseLibDX8"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I ".\\" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /Yu"NSBShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"../../../sdk/Win32/ReleaseLib/NSBShaderLib.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NSBShaderLibDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NSBShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLibLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX8 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugLibDX8"
# PROP BASE Intermediate_Dir "DebugLibDX8"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugLibDX8"
# PROP Intermediate_Dir "DebugLibDX8"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /GX /ZI /Od /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /Yu"NSBShaderLibPCH.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /GZ /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"../../../sdk/Win32/DebugLib/NSBShaderLib.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NSBShaderLibDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NSBShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLibLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX8 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDLLDX8"
# PROP BASE Intermediate_Dir "ReleaseDLLDX8"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDLLDX8"
# PROP Intermediate_Dir "ReleaseDLLDX8"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NSBSHADERLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /Yu"NSBShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_WINDOWS" /D "_USRDLL" /D "NSBSHADERLIB_EXPORT" /D "NIBINARYSHADERLIB_IMPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /c
MTL=midl.exe
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiMain12VC60.lib NiSystem12VC60.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"../../../sdk/Win32/ReleaseDLL/NSBShaderLib12VC60.dll" /libpath:"..\..\..\sdk\Win32\ReleaseDLL"
# ADD LINK32 NiMain12VC60.lib NiSystem12VC60.lib NiDX8Renderer12VC60.lib NiBinaryShaderLibDX812VC60.lib /nologo /dll /machine:I386 /out:"..\..\..\..\..\sdk\Win32\DLL\NSBShaderLibDX812VC60.nl8" /implib:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NSBShaderLibDX812VC60.lib" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
TargetDir=\GB\sdk\Win32\DLL
TargetName=NSBShaderLibDX812VC60
SOURCE="$(InputPath)"
PostBuild_Desc=Copying Shaders to SDK
PostBuild_Cmds=if not exist "..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6" mkdir "..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6"	copy "$(TargetDir)\$(TargetName).nl8" "..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6\NSBShaderLib.nl8"
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX8 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLLDX8"
# PROP BASE Intermediate_Dir "DebugDLLDX8"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDLLDX8"
# PROP Intermediate_Dir "DebugDLLDX8"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NSBSHADERLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /Yu"NSBShaderLibPCH.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "_WINDOWS" /D "_USRDLL" /D "NSBSHADERLIB_EXPORT" /D "NIBINARYSHADERLIB_IMPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX8RENDERER_IMPORT" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /GZ /c
MTL=midl.exe
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"../../../sdk/Win32/DebugDLL/NSBShaderLib12VC60D.dll" /pdbtype:sept /libpath:"..\..\..\sdk\Win32\DebugDLL"
# ADD LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib NiDX8Renderer12VC60D.lib NiBinaryShaderLibDX812VC60D.lib /nologo /dll /incremental:no /debug /machine:I386 /out:"..\..\..\..\..\sdk\Win32\DLL\NSBShaderLibDX812VC60.dl8" /implib:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NSBShaderLibDX812VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
TargetDir=\GB\sdk\Win32\DLL
TargetName=NSBShaderLibDX812VC60
SOURCE="$(InputPath)"
PostBuild_Desc=Copying Shaders to SDK
PostBuild_Cmds=if not exist "..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6" mkdir "..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6"	copy "$(TargetDir)\$(TargetName).dl8" "..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6\NSBShaderLib.dl8"
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX9 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseLibDX9"
# PROP BASE Intermediate_Dir "ReleaseLibDX9"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseLibDX9"
# PROP Intermediate_Dir "ReleaseLibDX9"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I ".\\" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /D "_DX9" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\ReleaseLib\NSBShaderLibDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NSBShaderLibDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NSBShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLibLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX9 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugLibDX9"
# PROP BASE Intermediate_Dir "DebugLibDX9"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugLibDX9"
# PROP Intermediate_Dir "DebugLibDX9"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /D "_DX9" /D "D3D_DEBUG_INFO" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "_LIB" /D "_DX9" /D "D3D_DEBUG_INFO" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /GZ /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\sdk\Win32\DebugLib\NSBShaderLibDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NSBShaderLibDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NSBShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLibLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX9 Release DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ReleaseDLLDX9"
# PROP BASE Intermediate_Dir "ReleaseDLLDX9"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDLLDX9"
# PROP Intermediate_Dir "ReleaseDLLDX9"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NSBSHADERLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX9_IMPORT" /D "_DX9" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_WINDOWS" /D "_USRDLL" /D "NSBSHADERLIB_EXPORT" /D "NISHADERINTERFACE_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX9RENDERER_IMPORT" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /c
MTL=midl.exe
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiMain12VC60.lib NiSystem12VC60.lib /nologo /dll /machine:I386 /out:"..\..\..\sdk\Win32\ReleaseDLL\NSBShaderLibDX912VC60.lib" /libpath:"..\..\..\sdk\Win32\ReleaseDLL"
# ADD LINK32 NiMain12VC60.lib NiSystem12VC60.lib NiDX9Renderer12VC60.lib NiBinaryShaderLibDX912VC60.lib /nologo /dll /machine:I386 /out:"..\..\..\..\..\sdk\Win32\DLL\NSBShaderLibDX912VC60.nl9" /implib:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NSBShaderLibDX912VC60.lib" /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
TargetDir=\GB\sdk\Win32\DLL
TargetName=NSBShaderLibDX912VC60
SOURCE="$(InputPath)"
PostBuild_Desc=Copying Shaders to SDK
PostBuild_Cmds=if not exist "..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6" mkdir "..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6"	copy "$(TargetDir)\$(TargetName).nl9" "..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6\NSBShaderLib.nl9"
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX9 Debug DLL"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "DebugDLLDX9"
# PROP BASE Intermediate_Dir "DebugDLLDX9"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDLLDX9"
# PROP Intermediate_Dir "DebugDLLDX9"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I "..\\" /I ".\\" /I "..\..\..\src\NiDX8Renderer" /I "..\..\..\src\NiDX8Renderer\Win32" /I "..\..\..\src\NiMain" /I "..\..\..\src\NiMain\Win32" /I "..\..\..\src\NiSystem" /I "..\..\..\src\NiSystem\Win32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NSBSHADERLIB_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX9_IMPORT" /D "_DX9" /D "D3D_DEBUG_INFO" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "_WINDOWS" /D "_USRDLL" /D "NSBSHADERLIB_EXPORT" /D "NISHADERINTERFACE_EXPORT" /D "NIMAIN_IMPORT" /D "NISYSTEM_IMPORT" /D "NIDX9RENDERER_IMPORT" /D "_DX9" /D "D3D_DEBUG_INFO" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /GZ /c
MTL=midl.exe
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=snLink.exe
# ADD BASE LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\sdk\Win32\DebugDLL\NSBShaderLibDX912VC60D.lib" /pdbtype:sept /libpath:"..\..\..\sdk\Win32\DebugDLL"
# ADD LINK32 NiMain12VC60D.lib NiSystem12VC60D.lib NiDX9Renderer12VC60D.lib NiBinaryShaderLibDX912VC60D.lib /nologo /dll /incremental:no /debug /machine:I386 /out:"..\..\..\..\..\sdk\Win32\DLL\NSBShaderLibDX912VC60.dl9" /implib:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NSBShaderLibDX912VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
TargetDir=\GB\sdk\Win32\DLL
TargetName=NSBShaderLibDX912VC60
SOURCE="$(InputPath)"
PostBuild_Desc=Copying Shaders to SDK
PostBuild_Cmds=if not exist "..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6" mkdir "..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6"	copy "$(TargetDir)\$(TargetName).dl9" "..\..\..\..\..\sdk\Win32\Shaders\Lib\VC6\NSBShaderLib.dl9"
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX9 VTune"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "NSBShaderLib___Win32_DX9_VTune"
# PROP BASE Intermediate_Dir "NSBShaderLib___Win32_DX9_VTune"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "VTuneLibDX9"
# PROP Intermediate_Dir "VTuneLibDX9"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /Zi /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NSBShaderLibDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NSBShaderLibDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NSBShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLibLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX8 Debug NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NSBShaderLib___Win32_DX8_Debug_NiMemory"
# PROP BASE Intermediate_Dir "NSBShaderLib___Win32_DX8_Debug_NiMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryLibDX8"
# PROP Intermediate_Dir "DebugMemoryLibDX8"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "NI_USE_MEMORY_MANAGEMENT" /Yu"NSBShaderLibPCH.h" /FD /GZ /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NSBShaderLibDX8.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NSBShaderLibDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NSBShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLibLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX9 Debug NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "NSBShaderLib___Win32_DX9_Debug_NiMemory"
# PROP BASE Intermediate_Dir "NSBShaderLib___Win32_DX9_Debug_NiMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugMemoryLibDX9"
# PROP Intermediate_Dir "DebugMemoryLibDX9"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "_LIB" /D "_DX9" /D "D3D_DEBUG_INFO" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /GX /Zi /Od /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "_DEBUG" /D "_LIB" /D "_DX9" /D "D3D_DEBUG_INFO" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "NI_USE_MEMORY_MANAGEMENT" /Yu"NSBShaderLibPCH.h" /FD /GZ /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NSBShaderLibDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NSBShaderLibDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NSBShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLibLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX8 VTune"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "NSBShaderLib___Win32_DX8_VTune"
# PROP BASE Intermediate_Dir "NSBShaderLib___Win32_DX8_VTune"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "VTuneLibDX8"
# PROP Intermediate_Dir "VTuneLibDX8"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /Zi /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NSBShaderLibDX8.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NSBShaderLibDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NSBShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLibLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX8 Release NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "NSBShaderLib___Win32_DX8_Release_NiMemory"
# PROP BASE Intermediate_Dir "NSBShaderLib___Win32_DX8_Release_NiMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseMemoryLibDX8"
# PROP Intermediate_Dir "ReleaseMemoryLibDX8"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "NI_USE_MEMORY_MANAGEMENT" /Yu"NSBShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NSBShaderLibDX8.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NSBShaderLibDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NSBShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLibLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX9 Release NiMemory"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "NSBShaderLib___Win32_DX9_Release_NiMemory"
# PROP BASE Intermediate_Dir "NSBShaderLib___Win32_DX9_Release_NiMemory"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseMemoryLibDX9"
# PROP Intermediate_Dir "ReleaseMemoryLibDX9"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "NI_USE_MEMORY_MANAGEMENT" /Yu"NSBShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NSBShaderLibDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NSBShaderLibDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NSBShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLibLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX8 Release NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "NSBShaderLib___Win32_DX8_Release_NiProfile"
# PROP BASE Intermediate_Dir "NSBShaderLib___Win32_DX8_Release_NiProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseProfileLibDX8"
# PROP Intermediate_Dir "ReleaseProfileLibDX8"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX8" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "NIPROFILE" /Yu"NSBShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NSBShaderLibDX8.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NSBShaderLibDX8.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NSBShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLibLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NSBShaderLib - Win32 DX9 Release NiProfile"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "NSBShaderLib___Win32_DX9_Release_NiProfile"
# PROP BASE Intermediate_Dir "NSBShaderLib___Win32_DX9_Release_NiProfile"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseProfileLibDX9"
# PROP Intermediate_Dir "ReleaseProfileLibDX9"
# PROP Target_Dir ""
MTL=midl.exe
CPP=snCl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /Yu"NSBShaderLibPCH.h" /FD /c
# ADD CPP /nologo /G5 /MD /W3 /GX /O2 /I ".." /I "..\.." /I "..\..\..\..\..\sdk\Win32\Include" /D "NDEBUG" /D "_LIB" /D "_DX9" /D "NI_USE_PCH" /D "WIN32" /D "_MBCS" /D "NIPROFILE" /Yu"NSBShaderLibPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=snBsc.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=snLib.exe
# ADD BASE LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NSBShaderLibDX9.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NSBShaderLibDX9.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NSBShaderLib headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLib.h ..\..\..\..\..\sdk\Win32\Include	copy ..\..\NSBShaderLibLibType.h ..\..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NSBShaderLib - Win32 DX8 Debug"
# Name "NSBShaderLib - Win32 DX8 Debug DLL"
# Name "NSBShaderLib - Win32 DX8 Debug NiMemory"
# Name "NSBShaderLib - Win32 DX8 Release"
# Name "NSBShaderLib - Win32 DX8 Release DLL"
# Name "NSBShaderLib - Win32 DX8 Release NiMemory"
# Name "NSBShaderLib - Win32 DX8 Release NiProfile"
# Name "NSBShaderLib - Win32 DX8 VTune"
# Name "NSBShaderLib - Win32 DX9 Debug"
# Name "NSBShaderLib - Win32 DX9 Debug DLL"
# Name "NSBShaderLib - Win32 DX9 Debug NiMemory"
# Name "NSBShaderLib - Win32 DX9 Release"
# Name "NSBShaderLib - Win32 DX9 Release DLL"
# Name "NSBShaderLib - Win32 DX9 Release NiMemory"
# Name "NSBShaderLib - Win32 DX9 Release NiProfile"
# Name "NSBShaderLib - Win32 DX9 VTune"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\NSBLoader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NSBShaderLib.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NSBShaderLibPCH.cpp
# ADD CPP /Yc"NSBShaderLibPCH.h"
# End Source File
# Begin Source File

SOURCE=..\NSBShaderLibrary.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NSBShaderLibSDM.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\NSBLoader.h
# End Source File
# Begin Source File

SOURCE=..\..\NSBShaderLib.h
# End Source File
# Begin Source File

SOURCE=..\..\NSBShaderLibLibType.h
# End Source File
# Begin Source File

SOURCE=..\..\NSBShaderLibPCH.h
# End Source File
# Begin Source File

SOURCE=..\NSBShaderLibrary.h
# End Source File
# Begin Source File

SOURCE=..\..\NSBShaderLibSDM.h
# End Source File
# End Group
# End Target
# End Project
