#ifndef UI_FXPANE_H
#define UI_FXPANE_H

#include <NiColor.h>
#include <NiMaterialProperty.h>
#include <NiPoint3.h>
#include <NiRect.h>
#include <NiTexturingProperty.h>
#include <NiTriStrips.h>

#include "game/GameTypes.h"
#include "ui/FxWidgetBase.h"

// A box around a model's geometry, grown point by point (provisional name; read from FxWidget::GetBounds, its
// only caller outside this unit). Starts as (-9999999 .. 9999999)^3 reversed: m_max at the low end.
class FxBoundingBox {
public:
    FxBoundingBox();
    FxBoundingBox(const NiPoint3& max, const NiPoint3& min) : m_max(max), m_min(min) {
    }

    // Grows the box by the geometry's world-space vertices (particles skipped), and with recurse by its children's.
    void AddObject(NiAVObject* object, bool recurse);

    NiPoint3 m_max;
    NiPoint3 m_min;
};

// A textured quad (the image names the class "FxPane"): a scrollbar's track tiles, a text's background. The quad lies
// in the widget's x / z plane, centred on the widget, which sits at the rectangle's centre.
class FxPane : public FxWidget {
    NiDeclareRTTI;

public:
    // A pane showing the .dds file at its own size, at (x, y, z) with the scale; nothing at all for another file.
    FxPane(const char* name, const char* texturePath, float x, float y, float z, float scale, FxWidget* parent);
    // A pane over rect (interface units) showing the .dds or .tga file (NULL: none), or uv of it (texels. NULL: the
    // whole texture); nothing for another file.
    FxPane(const char* name, const char* texturePath, const NiRect<float>& rect, const NiRect<float>* uv,
           FxWidget* parent);
    virtual ~FxPane();

    // FxWidget's data and a version (1.0), which is not read back.
    virtual void LoadBinary(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    // A pane that is a text's background passes the mouse on to the text.
    virtual bool OnMouse(unsigned int x, unsigned int y, unsigned int flags);
    // Whether (x, y) is on the pane, against its screen position's x and depth (not its height: see NOTES); never
    // for a hidden pane. No caller has been found.
    virtual bool Contains(float x, float y);

    // The texture from the file (NULL: none), the quad over rect around the pane's centre, the colour; the pane is
    // moved to rect's centre at depth 0.1.
    void SetImage(const char* texturePath, const NiRect<float>& rect, const NiRect<float>* uv, NiColorA color);
    // The same with a texture, the pane at depth -1.
    void SetImage(NiTexturePtr texture, const NiRect<float>& rect, const NiRect<float>* uv, NiColorA color);
    // The material's colour and alpha.
    void SetColor(NiColorA color);
    // Reshapes the quad to rect; with recenter the pane moves to rect's centre at depth -0.1 and the quad goes around
    // it. False when nothing changed.
    bool SetRect(const NiRect<float>& rect, bool recenter);

    NiRect<float> m_rect;  // the quad, around the pane's position
    NiTexturingPropertyPtr m_spTexturing;
    NiTexturePtr m_spTexture;
    NiMaterialPropertyPtr m_spMaterial;
    NiTriStripsPtr m_spQuad;
    bool m_shown;  // Contains is false while it is clear
    NiColorA m_color;  // SetColor's

protected:
    FxPane() : FxWidget((const char*)-1, NULL, 0.0f, 0.0f, 0.0f, 1.0f, NULL) {
    }
};
typedef NiPointer<FxPane> FxPanePtr;

// The image has the type record of a "FxScrollableArea" (a widget whose content scrolls and is clipped) and
// FxWidget::Draw and IsInScrollClip test for it, but no vtable, constructor or loader: no object of it is ever made
// (NOTES 2026-11-13). Only what those two read.
class FxScrollableArea : public FxWidget {
    NiDeclareRTTI;

public:
    unsigned char m_unused290[0x2b0 - 0x290];
    // The two widgets of the area itself (its scrollbars, by their use): a hit on them or their children is never
    // clipped. Which is which axis is not known.
    FxWidget* m_scrollbars[2];
    FxWidget* m_content;  // the clip rectangle is relative to its screen position
};

#endif
