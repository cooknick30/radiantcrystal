"""Marts and department stores (pokecrystal gfx/tilesets/mart.png): FireRed
Poké Mart art (gTileset_Building + Mart)."""
from art import FR, _chain, flat, room_variants
from interior import rows_from

_M = FR('frlg_mart.png')
RULES, VARIANTS = {}, {}

# Counters for the Dept. Stores' L- and U-shaped runs, from FireRed's Mart
# counter: its long counter only has a left (0x2B3) and a right end (0x2B4),
# and its cashier counter (0x2A5) a receipt on every square, so the middle
# piece, a plain upright and the corners are cut from them.
_V = rows_from(_M(0x2A5), flat(lambda ctx: (_M(0x2A5)(ctx)[0].crop((0, 8, 16, 9)).resize((16, 16)), None)),
               range(0, 8))                                     # upright, no receipt
_HM = flat(lambda ctx: (_mid(ctx), None))                        # run, middle


def _mid(ctx):
    im = _M(0x2B3)(ctx)[0].copy()
    for x in (0, 1):
        im.paste(im.crop((5, 0, 6, 16)), (x, 0))
    return im


CUSTOM = {
    0xF40: _V,
    0xF41: _HM,
    0xF42: rows_from(_V, _M(0x2B3), range(0, 6)),               # corner: run right, upright down
    0xF43: rows_from(_V, _M(0x2B4), range(0, 6)),               # corner: run left, upright down
}


def M(n):
    return CUSTOM.get(n) or _M(n)

BASE = {
    0x2B2: 0x281, 0x283: 0x281, 0x288: 0x281,                # floors
    0x289: 0x2B9,                                            # exit mat
    0x282: 0x28F, 0x28C: 0x28F, 0x284: 0x28E,                # walls, windows, notice
    0x2B5: 0x2A5, 0x28D: 0xF40, 0x28E: 0x29D, 0x2B6: 0x2AD,  # cashier counter
    0x291: 0x2B3, 0x292: 0xF41, 0x293: 0x2B4,                # long counters
    0x298: 0xF42, 0x299: 0xF41, 0x2A9: 0xF43,                # (corners)
    0x2AA: 0x2AD, 0x2AB: 0xF41,
    0x28A: 0x29E, 0x28B: 0x2AE,                              # display cases
    0x28F: 0x2B5,                                            # plant
    0x2A0: 0x293, 0x2A1: 0x29B,                              # drinks fridge
    0x2A2: 0x296, 0x2A3: 0x2A6,                              # short shelf
    0x29A: 0x29E, 0x29B: 0x2AE,                              # tall shelf
    0x29C: 0x29E, 0x29D: 0x29F, 0x29E: 0x2AE, 0x29F: 0x2AF,  # wide shelf
}

# the Mart shared by 13 towns. The back wall is two squares tall in Crystal as
# in FireRed, so it is FireRed's wall shelving as it is: three shelf units with
# their end pieces and the shelves' feet on the floor below, and the counter
# meeting the wall in the gap between them, as in FireRed's Mart.
room_variants(RULES, VARIANTS, BASE, 'mart', '''
2A0 2A0 2B5 2A2 2A0 2A0 29C 29D 29C 29D 29C 29D
2A1 2A1 28D 2A3 2A1 2A1 29E 29F 29E 29F 29E 29F
2B2 2B2 28E 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2
2B2 2B2 28D 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2
2A2 2A2 2B6 2B2 29C 29D 29C 29D 29C 29D 2B2 29A
2A3 2A3 2B2 2B2 29E 29F 29E 29F 29E 29F 2B2 29B
2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2 2B2 29A
2B2 2B2 289 289 2B2 2B2 2B2 2B2 2B2 2B2 2B2 29B
''', '''
292 294 285 292 293 294 292 293 293 293 293 294
29A 29C 295 29A 29B 29C 29A 29B 29B 29B 29B 29C
2A2 2A4 29D 2A2 2A3 2A4 2A2 2A3 2A3 2A3 2A3 2A4
281 281 2A5 281 281 281 281 281 281 281 281 281
29E 29E 2AD 281 29E 29F 29E 29F 29E 29F 281 296
2AE 2AE 281 281 2AE 2AF 2AE 2AF 2AE 2AF 281 29E
281 281 281 281 281 281 281 281 281 281 281 2A6
281 281 2B9 2B9 281 281 281 281 281 281 281 2AE
''', M)


# shelves against the back wall (top two rows) are the Mart's wall shelving;
# the same shelves out on the floor are standing displays
def _top_rows(cell):
    """On the room's first two rows (grids may be padded with the black
    border square 0x280 above row 0)."""
    return any(cell.outside(0, -d) or cell.at(0, -d) == 0x280 for d in (1, 2))


_SHELVES = {0x29C, 0x29D, 0x29E, 0x29F, 0x2A2, 0x2A3, 0x2A0, 0x2A1}


def _on_wall(q, top):
    """top: the upper-row shelf; its end pieces sit one id left and right
    (0x292/0x293/0x294 over 0x29A/0x29B/0x29C)."""
    chain, names = _chain(VARIANTS, q)

    def choose(cell):
        if not _top_rows(cell):
            return None
        left = cell.outside(-1, 0) or cell.at(-1, 0) not in _SHELVES
        right = cell.outside(1, 0) or cell.at(1, 0) not in _SHELVES
        return 'wall_l' if left and not right else 'wall_r' if right and not left else 'wall'
    chain.choosers.append(choose)
    for n, d in (('wall', 0), ('wall_l', -1), ('wall_r', 1)):
        names[n] = M(top + d)


def _on_floor(q, art):
    chain, names = _chain(VARIANTS, q)
    chain.choosers.append(lambda cell: None if _top_rows(cell) else 'floor')
    names['floor'] = M(art)


for _q, _a in ((0x29C, 0x293), (0x29D, 0x293), (0x29E, 0x29B), (0x29F, 0x29B),
               (0x2A2, 0x293), (0x2A3, 0x29B)):
    _on_wall(_q, _a)
for _q, _a in ((0x2A0, 0x29E), (0x2A1, 0x2AE), (0x2A2, 0x29E), (0x2A3, 0x2AE)):
    _on_floor(_q, _a)


# ---- Goldenrod Dept. Store rooftop: FireRed's Celadon rooftop ---------------
_DS = FR('frlg_department_store.png')
RULES.update({
    0x2BC: _DS(0x2B8), 0x2C6: _DS(0x2B8),                       # roof floor
    0x2BB: _DS(0x2BB), 0x2C3: _DS(0x2BB),                       # top edge
    0x2B9: _DS(0x2B9), 0x2BD: _DS(0x2B9),                       # left edge
    0x2BF: _DS(0x33A), 0x2BE: _DS(0x342), 0x2C1: _DS(0x349),    # railing
    0x2C0: _DS(0x33F), 0x2C2: _DS(0x33F),                       # right edge
    0x2B7: _DS(0x32E), 0x2B8: _DS(0x32F),
    0x2A4: _DS(0x2A5), 0x2A5: _DS(0x2A5), 0x2A6: _DS(0x2A5), 0x2A7: _DS(0x2A5),   # stairs
    0x2CD: _DS(0x32A), 0x2C9: _DS(0x32B), 0x2CA: _DS(0x32C),    # planter
    0x2CE: _DS(0x334), 0x2CB: _DS(0x34B), 0x2CC: _DS(0x335),
    0x2C4: _DS(0x332), 0x2C5: _DS(0x35B), 0x2CF: _DS(0x333),
    0x2C7: _DS(0x2FC), 0x2C8: _DS(0x2FE),                       # benches
    0x2B3: _DS(0x357),                                          # sky around the roof (border)
})


# 0x28A is a display case indoors and part of the rooftop's left edge
_c, _n = _chain(VARIANTS, 0x28A)
_c.choosers.append(lambda cell: 'roof' if cell.at(-1, 0) == 0x2B9 else None)
_n['roof'] = _DS(0x2B9)


# the top row of the room ends in FireRed's wall moulding (art.ceiling)
from art import ceiling  # noqa: E402
ceiling(VARIANTS, RULES, M(0x287), 4, skip=set(range(0x2A4, 0x2CE)) | {0x28A, 0x2A0})   # not the rooftop
# the Mart's top row is FireRed's upper wall already (0x2A0 is its shelf top)
from interior import uncap  # noqa: E402
uncap(VARIANTS, [(0x2A0, 'mart_0_0', 0x292), (0x2A0, 'mart_1_0', 0x294), (0x2B5, 'mart_2_0', 0x285),
                 (0x2A2, 'mart_3_0', 0x292), (0x2A0, 'mart_5_0', 0x294)]
      + [(0x29C if x % 2 == 0 else 0x29D, 'mart_%d_0' % x, a)
         for x, a in zip(range(6, 12), (0x292, 0x293, 0x293, 0x293, 0x293, 0x294))], M)
