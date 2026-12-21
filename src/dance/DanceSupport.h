#ifndef DANCE_DANCESUPPORT_H
#define DANCE_DANCESUPPORT_H

class Reflection;
class SceneModel;

// The camera animations of PlayDanceCamera: dance_intro_camera.kfm's below DANCE_CAMERA_OUTRO_FAILED,
// dance_outro_camera.kfm's from it.
enum {
    DANCE_CAMERA_INTRO = 60,
    DANCE_CAMERA_DAUGHTER = 61,     // + beauty
    DANCE_CAMERA_OUTRO_FAILED = 70,
    DANCE_CAMERA_OUTRO = 71,
    DANCE_CAMERA_OUTRO_BEST = 72,
};

// Plays one animation of the dance (DANCE_CAMERA_*) with its file's camera: draws the ballroom, and the player and
// the daughter where they have the animation, every frame until it ends, the ballroom mirrored in the floor. False when
// the player skipped it (a key, a click, or quitting).
bool PlayDanceCamera(int animation, SceneModel* player, SceneModel* daughter, SceneModel* ballroom,
                     Reflection* floorReflection);

#endif
