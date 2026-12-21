#include "audio/LandBattleSounds.h"

#include <windows.h>

#include <NiCamera.h>

#include "audio/AudioControl.h"
#include "audio/AudioManager.h"
#include "audio/AudioScripts.h"
#include "audio/GameAudio.h"
#include "core/MathUtil.h"
#include "game/GameGlobals.h"
#include "terrain/LandscapeConfig.h"

enum {
    LAND_MUSIC_CUE_COUNT = 2,
};

static const MusicCue s_landMusicCues[LAND_MUSIC_CUE_COUNT] = {
    { S2D_LandBattle_MusicPreBattleBed, SND_MusicPreBattleBed, true },
    { S2D_LandBattle_MusicBattleBed, SND_MusicBattleBed, true },
};

void StartLandBattleSounds() {
    g_bLandBattleQuiet = true;
    g_landEnemySighted = false;
    for (int side = 0; side < LAND_SIDE_COUNT; side++) {
        for (int i = 0; i < LAND_UNITS_PER_SIDE; i++) {
            g_landUnitSounds[side][i].sound = NULL;
            g_landUnitSounds[side][i].playing = false;
            g_landUnitSounds[side][i].script = -1;
        }
    }
    g_bLandMusicPending = true;
    ForgetSound2D(&g_landMusic);
    g_audioManager.PushScene(AS_LandBattle);
    g_audioManager.QueueMusicCues(s_landMusicCues, LAND_MUSIC_CUE_COUNT);
    g_audioManager.QueueSoundGroup(SCAPE_LandBattle_Bed, -1, &g_landBattleAmbience, -1.0f);
    g_audioManager.QueueSoundGroup(SCAPE_LandBattle_PreBattle, -1, &g_landBirdsAmbience, -1.0f);
}

void StopLandBattleSounds() {
    for (int side = 0; side < LAND_SIDE_COUNT; side++) {
        for (int i = 0; i < LAND_UNITS_PER_SIDE; i++) {
            if (g_landUnitSounds[side][i].sound != NULL) {
                ReleaseSound3D(&g_landUnitSounds[side][i].sound);
            }
        }
        Sleep(AUDIO_QUEUE_POLL_MS);
    }
    QueueStopSound2D(&g_landMusic, -1, -1.0f);
    QueueStopAllMusic(1.0f);
    ReleaseSound2D(&g_landMusic);
    if (g_bLandBattleQuiet) {
        g_audioManager.StopSoundGroup(true, &g_landBirdsAmbience, 1.0f);
    }
    g_audioManager.StopSoundGroup(true, &g_landBattleAmbience, 1.0f);
    g_audioManager.QueueClearMusicCues();
    g_audioManager.PopScene(AS_LandBattle);
}

void UpdateLandBattleSounds(int x, int y) {
    if (g_spCamera != NULL) {
        // Above the point looked at, at the camera's height, facing down.
        NiPoint3 listener = g_spCamera->GetWorldTranslate();
        float targetX = (float)x;
        float targetY = (float)y;
        int ground = (int)g_pLandscapeManager->GetGroundHeight(true, targetX, targetY, false);
        NiPoint3 target(targetX, targetY, (float)ground);
        listener.x = target.x;
        listener.y = target.y;
        g_landListenerPosition = listener;
        NiPoint3 forward = target - listener;
        forward.Unitize();
        NiPoint3 axis;
        g_spCamera->GetRotate().GetCol(2, axis);
        NiPoint3 up = axis.Cross(forward);
        g_audioManager.QueueListenerPosition(listener);
        g_audioManager.SetListenerTransform(true, forward, -up);
    }
    UpdateLandBattleMusic();
    UpdateLandUnitSounds();
}

void UpdateLandUnitSounds() {
    for (int side = 0; side < LAND_SIDE_COUNT; side++) {
        for (int i = 0; i < LAND_UNITS_PER_SIDE; i++) {
            LandUnit& unit = g_landUnits[side][i];
            LandUnitSound& sound = g_landUnitSounds[side][i];
            if (unit.flags & LUF_Moving) {
                if (!sound.playing) {
                    // The defenders are heard only when they are seen.
                    if (side == 0 || (unit.flags & LUF_Visible)) {
                        int script = GetLandWalkScript(&unit);
                        NiPoint3 position = GetLandFigureSoundPosition(&unit, 0);
                        QueuePlayOrResume3D(&sound.sound, script, position, -1, -1, -1, -1, -1.0f, -1);
                        sound.playing = true;
                        sound.script = script;
                    }
                } else {
                    NiPoint3 position = GetLandFigureSoundPosition(&unit, 0);
                    if (GetAudioSystem().IsInitialised()) {
                        g_audioManager.SetSound3DPosition(true, sound.script, &sound.sound, position);
                    }
                }
            } else if (sound.playing) {
                QueueStopSound3D(&sound.sound, sound.script, 0.25f);
                sound.playing = false;
            }
        }
    }
}

int GetLandWalkScript(LandUnit* unit) {
    if (unit == NULL) {
        return -1;
    }
    int figures = unit->figures;
    switch (unit->type) {
    case LUT_Swordsmen:
    case LUT_Gunmen:
    case LUT_Soldiers:
    case LUT_NativeArchers:
    case LUT_Unused:
    case LUT_NativeScouts:
    case LUT_Officers:
    case LUT_Captain:
        if (figures > 0 && figures < 3) {
            return S3D_LandBattle_MenWalking_1To2;
        }
        if (figures >= 3 && figures < 6) {
            return S3D_LandBattle_MenWalking_3To5;
        }
        return figures >= 6 ? S3D_LandBattle_MenWalking_6OrMore : -1;
    case LUT_Cavalry:
        if (figures > 0 && figures < 3) {
            return S3D_LandBattle_CavWalk_1To2;
        }
        if (figures >= 3 && figures < 6) {
            return S3D_LandBattle_CavWalk_3To5;
        }
        return figures >= 6 ? S3D_LandBattle_CavWalk_6OrMore : -1;
    case LUT_Artillery:
        if (figures > 0 && figures < 3) {
            return S3D_LandBattle_ArtWalk_1To2;
        }
        return figures >= 3 ? S3D_LandBattle_ArtWalk_3OrMore : -1;
    }
    return -1;
}

int GetLandAttackScript(LandUnit* unit, bool melee) {
    if (unit == NULL) {
        return -1;
    }
    switch (unit->type) {
    case LUT_Swordsmen:
    case LUT_Cavalry:
    case LUT_NativeScouts:
    case LUT_Captain:
        return S3D_LandBattle_AttackSword;
    case LUT_Gunmen:
    case LUT_Soldiers:
    case LUT_Unused:
    case LUT_Officers:
        return melee ? S3D_LandBattle_AttackMelee : S3D_LandBattle_AttackGunfire;
    case LUT_Artillery:
        return S3D_LandBattle_AttackCannon;
    case LUT_NativeArchers:
        return melee ? S3D_LandBattle_AttackMelee : S3D_LandBattle_AttackArrow;
    }
    return -1;
}

NiPoint3 GetLandFigureSoundPosition(LandUnit* unit, int figure) {
    if (unit == NULL) {
        return NiPoint3(0.0f, 0.0f, 0.0f);
    }
    int ground = (int)g_pLandscapeManager->GetGroundHeight(true, (float)unit->figureX[figure],
                                                              (float)unit->figureY[figure], false);
    return NiPoint3((float)unit->figureX[figure], (float)unit->figureY[figure], (float)ground);
}

void PlayLandUnitFireSound(LandUnit* unit, int figure, bool melee) {
    if (unit == NULL) {
        return;
    }
    if (g_bLandBattleQuiet) {
        g_bLandBattleQuiet = false;
        QueuePlayMusic(S2D_LandBattle_MusicBattleBed, true, 1.0f, true, -1, -1, -1, NULL, -1);
    }
    int script = GetLandAttackScript(unit, melee);
    QueuePlaySound3D(script, GetLandFigureSoundPosition(unit, figure), -1, -1, -1, -1, NULL, -1.0f, -1);
}

void PlayLandFigureDeathSound(LandUnit* unit, int figure) {
    if (unit == NULL) {
        return;
    }
    int script;
    switch (unit->type) {
    case LUT_Swordsmen:
    case LUT_Gunmen:
    case LUT_Soldiers:
    case LUT_Artillery:
    case LUT_NativeArchers:
    case LUT_Unused:
    case LUT_NativeScouts:
    case LUT_Officers:
    case LUT_Captain:
        script = S3D_LandBattle_DeathMen;
        break;
    case LUT_Cavalry:
        script = S3D_LandBattle_DeathCavalry;
        break;
    default:
        script = -1;
        break;
    }
    QueuePlaySound3D(script, GetLandFigureSoundPosition(unit, figure), -1, -1, -1, -1, NULL, -1.0f, -1);
}

void PlayLandUnitRoutSound(LandUnit* unit, bool piratesCheer) {
    if (unit == NULL) {
        return;
    }
    QueuePlaySound3D(piratesCheer ? S3D_LandBattle_CheerPirates : S3D_LandBattle_CheerSoldiers,
                     GetLandFigureSoundPosition(unit, 0), -1, -1, -1, -1, NULL, -1.0f, -1);
}

void UpdateLandBattleMusic() {
    if (g_landMusic != NULL) {
        g_bLandMusicPending = false;
        return;
    }
    if (g_bLandMusicPending) {
        QueuePlayMusicIfIdle(S2D_LandBattle_MusicPreBattleBed, true, 0.0f, false, -1, -1, -1, &g_landMusic, -1);
    }
}

void PlayLandEnemySightedSound() {
    QueuePlaySound2D(S2D_LandBattle_StartBattleSting, -1, -1, -1, NULL, -1.0f, -1);
    g_audioManager.StopSoundGroup(true, &g_landBirdsAmbience, 1.0f);
    NiPoint3 nowhere(-1.0f, -1.0f, -1.0f);
    QueuePlaySound3D(S3D_LandBattle_BirdsSquak, nowhere, -1, -1, -1, -1, NULL, -1.0f, -1);
    QueuePlaySound3D(S3D_LandBattle_BirdsDisperse1, nowhere, -1, -1, -1, -1, NULL, -1.0f, -1);
    QueuePlaySound3D(S3D_LandBattle_BirdsDisperse2, nowhere, -1, -1, -1, -1, NULL, -1.0f, -1);
    QueuePlaySound3D(S3D_LandBattle_BirdsDisperse3, nowhere, -1, -1, -1, -1, NULL, -1.0f, -1);
    QueuePlaySound3D(S3D_LandBattle_BirdsDisperse4, nowhere, -1, -1, -1, -1, NULL, -1.0f, -1);
}

float RandomUnit(unsigned int* seed) {
    *seed = *seed * 214013 + 2531011;
    return (float)(*seed * (1.0 / 4294967296.0));
}
