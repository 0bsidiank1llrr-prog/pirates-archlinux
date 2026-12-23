// Layout of render/FEntity's and core/Profiler's types as the original's instructions address them (FEntity's
// constructor and Init, FMesh's constructor, the profiler's Begin / End). Compiles to nothing; a wrong offset is a
// compile error.
#include <stddef.h>

#include "core/Profiler.h"
#include "render/FEntity.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(SelectionCursorSize, sizeof(SelectionCursor) == 8);
LAYOUT_CHECK(MeshEntrySize, sizeof(MeshEntry) == 8);
LAYOUT_CHECK(SavedMaterialSize, sizeof(SavedMaterial) == 0x28);
LAYOUT_CHECK(SavedMaterialAlpha, offsetof(SavedMaterial, alpha) == 0x24);

LAYOUT_CHECK(FMeshSize, sizeof(FMesh) == 0x48);
LAYOUT_CHECK(FMeshMax, offsetof(FMesh, m_max) == 0x8);
LAYOUT_CHECK(FMeshMin, offsetof(FMesh, m_min) == 0x14);
LAYOUT_CHECK(FMeshRoot, offsetof(FMesh, m_spRoot) == 0x20);
LAYOUT_CHECK(FMeshGeometry, offsetof(FMesh, m_geometry) == 0x24);
LAYOUT_CHECK(FMeshSelectionCursor, offsetof(FMesh, m_pSelectionCursor) == 0x3c);
LAYOUT_CHECK(FMeshAnimated, offsetof(FMesh, m_animated) == 0x40);
LAYOUT_CHECK(FMeshAnimLength, offsetof(FMesh, m_animLength) == 0x44);

LAYOUT_CHECK(UnusedEntityInterfaceSize, sizeof(UnusedEntityInterface) == 0x20);
LAYOUT_CHECK(FEntitySize, sizeof(FEntity) == 0x80);
LAYOUT_CHECK(FEntityUnused28, offsetof(FEntity, m_unused28) == 0x28);
LAYOUT_CHECK(FEntityTime, offsetof(FEntity, m_time) == 0x2c);
LAYOUT_CHECK(FEntityUnused30, offsetof(FEntity, m_unused30) == 0x30);
LAYOUT_CHECK(FEntityAnimated, offsetof(FEntity, m_animated) == 0x31);
LAYOUT_CHECK(FEntityDirty, offsetof(FEntity, m_dirty) == 0x32);
LAYOUT_CHECK(FEntityUnused34, offsetof(FEntity, m_unused34) == 0x34);
LAYOUT_CHECK(FEntityRoot, offsetof(FEntity, m_spRoot) == 0x44);
LAYOUT_CHECK(FEntityMesh, offsetof(FEntity, m_pMesh) == 0x48);
LAYOUT_CHECK(FEntityAlpha, offsetof(FEntity, m_pAlpha) == 0x4c);
LAYOUT_CHECK(FEntitySelection, offsetof(FEntity, m_pSelection) == 0x50);
LAYOUT_CHECK(FEntityLights, offsetof(FEntity, m_lights) == 0x54);
LAYOUT_CHECK(FEntityMaterials, offsetof(FEntity, m_materials) == 0x64);
LAYOUT_CHECK(FEntitySavedMaterials, offsetof(FEntity, m_pSavedMaterials) == 0x7c);

LAYOUT_CHECK(ProfileRecordSize, sizeof(ProfileRecord) == 0x130);
LAYOUT_CHECK(ProfileRecordCalls, offsetof(ProfileRecord, m_calls) == 0x100);
LAYOUT_CHECK(ProfileRecordDepth, offsetof(ProfileRecord, m_depth) == 0x104);
LAYOUT_CHECK(ProfileRecordStart, offsetof(ProfileRecord, m_start) == 0x108);
LAYOUT_CHECK(ProfileRecordTotal, offsetof(ProfileRecord, m_total) == 0x110);
LAYOUT_CHECK(ProfileRecordChildTime, offsetof(ProfileRecord, m_childTime) == 0x118);
LAYOUT_CHECK(ProfileRecordOpenRecords, offsetof(ProfileRecord, m_openRecords) == 0x120);
LAYOUT_CHECK(ProfileRecordRegistered, offsetof(ProfileRecord, m_registered) == 0x124);
LAYOUT_CHECK(ProfileRecordParent, offsetof(ProfileRecord, m_parent) == 0x128);

LAYOUT_CHECK(ProfilerSize, sizeof(Profiler) == 0x70);
LAYOUT_CHECK(ProfilerEnabled, offsetof(Profiler, m_enabled) == 0x19);
LAYOUT_CHECK(ProfilerUnused1C, offsetof(Profiler, m_unused1C) == 0x1c);
LAYOUT_CHECK(ProfilerPaused, offsetof(Profiler, m_paused) == 0x21);
LAYOUT_CHECK(ProfilerUnused24, offsetof(Profiler, m_unused24) == 0x24);
LAYOUT_CHECK(ProfilerUnused30, offsetof(Profiler, m_unused30) == 0x30);
LAYOUT_CHECK(ProfilerRecords, offsetof(Profiler, m_records) == 0x34);
LAYOUT_CHECK(ProfilerUnused44, offsetof(Profiler, m_unused44) == 0x44);
LAYOUT_CHECK(ProfilerUnused54, offsetof(Profiler, m_unused54) == 0x54);
