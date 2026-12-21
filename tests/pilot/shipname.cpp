// Second pilot (tools/gate/tucheck.py), not part of the reconstruction: a function the original passes its argument
// to in a register (eax) and that calls another such function, so the single-file compile cannot be identical.
#include <stdlib.h>

#include "idb_globals.h"

string** string_set(string** dest, const char* value);

static stringp* ShipNameEntry(int shipIndex, int nation, int nameIndex) {
    return &g_shipNames[(g_shipTypes[g_ships[shipIndex].type].type + nation * 3) * 64 + nameIndex];
}

static void SetTmpShipName(const stringp* name) {
    string_set(&g_sTmpShipName.pssStr, (const char*)name->pssStr);
    g_sTmpShipName.field_0 = name->field_0;
    g_sTmpShipName.field_4 = name->field_4;
}

void GetShipName(int shipIndex) {
    if (g_ships[shipIndex].type == -1) {
        return;
    }
    if (shipIndex < 8) {
        SetTmpShipName(&(&g_playerShipNames)[shipIndex]);
        return;
    }
    int nation = g_ships[shipIndex].nation;
    if (nation > 4) {
        nation = 0;
    }
    if (g_ships[shipIndex].nameIndex != -1) {
        SetTmpShipName(ShipNameEntry(shipIndex, nation, g_ships[shipIndex].nameIndex));
        return;
    }
    short pick;
    do {
        pick = (short)(rand() % 64);
        g_ships[shipIndex].nameIndex = pick;
    } while (ShipNameEntry(shipIndex, nation, pick)->pssStr[-1].length == 0);
    SetTmpShipName(ShipNameEntry(shipIndex, nation, pick));
}
