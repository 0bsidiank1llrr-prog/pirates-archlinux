"""The state the oracle dumps and compares: element layouts and each scenario's regions.

An element type is a list of fields (name, struct format of one item, count). The game's structs are read from
src/game/GameTypes.h by tools/oracle/layouts.py (checked there against the header's size assertions); only the plain
scalar types are listed here. 'P' fields are pointers into the process: never compared as numbers; a region whose
type has a `text` pointer also carries the strings it points at. 'x' fields are the compiler's padding.
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layouts  # noqa: E402

SCALAR_LAYOUTS = {
    'i8': [('', 'b', 1)],
    'u8': [('', 'B', 1)],
    'i16': [('', 'h', 1)],
    'u16': [('', 'H', 1)],
    'i32': [('', 'i', 1)],
    'u32': [('', 'I', 1)],
    # A char buffer compared as the text up to its terminator (what follows is whatever an earlier text left).
    'cstr': [('', 'B', 1)],
}


class _Layouts(dict):
    def __missing__(self, name):
        self[name] = layouts.checked_layout(name)
        return self[name]


LAYOUTS = _Layouts(SCALAR_LAYOUTS)


def fmt(type_name):
    return '<' + ''.join('%d%s' % (n, 'I' if f == 'P' else f) for _, f, n in LAYOUTS[type_name])


def size(type_name):
    return struct.calcsize(fmt(type_name))


def write_strings(path, texts):
    """The strings a region's text pointers point at: per element an int32 length (-1: NULL) and the bytes."""
    with open(path, 'wb') as f:
        for t in texts:
            if t is None:
                f.write(struct.pack('<i', -1))
            else:
                f.write(struct.pack('<i', len(t)) + t)


def read_strings(path):
    data = open(path, 'rb').read()
    out, i = [], 0
    while i < len(data):
        n, = struct.unpack_from('<i', data, i)
        i += 4
        if n < 0:
            out.append(None)
        else:
            out.append(data[i:i + n])
            i += n
    return out


def decode(type_name, raw):
    """One element -> [(field, value)] with arrays expanded as field[i]."""
    vals = struct.unpack(fmt(type_name), raw)
    out = []
    i = 0
    for name, f, n in LAYOUTS[type_name]:
        if f == 'x':
            continue
        for k in range(n):
            label = name if n == 1 else '%s[%d]' % (name, k)
            out.append((label, vals[i], f))
            i += 1
    return out


# Scenario: world generation (InitializeWorld, 6c8d0). (name, rva, type, count, role)
#   role 'out': written by InitializeWorld or its callees; compared.
#   role 'in':  read by it, not written; dumped before, loaded into our globals, compared as a check of the harness.
#   'text' regions have a String pointer per element; their strings are dumped too.
WORLDGEN = [
    ('g_cityStats', 0x460b68, 'CityStats', 128, 'out'),
    ('g_cities', 0x45bf70, 'City', 128, 'out'),
    ('g_cityLocations', 0x45b170, 'CityLocation', 128, 'out'),
    ('g_cityNames', 0x4dbd08, 'NameRecord', 128, 'out'),
    ('g_locationNames', 0x4db678, 'NameRecord', 140, 'out'),
    ('g_locationNamesUsed', 0x4ca938, 'i32', 7, 'out'),
    ('g_heightMap', 0x3d2168, 'i16', 135366, 'out'),
    ('g_mapFlags', 0x34de48, 'u8', 135366, 'out'),
    ('g_featureMap', 0x36ef10, 'i8', 135366, 'out'),
    ('g_landCountMap', 0x3b10a0, 'i8', 135366, 'out'),
    ('g_landDirsMap', 0x38ffd8, 'i8', 135366, 'out'),
    ('g_distFromLandMap', 0x32cd80, 'i8', 135366, 'out'),
    ('g_mapQuests', 0x45a270, 'MapQuest', 4, 'out'),
    ('g_oldEventLog', 0x462110, 'LandmarkRecord', 256, 'out'),
    ('g_topPirates', 0x461ff8, 'TopPirate', 10, 'out'),
    ('g_hintFlags', 0x3253b0, 'i32', 1, 'out'),
    ('g_unusedSavedValue', 0x45a160, 'i32', 1, 'out'),
    ('g_gameFlags', 0x45a164, 'u32', 1, 'out'),
    ('g_unusedGeneratorLimit0', 0x325744, 'i32', 1, 'out'),
    ('g_unusedGeneratorLimit1', 0x476be8, 'i32', 1, 'out'),
    ('g_unusedGeneratorLimit2', 0x476be4, 'i32', 1, 'out'),
    ('g_defaultCityStats', 0x3242d0, 'CityStats', 128, 'in'),
    ('g_eraStartYear', 0x3253b4, 'i32', 1, 'in'),
    ('g_hudWidth', 0x45a26c, 'i32', 1, 'in'),
    ('g_hudHeight', 0x45a268, 'i32', 1, 'in'),
    ('g_mapViewScale', 0x325678, 'i32', 1, 'in'),
    ('g_dirToXOffset', 0x3252f0, 'i32', 8, 'in'),
    ('g_dirToYOffset', 0x325350, 'i32', 8, 'in'),
]



def _at(name, type_name, count, role):
    import symbols
    return (name, symbols.rva(name), type_name, count, role)


# Scenario: the monthly update (OnNewMonth, 60480), called month after month from the career's start state. Every
# region is loaded into our globals from the original's start dump; 'out' regions are compared after each month.
# The rvas come from tools/oracle/symbols.py (the header's rva comments, checks/names, the database).
def _monthly():
    return [
        _at('g_ships', 'Ship', 256, 'out'),
        _at('g_player', 'PlayerData', 1, 'out'),
        _at('g_cityStats', 'CityStats', 128, 'out'),
        _at('g_cities', 'City', 128, 'out'),
        _at('g_topPirates', 'TopPirate', 10, 'out'),
        _at('g_missions', 'Mission', 64, 'out'),
        _at('g_villainQuests', 'VillainQuest', 32, 'out'),
        _at('g_deliveryMissions', 'DeliveryMission', 16, 'out'),
        _at('g_eventLog', 'LogEntry', 1000, 'out'),
        _at('g_logEventCount', 'i32', 1, 'out'),
        _at('g_warPeace', 'i32', 64, 'out'),
        _at('g_elapsedGameTicks', 'i32', 1, 'out'),
        _at('g_elapsedYears', 'i32', 1, 'out'),
        _at('g_treasureShipCity', 'i32', 1, 'out'),
        _at('g_treasureShipCityIndex', 'i32', 1, 'out'),
        _at('g_treasureShipCities', 'i32', 13, 'out'),
        _at('g_nFoodTenthTonsExtra', 'i32', 1, 'out'),
        _at('g_gameFlags', 'u32', 1, 'out'),
        _at('g_oldEventLog', 'LandmarkRecord', 256, 'out'),
        _at('g_mapQuests', 'MapQuest', 4, 'out'),
        _at('g_avgMajorCitySophistication', 'i32', 1, 'out'),
        _at('g_noticeText', 'cstr', 256, 'out'),
        _at('g_transientMessageLife', 'i8', 1, 'out'),
        _at('g_strBuffer', 'cstr', 4096, 'out'),
        # MoveShip's side effects (the deserter sails off in the month)
        _at('g_nearestShipDistance', 'i32', 1, 'out'),
        _at('g_shipWakeAges', 'u16', 256, 'out'),
        _at('g_attackPromptDelay', 'i32', 1, 'out'),
        _at('g_shipsInView', 'i32', 1, 'out'),
        _at('g_nearestShip', 'i32', 1, 'out'),
        # the route search MoveShip runs for a ship heading somewhere (ChooseSailingDirection)
        _at('g_sailDirectionCalls', 'i32', 1, 'out'),
        _at('g_routeSearches', 'i32', 1, 'out'),
        _at('g_pathCost', 'u16', 135366, 'out'),
        _at('g_pathQueueX', 'i16', 1024, 'out'),
        _at('g_pathQueueY', 'i16', 1024, 'out'),
        _at('g_avgMajorCityGarrisonLevel', 'i32', 1, 'out'),
        _at('g_avgMajorCityWealthLevel', 'i32', 1, 'out'),
        _at('g_avgMajorCityPopulationLevel', 'i32', 1, 'out'),
        _at('g_difficulty', 'i32', 1, 'in'),
        _at('g_sailingFrameCount', 'i32', 1, 'in'),
        _at('g_playerXPosLo', 'i32', 1, 'in'),
        _at('g_playerYPosLo', 'i32', 1, 'in'),
        _at('g_cityLocations', 'CityLocation', 128, 'in'),
        _at('g_cityNames', 'NameRecord', 128, 'in'),
        _at('g_shipNames', 'NameRecord', 960, 'in'),
        _at('g_playerShipNames', 'NameRecord', 8, 'in'),
        _at('g_topPirateNames', 'NameRecord', 10, 'in'),
        _at('g_nationalPirateNames', 'NameRecord', 64, 'in'),
        _at('g_evilNames', 'NameRecord', 3, 'in'),
        _at('g_criminalNames', 'NameRecord', 5, 'in'),
        _at('g_locationNames', 'NameRecord', 140, 'in'),
        _at('g_heightMap', 'i16', 135366, 'in'),
        _at('g_mapFlags', 'u8', 135366, 'in'),
        _at('g_featureMap', 'i8', 135366, 'in'),
        _at('g_landCountMap', 'i8', 135366, 'in'),
        _at('g_landDirsMap', 'i8', 135366, 'in'),
        _at('g_distFromLandMap', 'i8', 135366, 'in'),
        _at('g_eraStartYear', 'i32', 1, 'in'),
        _at('g_hudWidth', 'i32', 1, 'in'),
        _at('g_hudHeight', 'i32', 1, 'in'),
        _at('g_dirToXOffset', 'i32', 8, 'in'),
        _at('g_dirToYOffset', 'i32', 8, 'in'),
    ]


# Scenario: a land battle (UpdateLandBattleSide 36c30 and RunLandBattle's frame), from the state SetUpLandBattle
# leaves. Every region is loaded from the original's start dump; 'out' regions are compared every few frames.
def _landbattle():
    return [
        _at('g_landUnits', 'LandUnit', 32, 'out'),
        _at('g_landTerrain', 'i8', 256, 'out'),
        _at('g_landActiveSide', 'i32', 1, 'out'),
        _at('g_landSelectedUnit', 'i32', 1, 'out'),
        _at('g_landCombatActive', 'i32', 1, 'out'),
        _at('g_landCombatResolveTime', 'i32', 1, 'out'),
        _at('g_landNewTurn', 'i32', 1, 'out'),
        _at('g_landBattleOutcome', 'i32', 1, 'out'),
        _at('g_landFrame', 'i32', 1, 'out'),
        _at('g_landNextUnit', 'i32', 1, 'out'),
        _at('g_landMessageTimer', 'i32', 1, 'out'),
        _at('g_landEnemySighted', 'u8', 1, 'out'),
        _at('g_landReachedGate', 'u8', 1, 'out'),
        _at('g_landHintsShown', 'u32', 1, 'out'),
        _at('g_landFireTargetIndex', 'i32', 1, 'out'),
        _at('g_landFireTargetCount', 'i32', 1, 'out'),
        _at('g_cameraAimX', 'i32', 1, 'out'),
        _at('g_cameraAimY', 'i32', 1, 'out'),
        _at('g_gameFlags', 'u32', 1, 'out'),
        _at('g_strBuffer', 'cstr', 4096, 'out'),
        _at('g_landCity', 'i32', 1, 'in'),
        _at('g_landPlayerSide', 'i32', 1, 'in'),
        _at('g_landTimeStep', 'i32', 1, 'in'),
    ]


# Scenario: the save round trip (SaveGame 1ee0, LoadSavedGame 22e0): everything LoadOrSaveGameCore writes, from the
# career's start state. 'out' regions are compared after our loader read the original's file.
def _save():
    return [
        _at('g_difficulty', 'i32', 1, 'out'),
        _at('g_lastCityVisited', 'i32', 1, 'out'),
        _at('g_cityNames', 'NameRecord', 128, 'out'),
        _at('g_sailingFrameCount', 'i32', 1, 'out'),
        _at('g_elapsedGameTicks', 'i32', 1, 'out'),
        _at('g_gameFlags', 'u32', 1, 'out'),
        _at('g_player', 'PlayerData', 1, 'out'),
        _at('g_ships', 'Ship', 256, 'out'),
        _at('g_cityStats', 'CityStats', 128, 'out'),
        _at('g_cities', 'City', 128, 'out'),
        _at('g_eventLog', 'LogEntry', 1000, 'out'),
        _at('g_cityLastShipTicks', 'i32', 128, 'out'),
        _at('g_warPeace', 'i32', 64, 'out'),
        _at('g_missions', 'Mission', 64, 'out'),
        _at('g_deliveryMissions', 'DeliveryMission', 16, 'out'),
        _at('g_logEventCount', 'i32', 1, 'out'),
        _at('g_heightMap', 'i16', 135366, 'out'),
        _at('g_featureMap', 'i8', 135366, 'out'),
        _at('g_mapQuests', 'MapQuest', 4, 'out'),
        _at('g_mapFlags', 'u8', 135366, 'out'),
        _at('g_oldEventLog', 'LandmarkRecord', 256, 'out'),
        _at('g_treasureShipCity', 'i32', 1, 'out'),
        _at('g_treasureShipCityIndex', 'i32', 1, 'out'),
        _at('g_topPirates', 'TopPirate', 10, 'out'),
        _at('g_villainQuests', 'VillainQuest', 32, 'out'),
        _at('g_hintFlags', 'i32', 1, 'out'),
        _at('g_unusedSavedValue', 'i32', 1, 'out'),
        _at('g_eraStartYear', 'i32', 1, 'out'),
        _at('g_cityLocations', 'CityLocation', 128, 'out'),
        _at('g_landCountMap', 'i8', 135366, 'out'),
        _at('g_landingParty', 'LandingParty', 1, 'out'),
        _at('g_inputLogTimerCounter', 'i32', 1, 'out'),
        _at('g_playerShipNames', 'NameRecord', 8, 'out'),
        _at('g_playerSkill', 'i32', 1, 'out'),
        _at('g_playerName', 'NameRecord', 1, 'out'),
        _at('g_playerXPosLo', 'i32', 1, 'in'),
        _at('g_playerYPosLo', 'i32', 1, 'in'),
        _at('g_distFromLandMap', 'i8', 135366, 'in'),
    ]


# A scenario name may carry a start-state variant after a dot (monthly.repairs: tools/oracle/variants.py); its
# regions are the base scenario's.
MONTHLY_VARIANTS = ['repairs', 'desertion', 'starving']
NAMES = ['worldgen', 'monthly'] + ['monthly.' + v for v in MONTHLY_VARIANTS] + ['landbattle', 'landbattle.attack', 'landbattle.concede', 'landbattle.rout', 'save', 'save.repairs', 'sailing', 'sailing.left', 'sailing.right', 'sailing.sails', 'sailing.cardinal']


class _Scenarios(dict):
    def __missing__(self, name):
        base = name.split('.')[0]
        if base in ('monthly', 'sailing'):
            self[name] = _monthly()
            return self[name]
        if base == 'landbattle':
            self[name] = _landbattle()
            return self[name]
        if base == 'save':
            self[name] = _save()
            return self[name]
        if base != name:
            return self[base]
        raise KeyError(name)

    def __iter__(self):
        return iter(NAMES)

    def keys(self):
        return list(NAMES)


SCENARIOS = _Scenarios(worldgen=WORLDGEN)
