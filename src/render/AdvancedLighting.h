#ifndef RENDER_ADVANCEDLIGHTING_H
#define RENDER_ADVANCEDLIGHTING_H

#include <NiTArray.h>

#include "game/GameGlobals.h"
#include "game/GameTypes.h"

class NiAVObject;
class RenderTexture;

// The "advanced lighting" option (g_bEnableAdvLighting; g_pAdvancedLighting, made by the frame render on first use):
// a glow drawn over the frame from render textures. Outside the menus the world is drawn into a texture (the shadows
// in black at ShadowDarkness), blurred, and the screen darkened by DarkAmount and the blurred world added on top at
// AddAmount; elsewhere, while scene models with cotton sails are attached, the sails alone are drawn, blurred twice
// and added to the screen. The amounts come from Data\AdvancedLighting.ini.
class AdvancedLighting {
public:
    AdvancedLighting() : m_pWorld(NULL), m_pBlur(NULL), m_pReflectiveLists(NULL) {
    }
    ~AdvancedLighting();

    // Makes the two 512 x 512 textures and the list array and reads the ini file.
    void Init();
    // Reads DarkAmount, AddAmount and ShadowDarkness from the group of the ini file.
    void LoadSettings(const char* path, const char* group);
    // The world's glow.
    void RenderWorldGlow();
    // The sails' glow; empties m_pReflectiveLists after.
    void RenderReflectiveGlow();
    // Takes a scene model's list out of m_pReflectiveLists.
    void RemoveReflectiveList(NiTArray<NiAVObject*>* list);

    // RenderTexture draw functions.
    // The world texture blurred by drawing it offset by one pixel each way and once in place (set for m_pBlur by
    // RenderWorldGlow, which does not render m_pBlur: never called).
    static void DrawWorldBlur();
    // The same for the sails' texture, two pixels each way.
    static void DrawReflectiveBlur();
    // The reflective lists' geometry from the world camera.
    static void DrawReflectiveLists();

    RenderTexture* m_pWorld;  // the world (or the sails), then blurred
    RenderTexture* m_pBlur;   // m_pWorld's texture drawn blurred
    // The geometry lists of the attached scene models with cotton sails (SceneModel::m_pSails), this frame's.
    NiTArray<NiTArray<NiAVObject*>*>* m_pReflectiveLists;
    float m_darkAmount;      // the screen is darkened by this (0..1)
    float m_addAmount;       // the blurred world is added at this alpha (0..1)
    float m_shadowDarkness;  // the shadows' alpha in the world texture
};

#endif
