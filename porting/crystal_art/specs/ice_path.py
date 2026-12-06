"""Ice Path (pokecrystal gfx/tilesets/ice_path.png): FireRed Seafoam Islands
art, picked by each quadrant's collision. Rock above walkable ground shows
Seafoam's rock face."""
import os
import sys
from art import F, G, over, piece

S = 'frlg_seafoam_islands.png'


def M(n):
    return F(S, n)


FLOOR, ROCK, FACE, ICE = M(0x281), M(0x2A7), M(0x2C4), M(0x359)
_LIP = (0, 9, 16, 16)


def _collisions():
    sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', '..', 'crystal_port'))
    from crystal import Crystal
    import art
    c = Crystal(os.environ.get('POKECRYSTAL', os.path.join(os.path.dirname(__file__), '..', '..', '..', '..', 'pokecrystal')))
    return {i + 0x280: k[1] for i, k in enumerate(art.quad_keys(c, 'ice_path'))}


COLL = _collisions()
RULES, VARIANTS = {}, {}
WALLS = set()
for q, col in COLL.items():
    if q >= 0x2E7 and q != 0x304:          # Hall of Fame pieces keep Crystal's art
        continue
    if col in ('FLOOR', 'PIT'):
        RULES[q] = FLOOR
    elif col == 'ICE':
        RULES[q] = ICE
    elif col in ('WALL', 'UP_WALL'):
        RULES[q] = ROCK
        WALLS.add(q)
    elif col == 'LADDER':
        RULES[q] = M(0x28E)
    elif col == 'CAVE':
        RULES[q] = M(0x286)
    elif col.startswith('HOP_DOWN'):
        RULES[q] = over(FLOOR, piece(G(0x087), _LIP, at=(0, 9)))
    elif col == 'HOP_LEFT':
        RULES[q] = over(FLOOR, piece(G(0x087), _LIP, at=(0, 0), rotate=-90))
    elif col == 'HOP_RIGHT':
        RULES[q] = over(FLOOR, piece(G(0x087), _LIP, at=(9, 0), rotate=90))


def _face(cell):
    below = cell.at(0, 1)
    return 'face' if not cell.outside(0, 1) and below not in WALLS and below in RULES else None


for q in WALLS:
    VARIANTS[q] = (_face, {'face': FACE})
