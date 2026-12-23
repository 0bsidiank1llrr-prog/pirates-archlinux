#ifndef RENDER_CAMERAORBIT_H
#define RENDER_CAMERAORBIT_H

// Places the camera at distance from a target point, swung round by heading and tilted by pitch from the vertical
// (heading units), then PlaceCamera with the camera's angles (heading, pitch, roll) and field of view.
void OrbitCamera(int targetX, int targetY, int targetZ, int heading, int pitch, int distance, int roll, int fov);
#ifdef PIRATES_MODERN
// OrbitCamera in fractions of a unit (PlaceCameraF): a camera that follows what moves less than a unit a frame.
void OrbitCameraF(float targetX, float targetY, float targetZ, int heading, int pitch, float distance, int roll,
                  int fov);
#endif
// The same through PlaceCameraTenths.
void OrbitCameraAlt(int targetX, int targetY, int targetZ, int heading, int pitch, int distance, int roll, int fov);

// One step of turning from current toward target at a rate that speeds up by acceleration, up to maxRate, and slows
// down in time not to overshoot; a difference below deadZone is no turn. Returns the new rate (signed), which the
// caller adds to current. Works on headings or on any other quantity.
int StepTurnRate(int current, int target, int rate, int acceleration, int maxRate, int deadZone);

#ifdef PIRATES_MODERN
// StepTurnRate over a frame that lasts `ticks` of the caller's nominal tick (fractional; 1 is the original's step):
// the rate speeds up or slows down by acceleration per tick, so by acceleration * ticks over the frame, and the
// caller moves by the returned rate * ticks. Kept in double so that short frames lose nothing to truncation; at
// ticks == 1 with whole numbers it is StepTurnRate. The difference is taken as current - target would wrap for
// headings (callers pass the wrapped difference through target = current + difference).
double StepTurnRateFrame(double current, double target, double rate, double acceleration, double maxRate,
                         double deadZone, double ticks);
#endif

#endif
