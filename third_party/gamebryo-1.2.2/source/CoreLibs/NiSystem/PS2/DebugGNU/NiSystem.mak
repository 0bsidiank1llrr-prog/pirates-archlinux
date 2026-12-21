####################################################
# PS2 Makefile generated for GNU Make by ProDG VSI #
####################################################

.SILENT:
.SUFFIXES:
.SUFFIXES: .c .cpp .cxx .cc .s .asm .dsm

OUTDIR = ./DebugGNU
INTDIR = ./DebugGNU

LIBS=\

AS=ps2cc
AS_FLAGS=\
	-D_DEBUG\
	-DSN_TARGET_PS2\
	-DPS2\
	-DNO_TIMELOCK\
	-I"C:/usr/local/sce/ee/include"\
	-I"C:/usr/local/sce/common/include"\
	-I".."\
	-I. -c\
	-fdevstudio\

DVP=ps2cc
DVP_FLAGS=\
	-D_DEBUG\
	-DSN_TARGET_PS2\
	-DPS2\
	-DNO_TIMELOCK\
	-I"C:/usr/local/sce/ee/include"\
	-I"C:/usr/local/sce/common/include"\
	-I".."\
	-I. -fdevstudio -c\

CC=ps2cc
CC_FLAGS=\
	-D_DEBUG\
	-DSN_TARGET_PS2\
	-DPS2\
	-DNO_TIMELOCK\
	-I"C:/usr/local/sce/ee/include"\
	-I"C:/usr/local/sce/common/include"\
	-I".."\
	-I. -c\
	-fdevstudio\
	-MMD\
	-mvu0-use-vf0-vf31\
	-mno-check-zero-division\
	-ffast-math\
	-Wall\
	-Wno-uninitialized\
	-Wno-switch\
	-Wno-parentheses\
	-Wpromote-doubles\
	-Wsoftware-math-library\
	-G0\

CXX=ps2cc
CXX_FLAGS=\
	-D_DEBUG\
	-DSN_TARGET_PS2\
	-DPS2\
	-DNO_TIMELOCK\
	-I"C:/usr/local/sce/ee/include"\
	-I"C:/usr/local/sce/common/include"\
	-I".."\
	-I. -c\
	-fdevstudio\
	-MMD\
	-mvu0-use-vf0-vf31\
	-mno-check-zero-division\
	-fno-rtti\
	-ffast-math\
	-Wall\
	-Wno-uninitialized\
	-Wno-switch\
	-Wno-reorder\
	-Wno-parentheses\
	-Wpromote-doubles\
	-Wsoftware-math-library\
	-G0\

AR=snarl

OBJS=\
	"./DebugGNU/NiBinaryStream.obj"\
	"./DebugGNU/NiCriticalSection.obj"\
	"./DebugGNU/NiFile.obj"\
	"./DebugGNU/NiFile_PS2.obj"\
	"./DebugGNU/NiFilename.obj"\
	"./DebugGNU/NiLog.obj"\
	"./DebugGNU/NiLog_PS2.obj"\
	"./DebugGNU/NiLogBehavior.obj"\
	"./DebugGNU/NiMemManager.obj"\
	"./DebugGNU/NiMemManager_PS2.obj"\
	"./DebugGNU/NiMemStream.obj"\
	"./DebugGNU/NiMessageBox.obj"\
	"./DebugGNU/NiPS2Allocator.obj"\
	"./DebugGNU/NiSearchPath.obj"\
	"./DebugGNU/NiStaticDataManager.obj"\
	"./DebugGNU/NiSystem.obj"\
	"./DebugGNU/NiSystemSDM.obj"\

COMPILE: $(OBJS)

"./DebugGNU/NiBinaryStream.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiBinaryStream.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiBinaryStream.cpp" -o $@

"./DebugGNU/NiCriticalSection.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiCriticalSection.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiCriticalSection.cpp" -o $@

"./DebugGNU/NiFile.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiFile.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiFile.cpp" -o $@

"./DebugGNU/NiFile_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiFile_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiFile_PS2.cpp" -o $@

"./DebugGNU/NiFilename.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiFilename.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiFilename.cpp" -o $@

"./DebugGNU/NiLog.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiLog.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiLog.cpp" -o $@

"./DebugGNU/NiLog_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiLog_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiLog_PS2.cpp" -o $@

"./DebugGNU/NiLogBehavior.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiLogBehavior.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiLogBehavior.cpp" -o $@

"./DebugGNU/NiMemManager.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiMemManager.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiMemManager.cpp" -o $@

"./DebugGNU/NiMemManager_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiMemManager_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiMemManager_PS2.cpp" -o $@

"./DebugGNU/NiMemStream.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiMemStream.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiMemStream.cpp" -o $@

"./DebugGNU/NiMessageBox.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiMessageBox.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiMessageBox.cpp" -o $@

"./DebugGNU/NiPS2Allocator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiPS2Allocator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiPS2Allocator.cpp" -o $@

"./DebugGNU/NiSearchPath.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiSearchPath.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiSearchPath.cpp" -o $@

"./DebugGNU/NiStaticDataManager.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiStaticDataManager.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiStaticDataManager.cpp" -o $@

"./DebugGNU/NiSystem.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiSystem.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/PS2/NiSystem.cpp" -o $@

"./DebugGNU/NiSystemSDM.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiSystemSDM.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiSystem/NiSystemSDM.cpp" -o $@

LIB: "../../../sdk/PS2/Lib/DebugGNU/NiSystem.lib"

"../../../sdk/PS2/Lib/DebugGNU/NiSystem.lib" : $(OBJS)
	@echo ProDG Creating Library $@
	$(AR) -M <"$(INTDIR)/_lib.txt"

