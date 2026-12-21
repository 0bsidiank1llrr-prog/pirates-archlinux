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
	"./DebugGNU/NiActorManager.obj"\
	"./DebugGNU/NiAlphaController.obj"\
	"./DebugGNU/NiAnimationKey.obj"\
	"./DebugGNU/NiAnimationPCH.obj"\
	"./DebugGNU/NiAnimationSDM.obj"\
	"./DebugGNU/NiBezFloatKey.obj"\
	"./DebugGNU/NiBezPosKey.obj"\
	"./DebugGNU/NiBezRotKey.obj"\
	"./DebugGNU/NiBlendAccumTransformInterpolator.obj"\
	"./DebugGNU/NiBlendBoolInterpolator.obj"\
	"./DebugGNU/NiBlendColorInterpolator.obj"\
	"./DebugGNU/NiBlendFloatInterpolator.obj"\
	"./DebugGNU/NiBlendInterpolator.obj"\
	"./DebugGNU/NiBlendPoint3Interpolator.obj"\
	"./DebugGNU/NiBlendQuaternionInterpolator.obj"\
	"./DebugGNU/NiBlendTransformInterpolator.obj"\
	"./DebugGNU/NiBoneLODController.obj"\
	"./DebugGNU/NiBoolData.obj"\
	"./DebugGNU/NiBoolInterpController.obj"\
	"./DebugGNU/NiBoolInterpolator.obj"\
	"./DebugGNU/NiBoolKey.obj"\
	"./DebugGNU/NiBoolTimelineInterpolator.obj"\
	"./DebugGNU/NiBSplineBasisData.obj"\
	"./DebugGNU/NiBSplineColorInterpolator.obj"\
	"./DebugGNU/NiBSplineCompColorInterpolator.obj"\
	"./DebugGNU/NiBSplineCompFloatInterpolator.obj"\
	"./DebugGNU/NiBSplineCompPoint3Interpolator.obj"\
	"./DebugGNU/NiBSplineCompTransformInterpolator.obj"\
	"./DebugGNU/NiBSplineData.obj"\
	"./DebugGNU/NiBSplineFloatInterpolator.obj"\
	"./DebugGNU/NiBSplineInterpolator.obj"\
	"./DebugGNU/NiBSplinePoint3Interpolator.obj"\
	"./DebugGNU/NiBSplineTransformInterpolator.obj"\
	"./DebugGNU/NiColorData.obj"\
	"./DebugGNU/NiColorExtraDataController.obj"\
	"./DebugGNU/NiColorInterpController.obj"\
	"./DebugGNU/NiColorInterpolator.obj"\
	"./DebugGNU/NiColorKey.obj"\
	"./DebugGNU/NiControllerManager.obj"\
	"./DebugGNU/NiControllerSequence.obj"\
	"./DebugGNU/NiEulerRotKey.obj"\
	"./DebugGNU/NiExtraDataController.obj"\
	"./DebugGNU/NiFlipController.obj"\
	"./DebugGNU/NiFloatController.obj"\
	"./DebugGNU/NiFloatData.obj"\
	"./DebugGNU/NiFloatExtraDataController.obj"\
	"./DebugGNU/NiFloatInterpController.obj"\
	"./DebugGNU/NiFloatInterpolator.obj"\
	"./DebugGNU/NiFloatKey.obj"\
	"./DebugGNU/NiFloatsExtraDataController.obj"\
	"./DebugGNU/NiGeomMorpherController.obj"\
	"./DebugGNU/NiInterpController.obj"\
	"./DebugGNU/NiInterpolator.obj"\
	"./DebugGNU/NiInterpScalar.obj"\
	"./DebugGNU/NiKeyBasedInterpolator.obj"\
	"./DebugGNU/NiKeyframeManager.obj"\
	"./DebugGNU/NiKFMTool.obj"\
	"./DebugGNU/NiLightColorController.obj"\
	"./DebugGNU/NiLinColorKey.obj"\
	"./DebugGNU/NiLinFloatKey.obj"\
	"./DebugGNU/NiLinPosKey.obj"\
	"./DebugGNU/NiLinRotKey.obj"\
	"./DebugGNU/NiLookAtController.obj"\
	"./DebugGNU/NiLookAtInterpolator.obj"\
	"./DebugGNU/NiMaterialColorController.obj"\
	"./DebugGNU/NiMorphData.obj"\
	"./DebugGNU/NiMultiTargetTransformController.obj"\
	"./DebugGNU/NiOldAnimationConverter.obj"\
	"./DebugGNU/NiPathController.obj"\
	"./DebugGNU/NiPathInterpolator.obj"\
	"./DebugGNU/NiPoint3InterpController.obj"\
	"./DebugGNU/NiPoint3Interpolator.obj"\
	"./DebugGNU/NiPosData.obj"\
	"./DebugGNU/NiPosKey.obj"\
	"./DebugGNU/NiQuaternionInterpController.obj"\
	"./DebugGNU/NiQuaternionInterpolator.obj"\
	"./DebugGNU/NiQuatTransform.obj"\
	"./DebugGNU/NiRollController.obj"\
	"./DebugGNU/NiRotData.obj"\
	"./DebugGNU/NiRotKey.obj"\
	"./DebugGNU/NiSequence.obj"\
	"./DebugGNU/NiSequenceStreamHelper.obj"\
	"./DebugGNU/NiSingleInterpController.obj"\
	"./DebugGNU/NiStepBoolKey.obj"\
	"./DebugGNU/NiStepColorKey.obj"\
	"./DebugGNU/NiStepFloatKey.obj"\
	"./DebugGNU/NiStepPosKey.obj"\
	"./DebugGNU/NiStepRotKey.obj"\
	"./DebugGNU/NiStringPalette.obj"\
	"./DebugGNU/NiTCBFloatKey.obj"\
	"./DebugGNU/NiTCBPosKey.obj"\
	"./DebugGNU/NiTCBRotKey.obj"\
	"./DebugGNU/NiTextKey.obj"\
	"./DebugGNU/NiTextKeyExtraData.obj"\
	"./DebugGNU/NiTextureTransformController.obj"\
	"./DebugGNU/NiTransformController.obj"\
	"./DebugGNU/NiTransformData.obj"\
	"./DebugGNU/NiTransformInterpolator.obj"\
	"./DebugGNU/NiUVController.obj"\
	"./DebugGNU/NiUVData.obj"\
	"./DebugGNU/NiVisController.obj"\

COMPILE: $(OBJS)

"./DebugGNU/NiActorManager.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiActorManager.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiActorManager.cpp" -o $@

"./DebugGNU/NiAlphaController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiAlphaController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiAlphaController.cpp" -o $@

"./DebugGNU/NiAnimationKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiAnimationKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiAnimationKey.cpp" -o $@

"./DebugGNU/NiAnimationPCH.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiAnimationPCH.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiAnimationPCH.cpp" -o $@

"./DebugGNU/NiAnimationSDM.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiAnimationSDM.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiAnimationSDM.cpp" -o $@

"./DebugGNU/NiBezFloatKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBezFloatKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBezFloatKey.cpp" -o $@

"./DebugGNU/NiBezPosKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBezPosKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBezPosKey.cpp" -o $@

"./DebugGNU/NiBezRotKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBezRotKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBezRotKey.cpp" -o $@

"./DebugGNU/NiBlendAccumTransformInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendAccumTransformInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendAccumTransformInterpolator.cpp" -o $@

"./DebugGNU/NiBlendBoolInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendBoolInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendBoolInterpolator.cpp" -o $@

"./DebugGNU/NiBlendColorInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendColorInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendColorInterpolator.cpp" -o $@

"./DebugGNU/NiBlendFloatInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendFloatInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendFloatInterpolator.cpp" -o $@

"./DebugGNU/NiBlendInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendInterpolator.cpp" -o $@

"./DebugGNU/NiBlendPoint3Interpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendPoint3Interpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendPoint3Interpolator.cpp" -o $@

"./DebugGNU/NiBlendQuaternionInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendQuaternionInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendQuaternionInterpolator.cpp" -o $@

"./DebugGNU/NiBlendTransformInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendTransformInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBlendTransformInterpolator.cpp" -o $@

"./DebugGNU/NiBoneLODController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBoneLODController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBoneLODController.cpp" -o $@

"./DebugGNU/NiBoolData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBoolData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBoolData.cpp" -o $@

"./DebugGNU/NiBoolInterpController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBoolInterpController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBoolInterpController.cpp" -o $@

"./DebugGNU/NiBoolInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBoolInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBoolInterpolator.cpp" -o $@

"./DebugGNU/NiBoolKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBoolKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBoolKey.cpp" -o $@

"./DebugGNU/NiBoolTimelineInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBoolTimelineInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBoolTimelineInterpolator.cpp" -o $@

"./DebugGNU/NiBSplineBasisData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineBasisData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineBasisData.cpp" -o $@

"./DebugGNU/NiBSplineColorInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineColorInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineColorInterpolator.cpp" -o $@

"./DebugGNU/NiBSplineCompColorInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineCompColorInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineCompColorInterpolator.cpp" -o $@

"./DebugGNU/NiBSplineCompFloatInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineCompFloatInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineCompFloatInterpolator.cpp" -o $@

"./DebugGNU/NiBSplineCompPoint3Interpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineCompPoint3Interpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineCompPoint3Interpolator.cpp" -o $@

"./DebugGNU/NiBSplineCompTransformInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineCompTransformInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineCompTransformInterpolator.cpp" -o $@

"./DebugGNU/NiBSplineData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineData.cpp" -o $@

"./DebugGNU/NiBSplineFloatInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineFloatInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineFloatInterpolator.cpp" -o $@

"./DebugGNU/NiBSplineInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineInterpolator.cpp" -o $@

"./DebugGNU/NiBSplinePoint3Interpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplinePoint3Interpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplinePoint3Interpolator.cpp" -o $@

"./DebugGNU/NiBSplineTransformInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineTransformInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiBSplineTransformInterpolator.cpp" -o $@

"./DebugGNU/NiColorData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiColorData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiColorData.cpp" -o $@

"./DebugGNU/NiColorExtraDataController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiColorExtraDataController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiColorExtraDataController.cpp" -o $@

"./DebugGNU/NiColorInterpController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiColorInterpController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiColorInterpController.cpp" -o $@

"./DebugGNU/NiColorInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiColorInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiColorInterpolator.cpp" -o $@

"./DebugGNU/NiColorKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiColorKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiColorKey.cpp" -o $@

"./DebugGNU/NiControllerManager.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiControllerManager.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiControllerManager.cpp" -o $@

"./DebugGNU/NiControllerSequence.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiControllerSequence.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiControllerSequence.cpp" -o $@

"./DebugGNU/NiEulerRotKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiEulerRotKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiEulerRotKey.cpp" -o $@

"./DebugGNU/NiExtraDataController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiExtraDataController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiExtraDataController.cpp" -o $@

"./DebugGNU/NiFlipController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFlipController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFlipController.cpp" -o $@

"./DebugGNU/NiFloatController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatController.cpp" -o $@

"./DebugGNU/NiFloatData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatData.cpp" -o $@

"./DebugGNU/NiFloatExtraDataController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatExtraDataController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatExtraDataController.cpp" -o $@

"./DebugGNU/NiFloatInterpController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatInterpController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatInterpController.cpp" -o $@

"./DebugGNU/NiFloatInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatInterpolator.cpp" -o $@

"./DebugGNU/NiFloatKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatKey.cpp" -o $@

"./DebugGNU/NiFloatsExtraDataController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatsExtraDataController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiFloatsExtraDataController.cpp" -o $@

"./DebugGNU/NiGeomMorpherController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiGeomMorpherController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiGeomMorpherController.cpp" -o $@

"./DebugGNU/NiInterpController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiInterpController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiInterpController.cpp" -o $@

"./DebugGNU/NiInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiInterpolator.cpp" -o $@

"./DebugGNU/NiInterpScalar.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiInterpScalar.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiInterpScalar.cpp" -o $@

"./DebugGNU/NiKeyBasedInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiKeyBasedInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiKeyBasedInterpolator.cpp" -o $@

"./DebugGNU/NiKeyframeManager.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiKeyframeManager.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiKeyframeManager.cpp" -o $@

"./DebugGNU/NiKFMTool.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiKFMTool.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiKFMTool.cpp" -o $@

"./DebugGNU/NiLightColorController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLightColorController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLightColorController.cpp" -o $@

"./DebugGNU/NiLinColorKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLinColorKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLinColorKey.cpp" -o $@

"./DebugGNU/NiLinFloatKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLinFloatKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLinFloatKey.cpp" -o $@

"./DebugGNU/NiLinPosKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLinPosKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLinPosKey.cpp" -o $@

"./DebugGNU/NiLinRotKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLinRotKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLinRotKey.cpp" -o $@

"./DebugGNU/NiLookAtController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLookAtController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLookAtController.cpp" -o $@

"./DebugGNU/NiLookAtInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLookAtInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiLookAtInterpolator.cpp" -o $@

"./DebugGNU/NiMaterialColorController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiMaterialColorController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiMaterialColorController.cpp" -o $@

"./DebugGNU/NiMorphData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiMorphData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiMorphData.cpp" -o $@

"./DebugGNU/NiMultiTargetTransformController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiMultiTargetTransformController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiMultiTargetTransformController.cpp" -o $@

"./DebugGNU/NiOldAnimationConverter.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiOldAnimationConverter.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiOldAnimationConverter.cpp" -o $@

"./DebugGNU/NiPathController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiPathController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiPathController.cpp" -o $@

"./DebugGNU/NiPathInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiPathInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiPathInterpolator.cpp" -o $@

"./DebugGNU/NiPoint3InterpController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiPoint3InterpController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiPoint3InterpController.cpp" -o $@

"./DebugGNU/NiPoint3Interpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiPoint3Interpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiPoint3Interpolator.cpp" -o $@

"./DebugGNU/NiPosData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiPosData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiPosData.cpp" -o $@

"./DebugGNU/NiPosKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiPosKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiPosKey.cpp" -o $@

"./DebugGNU/NiQuaternionInterpController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiQuaternionInterpController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiQuaternionInterpController.cpp" -o $@

"./DebugGNU/NiQuaternionInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiQuaternionInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiQuaternionInterpolator.cpp" -o $@

"./DebugGNU/NiQuatTransform.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiQuatTransform.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiQuatTransform.cpp" -o $@

"./DebugGNU/NiRollController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiRollController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiRollController.cpp" -o $@

"./DebugGNU/NiRotData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiRotData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiRotData.cpp" -o $@

"./DebugGNU/NiRotKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiRotKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiRotKey.cpp" -o $@

"./DebugGNU/NiSequence.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiSequence.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiSequence.cpp" -o $@

"./DebugGNU/NiSequenceStreamHelper.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiSequenceStreamHelper.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiSequenceStreamHelper.cpp" -o $@

"./DebugGNU/NiSingleInterpController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiSingleInterpController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiSingleInterpController.cpp" -o $@

"./DebugGNU/NiStepBoolKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiStepBoolKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiStepBoolKey.cpp" -o $@

"./DebugGNU/NiStepColorKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiStepColorKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiStepColorKey.cpp" -o $@

"./DebugGNU/NiStepFloatKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiStepFloatKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiStepFloatKey.cpp" -o $@

"./DebugGNU/NiStepPosKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiStepPosKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiStepPosKey.cpp" -o $@

"./DebugGNU/NiStepRotKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiStepRotKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiStepRotKey.cpp" -o $@

"./DebugGNU/NiStringPalette.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiStringPalette.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiStringPalette.cpp" -o $@

"./DebugGNU/NiTCBFloatKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTCBFloatKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTCBFloatKey.cpp" -o $@

"./DebugGNU/NiTCBPosKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTCBPosKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTCBPosKey.cpp" -o $@

"./DebugGNU/NiTCBRotKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTCBRotKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTCBRotKey.cpp" -o $@

"./DebugGNU/NiTextKey.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTextKey.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTextKey.cpp" -o $@

"./DebugGNU/NiTextKeyExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTextKeyExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTextKeyExtraData.cpp" -o $@

"./DebugGNU/NiTextureTransformController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTextureTransformController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTextureTransformController.cpp" -o $@

"./DebugGNU/NiTransformController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTransformController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTransformController.cpp" -o $@

"./DebugGNU/NiTransformData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTransformData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTransformData.cpp" -o $@

"./DebugGNU/NiTransformInterpolator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTransformInterpolator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiTransformInterpolator.cpp" -o $@

"./DebugGNU/NiUVController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiUVController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiUVController.cpp" -o $@

"./DebugGNU/NiUVData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiUVData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiUVData.cpp" -o $@

"./DebugGNU/NiVisController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiVisController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiAnimation/NiVisController.cpp" -o $@

LIB: "../../../sdk/PS2/Lib/DebugGNU/NiAnimation.lib"

"../../../sdk/PS2/Lib/DebugGNU/NiAnimation.lib" : $(OBJS)
	@echo ProDG Creating Library $@
	$(AR) -M <"$(INTDIR)/_lib.txt"

