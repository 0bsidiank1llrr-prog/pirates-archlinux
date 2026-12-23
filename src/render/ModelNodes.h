#ifndef RENDER_MODELNODES_H
#define RENDER_MODELNODES_H

#include <NiPoint3.h>

class NiAVObject;
class SceneModel;
struct TimedEffect;

// What the game does at a scene model's named nodes: effects played there or attached to them (the timed effects of
// g_timedEffects), .nif models attached under them, their positions. The "dummy_<name>_NN" nodes are numbered from 01
// and looked for until one is missing.

// Plays the effect model once at the model's node of that name, placed at the node's world position (it does not
// move with it), for durationMs, at a size and a rate in percent. Nothing when the effect or the name is NULL.
void PlayEffectAtNode(SceneModel* model, const char* nodeName, SceneModel* effect, int durationMs, int size,
                      int ratePercent);
// The same attached to the node (it moves with it); only when the node is a NiNode.
void AttachEffectToNode(SceneModel* model, const char* nodeName, SceneModel* effect, int durationMs, int size,
                        int ratePercent);
// Loads the .nif file and attaches it under the model's node of that name (replace: taking off what is there first);
// true when it was attached.
bool AttachNifAtNode(SceneModel* model, const char* nodeName, const char* path, bool replace);
// Attaches child under object when it is a node (replace: taking off what is there first), simplifies it on a slow
// machine, finds its shadow casters and sword trail and binds the model's animations again; true when attached.
bool AttachAtNode(NiAVObject* object, SceneModel* model, NiAVObject* child, bool replace);
// The world position of the model's node of that name (waiting for the model to load), zero when there is none.
NiPoint3 GetNodePosition(SceneModel* model, const char* nodeName);
// Attaches the effect model to each of the model's "dummy_<name>_NN" nodes, playing without end at the size in
// percent and with the sound (-1: none).
void AttachEffectToDummies(SceneModel* model, const char* dummyName, SceneModel* effect, int size, int soundId);
// Takes the effect model off each of the model's "dummy_<name>_NN" nodes again.
void RemoveEffectFromDummies(SceneModel* model, const char* dummyName, SceneModel* effect);
// The effect model's timed effect attached at the model's "dummy_<name>_NN" node (NN = index), NULL when there is
// none.
TimedEffect* FindDummyEffect(const char* dummyName, int index, SceneModel* effect, SceneModel* model);
// Queues the animation state (without end) on the effect attached at each of the model's "dummy_<name>_NN" nodes.
void SetDummyEffectsState(SceneModel* model, const char* dummyName, SceneModel* effect, int state);

#endif
