#ifndef UI_FXTEXT_H
#define UI_FXTEXT_H

#include <NiColor.h>

#include "core/String.h"
#include "ui/FxWidgetBase.h"

class FFontText;
class FxPane;

// A text label (the image names the class "FxText"): 0x2a0 bytes; the text drawn in an FFont, its node a child of
// the widget. Its loader sets m_text to the empty string.
class FxText : public FxWidget {
    NiDeclareRTTI;

public:
    // fontPath: the .fnt the font was loaded from (the first loaded font with that file is used).
    FxText(const char* text, const char* name, const char* fontPath, int flags, float x, float y, float z, float scale,
           bool passThrough, FxWidget* parent);
    virtual ~FxText();

    static NiObject* CreateObject();
    // The widget, then the font's file name, the text and the flags; the text is made again on load, not saved as a
    // child.
    virtual void LoadBinary(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    // Attaches the text made by LoadBinary.
    virtual void PostLinkObject(NiStream& stream);
    // A label of its parent (the parent's m_label) gives the mouse to the parent.
    virtual bool OnMouse(unsigned int x, unsigned int y, unsigned int flags);
    virtual void SetMouseOver(bool over);

    // Slot 50: replaces the text when it differs.
    virtual void SetText(const char* text);
    // Slot 51: the text node's scale (its absolute value).
    virtual void SetTextScale(float scale);
    // Slot 52: a background pane in the colour, made the first time and fitted to the text's extent and alignment.
    virtual void SetBackground(NiColorA color);

    // The text's colour.
    void SetColor(NiColorA color);
    // Appends one byte, not a Unicode scalar; provide complete UTF-8 strings through SetText.
    void AppendChar(char c, NiColorA color);
    // The width of the text's first count characters (all of it for FXT_WHOLE_TEXT; 0 when there is no text), in
    // the font's pixels.
    enum {
        FXT_WHOLE_TEXT = -1,
    };
    float GetTextWidth(int count);

    FFontText* m_pText;  // the drawn text; its node is attached to the widget
    int m_flags;         // the text's eFontTextFlags (CreateFontText)
    String m_text;
    FxPane* m_pBackground;  // a pane under the text that passes the mouse on to it (FxPane::OnMouse)

protected:
    FxText() : FxWidget((const char*)-1, NULL, 0.0f, 0.0f, 0.0f, 1.0f, NULL) {
    }
};
typedef NiPointer<FxText> FxTextPtr;

#endif
