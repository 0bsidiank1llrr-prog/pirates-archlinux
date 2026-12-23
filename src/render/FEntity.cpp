#include "render/FEntity.h"
#include "render/ShadowProjector.h"

#include <NiGeometryGroupManager.h>
#include <NiLight.h>
#include <NiMaterialProperty.h>
#include <NiMessageBox.h>
#include <NiParticles.h>
#include <NiProcessor.h>
#include <NiStream.h>
#include <NiTStringMap.h>
#include <NiTriShape.h>
#include <windows.h>

#include "core/Profiler.h"
#include "core/String.h"
#include "terrain/FLandscape.h"

// How far outside the box the selection brackets sit.
static const float SELECTION_MARGIN = 3.0f;
static const float HALF_TURN = 3.1415927f;
static const float QUARTER_TURN = 1.5707964f;

static String s_selectionCursorPath("Art\\Models\\SelectionCursor.NIF");
NiNodePtr g_spSelectionCursor;
// Meshes waiting for FMesh::ReleaseAll; nothing adds to it in the code read so far.
static NiTArray<FMesh*> s_meshesToRelease(100, 10);

int SelectionCursor::ms_count;
NiGeometryGroup* g_pMeshGeometryGroup;
static NiTStringMap<MeshEntry*>* s_pMeshes;

SelectionCursor::SelectionCursor(const NiPoint3& min, const NiPoint3& max) {
    NiStream stream;
    if (g_spSelectionCursor == NULL && stream.Load(s_selectionCursorPath.m_chars)) {
        g_spSelectionCursor = (NiNode*)stream.GetObjectAt(0);
        DetachDynamicEffects(g_spSelectionCursor);
    }
    m_spRoot = new NiNode;

    NiAVObject* corner = (NiAVObject*)g_spSelectionCursor->Clone();
    corner->SetTranslate(min.x - SELECTION_MARGIN, min.y - SELECTION_MARGIN, min.z - SELECTION_MARGIN);
    m_spRoot->AttachChild(corner, true);

    NiMatrix3 rotation;
    corner = (NiAVObject*)g_spSelectionCursor->Clone();
    rotation.MakeZRotation(QUARTER_TURN);
    corner->SetRotate(rotation);
    corner->SetTranslate(min.x - SELECTION_MARGIN, max.y + SELECTION_MARGIN, min.z - SELECTION_MARGIN);
    m_spRoot->AttachChild(corner, true);

    corner = (NiAVObject*)g_spSelectionCursor->Clone();
    rotation.MakeXRotation(QUARTER_TURN);
    corner->SetRotate(rotation);
    corner->SetTranslate(min.x - SELECTION_MARGIN, min.y - SELECTION_MARGIN, max.z + SELECTION_MARGIN);
    m_spRoot->AttachChild(corner, true);

    NiMatrix3 second;
    corner = (NiAVObject*)g_spSelectionCursor->Clone();
    rotation.MakeXRotation(-QUARTER_TURN);
    second.MakeZRotation(QUARTER_TURN);
    corner->SetRotate(rotation * second);
    corner->SetTranslate(min.x - SELECTION_MARGIN, max.y + SELECTION_MARGIN, max.z + SELECTION_MARGIN);
    m_spRoot->AttachChild(corner, true);

    corner = (NiAVObject*)g_spSelectionCursor->Clone();
    rotation.MakeZRotation(-QUARTER_TURN);
    corner->SetRotate(rotation);
    corner->SetTranslate(max.x + SELECTION_MARGIN, min.y - SELECTION_MARGIN, min.z - SELECTION_MARGIN);
    m_spRoot->AttachChild(corner, true);

    corner = (NiAVObject*)g_spSelectionCursor->Clone();
    rotation.MakeZRotation(HALF_TURN);
    corner->SetRotate(rotation);
    corner->SetTranslate(max.x + SELECTION_MARGIN, max.y + SELECTION_MARGIN, min.z - SELECTION_MARGIN);
    m_spRoot->AttachChild(corner, true);

    corner = (NiAVObject*)g_spSelectionCursor->Clone();
    rotation.MakeYRotation(-QUARTER_TURN);
    second.MakeXRotation(HALF_TURN);
    corner->SetRotate(rotation * second);
    corner->SetTranslate(max.x + SELECTION_MARGIN, max.y + SELECTION_MARGIN, max.z + SELECTION_MARGIN);
    m_spRoot->AttachChild(corner, true);

    corner = (NiAVObject*)g_spSelectionCursor->Clone();
    rotation.MakeYRotation(HALF_TURN);
    corner->SetRotate(rotation);
    corner->SetTranslate(max.x + SELECTION_MARGIN, min.y - SELECTION_MARGIN, max.z + SELECTION_MARGIN);
    m_spRoot->AttachChild(corner, true);

    ms_count++;
}

SelectionCursor::SelectionCursor(const SelectionCursor& other) {
    m_spRoot = (NiNode*)other.m_spRoot->Clone();
    ms_count++;
}

FMesh::FMesh(const char* path, bool animated) {
    NiStream stream;
    m_min = NiPoint3(1.0f, 1.0f, 1.0f);
    m_max = NiPoint3(-1.0f, -1.0f, -1.0f);
    if (!stream.Load(path)) {
        String message;
        NiMessageBox(message.InitFormat("Error loading mesh file %s", path).m_chars, "Error", NULL);
    }
    for (unsigned int i = 0; i < stream.GetObjectCount(); i++) {
        m_spRoot = NiDynamicCast(NiNode, stream.GetObjectAt(i));
        if (m_spRoot != NULL) {
            break;
        }
    }
    m_spRoot->Update(0.0f, true);
    ComputeBounds(m_spRoot);
    RegisterGeometry();
    m_animated = animated;
    m_animLength = 0.0f;
    if (animated) {
        FindAnimationLength(m_spRoot);
    }
    m_pSelectionCursor = NULL;
}

FMesh::~FMesh() {
    for (unsigned int i = 0; i < m_geometry.GetSize(); i++) {
        NiGeometryData* data = m_geometry.GetAt(i);
        if (data != NULL && !NiGeometryGroupManager::GetManager()->RemoveObjectFromGroup(data, NULL)) {
            return;
        }
    }
    m_geometry.RemoveAll();
    m_spRoot = NULL;
    if (m_pSelectionCursor != NULL) {
        delete m_pSelectionCursor;
        m_pSelectionCursor = NULL;
    }
}

void FMesh::Release(FMesh*& mesh) {
    if (s_pMeshes != NULL) {
        NiTMapIterator pos = s_pMeshes->GetFirstPos();
        while (pos != NULL) {
            const char* path;
            MeshEntry* entry;
            s_pMeshes->GetNext(pos, path, entry);
            if (entry->mesh == mesh) {
                if (--entry->users != 0) {
                    mesh = NULL;
                    return;
                }
                s_pMeshes->RemoveAt(path);
                delete entry;
                break;
            }
        }
    }
    delete mesh;
    mesh = NULL;
}

void FMesh::ReleaseAll() {
    for (unsigned int i = 0; s_meshesToRelease.GetEffectiveSize() != 0; i++) {
        FMesh* mesh = s_meshesToRelease.RemoveAt(i);
        Release(mesh);
    }
    if (s_pMeshes != NULL) {
        NiTMapIterator pos = s_pMeshes->GetFirstPos();
        while (pos != NULL) {
            const char* path;
            MeshEntry* entry;
            s_pMeshes->GetNext(pos, path, entry);
            char text[1024];
            wsprintfA(text, "\nERROR: %s still in mesh map, cnt=%d\n", path, entry->users);
            OutputDebugStringA(text);
            delete entry;
        }
        if (s_pMeshes != NULL) {
            delete s_pMeshes;
            s_pMeshes = NULL;
        }
    }
}

FMesh* FMesh::Acquire(const char* path, bool animated) {
    if (s_pMeshes == NULL) {
        s_pMeshes = new NiTStringMap<MeshEntry*>;
    }
    MeshEntry* entry;
    if (s_pMeshes->GetAt(path, entry)) {
        entry->users++;
        return entry->mesh;
    }
    entry = new MeshEntry;
    entry->mesh = new FMesh(path, animated);
    entry->users = 1;
    s_pMeshes->SetAt(path, entry);
    return entry->mesh;
}

int FMesh::ComputeBounds(NiAVObject* object) {
    if (object == NULL) {
        return 0;
    }
    if (NiIsKindOf(NiGeometry, object) && !NiIsKindOf(NiParticles, object)) {
        NiGeometry* geometry = (NiGeometry*)object;
        unsigned short count = geometry->GetModelData()->GetVertexCount();
        NiPoint3* world = NULL;
        if (count != 0) {
            world = new NiPoint3[count];
        }
        NiProcessorSpecificCode::TransformPoints(count, (const float*)geometry->GetModelData()->GetVertices(),
            (float*)world, &geometry->GetWorldTransform());
        for (int i = 0; i < count; i++) {
            NiPoint3 point = world[i];
            if (point.x > m_max.x) {
                m_max.x = point.x;
            } else if (point.x < m_min.x) {
                m_min.x = point.x;
            }
            if (point.y > m_max.y) {
                m_max.y = point.y;
            } else if (point.y < m_min.y) {
                m_min.y = point.y;
            }
            if (point.z > m_max.z) {
                m_max.z = point.z;
            } else if (point.z < m_min.z) {
                m_min.z = point.z;
            }
        }
        if (world != NULL) {
            delete[] world;
        }
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                ComputeBounds(child);
            }
        }
    }
    return 0;
}

int FMesh::RegisterGeometry() {
    for (unsigned int i = 0; i < m_spRoot->GetArrayCount(); i++) {
        NiTriShape* shape = NiDynamicCast(NiTriShape, m_spRoot->GetAt(i));
        if (shape != NULL) {
            NiGeometryData* data = shape->GetModelData();
            m_geometry.Add(data);
            NiGeometryGroupManager::GetManager()->AddObjectToGroup(g_pMeshGeometryGroup, data, NULL, 0);
        }
    }
    return 0;
}

void FMesh::FindAnimationLength(NiObjectNET* object) {
    for (NiTimeController* controller = object->GetControllers(); controller != NULL;
         controller = controller->GetNext()) {
        if (controller->GetEndKeyTime() > m_animLength) {
            m_animLength = controller->GetEndKeyTime();
        }
    }
    if (NiIsKindOf(NiAVObject, object)) {
        for (int type = 0; type < NiProperty::MAX_TYPES; type++) {
            NiProperty* property = ((NiAVObject*)object)->GetProperty(type);
            if (property != NULL) {
                FindAnimationLength(property);
            }
        }
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                FindAnimationLength(child);
            }
        }
    }
}

FEntity::FEntity() {
    m_spRoot = NULL;
    m_unused34 = NiColorA::BLACK;
    m_time = 0.0f;
    m_unused30 = false;
    m_pSelection = NULL;
    m_animated = false;
    m_dirty = false;
    m_pAlpha = NULL;
    m_pSavedMaterials = NULL;
    m_unused28 = -1;
}

FEntity::~FEntity() {
    if (m_pSelection != NULL) {
        delete m_pSelection;
        m_pSelection = NULL;
    }
    if (m_pSavedMaterials != NULL) {
#ifdef PIRATES_BUGFIX
        // Allocated with new[].
        delete[] m_pSavedMaterials;
#else
        delete m_pSavedMaterials;
#endif
        m_pSavedMaterials = NULL;
    }
    ReleaseRoot();
    m_spRoot = NULL;
}

int FEntity::Init(FMesh* mesh, bool showSelection) {
    NiNode* parent = NULL;
    bool culled = false;
    NiPoint3 position;
    m_materials.RemoveAll();
    if (m_spRoot != NULL) {
        culled = m_spRoot->GetAppCulled();
        parent = m_spRoot->GetParent();
        position = m_spRoot->GetTranslate();
        SetAlpha(1.0f);
        if (m_pSavedMaterials != NULL) {
#ifdef PIRATES_BUGFIX
            // Allocated with new[].
            delete[] m_pSavedMaterials;
#else
            delete m_pSavedMaterials;
#endif
            m_pSavedMaterials = NULL;
        }
        ReleaseRoot();
    }
    m_spRoot = (NiNode*)mesh->m_spRoot->Clone();
    m_pMesh = mesh;
    if (parent != NULL) {
        m_spRoot->SetTranslate(position);
        parent->AttachChild(m_spRoot, true);
    } else {
        m_spRoot->SetTranslate(NiPoint3::ZERO);
    }
    m_spRoot->Update(m_time, true);
    m_spRoot->UpdateProperties();
    m_spRoot->UpdateEffects();
    m_spRoot->SetSelectiveUpdate(true);
    if (mesh->m_animated) {
        m_animated = true;
    }
    if (culled) {
        m_spRoot->SetAppCulled(true);
    }
    CollectLights(m_spRoot);
    CollectMaterials(m_spRoot);
    if (!showSelection) {
        return 0;
    }
    m_pSelection = new SelectionCursor(*mesh->GetSelectionCursor());
    m_pSelection->m_spRoot->SetAppCulled(true);
    m_spRoot->AttachChild(m_pSelection->m_spRoot, false);
    return 0;
}

int FEntity::Load(const char* path, bool showSelection, bool animated) {
    return Init(FMesh::Acquire(path, animated), showSelection);
}

void FEntity::CollectLights(NiAVObject* object) {
    if (object == NULL || !NiIsKindOf(NiNode, object)) {
        return;
    }
    NiNode* node = (NiNode*)object;
    const NiDynamicEffectList& effects = node->GetEffectList();
    NiTListIterator pos = effects.GetHeadPos();
    while (pos != NULL) {
        NiDynamicEffect* effect = effects.GetNext(pos);
        if (effect != NULL && NiIsKindOf(NiLight, effect)) {
            m_lights.AddTail((NiLight*)effect);
        }
    }
    for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
        NiAVObject* child = node->GetAt(i);
        if (child != NULL) {
            CollectLights(child);
        }
    }
}

void FEntity::SetPosition(float x, float y, float z) {
    const NiPoint3& translate = m_spRoot->GetTranslate();
    if (translate.x == x && translate.y == y && translate.z == z) {
        return;
    }
    m_spRoot->SetTranslate(x, y, z);
    m_dirty = true;
}

void FEntity::SetUnused30(bool on) {
    m_unused30 = on;
}

void FEntity::Update(float time) {
    static ProfileRecord s_profile("FEntity::Update");
    Profiler::Get()->Begin(&s_profile);
    m_time += time;
    if (m_dirty || m_pMesh->m_animated) {
        m_dirty = false;
        m_spRoot->Update(m_time, true);
    }
    Profiler::Get()->End(&s_profile);
}

void FEntity::ReleaseRoot() {
    if (m_spRoot->GetParent() != NULL) {
        m_spRoot->GetParent()->DetachChild(m_spRoot);
    }
    m_spRoot = NULL;
    if (m_pSelection != NULL) {
        delete m_pSelection;
        m_pSelection = NULL;
    }
    FMesh::Release(m_pMesh);
}

int FEntity::SetAlpha(float alpha) {
    if (m_pSavedMaterials == NULL) {
        SaveMaterials();
    }
    for (unsigned int i = 0; i < m_materials.GetEffectiveSize(); i++) {
        m_materials.GetAt(i)->SetAlpha(alpha);
    }
    if (alpha < 1.0f) {
        if (m_pAlpha == NULL) {
            m_pAlpha = new NiAlphaProperty;
            m_spRoot->AttachProperty(m_pAlpha);
            m_spRoot->UpdateProperties();
        }
        m_pAlpha->SetAlphaBlending(true);
        m_pAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
        m_pAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
        return 0;
    }
    if (m_pAlpha != NULL) {
        m_spRoot->RemoveProperty(NiProperty::ALPHA);
        m_pAlpha = NULL;
        m_spRoot->UpdateProperties();
    }
    return 0;
}

void FEntity::CollectMaterials(NiAVObject* object) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiGeometry, object)) {
        NiMaterialProperty* material = (NiMaterialProperty*)object->GetProperty(NiProperty::MATERIAL);
        if (material != NULL) {
            bool found = false;
            for (unsigned int i = 0; i < m_materials.GetEffectiveSize(); i++) {
                if (m_materials.GetAt(i) == material) {
                    found = true;
                }
            }
            if (!found) {
                m_materials.AddFirstEmpty(material);
            }
        }
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                CollectMaterials(child);
            }
        }
    }
}

void FEntity::SaveMaterials() {
    m_pSavedMaterials = new SavedMaterial[m_materials.GetEffectiveSize()];
    for (unsigned int i = 0; i < m_materials.GetEffectiveSize(); i++) {
        m_pSavedMaterials[i].ambient = m_materials.GetAt(i)->GetAmbientColor();
        m_pSavedMaterials[i].diffuse = m_materials.GetAt(i)->GetDiffuseColor();
        m_pSavedMaterials[i].emissive = m_materials.GetAt(i)->GetEmittance();
        m_pSavedMaterials[i].alpha = m_materials.GetAt(i)->GetAlpha();
    }
}

void FEntity::SetScale(float scale, int unused) {
    m_spRoot->SetScale(fabsf(scale));
    m_dirty = true;
}
