#!/usr/bin/env python3
"""Olivine Lighthouse's six floors in the stone of Emerald's Sky Pillar.

No FireRed or Emerald room has the Lighthouse's shape (a ring of corridors
round an open shaft, with pits to drop through), so the floors stay Crystal's
own, square for square: every square keeps its collision and its behaviour
(the ladders, the pits, the way out), and only what it is drawn with changes.

How a square is drawn (plan()):
- floor is the Sky Pillar's stone floor, shaded under a wall;
- a wall's face is the Sky Pillar's wall, two squares tall (its upper half is
  drawn on the wall-top square behind it); the rest of a wall's top is the
  same stone, darker, with an edge where it meets the floor;
- a window is an arched opening drawn in that wall, in the stone of the Sky
  Pillar's doorways;
- a way up is Emerald's cave ladder, a way down the ladder in its hole, a pit
  the cave's hole, all on the stone floor;
- the way out is the Sky Pillar's mat; the carpet of the top room is made of
  that mat's border and field; its bed and chair are from Emerald's player's
  house, lifted off their floor.

The plans are this game's Crystal layouts as they were before this tool
(tower_plans/OlivineLighthouse*.bin, metatile numbers of
crystal_lighthouse_cave, which rebuild.py keeps frozen). Run after changing
anything here:

    python3 porting/crystal_art/lighthouse.py --emerald ../pokeemerald
    rm -f build/*/data/maps.o build/*/data/tilesets.o && make
"""
import argparse
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from PIL import Image, ImageDraw  # noqa: E402
import gba  # noqa: E402
import frlg_floors as ff  # noqa: E402
import frlg_pokecenter as pc  # noqa: E402
import emerald_floors as ef  # noqa: E402
from tin_tower import read_plan, preview  # noqa: E402

OLD = 'crystal_lighthouse_cave'      # the tileset the plans' numbers belong to
TILESET, CAMEL, AFTER = 'em_sky_lighthouse', 'EmSkyLighthouse', 'CdPagodaBurned'
FLOORS = ['OlivineLighthouse%dF' % n for n in range(1, 7)]

# what the plans' metatiles are (crystal_lighthouse_cave)
CLASS = {0x280: 'void', 0x285: 'floor', 0x28B: 'top', 0x292: 'face', 0x28C: 'window', 0x293: 'lintel',
         0x291: 'up', 0x288: 'down', 0x289: 'mat', 0x28A: 'pit',
         0x281: 'carpet', 0x284: 'chair', 0x286: 'bed_head', 0x287: 'bed_foot',
         0x282: 'slab', 0x283: 'slab', 0x28D: 'slab', 0x28E: 'slab', 0x28F: 'slab', 0x290: 'slab'}
FACES = ('face', 'window')
WALLS = ('top', 'lintel', 'void') + FACES          # what a wall top runs on into, without an edge
CARPETED = ('carpet', 'chair', 'bed_head', 'bed_foot', 'slab')

# Emerald's Sky Pillar (pacifidlog)
SKY_FLOOR, SKY_SHADE, SKY_CAP, SKY_BASE = 0x34, 0x35, 0x27, 0x2F
SKY_MAT = (0x22, 0x23)
# Emerald's caves, as the Mirage Tower's tileset holds them
CAVE_LADDER, CAVE_LADDER_HOLE, CAVE_HOLE = 0x3D, 0x3F, 0x06
# Emerald's player's house
HOUSE_BED, HOUSE_CHAIR = (0x84, 0x8C), 0x61

# the window: the Sky Pillar doorways' stone round a pane of sky
W_DARK, W_STONE, W_LIGHT = (56, 56, 72), (152, 152, 176), (200, 200, 216)
W_SKY, W_SKY2, W_GLINT = (120, 184, 232), (168, 216, 248), (240, 248, 255)
# the wall top's edges: lit from the top left
TOP_DARK, TOP_LIGHT = (40, 40, 56), (104, 104, 128)
# the big cushion of the top room (the colours of Emerald's bed)
SLAB_LINE, SLAB_FILL, SLAB_SHADE = (72, 72, 88), (248, 248, 248), (200, 200, 224)


def plan(g):
    """{(x, y): art key} for a floor; g is Crystal's layout (rows of block values)."""
    h, w = len(g), len(g[0])
    K = {(x, y): CLASS[g[y][x] & 0x3FF] for y in range(h) for x in range(w)}

    def k(x, y):
        return K.get((x, y), 'void')

    def run(x, y, c, dx, dy):
        """How far (x, y) is along its row or column of squares of class c: (first, last)."""
        return k(x - dx, y - dy) != c, k(x + dx, y + dy) != c
    out = {}
    for (x, y), c in K.items():
        ground = 'carpet' if c in CARPETED else 'shade' if k(x, y - 1) in FACES else 'floor'
        if ground == 'carpet':
            # the carpet's border runs where the carpet (with what stands on it) ends
            ground = ('carpet',) + tuple(k(x + dx, y + dy) not in CARPETED
                                         for dx, dy in ((0, -1), (1, 0), (0, 1), (-1, 0)))
        if c == 'void':
            p = 'black'
        elif c in ('floor', 'carpet'):
            p = ground
        elif c == 'face':
            p = 'base'
        elif c == 'window':
            p = ('window', 'low')
        elif c == 'lintel':
            p = ('window', 'high')
        elif c == 'top':
            if k(x, y + 1) in FACES:
                p = 'cap'
            else:       # (north, east, south, west): an edge where the wall ends
                p = ('top',) + tuple(k(x + dx, y + dy) not in WALLS for dx, dy in ((0, -1), (1, 0), (0, 1), (-1, 0)))
        elif c == 'mat':
            p = ('mat', 0 if k(x - 1, y) != 'mat' else 1)
        elif c == 'slab':
            p = ('slab', ground) + run(x, y, 'slab', 1, 0) + run(x, y, 'slab', 0, 1)
        else:           # up, down, pit, chair, bed_head, bed_foot: a thing on the ground
            p = (c, ground)
        out[(x, y)] = p
    return out


def lift(im, corners=((0, 0), (15, 0), (0, 15), (15, 15))):
    """A piece of furniture or a hole without the ground it was drawn on: what
    the ground's colours reach from the corners goes."""
    im = im.copy()
    px = im.load()
    seen, todo = set(), list(corners)
    ground = {px[x, y] for x, y in todo}
    while todo:
        x, y = todo.pop()
        if (x, y) in seen or not (0 <= x < 16 and 0 <= y < 16) or px[x, y] not in ground:
            continue
        seen.add((x, y))
        todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    for x, y in seen:
        px[x, y] = (0, 0, 0, 0)
    return im


class Stone:
    """The Lighthouse's pieces, handed out as metatiles that keep this game's
    own behaviour for the square they are drawn on."""

    def __init__(self, emerald, repo, ours):
        self.repo = repo
        self.sky = ef.Emerald(emerald, 'pacifidlog', 'general')
        self.cave = ef.Emerald(emerald, 'mirage_tower', 'general')
        self.house = ef.Emerald(emerald, 'brendans_mays_house', 'building')
        self.slot, self.back = {}, {}
        self.name_of = {}
        for name, n in sorted(ours.items()):
            self.name_of.setdefault(n, name)
        self.old_attr = ff.u(os.path.join(repo, 'data/tilesets/secondary', OLD, 'metatile_attributes.bin'), 'H')
        self.layouts = {l['id']: l for l in json.load(open(os.path.join(repo, 'data/layouts/layouts.json')))['layouts']
                        if l}
        self.piece('black', self.name_of[0])        # the border's, first

    @staticmethod
    def raw(reader, k, whole=False):
        """An Emerald metatile's (bottom, top); whole: both in one picture."""
        n = 1 << 20
        reader.back[n] = k
        try:
            (bottom, top), _, _ = reader.metatile(n)
        finally:
            del reader.back[n]
        if whole:
            if top:
                bottom = bottom.copy()
                bottom.alpha_composite(top)
            return bottom
        return bottom, top

    def ground(self, key):
        if key == 'floor':
            return self.raw(self.sky, SKY_FLOOR, True)
        if key == 'shade':
            return self.raw(self.sky, SKY_SHADE, True)
        # the carpet: the Sky Pillar's mat, its border where the carpet ends
        north, east, south, west = key[1:]
        mat = Image.new('RGBA', (32, 16))
        for i, m in enumerate(SKY_MAT):
            mat.paste(self.raw(self.sky, m, True), (i * 16, 0))
        im = Image.new('RGBA', (16, 16), mat.getpixel((5, 4)))
        if north:
            im.paste(mat.crop((8, 0, 24, 3)), (0, 0))
        if south:
            im.paste(mat.crop((8, 13, 24, 16)), (0, 13))
        if west:
            im.paste(mat.crop((0, 4, 3, 5)).resize((3, 16)), (0, 0))
        if east:
            im.paste(mat.crop((29, 4, 32, 5)).resize((3, 16)), (13, 0))
        for there, (sx, dx) in ((west, (0, 0)), (east, (29, 13))):
            if there and north:
                im.paste(mat.crop((sx, 0, sx + 3, 3)), (dx, 0))
            if there and south:
                im.paste(mat.crop((sx, 13, sx + 3, 16)), (dx, 13))
        return im

    def art(self, key):
        """((bottom, top), layer type) of an art key. Everything lies under the
        player (layer type 1): nothing here is taller than its square."""
        clear = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
        if key == 'black':
            return (Image.new('RGBA', (16, 16), (0, 0, 0, 255)), None), 1
        if key in ('floor', 'shade') or key[0] == 'carpet':
            return (self.ground(key), None), 1
        if key == 'base':
            return (self.raw(self.sky, SKY_BASE, True), None), 1
        if key == 'cap':
            return (self.raw(self.sky, SKY_CAP, True), None), 1
        if key[0] == 'window':
            top = clear.copy()
            d = ImageDraw.Draw(top)
            if key[1] == 'high':        # the arch, on the wall's upper half
                d.rectangle((4, 10, 11, 15), fill=W_DARK)
                d.line((5, 9, 10, 9), fill=W_DARK)
                d.rectangle((5, 11, 10, 15), fill=W_STONE)
                d.line((6, 10, 9, 10), fill=W_LIGHT)
                d.rectangle((6, 12, 9, 15), fill=W_SKY2)
                d.point((6, 12), fill=W_STONE)
                d.point((9, 12), fill=W_STONE)
                d.line((7, 13, 7, 14), fill=W_GLINT)
                return (self.raw(self.sky, SKY_CAP, True), top), 1
            d.rectangle((4, 0, 11, 7), fill=W_DARK)
            d.rectangle((5, 0, 10, 6), fill=W_STONE)
            d.rectangle((6, 0, 9, 4), fill=W_SKY)
            d.line((6, 1, 9, 1), fill=W_STONE)
            d.line((3, 7, 12, 7), fill=W_DARK)
            d.line((4, 6, 11, 6), fill=W_LIGHT)
            return (self.raw(self.sky, SKY_BASE, True), top), 1
        if key[0] == 'top':
            north, east, south, west = key[1:]
            im = self.raw(self.sky, SKY_FLOOR, True)
            px = im.load()
            for y in range(16):
                for x in range(16):
                    r, g, b, a = px[x, y]
                    px[x, y] = (int(r * .55), int(g * .55), int(b * .6), 255)
            d = ImageDraw.Draw(im)
            if north:
                d.line((0, 0, 15, 0), fill=TOP_LIGHT)
            if west:
                d.line((0, 0, 0, 15), fill=TOP_LIGHT)
            if east:
                d.line((15, 0, 15, 15), fill=TOP_DARK)
            if south:
                d.rectangle((0, 14, 15, 15), fill=TOP_DARK)
            return (im, None), 1
        if key[0] == 'mat':
            return (self.raw(self.sky, SKY_MAT[key[1]], True), None), 1
        if key[0] == 'slab':
            _, ground, left, right, first, last = key
            top = clear.copy()
            d = ImageDraw.Draw(top)
            x0, x1 = (1 if left else 0), (14 if right else 15)
            y0, y1 = (1 if first else 0), (13 if last else 15)
            d.rectangle((x0, y0, x1, y1), fill=SLAB_FILL)
            if left:
                d.line((x0, y0, x0, y1), fill=SLAB_LINE)
            if right:
                d.line((x1 - 1, y0, x1 - 1, y1), fill=SLAB_SHADE)
                d.line((x1, y0, x1, y1), fill=SLAB_LINE)
            if first:
                d.line((x0, y0, x1, y0), fill=SLAB_LINE)
            if last:
                d.rectangle((x0, y1 - 2, x1, y1 - 1), fill=SLAB_SHADE)
                d.line((x0, y1, x1, y1), fill=SLAB_LINE)
                if left:
                    d.line((x0, y1 - 2, x0, y1), fill=SLAB_LINE)
                if right:
                    d.line((x1, y1 - 2, x1, y1), fill=SLAB_LINE)
            for a, b, c, e, there in ((3, y0, 3, y1, left), (x0, 3, x1, 3, first)):
                if there:       # a seam inside the edge, as on a cushion
                    d.line((max(a, 3 if left else 0), max(b, 3 if first else 0),
                            min(c, 12 if right else 15), min(e, 10 if last else 15)), fill=SLAB_SHADE)
            for cx, cy, there in ((x0, y0, left and first), (x1, y0, right and first),
                                  (x0, y1, left and last), (x1, y1, right and last)):
                if there:       # rounded corners
                    top.putpixel((cx, cy), (0, 0, 0, 0))
            return (self.ground(ground), top), 1
        thing, ground = key
        top = {'up': lambda: self.raw(self.cave, CAVE_LADDER)[1],
               'down': lambda: lift(self.raw(self.cave, CAVE_LADDER_HOLE, True)),
               'pit': lambda: lift(self.raw(self.cave, CAVE_HOLE, True)),
               # (without the edge of the desk it stood at)
               'chair': lambda: self.raw(self.house, HOUSE_CHAIR)[1].crop((0, 2, 16, 18)),
               'bed_head': lambda: self.bed_head(),
               'bed_foot': lambda: self.raw(self.house, HOUSE_BED[1])[1]}[thing]()
        return (self.ground(ground), top), 1

    def bed_head(self):
        """The bed's head off the house's floor (its blanket is the top layer)."""
        bottom, top = self.raw(self.house, HOUSE_BED[0])
        im = lift(bottom, ((0, 0), (15, 0)))
        im.alpha_composite(top)
        return im

    def piece(self, key, behaviour):
        """The number of the metatile that draws key and behaves as told."""
        k = (key, behaviour)
        if k not in self.slot:
            self.slot[k] = ff.NPM + len(self.slot)
            self.back[self.slot[k]] = k
        return self.slot[k]

    def metatile(self, n):
        key, behaviour = self.back[n]
        img, lt = self.art(key)
        return img, behaviour, lt

    def layout(self, name):
        m = json.load(open(os.path.join(self.repo, 'data/maps', name, 'map.json')))
        lay = self.layouts[m['layout']]
        g = read_plan(os.path.join(HERE, 'tower_plans', name + '.bin'), lay['width'])
        assert len(g) == lay['height']
        p = plan(g)
        grid = [[(v & 0xFC00) | self.piece(p[(x, y)], self.name_of[self.old_attr[(v & 0x3FF) - ff.NPM] & 0x1FF])
                 for x, v in enumerate(row)] for y, row in enumerate(g)]
        black = self.piece('black', self.name_of[0])
        return {'width': lay['width'], 'height': lay['height']}, grid, [[black | 0x400] * 2] * 2


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--emerald', default='../pokeemerald')
    ap.add_argument('--repo', default='.')
    ap.add_argument('--preview', metavar='OUT.png')
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    stone = Stone(a.emerald, repo, ours)
    if a.preview:
        preview(stone, FLOORS, a.preview)
        return
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    pc.ESCALATOR, pc.BEHAVIOURS = [], {name: name for name in ours}
    pc.build(repo, stone, ours, primary, TILESET, CAMEL, AFTER,
             [(name, [name], None) for name in FLOORS], pack_tries=400)


if __name__ == '__main__':
    main()
