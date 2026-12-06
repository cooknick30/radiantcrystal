"""Shared rules for the four Ruins of Alph word rooms: FireRed Tanoby Ruins
sand, walls and glyph friezes around Crystal's Unown letter tiles, which
spell the puzzle words and stay as they are."""
import os
import sys
from art import FR

T = FR('frlg_tanoby_ruins.png')


def build(name):
    sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', '..', 'crystal_port'))
    from crystal import Crystal
    import art
    c = Crystal(os.environ.get('POKECRYSTAL', os.path.join(os.path.dirname(__file__), '..', '..', '..', '..', 'pokecrystal')))
    rules = {}
    for i, (tiles, col) in enumerate(art.quad_keys(c, name)):
        q = i + 0x280
        if tiles == (0x02, 0x03, 0x03, 0x02):
            rules[q] = T(0x288)                  # sand floor
        elif set(tiles) <= {0x0A, 0x0B}:
            rules[q] = T(0x2AC)                  # side walls
        elif tiles[:2] == (0x08, 0x09):
            rules[q] = T(0x2AF)                  # corners
        elif col == 'WALL' and tiles[:2] == (0x06, 0x06):
            rules[q] = T(0x287)                  # glyph friezes
        elif col == 'PIT':
            rules[q] = T(0x2B6)                  # the way back down
        elif col == 'FLOOR':
            rules[q] = _glyph(tiles)             # Unown letter slabs
    return rules


# Carved stone in Tanoby's colors: Crystal's 2-bit letter slabs keep their
# exact shapes (the puzzle words stay readable); each line gets a lit lower edge.
_STONE = {0: (232, 216, 168), 1: (184, 168, 128), 2: (136, 120, 96), 3: (64, 48, 40)}   # 0 lightest
_LIT = (168, 152, 120)


def _glyph(tiles):
    from PIL import Image

    def f(ctx):
        ts = ctx.c.tileset('TILESET_' + ctx.base.upper())
        idx = [[0] * 16 for _ in range(16)]
        for k, t in enumerate(tiles):
            px = ctx.c.tile_pixels(ts, t)
            ox, oy = (k % 2) * 8, (k // 2) * 8
            for y in range(8):
                for x in range(8):
                    idx[oy + y][ox + x] = px[y][x]
        im = Image.new('RGBA', (16, 16))
        p = im.load()
        for y in range(16):
            for x in range(16):
                v = idx[y][x]
                c = _STONE[v]
                if v == 2 and y > 0 and idx[y - 1][x] == 3:
                    c = _LIT
                p[x, y] = c + (255,)
        return im, None
    return f
