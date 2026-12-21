#include "ui/RegionFocus.h"

#ifdef PIRATES_MODERN
#include <stdlib.h>

#include "input/Input.h"
#include "platform/Gamepad.h"

// A region off the line of the move counts this many times its distance across the move.
static const int s_regionFocusAcrossWeight = 2;

// The index of the region nearest region index from in the direction (dx, dy), among the ids in [firstId, endId) that
// allowed (NULL: any) takes; -1 for none that way.
static int FindRegionIndexToward(int from, int dx, int dy, int firstId, int endId, bool (*allowed)(int id)) {
    int x = (g_clickRegionX0[from] + g_clickRegionX1[from]) / 2;
    int y = (g_clickRegionY0[from] + g_clickRegionY1[from]) / 2;
    int best = -1;
    long bestScore = 0;
    for (int i = 0; i < g_clickRegionCount; i++) {
        int id = g_clickRegionIds[i];
        if (i == from || id == g_clickRegionIds[from] || id < firstId || id >= endId
            || (allowed != NULL && !allowed(id))) {
            continue;
        }
        long rx = (g_clickRegionX0[i] + g_clickRegionX1[i]) / 2 - x;
        long ry = (g_clickRegionY0[i] + g_clickRegionY1[i]) / 2 - y;
        long along = rx * dx + ry * dy;
        if (along <= 0) {
            continue;
        }
        long score = along + labs(rx * dy + ry * dx) * s_regionFocusAcrossWeight;
        if (best == -1 || score < bestScore) {
            best = i;
            bestScore = score;
        }
    }
    return best;
}

int FindRegionToward(int fromId, int arrowKey, bool (*allowed)(int id)) {
    int dx = arrowKey == INPUT_KEY_VIRTUAL + VK_LEFT ? -1 : arrowKey == INPUT_KEY_VIRTUAL + VK_RIGHT ? 1 : 0;
    int dy = arrowKey == INPUT_KEY_VIRTUAL + VK_UP ? -1 : arrowKey == INPUT_KEY_VIRTUAL + VK_DOWN ? 1 : 0;
    if (dx == 0 && dy == 0) {
        return -1;
    }
    for (int i = 0; i < g_clickRegionCount; i++) {
        if (g_clickRegionIds[i] == fromId) {
            int best = FindRegionIndexToward(i, dx, dy, 0, 0x7fff, allowed);
            return best != -1 ? g_clickRegionIds[best] : -1;
        }
    }
    return -1;
}

int RegionFocus::FindRegion(int id) const {
    for (int i = 0; i < g_clickRegionCount; i++) {
        if (g_clickRegionIds[i] == id) {
            return i;
        }
    }
    return -1;
}

bool RegionFocus::IsShown() {
    if (m_bArrowShown && (g_cursorX != m_cursorX || g_cursorY != m_cursorY)) {
        m_bArrowShown = false;
    }
    return m_bArrowShown || IsLastInputGamepad();
}

int RegionFocus::Hover() {
    int index = m_id != -1 ? FindRegion(m_id) : -1;
    if (index == -1) {
        // The nearest to where the focus was, or the first.
        long best = -1;
        for (int i = 0; i < g_clickRegionCount; i++) {
            if (!Takes(g_clickRegionIds[i])) {
                continue;
            }
            if (m_x == -1) {
                index = i;
                break;
            }
            long dx = (g_clickRegionX0[i] + g_clickRegionX1[i]) / 2 - m_x;
            long dy = (g_clickRegionY0[i] + g_clickRegionY1[i]) / 2 - m_y;
            long distance = dx * dx + dy * dy;
            if (best == -1 || distance < best) {
                best = distance;
                index = i;
            }
        }
        m_id = index != -1 ? g_clickRegionIds[index] : -1;
    }
    if (index != -1) {
        m_x = (g_clickRegionX0[index] + g_clickRegionX1[index]) / 2;
        m_y = (g_clickRegionY0[index] + g_clickRegionY1[index]) / 2;
    }
    if (IsShown()) {
        return m_id;
    }
    return HitTestClickRegions(g_cursorX, g_cursorY);
}

int RegionFocus::Filter(int input) {
    int dx = 0;
    int dy = 0;
    switch (input) {
    case INPUT_KEY_VIRTUAL + VK_LEFT:
        dx = -1;
        break;
    case INPUT_KEY_VIRTUAL + VK_RIGHT:
        dx = 1;
        break;
    case INPUT_KEY_VIRTUAL + VK_UP:
        dy = -1;
        break;
    case INPUT_KEY_VIRTUAL + VK_DOWN:
        dy = 1;
        break;
    case '\r':
        if (m_id != -1 && IsShown() && FindRegion(m_id) != -1) {
            return INPUT_KEY_REGION + m_id;
        }
        return input;
    default:
        return input;
    }
    int from = m_id != -1 ? FindRegion(m_id) : -1;
    if (from == -1) {
        return input;
    }
    // The first arrow while the focus is hidden only shows it where it is.
    bool shown = IsShown();
    m_bArrowShown = true;
    m_cursorX = g_cursorX;
    m_cursorY = g_cursorY;
    if (!shown) {
        return 0;
    }
    int best = FindRegionIndexToward(from, dx, dy, m_firstId, m_endId, NULL);
    if (best != -1) {
        m_id = g_clickRegionIds[best];
        m_x = (g_clickRegionX0[best] + g_clickRegionX1[best]) / 2;
        m_y = (g_clickRegionY0[best] + g_clickRegionY1[best]) / 2;
    }
    return 0;
}
#endif
