#include "render/ModelCollision.h"

#include <NiBoxBV.h>
#include <NiCollisionData.h>
#include <NiCollisionGroup.h>
#include <NiLines.h>

#include "render/EngineExtras.h"
#include "render/SceneModel.h"

enum {
    BOUNDING_BOX_POINTS = 18,
    BOUNDING_BOX_PART_LIST = 3,  // the model's part list the box's lines go in
};

void SetCollisionBox(SceneModel* model, bool showBox, bool noPropagate, NiPoint3* extents, const NiPoint3* centre) {
    extents->x *= 0.5f;
    extents->y *= 0.5f;
    extents->z *= 0.5f;
    NiBoxBV* box = new NiBoxBV(*extents, NiPoint3::ZERO, NiPoint3::UNIT_X, NiPoint3::UNIT_Y, NiPoint3::UNIT_Z);
    if (*centre != NiPoint3::ZERO) {
        box->SetCenter(*centre);
    }
    NiCollisionData* data = new NiCollisionData(model->GetRoot());
    data->SetModelSpaceABV(box);
    data->SetCollisionMode(NiCollisionData::USE_ABV);
    data->SetPropagationMode(
        (NiCollisionData::PropagationMode)(noPropagate + NiCollisionData::PROPAGATE_ALWAYS));
    NiCollisionDataAccess::SetPrecacheAttributes(data->GetSceneGraphObject(), NiCollisionData::USE_ABV);
    model->GetRoot()->SetCollisionObject(data);
    if (showBox) {
        ShowBoundingBox(model);
    }
}

void ShowBoundingBox(SceneModel* model) {
    NiNodePtr spRoot = model->GetRoot();
    NiCollisionObjectPtr spCollision = spRoot->GetCollisionObject();
    NiBoxBV* box;
    NiCollisionData* data = NiDynamicCast(NiCollisionData, spCollision);
    if (data != NULL && data->GetModelSpaceABV() != NULL &&
        data->GetModelSpaceABV()->Type() == NiBoundingVolume::BOX_BV) {
        box = (NiBoxBV*)data->GetModelSpaceABV();
    } else {
#ifdef PIRATES_BUGFIX
        // The original goes on with the model itself read as the box (its fields as centre and extents).
        return;
#else
        box = reinterpret_cast<NiBoxBV*>(model);
#endif
    }
    if (box == NULL) {
        return;
    }
    NiPoint3* points = new NiPoint3[BOUNDING_BOX_POINTS];
    NiBool* connect = new NiBool[BOUNDING_BOX_POINTS];
    NiColorA* colours = new NiColorA[BOUNDING_BOX_POINTS];
    for (int i = 0; i < BOUNDING_BOX_POINTS; i++) {
        colours[i] = NiColorA::WHITE;
    }
    const NiPoint3& centre = box->GetCenter();
    float left = centre.x - box->GetExtent(0);
    float back = box->GetExtent(1) + centre.y;
    float bottom = centre.z - box->GetExtent(2);
    float right = centre.x + box->GetExtent(0);
    float front = centre.y - box->GetExtent(1);
    float top = centre.z + box->GetExtent(2);
    // The bottom and top rectangles as closed strips, then the four uprights.
    points[0] = NiPoint3(left, back, bottom);
    points[1] = NiPoint3(right, back, bottom);
    points[2] = NiPoint3(right, front, bottom);
    points[3] = NiPoint3(left, front, bottom);
    points[4] = NiPoint3(left, back, bottom);
    connect[0] = connect[1] = connect[2] = connect[3] = 1;
    connect[4] = 0;
    points[5] = NiPoint3(left, back, top);
    points[6] = NiPoint3(right, back, top);
    points[7] = NiPoint3(right, front, top);
    points[8] = NiPoint3(left, front, top);
    points[9] = NiPoint3(left, back, top);
    connect[5] = connect[6] = connect[7] = connect[8] = 1;
    connect[9] = 0;
    points[10] = NiPoint3(left, back, bottom);
    points[11] = NiPoint3(left, back, top);
    connect[10] = 1;
    connect[11] = 0;
    points[12] = NiPoint3(right, back, bottom);
    points[13] = NiPoint3(right, back, top);
    connect[12] = 1;
    connect[13] = 0;
    points[14] = NiPoint3(right, front, bottom);
    points[15] = NiPoint3(right, front, top);
    connect[14] = 1;
    connect[15] = 0;
    points[16] = NiPoint3(left, front, bottom);
    points[17] = NiPoint3(left, front, top);
    connect[16] = 1;
    connect[17] = 0;
    NiAVObjectPtr spOld = spRoot->GetObjectByName("BoundingBox");
    if (spOld != NULL) {
        spRoot->DetachChild(spOld);
        NiTArray<NiAVObject*>* parts = model->m_parts[BOUNDING_BOX_PART_LIST];
        for (unsigned int i = 0; i < parts->GetSize(); i++) {
            if (parts->GetAt(i) == spOld) {
                parts->RemoveAt(i);
                break;
            }
        }
    }
    NiLinesPtr spLines = new NiLines(BOUNDING_BOX_POINTS, points, colours, NULL, 0, NiGeometryData::NBT_METHOD_NONE,
                                     connect);
    spLines->SetName("BoundingBox");
    spRoot->AttachChild(spLines, true);
    spLines->UpdateEffects();
    spLines->UpdateProperties();
    model->m_parts[BOUNDING_BOX_PART_LIST]->AddFirstEmpty(spLines);
}

bool ModelsCollide(SceneModel* collider, SceneModel* collidee) {
    NiCollisionGroup group;
    group.AddCollider(collider->GetRoot(), true, -1, 1);
    group.AddCollidee(collidee->GetRoot(), true, -1, 1);
    group.UpdateWorldData();
    return group.TestCollisions(0.0f);
}
