#include "render/CameraOrbit.h"

#include <limits.h>
#include <math.h>
#include <stdlib.h>

#include "core/Angles.h"
#include "game/ShipSpawn.h"
#include "render/SceneLighting.h"
#include "render/Sky.h"

void OrbitCamera(int targetX, int targetY, int targetZ, int heading, int pitch, int distance, int roll, int fov)
{
    int reach = SafeGetAxisAlignedDistance(pitch + ANGLE_QUARTER_TURN, distance);
    int z = SafeGetAxisAlignedDistance(pitch, distance) + targetZ;
    int y = targetY - SafeGetAxisAlignedDistance(heading + ANGLE_QUARTER_TURN, reach);
    int x = targetX - SafeGetAxisAlignedDistance(heading, reach);
    PlaceCamera(x, y, z, heading, pitch, roll, fov);
}

#ifdef PIRATES_MODERN
void OrbitCameraF(float targetX, float targetY, float targetZ, int heading, int pitch, float distance, int roll,
                  int fov)
{
    // As OrbitCamera, SafeGetAxisAlignedDistance(h, d) being d * sin(h), without rounding to whole units.
    const double toRadians = 6.283185307179586 / 4294967296.0;
    double reach = distance * sin((double)(int)(pitch + ANGLE_QUARTER_TURN) * toRadians);
    double z = distance * sin((double)pitch * toRadians) + targetZ;
    double y = targetY - reach * sin((double)(int)(heading + ANGLE_QUARTER_TURN) * toRadians);
    double x = targetX - reach * sin((double)heading * toRadians);
    PlaceCameraF((float)x, (float)y, (float)z, heading, pitch, roll, fov);
}
#endif

void OrbitCameraAlt(int targetX, int targetY, int targetZ, int heading, int pitch, int distance, int roll, int fov)
{
    int reach = SafeGetAxisAlignedDistance(pitch + ANGLE_QUARTER_TURN, distance);
    int z = SafeGetAxisAlignedDistance(pitch, distance) + targetZ;
    int y = targetY - SafeGetAxisAlignedDistance(heading + ANGLE_QUARTER_TURN, reach);
    int x = targetX - SafeGetAxisAlignedDistance(heading, reach);
    PlaceCameraTenths(x, y, z, heading, pitch, roll, fov);
}

int StepTurnRate(int current, int target, int rate, int acceleration, int maxRate, int deadZone)
{
    int difference = target - current;
    int remaining = abs(difference);
    if (difference == INT_MIN) {
        remaining = INT_MAX;
    }
    if (remaining < deadZone) {
        remaining = 0;
    }
    int speed = abs(rate);
    int faster = speed + acceleration;
    // Speed up while the turn left is longer than it takes to slow down again.
    if (faster / acceleration * faster < remaining) {
        if (faster < 0) {
            faster = 0;
        }
        if (faster > maxRate) {
            faster = maxRate;
        }
        speed = faster;
    } else {
        speed -= acceleration;
        if (speed < 0) {
            speed = 0;
        }
        if (speed > maxRate) {
            speed = maxRate;
        }
    }
    return Sign(difference) * speed;
}

#ifdef PIRATES_MODERN
double StepTurnRateFrame(double current, double target, double rate, double acceleration, double maxRate,
                         double deadZone, double ticks)
{
    double difference = target - current;
    double remaining = difference < 0.0 ? -difference : difference;
    if (remaining < deadZone) {
        remaining = 0.0;
    }
    double speed = rate < 0.0 ? -rate : rate;
    double change = acceleration * ticks;
    double faster = speed + change;
    // As StepTurnRate: speed up while the turn left is longer than it takes to slow down again (faster / acceleration
    // steps of about faster each).
    if (acceleration > 0.0 && faster / acceleration * faster < remaining) {
        speed = faster > maxRate ? maxRate : faster;
    } else {
        speed -= change;
        if (speed < 0.0) {
            speed = 0.0;
        }
        if (speed > maxRate) {
            speed = maxRate;
        }
    }
    return difference > 0.0 ? speed : difference < 0.0 ? -speed : 0.0;
}
#endif
