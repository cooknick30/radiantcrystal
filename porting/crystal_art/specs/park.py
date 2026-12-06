"""National Park (pokecrystal gfx/tilesets/park.png): FireRed outdoor art from
the General tileset (trees, grass, paving, pond, wooden fences)."""
from art import SMALL_TREE, G, E, over, toponly, _module

J = _module('johto')
PATH, GRASS, WATER = G(0x16E), G(0x001), G(0x12B)
POST = G(0x0EA)

RULES = {
    0x284: PATH, 0x2C8: PATH,                                # paving
    0x287: GRASS, 0x2A7: GRASS, 0x2B0: GRASS, 0x2B5: GRASS,  # lawn
    0x2BA: GRASS, 0x2C1: GRASS,
    0x286: G(0x00D), 0x2A0: G(0x00D), 0x2CE: G(0x00D),       # tall grass
    0x2CD: G(0x00D), 0x2CF: G(0x00D), 0x2D8: G(0x00D), 0x2D9: G(0x00D),
    0x2A2: over(PATH, toponly(G(0x003))),                    # signs
    # wooden fences
    0x2A5: G(0x0E6), 0x29C: G(0x0E6),
    0x2A3: POST, 0x29F: POST, 0x2A6: POST, 0x2A1: POST, 0x2A4: POST,
    0x29E: POST, 0x29B: POST, 0x29D: POST,
    # pond
    0x28E: WATER, 0x2D0: WATER, 0x2D1: WATER, 0x2D2: WATER, 0x2D3: WATER,
    0x2D4: WATER, 0x2D5: WATER, 0x2D6: WATER, 0x2D7: WATER,
    0x28C: G(0x123), 0x294: WATER,                           # top and bottom shore
    0x28D: WATER, 0x290: WATER,                              # left and right shore
    0x28B: G(0x120), 0x28F: G(0x121), 0x293: WATER, 0x295: WATER,
    # benches: Emerald's Lilycove bench
    0x296: E('em_lilycove.png', 0x293), 0x297: E('em_lilycove.png', 0x295),
    0x298: PATH, 0x299: PATH,
    0x29A: E('em_lilycove.png', 0x248), 0x2C9: E('em_lilycove.png', 0x288),   # bin, statue
    # flower beds
    0x2A8: G(0x004), 0x2A9: G(0x004), 0x2AC: G(0x004), 0x2AE: G(0x004),
    0x2B6: G(0x004), 0x2B7: G(0x004), 0x2B8: G(0x004), 0x2B9: G(0x004),
    # the gates to Routes 35 and 36, seen from the park: FireRed's gate building
    0x291: PATH, 0x292: PATH,
    0x2BB: G(0x044), 0x2BC: G(0x045), 0x2BF: G(0x046),
    0x2BD: G(0x04C), 0x2BE: G(0x04D), 0x2C0: G(0x04E),
    0x2C2: G(0x183), 0x2C3: G(0x184), 0x2C6: G(0x185),
    0x2C4: G(0x05C), 0x2C5: G(0x189), 0x2C7: G(0x05E),
    0x2CA: G(0x064), 0x2CB: G(0x191), 0x2CC: G(0x066),
}

TREES = {0x280, 0x281, 0x282, 0x283}


def _tree(cell):
    """Crystal's 2x2 park trees as FireRed's forest pieces."""
    q = cell.at(0, 0)
    side = 'L' if q in (0x280, 0x282) else 'R'
    partner = cell.at(1 if side == 'L' else -1, 0) in TREES
    up = cell.at(0, -1) in TREES or cell.outside(0, -1)
    down = cell.at(0, 1) in TREES or cell.outside(0, 1)
    if not partner or (not up and not down):
        return 'single'
    if not up:
        return 'top' + side
    if not down:
        return 'bottom' + side
    return ('upper' if q in (0x280, 0x281) else 'lower') + side


for _q in TREES:
    RULES[_q] = SMALL_TREE
_SIDE = lambda cell: 'L' if cell.at(0, 0) in (0x280, 0x282) else 'R'  # noqa: E731
_PCANOPY = {0x284, 0x2C8, 0x287, 0x2A7, 0x2B0, 0x2B5, 0x2BA, 0x2C1, 0x286, 0x2A0, 0x2CE, 0x2CD, 0x2CF, 0x2D8, 0x2D9}
VARIANTS = {q: (J.forest(TREES, _PCANOPY, _SIDE), J.FOREST_ART) for q in TREES}
VARIANTS[0x287] = J.VARIANTS[0x282]


J.add_canopy(VARIANTS, RULES, _PCANOPY, TREES, _SIDE)
