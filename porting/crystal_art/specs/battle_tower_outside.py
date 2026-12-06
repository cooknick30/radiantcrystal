"""Outside the Battle Tower (pokecrystal gfx/tilesets/battle_tower_outside.png):
FireRed trees, grass, paving, cliffs and the Johto house kit for the gate.
The tower itself keeps Crystal's art."""
from art import G, A, over, roof, toponly, _module

J = _module('johto')
H = J.H
PATH, GRASS = G(0x16E), G(0x001)

RULES = {
    0x281: PATH, 0x289: PATH, 0x28A: PATH, 0x296: PATH,
    0x288: A('brick_paving.png', 0, 0),                      # brick walk to the tower
    0x282: GRASS,
    0x2C3: over(PATH, toponly(G(0x003))),                    # sign
    0x297: G(0x0E7),                                         # white fence
    # the hill on the left
    0x2BC: G(0x071), 0x2BD: G(0x079), 0x2C6: G(0x069), 0x2BB: G(0x078),
    0x290: G(0x068), 0x291: G(0x06A), 0x292: G(0x078), 0x293: G(0x07A),
    # the gate house to Route 40
    0x2CE: roof(A(H, 0, 0)), 0x2B9: roof(A(H, 1, 0)), 0x2D0: roof(A(H, 2, 0)),
    0x2CF: roof(A(H, 3, 0)), 0x2BA: roof(A(H, 4, 0)), 0x2D1: roof(A(H, 5, 0)),
    0x2D2: A(H, 0, 1), 0x2B2: A(H, 3, 1), 0x2B3: A(H, 3, 1), 0x2D4: A(H, 6, 1),
    0x2D3: A(H, 0, 2), 0x2B4: A(H, 2, 2), 0x2B5: A(H, 1, 2), 0x2D5: A(H, 3, 2),
}

TREES = {0x286, 0x287, 0x2C2}


def _tree(cell):
    side = 'L' if cell.x % 2 == 0 else 'R'
    partner = cell.at(1 if side == 'L' else -1, 0) in TREES
    up = cell.at(0, -1) in TREES or cell.outside(0, -1)
    down = cell.at(0, 1) in TREES or cell.outside(0, 1)
    if not partner or (not up and not down):
        return 'single'
    if not up:
        return 'top' + side
    if not down:
        return 'bottom' + side
    return ('upper' if cell.y % 2 == 0 else 'lower') + side


for _q in TREES:
    RULES[_q] = G(0x005)
VARIANTS = {q: (_tree, J.TREE_ART) for q in TREES}
VARIANTS[0x282] = J.VARIANTS[0x282]
