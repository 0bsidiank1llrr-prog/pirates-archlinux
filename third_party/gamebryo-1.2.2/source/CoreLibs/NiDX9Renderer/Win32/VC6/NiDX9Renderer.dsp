# Microsoft Developer Studio Project File - Name="NiDX9Renderer" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102
# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=NiDX9Renderer - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "NiDX9Renderer.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "NiDX9Renderer.mak" CFG="NiDX9Renderer - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "NiDX9Renderer - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "NiDX9Renderer - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "NiDX9Renderer - Win32 Release DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiDX9Renderer - Win32 Debug DLL" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "NiDX9Renderer - Win32 Release NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiDX9Renderer - Win32 Debug NiMemory" (based on "Win32 (x86) Static Library")
!MESSAGE "NiDX9Renderer - Win32 Release NiProfile" (based on "Win32 (x86) Static Library")
!MESSAGE "NiDX9Renderer - Win32 VTune" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0

!IF  "$(CFG)" == "NiDX9Renderer - Win32 Release"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "_LIB" /D "STRICT" /D "NI_USE_PCH" /D "WIN32" /D "_DX9" /D "_MBCS" /Yu"NiD3DRendererPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseLib\NiDX9Renderer.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiDX9Renderer headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiDX9Renderer - Win32 Debug"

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
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "_DEBUG" /D "_LIB" /D "STRICT" /D "NI_USE_PCH" /D "WIN32" /D "_DX9" /D "D3D_DEBUG_INFO" /D "_MBCS" /Yu"NiD3DRendererPCH.h" /FD /GZ /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugLib\NiDX9Renderer.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiDX9Renderer headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiDX9Renderer - Win32 Release DLL"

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
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIDX9RENDERERDLL_EXPORTS" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NIDX9RENDERER_EXPORT" /D "NIMAIN_IMPORT" /D "NDEBUG" /D "_WINDOWS" /D "_USRDLL" /D "NIDX9RENDERERDLL_EXPORTS" /D "NISYSTEM_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_DX9" /D "_MBCS" /Yu"NiD3DRendererPCH.h" /FD /c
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
# ADD LINK32 NiSystem12VC60.lib NiMain12VC60.lib ddraw.lib dxguid.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiDX9Renderer12VC60.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL\NiDX9Renderer12VC60.lib" /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiDX9Renderer headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiDX9Renderer - Win32 Debug DLL"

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
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_USRDLL" /D "NIDX9RENDERERDLL_EXPORTS" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MDd /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NIDX9RENDERER_EXPORT" /D "NIMAIN_IMPORT" /D "_DEBUG" /D "_WINDOWS" /D "_USRDLL" /D "NIDX9RENDERERDLL_EXPORTS" /D "NISYSTEM_IMPORT" /D "NI_USE_PCH" /D "WIN32" /D "_DX9" /D "D3D_DEBUG_INFO" /D "_MBCS" /Yu"NiD3DRendererPCH.h" /FD /GZ /c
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
# ADD LINK32 NiSystem12VC60D.lib NiMain12VC60D.lib ddraw.lib dxguid.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /dll /debug /machine:I386 /out:"..\..\..\..\sdk\Win32\DLL\NiDX9Renderer12VC60D.dll" /implib:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL\NiDX9Renderer12VC60D.lib" /pdbtype:sept /libpath:"..\..\..\..\sdk\Win32\Lib\VC6\DebugDLL"
# SUBTRACT LINK32 /pdb:none
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiDX9Renderer headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiDX9Renderer - Win32 Release NiMemory"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "NDEBUG" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "_LIB" /D "STRICT" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_DX9" /D "_MBCS" /Yu"NiD3DRendererPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\Sdk\Win32\ReleaseLib\NiDX9Renderer.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseMemoryLib\NiDX9Renderer.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiDX9Renderer headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiDX9Renderer - Win32 Debug NiMemory"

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
# ADD BASE CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "_DEBUG" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /YX /FD /GZ /c
# ADD CPP /nologo /G5 /MD /W3 /Gm /Zi /Od /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "_DEBUG" /D "_LIB" /D "STRICT" /D "NI_USE_MEMORY_MANAGEMENT" /D "NI_USE_PCH" /D "WIN32" /D "_DX9" /D "D3D_DEBUG_INFO" /D "_MBCS" /Yu"NiD3DRendererPCH.h" /FD /GZ /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\Sdk\Win32\DebugLib\NiDX9Renderer.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\DebugMemoryLib\NiDX9Renderer.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiDX9Renderer headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiDX9Renderer - Win32 Release NiProfile"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "NDEBUG" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "_LIB" /D "NDEBUG" /D "STRICT" /D "NIPROFILE" /D "NI_RELEASE_MODE_LOGGING" /D "NI_USE_PCH" /D "WIN32" /D "_DX9" /D "_MBCS" /Yu"NiD3DRendererPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\Sdk\Win32\ReleaseLib\NiDX9Renderer.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\ReleaseProfileLib\NiDX9Renderer.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiDX9Renderer headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ELSEIF  "$(CFG)" == "NiDX9Renderer - Win32 VTune"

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
LINK32=link.exe
CPP=cl.exe
# ADD BASE CPP /nologo /G5 /MD /W3 /O2 /Ob2 /I ".\\" /I "..\\" /I "..\..\..\Src\NiMain" /I "..\..\..\Src\NiMain\Win32" /I "..\..\..\Src\NiSystem" /I "..\..\..\Src\NiSystem\Win32" /D "NDEBUG" /D "WIN32" /D "_MBCS" /D "_LIB" /D "STRICT" /YX /FD /c
# ADD CPP /nologo /G5 /MD /W3 /Zi /O2 /Ob2 /I ".." /I "..\.." /I "..\..\..\NiMain" /I "..\..\..\NiMain\Win32" /I "..\..\..\NiSystem" /I "..\..\..\NiSystem\Win32" /D "NDEBUG" /D "_LIB" /D "STRICT" /D "NI_USE_PCH" /D "WIN32" /D "_DX9" /D "_MBCS" /Yu"NiD3DRendererPCH.h" /FD /c
RSC=rc.exe
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\Sdk\Win32\ReleaseLib\NiDX9Renderer.lib"
# ADD LIB32 /nologo /out:"..\..\..\..\sdk\Win32\Lib\VC6\VTuneLib\NiDX9Renderer.lib"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Desc=Copying NiDX9Renderer headers to SDK
PostBuild_Cmds=if not exist ..\..\..\..\sdk\Win32\Include mkdir ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.h ..\..\..\..\sdk\Win32\Include	copy ..\..\Ni*.inl ..\..\..\..\sdk\Win32\Include	copy ..\Ni*.h ..\..\..\..\sdk\Win32\Include
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "NiDX9Renderer - Win32 Release"
# Name "NiDX9Renderer - Win32 Debug"
# Name "NiDX9Renderer - Win32 Release DLL"
# Name "NiDX9Renderer - Win32 Debug DLL"
# Name "NiDX9Renderer - Win32 Release NiMemory"
# Name "NiDX9Renderer - Win32 Debug NiMemory"
# Name "NiDX9Renderer - Win32 Release NiProfile"
# Name "NiDX9Renderer - Win32 VTune"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\NiD3DController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DDefaultShader.cpp
# End Source File
# Begin Source File

SOURCE=..\NiD3DDefaultShader_DX9.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DGeometryGroupManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DGlobalConstantEntry.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DHLSLPixelShader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DHLSLVertexShader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DPass.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DPixelShader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DRendererPCH.cpp
# ADD CPP /Yc"NiD3DRendererPCH.h"
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DRenderState.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DRenderStateGroup.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DSCM_Pixel.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DSCM_Vertex.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderConstantManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderConstantMap.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderConstantMapEntry.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderDeclaration.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderFactory.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderInterface.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderLibrary.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgram.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreator.cpp
# End Source File
# Begin Source File

SOURCE=..\NiD3DShaderProgramCreator_DX9.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorAsm.cpp
# End Source File
# Begin Source File

SOURCE=..\NiD3DShaderProgramCreatorAsm_DX9.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorHLSL.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorObj.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramFactory.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DTextureStage.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DTextureStageGroup.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DTimeSyncController.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DUtility.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DVertexShader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9BltSourceData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Direct3DTexture.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Direct3DTextureData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Error.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9IBManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9LightManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9MaterialManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9PixelFormat.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9RenderedCubeMapData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9RenderedTextureData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Renderer.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9RendererSDM.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9RenderState.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9RenderTarget.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Resource.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9ShaderConstantManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9ShaderDeclaration.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9SourceCubeMapData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9SourceTextureData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9SystemDesc.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9TextureData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9TextureManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9VBManager.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiDynamicGeometryGroup.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryBufferData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryGroup.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiRendererExtraData.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiStaticGeometryGroup.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiUnsharedGeometryGroup.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiVBBlock.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiVBDynamicSet.cpp
# End Source File
# Begin Source File

SOURCE=..\..\NiVBSet.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm"
# Begin Source File

SOURCE=..\..\NiD3DController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DDefaultShader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DDefines.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DError.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DGeometryGroupManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DGlobalConstantEntry.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DHLSLPixelShader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DHLSLVertexShader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DMacros.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DPass.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DPixelShader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DRendererHeaders.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DRendererPCH.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DRenderState.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DRenderStateGroup.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DSCM_Pixel.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DSCM_Vertex.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderConstantManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderConstantMap.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderConstantMapEntry.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderDeclaration.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderFactory.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderInterface.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderLibrary.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderLibraryInterface.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderLibraryVersion.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgram.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreator.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorAsm.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorHLSL.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorObj.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramFactory.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DTextureStage.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DTextureStageGroup.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DTimeSyncController.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DUtility.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DUtils.h
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DVertexShader.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9BltSourceData.h
# End Source File
# Begin Source File

SOURCE=..\NiDX9Defines.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Direct3DTexture.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Direct3DTextureData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Error.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Headers.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9IBManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9LightManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9MaterialManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9PixelFormat.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9PropertyData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9RenderedCubeMapData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9RenderedTextureData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Renderer.h
# End Source File
# Begin Source File

SOURCE=..\NiDX9RendererHeaders.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9RendererLibType.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9RendererPCH.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9RendererSDM.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9RenderState.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9RenderTarget.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Resource.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9ShaderConstantManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9ShaderDeclaration.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9SourceCubeMapData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9SourceTextureData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9StringMacros.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9SystemDesc.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9TextureData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9TextureManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9VBManager.h
# End Source File
# Begin Source File

SOURCE=..\..\NiDynamicGeometryGroup.h
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryBufferData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryGroup.h
# End Source File
# Begin Source File

SOURCE=..\..\NiPackerMacros.h
# End Source File
# Begin Source File

SOURCE=..\..\NiRendererExtraData.h
# End Source File
# Begin Source File

SOURCE=..\..\NiStaticGeometryGroup.h
# End Source File
# Begin Source File

SOURCE=..\..\NiUnsharedGeometryGroup.h
# End Source File
# Begin Source File

SOURCE=..\..\NiVBBlock.h
# End Source File
# Begin Source File

SOURCE=..\..\NiVBChip.h
# End Source File
# Begin Source File

SOURCE=..\..\NiVBDynamicSet.h
# End Source File
# Begin Source File

SOURCE=..\..\NiVBSet.h
# End Source File
# End Group
# Begin Group "Inline Files"

# PROP Default_Filter "inl"
# Begin Source File

SOURCE=..\..\NiD3DGlobalConstantEntry.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DHLSLPixelShader.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DHLSLVertexShader.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DPass.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DPixelShader.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DRenderState.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DRenderStateGroup.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShader.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderConstantMap.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderConstantMapEntry.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderDeclaration.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderFactory.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderInterface.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderLibraryVersion.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgram.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreator.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorAsm.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorHLSL.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramCreatorObj.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DShaderProgramFactory.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DTextureStage.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DTextureStageGroup.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DTimeSyncController.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiD3DVertexShader.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Direct3DTexture.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9PixelFormat.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9PropertyData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Renderer.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9RenderState.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9Resource.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9SystemDesc.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiDX9TextureData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryBufferData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiGeometryGroup.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiRendererExtraData.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiVBBlock.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiVBChip.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiVBDynamicSet.inl
# End Source File
# Begin Source File

SOURCE=..\..\NiVBSet.inl
# End Source File
# End Group
# End Target
# End Project
