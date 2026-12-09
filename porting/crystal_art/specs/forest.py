"""Ilex Forest (pokecrystal gfx/tilesets/forest.png): FireRed forest art."""
from art import SMALL_TREE, G, _module

J = _module('johto')
TREES = {0x280, 0x281, 0x282, 0x283}


def _tree(cell):
    """Crystal's 2x2 trees -> FireRed's 32px forest pieces."""
    here = cell.at(0, 0)
    side = 'L' if here in (0x280, 0x282) else 'R'
    partner = cell.at(1 if side == 'L' else -1, 0) in TREES
    up = cell.at(0, -1) in TREES or cell.outside(0, -1)
    down = cell.at(0, 1) in TREES or cell.outside(0, 1)
    if not partner or (not up and not down):
        return 'single'
    if not up:
        return 'top' + side
    if not down:
        return 'bottom' + side
    return ('upper' if here in (0x280, 0x281) else 'lower') + side


GRASS = G(0x001)
RULES = {
    0x284: GRASS, 0x287: G(0x00D), 0x288: G(0x004),
    0x28C: SMALL_TREE,                                         # small trees
    0x280: G(0x01C), 0x281: G(0x01D), 0x282: G(0x014), 0x283: G(0x015),
    0x285: G(0x12B), 0x286: G(0x123), 0x28B: G(0x12A), 0x28D: G(0x12C),  # pond
    0x28A: G(0x122), 0x28E: G(0x124),
    0x292: G(0x087), 0x296: G(0x087), 0x295: G(0x087),      # ledges
}
_SIDE = lambda cell: 'L' if cell.at(0, 0) in (0x280, 0x282) else 'R'  # noqa: E731
# What the tip of a tree can stand in front of: grass, and also the bushes, the
# tall grass and the foot of the gatehouse wall, so that a tree below one of
# those keeps its pointed top instead of a crown rounded off (which read as a
# tree cut off).
_OPEN = {0x284, 0x287}
_TOPS = _OPEN | {0x28C, 0x288, 0x289, 0x2AB, 0x2AC, 0x2AD, 0x2AE, 0x2AF}
VARIANTS = {q: (J.forest(TREES, _OPEN, _SIDE, tops=_TOPS), J.FOREST_ART) for q in TREES}
VARIANTS[0x284] = J.GRASS_TUFTS

# ---- the Route 34 gatehouse at the forest's north end: Johto house kit ------
from art import A, roof  # noqa: E402
_H = 'johto_house.png'
RULES.update({
    0x29A: roof(A(_H, 0, 0), 'YELLOW'), 0x29B: roof(A(_H, 1, 0), 'YELLOW'), 0x29E: roof(A(_H, 2, 0), 'YELLOW'),
    0x29C: roof(A(_H, 3, 0), 'YELLOW'), 0x29D: roof(A(_H, 4, 0), 'YELLOW'), 0x29F: roof(A(_H, 5, 0), 'YELLOW'),
    0x2A2: A(_H, 0, 1), 0x2A3: A(_H, 7, 1), 0x2A7: A(_H, 6, 1),
    0x2A4: A(_H, 0, 2), 0x2A5: A(_H, 7, 1), 0x2A6: A(_H, 7, 1), 0x2A8: A(_H, 3, 2),
    0x2A9: A(_H, 0, 2), 0x2AA: A(_H, 1, 2), 0x2AE: A(_H, 3, 2),
    0x2AB: A(_H, 0, 2), 0x2AC: A(_H, 2, 2), 0x2AD: A(_H, 1, 2), 0x2AF: A(_H, 3, 2),
    0x289: GRASS,
})

# ---- sign, thin rock ledges and the Ilex shrine ------------------------------
from art import flat, over, toponly  # noqa: E402
RULES.update({
    0x290: over(GRASS, toponly(G(0x003))),                   # sign
    0x291: over(GRASS, J.LIP_LEFT), 0x294: over(GRASS, J.LIP_LEFT, J.LIP_DOWN),
    0x298: over(GRASS, J.LIP_RIGHT), 0x299: over(GRASS, J.LIP_RIGHT, J.LIP_DOWN),
    0x293: GRASS, 0x297: GRASS,
    0x28F: over(GRASS, A('cut_tree.png', 0, 0)),             # Cut tree (FireRed's)
    # the shrine: a small wooden shrine with a shingle roof (solid) and the stone
    # step in front of it that the player stands on (art/ilex_shrine.png, drawn
    # by make_ilex_shrine.py)
    0x2A0: over(GRASS, A('ilex_shrine.png', 0, 0)), 0x2A1: flat(GRASS, A('ilex_shrine.png', 0, 1)),
})

# Shores: the Ilex pond gets FireRed's rim on every side that meets land.
from art import shore_variants  # noqa: E402
_POND = {0x285, 0x286, 0x28A, 0x28B, 0x28D, 0x28E}
shore_variants(VARIANTS, RULES, _POND, _POND)

# after every rule above exists: the tip variants of the squares in _TOPS
J.add_canopy(VARIANTS, RULES, _TOPS, TREES, _SIDE, tops=_TOPS)
