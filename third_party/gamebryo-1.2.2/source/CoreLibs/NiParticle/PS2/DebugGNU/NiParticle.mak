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
	"./DebugGNU/NiMeshParticleSystem.obj"\
	"./DebugGNU/NiMeshPSysData.obj"\
	"./DebugGNU/NiParticleInfo.obj"\
	"./DebugGNU/NiParticlePCH.obj"\
	"./DebugGNU/NiParticleSDM.obj"\
	"./DebugGNU/NiParticleSystem.obj"\
	"./DebugGNU/NiPSysAgeDeathModifier.obj"\
	"./DebugGNU/NiPSysAirFieldAirFrictionCtlr.obj"\
	"./DebugGNU/NiPSysAirFieldInheritVelocityCtlr.obj"\
	"./DebugGNU/NiPSysAirFieldModifier.obj"\
	"./DebugGNU/NiPSysAirFieldSpreadCtlr.obj"\
	"./DebugGNU/NiPSysBombModifier.obj"\
	"./DebugGNU/NiPSysBoundUpdateModifier.obj"\
	"./DebugGNU/NiPSysBoxEmitter.obj"\
	"./DebugGNU/NiPSysCollider.obj"\
	"./DebugGNU/NiPSysColliderManager.obj"\
	"./DebugGNU/NiPSysColorModifier.obj"\
	"./DebugGNU/NiPSysCylinderEmitter.obj"\
	"./DebugGNU/NiPSysData.obj"\
	"./DebugGNU/NiPSysDragFieldModifier.obj"\
	"./DebugGNU/NiPSysDragModifier.obj"\
	"./DebugGNU/NiPSysEmitter.obj"\
	"./DebugGNU/NiPSysEmitterCtlr.obj"\
	"./DebugGNU/NiPSysEmitterCtlrData.obj"\
	"./DebugGNU/NiPSysEmitterDeclinationCtlr.obj"\
	"./DebugGNU/NiPSysEmitterInitialRadiusCtlr.obj"\
	"./DebugGNU/NiPSysEmitterLifeSpanCtlr.obj"\
	"./DebugGNU/NiPSysEmitterPlanarAngleCtlr.obj"\
	"./DebugGNU/NiPSysEmitterSpeedCtlr.obj"\
	"./DebugGNU/NiPSysFieldAttenuationCtlr.obj"\
	"./DebugGNU/NiPSysFieldMagnitudeCtlr.obj"\
	"./DebugGNU/NiPSysFieldMaxDistanceCtlr.obj"\
	"./DebugGNU/NiPSysFieldModifier.obj"\
	"./DebugGNU/NiPSysGravityFieldModifier.obj"\
	"./DebugGNU/NiPSysGravityModifier.obj"\
	"./DebugGNU/NiPSysGravityStrengthCtlr.obj"\
	"./DebugGNU/NiPSysGrowFadeModifier.obj"\
	"./DebugGNU/NiPSysMeshEmitter.obj"\
	"./DebugGNU/NiPSysMeshUpdateModifier.obj"\
	"./DebugGNU/NiPSysModifier.obj"\
	"./DebugGNU/NiPSysModifierActiveCtlr.obj"\
	"./DebugGNU/NiPSysModifierBoolCtlr.obj"\
	"./DebugGNU/NiPSysModifierCtlr.obj"\
	"./DebugGNU/NiPSysModifierFloatCtlr.obj"\
	"./DebugGNU/NiPSysPlanarCollider.obj"\
	"./DebugGNU/NiPSysPositionModifier.obj"\
	"./DebugGNU/NiPSysRadialFieldModifier.obj"\
	"./DebugGNU/NiPSysResetOnLoopCtlr.obj"\
	"./DebugGNU/NiPSysRotationModifier.obj"\
	"./DebugGNU/NiPSysSpawnModifier.obj"\
	"./DebugGNU/NiPSysSphereEmitter.obj"\
	"./DebugGNU/NiPSysSphericalCollider.obj"\
	"./DebugGNU/NiPSysTurbulenceFieldModifier.obj"\
	"./DebugGNU/NiPSysUpdateCtlr.obj"\
	"./DebugGNU/NiPSysVolumeEmitter.obj"\
	"./DebugGNU/NiPSysVortexFieldModifier.obj"\

COMPILE: $(OBJS)

"./DebugGNU/NiMeshParticleSystem.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiMeshParticleSystem.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiMeshParticleSystem.cpp" -o $@

"./DebugGNU/NiMeshPSysData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiMeshPSysData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiMeshPSysData.cpp" -o $@

"./DebugGNU/NiParticleInfo.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiParticleInfo.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiParticleInfo.cpp" -o $@

"./DebugGNU/NiParticlePCH.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiParticlePCH.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiParticlePCH.cpp" -o $@

"./DebugGNU/NiParticleSDM.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiParticleSDM.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiParticleSDM.cpp" -o $@

"./DebugGNU/NiParticleSystem.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiParticleSystem.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiParticleSystem.cpp" -o $@

"./DebugGNU/NiPSysAgeDeathModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysAgeDeathModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysAgeDeathModifier.cpp" -o $@

"./DebugGNU/NiPSysAirFieldAirFrictionCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysAirFieldAirFrictionCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysAirFieldAirFrictionCtlr.cpp" -o $@

"./DebugGNU/NiPSysAirFieldInheritVelocityCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysAirFieldInheritVelocityCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysAirFieldInheritVelocityCtlr.cpp" -o $@

"./DebugGNU/NiPSysAirFieldModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysAirFieldModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysAirFieldModifier.cpp" -o $@

"./DebugGNU/NiPSysAirFieldSpreadCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysAirFieldSpreadCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysAirFieldSpreadCtlr.cpp" -o $@

"./DebugGNU/NiPSysBombModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysBombModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysBombModifier.cpp" -o $@

"./DebugGNU/NiPSysBoundUpdateModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysBoundUpdateModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysBoundUpdateModifier.cpp" -o $@

"./DebugGNU/NiPSysBoxEmitter.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysBoxEmitter.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysBoxEmitter.cpp" -o $@

"./DebugGNU/NiPSysCollider.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysCollider.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysCollider.cpp" -o $@

"./DebugGNU/NiPSysColliderManager.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysColliderManager.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysColliderManager.cpp" -o $@

"./DebugGNU/NiPSysColorModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysColorModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysColorModifier.cpp" -o $@

"./DebugGNU/NiPSysCylinderEmitter.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysCylinderEmitter.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysCylinderEmitter.cpp" -o $@

"./DebugGNU/NiPSysData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysData.cpp" -o $@

"./DebugGNU/NiPSysDragFieldModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysDragFieldModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysDragFieldModifier.cpp" -o $@

"./DebugGNU/NiPSysDragModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysDragModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysDragModifier.cpp" -o $@

"./DebugGNU/NiPSysEmitter.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitter.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitter.cpp" -o $@

"./DebugGNU/NiPSysEmitterCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterCtlr.cpp" -o $@

"./DebugGNU/NiPSysEmitterCtlrData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterCtlrData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterCtlrData.cpp" -o $@

"./DebugGNU/NiPSysEmitterDeclinationCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterDeclinationCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterDeclinationCtlr.cpp" -o $@

"./DebugGNU/NiPSysEmitterInitialRadiusCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterInitialRadiusCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterInitialRadiusCtlr.cpp" -o $@

"./DebugGNU/NiPSysEmitterLifeSpanCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterLifeSpanCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterLifeSpanCtlr.cpp" -o $@

"./DebugGNU/NiPSysEmitterPlanarAngleCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterPlanarAngleCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterPlanarAngleCtlr.cpp" -o $@

"./DebugGNU/NiPSysEmitterSpeedCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterSpeedCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysEmitterSpeedCtlr.cpp" -o $@

"./DebugGNU/NiPSysFieldAttenuationCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysFieldAttenuationCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysFieldAttenuationCtlr.cpp" -o $@

"./DebugGNU/NiPSysFieldMagnitudeCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysFieldMagnitudeCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysFieldMagnitudeCtlr.cpp" -o $@

"./DebugGNU/NiPSysFieldMaxDistanceCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysFieldMaxDistanceCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysFieldMaxDistanceCtlr.cpp" -o $@

"./DebugGNU/NiPSysFieldModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysFieldModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysFieldModifier.cpp" -o $@

"./DebugGNU/NiPSysGravityFieldModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysGravityFieldModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysGravityFieldModifier.cpp" -o $@

"./DebugGNU/NiPSysGravityModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysGravityModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysGravityModifier.cpp" -o $@

"./DebugGNU/NiPSysGravityStrengthCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysGravityStrengthCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysGravityStrengthCtlr.cpp" -o $@

"./DebugGNU/NiPSysGrowFadeModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysGrowFadeModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysGrowFadeModifier.cpp" -o $@

"./DebugGNU/NiPSysMeshEmitter.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysMeshEmitter.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysMeshEmitter.cpp" -o $@

"./DebugGNU/NiPSysMeshUpdateModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysMeshUpdateModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysMeshUpdateModifier.cpp" -o $@

"./DebugGNU/NiPSysModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysModifier.cpp" -o $@

"./DebugGNU/NiPSysModifierActiveCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysModifierActiveCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysModifierActiveCtlr.cpp" -o $@

"./DebugGNU/NiPSysModifierBoolCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysModifierBoolCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysModifierBoolCtlr.cpp" -o $@

"./DebugGNU/NiPSysModifierCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysModifierCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysModifierCtlr.cpp" -o $@

"./DebugGNU/NiPSysModifierFloatCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysModifierFloatCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysModifierFloatCtlr.cpp" -o $@

"./DebugGNU/NiPSysPlanarCollider.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysPlanarCollider.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysPlanarCollider.cpp" -o $@

"./DebugGNU/NiPSysPositionModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysPositionModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysPositionModifier.cpp" -o $@

"./DebugGNU/NiPSysRadialFieldModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysRadialFieldModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysRadialFieldModifier.cpp" -o $@

"./DebugGNU/NiPSysResetOnLoopCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysResetOnLoopCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysResetOnLoopCtlr.cpp" -o $@

"./DebugGNU/NiPSysRotationModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysRotationModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysRotationModifier.cpp" -o $@

"./DebugGNU/NiPSysSpawnModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysSpawnModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysSpawnModifier.cpp" -o $@

"./DebugGNU/NiPSysSphereEmitter.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysSphereEmitter.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysSphereEmitter.cpp" -o $@

"./DebugGNU/NiPSysSphericalCollider.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysSphericalCollider.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysSphericalCollider.cpp" -o $@

"./DebugGNU/NiPSysTurbulenceFieldModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysTurbulenceFieldModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysTurbulenceFieldModifier.cpp" -o $@

"./DebugGNU/NiPSysUpdateCtlr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysUpdateCtlr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysUpdateCtlr.cpp" -o $@

"./DebugGNU/NiPSysVolumeEmitter.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysVolumeEmitter.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysVolumeEmitter.cpp" -o $@

"./DebugGNU/NiPSysVortexFieldModifier.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysVortexFieldModifier.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiParticle/NiPSysVortexFieldModifier.cpp" -o $@

LIB: "../../../sdk/PS2/Lib/DebugGNU/NiParticle.lib"

"../../../sdk/PS2/Lib/DebugGNU/NiParticle.lib" : $(OBJS)
	@echo ProDG Creating Library $@
	$(AR) -M <"$(INTDIR)/_lib.txt"

