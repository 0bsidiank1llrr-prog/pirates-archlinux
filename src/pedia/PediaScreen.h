#ifndef PEDIA_PEDIASCREEN_H
#define PEDIA_PEDIASCREEN_H

#include "pedia/Pedia.h"

// The index page: its drawing and input (members of Pedia, pedia/Pedia.h), the selection's moves between its links
// by the arrow keys, and PediaPicture::Reset.

// Cuts characters off the text's end until it fits in width with an ellipsis after it (measured at the text size);
// true when it was cut and the ellipsis added.
bool ShortenToWidth(String* text, int width, int size);

#endif
