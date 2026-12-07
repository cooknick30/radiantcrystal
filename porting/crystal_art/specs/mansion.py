"""Celadon Mansion (pokecrystal gfx/tilesets/mansion.png): FireRed Celadon
Condominiums art (gTileset_Building + CeladonCondominiums), roof included."""
from art import FR, room_variants

M = FR('frlg_condominiums.png')


def _bar(face=False, cap=False):
    """The one-square partition between the room and the hall, drawn as a
    solid wall top in the grey of the walls around it (FireRed's partitions
    are two squares thick, white trims around the void, which squeezed into
    one square read as a track or a white bar). Its south end shows the
    wall's face (0x291) under an edge."""
    O, W = (82, 82, 106, 255), (255, 255, 255, 255)
    L, A, D = (238, 238, 246, 255), (205, 205, 213, 255), (172, 172, 164, 255)
    row = [O, W] + [L] * 2 + [A] * 9 + [D] * 2 + [O]

    def f(ctx):
        from PIL import Image
        out = Image.new('RGBA', (16, 16))
        p = out.load()
        for y in range(16):
            for x in range(16):
                p[x, y] = row[x]
        if face:
            for x in range(16):
                p[x, 3] = O
            out.paste(M(0x291)(ctx)[0].convert('RGBA').crop((0, 3, 16, 16)), (0, 4))
            p = out.load()
            for y in range(4, 16):
                p[0, y] = p[15, y] = O
        return out, None
    return f


RULES, VARIANTS = {}, {}
RULES.update({0x28B: _bar(cap=True), 0x289: _bar(), 0x288: _bar(), 0x28A: _bar(face=True)})   # partition

BASE = {
    0x282: 0x281, 0x283: 0x281,                              # room and hallway carpet
    0x284: 0x291, 0x286: 0x291, 0x287: 0x291,                # walls (no room for the window on a one-square wall)
    0x285: 0x017, 0x29C: 0x006,                              # stairs up, down
    0x29D: 0x2E4,                                            # door
    0x28C: 0x2E9,                                            # exit mat
    0x28D: 0x2ED, 0x28F: 0x2F5,                              # bookshelf
    0x28E: 0x293, 0x290: 0x2B5,                              # phone, cabinet
    0x295: 0x2D1,                                            # plant
    0x291: 0x2CD, 0x292: 0x2CF, 0x293: 0x2DD, 0x294: 0x2DF,  # table
    0x296: 0x296, 0x297: 0x297, 0x298: 0x29E, 0x299: 0x29F,  # computer desks
    0x29A: 0x099, 0x29B: 0x2B5,                              # boxes
    0x281: 0x328,                                            # sky around the roof
    0x29F: 0x306, 0x2A4: 0x306, 0x2B6: 0x322, 0x29E: 0x321,  # roof
    0x2A5: 0x337, 0x2A6: 0x33F, 0x2A0: 0x33C, 0x2A1: 0x33E,
}

# the stair houses are three squares wide in Crystal, FireRed's two: a
# potted plant on the roof fills the third (it was an invisible wall)
from art import over  # noqa: E402
from interior import key_out  # noqa: E402
_PLANT = over(M(0x307), key_out(M(0x2D1), [(65, 98, 156), (90, 123, 180)]))


def _roof_make(n):
    return _PLANT if n == 0xF50 else M(n)


room_variants(RULES, VARIANTS, BASE, 'roof', '''
2A8 2AA 2AE 2A7 2A7 2A8 2AA 2AB
2A9 2AC 2AF 29F 29F 2A9 2AC 2AD
29E 29F 29F 29F 2A4 2A5 29F 2B6
29E 291 2B5 292 2A4 2A5 29F 2B6
29E 2B0 2B2 2B3 2A4 2A5 29F 2B6
29E 2B1 29D 2B4 2A4 2A5 29F 2B6
29E 29F 29F 29F 2A4 2A5 29F 2B6
2A0 2A1 2A1 2A1 2A1 2A6 29F 2B6
29E 29F 29F 29F 29F 29F 29F 2B6
2A0 2A1 2A1 2A1 2A1 2A1 2A1 2B7
''', '''
319 30C 30D 320 320 320 30C 30D
F50 314 315 307 307 F50 314 315
321 306 306 306 306 337 306 322
321 31D 31E 31F 306 337 306 322
321 330 331 333 306 337 306 322
321 338 339 33B 306 337 306 322
321 306 306 306 306 337 306 322
33C 33E 33D 33E 33D 33F 306 322
321 30F 30F 30F 30F 30F 306 322
329 320 320 320 320 320 320 32A
''', _roof_make)

# shelves come in pairs
def _pair(cell):
    return 'right' if cell.at(-1, 0) in (0x28D, 0x28F) else None

VARIANTS[0x28D] = (_pair, {'right': M(0x2EE)})
VARIANTS[0x28F] = (_pair, {'right': M(0x2F6)})


# ---- 1F-3F laid out like FireRed's Condominiums ---------------------------
# Crystal's back wall is one square tall, FireRed's two: the frame above the
# room (art.ceiling_row) holds the wall's upper half. FireRed's staircases
# are two squares wide and three tall, walked onto from the side; Crystal
# has each staircase one square wide in the back wall, walked onto from
# below, up and down side by side in a corner. Each staircase here keeps
# FireRed's width and its pixels: it stands on the wall's two rows, the
# square the player walks onto and the one beside it (the outer staircase
# of a corner into the frame column, a plant on the square below that; the
# inner one over the wall, on the right over the partition's head, which
# starts a row lower for it). To fit the two rows the flight up loses nine
# rows of its bars' length and its skirting, the well down six rows of its
# steps' feet and its base: whole rows of plain colour, so nothing in them
# is resampled. FireRed's desks are three by three; Crystal's are two wide
# over a row of chairs: the desk keeps its computer and drops its book, its
# top over the square above and its legs on the chairs' row. The door is
# FireRed's, two squares wide, centred on Crystal's. (A template names its
# whole ceiling row: a matched template leaves the squares it does not name
# to no chooser at all, which in the frame means the border.)
from PIL import Image  # noqa: E402
from art import CEIL, ceiling_row, hflip  # noqa: E402
from interior import straddle  # noqa: E402

_CARPET = [(65, 98, 156), (90, 123, 180), (115, 156, 197)]


def _tile(n, ctx):
    b, t = M(n)(ctx)
    im = b.convert('RGBA').copy()
    if t is not None:
        im.alpha_composite(t.convert('RGBA'))
    return im


def _block(rows, ctx):
    out = Image.new('RGBA', (16 * len(rows[0]), 16 * len(rows)))
    for r, row in enumerate(rows):
        for c, n in enumerate(row):
            out.paste(_tile(n, ctx), (c * 16, r * 16))
    return out


def _keyed(img, colors=_CARPET):
    img = img.copy()
    p = img.load()
    for y in range(img.height):
        for x in range(img.width):
            if p[x, y][:3] in colors:
                p[x, y] = (0, 0, 0, 0)
    return img


def _squares(make_img, w, h, base=None, top=False, flip=False):
    """Rules for the w x h squares of the picture make_img(ctx) returns, laid
    over base (a rule) if given; with top, the picture goes on the top layer."""
    cache = {}

    def img(ctx):
        if 'i' not in cache:
            i = make_img(ctx)
            cache['i'] = i.transpose(Image.FLIP_LEFT_RIGHT) if flip else i
        return cache['i']

    def square(sx, sy):
        def f(ctx):
            part = img(ctx).crop((sx * 16, sy * 16, sx * 16 + 16, sy * 16 + 16))
            if base is None:
                return part, None
            b = _tile_rule(base[sy] if isinstance(base, list) else base, ctx)
            if top:
                return b, part
            b.alpha_composite(part)
            return b, None
        return f
    return [[square(x, y) for x in range(w)] for y in range(h)]


def _tile_rule(rule, ctx):
    b, t = rule(ctx)
    b = b.convert('RGBA').copy()
    if t is not None:
        b.alpha_composite(t.convert('RGBA'))
    return b


_EDGE = (82, 82, 106, 255)      # FireRed's outline


def _cut(rows, ctx):
    """FireRed's picture of a staircase (its squares in rows, the first of
    them on the wall) without the wall and the carpet behind it."""
    img = _keyed(_block(rows, ctx))
    wall = _tile(0x291, ctx).load()
    p = img.load()
    for x in range(img.width):
        for y in range(16):
            if p[x, y] == wall[x % 16, y]:
                p[x, y] = (0, 0, 0, 0)
        ys = [y for y in range(img.height) if p[x, y][3]]
        for y in range(ys[0], ys[-1]) if ys else ():      # an outline the wall shares
            if not p[x, y][3]:
                p[x, y] = _EDGE
    return img


# the flight up, rising to the left (FireRed 2F's): 32 x 32
def _up(ctx):
    src = _cut([[0x300, 0x301], [0x308, 0x309], [0x310, 0x311]], ctx).load()
    out = Image.new('RGBA', (32, 32))
    q = out.load()
    for x in range(32):
        col = [src[x, y] for y in range(40)]                    # down to the skirting
        top = next(y for y in range(40) if col[y][3])
        col = col[top:top + 3] + col[top + 12:] + [_EDGE]       # the bar's cap, the bar nine rows shorter, an edge
        for y, c in enumerate(col):
            q[x, 32 - len(col) + y] = c
    return out


# the same flight where its high end stands free on the wall (FireRed's is
# always at the room's edge): an edge down that end, the rest a pixel along
def _up_free(ctx):
    src = _up(ctx)
    out = Image.new('RGBA', (32, 32))
    out.paste(src.crop((0, 0, 31, 32)), (1, 0))
    q = out.load()
    for y in range(1, 32):
        q[0, y] = _EDGE
    return out


# the well down, its steps falling to the right, its post there (FireRed 2F's): 32 x 32
def _down(ctx):
    src = _cut([[0x291, 0x305], [0x30C, 0x30D], [0x314, 0x315]], ctx).load()
    out = Image.new('RGBA', (32, 32))
    q = out.load()
    for j, y in enumerate(list(range(6, 32)) + list(range(38, 44))):   # six rows of the steps' feet and the base left out
        for x in range(32):
            q[x, j] = src[x, y]
    for x in range(27, 32):                                     # the post five rows shorter, under the moulding
        cap = q[x, 0]
        for y in range(5):
            q[x, y] = (0, 0, 0, 0)
        q[x, 5] = cap
    return out


_FLOOR = M(0x281)
CUSTOM = {}


def _put(first, grid):
    for y, row in enumerate(grid):
        for x, rule in enumerate(row):
            CUSTOM[first + y * len(row) + x] = rule


_WALL = [M(0x289), M(0x291)]      # behind a staircase: the wall's two rows
_put(0xF60, _squares(_up, 2, 2, base=_WALL))                   # up, rising to the left
_put(0xF64, _squares(_up, 2, 2, base=_WALL, flip=True))        # up, rising to the right
_put(0xF68, _squares(_down, 2, 2, base=_WALL))                 # down, its post on the right
_put(0xF6C, _squares(_down, 2, 2, base=_WALL, flip=True))      # down, its post on the left
_put(0xF70, _squares(_up_free, 2, 2, base=_WALL))              # up, rising to the left, its high end free
_put(0xF74, _squares(_up_free, 2, 2, base=_WALL, flip=True))   # up, rising to the right, its high end free


# the desk: FireRed's 3x3 with the book's column dropped, keyed off its carpet
def _desk(ctx):
    d = _keyed(_block([[0x295, 0x296, 0x297], [0x29D, 0x29E, 0x29F], [0x2A5, 0x2A6, 0x2A7]], ctx))
    out = Image.new('RGBA', (32, 48))
    out.paste(d.crop((0, 0, 2, 48)), (0, 0))
    out.paste(d.crop((6, 0, 34, 48)), (2, 0))
    out.paste(d.crop((46, 0, 48, 48)), (30, 0))
    return out


_D = _squares(_desk, 2, 3)
_put(0xF80, [_squares(_desk, 2, 3, base=M(0x291), top=True)[0]])   # its top over the wall
_put(0xF82, [_squares(_desk, 2, 3, base=_FLOOR, top=True)[0]])     # its top over the carpet
_put(0xF84, [_squares(_desk, 2, 3, base=_FLOOR)[1]])               # the desk
_put(0xF86, [_squares(_desk, 2, 3, base=_FLOOR)[2]])               # its legs, by the chairs

# the door, two squares wide, centred on Crystal's one
CUSTOM.update({
    0xF90: straddle(M(0x289), M(0x2DB)), 0xF91: straddle(M(0x2DB), M(0x2DC)), 0xF92: straddle(M(0x2DC), M(0x289)),
    0xF93: straddle(M(0x291), M(0x2E3)), 0xF94: straddle(M(0x2E3), M(0x2E4)), 0xF95: straddle(M(0x2E4), M(0x291)),
})


def _make(n):
    return CUSTOM.get(n) or M(n)


ceiling_row(VARIANTS, M(0x289), {}, keep=(0x280, 0x2A7, 0x2A8, 0x2AA, 0x2AB, 0x2AE), rooms=[   # no ceiling over the roof
    ('mansion1', '''
3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE
3FD 285 284 284 29D 284 28B 284 285 3FC
3FD 283 283 283 283 283 289 283 283 3FC
3FD 28D 28E 28D 286 286 288 283 283 3FC
3FD 28F 290 28F 295 282 289 283 283 3FC
''', '''
F60 F61 289 F90 F91 F92 289 289 F64 F65
F62 F63 . F93 F94 F95 291 . F66 F67
2D1 . . . . . . . . 2D1
. . . . . . . . . .
. . . . . . . . . .
'''),
    ('mansion2', '''
3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE
3FD 29C 285 284 284 284 28B 285 29C 3FC
3FD 283 283 283 283 283 289 283 283 3FC
3FD 286 286 28D 286 286 288 283 283 3FC
3FD 296 297 28F 295 282 289 283 283 3FC
3FD 298 299 282 282 282 289 283 283 3FC
''', '''
F6C F6D F74 F75 289 289 F70 F71 F68 F69
F6E F6F F76 F77 . . F72 F73 F6A F6B
2D1 . . . . . . . . 2D1
. F80 F81 . . . . . . .
. F84 F85 . . . . . . .
. F86 F87 . . . . . . .
'''),
    ('mansion3', '''
3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE 3FE
3FD 285 29C 284 284 284 28B 29C 285 3FC
3FD 283 283 283 283 283 289 283 283 3FC
3FD 286 286 28D 286 286 288 283 283 3FC
3FD 296 297 28F 296 297 289 283 283 3FC
3FD 298 299 282 298 299 289 283 283 3FC
3FD 282 282 282 282 282 289 283 283 3FC
3FD 296 297 282 282 282 28A 283 283 3FC
3FD 298 299 282 282 282 283 283 283 3FC
''', '''
F60 F61 F68 F69 289 289 F6C F6D F64 F65
F62 F63 F6A F6B . . F6E F6F F66 F67
2D1 . . . . . . . . 2D1
. F80 F81 . F80 F81 . . . .
. F84 F85 . F84 F85 . . . .
. F86 F87 . F86 F87 . . . .
. F82 F83 . . . . . . .
. F84 F85 . . . . . . .
. F86 F87 . . . . . . .
'''),
], make=_make)
