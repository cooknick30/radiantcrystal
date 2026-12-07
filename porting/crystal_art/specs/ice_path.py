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
    elif col.startswith('HOP_'):
        RULES[q] = FLOOR         # the player hops from here over the lip beyond


def _face(cell):
    below = cell.at(0, 1)
    return 'face' if not cell.outside(0, 1) and below not in WALLS and below in RULES else None


for q in WALLS:
    VARIANTS[q] = (_face, {'face': FACE})


# The Hall of Fame (also drawn with this tileset): FireRed's Hall of Fame,
# the record machine at the top, statues down both sides and the League emblem
# where Lance stops.
from art import FR, room_variants, _grid   # noqa: E402

_HOF_Q = '''
2E8 2E8 2E8 2E9 2EB 2EC 2EF 2E8 2E8 2E8
2E7 2E7 2E7 2EA 2ED 2EE 2F0 2E7 2E7 2E7
2E7 2E7 2E7 2F1 2F3 2F4 2F7 2E7 2E7 2E7
2E7 2E7 2E7 2F2 2F5 2F6 2F8 2E7 2E7 2E7
2E7 2E7 2E7 2E7 2E7 2E7 301 2E7 2E7 2E7
2E7 2E7 2E7 2E7 2E7 2E7 302 2E7 2E7 2E7
2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7
2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7
2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7
2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7
2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7
2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7
2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7 2E7
2E7 2E7 2E7 2E7 303 303 2E7 2E7 2E7 2E7
'''
_HOF_A = '''
289 28A 28B 28C 2A0 2A1 2A2 28D 28E 288
291 292 293 294 2A8 2A9 2AA 295 296 290
2AB 2B1 2B4 2A3 2A5 2A6 2A7 2A4 2B4 2AC
2AB 2B0 2B5 2B0 2AD 2AE 2AF 2B0 2B5 2AC
2AB 2B0 2B6 2B0 2B0 2B0 2B4 2B0 2B6 2AC
2AB 2B0 2B0 2B0 2B0 2B0 2B6 2B0 2B0 2AC
2AB 2B0 2B4 2B0 2C0 2C1 2C2 2B0 2B4 2AC
2AB 2B0 2B5 2B0 2C3 2C4 2C5 2B0 2B5 2AC
2AB 2B0 2B6 2B0 2BC 2BD 2BE 2B0 2B6 2AC
2AB 2B0 2B0 2B0 2B0 2B0 2B0 2B0 2B0 2AC
2AB 2B0 2B4 2B0 2B0 2B0 2B0 2B0 2B4 2AC
2AB 2B0 2B5 2B0 2B0 2B0 2B0 2B0 2B5 2AC
2AB 2B0 2B6 2B0 2B0 2B0 2B0 2B0 2B6 2AC
2B8 2B0 2B0 2B0 2B0 2B0 2B0 2B0 2B0 2B9
'''
_HOF_BASE = {0x2E7: 0x2B0, 0x2E8: 0x28A, 0x303: 0x2B0}
for _qr, _ar in zip(_grid(_HOF_Q), _grid(_HOF_A)):
    for _q, _a in zip(_qr, _ar):
        _HOF_BASE.setdefault(_q, _a)
room_variants(RULES, VARIANTS, _HOF_BASE, 'hall_of_fame', _HOF_Q, _HOF_A, FR('frlg_hall_of_fame.png'))


# the square hopped over (art.ledge_jumps) shows the lip, facing the jump
JUMP_ART = {'S': over(FLOOR, piece(G(0x087), _LIP, at=(0, 9))),
            'W': over(FLOOR, piece(G(0x087), _LIP, at=(0, 0), rotate=-90)),
            'E': over(FLOOR, piece(G(0x087), _LIP, at=(9, 0), rotate=90))}
