#ifndef AUDIO_TOWNSOUNDS_H
#define AUDIO_TOWNSOUNDS_H

// The sounds of the town's scenes (the town menu, the governor's mansion, the tavern) and of the introduction's
// tavern: what each scene starts and stops, above the audio manager (audio/AudioManager.h) and the checked calls
// (audio/GameAudio.h). The town's music plays in a variant by the town (g_townMusicVariant).

class Sound2D;
class SoundGroup;

// The town's music variants (g_townMusicVariant): the town's nation (eNation), plus one of these.
enum {
    TOWN_MUSIC_SETTLEMENT = 7,
    TOWN_MUSIC_POOR_COLONY = 11,
};

extern Sound2D* g_introTavernSound;          // forgotten at the introduction's start, released at its end
extern SoundGroup* g_introTavernAmbience;    // sound group "Opening"

// The variant of the town's music for the town last visited: its nation; nation + 11 for a poor colony (wealth
// below 50), nation + 7 for a settlement.
void PickTownMusicVariant();
// Entering the town: the town's sound context and the listener at the camera; the Indian villages' and the missions'
// ambience. Unless keepMusic, the music playing stops and the town's music cues are set.
void StartTownSounds(bool keepMusic);
// Leaving the town: unless keepMusic, the music fades out over 1 s and the cues are cleared.
void StopTownSounds(bool keepMusic);
// The listener at the camera, each frame of the town menu.
void UpdateTownListener();
// Entering the governor's mansion from the town: the governor's lines in the variant governorVariant (the town's
// nation), the daughter's in daughterVariant (her beauty); with newMusic the mansion's music starts.
void StartMansionSounds(int governorVariant, int daughterVariant, bool newMusic);
// Leaving the mansion for the town; with stopMusic the music fades out over 1 s.
void StopMansionSounds(bool stopMusic);
// Entering the tavern from the town: the barmaid's and the patrons' lines in the variant speechVariant (the town's
// nation), the stranger's in strangerVariant; with newMusic the tavern's music starts, with ambience its sound group.
void StartTavernSounds(int speechVariant, int strangerVariant, bool newMusic, bool ambience);
// Leaving the tavern; with stopMusic the music fades out over 1 s, with restartTown the town's sounds start again.
void StopTavernSounds(bool stopMusic, bool restartTown);
// The introduction's tavern: its sound context, ambience and music.
void StartIntroTavernSounds();
void StopIntroTavernSounds();

#endif
