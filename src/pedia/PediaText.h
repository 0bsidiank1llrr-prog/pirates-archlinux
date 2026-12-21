#ifndef PEDIA_PEDIATEXT_H
#define PEDIA_PEDIATEXT_H

#include "pedia/Pedia.h"

// The article page: Pedia::RunArticle and its loop (open, draw, input, close), and the drawing of the article's
// tagged text (ePediaTag). The layout of the page is pedia/PediaPages'.

// The kind of a tag's text (ePediaTag), from its first letter.
int GetTagKind(String tag);
// A tag that closes the last one opened ("/...").
bool IsClosingTag(String tag);
// A colour tag's colour into *colour.
void ParseColour(String tag, unsigned int* colour);
// A link tag's title into *title.
void ParseLink(String tag, String* title);

#endif
