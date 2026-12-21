#ifndef UI_PADLEGEND_H
#define UI_PADLEGEND_H

#ifdef PIRATES_MODERN

// The legend bar (docs/features/gamepad.md D37): what the pad's buttons do on the screen shown, "<A> Select  <B> Back",
// along the bottom of the 4:3 interface while the pad is the device in use, as the Xbox's screens had. A screen
// declares its legend with a PadLegendScope for as long as it runs; the innermost scope's legend is drawn, every
// frame, by RenderFrame. The text is the game's markup with the pad's button tags (ui/PadGlyphs.h).
class PadLegendScope {
public:
    explicit PadLegendScope(const char* legend);
    ~PadLegendScope();
    // Changes this scope's legend (a screen whose buttons change with its state); NULL or "" shows none.
    void Set(const char* legend);

private:
    PadLegendScope(const PadLegendScope&);
    PadLegendScope& operator=(const PadLegendScope&);
    int m_depth;
};

// No legend is drawn while one is alive: a snapshot of the screen (render/InterfaceTexture.cpp's "SNAP" pictures)
// is the screen behind a message box, which draws its own legend.
class PadLegendHidden {
public:
    PadLegendHidden();
    ~PadLegendHidden();
};

// The innermost legend, unless the pad is not the device in use or the screen has none; RenderFrame's.
void DrawPadLegend();
// Whether a legend is up: screens that draw their own text where the bar goes move it.
bool IsPadLegendShown();

#endif

#endif
