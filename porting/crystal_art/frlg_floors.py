#!/usr/bin/env python3
"""Maps that use FireRed's own floor plans instead of Crystal's.

The Celadon Mansion is the same building in both games and links its floors
the same way (two staircases a floor, a front and a back door, the roof room),
but FireRed redrew it on bigger floors. Squeezing FireRed's stairs and
two-square walls into Crystal's 8x10 floors never looked right, so these
layouts are FireRed's Condominiums maps square for square: FireRed's
metatiles (both layers, layer types, collision and elevation) are packed into
a secondary tileset of their own on the General primary. Crystal's people,
signs and warps sit in the matching rooms in each map.json (by hand; warp
numbers stay Crystal's, so every staircase and door leads where it does in
Crystal).

rebuild.py leaves these layouts alone: their secondary tileset is not a
converted Crystal one. Run this after changing the list below:

    python3 porting/crystal_art/frlg_floors.py --firered ../pokefirered
    rm -f build/*/data/maps.o build/*/data/tilesets.o && make
"""
import argparse
import json
import os
import re
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gba  # noqa: E402

NPT = NPM = 640     # FireRed primary tiles / metatiles (this repo uses the same split)

# our tileset dir -> FireRed secondary, [(our layout dir, FireRed layout dir)]
TILESETS = {
    'frlg_condominiums': ('condominiums', [
        ('CeladonMansion1F', 'CeladonCity_Condominiums_1F'),
        ('CeladonMansion2F', 'CeladonCity_Condominiums_2F'),
        ('CeladonMansion3F', 'CeladonCity_Condominiums_3F'),
        ('CeladonMansionRoof', 'CeladonCity_Condominiums_Roof'),
    ]),
    'frlg_school': ('school', [
        ('CeladonMansionRoofHouse', 'CeladonCity_Condominiums_RoofRoom'),
    ]),
}

# Plain floors: FireRed darkens its carpet in patches (under walls, round
# tables, along room edges); Nick wants it one even colour. (plain, shaded)
# metatiles of the carpet: every shaded carpet pixel gets the plain one.
FLAT = {'frlg_condominiums': (0x281, 0x282)}

# FireRed behaviours -> this game's. Things that only print a line when
# pressed (windows, paintings, shelves, phones) become plain squares: in
# Crystal those lines come from the map's own sign events, which say
# Crystal's text.
STAIRS = {
    'MB_UP_RIGHT_STAIR_WARP': 'MB_STAIRCASE_UP_EAST',
    'MB_UP_LEFT_STAIR_WARP': 'MB_STAIRCASE_UP_WEST',
    'MB_DOWN_RIGHT_STAIR_WARP': 'MB_STAIRCASE_DOWN_EAST',
    'MB_DOWN_LEFT_STAIR_WARP': 'MB_STAIRCASE_DOWN_WEST',
    'MB_CAVE_DOOR': 'MB_NON_ANIMATED_DOOR',
}
SAME = {'MB_NORMAL', 'MB_SOUTH_ARROW_WARP', 'MB_NORTH_ARROW_WARP', 'MB_EAST_ARROW_WARP',
        'MB_WEST_ARROW_WARP', 'MB_IMPASSABLE_NORTH', 'MB_IMPASSABLE_SOUTH', 'MB_IMPASSABLE_EAST',
        'MB_IMPASSABLE_WEST', 'MB_IMPASSABLE_NORTHEAST', 'MB_IMPASSABLE_NORTHWEST',
        'MB_IMPASSABLE_SOUTHEAST', 'MB_IMPASSABLE_SOUTHWEST'}


def consts(path):
    out = {}
    for line in open(path):
        m = re.match(r'#define (MB_\w+)\s+(0x[0-9A-Fa-f]+|\d+)', line)
        if m:
            out[m.group(1)] = int(m.group(2), 0)
    return out


def u(path, fmt):
    d = open(path, 'rb').read()
    return struct.unpack('<%d%s' % (len(d) // struct.calcsize(fmt), fmt), d)


class FRTileset:
    def __init__(self, d):
        self.mt = u(os.path.join(d, 'metatiles.bin'), 'H')
        self.attr = u(os.path.join(d, 'metatile_attributes.bin'), 'I')
        self.tiles = Image.open(os.path.join(d, 'tiles.png'))
        self.pals = [gba.read_jasc(os.path.join(d, 'palettes', '%02d.pal' % i)) for i in range(16)]


class FireRed:
    def __init__(self, root, secondary):
        self.root = root
        self.pri = FRTileset(os.path.join(root, 'data/tilesets/primary/building'))
        self.sec = FRTileset(os.path.join(root, 'data/tilesets/secondary', secondary))
        self.names = {v: k for k, v in consts(os.path.join(root, 'include/constants/metatile_behaviors.h')).items()}

    def _tile(self, e):
        t, p = e & 0x3FF, e >> 12
        ts, ti = (self.pri, t) if t < NPT else (self.sec, t - NPT)
        pal = (self.pri if p < 7 else self.sec).pals[p]
        w = ts.tiles.width // 8
        idx = list(ts.tiles.crop(((ti % w) * 8, (ti // w) * 8, (ti % w) * 8 + 8, (ti // w) * 8 + 8)).getdata())
        im = Image.new('RGBA', (8, 8))
        im.putdata([(0, 0, 0, 0) if c == 0 else tuple(pal[c]) + (255,) for c in idx])
        if e & 0x400:
            im = im.transpose(Image.FLIP_LEFT_RIGHT)
        if e & 0x800:
            im = im.transpose(Image.FLIP_TOP_BOTTOM)
        return im

    def flatten(self, plain, shaded):
        p = list(self.metatile(plain)[0][0].getdata())
        s = list(self.metatile(shaded)[0][0].getdata())
        shade = {a: b for a, b in zip(p, s) if a != b}
        self.flat = [(px, shade[px]) for px in p]

    def metatile(self, n):
        """(bottom, top) RGBA, behaviour name, layer type of FireRed metatile n."""
        ts, i = (self.pri, n) if n < NPM else (self.sec, n - NPM)
        ent, a = ts.mt[i * 8:i * 8 + 8], ts.attr[i]
        out = []
        for k in range(2):
            im = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
            for j in range(4):
                im.alpha_composite(self._tile(ent[k * 4 + j]), ((j % 2) * 8, (j // 2) * 8))
            out.append(im)
        bottom = Image.new('RGBA', (16, 16), (0, 0, 0, 255))   # FireRed's backdrop is black
        bottom.alpha_composite(out[0])
        if getattr(self, 'flat', None):
            bottom.putdata([plain if c == dark else c for c, (plain, dark) in zip(bottom.getdata(), self.flat)])
        top = out[1] if out[1].getbbox() else None
        return (bottom, top), self.names.get(a & 0x1FF, a & 0x1FF), (a >> 29) & 3

    def layout(self, name):
        lays = json.load(open(os.path.join(self.root, 'data/layouts/layouts.json')))['layouts']
        lay = next(l for l in lays if l.get('blockdata_filepath', '').split('/')[-2:-1] == [name])
        def grid(key, w, h):
            v = u(os.path.join(self.root, lay[key]), 'H')
            return [list(v[y * w:(y + 1) * w]) for y in range(h)]
        return lay, grid('blockdata_filepath', lay['width'], lay['height']), \
            grid('border_filepath', lay.get('border_width', 2), lay.get('border_height', 2))


def register(repo, d, camel):
    """Add the tileset to data/tilesets/*.inc once."""
    def add(fname, text, anchor):
        p = os.path.join(repo, 'data/tilesets', fname)
        s = open(p).read()
        if anchor in s:
            return
        open(p, 'w').write(s.rstrip('\n') + '\n\n' + text)
    sec = 'data/tilesets/secondary/%s' % d
    pals = ''.join('\t.incbin "data/tilesets/primary/general/palettes/%02d.gbapal"\n' % i for i in range(7))
    pals += ''.join('\t.incbin "%s/palettes/%02d.gbapal"\n' % (sec, i) for i in range(7, 13))
    add('headers.inc', '\t.align 2\ngTileset_%s::\n\t.byte TRUE @ is compressed\n\t.byte TRUE @ is secondary tileset\n'
        '\t.2byte 0 @ padding\n\t.4byte gTilesetTiles_%s\n\t.4byte gTilesetPalettes_%s\n\t.4byte gMetatiles_%s\n'
        '\t.4byte gMetatileAttributes_%s\n\t.4byte NULL @ animation callback\n\t.4byte NULL @ palette overrides\n'
        % ((camel,) * 5), 'gTileset_%s::' % camel)
    add('graphics.inc', '\t.align 2\ngTilesetTiles_%s::\n\t.incbin "%s/tiles.4bpp.lz"\n\n\t.align 2\n'
        'gTilesetPalettes_%s::\n%s' % (camel, sec, camel, pals), 'gTilesetTiles_%s::' % camel)
    add('metatiles.inc', '\t.align 1\ngMetatiles_%s::\n\t.incbin "%s/metatiles.bin"\n\n\t.align 1\n'
        'gMetatileAttributes_%s::\n\t.incbin "%s/metatile_attributes.bin"\n' % (camel, sec, camel, sec),
        'gMetatiles_%s::' % camel)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--firered', default='../pokefirered')
    ap.add_argument('--repo', default='.')
    a = ap.parse_args()
    repo = a.repo
    ours = consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    lj = os.path.join(repo, 'data/layouts/layouts.json')
    layouts = json.load(open(lj))
    for d, (frsec, maps) in TILESETS.items():
        fr = FireRed(a.firered, frsec)
        if d in FLAT:
            fr.flatten(*FLAT[d])
        camel = ''.join(w.capitalize() for w in d.split('_'))
        loaded = [(our,) + fr.layout(frname) for our, frname in maps]
        used = sorted({v & 0x3FF for _, _, g, b in loaded for row in g + b for v in row})
        slot = {n: NPM + k for k, n in enumerate(used)}
        art, behs, layer = [], [], []
        for n in used:
            img, name, lt = fr.metatile(n)
            if name in STAIRS:
                beh = ours[STAIRS[name]]
            elif name in SAME:
                beh = ours[name]
            else:
                beh = ours['MB_NORMAL']
            art.append(img)
            behs.append(beh)
            layer.append(lt)
        out = os.path.join(repo, 'data/tilesets/secondary', d)
        st = gba.build(out, primary, art, behs)
        # FireRed's own layer types: what draws over the player stays over him
        ap_ = os.path.join(out, 'metatile_attributes.bin')
        attrs = u(ap_, 'H')
        open(ap_, 'wb').write(struct.pack('<%dH' % len(attrs), *[(x & 0x0FFF) | (lt << 12) for x, lt in zip(attrs, layer)]))
        register(repo, d, camel)
        print('%s: %d metatiles, %d tiles, %d palettes, %d colour merges' % (d, len(used), st['tiles'], st['palettes'], st['merges']))
        for our, frl, g, b in loaded:
            lay = next(l for l in layouts['layouts'] if l and l.get('blockdata_filepath', '').split('/')[-2:-1] == [our])
            lay.update(width=frl['width'], height=frl['height'], border_width=len(b[0]), border_height=len(b),
                       primary_tileset='gTileset_General', secondary_tileset='gTileset_' + camel)
            for key, gr in (('blockdata_filepath', g), ('border_filepath', b)):
                vals = [(v & 0xFC00) | slot[v & 0x3FF] for row in gr for v in row]
                open(os.path.join(repo, lay[key]), 'wb').write(struct.pack('<%dH' % len(vals), *vals))
    with open(lj, 'w') as f:
        json.dump(layouts, f, indent=2)
        f.write('\n')


if __name__ == '__main__':
    main()
