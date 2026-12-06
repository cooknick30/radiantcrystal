"""Kanto outdoor tileset (pokecrystal gfx/tilesets/kanto.png): FireRed art."""
from art import G, A, over, roof, recolor, toponly, piece, _module, template_variants  # noqa: F401

J = _module('johto')
PATH, GRASS = G(0x16E), G(0x001)

RULES = {
    # ground
    0x295: GRASS, 0x28F: GRASS,             # grass (hop down)
    0x291: PATH, 0x2A9: PATH, 0x282: PATH, 0x281: PATH, 0x280: PATH, 0x308: PATH,
    0x296: G(0x00D),                        # tall grass
    0x302: G(0x004), 0x301: G(0x004),       # flowers
    0x2E5: A('brick_paving.png', 0, 0),
    # water
    0x2A6: G(0x12B), 0x2AD: G(0x123), 0x2AE: G(0x12A), 0x2B0: G(0x12C),
    # plateau and cliffs
    0x28C: G(0x071), 0x2BC: G(0x071),
    0x28E: G(0x079), 0x2BE: G(0x072), 0x2C4: G(0x078), 0x2BF: G(0x07A), 0x2D1: G(0x069),
    0x290: G(0x087), 0x2AA: over(PATH, J.LIP_DOWN),   # ledges
    # posts and fences
    0x2A5: G(0x0DF),                        # grey bollards
    0x2AB: G(0x0DE),                        # wooden posts
    # trees
    0x29D: G(0x005),
}


def _forest(cell):
    """Kanto's forest blocks repeat one tree quadrant; use x/y parity for the
    FireRed forest pieces."""
    T = 0x29D
    side = 'L' if cell.x % 2 == 0 else 'R'
    partner = cell.at(1 if side == 'L' else -1, 0) == T
    up = cell.at(0, -1) == T or cell.outside(0, -1)
    down = cell.at(0, 1) == T or cell.outside(0, 1)
    if not partner or (not up and not down):
        return 'single'
    if not up:
        return 'top' + side
    if not down:
        return 'bottom' + side
    return ('upper' if cell.y % 2 == 1 else 'lower') + side


VARIANTS = {
    0x29D: (_forest, J.TREE_ART),
    0x295: J.VARIANTS[0x282],
}


# ---- buildings: the Johto house kit, roofs in each town's Crystal colors ------
H = J.H
RULES.update({
    # four-row buildings (two roof rows, two wall rows)
    0x297: roof(A(H, 0, 0)), 0x298: roof(A(H, 1, 0)), 0x29B: roof(A(H, 2, 0)),
    0x299: roof(A(H, 3, 0)), 0x29A: roof(A(H, 4, 0)), 0x29C: roof(A(H, 5, 0)),
    0x29E: A(H, 0, 1), 0x29F: A(H, 7, 1), 0x2A3: A(H, 6, 1),
    0x2A0: A(H, 0, 2), 0x288: A(H, 1, 2), 0x286: A(H, 2, 2), 0x2A4: A(H, 3, 2),
    # two-row houses (one roof row, one wall row)
    0x283: roof(A(H, 6, 0)), 0x284: roof(A(H, 7, 0)), 0x287: roof(A(H, 8, 0)),
    0x285: A(H, 0, 2), 0x289: A(H, 3, 2), 0x2C9: A(H, 1, 2),
    0x293: A(H, 4, 1), 0x294: A(H, 2, 1),
})
template_variants(VARIANTS, [[0x2B1, 0x2B2, 0x2B2, 0x2B5],
                             [0x2B3, 0x2B4, 0x2B4, 0x2B6],
                             [0x2F6, 0x2F9, 0x2CC, 0x2FB],
                             [0x2CD, 0x286, None, 0x2FF]],
                  {'mart': (0x300, 0), 'pc': (0x2FE, 4)}, 'johto_mart_center.png')
