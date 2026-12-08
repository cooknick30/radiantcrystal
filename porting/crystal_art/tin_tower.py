#!/usr/bin/env python3
"""Tin Tower's nine floors in the pagoda art Sprout Tower uses.

CrystalDust drew the pieces (the Tin Tower's stone statues, the red mats, the
screens) but never the rooms. So the floors stay Crystal's own, square for
square: every square keeps its collision and its behaviour (stairs, warp
mats, the ledges to hop over), and only what it is drawn with changes.

How a square is drawn (plan()):
- a wall one square thick is a row of posts, as in Sprout Tower; a thicker
  block of wall is the dark lattice CrystalDust shows where a floor is open
  to the beams below;
- the wall at the top of a floor is the pagoda's wooden wall;
- the pillar in the middle is the pagoda's pillar (it sways, see
  johto_tower.sway);
- stairs up are a flight of steps, stairs down the ladder hole; a warp mat is
  the red cushion; a ledge is a step drawn on its low side.

The plans are this game's Crystal layouts as they were before this tool
(tower_plans/*.bin, metatile numbers of crystal_tower_cave, which rebuild.py
keeps frozen). Run after changing anything here:

    python3 porting/crystal_art/tin_tower.py --crystaldust ../CrystalDust
    rm -f build/*/data/maps.o build/*/data/tilesets.o && make
"""
import argparse
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from PIL import Image  # noqa: E402
import gba  # noqa: E402
import frlg_floors as ff  # noqa: E402
import frlg_pokecenter as pc  # noqa: E402
import emerald_floors as ef  # noqa: E402

TILESET, CAMEL, AFTER = 'cd_pagoda_tin', 'CdPagodaTin', 'CdPagodaTower'
FLOORS = ['TinTower%dF' % n for n in range(1, 10)]
OLD = 'crystal_tower_cave'           # the tileset the plans' numbers belong to

# what the plans' metatiles are (crystal_tower_cave); the rest is wall where
# solid and floor where not
VOID = {0x280}
CLASS = {}
for _k, _ids in (('up', (0x283,)), ('down', (0x282,)), ('statue', (0x295,)), ('panel', (0x296,)),
                 ('grid', (0x291,)), ('mat', (0x293, 0x294)), ('plaque', (0x292,)), ('screen', (0x2A3,)),
                 ('ledge_w', (0x2A8,)), ('ledge_e', (0x2A9,)), ('ledge_s', (0x2AA,))):
    for _i in _ids:
        CLASS[_i] = _k
BEAM = {0x286, 0x28F, 0x290}
WALLS = ('wall', 'plaque', 'ledge_s')   # what a row of posts joins up with
TALL = WALLS + ('ledge_e', 'ledge_w', 'statue')

# CrystalDust's pagoda_tower metatiles
FLOOR, FLOOR_SHADE, BLACK = 0x01, 0x03, 0x00
POSTS, POST = 0x1B, 0x2B
WOOD_WALL = 0x20
LATTICE = {(True, True): 0x26, (True, False): 0x27, (False, True): 0x36, (False, False): 0x37}  # (top, left)
PILLAR = ((0x05, 0x06, 0xA1), (0x0D, 0x0E, 0xA2), (0x15, 0x16, 0xA3))
PILLAR_FOOT = (0x0A, 0x03, 0x03)
STEPS, HOLE, STATUE, CUSHION = 0x73, 0x31, 0x60, 0x8A
SCREEN = {'left': 0x53, 'mid': 0x54, 'right': 0x55}
MAT = (0x1E, 0x1F, 0x25)
EDGE = ((213, 197, 106), (172, 148, 65), (82, 82, 106), (82, 82, 106))    # a step's lip and its shadow


def read_plan(path, w):
    d = open(path, 'rb').read()
    v = struct.unpack('<%dH' % (len(d) // 2), d)
    return [list(v[y * w:(y + 1) * w]) for y in range(len(v) // w)]


def plan(g):
    """{(x, y): art key} for a floor; g is Crystal's layout (rows of block values)."""
    h, w = len(g), len(g[0])

    def mid(x, y):
        return g[y][x] & 0x3FF if 0 <= x < w and 0 <= y < h else 0x280

    def kind(x, y):
        i = mid(x, y)
        if i in VOID:
            return 'void'
        if i in CLASS:
            return CLASS[i]
        return 'wall' if (g[y][x] >> 10) & 3 else 'floor'
    K = {(x, y): kind(x, y) for y in range(h) for x in range(w)}

    def k(x, y):
        return K.get((x, y), 'void')

    def wallish(x, y):
        return k(x, y) in WALLS + ('void', 'grid')
    # the pillar: two beams side by side under two rows of wall
    pillar = {}
    for y in range(2, h):
        for x in range(w - 1):
            if mid(x, y) in BEAM and mid(x + 1, y) in BEAM and all(
                    k(x + a, y - b) == 'wall' for a in (0, 1) for b in (1, 2)):
                for b, row in enumerate(PILLAR[::-1]):
                    for a, piece in enumerate(row):
                        if a < 2 or k(x + a, y - b) == 'floor':
                            pillar[(x + a, y - b)] = ('cd', piece)
                for a, piece in enumerate(PILLAR_FOOT):
                    if k(x + a, y + 1) == 'floor':
                        pillar[(x + a, y + 1)] = ('cd', piece)
    # a block of wall two squares thick both ways is open lattice
    thick = set()
    for y in range(h - 1):
        for x in range(w - 1):
            sq = [(x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)]
            if all(k(*s) in WALLS + ('grid',) and s not in pillar for s in sq):
                thick.update(sq)
    thick |= {s for s, c in K.items() if c == 'grid'}
    out = {}
    for y in range(h):
        for x in range(w):
            c = k(x, y)
            if (x, y) in pillar:
                p = pillar[(x, y)]
            elif c == 'void':
                p = ('cd', BLACK)
            elif c in ('wall', 'plaque') and k(x, y - 1) == 'void':
                p = ('cd', WOOD_WALL)
            elif (x, y) in thick:
                p = ('cd', LATTICE[((x, y - 1) not in thick, (x - 1, y) not in thick)])
            elif c == 'ledge_s':
                p = ('ledge', 's')
            elif c in ('ledge_e', 'ledge_w'):
                p = ('ledge', c[-1])
            elif c in ('wall', 'plaque'):
                side = wallish(x - 1, y) or wallish(x + 1, y)
                p = ('cd', POSTS if side or not (wallish(x, y - 1) or wallish(x, y + 1)) else POST)
            elif c == 'up':
                p = ('cd', STEPS)
            elif c == 'down':
                p = ('cd', HOLE)
            elif c == 'statue':
                p = ('cd', STATUE)
            elif c == 'panel':
                p = ('cd', CUSHION)
            elif c == 'mat':
                p = ('mat', 0 if k(x - 1, y) != 'mat' else 1)
            elif c == 'screen':
                p = ('cd', SCREEN['left' if k(x - 1, y) != 'screen' else 'right' if k(x + 1, y) != 'screen' else 'mid'])
            else:
                under = k(x, y - 1) in TALL and (x, y - 1) not in thick and (x, y - 1) not in pillar
                p = ('cd', FLOOR_SHADE if under else FLOOR)
            out[(x, y)] = p
    return out


class Tower(ef.CrystalDust):
    """CrystalDust's pagoda pieces, handed out as metatiles that keep this
    game's own behaviour for the square they are drawn on."""

    def __init__(self, root, repo, ours):
        super().__init__(root, 'pagoda_tower', 'building')
        self.repo = repo
        self.name_of = {}
        for name, n in sorted(ours.items()):
            self.name_of.setdefault(n, name)
        self.old_attr = ff.u(os.path.join(repo, 'data/tilesets/secondary', OLD, 'metatile_attributes.bin'), 'H')
        self.layouts = {l['id']: l for l in json.load(open(os.path.join(repo, 'data/layouts/layouts.json')))['layouts']
                        if l}
        # TinTower1F's scripts take the stairs to 2F away until the player holds
        # the Rainbow Wing (setmetatile 641 = floor, 643 = the stairs up): these
        # four keep the numbers Crystal's tileset gave them
        plain, ladder = self.name_of[ours['MB_NORMAL']], self.name_of[ours['MB_LADDER']]
        pinned = [self.piece(('cd', BLACK), plain), self.piece(('cd', FLOOR), plain),
                  self.piece(('cd', HOLE), ladder), self.piece(('cd', STEPS), ladder)]
        assert pinned == [640, 641, 642, 643]

    def raw(self, k):
        """CrystalDust's metatile k as it is (no number is handed out for it)."""
        n = 1 << 20
        self.back[n] = k
        try:
            return super().metatile(n)
        finally:
            del self.back[n]

    def art(self, key):
        """((bottom, top), layer type) of an art key."""
        if key[0] == 'cd':
            img, _, lt = self.raw(key[1])
            # (CrystalDust draws the pillar's edge over whoever stands beside its
            # top; here an item ball lies on that square on 8F and must show)
            return img, 1 if key[1] == PILLAR[0][2] else lt
        floor = self.raw(FLOOR)[0][0]
        if key[0] == 'ledge':
            im = floor.copy()
            px = im.load()
            for i, c in enumerate(EDGE):
                for j in range(16):
                    x, y = {'s': (j, 12 + i), 'e': (12 + i, j), 'w': (3 - i, j)}[key[1]]
                    px[x, y] = c + (255,)
            return (im, None), 1
        if key[0] == 'mat':             # the three-square mat's two middle squares, for a way out two squares wide
            strip = Image.new('RGBA', (48, 16), (0, 0, 0, 0))
            for i, piece in enumerate(MAT):
                top = self.raw(piece)[0][1]
                if top:
                    strip.alpha_composite(top, (i * 16, 0))
            x = 8 + key[1] * 16
            return (floor, strip.crop((x, 0, x + 16, 16))), 1
        raise KeyError(key)

    def piece(self, key, behaviour):
        """The number of the metatile that draws key and behaves as told."""
        k = ('piece', key, behaviour)
        if k not in self.slot:
            self.slot[k] = ff.NPM + len(self.slot)
            self.back[self.slot[k]] = k
        return self.slot[k]

    def metatile(self, n):
        k = self.back[n]
        if isinstance(k, tuple):
            img, lt = self.art(k[1])
            return img, k[2], lt
        return super().metatile(n)

    def layout(self, name):
        m = json.load(open(os.path.join(self.repo, 'data/maps', name, 'map.json')))
        lay = self.layouts[m['layout']]
        g = read_plan(os.path.join(HERE, 'tower_plans', name + '.bin'), lay['width'])
        assert len(g) == lay['height']
        p = plan(g)
        grid = [[(v & 0xFC00) | self.piece(p[(x, y)], self.name_of[self.old_attr[(v & 0x3FF) - ff.NPM] & 0x1FF])
                 for x, v in enumerate(row)] for y, row in enumerate(g)]
        black = self.piece(('cd', BLACK), self.name_of[0])
        return {'width': lay['width'], 'height': lay['height']}, grid, [[black | 0x400] * 2] * 2


def preview(cd, names, out):
    """The floors side by side, as the tool will draw them (no game needed)."""
    ims = []
    for name in names:
        lay, grid, _ = cd.layout(name)
        im = Image.new('RGBA', (lay['width'] * 16, lay['height'] * 16))
        for y, row in enumerate(grid):
            for x, v in enumerate(row):
                (b, t), _, _ = cd.metatile(v & 0x3FF)
                im.alpha_composite(b, (x * 16, y * 16))
                if t:
                    im.alpha_composite(t, (x * 16, y * 16))
        ims.append(im)
    sheet = Image.new('RGB', (sum(i.width + 8 for i in ims), max(i.height for i in ims)), (200, 40, 200))
    x = 0
    for im in ims:
        sheet.paste(im.convert('RGB'), (x, 0))
        x += im.width + 8
    sheet.resize((sheet.width * 2, sheet.height * 2), Image.NEAREST).save(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--crystaldust', default='../CrystalDust')
    ap.add_argument('--repo', default='.')
    ap.add_argument('--preview', nargs='+', metavar=('OUT.png', 'FLOOR'))
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    cd = Tower(a.crystaldust, repo, ours)
    if a.preview:
        return preview(cd, a.preview[1:] or FLOORS, a.preview[0])
    import johto_tower
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    pc.ESCALATOR, pc.BEHAVIOURS = [], {name: name for name in ours}
    pc.build(repo, cd, ours, primary, TILESET, CAMEL, AFTER, [(name, [name], None) for name in FLOORS], pack_tries=400)
    johto_tower.sway(repo, cd, TILESET, CAMEL)


if __name__ == '__main__':
    main()
