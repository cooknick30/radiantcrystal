#!/usr/bin/env python3
"""Emerald's rooms, read the way frlg_floors.FireRed reads FireRed's.

Emerald has rooms FireRed has none of (the Battle Tower, a ship's inside, a
cable car station, office buildings). Emerald(root, secondary) has
FireRed's interface (layout, metatile), so frlg_pokecenter.build draws a
tileset from Emerald's own metatiles the same way.

Emerald splits its metatile numbers at 512, FireRed and this game at 640,
and an Emerald secondary tileset may hold more metatiles than fit above 640.
The numbers this class hands out are FireRed-shaped: a primary metatile keeps
its number (below 512); the secondary metatiles the layouts read through one
Emerald object show get 640, 641, ... in the order they are first met (so read
the layouts in a fixed order).

The checkout is data: nothing in it is run.
"""
import json
import os
import re
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gba  # noqa: E402
import frlg_floors as ff  # noqa: E402

E_NPT = E_NPM = 512     # Emerald primary tiles / metatiles
E_PRIMARY_PALS = 6
CD_NPT = CD_NPM = 640   # CrystalDust's (FireRed's sizes in Emerald's file formats)
CD_PRIMARY_PALS = 7


def behaviours(path):
    """{number: name} from Emerald's enum of metatile behaviours."""
    out, n, inside = {}, 0, False
    for line in open(path):
        line = line.split('//')[0].strip()
        if line.startswith('enum'):
            inside = True
        elif inside and line.startswith('}'):
            break
        elif inside:
            m = re.match(r'(MB_\w+)\s*(?:=\s*(\w+))?\s*,?$', line)
            if m:
                if m.group(2):
                    n = int(m.group(2), 0)
                out[n] = m.group(1)
                n += 1
    return out


class EmeraldTileset:
    def __init__(self, d):
        self.mt = ff.u(os.path.join(d, 'metatiles.bin'), 'H')
        self.attr = ff.u(os.path.join(d, 'metatile_attributes.bin'), 'H')
        self.tiles = Image.open(os.path.join(d, 'tiles.png'))
        self.pals = [gba.read_jasc(os.path.join(d, 'palettes', '%02d.pal' % i)) for i in range(16)]


class Emerald:
    NPT, NPM, PRIMARY_PALS = E_NPT, E_NPM, E_PRIMARY_PALS

    def __init__(self, root, secondary, primary='building'):
        self.root = root
        self.pri = EmeraldTileset(os.path.join(root, 'data/tilesets/primary', primary))
        self.sec = EmeraldTileset(os.path.join(root, 'data/tilesets/secondary', secondary))
        self.names = behaviours(os.path.join(root, 'include/constants/metatile_behaviors.h'))
        self.slot = {}          # Emerald secondary metatile -> number handed out
        self.back = {}

    def _tile(self, e):
        t, p = e & 0x3FF, e >> 12
        ts, ti = (self.pri, t) if t < self.NPT else (self.sec, t - self.NPT)
        pal = (self.pri if p < self.PRIMARY_PALS else self.sec).pals[p]
        w = ts.tiles.width // 8
        idx = list(ts.tiles.crop(((ti % w) * 8, (ti // w) * 8, (ti % w) * 8 + 8, (ti // w) * 8 + 8)).getdata())
        im = Image.new('RGBA', (8, 8))
        im.putdata([(0, 0, 0, 0) if c == 0 else tuple(pal[c]) + (255,) for c in idx])
        if e & 0x400:
            im = im.transpose(Image.FLIP_LEFT_RIGHT)
        if e & 0x800:
            im = im.transpose(Image.FLIP_TOP_BOTTOM)
        return im

    def metatile(self, n):
        """(bottom, top) RGBA, behaviour name, layer type of metatile n (FireRed-shaped number)."""
        ts, i = (self.pri, n) if n < ff.NPM else (self.sec, self.back[n])
        ent, a = ts.mt[i * 8:i * 8 + 8], ts.attr[i]
        out = []
        for k in range(2):
            im = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
            for j in range(4):
                im.alpha_composite(self._tile(ent[k * 4 + j]), ((j % 2) * 8, (j // 2) * 8))
            out.append(im)
        bottom = Image.new('RGBA', (16, 16), (0, 0, 0, 255))
        bottom.alpha_composite(out[0])
        top = out[1] if out[1].getbbox() else None
        return (bottom, top), self.names.get(a & 0xFF, a & 0xFF), (a >> 12) & 3

    def number(self, k):
        """The number handed out for Emerald secondary metatile k."""
        if k not in self.slot:
            self.slot[k] = ff.NPM + len(self.slot)
            self.back[self.slot[k]] = k
        return self.slot[k]

    def _number(self, v):
        n = v & 0x3FF
        return (v & ~0x3FF) | (n if n < self.NPM else self.number(n - self.NPM))

    def layout(self, name):
        lays = json.load(open(os.path.join(self.root, 'data/layouts/layouts.json')))['layouts']
        lay = next(l for l in lays if l and l.get('blockdata_filepath', '').split('/')[-2:-1] == [name])

        def grid(key, w, h):
            v = [self._number(x) for x in ff.u(os.path.join(self.root, lay[key]), 'H')]
            return [list(v[y * w:(y + 1) * w]) for y in range(h)]
        return lay, grid('blockdata_filepath', lay['width'], lay['height']), grid('border_filepath', 2, 2)


class CrystalDust(Emerald):
    """A CrystalDust checkout (github.com/Sierraffinity/CrystalDust): Crystal's
    own places drawn for the GBA. Emerald's file formats with FireRed's sizes."""
    NPT, NPM, PRIMARY_PALS = CD_NPT, CD_NPM, CD_PRIMARY_PALS

    def __init__(self, root, secondary, primary='building'):
        super().__init__(root, secondary, primary)
        # (its behaviours are #defines, not Emerald's enum)
        text = open(os.path.join(root, 'include/constants/metatile_behaviors.h')).read()
        self.names = {int(v, 0): k for k, v in re.findall(r'^#define (MB_\w+)\s+(0x[0-9A-Fa-f]+|\d+)\s*$', text, re.M)}
