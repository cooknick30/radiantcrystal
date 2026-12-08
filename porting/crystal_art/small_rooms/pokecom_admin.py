"""The PokéCom Center's admin room (through the side door of Goldenrod's
Pokémon Center) on FireRed's Cinnabar lab: its experiment room, square for
square (secondary lab).

Crystal's office is a corner of the PokéCom Center's big upper floor: a
computer in the back wall, two computer desks one behind the other with a
scientist at each, a third scientist pacing. FireRed's room has the same
things in the same places: the big computer on the back wall, two computer
desks one behind the other on the left, machines along the wall.

The layout was Crystal's whole 32x32 floor with the office in its lower left
corner; now it is the room alone.
"""
MAP = 'GoldenrodCity_PokecomCenterAdminRoom'
TILESET = 'frlg_pokecom_admin'
SOURCES = {'L': ('firered', 'lab')}
CRYSTAL = (32, 32)
OFFSET = (0, 0)
FR_ROOM = 'CinnabarIsland_PokemonLab_ExperimentRoom'

MAT = (7, 9)
PEOPLE = {      # by script: square, facing (None: as it was)
    'PokecomCenterAdminOfficeMobileScientist1Script': (5, 6, None),         # paces up and down beside the desks
    'PokecomCenterAdminOfficeMobileScientist2Script': (4, 5, None),         # at the back desk, right of its stool
    'PokecomCenterAdminOfficeMobileScientist3Script': (4, 8, None),         # at the front desk
}
SIGNS = {       # by script: the squares that show it
    'PokecomCenterAdminOfficeMobileComputer1': [(2, 4), (3, 4)],            # the back desk's computer
    'PokecomCenterAdminOfficeMobileComputer2': [(2, 7), (3, 7)],            # the front desk's
    'PokecomCenterAdminOfficeMobileComputer3': [(1, 1)],                    # the big one on the back wall
}


def room(S, fr):
    lab = fr('L')
    rows = lab.rows(S, FR_ROOM)
    assert rows[MAT[1]][MAT[0]].beh == 'MB_SOUTH_ARROW_WARP'
    for script, (x, y, _) in PEOPLE.items():
        assert not rows[y][x].solid, script
    for script, squares in SIGNS.items():
        for x, y in squares:
            assert rows[y][x].solid and not rows[y + 1][x].solid, script
    void = lab.cell(S, 0x008 | 0x400)
    return rows, [[void, void], [void, void]]


def events(m):
    for o in m['object_events']:
        x, y, facing = PEOPLE[o['script']]
        o['x'], o['y'] = x, y
        if facing:
            o['movement_type'] = facing
    for w in m['warp_events']:
        w['x'], w['y'] = MAT
    out = []
    for b in m['bg_events']:
        if b['script'] in [s['script'] for s in out]:
            continue
        for x, y in SIGNS[b['script']]:
            out.append(dict(b, x=x, y=y))
    m['bg_events'] = out
    assert not m.get('coord_events')
