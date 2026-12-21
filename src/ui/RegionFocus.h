#ifndef UI_REGIONFOCUS_H
#define UI_REGIONFOCUS_H

#ifdef PIRATES_MODERN
// A focus over a screen's click regions (input/Input.h), for the screens whose only way in is the mouse (the career
// page, the Hall of Champions, the world map's buttons): the arrow keys (the pad's d-pad and left stick) move it to
// the nearest region that way, and Enter (the pad's A) clicks the region it is on. It stands in for the mouse's hover
// while it is shown: while the pad is the device in use, or after an arrow key moved it, until the mouse moves.
// One object per showing of the screen; each frame, after the frame's regions are added, Hover() and then Filter()
// with the frame's input.
// The pad goes where it points (D44): the id of the click region nearest the one with fromId in the arrow key's
// direction (INPUT_KEY_VIRTUAL + VK_LEFT, ...), among those allowed (NULL: any) takes; -1 for none that way or an
// input that is not an arrow. For the screens that keep their own selection over things laid out in the picture
// (the captains' tables, the tavern's people).
int FindRegionToward(int fromId, int arrowKey, bool (*allowed)(int id));

class RegionFocus {
public:
    // Only the regions with ids in [firstId, endId) take the focus.
    RegionFocus(int firstId = 0, int endId = 0x7fff)
        : m_firstId(firstId), m_endId(endId), m_id(-1), m_x(-1), m_y(-1), m_cursorX(-1), m_cursorY(-1),
          m_bArrowShown(false) {}
    // The region the screen draws as hovered: the focused one while the focus is shown, else the one under the
    // cursor (-1 for none). Keeps the focus on a region of this frame: one that went is replaced by the one nearest
    // to where it was, none by the first one added.
    int Hover();
    // The frame's input: an arrow key that moves the focus becomes 0 (one at the edge, with no region that way, too);
    // Enter becomes INPUT_KEY_REGION + the focused region while the focus is shown; the rest comes back as it is.
    int Filter(int input);
    bool IsShown();
    int GetId() const { return m_id; }
    // Puts the focus on a region (the screen's own default); -1 lets Hover() pick.
    void SetId(int id) { m_id = id; m_x = -1; }

private:
    int FindRegion(int id) const;
    bool Takes(int id) const { return id >= m_firstId && id < m_endId; }

    int m_firstId;
    int m_endId;
    int m_id;
    int m_x;  // the focused region's centre when it was last seen (interface units)
    int m_y;
    int m_cursorX;  // the cursor when an arrow key last moved the focus
    int m_cursorY;
    bool m_bArrowShown;
};
#endif

#endif
