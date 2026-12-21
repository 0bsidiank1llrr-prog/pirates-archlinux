#ifndef PLATFORM_BENCHMARK_H
#define PLATFORM_BENCHMARK_H

// The first run's graphics settings (WinMain, when Config.ini was new). Without pixel shader 1.0: the slow machine
// settings (water and object detail 0). Otherwise it times 32 frames of the four governors' studies drawn with the
// town sneak's shaders: one frame per copy added, up to 16 copies, then 16 frames of two passes from a slanting
// view; over five seconds gives the slow machine settings with water detail 1. Shows "Performing profile..." and then
// the time in ms for a frame each.
void BenchmarkSystem();

#endif
