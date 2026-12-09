#!/usr/bin/env python3
"""Writes src/data/ilex_tree_sway.h: the frames that make the tips of Ilex
Forest's trees sway.

Every tall tree of the forest ends in the same tip (FireRed's 0x00E/0x00F,
32x16 pixels). Its top six rows lie wholly in the two middle 8x8 tiles of the
tip, and each of those tiles is only ever drawn at that place and never
flipped, so the tip can lean by rewriting those few tiles in video memory
(TilesetAnim_CrystalForestCave in src/tileset_anims.c). Nothing in the
tileset itself changes: no metatile, palette or map square.

A frame moves the rows of the tip sideways (the top rows furthest). Where the
tip is drawn in one piece with what stands behind it (the skirt of the tree
above), the pixel it uncovers repeats the one beside it.

    python3 porting/crystal_art/ilex_sway.py [--check]

rebuild.py runs it after the tilesets are built, because the tile numbers of
the secondary tileset change with any rebuild. Exit status 1 if a tile of the
tip is used anywhere else or flipped (then the sway would show there too)."""
import json, os, struct, sys
from collections import Counter
from PIL import Image

TILESET = 'crystal_forest_cave'
CAMEL = 'CrystalForestCave'
LAYOUT = 'IlexForest_Layout'
NPT = 640       # tiles in the primary tileset
BASE = 0x280    # first secondary metatile
ROWS = 6        # rows of the tip that move (they fit in the middle tiles)
# sideways offset of each moving row, top row first, for the lean to the right;
# the lean to the left mirrors it
LEAN = ([1, 1, 1, 0, 0, 0], [1, 1, 1, 1, 1, 1], [2, 2, 1, 1, 1, 1])
# the order the frames play in: 0 = upright, n = LEAN[n-1], -n = the same to the left
SEQUENCE = (0, 0, 1, 2, 3, 3, 2, 1, 0, 0, -1, -2, -3, -3, -2, -1)


class Forest:
    def __init__(self, repo):
        self.repo = repo
        self.pd = os.path.join(repo, 'data/tilesets/primary/general')
        self.sd = os.path.join(repo, 'data/tilesets/secondary', TILESET)
        self.pim = Image.open(os.path.join(self.pd, 'tiles.png'))
        self.sim = Image.open(os.path.join(self.sd, 'tiles.png'))
        self.pmeta = open(os.path.join(self.pd, 'metatiles.bin'), 'rb').read()
        self.smeta = open(os.path.join(self.sd, 'metatiles.bin'), 'rb').read()
        self.var = {}
        for line in open(os.path.join(self.sd, 'variants.txt')):
            if not line.startswith('#'):
                p = line.split()
                self.var[int(p[0], 16)] = p[2]
        self._tiles = {}

    def tile(self, t):
        if t not in self._tiles:
            im, n = (self.pim, t) if t < NPT else (self.sim, t - NPT)
            w = im.width // 8
            x, y = (n % w) * 8, (n // w) * 8
            self._tiles[t] = [[im.getpixel((x + i, y + j)) for i in range(8)] for j in range(8)]
        return self._tiles[t]

    def meta(self, m):
        d, k = (self.pmeta, m) if m < BASE else (self.smeta, m - BASE)
        return struct.unpack_from('<8H', d, k * 16)

    def layer(self, m, n):
        """16x16 colour indices of one layer of a metatile."""
        e, g = self.meta(m), [[0] * 16 for _ in range(16)]
        for q in range(4):
            v = e[n * 4 + q]
            d = self.tile(v & 0x3FF)
            for j in range(8):
                for i in range(8):
                    g[(q // 2) * 8 + j][(q % 2) * 8 + i] = d[7 - j if v & 0x800 else j][7 - i if v & 0x400 else i]
        return g

    def tip_side(self, m):
        """'L' or 'R' when the square carries that half of a tip."""
        v = self.var.get(m, '')
        if '|tip' in v:
            return v[-1]
        if v[:1] in ('T', 'L', 'X') and v[1:2] in ('L', 'R'):
            return v[1]
        return None

    def squares(self):
        """Every metatile the forest shows (map and border), padded with border."""
        lays = json.load(open(os.path.join(self.repo, 'data/layouts/layouts.json')))['layouts']
        lay = next(x for x in lays if x and x['name'] == LAYOUT)
        w, h = lay['width'], lay['height']
        grid = struct.unpack('<%dH' % (w * h), open(os.path.join(self.repo, lay['blockdata_filepath']), 'rb').read())
        border = struct.unpack('<4H', open(os.path.join(self.repo, lay['border_filepath']), 'rb').read())
        pad = 8
        return {(x, y): (grid[y * w + x] if 0 <= x < w and 0 <= y < h else border[(x & 1) + 2 * (y & 1)]) & 0x3FF
                for y in range(-pad, h + pad) for x in range(-pad, w + pad)}


def build(repo='.'):
    """-> (tiles {tile number: 7 frames of 8x8 colour indices}, problems)."""
    f, problems = Forest(repo), []
    ids = {v: k for k, v in f.var.items()}
    if 'TL' not in ids or 'TR' not in ids:
        return {}, ['%s has no tree tip (TL/TR)' % TILESET]
    left, right = f.layer(ids['TL'], 1), f.layer(ids['TR'], 1)
    tip = [left[j] + right[j] for j in range(16)]          # the tip alone, 32x16, 0 = clear
    for j in range(ROWS):
        span = [i for i in range(32) if tip[j][i]]
        reach = max(abs(lean[j]) for lean in LEAN)
        if min(span) - reach < 8 or max(span) + reach > 23:
            problems.append('row %d of the tip does not stay inside the middle tiles' % j)
    # the middle tile of the tip's top half in every square that carries a tip
    side_of = {}
    for m in sorted(f.var):
        s = f.tip_side(m)
        if not s:
            continue
        x0 = 0 if s == 'L' else 16
        top = f.layer(m, 1)
        lay = 1 if all(top[j][i] for j in range(16) for i in range(16) if tip[j][x0 + i]) else 0
        g = f.layer(m, lay)
        if any(tip[j][x0 + i] and g[j][i] != tip[j][x0 + i] for j in range(ROWS) for i in range(16)):
            problems.append('metatile %03X (%s) draws another tip' % (m, f.var[m]))
        v = f.meta(m)[lay * 4 + (1 if s == 'L' else 0)]
        if v & 0xC00 or v >> 12:
            problems.append('metatile %03X (%s): tip tile flipped or not in palette 0' % (m, f.var[m]))
        if side_of.setdefault(v & 0x3FF, s) != s:
            problems.append('tile %03X is both halves of the tip' % (v & 0x3FF))
    # each of them must be drawn nowhere else, and never flipped
    sq = f.squares()
    beside = {t: Counter() for t in side_of}
    for (x, y), m in sq.items():
        e = f.meta(m)
        for n in range(2):
            for q in range(4):
                v = e[n * 4 + q]
                t = v & 0x3FF
                if t not in side_of:
                    continue
                want = 1 if side_of[t] == 'L' else 0
                if v & 0xC00 or q != want or f.tip_side(m) != side_of[t]:
                    problems.append('tile %03X is also drawn in metatile %03X at (%d,%d)' % (t, m, x, y))
                other = sq.get((x + (1 if want else -1), y))
                if other is not None:
                    beside[t][f.meta(other)[n * 4 + (1 - want)] & 0x3FF] += 1
    if problems:
        return {}, sorted(set(problems))

    def frame(t, lean):
        side = side_of[t]
        x0 = 8 if side == 'L' else 16
        mate = f.tile(beside[t].most_common(1)[0][0]) if beside[t] else None
        d = [row[:] for row in f.tile(t)]
        for j in range(ROWS):
            s = lean[j]
            if not s:
                continue
            row = d[j][:]
            for x in range(8):
                X = x0 + x
                if tip[j][X - s]:
                    row[x] = tip[j][X - s]                  # the tip, moved
                elif tip[j][X]:                             # uncovered: what is beside the tip
                    k = X
                    while tip[j][k]:
                        k += 1 if s < 0 else -1
                    if x0 <= k < x0 + 8:
                        row[x] = d[j][k - x0]
                    else:
                        row[x] = mate[j][k - (16 if side == 'L' else 8)] if mate else 0
            d[j] = row
        return d

    out = {}
    for t in sorted(side_of):
        frames = [f.tile(t)]
        frames += [frame(t, lean) for lean in LEAN]
        frames += [frame(t, [-v for v in lean]) for lean in LEAN]
        out[t] = frames
    return out, []


def pack(d):
    """8x8 colour indices -> the 32 bytes of a 4bpp tile, as 16 u16."""
    b = bytearray()
    for row in d:
        for i in range(0, 8, 2):
            b.append(row[i] | row[i + 1] << 4)
    return struct.unpack('<16H', bytes(b))


def text(tiles):
    n = len(LEAN)
    seq = [v if v >= 0 else n - v for v in SEQUENCE]
    out = ['// Generated by porting/crystal_art/ilex_sway.py (rebuild.py runs it). Do not edit.',
           '// The swaying tips of Ilex Forest\'s trees: the 8x8 tiles that hold the top of',
           '// a tip, each as frame 0 (upright), %d leaning right and %d leaning left.' % (n, n),
           '',
           '#define ILEX_SWAY_TILES %d' % len(tiles),
           '#define ILEX_SWAY_FRAMES %d' % (1 + 2 * n),
           '#define ILEX_SWAY_STEPS %d' % len(seq),
           '',
           'static const u16 sIlexSwayTiles[ILEX_SWAY_TILES] = {%s};' % ', '.join('0x%03X' % t for t in sorted(tiles)),
           '',
           'static const u8 sIlexSwaySteps[ILEX_SWAY_STEPS] = {%s};' % ', '.join(map(str, seq)),
           '',
           'static const u16 sIlexSwayFrames[ILEX_SWAY_FRAMES][ILEX_SWAY_TILES][16] = {']
    for k in range(1 + 2 * n):
        out.append('    {')
        for t in sorted(tiles):
            out.append('        {%s},' % ', '.join('0x%04X' % v for v in pack(tiles[t][k])))
        out.append('    },')
    out += ['};', '']
    return '\n'.join(out)


def hook(repo):
    """The tileset's header names the animation."""
    hp = os.path.join(repo, 'data/tilesets/headers.inc')
    t = open(hp).read()
    a = t.index('gTileset_%s::' % CAMEL)
    b = t.index('@ animation callback', a)
    line = t.rindex('\n', a, b) + 1
    new = t[:line] + '\t.4byte InitTilesetAnim_%s ' % CAMEL + t[b:]
    if new != t:
        open(hp, 'w').write(new)
        return True
    return False


def main():
    repo = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
    tiles, problems = build(repo)
    if problems:
        raise SystemExit('ilex_sway: ' + '\n           '.join(problems))
    path = os.path.join(repo, 'src/data/ilex_tree_sway.h')
    new = text(tiles)
    same = os.path.exists(path) and open(path).read() == new
    if '--check' in sys.argv:
        if not same:
            raise SystemExit('ilex_sway: src/data/ilex_tree_sway.h is out of date (run rebuild.py)')
    else:
        if not same:
            open(path, 'w').write(new)
        hook(repo)
    print('ilex_sway: %d tiles sway (%s)' % (len(tiles), ' '.join('%03X' % t for t in sorted(tiles))))


if __name__ == '__main__':
    main()
