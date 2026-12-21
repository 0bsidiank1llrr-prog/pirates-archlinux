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
	"./DebugGNU/NiBoundingVolume.obj"\
	"./DebugGNU/NiBox.obj"\
	"./DebugGNU/NiBoxBV.obj"\
	"./DebugGNU/NiCapsule.obj"\
	"./DebugGNU/NiCapsuleBV.obj"\
	"./DebugGNU/NiCollision.obj"\
	"./DebugGNU/NiCollisionData.obj"\
	"./DebugGNU/NiCollisionGroup.obj"\
	"./DebugGNU/NiCollisionSDM.obj"\
	"./DebugGNU/NiCollisionTraversals.obj"\
	"./DebugGNU/NiCollisionUtils.obj"\
	"./DebugGNU/NiDistPntPgm.obj"\
	"./DebugGNU/NiDistPntPpd.obj"\
	"./DebugGNU/NiDistPntSeg.obj"\
	"./DebugGNU/NiDistPntTri.obj"\
	"./DebugGNU/NiDistSegPgm.obj"\
	"./DebugGNU/NiDistSegPpd.obj"\
	"./DebugGNU/NiDistSegSeg.obj"\
	"./DebugGNU/NiDistSegTri.obj"\
	"./DebugGNU/NiDistTriPgm.obj"\
	"./DebugGNU/NiDistTriTri.obj"\
	"./DebugGNU/NiDrawableBV.obj"\
	"./DebugGNU/NiHalfSpaceBV.obj"\
	"./DebugGNU/NiMinimize.obj"\
	"./DebugGNU/NiOBBLeaf.obj"\
	"./DebugGNU/NiOBBNode.obj"\
	"./DebugGNU/NiOBBox.obj"\
	"./DebugGNU/NiOBBRoot.obj"\
	"./DebugGNU/NiParallelepiped.obj"\
	"./DebugGNU/NiParallelogram.obj"\
	"./DebugGNU/NiPick.obj"\
	"./DebugGNU/NiSegment.obj"\
	"./DebugGNU/NiSphere.obj"\
	"./DebugGNU/NiSphereBV.obj"\
	"./DebugGNU/NiTrigon.obj"\
	"./DebugGNU/NiTriIntersect.obj"\
	"./DebugGNU/NiUnionBV.obj"\

COMPILE: $(OBJS)

"./DebugGNU/NiBoundingVolume.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiBoundingVolume.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiBoundingVolume.cpp" -o $@

"./DebugGNU/NiBox.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiBox.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiBox.cpp" -o $@

"./DebugGNU/NiBoxBV.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiBoxBV.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiBoxBV.cpp" -o $@

"./DebugGNU/NiCapsule.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCapsule.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCapsule.cpp" -o $@

"./DebugGNU/NiCapsuleBV.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCapsuleBV.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCapsuleBV.cpp" -o $@

"./DebugGNU/NiCollision.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCollision.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCollision.cpp" -o $@

"./DebugGNU/NiCollisionData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCollisionData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCollisionData.cpp" -o $@

"./DebugGNU/NiCollisionGroup.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCollisionGroup.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCollisionGroup.cpp" -o $@

"./DebugGNU/NiCollisionSDM.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCollisionSDM.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCollisionSDM.cpp" -o $@

"./DebugGNU/NiCollisionTraversals.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCollisionTraversals.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCollisionTraversals.cpp" -o $@

"./DebugGNU/NiCollisionUtils.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCollisionUtils.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiCollisionUtils.cpp" -o $@

"./DebugGNU/NiDistPntPgm.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistPntPgm.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistPntPgm.cpp" -o $@

"./DebugGNU/NiDistPntPpd.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistPntPpd.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistPntPpd.cpp" -o $@

"./DebugGNU/NiDistPntSeg.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistPntSeg.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistPntSeg.cpp" -o $@

"./DebugGNU/NiDistPntTri.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistPntTri.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistPntTri.cpp" -o $@

"./DebugGNU/NiDistSegPgm.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistSegPgm.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistSegPgm.cpp" -o $@

"./DebugGNU/NiDistSegPpd.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistSegPpd.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistSegPpd.cpp" -o $@

"./DebugGNU/NiDistSegSeg.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistSegSeg.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistSegSeg.cpp" -o $@

"./DebugGNU/NiDistSegTri.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistSegTri.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistSegTri.cpp" -o $@

"./DebugGNU/NiDistTriPgm.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistTriPgm.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistTriPgm.cpp" -o $@

"./DebugGNU/NiDistTriTri.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistTriTri.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDistTriTri.cpp" -o $@

"./DebugGNU/NiDrawableBV.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDrawableBV.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiDrawableBV.cpp" -o $@

"./DebugGNU/NiHalfSpaceBV.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiHalfSpaceBV.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiHalfSpaceBV.cpp" -o $@

"./DebugGNU/NiMinimize.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiMinimize.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiMinimize.cpp" -o $@

"./DebugGNU/NiOBBLeaf.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiOBBLeaf.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiOBBLeaf.cpp" -o $@

"./DebugGNU/NiOBBNode.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiOBBNode.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiOBBNode.cpp" -o $@

"./DebugGNU/NiOBBox.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiOBBox.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiOBBox.cpp" -o $@

"./DebugGNU/NiOBBRoot.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiOBBRoot.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiOBBRoot.cpp" -o $@

"./DebugGNU/NiParallelepiped.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiParallelepiped.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiParallelepiped.cpp" -o $@

"./DebugGNU/NiParallelogram.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiParallelogram.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiParallelogram.cpp" -o $@

"./DebugGNU/NiPick.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiPick.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiPick.cpp" -o $@

"./DebugGNU/NiSegment.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiSegment.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiSegment.cpp" -o $@

"./DebugGNU/NiSphere.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiSphere.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiSphere.cpp" -o $@

"./DebugGNU/NiSphereBV.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiSphereBV.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiSphereBV.cpp" -o $@

"./DebugGNU/NiTrigon.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiTrigon.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiTrigon.cpp" -o $@

"./DebugGNU/NiTriIntersect.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiTriIntersect.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiTriIntersect.cpp" -o $@

"./DebugGNU/NiUnionBV.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiUnionBV.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiCollision/NiUnionBV.cpp" -o $@

LIB: "../../../sdk/PS2/Lib/DebugGNU/NiCollision.lib"

"../../../sdk/PS2/Lib/DebugGNU/NiCollision.lib" : $(OBJS)
	@echo ProDG Creating Library $@
	$(AR) -M <"$(INTDIR)/_lib.txt"

