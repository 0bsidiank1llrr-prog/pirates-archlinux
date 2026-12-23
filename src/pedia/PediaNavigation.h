#ifndef PEDIA_PEDIANAVIGATION_H
#define PEDIA_PEDIANAVIGATION_H

#include "pedia/Pedia.h"

// Moving between the pedia's pages: the history (Back / Forward), the next and previous article or index page
// (Right / Left), the article's scrolling by the mouse wheel, and the label of the navigation button under the mouse.
// Members of Pedia (pedia/Pedia.h).

// A title the index lists: not empty and not ending in PEDIA_TITLE_MARK.
bool IsListedTitle(String title);

#endif
