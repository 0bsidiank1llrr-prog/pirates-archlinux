"""Start-state variants: edits written into a scenario's start state on both sides, to reach branches the plain start
does not (tools/oracle/dump.py writes the edited regions into the original's memory before the first step and dumps
the result as "start"; our side loads that dump).

    python tools/oracle/variants.py monthly fleet        # print the edits a variant makes

An edit is one of
    ('copy', region, from_index, to_index)        a whole element
    ('set', region, index, field, value)          a field as regions.decode names it ('stock[1]', 'stock.normal.gold')
    ('or', region, index, field, mask)
Values may name an enumerator of src/game/GameTypes.h (a string), or be an int.
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import layouts  # noqa: E402
import regions  # noqa: E402

# The monthly update's variants: each reaches branches of OnNewMonth the plain career start does not.
FLEET = [('copy', 'g_ships', 0, i) for i in (1, 2, 3)] + [
    ('set', 'g_ships', 1, 'hullDamage', 40), ('set', 'g_ships', 1, 'sailDamage', 30),
    ('set', 'g_ships', 2, 'hullDamage', 75), ('set', 'g_ships', 3, 'sailDamage', 61),
    ('set', 'g_ships', 0, 'hullDamage', 12),
    ('set', 'g_player', 0, 'nShips', 4),
]
DELIVERIES = [
    ('set', 'g_deliveryMissions', k, 'type', t) for k, t in enumerate(
        ['MT_DeliverImmigrants', 'MT_DeliverMedicineMan', 'MT_DeliverNewGovernor', 'MT_PiratesAttackTown',
         'MT_DeliverSeedlings', 'MT_DeliverImmigrants', 'MT_DeliverSeedlings'])
] + [('set', 'g_deliveryMissions', k, 'targetCity', c) for k, c in enumerate([3, 7, 11, 15, 19, 23, 27])] + [
    ('set', 'g_deliveryMissions', k, 'ship', -1) for k in range(7)]

VARIANTS = {
    'monthly': {
        'base': [],
        # Repairs: a damaged fleet with the carpenter and the sailmaker; deliveries resolving on their own.
        'repairs': FLEET + DELIVERIES + [('or', 'g_player', 0, 'specialists', 'SP_Carpenter'),
                                         ('or', 'g_player', 0, 'specialists', 'SP_Sailmaker')],
        # Desertion: a fleet, a weary crew with little gold, months at sea, the complaint already made once.
        'desertion': FLEET + [('set', 'g_player', 0, 'weariness', 12), ('set', 'g_player', 0, 'stock[0]', 10),
                              ('set', 'g_player', 0, 'crew', 160), ('set', 'g_player', 0, 'monthsAtSea', 6),
                              ('or', 'g_gameFlags', 0, '', 'GF_CrewComplained')],
        # Starvation: no food, a big crew, no cooper; months at sea.
        'starving': FLEET + [('set', 'g_player', 0, 'stock[1]', 2), ('set', 'g_nFoodTenthTonsExtra', 0, '', 0),
                             ('set', 'g_player', 0, 'crew', 220), ('set', 'g_player', 0, 'monthsAtSea', 3),
                             ('set', 'g_player', 0, 'stock[0]', 3000)],
    },
}


def _value(v):
    if isinstance(v, str):
        return layouts._constants()[v]
    return v


def field_offset(type_name, field):
    """(byte offset, struct format) of a field as regions.decode labels it."""
    off = 0
    for name, f, n in regions.LAYOUTS[type_name]:
        size = 4 if f == 'P' else struct.calcsize('<' + f)
        if f != 'x':
            for k in range(n):
                label = name if n == 1 else '%s[%d]' % (name, k)
                if label == field:
                    return off + k * size, f
        off += size * n
    raise KeyError('%s has no field %r' % (type_name, field))


def apply(scenario, variant, data, target=None):
    """data: {region name: bytearray}. Edits them in place; returns the names of the regions changed."""
    spec = {name: (rva, typ, count) for name, rva, typ, count, _r in regions.SCENARIOS[scenario]}
    spec.update({name: (rva, typ, count) for name, rva, typ, count, _r in regions.SCENARIOS.get(target, [])}
                if target else {})
    changed = set()
    for op in VARIANTS[scenario][variant]:
        kind, region = op[0], op[1]
        _rva, typ, _count = spec[region]
        es = regions.size(typ)
        buf = data[region]
        if kind == 'copy':
            src, dst = op[2], op[3]
            buf[dst * es:(dst + 1) * es] = buf[src * es:(src + 1) * es]
        else:
            index, field, value = op[2], op[3], _value(op[4])
            off, f = field_offset(typ, field)
            at = index * es + off
            fmt = '<' + ('I' if f == 'P' else f)
            size = struct.calcsize(fmt)
            if kind == 'or':
                value = struct.unpack(fmt, bytes(buf[at:at + size]))[0] | value
            if f in 'BHI':
                value &= (1 << (8 * size)) - 1
            buf[at:at + size] = struct.pack(fmt, value)
        changed.add(region)
    return changed


if __name__ == '__main__':
    for op in VARIANTS[sys.argv[1]][sys.argv[2]]:
        print(op)
