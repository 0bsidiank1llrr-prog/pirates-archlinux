// Layout of the audio system's types as the original's instructions address them (audio/AudioSystem: the
// constructor, Clear, Init and the members over the lists; the driver's slots in audio/AudioDriver). Compiles to
// nothing; a wrong offset is a compile error.
#include <stddef.h>

#include "audio/AudioControl.h"
#include "audio/AudioSystem.h"

#define LAYOUT_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

LAYOUT_CHECK(AudioSettingsSize, sizeof(AudioSettings) == 0x50);
LAYOUT_CHECK(AudioSettingsBits, offsetof(AudioSettings, m_bits) == 0x2c);
LAYOUT_CHECK(AudioSettingsDriverName, offsetof(AudioSettings, m_3dDriverName) == 0x44);
LAYOUT_CHECK(AudioSettingsPaused, offsetof(AudioSettings, m_paused) == 0x4c);
LAYOUT_CHECK(AudioVoiceStatsSize, sizeof(AudioVoiceStats) == 0x28);
LAYOUT_CHECK(AudioListenerParamsSize, sizeof(AudioListenerParams) == 0x28);
LAYOUT_CHECK(AudioListenerSize, sizeof(AudioListener) == 0x2c);
LAYOUT_CHECK(SoundGroupSize, sizeof(SoundGroup) == 0x4c);
LAYOUT_CHECK(SoundGroupScape, offsetof(SoundGroup, m_scape) == 0x20);
LAYOUT_CHECK(SoundGroupActive, offsetof(SoundGroup, m_active) == 0x32);
LAYOUT_CHECK(SoundGroupFadeTime, offsetof(SoundGroup, m_fadeTime) == 0x3c);
LAYOUT_CHECK(SoundScapeInstanceSize, sizeof(SoundScapeInstance) == 0x40);
LAYOUT_CHECK(SoundScapeInstanceActive, offsetof(SoundScapeInstance, active) == 0x3c);
LAYOUT_CHECK(MusicPlayerSize, sizeof(MusicPlayer) == 0x30);
LAYOUT_CHECK(Sound2DParamsScript, offsetof(Sound2DParams, script) == 0x48);
LAYOUT_CHECK(Sound2DParamsReportStart, offsetof(Sound2DParams, reportStart) == 0x60);
LAYOUT_CHECK(Sound3DSettingsSize, sizeof(Sound3DSettings) == 0x84);
LAYOUT_CHECK(Sound3DSettingsVolume, offsetof(Sound3DSettings, volume) == 0x54);
LAYOUT_CHECK(Sound3DParamsNode, offsetof(Sound3DParams, node) == 0x98);
LAYOUT_CHECK(Sound3DParamsVariant, offsetof(Sound3DParams, variant) == 0xac);
LAYOUT_CHECK(SoundMemorySize, sizeof(SoundMemory) == 0x114);
LAYOUT_CHECK(SoundPoolSize, sizeof(SoundPool<Sound2D>) == 0x20);
LAYOUT_CHECK(SoundDataLength, offsetof(SharedSoundData, m_memory.variantCount) == 0x108);
LAYOUT_CHECK(SoundDataUnloadPending, offsetof(SharedSoundData, m_memory.unloadPending) == 0x114);
LAYOUT_CHECK(SoundDataHasMemory, offsetof(SharedSoundData, m_hasMemory) == 0x11c);
LAYOUT_CHECK(SoundDataSize, sizeof(SharedSoundData) == 0x124);
LAYOUT_CHECK(SoundFadeSize, sizeof(SoundFade) == 0x20);
LAYOUT_CHECK(Sound2DParamsFade, offsetof(Sound2DParams, settings.fade) == 0x24);
LAYOUT_CHECK(Sound2DParamsSize, sizeof(Sound2DParams) == 0x64);
LAYOUT_CHECK(Sound2DParamsSettings, offsetof(Sound2DParams, settings) == 0x10);
LAYOUT_CHECK(Sound2DSettingsSize, sizeof(Sound2DSettings) == 0x34);
LAYOUT_CHECK(Sound2DParamsFinished, offsetof(Sound2DParams, finished) == 0x44);
LAYOUT_CHECK(Sound2DParamsFlags, offsetof(Sound2DParams, flags) == 0x4c);
LAYOUT_CHECK(Sound2DParamsVariant, offsetof(Sound2DParams, variant) == 0x58);
LAYOUT_CHECK(Sound2DParamsPosition, offsetof(Sound2DParams, position) == 0x5c);
LAYOUT_CHECK(Sound2DHasParams, offsetof(Sound2D, m_hasParams) == 0x78);
LAYOUT_CHECK(Sound2DPaused, offsetof(Sound2D, m_paused) == 0x7b);
LAYOUT_CHECK(MusicCueSize, sizeof(MusicCue) == 0xc);
LAYOUT_CHECK(Sound3DSettingsLastPosition, offsetof(Sound3DSettings, lastPosition) == 0xc);
LAYOUT_CHECK(Sound3DSettingsListenerOffset, offsetof(Sound3DSettings, listenerOffset) == 0x18);
LAYOUT_CHECK(Sound3DSettingsSpeed, offsetof(Sound3DSettings, speed) == 0x24);
LAYOUT_CHECK(Sound3DSettingsFront, offsetof(Sound3DSettings, front) == 0x28);
LAYOUT_CHECK(Sound3DSettingsConeOuterVolume, offsetof(Sound3DSettings, coneOuterVolume) == 0x48);
LAYOUT_CHECK(Sound3DSettingsMinDistance, offsetof(Sound3DSettings, minDistance) == 0x4c);
LAYOUT_CHECK(Sound3DSettingsPitch, offsetof(Sound3DSettings, pitch) == 0x58);
LAYOUT_CHECK(Sound3DSettingsBaseRate, offsetof(Sound3DSettings, baseRate) == 0x5c);
LAYOUT_CHECK(Sound3DParamsSettings, offsetof(Sound3DParams, settings) == 0x10);
LAYOUT_CHECK(Sound3DParamsFinished, offsetof(Sound3DParams, finished) == 0x94);
LAYOUT_CHECK(Sound3DParamsScript, offsetof(Sound3DParams, script) == 0x9c);
LAYOUT_CHECK(Sound3DParamsFlags, offsetof(Sound3DParams, flags) == 0xa0);
LAYOUT_CHECK(Sound3DParamsEndTime, offsetof(Sound3DParams, endTime) == 0xa4);
LAYOUT_CHECK(Sound3DHasParams, offsetof(Sound3D, m_hasParams) == 0xc4);
LAYOUT_CHECK(Sound3DPaused, offsetof(Sound3D, m_paused) == 0xc7);
LAYOUT_CHECK(SoundScapeInstanceScriptType, offsetof(SoundScapeInstance, scriptType) == 0x2c);
LAYOUT_CHECK(SoundScapeInstanceStartNext, offsetof(SoundScapeInstance, startNext) == 0x3d);
LAYOUT_CHECK(AudioDriverSamples, offsetof(AudioDriver, m_samples) == 0x58);
LAYOUT_CHECK(AudioDriverStreams, offsetof(AudioDriver, m_streams) == 0x60);
LAYOUT_CHECK(Sound3DSettingsFade, offsetof(Sound3DSettings, fade) == 0x64);
LAYOUT_CHECK(Sound2DParamsAt, offsetof(Sound2D, m_params) == 0x14);
LAYOUT_CHECK(Sound2DPlayTime, offsetof(Sound2D, m_playTime) == 0x7c);
LAYOUT_CHECK(Sound2DSize, sizeof(Sound2D) == 0x80);
LAYOUT_CHECK(Sound3DParamsAt, offsetof(Sound3D, m_params) == 0x14);
LAYOUT_CHECK(Sound3DPlayTime, offsetof(Sound3D, m_playTime) == 0xc8);
LAYOUT_CHECK(Sound3DSize, sizeof(Sound3D) == 0xcc);
LAYOUT_CHECK(AudioDriverSize, sizeof(AudioDriver) == 0x68);
LAYOUT_CHECK(AudioDriverCallbacks, offsetof(AudioDriver, m_sampleEnd) == 0x18);
LAYOUT_CHECK(AudioDriverProvider3D, offsetof(AudioDriver, m_provider3D) == 0x38);

LAYOUT_CHECK(AudioSystemSettings, offsetof(AudioSystem, m_settings) == 0x214);
LAYOUT_CHECK(AudioSystemStats, offsetof(AudioSystem, m_stats) == 0x264);
LAYOUT_CHECK(AudioSystemBytesAllocated, offsetof(AudioSystem, m_bytesAllocated) == 0x290);
LAYOUT_CHECK(AudioSystemScapes, offsetof(AudioSystem, m_scapes) == 0x298);
LAYOUT_CHECK(AudioSystemMusic, offsetof(AudioSystem, m_music) == 0x518);
LAYOUT_CHECK(AudioSystemSoundDefines, offsetof(AudioSystem, m_soundDefines) == 0x548);
LAYOUT_CHECK(AudioSystemLoadedContexts, offsetof(AudioSystem, m_loadedContexts) == 0x558);
LAYOUT_CHECK(AudioSystemLoadedSounds, offsetof(AudioSystem, m_loadedSounds) == 0x55c);
LAYOUT_CHECK(AudioSystemCache, offsetof(AudioSystem, m_cache) == 0x56c);
LAYOUT_CHECK(AudioSystemCacheSize, offsetof(AudioSystem, m_cacheSize) == 0x57c);
LAYOUT_CHECK(AudioSystemSounds2D, offsetof(AudioSystem, m_sounds2D) == 0x580);
LAYOUT_CHECK(AudioSystemSounds3D, offsetof(AudioSystem, m_sounds3D) == 0x590);
LAYOUT_CHECK(AudioSystemVolume, offsetof(AudioSystem, m_volume) == 0x5a0);
LAYOUT_CHECK(AudioSystemListener, offsetof(AudioSystem, m_listener) == 0x5a8);
LAYOUT_CHECK(AudioSystemGroups, offsetof(AudioSystem, m_groups) == 0x5ac);
LAYOUT_CHECK(AudioSystemScripts2D, offsetof(AudioSystem, m_scripts2D) == 0x728);
LAYOUT_CHECK(AudioSystemChannels, offsetof(AudioSystem, m_channels) == 0x744);
LAYOUT_CHECK(AudioSystemLoadTypeNames, offsetof(AudioSystem, m_loadTypeNames) == 0x76c);
LAYOUT_CHECK(AudioSystemListenerMarkers, offsetof(AudioSystem, m_listenerMarkers) == 0x770);
LAYOUT_CHECK(AudioSystemUnused78C, offsetof(AudioSystem, m_unused78C) == 0x78c);
LAYOUT_CHECK(AudioSystemStartPosition, offsetof(AudioSystem, m_startPosition) == 0x798);
