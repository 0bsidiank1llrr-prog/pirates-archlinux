#ifndef CORE_TEXTWRAP_H
#define CORE_TEXTWRAP_H

class FFont;

// Wrapping and shortening the text in g_strBuffer, in place. Widths are in characters unless named otherwise.

// Wraps the text at width; with indent, the lines after the first are wrapped at width - indent and indented by
// that many spaces. Underscores become spaces. A part starting with a line break and a space is kept as it is, after
// the wrapped text. Returns the number of lines (0 for no text).
int WordWrap(int width, int indent);
// Keeps the first line of the text wrapped at width, ending it with an ellipsis; true when text was cut.
bool TruncateTextToLine(int width);
// WordWrap at width, widened two characters at a time while the text takes more than three lines and is narrower
// than 7/8 of the screen. Returns the number of lines.
int WordWrapToThreeLines(int width);
// TruncateTextToLine, then shortens the text from the end, with an ellipsis, until it is at most maxWidth wide in
// the font (NULL: the default font), in interface units; true when text was cut.
bool TruncateTextToWidth(int maxWidth, FFont* font);

#endif
