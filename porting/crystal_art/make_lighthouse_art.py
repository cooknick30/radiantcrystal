#!/usr/bin/env python3
"""Draws art/olivine_lighthouse.png: the Olivine Lighthouse seen from outside.

    python3 porting/crystal_art/make_lighthouse_art.py

No Game Boy Advance game has a lighthouse to borrow, so this one is drawn
here: a round white tower four squares wide and fourteen tall (Crystal's
footprint in Olivine City) with a lamp room under a cap, a railed gallery,
windows that climb the shaft like its stairs and an arched door in the second
column, where Crystal's door is. The colours are the ones the town's houses
already use (art/johto_house.png), so the tileset needs no new colours; the
cap is a grey ramp that art.roof() paints in the town's roof colours.
"""
import os

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
W, H = 64, 224

LINE = (65, 74, 106)        # outlines
EDGE = (90, 90, 115)
WALL = [(246, 246, 255), (205, 222, 238), (172, 189, 205), (148, 164, 180), (123, 123, 131)]
GLASS = [(156, 213, 255), (115, 189, 246), (98, 164, 222)]
LAMP = (205, 180, 106)
RED = [(246, 164, 131), (222, 139, 106), (189, 98, 74)]
ROOF = [(240, 240, 240), (168, 168, 168), (120, 120, 120), (80, 80, 80)]   # recoloured by art.roof()

X0, X1 = 5, 58              # the shaft's outline columns


def shade(x, x0=X0, x1=X1):
    """Wall colour across a round tower: lit from the left."""
    t = (x - x0) / (x1 - x0)
    if t < 0.06:
        return WALL[2]
    if t < 0.16:
        return WALL[1]
    if t < 0.34:
        return WALL[0]
    if t < 0.66:
        return WALL[1]
    if t < 0.86:
        return WALL[2]
    return WALL[3]


def band(x, x0=X0, x1=X1):
    t = (x - x0) / (x1 - x0)
    return RED[0] if 0.14 < t < 0.34 else RED[1] if t < 0.7 else RED[2]


def draw():
    im = Image.new('RGBA', (W, H), (0, 0, 0, 0))
    p = im.load()

    def px(x, y, c):
        if 0 <= x < W and 0 <= y < H:
            p[x, y] = c + (255,)

    def hline(x0, x1, y, c):
        for x in range(x0, x1 + 1):
            px(x, y, c)

    def vline(x, y0, y1, c):
        for y in range(y0, y1 + 1):
            px(x, y, c)

    # ---- shaft: rows 4..13 (y 64..223) ---------------------------------------
    for y in range(58, 216):
        for x in range(X0 + 1, X1):
            px(x, y, shade(x))
        px(X0, y, LINE)
        px(X1, y, LINE)
    # courses of stone: a faint line every 16 pixels, broken on the lit side
    for y in range(79, 216, 16):
        for x in range(X0 + 1, X1):
            if shade(x) != WALL[0]:
                px(x, y, WALL[2] if shade(x) in (WALL[1],) else WALL[3] if shade(x) == WALL[2] else WALL[4])
    # red bands under the gallery and above the door
    for y0 in (66, 178):
        for y in range(y0, y0 + 10):
            for x in range(X0 + 1, X1):
                px(x, y, band(x))
        hline(X0 + 1, X1 - 1, y0 - 1, EDGE)
        hline(X0 + 1, X1 - 1, y0 + 10, EDGE)

    # windows climbing the shaft, left, right, left ... like the stairs inside
    def window(cx, y):
        for yy in range(y, y + 13):
            for xx in range(cx - 4, cx + 5):
                top = yy - y
                if top == 0 and abs(xx - cx) > 2:
                    continue
                if top == 1 and abs(xx - cx) > 3:
                    continue
                edge = (xx in (cx - 4, cx + 4) or top in (0, 12) or (top == 1 and abs(xx - cx) == 3))
                if edge:
                    px(xx, yy, LINE)
                else:
                    px(xx, yy, GLASS[0] if top < 4 else GLASS[1] if top < 8 else GLASS[2])
        hline(cx - 5, cx + 5, y + 13, EDGE)      # sill
        hline(cx - 4, cx + 4, y + 14, WALL[3])
    for k, y in enumerate((84, 100, 116, 132, 148, 164)):
        window(22 if k % 2 == 0 else 42, y)

    # ---- plinth and door: row 13 ---------------------------------------------
    for y in range(214, 224):
        for x in range(1, 63):
            px(x, y, shade(x, 0, 63) if y > 215 else WALL[0])
        px(0, y, LINE)
        px(63, y, LINE)
    hline(0, 63, 213, LINE)
    hline(1, 62, 219, WALL[3])
    hline(0, 63, 223, LINE)
    # arched doorway, in the second column (x 16..31)
    for y in range(194, 224):
        for x in range(16, 32):
            top = y - 194
            half = 8 if top >= 5 else (4, 6, 7, 7, 8)[top]
            lo, hi = 24 - half, 23 + half
            if x < lo or x > hi:
                continue
            if x in (lo, hi) or top == 0 or (top < 5 and (x < 24 - (4, 6, 7, 7, 8)[max(top - 1, 0)] or x > 23 + (4, 6, 7, 7, 8)[max(top - 1, 0)])):
                px(x, y, LINE)
            elif x in (lo + 1, hi - 1) or top == 1:
                px(x, y, WALL[4])                         # stone frame
            elif top < 9:
                px(x, y, GLASS[1] if top < 6 else GLASS[2])   # fanlight
            elif top == 9:
                px(x, y, LINE)
            else:
                px(x, y, RED[1] if x < 24 else RED[2])   # the door's two leaves
    vline(23, 204, 223, RED[2])
    vline(24, 204, 223, LINE)
    px(22, 213, WALL[0])
    px(26, 213, WALL[0])
    hline(18, 29, 223, LINE)

    # ---- gallery: rows 2..3 (y 32..63) -----------------------------------------
    # brackets widening from the shaft up to the deck
    for k, y in enumerate(range(57, 49, -1)):
        x0, x1 = X0 - k // 2, X1 + k // 2
        for x in range(x0 + 1, x1):
            px(x, y, WALL[3] if k < 2 else shade(x, x0, x1) if k < 6 else WALL[2])
        px(x0, y, LINE)
        px(x1, y, LINE)
    # the deck
    for y in range(44, 50):
        for x in range(1, 63):
            px(x, y, WALL[0] if y == 45 else WALL[1] if y < 48 else WALL[3])
        px(0, y, LINE)
        px(63, y, LINE)
    hline(0, 63, 44, LINE)
    hline(0, 63, 49, LINE)
    # the lamp room's wall behind the rail
    for y in range(30, 44):
        for x in range(13, 51):
            px(x, y, shade(x, 12, 51))
        px(12, y, LINE)
        px(51, y, LINE)
    # the rail: posts and two bars in front of it
    hline(1, 62, 33, LINE)
    hline(1, 62, 34, WALL[0])
    hline(1, 62, 35, LINE)
    hline(1, 62, 39, EDGE)
    for x in range(1, 63, 6):
        vline(x, 32, 43, LINE)
        vline(x + 1, 34, 43, WALL[1])
    vline(62, 32, 43, LINE)

    # ---- lamp room and cap: rows 0..1 (y 0..31) --------------------------------
    for y in range(13, 30):
        for x in range(13, 51):
            t = (x - 13) / 37
            px(x, y, GLASS[0] if t < 0.3 else GLASS[1] if t < 0.7 else GLASS[2])
        px(12, y, LINE)
        px(51, y, LINE)
    # the lamp and its glow
    for y in range(15, 28):
        for x in range(25, 39):
            d = ((x - 31.5) / 6.5) ** 2 + ((y - 21) / 6.5) ** 2
            if d < 1:
                px(x, y, WALL[0] if ((x - 29.5) / 2.2) ** 2 + ((y - 19) / 2.6) ** 2 < 1 else LAMP)
    for x in (22, 41):                       # glazing bars
        vline(x, 13, 29, LINE)
    hline(13, 50, 29, LINE)
    hline(13, 50, 30, WALL[0])
    # the cap, a low cone with a ball on top
    for y in range(4, 13):
        half = 6 + (y - 4) * 2
        x0, x1 = 32 - half - 1, 31 + half + 1
        for x in range(x0 + 1, x1):
            t = (x - x0) / (x1 - x0)
            px(x, y, ROOF[0] if t < 0.22 else ROOF[1] if t < 0.6 else ROOF[2] if t < 0.85 else ROOF[3])
        px(x0, y, LINE)
        px(x0 - 1, y, LINE)
        px(x1, y, LINE)
        px(x1 + 1, y, LINE)
    hline(24, 39, 3, LINE)
    hline(8, 55, 12, LINE)
    for y in range(0, 4):
        for x in range(30, 34):
            if (y in (0, 3)) and x in (30, 33):
                continue
            px(x, y, LINE if y == 0 or x in (30, 33) else ROOF[1])
    return im


if __name__ == '__main__':
    out = os.path.join(HERE, 'art', 'olivine_lighthouse.png')
    draw().save(out)
    print(out)
