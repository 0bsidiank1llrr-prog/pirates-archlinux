#ifndef UI_PADSKIP_H
#define UI_PADSKIP_H

#ifdef PIRATES_MODERN

#include "input/Input.h"

// The pad's buttons that skip a cutscene or leave a still screen whose keys are the keyboard's Escape, Space and
// Enter (and a click): A, B and Start, as GetRawInput(NULL) gives them (the pad's channel, not a key). The original
// compares the read with those three characters only, so a pad could not skip, and could not leave the marooning at
// all. The legend names A (docs/features/gamepad.md D37).
inline bool IsPadSkipKey(int key)
{
    return key == INPUT_KEY_GAMEPAD + GPAD_A || key == INPUT_KEY_GAMEPAD + GPAD_B
        || key == INPUT_KEY_GAMEPAD + GPAD_START;
}

#endif

#endif
