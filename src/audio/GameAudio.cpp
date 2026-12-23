#include "audio/GameAudio.h"

#include <stdarg.h>

#include "core/Remarks.h"
#include "render/SceneModel.h"

static const char* s_gameAudioRemarkGroup = "Sound";
// Registered when the program starts, as the original's static initialiser does (the id is not used).
static const char* s_gameAudioRemarkGroupId = RegisterRemarkGroup(s_gameAudioRemarkGroup);

bool OutputSoundRemarksF(int level, const char* format, ...) {
    if (!g_bOutputRemarks || (level != RL_Always && g_remarkLevels == 0)) {
        return false;
    }
    va_list args;
    va_start(args, format);
    return OutputRemarksVF(s_gameAudioRemarkGroup, level, format, args);
}

void PlaySoundAtObject(const char* name, NiAVObject* object) {
    if (!CheckAudioManager()) {
        return;
    }
    g_audioManager.PlaySoundByName(true, name, object->GetWorldTranslate());
}

void QueuePlaySound2D(int script, int volume, int pan, int pitch, Sound2D** handle, float fadeIn, int variant) {
    if (!CheckAudioManager()) {
        return;
    }
    OutputSoundRemarksF(RL_Detail, "%d, %d, %d, %d, %p, %f, %d", script, volume, pan, pitch, handle, (double)fadeIn,
                        variant);
    g_audioManager.PlaySound2D(true, script, volume, pan, pitch, variant, handle, fadeIn);
}

void QueuePlayOrResume2D(Sound2D** handle, int script, int volume, int pan, int pitch, float fadeIn, int variant) {
    if (!CheckAudioManager()) {
        return;
    }
    g_audioManager.PlayOrResume2D(true, script, volume, pan, pitch, variant, handle, fadeIn);
}

void QueuePlaySound3D(int script, NiPoint3 position, int volume, int pitch, int minDistance, int maxDistance,
                      Sound3D** handle, float fadeIn, int variant) {
    if (!CheckAudioManager()) {
        return;
    }
    g_audioManager.PlaySound3D(true, script, NULL, position, volume, pitch, minDistance, maxDistance, variant, handle,
                               fadeIn);
}

void QueuePlayOrResume3D(Sound3D** handle, int script, NiPoint3 position, int volume, int pitch, int minDistance,
                         int maxDistance, float fadeIn, int variant) {
    if (!CheckAudioManager()) {
        return;
    }
    g_audioManager.PlayOrResume3D(true, script, NULL, position, volume, pitch, minDistance, maxDistance, variant,
                                  handle, fadeIn);
}

void QueuePlaySound3DAtModel(int script, SceneModel* model, int volume, int pitch, int minDistance, int maxDistance,
                             Sound3D** handle, float fadeIn, int variant) {
    if (!CheckAudioManager()) {
        return;
    }
    if (model != NULL) {
        g_audioManager.PlaySound3D(true, script, model->GetRoot(), NiPoint3(-1.0f, -1.0f, -1.0f), volume, pitch,
                                   minDistance, maxDistance, variant, handle, fadeIn);
    }
}

void QueuePlayOrResume3DAtModel(Sound3D** handle, int script, SceneModel* model, int volume, int pitch, int minDistance,
                                int maxDistance, float fadeIn, int variant) {
    if (!CheckAudioManager()) {
        return;
    }
    if (model != NULL) {
        g_audioManager.PlayOrResume3D(true, script, model->GetRoot(), NiPoint3(-1.0f, -1.0f, -1.0f), volume, pitch,
                                      minDistance, maxDistance, variant, handle, fadeIn);
    }
}

void QueuePlaySound3DAtNode(int script, NiAVObject* node, int volume, int pitch, int minDistance, int maxDistance,
                            Sound3D** handle, float fadeIn, int variant) {
    if (!CheckAudioManager()) {
        return;
    }
    if (node != NULL) {
        g_audioManager.PlaySound3D(true, script, node, NiPoint3(-1.0f, -1.0f, -1.0f), volume, pitch, minDistance,
                                   maxDistance, variant, handle, fadeIn);
    }
}

void QueueStopMusic(int script, float fadeTime) {
    if (!CheckAudioManager()) {
        return;
    }
    g_audioManager.StopMusic(true, script, fadeTime);
}

void QueueStopAllMusic(float fadeTime) {
    if (!CheckAudioManager()) {
        return;
    }
    AudioCommand command;
    command.type = AC_StopAllMusic;
    command.values[0] = fadeTime;
    g_audioManager.m_queue.Post(command);
}

void QueueSetMusicVolume(Sound2D** handle, int script, int volume) {
    if (!CheckAudioManager()) {
        return;
    }
    g_audioManager.SetMusicVolume(true, script, handle, volume);
}

void QueueStopSound2D(Sound2D** handle, int script, float fadeTime) {
    if (!CheckAudioManager()) {
        return;
    }
    g_audioManager.StopSound2D(true, script, handle, fadeTime);
}

void QueueStopSound3D(Sound3D** handle, int script, float fadeTime) {
    if (!CheckAudioManager()) {
        return;
    }
    g_audioManager.StopSound3D(true, script, handle, fadeTime);
}

void ForgetSound2D(Sound2D** handle) {
    if (!CheckAudioManager()) {
        return;
    }
    AudioCommand command;
    command.type = AC_ForgetSound2D;
    command.objects[0] = handle;
    g_audioManager.m_queue.Post(command);
}

void ReleaseSound2D(Sound2D** handle) {
    if (!CheckAudioManager()) {
        return;
    }
    AudioCommand command;
    command.type = AC_ReleaseSound2D;
    command.objects[0] = handle;
    g_audioManager.m_queue.Post(command);
}

void ForgetSound3D(Sound3D** handle) {
    if (!CheckAudioManager()) {
        return;
    }
    AudioCommand command;
    command.type = AC_ForgetSound3D;
    command.objects[0] = handle;
    g_audioManager.m_queue.Post(command);
}

void ReleaseSound3D(Sound3D** handle) {
    if (!CheckAudioManager()) {
        return;
    }
    AudioCommand command;
    command.type = AC_ReleaseSound3D;
    command.objects[0] = handle;
    g_audioManager.m_queue.Post(command);
}
