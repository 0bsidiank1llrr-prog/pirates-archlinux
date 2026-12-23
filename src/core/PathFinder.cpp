#include "core/PathFinder.h"

// The neighbours: the four sides first, then the diagonals.
static const int s_pathStepX[8] = {-1, 0, 1, 0, -1, -1, 1, 1};
static const int s_pathStepY[8] = {0, -1, 0, 1, 1, -1, -1, 1};

void PathFinder::Free() {
    if (m_columns != NULL) {
        for (int i = 0; i < m_width; i++) {
            if (m_columns[i] != NULL) {
                delete[] m_columns[i];
                m_columns[i] = NULL;
            }
        }
        if (m_columns != NULL) {
            delete[] m_columns;
            m_columns = NULL;
        }
    }
}

void PathFinder::Init(int width, int height, bool wrapX, bool wrapY, PathCellFn isCellValid, PathEstimateFn estimate,
                      PathStepFn stepCost, PathStepFn canStep, PathStepFn onStep, PathStepFn onListed, void* userData) {
    Free();
    m_isCellValid = isCellValid;
    m_estimate = estimate;
    m_canStep = canStep;
    m_onStep = onStep;
    m_stepCost = stepCost;
    m_userData = userData;
    m_height = height;
    m_onListed = onListed;
    m_startX = -1;
    m_startY = -1;
    m_goalX = -1;
    m_goalY = -1;
    m_width = width;
    m_searchTag = 0;
    m_wrapX = wrapX;
    m_wrapY = wrapY;
    m_fourWay = false;
    m_forceRestart = false;
    m_open = NULL;
    m_closed = NULL;
    m_found = NULL;
    m_columns = new PathNode*[width];
    for (int i = 0; i < m_width; i++) {
        m_columns[i] = new PathNode[m_height];
        for (int j = 0; j < m_height; j++) {
            m_columns[i][j].x = i;
            m_columns[i][j].y = j;
        }
    }
}

bool PathFinder::FindPath(int startX, int startY, int goalX, int goalY, bool fourWay, int searchTag, bool reuse) {
    if (startX < 0 || startX >= m_width || startY < 0 || startY >= m_height) {
        return false;
    }
    if (m_isCellValid != NULL && !m_isCellValid(goalX, goalY, m_userData, this)) {
        return false;
    }
    m_goalX = goalX;
    m_goalY = goalY;
    if (!reuse || m_forceRestart || m_startX != startX || m_startY != startY || m_fourWay != fourWay || m_searchTag != searchTag) {
        while (m_open != NULL) {
            PathNode* next = m_open->next;
            m_open->Reset();
            m_open = next;
        }
        while (m_closed != NULL) {
            PathNode* next = m_closed->next;
            m_closed->Reset();
            m_closed = next;
        }
        m_fourWay = fourWay;
        m_searchTag = searchTag;
        m_startY = startY;
        m_found = NULL;
        m_startX = startX;
        m_forceRestart = false;
        PathNode* start = &m_columns[startX][startY];
        start->cost = 0;
        if (m_estimate == NULL) {
            start->estimate = 0;
        } else {
            start->estimate = m_estimate(m_startX, m_startY, m_goalX, m_goalY);
        }
        start->total = start->cost + start->estimate;
        m_open = start;
        if (m_onListed != NULL) {
            m_onListed(NULL, start, PLE_NewHead, m_userData, this);
        }
        if (m_onStep != NULL) {
            m_onStep(NULL, start, PSE_Start, m_userData, this);
        }
    }
    if (m_goalX >= 0 && m_goalX < m_width && m_goalY >= 0 && m_goalY < m_height) {
        PathNode* goal = &m_columns[m_goalX][m_goalY];
        if (goal->state == PNS_Closed) {
            m_found = goal;
            return true;
        }
    }
    for (;;) {
        PathNode* node = m_open;
        if (node != NULL) {
            PathNode* closed = m_closed;
            m_open = node->next;
            if (m_onListed != NULL) {
                m_onListed(NULL, node, PLE_Popped, m_userData, this);
            }
            node->state = PNS_Closed;
            m_closed = node;
            node->next = closed;
            if (m_onListed != NULL) {
                m_onListed(NULL, m_closed, PLE_Closed, m_userData, this);
            }
        }
        m_found = node;
        if (node == NULL) {
            return false;
        }
        ExpandNode(node);
        if (m_goalX == m_found->x && m_goalY == m_found->y) {
            return true;
        }
    }
}

void PathFinder::ExpandNode(PathNode* node) {
    int directions = m_fourWay ? 4 : 8;
    for (int i = 0; i < directions; i++) {
        int x = s_pathStepX[i] + node->x;
        if (m_wrapX) {
            if (x < 0) {
                x = x % m_width + m_width;
            } else if (x >= m_width) {
                x = x % m_width;
            }
        }
        int y = s_pathStepY[i] + node->y;
        if (m_wrapY) {
            if (y < 0) {
                y = y % m_height + m_height;
            } else if (y >= m_height) {
                y = y % m_height;
            }
        }
        if (x >= 0 && x < m_width && y >= 0 && y < m_height) {
            PathNode* to = &m_columns[x][y];
            if (m_canStep == NULL || m_canStep(node, to, PSE_Start, m_userData, this)) {
                TryStep(node, to);
            }
        }
    }
}

// An open node whose cost drops keeps its place in the open list.
void PathFinder::TryStep(PathNode* from, PathNode* to) {
    int toX = to->x;
    int toY = to->y;
    int step;
    if (m_stepCost != NULL) {
        step = m_stepCost(from, to, PSE_Start, m_userData, this);
    } else {
        step = 1;
    }
    int cost = from->cost + step;
    if (to->state == PNS_Open) {
        if (cost < to->cost) {
            to->parent = from;
            to->cost = cost;
            to->total = to->estimate + cost;
            if (m_onStep != NULL) {
                m_onStep(from, to, PSE_Cheaper, m_userData, this);
            }
        }
    } else if (to->state == PNS_NotReached) {
        to->parent = from;
        to->cost = cost;
        if (m_estimate == NULL) {
            to->estimate = 0;
        } else {
            to->estimate = m_estimate(m_goalX, m_goalY, toX, toY);
        }
        to->total = to->estimate + to->cost;
        AddToOpenList(to);
        if (m_onStep != NULL) {
            m_onStep(from, to, PSE_Reached, m_userData, this);
        }
    }
}

void PathFinder::AddToOpenList(PathNode* node) {
    node->state = PNS_Open;
    PathNode* head = m_open;
    if (head == NULL) {
        m_open = node;
        node->next = head;
        if (m_onListed != NULL) {
            m_onListed(head, node, PLE_NewHead, m_userData, this);
        }
        return;
    }
    PathNode* prev = NULL;
    PathNode* cur = head;
    while (node->total > cur->total) {
        prev = cur;
        cur = cur->next;
        if (cur == NULL) {
            prev->next = node;
            if (m_onListed != NULL) {
                m_onListed(prev, node, PLE_Inserted, m_userData, this);
            }
            return;
        }
    }
    if (prev != NULL) {
        prev->next = node;
        node->next = cur;
        if (m_onListed != NULL) {
            m_onListed(prev, node, PLE_Inserted, m_userData, this);
        }
        return;
    }
    node->next = head;
    m_open = node;
    if (m_onListed != NULL) {
        m_onListed(node->next, node, PLE_NewHead, m_userData, this);
    }
}
