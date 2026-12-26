#include <cstdarg>

#include "core/Remarks.h"
#include "game/CityQueries.h"
#include "game/GameGlobals.h"
#include "game/ShipSpawn.h"

// The focused helper target links real Missions.cpp/EventLog.cpp but does not
// construct ships or query the world for the selected no-spawn fixtures.
int GetClosestCityEx(int, int, int, int, int, int) {
    return -1;
}

void GetShipName(int) {
    // The MedicineMan and HealthySugarCrop fixtures do not request ship names.
}

int SpawnDeliveryMission(int, int, eShipType, eNation, eMissionType) {
    // The exercised MedicineMan branch does not launch a delivery ship.
    return -1;
}

void OutputRemarkStringF(const char*, ...) {
    // Diagnostics are asserted through output/state rather than a debugger sink.
}
