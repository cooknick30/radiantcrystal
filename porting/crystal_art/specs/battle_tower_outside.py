"""Outside the Battle Tower (pokecrystal gfx/tilesets/battle_tower_outside.png):
FireRed trees, grass, paving, cliffs and the Johto house kit for the gate;
the tower is Emerald's Battle Tower, narrowed to Crystal's footprint."""
from art import SMALL_TREE, G, A, E, over, roof, toponly, _module, F, room_variants, _grid

J = _module('johto')
H = J.H
PATH, GRASS = G(0x16E), G(0x001)

RULES = {
    0x281: PATH, 0x289: PATH, 0x28A: PATH, 0x296: PATH,
    0x288: F('frlg_saffron_city.png', 0x2E9),                      # brick walk to the tower
    0x282: GRASS,
    0x2C3: over(PATH, toponly(G(0x003))),                    # sign
    0x297: G(0x0E7),                                         # white fence
    # the hill on the left
    # (0x2C6 top edge, 0x2BB top right corner, 0x2BD right side: the right side
    # was drawn with the rock's front face and the corner with a bottom corner,
    # so the face repeated down two columns)
    0x2BC: G(0x071), 0x2BD: G(0x072), 0x2C6: G(0x069), 0x2BB: G(0x06A),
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
    RULES[_q] = SMALL_TREE
VARIANTS = {q: (J.forest(TREES, {0x281, 0x289, 0x28A, 0x296, 0x282}), J.FOREST_ART) for q in TREES}
VARIANTS[0x282] = J.GRASS_TUFTS

# the hill's upper tier stands on the lower one: its top edge and corner show
# rock above them, not a strip of grass
from art import is_grass  # noqa: E402


def _rock_under(rule):
    """rule (both layers, flattened) with rock top where it shows grass."""
    def f(ctx):
        im, rock = J._flat(rule, ctx), J._flat(G(0x071), ctx).load()
        p = im.load()
        for y in range(16):
            for x in range(16):
                if is_grass(p[x, y]):
                    p[x, y] = rock[x, y]
        return im, None
    return f


_ROCK = {0x2BC, 0x2BD, 0x2C6, 0x2BB}


def _on_rock(dx, dy):
    def f(cell):
        return 'onrock' if not cell.outside(dx, dy) and cell.at(dx, dy) in _ROCK else None
    return f


for _q, _d in ((0x2C6, (0, -1)), (0x2BB, (0, -1)), (0x2BD, (1, 0))):
    VARIANTS[_q] = (_on_rock(*_d), {'onrock': _rock_under(RULES[_q])})


# The tower: Emerald's Battle Tower (Battle Frontier east), columns and rows
# picked to fit Crystal's 10x10 block with the door over Crystal's warps.
_TOWER_Q = '''
2AE 2AF 2AF 2BE 294 295 2C0 2AF 2AF 2B6
2B0 2B1 2B1 2BF 294 295 2C1 2B7 2B7 2B8
28C 28D 28E 28F 294 295 298 28E 299 29A
28C 28D 28E 28F 294 295 298 28E 299 29A
28C 28D 28E 28F 294 295 298 28E 299 29A
28C 28D 28E 28F 294 295 298 28E 299 29A
28C 28D 28E 28F 294 295 298 28E 299 29A
28C 28D 28E 28F 294 295 298 28E 299 29A
29B 29C 29F 2A0 2A3 2A4 2A6 2A7 2AA 2AB
29D 29E 2A1 2A2 2A5 2A5 2A8 2A9 2AC 2AD
'''
_TOWER_A = '''
2D8 2E2 2D4 2D6 2F9 2FA 2FC 2FE 2EA 2B7
2D8 2EA 2D4 2D6 2F9 2FA 2FC 2FE 2EA 2B7
2D8 2E2 2D4 2D6 2F9 2FA 2FC 2FE 2EA 2B7
2D8 2EA 2D4 2D6 2F9 2FA 2FC 2FE 2EA 2B7
2D8 2E2 2D4 2D6 2F9 2FA 2FC 2FE 2EA 2B7
2D8 2EA 2D4 2D6 2F9 2FA 2FC 2FE 2EA 2B7
2D8 2E2 2D4 2D6 2F9 2FA 2FC 2FE 2E2 2B7
2D8 2E2 2DC 2DE 301 302 304 306 2E2 2B7
2E0 2E2 2E4 2E6 321 30A 30C 30E 2E2 2BF
2E8 2EA 2EC 2EE 329 312 314 316 2EA 2C7
'''
_TOWER_BASE = {}
for _qr, _ar in zip(_grid(_TOWER_Q), _grid(_TOWER_A)):
    for _q, _a in zip(_qr, _ar):
        _TOWER_BASE.setdefault(_q, _a)
room_variants(RULES, VARIANTS, _TOWER_BASE, 'tower', _TOWER_Q, _TOWER_A,
              lambda n: E('em_battle_frontier_outside_east.png', n))

J.add_canopy(VARIANTS, RULES, {0x281, 0x289, 0x28A, 0x296, 0x282}, TREES)
