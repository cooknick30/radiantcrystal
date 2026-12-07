"""Olivine Lighthouse and the Fast Ship (pokecrystal gfx/tilesets/lighthouse.png):
Emerald Battle Pyramid stonework turned lighthouse grey, and S.S. Tidal cabins."""
from art import E, F, FR, over

PY = 'em_battle_pyramid.png'
SHIP = 'em_inside_ship.png'


def grey(rule, k=1.0):
    """Sandstone -> blue-grey lighthouse stone, keeping the shading (k darkens)."""
    def f(ctx):
        b, t = rule(ctx)
        b = b.copy()
        px = b.load()
        for y in range(16):
            for x in range(16):
                r, g, bl, a = px[x, y]
                v = int((r * 3 + g * 5 + bl * 2) // 10 * k)
                px[x, y] = (int(v * 0.82), int(v * 0.86), min(255, int(v * 0.96) + 8), a)
        return b, t
    return f


from interior import tone, boxes, rows_from, key_out, solid  # noqa: E402

# Crystal's lighthouse: dark stone blocks (wall tops), pale stone faces with
# sea windows, and a light cobbled floor.
TOP = tone(E(PY, 0x258), (40, 48, 64), (150, 160, 180))
FACE = tone(E(PY, 0x249), (72, 80, 96), (196, 204, 216), 1.6)
FLOOR = tone(F('frlg_mt_ember.png', 0x281), (88, 96, 104), (224, 228, 232), 1.2)
_GLASS = (112, 184, 232)
WINDOW = boxes(FACE, [(2, 2, 13, 12, (56, 64, 80)), (3, 3, 12, 11, _GLASS), (3, 8, 12, 11, (64, 136, 200)),
                      (7, 3, 8, 11, (56, 64, 80)), (3, 7, 12, 7, (56, 64, 80)), (4, 4, 5, 5, (232, 244, 255))])
# ---- Fast Ship (and Amphy's room on 6F): S.S. Anne carpet, beds and
# wood, S.S. Tidal walls and tables -------------------------------------------
SS = FR('frlg_ss_anne.png')
CARPET = SS(0x324)
WOOD = SS(0x298)
_TIDAL_BG = [(222, 123, 82)]


def _table(part):
    """Tidal's white two-square table stretched to any height (part: top,
    mid, bot; left or right half) on the S.S. Anne carpet."""
    half, n = part[-1], (0x264 if part[-1] == 'L' else 0x265)

    def f(ctx):
        from PIL import Image
        src, _ = E(SHIP, n)(ctx)
        src = src.convert('RGBA')
        out = Image.new('RGBA', (16, 16))
        kind = part[:-1]
        for y in range(16):
            sy = y if (kind == 'top' and y < 8) or (kind == 'bot' and y >= 8) else 8
            out.paste(src.crop((0, sy, 16, sy + 1)), (0, y))
        px = out.load()
        for y in range(16):
            for x in range(16):
                if px[x, y][:3] in _TIDAL_BG:
                    px[x, y] = (0, 0, 0, 0)
        b, _ = CARPET(ctx)
        b = b.convert('RGBA').copy()
        b.alpha_composite(out)
        return b, None
    return f


WALL_TOP = E(SHIP, 0x240)
WALL = rows_from(E(SHIP, 0x221), E(SHIP, 0x240), range(0, 4))
_RIM, _GL, _HI = (74, 74, 98), (112, 184, 232), (232, 244, 255)
PORTHOLE = boxes(WALL, [(4, 0, 11, 8, _RIM), (5, 1, 10, 7, _GL), (6, 2, 7, 3, _HI)])
DOOR = boxes(WALL, [(3, 0, 12, 15, (74, 58, 41)), (4, 1, 11, 15, (172, 90, 57)), (5, 2, 10, 6, (205, 123, 82)),
                    (5, 9, 10, 14, (205, 123, 82)), (10, 8, 10, 8, (255, 222, 98))])
VOID = solid((56, 56, 56))
STOOL = over(CARPET, key_out(SS(0x334), [(131, 180, 49), (172, 205, 49)]))

WALLS = (0x2A6, 0x299, 0x2A1, 0x2A2, 0x2A3, 0x281, 0x284, 0x29A, 0x2A0)
RULES = {q: TOP for q in WALLS}
RULES.update({
    0x2C1: FACE,                                             # wall face above the floor
    0x2A7: WINDOW,                                           # window in the outer wall
    0x29B: FLOOR, 0x2AC: FLOOR, 0x2AD: FLOOR,                # stone floor
    0x28A: CARPET, 0x29C: SS(0x309), 0x29D: SS(0x311),       # cabin carpet, beds
    0x28D: STOOL,
    0x28B: _table('topL'), 0x28C: _table('topR'),            # tables
    0x2A8: _table('midL'), 0x2A9: _table('midR'), 0x2AA: _table('midL'), 0x2AB: _table('midR'),
    0x2AE: _table('botL'), 0x2AF: _table('botR'),
    0x286: WOOD, 0x2A4: WOOD, 0x296: WOOD, 0x297: VOID, 0x298: VOID,   # decks
    0x287: WALL_TOP, 0x28F: WALL_TOP, 0x294: WALL_TOP,       # cabin walls
    0x289: WALL, 0x290: WALL, 0x295: WALL, 0x288: PORTHOLE, 0x28E: DOOR,
    0x282: VOID, 0x283: VOID, 0x285: VOID,                   # the hull's outline
})


def _face(cell):
    below = cell.at(0, 1)
    return 'face' if not cell.outside(0, 1) and below not in WALLS and below != 0x280 and below != 0x2C1 else None


VARIANTS = {q: (_face, {'face': FACE}) for q in (0x2A6,)}


def _hull(cell):
    # 0x281/0x284 are B1F partition corners and 1F hull corners
    return None if not cell.outside(0, 1) and cell.at(0, 1) == 0x2A1 else 'hull'


VARIANTS.update({q: (_hull, {'hull': VOID}) for q in (0x281, 0x284)})
