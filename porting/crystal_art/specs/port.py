"""Cerulean Gym and the port interiors (pokecrystal gfx/tilesets/port.png):
FireRed Cerulean Gym art."""
from art import FR, G

CG = FR('frlg_cerulean_gym.png')
RULES = {
    0x283: G(0x12B), 0x285: G(0x12B), 0x2B0: G(0x12B),       # water (animated)
    0x286: CG(0x2B2), 0x284: CG(0x2B2),                      # walkways
    0x2AA: CG(0x281), 0x288: CG(0x281),                      # tiled floor
    0x281: CG(0x28E),                                        # wall
    0x2AB: CG(0x2D0), 0x2AC: CG(0x2D2),                      # statue
}

# ---- the S.S. Aqua at the Olivine / Vermilion piers ------------------------------
# Crystal's ship tiles, recoloured toward FireRed's S.S. Anne (white hull, navy
# trim) and set on the FireRed sea instead of the GBC water around them.
from art import crystal_object  # noqa: E402
SHIP = set(range(0x28D, 0x2A8)) - {0x2A8}
_SHIP_COLORS = {(222, 255, 222): (248, 248, 248), (115, 139, 255): (120, 160, 232),
                (57, 90, 123): (56, 80, 136), (57, 57, 57): (40, 40, 56),
                (189, 189, 255): (200, 216, 248), (148, 156, 255): (120, 160, 232), (106, 98, 255): (72, 104, 184)}
_GBC_WATER = {(189, 189, 255), (148, 156, 255), (106, 98, 255)}
for _q in SHIP:
    RULES.setdefault(_q, crystal_object(G(0x12B), _SHIP_COLORS, _GBC_WATER))

# ---- the piers outdoors (Olivine Port, Vermilion Port) ---------------------------
# Crystal stands a mooring post (0x281, solid) on every water square beside the
# piers and lays brick (0x284 the deck, 0x286/0x28C the gangway) to walk on.
# Here the posts are wooden piles standing in the sea, so a square that blocks
# looks like one, and the walks are wooden planks with a beam along every open
# edge. Both are drawn here from scratch (no sheet). The stone floor by the
# stairs (0x288, 0x2AF) is the only land: the water and the piles beside it
# take FireRed's rim.
from PIL import Image  # noqa: E402
from art import shore_variants  # noqa: E402

POST = 0x281
DECK, GANGWAY = {0x284}, {0x286, 0x28C}
_WOOD = {'hi': (232, 200, 136), 'mid': (200, 160, 96), 'lo': (168, 124, 68), 'seam': (120, 84, 44),
         'beam': (96, 64, 32), 'dark': (64, 44, 24), 'foam': (184, 216, 248)}


def _planks(across):
    """16x16 of boards, 8 pixels wide, lying across the walk (across=True: seams run east-west)."""
    im = Image.new('RGBA', (16, 16))
    p = im.load()
    for a in range(16):          # along the seams' normal
        for b in range(16):
            k = a % 8
            c = 'seam' if k == 7 else 'hi' if k == 0 else 'lo' if k == 6 else 'mid'
            if c == 'mid' and (a * 5 + b * 3) % 11 == 0:
                c = 'lo'         # a little grain
            p[(b, a) if across else (a, b)] = _WOOD[c] + (255,)
    return im


def _plank_piece(across, edge):
    def f(ctx):
        im = _planks(across)
        p = im.load()
        for i in range(16):
            if 'n' in edge:
                p[i, 0] = _WOOD['beam'] + (255,)
                p[i, 1] = _WOOD['hi'] + (255,)
            if 'w' in edge:
                p[0, i] = _WOOD['beam'] + (255,)
                p[1, i] = _WOOD['seam'] + (255,)
            if 'e' in edge:
                p[15, i] = _WOOD['beam'] + (255,)
                p[14, i] = _WOOD['seam'] + (255,)
        if 's' in edge:              # the pier's side, seen from the front
            for i in range(16):
                p[i, 12] = _WOOD['seam'] + (255,)
                p[i, 13] = _WOOD['beam'] + (255,)
                p[i, 14] = _WOOD['beam'] + (255,)
                p[i, 15] = _WOOD['dark'] + (255,)
        return im, None
    return f


def _post_art():
    """A wooden pile standing in the water: round top, short shaft, a ripple at its foot."""
    im = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
    rows = {            # y: (x0, x1, colours left to right by zone)
        3: (6, 9, 'beam'), 4: (5, 10, 'hi'), 5: (4, 11, 'hi'), 6: (4, 11, 'mid'), 7: (4, 11, 'mid'),
        8: (4, 11, 'lo'), 9: (4, 11, 'lo'), 10: (4, 11, 'lo'), 11: (4, 11, 'seam'), 12: (5, 10, 'seam'),
    }
    p = im.load()
    for y, (x0, x1, c) in rows.items():
        for x in range(x0, x1 + 1):
            p[x, y] = _WOOD[c] + (255,)
        p[x0, y] = _WOOD['beam'] + (255,)
        p[x1, y] = _WOOD['beam'] + (255,)
    for x in range(6, 10):           # the ring of the cut top
        p[x, 5] = _WOOD['mid'] + (255,)
    for x in range(5, 11):           # under the rim of the top
        p[x, 7] = _WOOD['beam'] + (255,)
    for x in (9, 10):                # the shaft's dark side
        for y in (8, 9, 10):
            p[x, y] = _WOOD['seam'] + (255,)
    for x in range(6, 10):
        p[x, 12] = _WOOD['beam'] + (255,)
    for x in (2, 3, 12, 13):         # ripple
        p[x, 12] = _WOOD['foam'] + (255,)
    for x in range(4, 12):
        p[x, 13] = _WOOD['foam'] + (255,)
    return im


def _posted(rule):
    """rule (a water square, with or without a rim) with a pile standing in it."""
    def f(ctx):
        b, t = rule(ctx)
        t = t.convert('RGBA').copy() if t is not None else Image.new('RGBA', (16, 16), (0, 0, 0, 0))
        t.alpha_composite(_post_art())
        return b, t
    return f


_WATER = {0x283, 0x285, 0x2B0}
_WALKS = DECK | GANGWAY
_JOINED = _WALKS | SHIP | {0x288, 0x2AF}       # no beam where the planks run on
VARIANTS = {}
shore_variants(VARIANTS, RULES, _WATER | {POST},
               _WATER | {POST} | SHIP | _WALKS | {0x287, 0x289, 0x28A, 0x28B, 0x299, 0x29A, 0x29D, 0x29E, 0x2A1, 0x2A2})
RULES[POST] = _posted(RULES[POST])
VARIANTS[POST] = (VARIANTS[POST][0], {_n: _posted(_r) for _n, _r in VARIANTS[POST][1].items()})


def _plank_choose(cell):
    edge = ''.join(d for d, (dx, dy) in (('n', (0, -1)), ('s', (0, 1)), ('w', (-1, 0)), ('e', (1, 0)))
                   if not cell.outside(dx, dy) and cell.at(dx, dy) not in _JOINED)
    return 'planks_' + edge if edge else None


for _q in _WALKS:
    RULES[_q] = _plank_piece(_q in GANGWAY, '')
    VARIANTS[_q] = (_plank_choose, {'planks_' + ''.join(d for i, d in enumerate('nswe') if _m >> i & 1):
                                    _plank_piece(_q in GANGWAY, ''.join(d for i, d in enumerate('nswe') if _m >> i & 1))
                                    for _m in range(1, 16)})

# ---- gangway ends, the Cerulean Gym mat, stairs to the passage ---------------
from art import flat, piece  # noqa: E402
_SC = FR('frlg_silph_co.png')
RULES.update({
    0x2AD: FR('frlg_lab.png')(0x291), 0x2AE: FR('frlg_lab.png')(0x291),   # exit mat
    0x2AF: flat(piece(_SC(0x352), (8, 0, 16, 16)), piece(_SC(0x353), (0, 0, 8, 16), (8, 0))),   # stairs down
})
