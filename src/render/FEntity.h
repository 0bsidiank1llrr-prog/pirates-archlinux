#ifndef RENDER_FENTITY_H
#define RENDER_FENTITY_H

#include <NiAlphaProperty.h>
#include <NiColor.h>
#include <NiNode.h>
#include <NiTArray.h>
#include <NiTPointerList.h>

class NiGeometryData;
class NiGeometryGroup;
class NiLight;
class NiMaterialProperty;

// Brackets at the eight corners of a model's bounding box, a little outside it: clones of the selection cursor model
// under a node of their own. A mesh makes one the first time an entity of it shows a selection, and every such
// entity shows a clone of that.
class SelectionCursor {
public:
    // min, max: the box, in the mesh's coordinates.
    SelectionCursor(const NiPoint3& min, const NiPoint3& max);
    SelectionCursor(const SelectionCursor& other);
    ~SelectionCursor() {
        m_spRoot = NULL;
    }

    NiNodePtr m_spRoot;
    NiAVObjectPtr m_spUnused04;  // nothing in the image sets it

    static int ms_count;  // made, never read
};

// A model loaded from a .nif, shared by the entities that show it (FMesh::Acquire counts them by path). Its
// tri-shapes' geometry goes into the meshes' geometry group.
class FMesh : public NiRefObject {
public:
    // animated: the model has controllers; m_animLength is then their longest end key time.
    FMesh(const char* path, bool animated);
    virtual ~FMesh();

    // The mesh of the .nif, loaded the first time.
    static FMesh* Acquire(const char* path, bool animated);
    // One user less; the last one deletes it. Clears the pointer.
    static void Release(FMesh*& mesh);
    // Releases the meshes still on the release list and reports (OutputDebugString) and frees the cache's entries.
    static void ReleaseAll();

    // Grows the box (m_min, m_max) to the world positions of the geometry under the object (particles left out).
    int ComputeBounds(NiAVObject* object);
    int RegisterGeometry();
    void FindAnimationLength(NiObjectNET* object);

    SelectionCursor* GetSelectionCursor() {
        if (m_pSelectionCursor == NULL) {
            m_pSelectionCursor = new SelectionCursor(m_min, m_max);
        }
        return m_pSelectionCursor;
    }

    NiPoint3 m_max;  // (-1, -1, -1) until ComputeBounds
    NiPoint3 m_min;  // (1, 1, 1)
    NiNodePtr m_spRoot;
    NiTArray<NiGeometryData*> m_geometry;  // what RegisterGeometry put into the group
    SelectionCursor* m_pSelectionCursor;
    bool m_animated;
    float m_animLength;
};

// FMesh::Acquire's cache entry.
struct MeshEntry {
    FMesh* mesh;
    int users;
};

// The group the meshes' geometry goes into (made by the renderer's initialisation).
extern NiGeometryGroup* g_pMeshGeometryGroup;

// Firaxis's base class at +8 of FEntity: a destructor, two abstract functions (FEntity's return 0) and seven ints.
// The only FEntity in the image is the sky box's, and nothing calls the functions or reads the ints.
class UnusedEntityInterface {
public:
    UnusedEntityInterface() {
        m_unused04 = 0;
        m_unused08 = 16;
        m_unused0C = 0;
        m_unused10 = 0;
        m_unused14 = 0;
        m_unused18 = 0;
        m_unused1C = 0;
    }
    virtual ~UnusedEntityInterface() {
    }
    virtual int UnusedSlot1(int value) = 0;
    virtual int UnusedSlot2(int value) = 0;

    int m_unused04;
    int m_unused08;
    int m_unused0C;
    int m_unused10;
    int m_unused14;
    int m_unused18;
    int m_unused1C;
};

// A material's colours as the mesh had them, before FEntity::SetAlpha changed them.
struct SavedMaterial {
    NiColor ambient;
    NiColor diffuse;
    NiColor emissive;
    float alpha;
};

// A placed instance of a mesh ("FEntity::Update"): a clone of the mesh's scene graph, its position, scale, fade, the
// selection brackets.
class FEntity : public NiRefObject, public UnusedEntityInterface {
public:
    FEntity();
    virtual ~FEntity();
    // Shows a clone of the mesh in place of what it showed (keeping the old root's parent, position and culling).
    virtual int Init(FMesh* mesh, bool showSelection);
    virtual int Load(const char* path, bool showSelection, bool animated);
    // Advances the clock by time; the scene graph is updated when something changed or the mesh is animated.
    virtual void Update(float time);
    virtual void SetPosition(float x, float y, float z);
    virtual void SetScale(float scale, int unused);
    virtual void SetUnused30(bool on);

    virtual int UnusedSlot1(int value) {
        return 0;
    }
    virtual int UnusedSlot2(int value) {
        return 0;
    }

    NiNode* GetRoot() const {
        return m_spRoot;
    }

    // Below 1: blends the model, with every material's alpha at alpha; 1 removes the blending.
    int SetAlpha(float alpha);

    void ReleaseRoot();
    void CollectLights(NiAVObject* object);
    void CollectMaterials(NiAVObject* object);
    void SaveMaterials();

    int m_unused28;  // -1 from the constructor; nothing reads the unused members
    float m_time;
    bool m_unused30;  // SetUnused30's
    bool m_animated;  // the mesh is
    bool m_dirty;     // moved or scaled since the last update
    NiColorA m_unused34;
    NiNodePtr m_spRoot;
    FMesh* m_pMesh;
    NiAlphaProperty* m_pAlpha;  // on m_spRoot while the alpha is below 1
    SelectionCursor* m_pSelection;
    NiTPointerList<NiLight*> m_lights;
    NiTArray<NiMaterialProperty*> m_materials;  // the geometry's materials, each once
    SavedMaterial* m_pSavedMaterials;           // by m_materials, from the first SetAlpha
};

// The selection cursor's model, loaded by the first SelectionCursor and kept; DestroyRenderer releases it.
extern NiNodePtr g_spSelectionCursor;

#endif
