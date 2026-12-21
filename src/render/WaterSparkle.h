#ifndef RENDER_WATERSPARKLE_H
#define RENDER_WATERSPARKLE_H

#include <NiColor.h>
#include <NiNode.h>
#include <NiPoint2.h>
#include <NiTexture.h>

#include "core/String.h"
#include "game/GameTypes.h"
#include "render/Wake.h"

// Sun sparkles on the water: a textured quad that appears at random near the flagship, drifts away from the wind
// for SparkleTravelDistance, fading, turning and growing by three curves, and sometimes leaves a swirl (a clone of
// SwirlModel, a particle effect) behind. render/Water keeps two. The settings are the WATERSPARKLE group of an ini
// file (LoadWaterSparkleSettings).

enum {
    SPARKLE_VERTEX_COUNT = 4,
    SPARKLE_FUNCTION_COUNT = 3,
};

// g_sparkleFunctions, each sampled at the part of SparkleTravelDistance travelled.
enum eSparkleFunction {
    SPF_Alpha = 0,          // the vertex alpha
    SPF_Rotation = 1,       // degrees about z
    SPF_Scale = 2,          // times the sparkle's scale
};

class WaterSparkle {
public:
    WaterSparkle() : m_seed(7) {
        m_bShipBattle = false;
        m_bActive = false;
        m_lastTime = 0.0f;
#ifdef PIRATES_MODERN
        // The original seeds a sparkle with its own address, so its sparkles (and through their swirls' particles
        // the game's random stream) differ from run to run only by where the heap put the water. Seeded from the
        // clock instead: different every run by intent, not by the allocator.
        m_seed = MakeSeed(this);
#else
        m_seed = (unsigned int)(size_t)this;
#endif
        m_direction = NiPoint2(0.7071f, 0.7071f);
        m_battleScale = 1.0f;
    }
    ~WaterSparkle();

#ifdef PIRATES_MODERN
    // A seed that differs between sparkles and between runs.
    static unsigned int MakeSeed(const WaterSparkle* sparkle);
#endif

    void Update(float time);
    // Builds the sparkle's quad and its swirl, once.
    void CreateGeometry();
    // Shows the sparkle at a random place near the flagship with a random size and speed, or hides it.
    void SetActive(bool active);
    // The sparkle's colour (clamped to 0..1) and the swirl's emittance.
    void SetColor(NiColor color);

    bool m_bActive;
    NiNodePtr m_spSparkle;
    float m_lastTime;
    float m_speed;
    float m_distance;           // travelled, up to SparkleTravelDistance
    NiPoint2 m_direction;       // away from the wind
    unsigned int m_seed;        // of its random numbers
    float m_scale;
    float m_battleScale;        // SparkleBattleScale in a ship battle, else 1
    unsigned int m_texture;     // of the SparkleTextures animation
    unsigned int m_textureFrames;
#ifdef PIRATES_MODERN
    double m_textureTicks = 0.0;  // m_textureFrames on the clock: the sea's ~31 ms frames since the texture changed
#endif
    float m_swirlStartTime;
    NiNodePtr m_spSwirl;
    bool m_bShipBattle;

private:
    void SetAlpha(float alpha);
    void SetRotationDegrees(float degrees);
    // Shows texture frame % SparkleNumTextures of the animation.
    void SetTexture(unsigned int frame);
    void SetTextureScale(float scale);
};

void LoadWaterSparkleSettings(String iniFile);
void ShutdownWaterSparkles();
// Gives the geometry an emissive colour (and a material and vertex colour property if it has neither); other
// objects without both are left alone.
void SetEmittance(NiAVObject* object, const NiColor* const& color);

extern bool g_bSparkleReflection;                   // SparkleReflection: the sparkles are in the reflection
extern bool g_bSparkleTextureAnimation;             // SparkleTextureAnimation
extern int g_sparkleTextureCount;                   // SparkleNumTextures
extern unsigned int g_sparkleFramesPerTexture;      // SparkleFramesPerTexture
extern NiTexturePtr* g_pSparkleTextures;            // SparkleTextures, g_sparkleTextureCount of them
extern NiTexturePtr g_spSparkleBaseTexture;         // SparkleBaseTexture, without the animation
extern NiTexturePtr g_spSparkleDetailTexture;       // SparkleDetailTexture, without the animation
extern float g_sparkleDetailSpeed;                  // SparkleDetailSpeed, the shader's fSparkleAnimSpeed
extern float g_sparkleSpawnDistance;
extern float g_sparkleTravelDistance;
extern float g_sparkleSpawnProbability;             // per update
extern float g_sparkleMeanSpeed;
extern float g_sparkleSpeedVar;
extern float g_sparkleMeanScale;
extern float g_sparkleScaleVar;
extern float g_sparkleTextureScaling;
extern float g_sparkleBattleScale;
extern WakeFunction g_sparkleFunctions[SPARKLE_FUNCTION_COUNT];  // by eSparkleFunction
extern NiNodePtr g_spSwirlModel;                    // SwirlModel
extern float g_swirlProbability;                    // per update while the sparkle moves
extern float g_swirlDuration;
extern float g_swirlScale;
extern float g_swirlUpdateModifier;
extern float g_swirlTranslate;
extern float g_swirlMinAlpha;                       // no swirl from a fainter sparkle
extern bool g_bSwirlDisableShipBattle;

#endif
