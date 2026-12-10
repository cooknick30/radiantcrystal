"""Johto 'modern' outdoor tileset (Azalea, Goldenrod, Routes 34-35...).

Every quadrant drawn with the same Crystal tiles as the Johto tileset takes
the Johto art (INHERIT); RULES below cover what only this tileset has.
"""
import os
import sys

from art import G, A, F, over, roof, recolor, toponly, piece, _module, Field, Cell  # noqa: F401

INHERIT = 'johto'
J = _module('johto')
H = J.H

# Goldenrod's yellow brick walls: the house kit's siding in yellow
YELLOW = {(205, 222, 238): (246, 230, 156), (172, 189, 205): (222, 197, 115),
          (148, 164, 180): (197, 164, 90), (246, 246, 255): (255, 246, 205)}


def Y(col, row):
    return recolor(A(H, col, row), YELLOW)


RULES = {
    0x280: G(0x16E), 0x289: G(0x16E), 0x28A: G(0x16E),   # plain paving
    0x288: F('frlg_saffron_city.png', 0x2E9),                   # pink sidewalk
    0x286: J.RULES[0x286], 0x287: J.RULES[0x287],         # trees (other middle tiles)
    # yellow brick walls
    0x299: Y(3, 1), 0x2C0: Y(7, 1),
    0x2B0: Y(0, 1), 0x2C4: Y(0, 1), 0x2B1: Y(6, 1), 0x2C5: Y(6, 1),
    0x29B: Y(1, 1), 0x29C: Y(2, 1), 0x29E: Y(4, 1), 0x29F: Y(5, 1),
    0x29D: Y(0, 2), 0x29A: Y(1, 2), 0x2A0: Y(3, 2),
}

# the forest pieces use the Johto choosers: tree quadrants share their ids.
# TOPS: the squares that can carry the tip of the tree under them, filled in
# after_inherit below, once Johto's art is in place
TOPS = set()
TIP_WATER = set()       # (and the water that can, as Johto's)
VARIANTS = {q: (J.forest(J.TREES, set(), tops=TOPS, water=TIP_WATER), J.FOREST_ART) for q in (0x286, 0x287)}


def after_inherit(rules, variants, mapping):
    """Treetops as in Johto: the tip of a tree column goes on the square above
    it, whatever stands there, except where Johto keeps a rounded crown
    (water's edge, squares that draw on their top layer)."""
    def own(quads):
        return {m for m, pi in mapping.items() if pi in quads}
    TIP_WATER.update(own(J.TIP_WATER))
    skip = own(set(J.TIP_WATER) | {0x2E0} | J._TIP_SKIP)
    skip |= set(variants) - set(rules)      # no art of its own to put the tip on
    J.tips_over(variants, rules, TOPS, J.TREES, skip=skip, hidden=own({0x284, 0x285}), ground=J.GRASS,
                water=TIP_WATER)

    # the tips over the water above this tileset's own trees (Johto's rule sees
    # only the squares the two tilesets draw alike, and these trees are not)
    def wet_at(cell, dx, dy):
        grid = Field([mapping.get(v, -1) for v in row] for row in cell.grid)
        grid.pad = getattr(cell.grid, 'pad', 0)
        return J._wet_at(Cell(grid, cell.W, cell.H, cell.x, cell.y), dx, dy)
    J.water_tips(variants, rules, TIP_WATER, wet_at, J.TREES,
                 J.forest(J.TREES, set(), tops=TOPS, water=TIP_WATER),
                 on={m: J._buoy_rock for m in own({0x28A})})

RULES.update({
    0x295: G(0x16E), 0x297: G(0x16E), 0x298: G(0x16E),      # entrance mats
    0x30E: G(0x16E), 0x30F: G(0x16E), 0x310: G(0x16E),      # street edges
})

# Goldenrod Radio Tower: FireRed Saffron office-building art (as Silph Co.)
def _S(n):
    return F('frlg_saffron_city.png', n)


RULES.update({
    0x2BC: _S(0x295), 0x2BD: _S(0x297), 0x2C3: _S(0x295),   # roofs
    0x2BE: _S(0x298), 0x2BF: _S(0x29C), 0x2C2: _S(0x29A),   # walls and windows
    0x2C6: _S(0x2A0), 0x2C7: _S(0x2A1), 0x2CA: _S(0x2A1), 0x2CB: _S(0x2A4),
    0x2C8: _S(0x2A0), 0x2C9: A('johto_house.png', 2, 2), 0x2CC: _S(0x2A1), 0x2CD: _S(0x2A4),
})


# Square by square the pieces above gave half a roof on the wing, two purple
# bands and a house door. The tower as a whole is FireRed's four-wide Saffron
# office (two roof rows, window rows, the door in its second column, where
# Crystal's is) with the mast standing at the back of the wing's roof. The
# mast keeps the pieces above: its top rows show from Route 35, so they are in
# Violet's tileset too, and new art there costs that tileset colours.
def _paving(c):
    """the paving FireRed's sheet shows behind a roof's back edge."""
    return tuple(c[:3]) in ((0xB4, 0xB4, 0xA4), (0xCD, 0xCD, 0xBD), (0xDE, 0xDE, 0xCD))


def _radio_tower(n):
    kind, piece_id = n >> 12, n & 0xFFF
    art = _S(piece_id)
    if kind == 2:       # the wing's roof where the mast stands behind it (left, right half)
        return over(_S(0x298 if piece_id == 0x295 else 0x29C), keep(art, lambda c: not _paving(c)))
    if kind == 3:       # the wing's roof with the street behind it
        return over(J.DIRT, keep(art, lambda c: not _paving(c)))
    return art


from art import room_variants, gym_front, keep  # noqa: E402

room_variants(RULES, VARIANTS, {}, 'radio_tower', '''
2BC 2BD  .   .
2BE 2BF  .   .
2BE 2BF  .   .
2BE 2BF  .   .
2BE 2BF  .   .
2BE 2BF  .   .
2BE 2BF 2C3 2BD
2BE 2C2 2C2 2BF
2BE 2C2 2C2 2BF
2BE 2C2 2C2 2BF
2C6 2C7 2CA 2CB
2C8 2C9 2CC 2CD
''', '''
 .    .    .    .
 .    .    .    .
 .    .    .    .
 .    .    .    .
 .    .    .    .
 .    .    .    .
2295 2296 3296 3297
2A5  2A6  28F  2A7
298  299  29B  29C
298  299  29B  29C
2BE  2BF  2AF  29C
2AE  284  28C  2A4
''', _radio_tower)

# Goldenrod Gym: FireRed's gym front (art/frlg_gym.png), door on the left
room_variants(RULES, VARIANTS, {}, 'gym', '''
2AA 2AB 2AB 2AB 2AB 2AE
2AC 2AD 2AD 2AD 2AD 2AF
2B3 2B4 2B5 2A9 2B6 2B7
2A3 2A4 2A7 2A4 2A4 2A6
''', '''
00 1052 03 04 05 06
20 1252 23 24 25 26
30 1352 33 34 35 36
40 1452 43 44 45 46
''', gym_front)


# ---- last GBC pieces ----------------------------------------------------------
_MC = 'johto_mart_center.png'
RULES.update({
    0x2D1: A(_MC, 2, 3, dx=8, dy=-4),                                    # MART sign
    # Azalea's thatched roofs (Kurt's house, the Day-Care)
    0x28B: roof(A(H, 0, 0)), 0x28C: roof(A(H, 1, 0)), 0x28F: roof(A(H, 2, 0)),
    0x28D: roof(A(H, 3, 0)), 0x28E: roof(A(H, 4, 0)), 0x290: roof(A(H, 5, 0)),
    # Slowpoke Well and cave mouths
    # (the well is a mound: FireRed's rounded rock on grass, General 0x068-0x07A;
    # its top row comes from the choosers below)
    0x2F3: G(0x070), 0x2F5: G(0x072), 0x2F4: G(0x0A9), 0x30B: G(0x0A9),
    0x2F6: G(0x078), 0x2F8: G(0x07A), 0x2F7: F('frlg_cave.png', 0x284),
    0x303: G(0x078), 0x305: G(0x07A),                       # cliff corners
    # Goldenrod flower-shop planters
    0x2FE: G(0x004), 0x2FF: G(0x004), 0x2FD: G(0x004),
})


# Slowpoke Well: Crystal draws its three by three block with one rock square
# for the left column and the top's middle (0x2F3) and one for the right
# column (0x2F5), which read as a square box. The top row takes the mound's
# rounded top instead.
_WELL = {0x2F3, 0x2F4, 0x2F5}


def _well_left(cell):
    if not cell.outside(0, -1) and cell.at(0, -1) in _WELL:
        return None
    return 'top' if not cell.outside(-1, 0) and cell.at(-1, 0) in _WELL else 'corner'


def _well_right(cell):
    return None if not cell.outside(0, -1) and cell.at(0, -1) in _WELL else 'corner'


VARIANTS[0x2F3] = (_well_left, {'corner': G(0x068), 'top': G(0x069)})
VARIANTS[0x2F5] = (_well_right, {'corner': G(0x06A)})


# ---- roof corners and the radio tower top on the ground around them ---------------
from art import is_sheet_grass, ground_variants  # noqa: E402
_MGRASSY = {0x282, 0x283, 0x284, 0x285, 0x2CE, 0x2D8, 0x2D9, 0x2DF, 0x2E0, 0x2E1, 0x2E2, 0x2E8, 0x2E9, 0x2EA, 0x2EB}
_MDIRTY = {0x2D2, 0x281, 0x2DB, 0x2DC, 0x2DD, 0x2DE, 0x2E3, 0x2E4, 0x2E6, 0x2E7, 0x2F1, 0x295, 0x297, 0x298,
           0x280, 0x289, 0x28A, 0x30E, 0x30F, 0x310, 0x288}
RULES.setdefault(0x2AA, J.RULES[0x2AE])        # house roof corners (the Johto pieces; this
RULES.setdefault(0x2AE, J.RULES[0x2B2])        # tileset's gym variants keep them from inheriting)
ground_variants(VARIANTS, RULES, {0x2AA, 0x2AE, 0x303, 0x28B, 0x28F,
                                  0x2AB, 0x2AC, 0x2AF, 0x2B3, 0x2B7, 0x2A3, 0x2A6},   # gym front
                [('dirt', _MDIRTY, J.DIRT)], grass=G(0x001), grassy=_MGRASSY, pred=is_sheet_grass)


# ---- the steps through a ledge (Azalea, Route 33) ----------------------------------
# Crystal draws white steps where one walks through a ledge: 0x2DA on grass,
# 0x2F2 on a path. Drawn as a ledge piece they read as wall, and the way out
# of the hollow in front of Union Cave was hidden. Here: the ground, and
# stone steps in the ledge's own colours where its lip would run (johto.ledge_steps).
RULES[0x2DA] = J.ledge_steps(G(0x001))
RULES[0x2F2] = J.ledge_steps(J.DIRT)


def _path_steps(cell):
    """the path's grass fringe beside the steps (west, east)."""
    fr = '%d%d' % tuple(not cell.outside(dx, 0) and cell.at(dx, 0) in _MGRASSY for dx in (-1, 1))
    return None if fr == '00' else 'st' + fr


VARIANTS[0x2F2] = (_path_steps, {'st%d%d' % (w, e): J.ledge_steps(J.dirt(False, False, bool(w), bool(e)))
                                 for w in (0, 1) for e in (0, 1) if w or e})


# plain paving and the pink sidewalk: ground a Mart's or Center's wing may cover (art.footprint)
FOOTPRINT_ALLOWED = {0x280, 0x289, 0x28A, 0x288, 0x286, 0x287}   # and its trees
FOOTPRINT_TREES = {0x286, 0x287}


# ---- locked doors --------------------------------------------------------------
# Goldenrod's back-street houses that Crystal draws with a blank front
# (art.locked_doors): the four-square ones the player can walk up to
LOCKED_DOORS = (A(J.H, 2, 2), [(0x2A3, 0x2A4, 0x2A4, 0x2A6)])
