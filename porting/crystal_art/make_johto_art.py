#!/usr/bin/env python3
"""Cut FireRed art into Crystal-sized pieces: writes art/johto_house.png.

    python3 porting/crystal_art/make_johto_art.py ../pokefirered

The house kit comes from the Pallet Town house: its roof loses one stripe so
the house is four metatiles tall like Crystal's (two roof rows, two wall
rows), and walls, windows and the door are re-cut so that Crystal's modular
house pieces (left/middle/right, windows straddling two quadrants) line up.
Roof pixels are stored as a grey ramp; art.roof() paints them in each town's
Crystal roof colors.
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)


def render_frlg(fr, layout):
    sys.path.insert(0, os.path.join(HERE, 'tools'))
    from render import render_map
    return render_map(fr, layout).convert('RGB')


def lum(c):
    return 0.30 * c[0] + 0.59 * c[1] + 0.11 * c[2]


def grey_roof(im, box):
    """Turn the reddish roof pixels inside box into a grey ramp."""
    p = im.load()
    cols = set()
    x0, y0, x1, y1 = box
    for y in range(y0, y1):
        for x in range(x0, x1):
            r, g, b = p[x, y][:3]
            if r > g + 25 and r > b + 25:
                cols.add((r, g, b))
    lo, hi = min(map(lum, cols)), max(map(lum, cols))
    for y in range(y0, y1):
        for x in range(x0, x1):
            c = p[x, y][:3]
            if c in cols:
                t = (lum(c) - lo) / (hi - lo)
                v = 16 + int(t * 28) * 8
                p[x, y] = (v, v, v) + p[x, y][3:]
    # keep every other pure grey out of the ramp
    for y in range(im.height):
        for x in range(im.width):
            r, g, b = p[x, y][:3]
            if r == g == b and 0 < r < 255 and not (x0 <= x < x1 and y0 <= y < y1 and (r - 16) % 8 == 0):
                p[x, y] = (r, g, min(255, b + 8)) + p[x, y][3:]
    return im


def house_kit(fr):
    town = render_frlg(fr, 'PalletTown_Layout')
    src = town.crop((80, 56, 160, 128))           # the house, roof tip trimmed (80x72)
    h = Image.new('RGB', (80, 64))
    h.paste(src.crop((0, 0, 80, 12)), (0, 0))      # drop one 8px roof stripe
    h.paste(src.crop((0, 20, 80, 72)), (0, 12))
    h.paste(h.crop((1, 6, 2, 64)), (0, 6))          # column 0 is grass: extend the outline
    h = grey_roof(h, (0, 0, 80, 34))

    def cell(x, y):
        return h.crop((x, y, x + 16, y + 16))

    def column_fill(y, x, w=16):
        col = h.crop((x, y, x + 1, y + 16))
        out = Image.new('RGB', (w, 16))
        for i in range(w):
            out.paste(col, (i, 0))
        return out

    win = h.crop((17, 32, 40, 48))                 # one double window with its wall
    upper_plain = column_fill(32, 12)
    lower_plain = column_fill(48, 36)
    # 64px upper wall: left edge, plain, plain, right edge, windows on both seams
    up = Image.new('RGB', (64, 16))
    up.paste(cell(0, 32), (0, 0))
    up.paste(upper_plain, (16, 0))
    up.paste(upper_plain, (32, 0))
    up.paste(cell(64, 32), (48, 0))
    plain_up = up.copy()
    up.paste(win, (16 - 11, 0))
    up.paste(win, (48 - 12, 0))
    one_window = upper_plain.copy()
    one_window.paste(win.crop((0, 0, 12, 16)), (2, 0))
    # single-row roof: top 8 rows of the roof + its bottom 8 rows
    single = Image.new('RGB', (80, 16))
    single.paste(h.crop((0, 0, 80, 8)), (0, 0))
    single.paste(h.crop((0, 24, 80, 32)), (0, 8))

    cells = [
        # row 0: roof
        [cell(0, 0), cell(32, 0), cell(64, 0), cell(0, 16), cell(32, 16), cell(64, 16),
         single.crop((0, 0, 16, 16)), single.crop((32, 0, 48, 16)), single.crop((64, 0, 80, 16))],
        # row 1: upper wall
        [plain_up.crop((0, 0, 16, 16)), up.crop((0, 0, 16, 16)), up.crop((16, 0, 32, 16)),
         upper_plain, up.crop((32, 0, 48, 16)), up.crop((48, 0, 64, 16)), plain_up.crop((48, 0, 64, 16)),
         one_window],
        # row 2: lower wall
        [cell(0, 48), lower_plain, cell(16, 48), cell(64, 48)],
    ]
    out = Image.new('RGBA', (16 * 9, 16 * len(cells)), (0, 0, 0, 0))
    for r, row in enumerate(cells):
        for c, im in enumerate(row):
            out.paste(im.convert('RGBA'), (c * 16, r * 16))
    return out


def mart_and_center(fr):
    """FireRed's Poke Mart and Pokemon Center at full size, cut to Crystal's
    four-square fronts with the door in the second column.

    Mart (cols 0-3): FireRed's Mart is four squares wide with its door in the
    third column; mirrored, the door lands in the second. Only the sign plate
    itself (x 8-24 of the lower wall, between the wall edge and the pillar)
    is put back unmirrored, into the same slot on the other side, so no
    sliver of the wall edge or pillar comes with it.

    Center (cols 4-7): FireRed's Center is five squares wide, symmetric about
    its door, with the left wing (windows over the P.C sign, x 8-24) and the
    right wing (windows over plain wall, x 56-72) alike. Dropping the left
    wing's 16px puts the door in the second column under the emblem; the P.C
    sign plate moves onto the plain wall of the right wing, the slot it fills
    on the left in FireRed. The roof is kept at full height: its top 6px
    stand on the square above, as in FireRed, and are stored in row 4
    (cols 4-7, transparent elsewhere) for that square's top layer.
    """
    city = render_frlg(fr, 'ViridianCity_Layout')
    mart = city.crop((34 * 16, 16 * 16, 38 * 16, 20 * 16))
    sign = mart.crop((8, 48, 24, 64))
    mart = mart.transpose(Image.FLIP_LEFT_RIGHT)
    mart.paste(sign, (40, 48))
    # rows 22-26 of Viridian: the Center (rows 23-26) and its roof top on row 22
    tall = city.crop((24 * 16, 22 * 16, 29 * 16, 27 * 16))
    psign = tall.crop((8, 64, 24, 80))
    tall.paste(psign, (56, 64))
    pc = Image.new('RGB', (64, 80))
    pc.paste(tall.crop((0, 0, 8, 80)), (0, 0))
    pc.paste(tall.crop((24, 0, 80, 80)), (8, 0))
    out = Image.new('RGBA', (128, 80), (0, 0, 0, 0))
    out.paste(mart.convert('RGBA'), (0, 0))
    out.paste(pc.crop((0, 16, 64, 80)).convert('RGBA'), (64, 0))
    # the roof top above the Center: only the roof's own pixels (outline and
    # tiles), the path around it left transparent
    top = pc.crop((0, 0, 64, 16)).convert('RGBA')
    p = top.load()
    roof_rows = 6
    for y in range(16):
        for x in range(64):
            if y < 16 - roof_rows or _is_path(p[x, y][:3]):
                p[x, y] = (0, 0, 0, 0)
    out.paste(top, (64, 64))
    return out


def frlg_mart_and_center(fr):
    """FireRed's Poke Mart and Pokemon Center exactly as Viridian City has
    them (art/frlg_mart_center.png): the Mart four squares wide with its door
    in the third column (cols 0-3), the Center five wide with its door in the
    middle (cols 4-8), and the top of the Center's roof, which stands on the
    square above, in row 4. art.footprint puts them one square left of
    Crystal's four-square fronts, so the doors stay where Crystal has them."""
    city = render_frlg(fr, 'ViridianCity_Layout')
    out = Image.new('RGBA', (144, 80), (0, 0, 0, 0))
    out.paste(city.crop((34 * 16, 16 * 16, 38 * 16, 20 * 16)).convert('RGBA'), (0, 0))
    tall = city.crop((24 * 16, 22 * 16, 29 * 16, 27 * 16))
    out.paste(tall.crop((0, 16, 80, 80)).convert('RGBA'), (64, 0))
    top = tall.crop((0, 0, 80, 16)).convert('RGBA')
    p = top.load()
    for y in range(16):
        for x in range(80):
            if y < 10 or _is_path(p[x, y][:3]):
                p[x, y] = (0, 0, 0, 0)
    out.paste(top, (64, 64))
    return out


# Viridian's paving around the Center (cut away from its roof top)
_PATH = {(222, 230, 230), (197, 205, 213), (172, 189, 205), (148, 164, 180)}


def _is_path(c):
    return tuple(c) in _PATH


def pc_stairs(fr):
    """FireRed's Center escalator squeezed into one square, for Crystal's
    one-square stairs: its rails and a slice of its treads."""
    b = render_frlg(fr, 'PokemonCenter_1F_Layout').crop((16, 80, 32, 144))
    out, y = Image.new('RGB', (16, 16)), 0
    for a, c in ((8, 13), (16, 22), (32, 37)):
        out.paste(b.crop((0, a, 16, c)), (0, y))
        y += c - a
    return out


def cut_tree(fr):
    """FireRed's Cut tree object (first frame), for Crystal's Cut-tree squares."""
    im = Image.open(os.path.join(fr, 'graphics/object_events/pics/misc/cut_tree.png'))
    pal = read_jasc(os.path.join(fr, 'graphics/object_events/palettes/npc_green.pal'))
    out = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
    px, o = im.load(), out.load()
    for y in range(16):
        for x in range(16):
            i = px[x, y]
            if i:
                o[x, y] = pal[i] + (255,)
    return out


def brick_paving():
    """Goldenrod's pink sidewalk as a GBA-style clay brick paving (16x16)."""
    mortar, base, light, dark = (197, 131, 123), (238, 180, 164), (255, 222, 205), (222, 156, 139)
    im = Image.new('RGBA', (16, 16), mortar + (255,))
    p = im.load()
    for row in range(4):
        y0 = row * 4
        off = 0 if row % 2 == 0 else 4
        for bx in range(-1, 3):
            x0 = bx * 8 + off
            for y in range(y0, y0 + 3):
                for x in range(x0, x0 + 7):
                    if 0 <= x < 16:
                        c = light if y == y0 else dark if y == y0 + 2 else base
                        if x == x0 + 6 and y > y0:
                            c = dark
                        p[x, y] = c + (255,)
    return im


def gate_windows(fr):
    """The window row of FireRed's gate house (General 0x1B6, 0x1B5, 0x1B7).
    FireRed paints its glass with palette 7, the first palette of whichever
    town tileset is loaded, so art.G cannot take it from General alone: here
    it is drawn with Celadon's, as on Route 7."""
    import struct
    sys.path.insert(0, os.path.join(HERE, 'tools'))
    from render import render_map
    raw = b''.join(struct.pack('<H', i) for i in (0x1B6, 0x1B5, 0x1B7))
    return render_map(fr, 'Route7_Layout', raw=(raw, 3, 1)).convert('RGBA')


def read_jasc(path):
    v = open(path).read().split()
    return [tuple(map(int, v[3 + i * 3:6 + i * 3])) for i in range(int(v[2]))]


def frlg_sheet(fr, name, primary='general', npt=640, nps=7):
    """Every metatile of a FireRed secondary tileset (over its FireRed primary),
    16 per row, so specs can pick them by id (see art.F). name None dumps the
    primary itself (ids from 0)."""
    sys.path.insert(0, os.path.join(HERE, 'tools'))
    from tsrender import render
    pri = os.path.join(fr, 'data/tilesets/primary', primary)
    if name is None:
        return render(pri, None, 'pri', npt, nps, cols=16).convert('RGBA')
    return render(pri, os.path.join(fr, 'data/tilesets/secondary', name), 'sec', npt, nps, cols=16).convert('RGBA')


def frlg_secondaries(fr):
    """{secondary dir name: primary dir name} for every FireRed secondary
    tileset a FireRed map uses."""
    import json
    import re
    out = {}
    for lay in json.load(open(os.path.join(fr, 'data/layouts/layouts.json')))['layouts']:
        if not lay or not lay.get('secondary_tileset'):
            continue
        snake = lambda label: re.sub(r'(?<=[a-z])(?=[A-Z0-9])|(?<=[0-9])(?=[A-Z])', '_',
                                     label[len('gTileset_'):]).lower()
        out.setdefault(snake(lay['secondary_tileset']), snake(lay['primary_tileset']))
    if os.path.isdir(os.path.join(fr, 'data/tilesets/secondary/ss_anne')):
        out['ss_anne'] = 'building'
    return {k: v for k, v in out.items()
            if v and os.path.exists(os.path.join(fr, 'data/tilesets/secondary', k, 'tiles.png'))}


def silph_co(fr):
    """FireRed's Silph Co. / Rocket Hideout tileset: its metatiles are drawn
    with the Condominiums tiles and palettes (it has no tiles.png of its own)."""
    import shutil
    import tempfile
    sys.path.insert(0, os.path.join(HERE, 'tools'))
    from tsrender import render
    sec = os.path.join(fr, 'data/tilesets/secondary')
    with tempfile.TemporaryDirectory() as tmp:
        shutil.copy(os.path.join(sec, 'condominiums', 'tiles.png'), tmp)
        shutil.copytree(os.path.join(sec, 'condominiums', 'palettes'), os.path.join(tmp, 'palettes'))
        shutil.copy(os.path.join(sec, 'silph_co', 'metatiles.bin'), tmp)
        return render(os.path.join(fr, 'data/tilesets/primary/building'), tmp, 'sec', 640, 7, cols=16).convert('RGBA')


def gym(fr):
    """FireRed's Pewter Gym front (7x5 metatiles), for Kanto's gym blocks."""
    return render_frlg(fr, 'PewterCity_Layout').crop((12 * 16, 12 * 16, 19 * 16, 17 * 16))


def tatami():
    """Two 16x16 tatami squares in FireRed's house palette (FireRed has no
    tatami): weave across with a cloth edge on the sides, and the same turned."""
    edge, dark, mid, light = (90, 99, 57), (148, 164, 82), (180, 197, 106), (205, 218, 139)
    im = Image.new('RGBA', (32, 16))
    px = im.load()
    for y in range(16):
        for x in range(16):
            c = light if y % 4 == 1 else mid if y % 4 in (0, 2) else dark
            if (x + (y // 4) * 3) % 8 == 0 and y % 4 != 3:
                c = mid
            if x in (0, 15):
                c = edge
            elif x in (1, 14):
                c = (118, 107, 66)
            px[x, y] = c
            px[16 + y, x] = c   # the same mat turned a quarter
    return im


def main():
    fr = sys.argv[1] if len(sys.argv) > 1 else '../pokefirered'
    house_kit(fr).save(os.path.join(HERE, 'art', 'johto_house.png'))
    mart_and_center(fr).save(os.path.join(HERE, 'art', 'johto_mart_center.png'))
    frlg_mart_and_center(fr).save(os.path.join(HERE, 'art', 'frlg_mart_center.png'))
    pc_stairs(fr).save(os.path.join(HERE, 'art', 'pc_stairs.png'))
    cut_tree(fr).save(os.path.join(HERE, 'art', 'cut_tree.png'))
    tatami().save(os.path.join(HERE, 'art', 'tatami.png'))
    gym(fr).save(os.path.join(HERE, 'art', 'frlg_gym.png'))
    silph_co(fr).save(os.path.join(HERE, 'art', 'frlg_silph_co.png'))
    brick_paving().save(os.path.join(HERE, 'art', 'brick_paving.png'))
    gate_windows(fr).save(os.path.join(HERE, 'art', 'frlg_gate_windows.png'))
    frlg_sheet(os.path.join(os.path.dirname(os.path.abspath(fr)), 'pokeemerald'), None, 'building', 512, 6).save(
        os.path.join(HERE, 'art', 'em_building.png'))
    for name in ('cave',):
        frlg_sheet(fr, name).save(os.path.join(HERE, 'art', 'frlg_%s.png' % name))
    frlg_sheet(fr, None, 'building').save(os.path.join(HERE, 'art', 'frlg_building.png'))
    # every Emerald secondary too, as em_<name>.png (ids from 0x200, see art.E)
    em = os.path.join(os.path.dirname(os.path.abspath(fr)), 'pokeemerald')
    if os.path.isdir(em):
        for name, primary in sorted(frlg_secondaries(em).items()):
            frlg_sheet(em, name, primary, 512, 6).save(os.path.join(HERE, 'art', 'em_%s.png' % name))
    # every FireRed secondary over its own primary, for art.F / art.FR
    for name, primary in sorted(frlg_secondaries(fr).items()):
        if name != 'cave':
            frlg_sheet(fr, name, primary).save(os.path.join(HERE, 'art', 'frlg_%s.png' % name))
    silph_co(fr).save(os.path.join(HERE, 'art', 'frlg_silph_co.png'))


def silph_co(fr):
    """Silph Co.'s metatiles draw with Condominiums' tiles and palettes
    (pokefirered src/data/tilesets/headers.h), which frlg_secondaries skips
    because silph_co/ has no tiles.png of its own."""
    import tempfile
    sec = os.path.join(os.path.abspath(fr), 'data/tilesets/secondary')
    d = tempfile.mkdtemp()
    os.symlink(os.path.join(sec, 'condominiums', 'tiles.png'), os.path.join(d, 'tiles.png'))
    os.symlink(os.path.join(sec, 'condominiums', 'palettes'), os.path.join(d, 'palettes'))
    os.symlink(os.path.join(sec, 'silph_co', 'metatiles.bin'), os.path.join(d, 'metatiles.bin'))
    sys.path.insert(0, os.path.join(HERE, 'tools'))
    from tsrender import render
    return render(os.path.join(fr, 'data/tilesets/primary/building'), d, 'sec', 640, 7, cols=16).convert('RGBA')


if __name__ == '__main__':
    main()
