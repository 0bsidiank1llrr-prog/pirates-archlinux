#ifndef CORE_ANGLES_H
#define CORE_ANGLES_H

#include <NiMatrix3.h>

// The game's angles are headings: a full turn is 2^32 (an int that wraps), 0 points along +y, a quarter turn along
// +x. Distances in the sine helpers are game units.
const int ANGLE_EIGHTH_TURN = 0x20000000;
const int ANGLE_QUARTER_TURN = 0x40000000;
const int ANGLE_HALF_TURN = (int)0x80000000;
const int ANGLE_THREE_QUARTER_TURN = (int)0xc0000000;
static const double ANGLE_UNITS_PER_DEGREE = 4294967296.0 / 360.0;
static const double ANGLE_UNITS_TO_RADIANS = 2.0 * 3.14159265358979323846 / 4294967296.0;
// An angle of whole degrees under 180, as the game's constants have it (truncated: ANGLE_DEGREES(10) == 0x71c71c7).
#define ANGLE_DEGREES(degrees) ((int)((degrees) * (4294967296.0 / 360.0)))

// eDirection's heading: eight directions to a turn, DIR_N (0) at heading 0.
__forceinline int DirectionToHeading(int direction) {
    return direction << 29;
}

// Fills g_sinTable: 65535 * sin of 256 steps from 0 to a quarter turn.
void CreateSinTable();
// distance * sin(heading) from g_sinTable, interpolated; the heading's top bit negates it. Exact for distances below
// 0xffff; above it the distance loses 8 (below 0xffffff) or 16 bits first.
int GetAxisAlignedDistance(unsigned int heading, int distance);
// GetAxisAlignedDistance for any distance and heading: the heading folded into the first quarter turn, the distance
// halved until it is at most 32000 and the result doubled as often.
int SafeGetAxisAlignedDistance(int heading, int distance);
// The heading of the vector (x, y); an approximation of atan2 good to about a degree.
int GetHeadingFromVector(int x, int y);
// The eighth of a turn (0..7, counted as headings are: 0 is +y, 2 is +x) nearest the vector (x, y).
int GetDirectionFromVector(int x, int y);

// The rotation by three angles (radians), one about each axis.
NiMatrix3 MakeEulerRotation(float angle0, float angle1, float angle2);

// A heading in degrees, for DrawHudModel's rotation.
inline float HeadingToDegrees(int heading) {
    return (float)(heading * (360.0 / 4294967296.0));
}

// A heading in radians, for MakeEulerRotation.
inline float HeadingToRadians(int heading) {
    return (float)(heading * (6.283185307179586 / 4294967296.0));
}

#endif
