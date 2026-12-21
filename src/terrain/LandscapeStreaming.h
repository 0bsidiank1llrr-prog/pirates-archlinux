#ifndef TERRAIN_LANDSCAPESTREAMING_H
#define TERRAIN_LANDSCAPESTREAMING_H

// The stream controller's own records. The class itself (FLandscapeStreamController) is in
// terrain/LandscapeTypes.h, which the terrain lane shares.

#include <NiTPointerList.h>
#include <NiTPointerMap.h>

#include "terrain/LandscapeTypes.h"

// A cell of a landscape, as the queues between the thread and the foreground carry it. The pool keeps them;
// m_bInUse is cleared when the cell has left every queue.
struct StreamedCell {
    StreamedCell() {
        m_bInUse = true;
        m_pLandscape = NULL;
        m_pCell = NULL;
    }

    FLandscapeCell* m_pCell;
    FLandscape* m_pLandscape;
    bool m_bInUse;
};

// What the thread knows of one landscape's cells: those asked for and not loaded yet, every cell asked for (NULL
// until loaded), by key (column << 16 | row), and the landscape's background loader context, whose mutex guards
// all of it.
struct CellLoadContext {
    static unsigned int MakeKey(unsigned short column, unsigned short row) {
        return column << 16 | row;
    }

    NiTPointerList<unsigned int> m_requested;
    NiTPointerMap<unsigned int, FLandscapeCell*> m_cells;
    BackgroundContext* m_pContext;
};

#endif
