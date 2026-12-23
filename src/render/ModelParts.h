#ifndef RENDER_MODELPARTS_H
#define RENDER_MODELPARTS_H

#include "game/GameTypes.h"

class NiAVObject;
class NiColor;
class NiGeometry;
class NiMatrix3;
class NiNode;
class NiObjectNET;
class NiTexturingProperty;
class SceneModel;

// A model's parts as the scene model's helpers find them in the scene graph, by object name or by the file of a
// texture (a ship's flags, pennant, sails, hull colours and damage, rigging), and a few walks over a loaded model.

// The size of a hash table for count entries: the first of a table of primes (3 .. 251) above count, 257 past it.
unsigned int GetHashSize(unsigned int count);
// Whether the file part of name (after the last '/' or '\') matches the pattern, any case: the whole name, or with a
// '*' the part before it as a prefix and the part after it as a suffix. A NULL or empty pattern matches anything, a
// NULL or empty name nothing.
bool MatchName(const char* name, const char* pattern);
// The texturing property of the first object at or under object (depth first) whose base map (FindBaseTexture...)
// or first decal map (FindDecalTexture...) is a source texture whose file matches the pattern; NULL when there is none.
NiTexturingProperty* FindBaseTextureProperty(NiAVObject* object, const char* pattern);
NiTexturingProperty* FindDecalTextureProperty(NiAVObject* object, const char* pattern);
// The first object at or under object (depth first) whose name matches the pattern and, unless texture is NULL, whose
// base texture's file matches texture.
NiAVObject* FindObject(NiAVObject* object, const char* name, const char* texture);
// At and under object, on every object whose name matches the pattern (NULL: any): the base texture and the third
// shader map's texture whose files match oldTexture become newTexture, unless they are newTexture already.
void ReplaceTexture(NiAVObject* object, const char* name, const char* oldTexture, const char* newTexture);
// The rotation of every "Dummy_pennant" / "bone_flag_*_pivot" object at or under object.
void SetPennantRotation(NiAVObject* object, const NiMatrix3& rotation);
void SetFlagPivotRotation(NiAVObject* object, const NiMatrix3& rotation);
// The texture of the first "flag_*" texturing property under object for the code, in the variant (-1: none): the
// file's name up to its last '_', then the code, the variant's digit and ".dds".
void SetFlagNodeTexture(NiAVObject* object, const char* code, int variant);
// The base texture of the first texturing property under object whose base texture matches the pattern, for the
// nation code (the same naming); the same on the first decal map (SetDecal...).
void SetNationTexture(NiAVObject* object, const char* pattern, const char* code);
void SetDecalNationTexture(NiAVObject* object, const char* pattern, const char* code);
// Shows or app-culls every geometry at or under object whose base texture is "ship_rope*".
void ShowRopeGeometry(NiAVObject* object, bool show);
// The sails ("saill*" geometry) at or under object: spread (0..1, the Y and Z scale) and turn (radians about Z). A
// turn is not applied to a sail 100 or more off the centre line (x).
void SetSailShape(NiAVObject* object, float spread, float turn);
// The sail shader's maps on a sail for its damage step (0: the shader off): the base map, the emblem decal (or the
// blank emblem), "ship_sail_damage%03d.dds" and "ship_sail_scorch%03d.dds" at step * 20.
void SetSailDamageMaps(NiGeometry* sail, unsigned int step);
// The sails ("ship_sail_*" geometry) at and under object at the damage in percent: the step is (damage / 5 + the
// sail's kind) / 4, the kind 1 for a "top" sail, 2 "gaff", 3 "stay", 0 otherwise.
void ShowSailDamage(NiAVObject* object, int damage);
// The ship hull shader on every geometry at or under object that has a "ship_playercolor_*" base texture or lies under
// a node that has one (playerColour: already under one).
void AttachHullShader(NiAVObject* object, bool playerColour);
// The hull damage step (0..5) as the "ship_hull_damage%03d.dds" second decal of the object's playercolor property;
// with hullShader the hull shader is attached again.
void ShowHullDamage(int step, NiAVObject* object, bool hullShader);
// The ARGB colours of the four corners of the quad (a NiTriStrips; anything else is left alone).
void SetQuadColours(NiAVObject* object, unsigned int colour0, unsigned int colour1, unsigned int colour2,
                    unsigned int colour3);
// The latest end key time of the controllers at and under object (on its properties too), in seconds.
float GetAnimationLength(NiObjectNET* object);
// Gives each geometry at or under object a deep copy of its geometry data, so that a clone's can change on its own.
void CopyGeometryData(NiAVObject* object);
// Detaches every light at or under object from what it lights, then (node not NULL) makes it light the node; a point
// light is scaled to scale (its attenuation follows its old scale over the new).
void SetLightsAffectedNode(NiAVObject* object, NiNode* node, float scale);

// SetEmittance (render/WaterSparkle.h) on the object and every object under it.
void SetEmittanceRecursive(NiAVObject* object, const NiColor* color);
// Alpha testing (greater than the reference) on every alpha property marked "no sorter" of the object and the
// objects below it.
void SetAlphaTestReference(NiAVObject* object, unsigned char reference);

// The node helpers were declared here before they had their own files.
#include "render/ModelCollision.h"
#include "render/ModelNodes.h"

#endif
