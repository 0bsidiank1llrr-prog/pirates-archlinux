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
	-I"../../NiSystem"\
	-I"../../NiSystem/PS2"\
	-I"../../NiMain"\
	-I"../../NiMain/PS2"\
	-I"../../NiAnimation"\
	-I"../../NiAnimation/PS2"\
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
	-I"../../NiSystem"\
	-I"../../NiSystem/PS2"\
	-I"../../NiMain"\
	-I"../../NiMain/PS2"\
	-I"../../NiAnimation"\
	-I"../../NiAnimation/PS2"\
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
	-I"../../NiSystem"\
	-I"../../NiSystem/PS2"\
	-I"../../NiMain"\
	-I"../../NiMain/PS2"\
	-I"../../NiAnimation"\
	-I"../../NiAnimation/PS2"\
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
	-I"../../NiSystem"\
	-I"../../NiSystem/PS2"\
	-I"../../NiMain"\
	-I"../../NiMain/PS2"\
	-I"../../NiAnimation"\
	-I"../../NiAnimation/PS2"\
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
	"./DebugGNU/NiEmitterModifier.obj"\
	"./DebugGNU/NiGravity.obj"\
	"./DebugGNU/NiOldParticlePCH.obj"\
	"./DebugGNU/NiOldParticleSDM.obj"\
	"./DebugGNU/NiParticleBomb.obj"\
	"./DebugGNU/NiParticleCollider.obj"\
	"./DebugGNU/NiParticleColorModifier.obj"\
	"./DebugGNU/NiParticleGrowFade.obj"\
	"./DebugGNU/NiParticleMeshModifier.obj"\
	"./DebugGNU/NiParticleModifier.obj"\
	"./DebugGNU/NiParticleRotation.obj"\
	"./DebugGNU/NiParticleSystemController.obj"\
	"./DebugGNU/NiPlanarCollider.obj"\
	"./DebugGNU/NiSphericalCollider.obj"\

COMPILE: $(OBJS)

"./DebugGNU/NiEmitterModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiEmitterModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiEmitterModifier.cpp" -o $@

"./DebugGNU/NiGravity.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiGravity.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiGravity.cpp" -o $@

"./DebugGNU/NiOldParticlePCH.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiOldParticlePCH.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiOldParticlePCH.cpp" -o $@

"./DebugGNU/NiOldParticleSDM.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiOldParticleSDM.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiOldParticleSDM.cpp" -o $@

"./DebugGNU/NiParticleBomb.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleBomb.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleBomb.cpp" -o $@

"./DebugGNU/NiParticleCollider.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleCollider.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleCollider.cpp" -o $@

"./DebugGNU/NiParticleColorModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleColorModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleColorModifier.cpp" -o $@

"./DebugGNU/NiParticleGrowFade.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleGrowFade.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleGrowFade.cpp" -o $@

"./DebugGNU/NiParticleMeshModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleMeshModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleMeshModifier.cpp" -o $@

"./DebugGNU/NiParticleModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleModifier.cpp" -o $@

"./DebugGNU/NiParticleRotation.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleRotation.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleRotation.cpp" -o $@

"./DebugGNU/NiParticleSystemController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleSystemController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiParticleSystemController.cpp" -o $@

"./DebugGNU/NiPlanarCollider.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiPlanarCollider.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiPlanarCollider.cpp" -o $@

"./DebugGNU/NiSphericalCollider.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiSphericalCollider.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiOldParticle/NiSphericalCollider.cpp" -o $@

LIB: "../../../sdk/PS2/Lib/DebugGNU/NiOldParticle.lib"

"../../../sdk/PS2/Lib/DebugGNU/NiOldParticle.lib" : $(OBJS)
	@echo ProDG Creating Library $@
	$(AR) -M <"$(INTDIR)/_lib.txt"

