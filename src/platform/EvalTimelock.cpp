// Matching build only (pirates.vcxproj), not part of the game.
//
// The only Gamebryo 1.1.2 libraries to be had are the evaluation SDK's. Their NiSystem.lib has a static initialiser
// that calls NiInitTimeLock(), which checks a date baked into the library and, once it has passed, puts up
// "NetImmerse Evaluation Copy ... has expired" and exits the process. The game's own image has no such function: it
// was linked against the licensed libraries. Defining the function here keeps the linker from taking the library's
// copy, which leaves the engine code that is in the image and nothing else. Its result is stored and never read.
int NiInitTimeLock() {
    return 0;
}
