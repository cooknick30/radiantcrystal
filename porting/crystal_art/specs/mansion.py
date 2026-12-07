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
# are two squares wide and three tall and its desks three by three; Crystal
# has each staircase one square wide, up and down side by side in a corner,
# and each desk two squares wide over a row of chairs. So the outer staircase
# of a corner runs into the frame column beside the room, the inner one is
# drawn one square wide, both two squares tall (the stair square and the one
# below it, where the player steps on), and the desk keeps its computer and
# drops its book, its top over the square above and its legs on the chairs'
# row. The door is FireRed's, two squares wide, centred on Crystal's. (A
# template names its whole ceiling row: a matched template leaves the
# squares it does not name to no chooser at all, which in the frame means
# the border.)
from PIL import Image  # noqa: E402
from art import CEIL, ceiling_row, hflip  # noqa: E402
from interior import _sample, straddle  # noqa: E402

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


def _fit(img, w, h, hx=(3, 3), hy=(4, 4)):
    """img resampled to w x h by dropping columns and rows from its middle."""
    cols = _sample(list(range(img.width)), w, *hx)
    rows = _sample(list(range(img.height)), h, *hy)
    out = Image.new('RGBA', (w, h))
    p, q = img.load(), out.load()
    for j, y in enumerate(rows):
        for i, x in enumerate(cols):
            q[i, j] = p[x, y]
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


# up stairs, rising to the left (FireRed 2F's), wall face beside them
def _up(ctx):
    return _keyed(_block([[0x300, 0x301, 0x291], [0x308, 0x309, 0x30A], [0x310, 0x311, 0x312]], ctx).crop((0, 0, 36, 48)))


# down stairs, rail on the right (FireRed 2F's)
def _down(ctx):
    return _keyed(_block([[0x291, 0x305], [0x30C, 0x30D], [0x314, 0x315]], ctx))


_FLOOR = M(0x281)
_SB = [M(0x291), _FLOOR]      # behind a staircase: the wall face, then the carpet
CUSTOM = {}


def _put(first, grid):
    for y, row in enumerate(grid):
        for x, rule in enumerate(row):
            CUSTOM[first + y * len(row) + x] = rule


_put(0xF60, _squares(lambda c: _fit(_up(c), 32, 32), 2, 2, base=_SB))                     # up, outer left
_put(0xF64, _squares(lambda c: _fit(_up(c), 32, 32), 2, 2, base=_SB, flip=True))          # up, outer right
_put(0xF68, _squares(lambda c: _fit(_up(c), 16, 32), 1, 2, base=_SB))                     # up, inner left
_put(0xF6A, _squares(lambda c: _fit(_up(c), 16, 32), 1, 2, base=_SB, flip=True))          # up, inner right
_put(0xF6C, _squares(lambda c: _fit(_down(c), 32, 32), 2, 2, base=_SB, flip=True))        # down, outer left
_put(0xF70, _squares(lambda c: _fit(_down(c), 32, 32), 2, 2, base=_SB))                   # down, outer right
_put(0xF74, _squares(lambda c: _fit(_down(c), 16, 32), 1, 2, base=_SB))                   # down, inner left
_put(0xF76, _squares(lambda c: _fit(_down(c), 16, 32), 1, 2, base=_SB, flip=True))        # down, inner right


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
289 289 289 F90 F91 F92 289 289 289 289
F60 F61 . F93 F94 F95 . . F64 F65
F62 F63 . . . . . . F66 F67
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
289 289 289 289 289 289 289 289 289 289
F6C F6D F68 . . . . F6A F70 F71
F6E F6F F69 . . . . F6B F72 F73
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
289 289 289 289 289 289 289 289 289 289
F60 F61 F74 . . . . F76 F64 F65
F62 F63 F75 . . . . F77 F66 F67
. F80 F81 . F80 F81 . . . .
. F84 F85 . F84 F85 . . . .
. F86 F87 . F86 F87 . . . .
. F82 F83 . . . . . . .
. F84 F85 . . . . . . .
. F86 F87 . . . . . . .
'''),
], make=_make)
