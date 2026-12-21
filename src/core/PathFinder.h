#ifndef CORE_PATHFINDER_H
#define CORE_PATHFINDER_H

#include <stddef.h>

class PathFinder;

enum ePathNodeState {
    PNS_NotReached = -1,
    PNS_Open = 0,
    PNS_Closed = 1,
};

// One cell of the grid.
struct PathNode {
    PathNode()
        : x(-1), y(-1), total(0), cost(0), estimate(0), unused14(0), unused18(0), state(PNS_NotReached), parent(0), next(0) {
    }
    // Back to "not reached"; the position stays.
    void Reset() {
        total = 0;
        cost = 0;
        estimate = 0;
        unused14 = 0;
        unused18 = 0;
        state = PNS_NotReached;
        parent = 0;
        next = 0;
    }

    int x;
    int y;
    int total;     // cost + estimate: the open list is sorted by it
    int cost;      // from the start
    int estimate;  // to the goal
    int unused14;
    int unused18;
    ePathNodeState state;
    PathNode* parent;  // toward the start
    PathNode* next;    // in the open or the closed list
};

// The callbacks get the finder's user data and the finder itself. The step callbacks get (the node stepped from or
// NULL at the start, the node stepped to, an ePathStepEvent); the list callback (the node before it in the open list
// or NULL, the node, an ePathListEvent).
typedef int (*PathCellFn)(int x, int y, void* userData, PathFinder* finder);
typedef int (*PathEstimateFn)(int x0, int y0, int x1, int y1);
typedef int (*PathStepFn)(PathNode* from, PathNode* to, int event, void* userData, PathFinder* finder);

// The step callbacks' event (canStep and stepCost always get PSE_Start).
enum ePathStepEvent {
    PSE_Start = 0,
    PSE_Cheaper = 1,  // an open node got a cheaper path
    PSE_Reached = 2,  // a node reached for the first time
};

// The list callback's event.
enum ePathListEvent {
    PLE_Inserted = 0,  // after `from` in the open list
    PLE_NewHead = 1,
    PLE_Popped = 2,  // off the open list
    PLE_Closed = 3,  // the closed list's new head
};

// An A* search over a grid (the map's routes, ui/MapScreen; the land battle's paths), with optional wrapping at the
// edges. The grid is kept between searches: a search with the same start and options continues the last one.
class PathFinder {
public:
    PathFinder()
        : m_isCellValid(NULL), m_estimate(NULL), m_stepCost(NULL), m_canStep(NULL), m_onStep(NULL), m_onListed(NULL),
          m_userData(NULL), m_open(NULL), m_closed(NULL), m_found(NULL), m_columns(NULL) {
    }
    ~PathFinder() {
        Free();
    }

    void Free();
    void Init(int width, int height, bool wrapX, bool wrapY, PathCellFn isCellValid, PathEstimateFn estimate,
              PathStepFn stepCost, PathStepFn canStep, PathStepFn onStep, PathStepFn onListed, void* userData);
    // Searches from the start to the goal; the found goal node's parents lead back to the start. fourWay: no
    // diagonal steps. With reuse, a search from the same start with the same options goes on from where the last one
    // stopped.
    bool FindPath(int startX, int startY, int goalX, int goalY, bool fourWay, int searchTag, bool reuse);

    PathCellFn m_isCellValid;
    PathEstimateFn m_estimate;
    PathStepFn m_stepCost;
    PathStepFn m_canStep;
    PathStepFn m_onStep;
    PathStepFn m_onListed;
    void* m_userData;
    int m_width;
    int m_height;
    int m_startX;
    int m_startY;
    int m_goalX;
    int m_goalY;
    int m_searchTag;  // the caller's: a search with another tag starts afresh (every caller passes 0)
    bool m_wrapX;
    bool m_wrapY;
    bool m_fourWay;
    bool m_forceRestart;  // cleared by every new search and set by nothing
    PathNode* m_open;
    PathNode* m_closed;
    PathNode* m_found;  // the node the search stopped at (the goal once found)
    PathNode** m_columns;  // [width][height]

private:
    // Lists the neighbours of the node.
    void ExpandNode(PathNode* node);
    void TryStep(PathNode* from, PathNode* to);
    // Into the open list, sorted by total.
    void AddToOpenList(PathNode* node);
};
typedef char _check_size_PathFinder[sizeof(void*) != 4 || sizeof(PathFinder) == 0x4c ? 1 : -1];

#endif
