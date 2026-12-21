#include "core/MathUtil.h"

#include "game/GameGlobals.h"

// How near to zero the segment tests' cross products and lengths count as zero.
static const float SEGMENT_TOLERANCE = 0.005f;

static inline bool IsNearZero(float value) {
    return value - SEGMENT_TOLERANCE < 0.0f && value + SEGMENT_TOLERANCE > 0.0f;
}

bool IntersectSegments2D(NiPoint2 aStart, NiPoint2 aEnd, NiPoint2 bStart, NiPoint2 bEnd, NiPoint2* hit) {
    float ax = aEnd.x - aStart.x;
    float by = bEnd.y - bStart.y;
    float ay = aEnd.y - aStart.y;
    float bx = bEnd.x - bStart.x;
    float denominator = by * ax - bx * ay;
    float numeratorA = (aStart.y - bStart.y) * bx - (aStart.x - bStart.x) * by;
    float numeratorB = (aStart.y - bStart.y) * ax - (aStart.x - bStart.x) * ay;
    if (!IsNearZero(denominator)) {
        float inverse = 1.0f / denominator;
        float ta = inverse * numeratorA;
        if (!(ta < 0.0f) && !(ta > 1.0f)) {
            float tb = inverse * numeratorB;
            if (!(tb < 0.0f) && !(tb > 1.0f)) {
                hit->x = ta * ax + aStart.x;
                hit->y = ta * ay + aStart.y;
                return true;
            }
        }
    }
    if (IsNearZero(denominator) && IsNearZero(numeratorA) && IsNearZero(numeratorB)) {
        // On one line: whether an end of the first segment lies on the second.
        float inverseX = 1.0f / bx;
        float inverseY = 1.0f / by;
        float along = aEnd.x * inverseX;
        float alongY = inverseY * aEnd.y;
        if (along - SEGMENT_TOLERANCE < alongY && alongY < along + SEGMENT_TOLERANCE && !(along < 0.0f) &&
            !(along > 1.0f)) {
            *hit = aEnd;
            return true;
        }
        along = inverseX * aStart.x;
        alongY = inverseY * aStart.y;
        if (along - SEGMENT_TOLERANCE < alongY && alongY < along + SEGMENT_TOLERANCE && !(along < 0.0f) &&
            !(along > 1.0f)) {
            *hit = aStart;
            return false;
        }
    }
    return false;
}

float DistanceToSegment2D(NiPoint2 point, NiPoint2 start, NiPoint2 end) {
    NiPoint2 direction = end - start;
    float length = sqrtf(direction.y * direction.y + direction.x * direction.x);
    if (IsNearZero(length)) {
#ifdef PIRATES_MODERN
        // Gameplay fix: for a segment of no length the original says 0, as if every point were on it; the fix gives
        // the distance to it.
        if (IsFixEnabled(FIX_SurfDistance)) {
            NiPoint2 offset = start - point;
            return sqrtf(offset.y * offset.y + offset.x * offset.x);
        }
        return 0.0f;
#else
        return 0.0f;
#endif
    }
#ifdef PIRATES_MODERN
    // Gameplay fix: where the point projects onto the segment, 0 at start and 1 at end. The original's product mixes
    // up the coordinates ((point.y - start.x) * start.y * end.y for the y term) and is not divided by the length
    // squared.
    float along = IsFixEnabled(FIX_SurfDistance)
                      ? ((point.x - start.x) * direction.x + (point.y - start.y) * direction.y) / (length * length)
                      : start.y * end.y * (point.y - start.x) + (end.x - start.x) * (point.x - start.x);
#else
    float along = start.y * end.y * (point.y - start.x) + (end.x - start.x) * (point.x - start.x);
#endif
    NiPoint2 nearest;
    if (along > 1.0f) {
        nearest = end;
    } else if (along < 0.0f) {
        nearest = start;
    } else {
        nearest = start + along * direction;
    }
    NiPoint2 offset = nearest - point;
    return sqrtf(offset.y * offset.y + offset.x * offset.x);
}
