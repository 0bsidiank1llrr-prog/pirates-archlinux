#ifndef RENDER_SNEAKLIGHTING_H
#define RENDER_SNEAKLIGHTING_H

#include <NiAVObject.h>
#include <NiMatrix3.h>
#include <NiPoint3.h>
#include <NiShader.h>
#include <NiTArray.h>
#include <NiTPointerList.h>

#include "game/GameGlobals.h"
#include "game/GameTypes.h"

class SceneModel;

// The number of guards whose lanterns light the town (the shaders' f3LightPos1..8 / mtxLightRot1..8).
#define SNEAK_LIGHT_COUNT 8
// The ground fog copies.
#define SNEAK_FOG_COUNT 20

// The town sneaking game's lighting (g_pSneakShadows, made by sneak/SneakAroundTown's SetUpSneakScene): with pixel shaders, the town is
// drawn by the TownSneak shaders: a depth pass ("TownSneakZPass") of the buildings, the props and the ground, then
// each model lit by up to eight guards' lanterns ("TownSneakOneLight".."TownSneakEightLight", by how many lanterns are
// within reach of it), with the shadow manager's stencil shadows in between. The models of the town are added once;
// the lists are refilled each frame with what is drawn (DrawSneakTown), only while m_bEnabled.
class SneakShadows {
public:
    SneakShadows();
    ~SneakShadows();

    // The light levels of sneak.ini's IntesityMod, RedGreenMod and Ambient.
    void SetLightLevels(float intensityMod, float redGreenMod, float ambient);
    // A model of the town, added once when the town is set up: with the shaders on, they are attached (the depth
    // pass's to the model) and the model's geometry precached; with them off, its tangent space and shader maps are
    // dropped.
    void AddStaticModel(SceneModel* model);
    // Empties the lists of the frame.
    void ClearFrameLists();
    // On only with pixel shaders and not on a slow machine.
    void Enable(bool on);
    // The frame's lit passes: the shader constants, the depth pass, the shadows (while the screen id has 0x20), the
    // lit models. Called by the world render.
    void Render();

    // Loads the ground fog and its copies, each a twentieth further into its animation.
    void LoadGroundFog();
    // The first eight guards' lanterns: their positions and the light's rotation (towards the guard, tilted 15
    // degrees), and each guard's own model lit from its lantern.
    void UpdateLanterns();
    // Hands the lights and the light levels to the shaders as global constants.
    void SetShaderConstants();
    // Hands lantern light to the shader's light slot.
    void SetLightConstants(unsigned int slot, unsigned int light);
    // Hands the lanterns within reach of the model to the shader's light slots in turn; returns how many.
    unsigned int SetModelLights(SceneModel* model);
    // Attaches the named shader to the first geometry at or under the object and keeps the shader.
    bool AttachShaderTree(const char* shaderName, NiAVObject* object);
    // The depth pass of the buildings, the props and the ground.
    void RenderDepthPass();
    // The lit pass of everything in the lists.
    void RenderLitPass();

    float m_lightRange;  // fLightRange
    float m_lightReachSquared;  // 3000 squared: a lantern lights a model within 3000 of its bound
    NiPoint3 m_lightPos[SNEAK_LIGHT_COUNT];  // the lanterns ("object0" of the guard's model)
    NiMatrix3 m_lightRot[SNEAK_LIGHT_COUNT];
    NiPoint3 m_dirLight;         // f3DirLight
    NiPoint3 m_backgroundColor;  // f3BackgroundColor
    float m_intensityMod[4];     // fIntensityMod: (0, IntesityMod, 0, 0)
    float m_redGreenMod[4];      // fRedGreenMod: (RedGreenMod, RedGreenMod, 0, 0)
    float m_ambient[4];          // fAmbient: (0, Ambient, 0, 0)
    // This frame's models, emptied by ClearFrameLists.
    NiTArray<SceneModel*> m_guards;     // the first eight carry the lanterns
    NiTArray<SceneModel*> m_buildings;  // the mansion, the tavern, the houses and what stands by them
    NiTArray<SceneModel*> m_props;      // the docks, palms, signs, walls, blocks and hiding places
    NiTArray<SceneModel*> m_crew;       // the crewmen at the exit marker
    SceneModel* m_pGround;
    SceneModel* m_pPlayer;
    bool m_bShadersLoaded;  // AddStaticModel has attached each TownSneak shader once
    NiTPointerList<NiShaderPtr> m_shaders;  // the shaders AttachShaderTree attached, kept loaded
    bool m_bEnabled;
    float m_fogLength;  // the ground fog's animation length
    float m_fogTimes[SNEAK_FOG_COUNT];
    NiAVObjectPtr m_spFog[SNEAK_FOG_COUNT];  // fx_groundfog01.nif and its copies
};

extern SneakShadows* g_pSneakShadows;

// Attaches the shader to every geometry at or under the object, except what is app-culled or is the windows, glows,
// planes and "Object02" of the town's models (those are drawn by the fixed pipeline), giving each textured object the
// lanterns' attenuation map as shader map 1. Returns false when an attachment under a node failed.
bool AttachSneakShader(const char* shaderName, unsigned int implementation, NiAVObject* object);
// The lit shader for that many lanterns.
const char* SneakLightShaderName(unsigned int lights);

#endif
