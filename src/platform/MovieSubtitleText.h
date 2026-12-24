#pragma once

#include "core/Utf8Text.h"

#include <string_view>

// True for the two opening movies whose subtitle overlays under Assets/lang0 are UTF-8.
// The game opens these by basename; path-qualified values are accepted as well.
bool IsOpeningMovieSubtitlePath(const char* moviePath);

// Decode the backslash escapes used by legacy text assets without converting the text
// to the byte-oriented String type. Rejects any result that violates Utf8Text's contract.
bool TryUnescapeMovieSubtitleLine(std::string_view escapedText, Utf8Text& output);
