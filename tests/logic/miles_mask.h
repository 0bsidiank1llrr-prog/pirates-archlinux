// Measurement only (tools/modern/scan.py --extra /FI...): masks the Miles 6.6 3D types that Miles 9.3 lacks, so the
// scan shows what the other files fail on.
#pragma once
#include <mss.h>
typedef HSAMPLE H3DSAMPLE;
typedef void* H3DPOBJECT;
typedef void(AILCALLBACK* AIL3DSAMPLECB)(H3DSAMPLE sample);
#undef YES
#undef NO
