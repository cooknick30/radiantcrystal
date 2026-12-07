"""Radiant Crystal's deliberate changes to Crystal's grass/cave tables.

gen_crystal_wild.py applies these after reading pret/pokecrystal, so the rest of
each table stays exactly as in Crystal. Slots are Crystal's seven grass slots
(30/30/20/10/5/4/1 percent). Periods: 'morning', 'day', 'night'.

Each entry: (map const, periods, slot, species, level, what it replaces).
The replaced species is checked, so a pokecrystal change cannot silently shift
a slot.
"""

ALL = ('morning', 'day', 'night')

GRASS_CHANGES = [
    # Houndour, Murkrow and Slugma: early/mid Johto instead of Kanto only.
    ('ROUTE_36', ('night',), 4, 'HOUNDOUR', 5, 'HOOTHOOT'),       # 5% at night
    ('ROUTE_37', ('night',), 3, 'MURKROW', 15, 'STANTLER'),       # 10% at night
    ('BURNED_TOWER_1F', ALL, 2, 'HOUNDOUR', 14, 'RATTATA'),       # 20%
    ('BURNED_TOWER_1F', ALL, 4, 'SLUGMA', 14, 'RATTATA'),         # 5%
    ('BURNED_TOWER_B1F', ALL, 2, 'SLUGMA', 15, 'KOFFING'),        # 20%
    ('BURNED_TOWER_B1F', ALL, 5, 'HOUNDOUR', 16, 'KOFFING'),      # 4%
    # Larvitar and Misdreavus: rare finds during the main story, not just Mt. Silver.
    ('MOUNT_MORTAR_1F_INSIDE', ALL, 5, 'LARVITAR', 15, 'GOLBAT'),     # 4%
    ('MOUNT_MORTAR_1F_INSIDE', ('night',), 3, 'MISDREAVUS', 14, 'ZUBAT'),  # 10% at night
    ('MOUNT_MORTAR_B1F', ALL, 5, 'LARVITAR', 17, 'RATICATE'),         # 4%
    ('MOUNT_MORTAR_B1F', ('night',), 4, 'MISDREAVUS', 16, 'GEODUDE'),  # 5% at night
    ('DARK_CAVE_BLACKTHORN_ENTRANCE', ALL, 5, 'LARVITAR', 21, 'GOLBAT'),  # 4%
    ('DARK_CAVE_BLACKTHORN_ENTRANCE', ('night',), 4, 'MISDREAVUS', 22, 'WOBBUFFET'),  # 5% at night
]

PERIODS = {'morning': 0, 'day': 1, 'night': 2}


def apply_grass_changes(grass):
    by_const = {g['const']: g for g in grass}
    for const, periods, slot, sp, level, old in GRASS_CHANGES:
        g = by_const[const]
        for p in periods:
            row = g['mons'][PERIODS[p]]
            if row[slot][0] != 'SPECIES_' + old:
                raise SystemExit('%s %s slot %d is %s, expected %s' % (const, p, slot, row[slot][0], old))
            row[slot] = ('SPECIES_' + sp, level)
