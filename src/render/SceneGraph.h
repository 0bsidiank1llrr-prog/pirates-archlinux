#ifndef RENDER_SCENEGRAPH_H
#define RENDER_SCENEGRAPH_H

#include <NiGeometryData.h>
#include <NiNode.h>
#include <NiTMap.h>
#include <NiTPointerList.h>
#include <NiTriBasedGeom.h>
#include <NiTriStrips.h>

// Helpers that walk a scene graph: each one works on the object and every child below it (NiNode children; the
// properties and controllers where said).

// RemoveTextureMap's maps.
enum eTextureMap {
    TM_BASE,
    TM_DARK,
    TM_DETAIL,
    TM_GLOSS,
    TM_GLOW,
    TM_DECAL,   // decal 0
    TM_SHADER,  // shader map 0
};

// The first object of the type at or under root, depth first: root, its properties, its controllers, a node's
// effects, its children.
NiObject* FindObjectOfType(NiObject* root, const NiRTTI* type);
// Attaches the shader (by name and implementation) to every geometry at or under object; true when every attach
// succeeded.
bool AttachShaderTree(const char* shaderName, unsigned int implementation, NiAVObject* object);
// Detaches the shader from every geometry at or under object that has it with this implementation.
bool DetachShaderTree(const char* shaderName, unsigned int implementation, NiAVObject* object);
// Puts the property on every object at or under object that is of the type: with replaceExisting it replaces the
// object's property of its kind (or adds it where there is none, if addMissing); else it only adds it where there is
// none, if addMissing. Children always get addMissing.
void SetPropertyTree(NiAVObject* object, NiProperty* property, const NiRTTI* type, bool replaceExisting,
    bool addMissing);
// The latest end key time of the controllers on the object, its properties and everything under it; -FLT_MAX when
// there are none. object must not be NULL.
float GetLatestKeyTime(NiAVObject* object);
// Sets the consistency and (where not -1) the compress and keep flags of every geometry's data at or under object
// and precaches the geometry with the renderer.
void PrecacheGeometryTree(NiAVObject* object, NiGeometryData::Consistency consistency, int compressFlags,
    int keepFlags, void* extraData, unsigned int bonesPerPartition, unsigned int bonesPerVertex);
// One strip of the two (each one strip), in world space, joined by degenerate triangles. Bakes both in place.
NiTriStrips* MergeTriStrips(NiTriStrips* first, NiTriStrips* second);
// Moves the geometry's vertices and normals into world space (the world transform stays as it is) and makes its
// data static; on a deep copy unless inPlace, which is returned with a reference for the caller.
NiTriBasedGeom* BakeWorldTransform(NiTriBasedGeom* geometry, bool inPlace);
// Detaches every object at or under object whose name starts with the prefix (length characters, any case).
void DetachObjectsNamed(NiAVObject* object, const char* prefix, size_t length);
// Shows or app-culls every object at or under object whose name starts with the prefix (length characters, any
// case) and that has a parent.
void SetVisibleByName(NiAVObject* object, const char* prefix, size_t length, bool visible);
// Every object at or under object whose name is the prefix (length characters) and a number shows when the number
// is in [first, last] and is app-culled when it is not (the battle shows as many "D_Crew_" crewmen as the crew).
void ShowNumberedNodes(NiAVObject* object, const char* prefix, size_t length, int first, int last);
// Takes the environment-map texture effects off every node at or under object.
void DetachEnvironmentMaps(NiAVObject* object);
// Takes the map (eTextureMap) out of the texturing property of every object at or under object.
void RemoveTextureMap(NiAVObject* object, int map);
// Drops the binormals and tangents (the ATI method) from every geometry at or under object, keeping its normals.
void StripTangentSpace(NiAVObject* object);

// ---- Scene functors (names ours): TraverseScene calls Enter on every object it reaches and Visit on those Enter
// lets through. render/WaterSparkle prepares its swirl model with them.

class SceneFunctor {
public:
    virtual ~SceneFunctor() {}
    // Whether to go into the object (and visit it).
    virtual bool Enter(NiObject* object) {
        return true;
    }
    virtual void Visit(NiObject* object) = 0;
};

// Several functors, visited in the order they were added.
class SceneFunctorList : public SceneFunctor {
public:
    void Add(SceneFunctor* functor) {
        m_kFunctors.AddTail(functor);
    }

    virtual void Visit(NiObject* object) {
        NiTListIterator pos = m_kFunctors.GetHeadPos();
        while (pos != NULL) {
            SceneFunctor* functor = m_kFunctors.GetNext(pos);
            if (functor != NULL) {
                functor->Visit(object);
            }
        }
    }

    NiTPointerList<SceneFunctor*> m_kFunctors;
};

// Sets up the particle systems it visits.
class ParticleSystemFunctor : public SceneFunctor {
public:
    ParticleSystemFunctor() {
        m_bReset = false;
        m_bSetWorldSpace = false;
        m_bRunUp = false;
        m_bRemoveEmitters = false;
    }

    virtual void Visit(NiObject* object);

    bool m_bReset;
    bool m_bSetWorldSpace;
    bool m_bWorldSpace;      // when m_bSetWorldSpace
    bool m_bRunUp;           // update from the earliest key time to m_runUpEnd in steps of m_runUpStep
    float m_runUpStep;
    float m_runUpEnd;
    bool m_bRemoveEmitters;  // the emitter modifiers and their controllers
};

// Moves the objects of a type it visits m_levels parents up the tree (each once: m_kMoved).
class MoveUpFunctor : public SceneFunctor {
public:
    MoveUpFunctor(const NiRTTI* type, unsigned int levels, bool stopAtRoot, bool moveProperties)
        : m_pType(type), m_levels(levels), m_bStopAtRoot(stopAtRoot), m_bMoveProperties(moveProperties) {
        m_kMoved.RemoveAll();
    }

    virtual void Visit(NiObject* object);

    const NiRTTI* m_pType;
    unsigned int m_levels;
    bool m_bStopAtRoot;      // an object with fewer parents than m_levels stays where it is
    bool m_bMoveProperties;  // the old parent's properties go along (replacing the new parent's of their kind)
    NiTMap<NiObject*, bool> m_kMoved;
};

// TraverseScene's orders and flags.
enum eSceneTraversal {
    ST_VISIT_BEFORE_CHILDREN = 0,
    ST_VISIT_AFTER_CHILDREN = 1,
};
enum eSceneTraversalFlags {
    STF_PROPERTIES = 1,   // also Visit the object's properties
    STF_EFFECTS = 2,      // a node's dynamic effects
    STF_CONTROLLERS = 4,  // the object's controllers
};

// Calls functor->Enter on the object and, unless it says no, Visit before or after (order, eSceneTraversal) going
// into the children; flags (eSceneTraversalFlags) also visit the object's properties, effects, controllers.
void TraverseScene(NiObject* object, SceneFunctor* functor, unsigned int flags, int order);

#endif
