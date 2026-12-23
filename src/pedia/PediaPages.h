#ifndef PEDIA_PEDIAPAGES_H
#define PEDIA_PEDIAPAGES_H

#include "pedia/Pedia.h"

// The pedia's pages: the screen loop (Pedia::Run), the index page, and the article page's layout (its text broken
// into lines, its picture, the scrollbar and the navigation buttons, which the index page shares).

// The main camera's near and far planes while the pedia's own camera is in use (Pedia::SetUpPictureCamera).
extern float g_pediaSavedCameraFar;
extern float g_pediaSavedCameraNear;

// Takes the navigation buttons and their click regions off the screen.
void RemoveNavigationButtons();
#ifdef PIRATES_MODERN
// The pad in use hides the navigation buttons; the mouse shows them again (once a frame).
void UpdatePediaNavigationForPad();
#endif
// Deletes every <...> tag from the text.
void RemoveTags(String* text);

#endif
