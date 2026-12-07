"""Game Corners, cafés, Vermilion Gym, Safari Zone office (pokecrystal
gfx/tilesets/game_corner.png): FireRed Game Corner art."""
from art import FR

GC = FR('frlg_game_corner.png')
RULES = {
    0x281: GC(0x291), 0x286: GC(0x2AB), 0x288: GC(0x2B3),    # floor, stools
    0x28A: GC(0x2B8), 0x289: GC(0x2B9),                      # slot machines
    0x28F: GC(0x2A8), 0x290: GC(0x2A9),
    0x282: GC(0x287), 0x2AA: GC(0x289),                      # walls
    0x28D: GC(0x2A5),                                        # prize counter
    0x293: GC(0x2D1),                                        # exit mat
    0x29A: GC(0x2D6), 0x299: GC(0x2D6),                      # plants
}

# ---- slot machines: FireRed's slot columns (top, body, foot, base) ----------
from art import flat, piece, hflip  # noqa: E402
RULES.update({
    0x28B: GC(0x2A8), 0x28C: GC(0x2A9),                      # tops
    0x289: GC(0x2B8), 0x28A: GC(0x2B9),                      # bodies
    0x28F: GC(0x2C0), 0x290: GC(0x2C1),                      # feet
    0x291: GC(0x2C8), 0x292: GC(0x2C9),                      # base on the floor
})


def _middle(left, right):
    """A one-square machine from a two-square one: its middle 16 pixels."""
    return flat(piece(left, (8, 0, 16, 16)), piece(right, (0, 0, 8, 16), (8, 0)))


RULES[0x294] = _middle(GC(0x2A8), GC(0x2A9))                 # card-flip machines
RULES[0x295] = _middle(GC(0x2C0), GC(0x2C1))

# ---- prize counters: FireRed's green Game Corner counter ----------------------
# Crystal's counters run along the floor with a side piece up to the wall, on
# either side of them; FireRed draws its side piece on the left (flipped here
# for the right).
RULES.update({
    0x28D: GC(0x2A1), 0x2B3: GC(0x2A1),                      # counter
    0x29B: GC(0x287), 0x29C: GC(0x297), 0x29D: GC(0x29B),    # side piece at its left
    0x2A3: hflip(GC(0x287)), 0x2A2: hflip(GC(0x297)), 0x28E: hflip(GC(0x29B)),   # at its right
    0x2B2: FR('frlg_lab.png')(0x2C2),                        # the clerk's computer
})

# ---- prize shelves, posters --------------------------------------------------
RULES.update({
    0x284: GC(0x28D), 0x285: GC(0x28E), 0x286: GC(0x2C4), 0x287: GC(0x2C7),   # shelves
    0x2BB: GC(0x285), 0x2BD: GC(0x286), 0x2BC: GC(0x28D), 0x2BE: GC(0x28E),
    0x2B5: GC(0x286), 0x2B6: GC(0x28E),
    0x296: GC(0x286), 0x298: GC(0x2B7),                      # prize room wall
    0x2B4: GC(0x2B7),                                        # notices on the wall
})

# ---- cafés: FireRed's restaurant tables on the Game Corner floor ------------
from interior import floor_from, stack  # noqa: E402
RH = FR('frlg_restaurant_hotel.png')
_RH_FLOOR = {(197, 180, 131), (213, 213, 164), (238, 238, 213)}


def _on_gc(rule, colors):
    return floor_from(rule, GC(0x291), colors)


RULES.update({
    0x29E: _on_gc(RH(0x2B9), _RH_FLOOR), 0x29F: _on_gc(RH(0x2BA), _RH_FLOOR),
    0x2A0: _on_gc(RH(0x2C1), _RH_FLOOR), 0x2A1: _on_gc(RH(0x2C2), _RH_FLOOR),
    0x2B7: _on_gc(RH(0x2B9), _RH_FLOOR), 0x2B8: _on_gc(RH(0x2C3), _RH_FLOOR),
    0x2B9: _on_gc(stack((RH(0x2B9), range(8, 16)), (RH(0x2C1), range(0, 8))), _RH_FLOOR),
    0x2BA: _on_gc(stack((RH(0x2C3), range(8, 16)), (RH(0x2C2), range(0, 8))), _RH_FLOOR),
})

# ---- Vermilion Gym: FireRed's Vermilion Gym, walls, floor, cans, statues ------
VG = FR('frlg_vermilion_gym.png')
_VG_FLOOR = {(222, 222, 148), (189, 180, 106), (205, 197, 123)}
from interior import columns  # noqa: E402
_VOID = columns(VG(0x290), {x: (0, 0, 0) for x in range(16)})
RULES[0x280] = _VOID                                         # void: FireRed black
RULES.update({
    0x2AD: _VOID,                                            # beside the back room
    0x2AE: VG(0x290), 0x2AF: VG(0x290),                      # its walls' rims
    0x2B0: VG(0x297), 0x2B1: VG(0x297),
    0x2AA: VG(0x292),                                        # wall face
    0x2A7: VG(0x28E), 0x2A8: VG(0x28A), 0x2AB: VG(0x28B),    # partition tops
    0x2A9: VG(0x292), 0x2AC: VG(0x292),                      # their faces
    0x2A4: VG(0x2B9), 0x2A5: VG(0x2BA),                      # statue
    0x2A6: VG(0x2B8),                                        # trash can
})

# Vermilion Gym shares the Game Corner floor and mat; the café's trash can
# stands on the Game Corner floor.
_kind_cache = {}


def _kind(cell):
    key = id(cell.grid)
    if key not in _kind_cache:
        _kind_cache[key] = (cell.grid, any(0x2AD in row for row in cell.grid))
    return 'vg' if _kind_cache[key][1] else 'gc'


def _only(kind):
    return lambda cell: kind if _kind(cell) == kind else None


VARIANTS = {
    0x281: (_only('vg'), {'vg': VG(0x281)}),
    0x293: (_only('vg'), {'vg': VG(0x2A3)}),
    0x2A6: (_only('gc'), {'gc': _on_gc(VG(0x2B8), _VG_FLOOR)}),
}
