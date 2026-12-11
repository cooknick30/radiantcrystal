"""Mr. Pokémon's house, the Ruins research center, Silph Co., Power Plant,
Trainer House (pokecrystal gfx/tilesets/facility.png): FireRed lab art."""
from art import FR

LAB = FR('frlg_lab.png')
G2 = FR('frlg_generic_building_2.png')
RULES = {
    0x282: LAB(0x289), 0x2A4: LAB(0x289), 0x2B4: LAB(0x289),  # floors
    0x281: LAB(0x069),                                       # back wall
    0x28A: LAB(0x073), 0x289: LAB(0x283),                    # bookshelves
    0x2A1: G2(0x2F1),                                        # potted plant
    0x292: LAB(0x291),                                       # exit mat
    0x297: LAB(0x075),                                       # PC
}

# ---- machines, desks, shelves, sofas ----------------------------------------
RULES.update({
    0x283: LAB(0x2AE), 0x284: LAB(0x2B6), 0x288: LAB(0x2B6),      # wall machines
    0x28B: LAB(0x2A6), 0x28C: LAB(0x2B5),                         # desk clutter, camera
    0x28D: LAB(0x283), 0x28E: LAB(0x283), 0x291: LAB(0x283),      # shelves
    0x28F: LAB(0x293), 0x290: LAB(0x2CB),                         # plant, stand
    0x293: LAB(0x2B0), 0x294: LAB(0x2B1), 0x295: LAB(0x2B0), 0x296: LAB(0x2B1),   # tables
    0x2B2: LAB(0x2B0), 0x2B3: LAB(0x2B1),
    0x2A7: G2(0x2D6), 0x2A8: G2(0x2D7),                           # sofa
    0x2B7: LAB(0x2C2), 0x2B8: LAB(0x2B6),                         # computers
})

# ---- Rocket Base, Power Plant, Trainer House partitions ---------------------
# Crystal's one-square brown partitions become FireRed Power Plant walls: the
# grey cap on top and the wall face below it squeezed into one square (FR's
# face is two squares tall), with the outline on an open end. Columns are FR's
# thin wall (0x298); a column that ends facing the player shows FR's wall face
# between its outlines (0x2B0).
from art import flat, E  # noqa: E402
from interior import stack, columns, only_colors, floor_from, floor_beside  # noqa: E402

PP = FR('frlg_power_plant.png')
_OUT, _RIM = (82, 82, 106), (230, 222, 197)
_FACE = stack((PP(0x2A2), (0, 1, 2, 3, 4)),
              (PP(0x28D), (0, 2, 4, 6, 7, 12)),
              (PP(0x295), (0, 2, 9, 11, 15)))
_FACE_L = columns(columns(_FACE, {0: _OUT}), {1: _RIM}, rows=range(1, 5))
_FACE_R = columns(columns(_FACE, {15: _OUT}), {14: _RIM}, rows=range(1, 5))
_COLUMN = PP(0x298)
_COLUMN_TOP = stack((PP(0x2A2), (0, 1)), (_COLUMN, range(2, 16)))
_COLUMN_TOP = columns(_COLUMN_TOP, {0: _OUT, 15: _OUT})
RULES.update({
    0x2A5: _FACE, 0x2B6: _FACE,                  # partition
    0x2B0: _FACE_L, 0x2B5: _FACE_L,              # its left end
    0x2A6: _FACE_R, 0x2B9: _FACE_R,              # its right end
    0x2AA: _COLUMN, 0x2AE: _COLUMN,              # column
    0x2B1: _COLUMN_TOP,                          # column's far end
    0x2A9: stack((LAB(0x069), range(0, 6)), (_COLUMN, range(6, 16))),   # column at the back wall
    0x2AC: PP(0x2B0), 0x2BA: PP(0x2B0),          # column's near end
})

# ---- desks: FireRed's lab table, top row and front row ----------------------
RULES.update({
    0x293: LAB(0x2A8), 0x298: LAB(0x2A9), 0x294: LAB(0x2AA),
    0x295: LAB(0x2B0), 0x296: LAB(0x2B2),
    0x29E: LAB(0x2B0), 0x29F: LAB(0x2B1), 0x2A0: LAB(0x2B2),
})

# ---- Power Plant machine room and the Rocket Base generators -----------------
# The blue machine-room floor is FireRed's Power Plant floor; Crystal's
# two-square generators are FR's Power Plant tanks (dome, body, base).
_TANK_TOP = stack((PP(0x2D0), range(8, 16)), (PP(0x2D8), range(0, 8)))
_TANK_BASE = stack((PP(0x2D8), range(8, 12)), (PP(0x2D9), range(4, 16)))
_LAB_FLOOR = LAB(0x289)
RULES[0x2AB] = PP(0x29F)
for _q in (0x299, 0x29A, 0x29C):
    RULES[_q] = _TANK_TOP
for _q in (0x29B, 0x29D, 0x2A2, 0x2A3):
    RULES[_q] = _TANK_BASE

# Generator squares that Crystal shares with other furniture (0x284 is also
# the wall machines' cabinet, 0x2A1 the potted plant) and tanks standing on
# the lab floor (Rocket Base) rather than the machine-room floor.
_TOPS = {0x299, 0x29A, 0x29C, 0x2A1}
_BASES = {0x29B, 0x29D, 0x2A2, 0x2A3, 0x284}


def _is_tank(cell, dx, dy):
    q = cell.at(dx, dy)
    if q == 0x284:
        return cell.at(dx, dy - 1) in _TOPS
    if q == 0x2A1:
        return cell.at(dx, dy + 1) == 0x2A3
    return q in _TOPS or q in _BASES


def _gen(cell):
    q = cell.at(0, 0)
    if not _is_tank(cell, 0, 0):
        return None
    # A block of tanks stands on the lab floor when lab floor lies anywhere
    # round the block: the tanks in its middle touch only other tanks.
    todo, seen = [(0, 0)], set()
    while todo:
        x, y = todo.pop()
        if (x, y) in seen or len(seen) > 200 or cell.outside(x, y):
            continue
        seen.add((x, y))
        for dx in (-1, 0, 1):
            for dy in (-1, 0, 1):
                if cell.at(x + dx, y + dy) == 0x282:
                    return 'lab'
                if (dx == 0 or dy == 0) and _is_tank(cell, x + dx, y + dy):
                    todo.append((x + dx, y + dy))
    return 'room' if q in (0x284, 0x2A1) else None


VARIANTS = {}
for _q in _TOPS | _BASES:
    _r = _TANK_TOP if _q in _TOPS else _TANK_BASE
    # On the lab floor the machine-room floor goes, its joint lines too (they
    # share their greys with the tank, so only outside the tank's outline).
    _lab = floor_beside(floor_from(_r, _LAB_FLOOR, {_RIM}), _LAB_FLOOR,
                        {(205, 197, 189), (164, 156, 164)}, {(82, 82, 106), (123, 123, 139)})
    VARIANTS[_q] = (_gen, {'room': _r, 'lab': _lab})

# ---- Rocket Base: the electric barrier, stairs -------------------------------
# Emerald's Mauville Gym beam over the lab floor.
RULES[0x285] = flat(_LAB_FLOOR, only_colors(E('em_mauville_gym.png', 0x228), {(0, 255, 255), (0, 74, 106)}))
SC = FR('frlg_silph_co.png')
from interior import narrow  # noqa: E402
from art import flat, piece, hflip  # noqa: E402
# FireRed's Silph Co. stairs are two squares wide: their middle in one square.
_STAIRS = flat(piece(SC(0x352), (8, 0, 16, 16)), piece(SC(0x353), (0, 0, 8, 16), (8, 0)))
RULES[0x287] = _STAIRS                           # stairs down
RULES[0x286] = hflip(_STAIRS)                    # stairs up
RULES[0x2AF] = SC(0x2F9)                         # shutter in a partition (FR Silph gate)
RULES[0x2AD] = flat(piece(SC(0x348), (8, 0, 16, 16)), piece(SC(0x349), (0, 0, 8, 16), (8, 0)))   # door

# ---- Rocket Base: furniture away from the back wall --------------------------
# FireRed's lab machines, shelves and plants stand against a two-square back
# wall and carry its shadow on the floor beside them. Crystal's base puts them
# in the middle of rooms, where that shadow showed as a grey patch round each
# piece: the floor round them is the plain lab floor.
from interior import floor_under  # noqa: E402
_SHADED = {(205, 205, 213), (164, 164, 172)}
for _q in (0x283, 0x284, 0x288, 0x289, 0x28A, 0x28B, 0x28C, 0x28D, 0x28E, 0x28F, 0x290, 0x291,
           0x293, 0x294, 0x295, 0x296, 0x297, 0x298, 0x29E, 0x29F, 0x2A0, 0x2B7, 0x2B8):
    RULES[_q] = floor_under(RULES[_q], _LAB_FLOOR, _SHADED)
