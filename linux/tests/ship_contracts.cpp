// Compile-time guards for legacy ship IDs and binary layouts.
#include <cstddef>
#include <type_traits>

#include "game/GameTypes.h"

static_assert(std::is_enum_v<eShipType>);
static_assert(sizeof(eShipType) == sizeof(int));
static_assert(ST_WarCanoe == 0);
static_assert(ST_Sloop == 1);
static_assert(ST_Brigantine == 2);
static_assert(ST_CoastalBarque == 3);
static_assert(ST_Fluyt == 4);
static_assert(ST_Merchantman == 5);
static_assert(ST_Frigate == 6);
static_assert(ST_FastGalleon == 7);
static_assert(ST_TradeGalleon == 8);
static_assert(ST_Pinnace == 9);
static_assert(ST_SloopOfWar == 10);
static_assert(ST_Brig == 11);
static_assert(ST_Barque == 12);
static_assert(ST_LargeFluyt == 13);
static_assert(ST_LargeMerchantman == 14);
static_assert(ST_LargeFrigate == 15);
static_assert(ST_WarGalleon == 16);
static_assert(ST_RoyalGalleon == 17);
static_assert(ST_MailRunner == 18);
static_assert(ST_RoyalSloop == 19);
static_assert(ST_BrigOfWar == 20);
static_assert(ST_OceanBarque == 21);
static_assert(ST_WestIndiaman == 22);
static_assert(ST_EastIndiaman == 23);
static_assert(ST_ShipOfTheLine == 24);
static_assert(ST_FlagGalleon == 25);
static_assert(ST_TreasureGalleon == 26);
static_assert(ST_None == -1);

static_assert(SHIP_TYPE_COUNT == 27);
static_assert(SHIP_KINDS == 9);
static_assert(SHIP_TIERS == 3);
static_assert(SHIP_COUNT == 256);

static_assert(sizeof(ShipType) == 68);
static_assert(offsetof(ShipType, fullModel) == 24);
static_assert(offsetof(ShipType, collisionExtentX) == 28);
static_assert(offsetof(ShipType, unused40) == 64);

static_assert(sizeof(Ship) == 1116);
static_assert(offsetof(Ship, stock) == 48);
static_assert(offsetof(Ship, targetHeading) == 68);
static_assert(offsetof(Ship, flags) == 88);
static_assert(offsetof(Ship, reserved98) == 152);

int main() {
    return 0;
}
