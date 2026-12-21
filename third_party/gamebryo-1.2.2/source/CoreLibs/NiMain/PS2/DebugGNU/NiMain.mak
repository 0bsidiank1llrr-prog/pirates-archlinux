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
	-I"../../NiSystem"\
	-I"../../NiSystem/PS2"\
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
	-I"../../NiSystem"\
	-I"../../NiSystem/PS2"\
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
	-I"../../NiSystem"\
	-I"../../NiSystem/PS2"\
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
	-I"../../NiSystem"\
	-I"../../NiSystem/PS2"\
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
	"./DebugGNU/NiAccumulator.obj"\
	"./DebugGNU/NiAlphaAccumulator.obj"\
	"./DebugGNU/NiAlphaProperty.obj"\
	"./DebugGNU/NiAmbientLight.obj"\
	"./DebugGNU/NiAVObject.obj"\
	"./DebugGNU/NiAVObject_PS2.obj"\
	"./DebugGNU/NiAVObjectPalette.obj"\
	"./DebugGNU/NiBackToFrontAccumulator.obj"\
	"./DebugGNU/NiBillboardNode.obj"\
	"./DebugGNU/NiBinaryExtraData.obj"\
	"./DebugGNU/NiBltSource.obj"\
	"./DebugGNU/NiBMPReader.obj"\
	"./DebugGNU/NiBooleanExtraData.obj"\
	"./DebugGNU/NiBound.obj"\
	"./DebugGNU/NiBound_PS2.obj"\
	"./DebugGNU/NiBSPNode.obj"\
	"./DebugGNU/NiCamera.obj"\
	"./DebugGNU/NiCollisionObject.obj"\
	"./DebugGNU/NiColor.obj"\
	"./DebugGNU/NiColorExtraData.obj"\
	"./DebugGNU/NiCompUtility.obj"\
	"./DebugGNU/NiDDSReader.obj"\
	"./DebugGNU/NiDefaultAVObjectPalette.obj"\
	"./DebugGNU/NiDevImageConverter.obj"\
	"./DebugGNU/NiDirectionalLight.obj"\
	"./DebugGNU/NiDitherProperty.obj"\
	"./DebugGNU/NiDynamicEffect.obj"\
	"./DebugGNU/NiDynamicEffectState.obj"\
	"./DebugGNU/NiExtraData.obj"\
	"./DebugGNU/NiFloatExtraData.obj"\
	"./DebugGNU/NiFloatsExtraData.obj"\
	"./DebugGNU/NiFogProperty.obj"\
	"./DebugGNU/NiFrustum.obj"\
	"./DebugGNU/NiGeometry.obj"\
	"./DebugGNU/NiGeometryData.obj"\
	"./DebugGNU/NiImageConverter.obj"\
	"./DebugGNU/NiIntegerExtraData.obj"\
	"./DebugGNU/NiIntegersExtraData.obj"\
	"./DebugGNU/NiLight.obj"\
	"./DebugGNU/NiLines.obj"\
	"./DebugGNU/NiLinesData.obj"\
	"./DebugGNU/NiLODData.obj"\
	"./DebugGNU/NiLODNode.obj"\
	"./DebugGNU/NiMainSDM.obj"\
	"./DebugGNU/NiMaterialProperty.obj"\
	"./DebugGNU/NiMath.obj"\
	"./DebugGNU/NiMath_PS2.obj"\
	"./DebugGNU/NiMatrix3.obj"\
	"./DebugGNU/NiMatrix4_PS2.obj"\
	"./DebugGNU/NiNIFImageReader.obj"\
	"./DebugGNU/NiNode.obj"\
	"./DebugGNU/NiObject.obj"\
	"./DebugGNU/NiObjectGroup.obj"\
	"./DebugGNU/NiObjectNET.obj"\
	"./DebugGNU/NiPalette.obj"\
	"./DebugGNU/NiParticleMeshes.obj"\
	"./DebugGNU/NiParticleMeshesData.obj"\
	"./DebugGNU/NiParticles.obj"\
	"./DebugGNU/NiParticlesData.obj"\
	"./DebugGNU/NiPixelData.obj"\
	"./DebugGNU/NiPixelData_PS2.obj"\
	"./DebugGNU/NiPixelFormat.obj"\
	"./DebugGNU/NiPlane.obj"\
	"./DebugGNU/NiPoint2.obj"\
	"./DebugGNU/NiPoint3.obj"\
	"./DebugGNU/NiPoint3_PS2.obj"\
	"./DebugGNU/NiPoint4_PS2.obj"\
	"./DebugGNU/NiPointLight.obj"\
	"./DebugGNU/NiProcessor.obj"\
	"./DebugGNU/NiProfile.obj"\
	"./DebugGNU/NiProperty.obj"\
	"./DebugGNU/NiPropertyState.obj"\
	"./DebugGNU/NiQuaternion.obj"\
	"./DebugGNU/NiQuaternion_PS2.obj"\
	"./DebugGNU/NiRangeLODData.obj"\
	"./DebugGNU/NiRefObject.obj"\
	"./DebugGNU/NiRenderedCubeMap.obj"\
	"./DebugGNU/NiRenderedTexture.obj"\
	"./DebugGNU/NiRenderer.obj"\
	"./DebugGNU/NiRendererSpecificProperty.obj"\
	"./DebugGNU/NiRTTI.obj"\
	"./DebugGNU/NiSCMExtraData.obj"\
	"./DebugGNU/NiScreenGeometry.obj"\
	"./DebugGNU/NiScreenGeometryData.obj"\
	"./DebugGNU/NiScreenLODData.obj"\
	"./DebugGNU/NiScreenPolygon.obj"\
	"./DebugGNU/NiScreenSpaceCamera.obj"\
	"./DebugGNU/NiScreenTexture.obj"\
	"./DebugGNU/NiSGIReader.obj"\
	"./DebugGNU/NiShadeProperty.obj"\
	"./DebugGNU/NiShader.obj"\
	"./DebugGNU/NiSkinData.obj"\
	"./DebugGNU/NiSkinInstance.obj"\
	"./DebugGNU/NiSkinInstance_PS2.obj"\
	"./DebugGNU/NiSkinPartition.obj"\
	"./DebugGNU/NiSortAdjustNode.obj"\
	"./DebugGNU/NiSourceCubeMap.obj"\
	"./DebugGNU/NiSourceTexture.obj"\
	"./DebugGNU/NiSpecularProperty.obj"\
	"./DebugGNU/NiSpotLight.obj"\
	"./DebugGNU/NiStencilProperty.obj"\
	"./DebugGNU/NiStream.obj"\
	"./DebugGNU/NiStream_PS2.obj"\
	"./DebugGNU/NiStringExtraData.obj"\
	"./DebugGNU/NiStringsExtraData.obj"\
	"./DebugGNU/NiSwitchNode.obj"\
	"./DebugGNU/NiSwitchStringExtraData.obj"\
	"./DebugGNU/NiTexture.obj"\
	"./DebugGNU/NiTextureAccumulator.obj"\
	"./DebugGNU/NiTextureCodec.obj"\
	"./DebugGNU/NiTextureEffect.obj"\
	"./DebugGNU/NiTextureTransform.obj"\
	"./DebugGNU/NiTexturingProperty.obj"\
	"./DebugGNU/NiTGAReader.obj"\
	"./DebugGNU/NiTimeController.obj"\
	"./DebugGNU/NiTPointerAllocator.obj"\
	"./DebugGNU/NiTransform.obj"\
	"./DebugGNU/NiTriBasedGeom.obj"\
	"./DebugGNU/NiTriBasedGeomData.obj"\
	"./DebugGNU/NiTriShape.obj"\
	"./DebugGNU/NiTriShapeData.obj"\
	"./DebugGNU/NiTriShapeData_PS2.obj"\
	"./DebugGNU/NiTriShapeDynamicData.obj"\
	"./DebugGNU/NiTriStrips.obj"\
	"./DebugGNU/NiTriStripsData.obj"\
	"./DebugGNU/NiTriStripsData_PS2.obj"\
	"./DebugGNU/NiVectorExtraData.obj"\
	"./DebugGNU/NiVertexColorProperty.obj"\
	"./DebugGNU/NiVertWeightsExtraData.obj"\
	"./DebugGNU/NiViewerStrings.obj"\
	"./DebugGNU/NiWireframeProperty.obj"\
	"./DebugGNU/NiZBufferProperty.obj"\

COMPILE: $(OBJS)

"./DebugGNU/NiAccumulator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiAccumulator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiAccumulator.cpp" -o $@

"./DebugGNU/NiAlphaAccumulator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiAlphaAccumulator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiAlphaAccumulator.cpp" -o $@

"./DebugGNU/NiAlphaProperty.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiAlphaProperty.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiAlphaProperty.cpp" -o $@

"./DebugGNU/NiAmbientLight.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiAmbientLight.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiAmbientLight.cpp" -o $@

"./DebugGNU/NiAVObject.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiAVObject.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiAVObject.cpp" -o $@

"./DebugGNU/NiAVObject_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiAVObject_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiAVObject_PS2.cpp" -o $@

"./DebugGNU/NiAVObjectPalette.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiAVObjectPalette.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiAVObjectPalette.cpp" -o $@

"./DebugGNU/NiBackToFrontAccumulator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBackToFrontAccumulator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBackToFrontAccumulator.cpp" -o $@

"./DebugGNU/NiBillboardNode.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBillboardNode.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBillboardNode.cpp" -o $@

"./DebugGNU/NiBinaryExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBinaryExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBinaryExtraData.cpp" -o $@

"./DebugGNU/NiBltSource.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBltSource.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBltSource.cpp" -o $@

"./DebugGNU/NiBMPReader.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBMPReader.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBMPReader.cpp" -o $@

"./DebugGNU/NiBooleanExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBooleanExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBooleanExtraData.cpp" -o $@

"./DebugGNU/NiBound.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBound.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBound.cpp" -o $@

"./DebugGNU/NiBound_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiBound_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiBound_PS2.cpp" -o $@

"./DebugGNU/NiBSPNode.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBSPNode.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiBSPNode.cpp" -o $@

"./DebugGNU/NiCamera.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiCamera.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiCamera.cpp" -o $@

"./DebugGNU/NiCollisionObject.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiCollisionObject.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiCollisionObject.cpp" -o $@

"./DebugGNU/NiColor.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiColor.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiColor.cpp" -o $@

"./DebugGNU/NiColorExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiColorExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiColorExtraData.cpp" -o $@

"./DebugGNU/NiCompUtility.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiCompUtility.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiCompUtility.cpp" -o $@

"./DebugGNU/NiDDSReader.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDDSReader.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDDSReader.cpp" -o $@

"./DebugGNU/NiDefaultAVObjectPalette.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDefaultAVObjectPalette.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDefaultAVObjectPalette.cpp" -o $@

"./DebugGNU/NiDevImageConverter.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDevImageConverter.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDevImageConverter.cpp" -o $@

"./DebugGNU/NiDirectionalLight.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDirectionalLight.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDirectionalLight.cpp" -o $@

"./DebugGNU/NiDitherProperty.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDitherProperty.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDitherProperty.cpp" -o $@

"./DebugGNU/NiDynamicEffect.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDynamicEffect.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDynamicEffect.cpp" -o $@

"./DebugGNU/NiDynamicEffectState.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDynamicEffectState.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiDynamicEffectState.cpp" -o $@

"./DebugGNU/NiExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiExtraData.cpp" -o $@

"./DebugGNU/NiFloatExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiFloatExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiFloatExtraData.cpp" -o $@

"./DebugGNU/NiFloatsExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiFloatsExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiFloatsExtraData.cpp" -o $@

"./DebugGNU/NiFogProperty.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiFogProperty.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiFogProperty.cpp" -o $@

"./DebugGNU/NiFrustum.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiFrustum.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiFrustum.cpp" -o $@

"./DebugGNU/NiGeometry.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiGeometry.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiGeometry.cpp" -o $@

"./DebugGNU/NiGeometryData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiGeometryData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiGeometryData.cpp" -o $@

"./DebugGNU/NiImageConverter.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiImageConverter.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiImageConverter.cpp" -o $@

"./DebugGNU/NiIntegerExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiIntegerExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiIntegerExtraData.cpp" -o $@

"./DebugGNU/NiIntegersExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiIntegersExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiIntegersExtraData.cpp" -o $@

"./DebugGNU/NiLight.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiLight.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiLight.cpp" -o $@

"./DebugGNU/NiLines.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiLines.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiLines.cpp" -o $@

"./DebugGNU/NiLinesData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiLinesData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiLinesData.cpp" -o $@

"./DebugGNU/NiLODData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiLODData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiLODData.cpp" -o $@

"./DebugGNU/NiLODNode.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiLODNode.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiLODNode.cpp" -o $@

"./DebugGNU/NiMainSDM.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiMainSDM.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiMainSDM.cpp" -o $@

"./DebugGNU/NiMaterialProperty.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiMaterialProperty.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiMaterialProperty.cpp" -o $@

"./DebugGNU/NiMath.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiMath.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiMath.cpp" -o $@

"./DebugGNU/NiMath_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiMath_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiMath_PS2.cpp" -o $@

"./DebugGNU/NiMatrix3.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiMatrix3.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiMatrix3.cpp" -o $@

"./DebugGNU/NiMatrix4_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiMatrix4_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiMatrix4_PS2.cpp" -o $@

"./DebugGNU/NiNIFImageReader.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiNIFImageReader.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiNIFImageReader.cpp" -o $@

"./DebugGNU/NiNode.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiNode.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiNode.cpp" -o $@

"./DebugGNU/NiObject.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiObject.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiObject.cpp" -o $@

"./DebugGNU/NiObjectGroup.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiObjectGroup.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiObjectGroup.cpp" -o $@

"./DebugGNU/NiObjectNET.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiObjectNET.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiObjectNET.cpp" -o $@

"./DebugGNU/NiPalette.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPalette.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPalette.cpp" -o $@

"./DebugGNU/NiParticleMeshes.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiParticleMeshes.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiParticleMeshes.cpp" -o $@

"./DebugGNU/NiParticleMeshesData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiParticleMeshesData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiParticleMeshesData.cpp" -o $@

"./DebugGNU/NiParticles.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiParticles.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiParticles.cpp" -o $@

"./DebugGNU/NiParticlesData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiParticlesData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiParticlesData.cpp" -o $@

"./DebugGNU/NiPixelData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPixelData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPixelData.cpp" -o $@

"./DebugGNU/NiPixelData_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiPixelData_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiPixelData_PS2.cpp" -o $@

"./DebugGNU/NiPixelFormat.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPixelFormat.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPixelFormat.cpp" -o $@

"./DebugGNU/NiPlane.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPlane.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPlane.cpp" -o $@

"./DebugGNU/NiPoint2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPoint2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPoint2.cpp" -o $@

"./DebugGNU/NiPoint3.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPoint3.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPoint3.cpp" -o $@

"./DebugGNU/NiPoint3_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiPoint3_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiPoint3_PS2.cpp" -o $@

"./DebugGNU/NiPoint4_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiPoint4_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiPoint4_PS2.cpp" -o $@

"./DebugGNU/NiPointLight.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPointLight.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPointLight.cpp" -o $@

"./DebugGNU/NiProcessor.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiProcessor.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiProcessor.cpp" -o $@

"./DebugGNU/NiProfile.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiProfile.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiProfile.cpp" -o $@

"./DebugGNU/NiProperty.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiProperty.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiProperty.cpp" -o $@

"./DebugGNU/NiPropertyState.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPropertyState.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiPropertyState.cpp" -o $@

"./DebugGNU/NiQuaternion.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiQuaternion.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiQuaternion.cpp" -o $@

"./DebugGNU/NiQuaternion_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiQuaternion_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiQuaternion_PS2.cpp" -o $@

"./DebugGNU/NiRangeLODData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRangeLODData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRangeLODData.cpp" -o $@

"./DebugGNU/NiRefObject.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRefObject.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRefObject.cpp" -o $@

"./DebugGNU/NiRenderedCubeMap.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRenderedCubeMap.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRenderedCubeMap.cpp" -o $@

"./DebugGNU/NiRenderedTexture.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRenderedTexture.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRenderedTexture.cpp" -o $@

"./DebugGNU/NiRenderer.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRenderer.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRenderer.cpp" -o $@

"./DebugGNU/NiRendererSpecificProperty.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRendererSpecificProperty.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRendererSpecificProperty.cpp" -o $@

"./DebugGNU/NiRTTI.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRTTI.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiRTTI.cpp" -o $@

"./DebugGNU/NiSCMExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSCMExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSCMExtraData.cpp" -o $@

"./DebugGNU/NiScreenGeometry.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiScreenGeometry.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiScreenGeometry.cpp" -o $@

"./DebugGNU/NiScreenGeometryData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiScreenGeometryData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiScreenGeometryData.cpp" -o $@

"./DebugGNU/NiScreenLODData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiScreenLODData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiScreenLODData.cpp" -o $@

"./DebugGNU/NiScreenPolygon.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiScreenPolygon.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiScreenPolygon.cpp" -o $@

"./DebugGNU/NiScreenSpaceCamera.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiScreenSpaceCamera.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiScreenSpaceCamera.cpp" -o $@

"./DebugGNU/NiScreenTexture.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiScreenTexture.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiScreenTexture.cpp" -o $@

"./DebugGNU/NiSGIReader.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSGIReader.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSGIReader.cpp" -o $@

"./DebugGNU/NiShadeProperty.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiShadeProperty.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiShadeProperty.cpp" -o $@

"./DebugGNU/NiShader.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiShader.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiShader.cpp" -o $@

"./DebugGNU/NiSkinData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSkinData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSkinData.cpp" -o $@

"./DebugGNU/NiSkinInstance.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSkinInstance.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSkinInstance.cpp" -o $@

"./DebugGNU/NiSkinInstance_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiSkinInstance_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiSkinInstance_PS2.cpp" -o $@

"./DebugGNU/NiSkinPartition.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSkinPartition.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSkinPartition.cpp" -o $@

"./DebugGNU/NiSortAdjustNode.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSortAdjustNode.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSortAdjustNode.cpp" -o $@

"./DebugGNU/NiSourceCubeMap.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSourceCubeMap.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSourceCubeMap.cpp" -o $@

"./DebugGNU/NiSourceTexture.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSourceTexture.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSourceTexture.cpp" -o $@

"./DebugGNU/NiSpecularProperty.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSpecularProperty.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSpecularProperty.cpp" -o $@

"./DebugGNU/NiSpotLight.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSpotLight.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSpotLight.cpp" -o $@

"./DebugGNU/NiStencilProperty.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiStencilProperty.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiStencilProperty.cpp" -o $@

"./DebugGNU/NiStream.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiStream.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiStream.cpp" -o $@

"./DebugGNU/NiStream_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiStream_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiStream_PS2.cpp" -o $@

"./DebugGNU/NiStringExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiStringExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiStringExtraData.cpp" -o $@

"./DebugGNU/NiStringsExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiStringsExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiStringsExtraData.cpp" -o $@

"./DebugGNU/NiSwitchNode.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSwitchNode.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSwitchNode.cpp" -o $@

"./DebugGNU/NiSwitchStringExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSwitchStringExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiSwitchStringExtraData.cpp" -o $@

"./DebugGNU/NiTexture.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTexture.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTexture.cpp" -o $@

"./DebugGNU/NiTextureAccumulator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTextureAccumulator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTextureAccumulator.cpp" -o $@

"./DebugGNU/NiTextureCodec.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTextureCodec.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTextureCodec.cpp" -o $@

"./DebugGNU/NiTextureEffect.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTextureEffect.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTextureEffect.cpp" -o $@

"./DebugGNU/NiTextureTransform.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTextureTransform.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTextureTransform.cpp" -o $@

"./DebugGNU/NiTexturingProperty.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTexturingProperty.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTexturingProperty.cpp" -o $@

"./DebugGNU/NiTGAReader.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTGAReader.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTGAReader.cpp" -o $@

"./DebugGNU/NiTimeController.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTimeController.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTimeController.cpp" -o $@

"./DebugGNU/NiTPointerAllocator.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTPointerAllocator.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTPointerAllocator.cpp" -o $@

"./DebugGNU/NiTransform.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTransform.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTransform.cpp" -o $@

"./DebugGNU/NiTriBasedGeom.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriBasedGeom.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriBasedGeom.cpp" -o $@

"./DebugGNU/NiTriBasedGeomData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriBasedGeomData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriBasedGeomData.cpp" -o $@

"./DebugGNU/NiTriShape.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriShape.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriShape.cpp" -o $@

"./DebugGNU/NiTriShapeData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriShapeData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriShapeData.cpp" -o $@

"./DebugGNU/NiTriShapeData_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiTriShapeData_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiTriShapeData_PS2.cpp" -o $@

"./DebugGNU/NiTriShapeDynamicData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriShapeDynamicData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriShapeDynamicData.cpp" -o $@

"./DebugGNU/NiTriStrips.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriStrips.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriStrips.cpp" -o $@

"./DebugGNU/NiTriStripsData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriStripsData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiTriStripsData.cpp" -o $@

"./DebugGNU/NiTriStripsData_PS2.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiTriStripsData_PS2.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/PS2/NiTriStripsData_PS2.cpp" -o $@

"./DebugGNU/NiVectorExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiVectorExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiVectorExtraData.cpp" -o $@

"./DebugGNU/NiVertexColorProperty.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiVertexColorProperty.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiVertexColorProperty.cpp" -o $@

"./DebugGNU/NiVertWeightsExtraData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiVertWeightsExtraData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiVertWeightsExtraData.cpp" -o $@

"./DebugGNU/NiViewerStrings.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiViewerStrings.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiViewerStrings.cpp" -o $@

"./DebugGNU/NiWireframeProperty.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiWireframeProperty.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiWireframeProperty.cpp" -o $@

"./DebugGNU/NiZBufferProperty.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiZBufferProperty.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiMain/NiZBufferProperty.cpp" -o $@

LIB: "../../../sdk/PS2/Lib/DebugGNU/NiMain.lib"

"../../../sdk/PS2/Lib/DebugGNU/NiMain.lib" : $(OBJS)
	@echo ProDG Creating Library $@
	$(AR) -M <"$(INTDIR)/_lib.txt"

