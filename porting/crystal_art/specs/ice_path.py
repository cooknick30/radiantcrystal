"""Ice Path (pokecrystal gfx/tilesets/ice_path.png): FireRed Seafoam Islands art.

The cave squares are drawn like the other caves (cave_autotile): Crystal's
chains of ice rock and the light ground that fills the map around the rooms
become Seafoam's rock with height, a flat top and a face where it drops to
the floor. Floor that can be walked to stays floor, and the sliding ice is
Seafoam's ice. Collision and the ice behaviour come from Crystal, untouched,
so the sliding puzzles play the same.
"""
import os
import sys
from art import F, flat
from cave_autotile import CaveTiler, arch

S = 'frlg_seafoam_islands.png'


def M(n):
    return F(S, n)


def _collisions():
    sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', '..', 'crystal_port'))
    from crystal import Crystal
    import art
    c = Crystal(os.environ.get('POKECRYSTAL', os.path.join(os.path.dirname(__file__), '..', '..', '..', '..', 'pokecrystal')))
    return {i + 0x280: k[1] for i, k in enumerate(art.quad_keys(c, 'ice_path'))}


def _is_hof(q):
    """Hall of Fame pieces (drawn with this tileset too) keep their own art below."""
    return q >= 0x2E7 and not 0x2F9 <= q <= 0x300 and q != 0x304


ALL = _collisions()
COLL = {q: c for q, c in ALL.items() if not _is_hof(q)}
LADDER_UP = 0x288                       # ladder against the rock
LADDER_DOWN = 0x294                     # ladder down a hole in the floor
MOUTH = 0x2AF
EXIT = 0x2E2                            # floor square at the cave's way out
EXIT_MAT = 0x2E4                        # the mat in the rock below it
WARPS = {q for q, c in COLL.items() if c in ('LADDER', 'CAVE', 'WARP_CARPET_DOWN', 'PIT')}

RULES = {}
for q, col in COLL.items():
    if col in ('WALL', 'UP_WALL'):
        RULES[q] = M(0x291)               # rock top (the map pass picks the piece)
    elif col == 'ICE':
        RULES[q] = M(0x359)
    else:
        RULES[q] = M(0x281)               # floor, hop squares, the exit
RULES.update({
    LADDER_UP: M(0x296),
    LADDER_DOWN: M(0x285),
    MOUTH: flat(M(0x299), arch),
    EXIT_MAT: M(0x2C9),
})
for q, col in COLL.items():
    if col == 'PIT':
        RULES[q] = M(0x286)

# Every walkable square but the warps is light ground: floor where it can be
# walked to (from a ladder, hole or the way in), rock where it cannot.
TILER = CaveTiler(M, COLL, light={q for q, c in COLL.items() if c not in ('WALL', 'UP_WALL')} - WARPS,
                  raised=False, exits={MOUTH, EXIT}, on_ground=WARPS, exit_mat=EXIT_MAT, mouth=MOUTH)
ICE = M(0x359)


def on_ice(rule):
    """rule with its floor showing ice instead (rock standing in the ice)."""
    floor = M(0x281)

    def f(ctx):
        b, t = flat(rule)(ctx)
        fl, _ = floor(ctx)
        ice, _ = ICE(ctx)
        out = b.copy()
        p, fp, ip = out.load(), fl.load(), ice.load()
        for y in range(16):
            for x in range(16):
                if p[x, y] == fp[x, y]:
                    p[x, y] = ip[x, y]
        return out, None
    return f


ART = dict(TILER.art)
ART['boulder'] = M(0x282)               # a lone rock in the floor
ART['ledgeW'] = ART['r_mid_side_side']   # a rock ridge to hop over (Seafoam has no raised floor rim)
ART['ledgeE'] = ART['r_mid_side_side']
for _n in [n for n in ART if n[:2] == 'r_'] + ['boulder', 'ledgeS', 'ledgeW', 'ledgeE']:
    ART[_n + '|ice'] = on_ice(ART[_n])


def choose(cell):
    name = TILER.choose(cell)
    if name is None or not name.startswith(('r_', 'ledge')):
        return name
    if name == 'r_thin_side_side':
        name = 'boulder'
    if any(COLL.get(cell.at(dx, dy)) == 'ICE' for dx in (-1, 0, 1) for dy in (-1, 0, 1)
           if (dx or dy) and not cell.outside(dx, dy)):
        name += '|ice'
    return name


VARIANTS = {q: (choose, ART) for q in COLL}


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
