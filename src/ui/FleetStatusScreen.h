#ifndef UI_FLEETSTATUSSCREEN_H
#define UI_FLEETSTATUSSCREEN_H

// The pause menu's fleet page: the ships with their crews, damage and upgrades, and the specialists aboard. With
// editable (the pause menu's filesEnabled), a ship other than the flagship can be made the flagship or abandoned;
// any can be renamed. Runs until the page is left.
void ShowFleetScreen(bool editable);

#endif
