#ifndef RENDER_MODELCOLLISION_H
#define RENDER_MODELCOLLISION_H

#include <NiPoint3.h>

class SceneModel;

// Collision of scene models: the ship battle's hulls and cannon balls.

// Gives the model's root a collision box (an NiBoxBV) of the extents (halved in place to the half extents) about the
// centre; noPropagate: the test does not go down to the children; showBox: the box is drawn (ShowBoundingBox).
void SetCollisionBox(SceneModel* model, bool showBox, bool noPropagate, NiPoint3* extents, const NiPoint3* centre);
// Draws the model's collision box as lines ("BoundingBox" under the root).
void ShowBoundingBox(SceneModel* model);
// Whether the two models' roots collide (an NiCollisionGroup of the one as collider and the other as collidee).
bool ModelsCollide(SceneModel* collider, SceneModel* collidee);

#endif
