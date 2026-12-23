#ifndef GAME_MONTHLYUPDATE_H
#define GAME_MONTHLYUPDATE_H

void SpawnDeliveryMissionsNearPlayer();
void OnNewMonth();
bool CheckIfOffTheMap(int xPosMed, int yPosMed, bool bForceLandingParty, bool bTurnAroundAndNotifyUser,
                      bool bInLandingParty);

#endif
