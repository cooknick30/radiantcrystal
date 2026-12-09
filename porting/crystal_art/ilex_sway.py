#!/usr/bin/env python3
"""Makes the tall trees of Ilex Forest sway (rebuild.py runs apply() after the
tilesets are built).

A tall tree is 32 pixels wide: a tip (16 rows, FireRed's 0x00E/0x00F, drawn
on the square above the crown or in front of the tree behind), a crown and a
skirt. The sway leans the top of the tree: the upper rows of the tip move
furthest, the rest of the tip and the top half of the crown follow by a pixel,
the skirt and trunk stand still.

FireRed draws its trees with shared and mirrored 8x8 tiles, and a tile that
is drawn mirrored cannot lean one way. So every tile that moves gets a copy
of its own in one block at the end of the forest's tiles (the picture at rest
does not change by a pixel), the metatiles point at the copies, and the
animation (TilesetAnim_CrystalForestCave in src/tileset_anims.c) copies one
frame over the whole block. src/data/ilex_tree_sway.h holds the frames.

- The tip moves as a shape of its own, in front of what is behind it. In the
  upper layer it uncovers the layer below; where it is drawn in one piece
  with its background, the uncovered pixel repeats the one beside it.
- The crown's rows move as a whole across the tree. Past the side of the tree
  they take the pixels of the tree beside it, or repeat their last pixel
  where the tree ends.

    python3 porting/crystal_art/ilex_sway.py --check

says whether the tileset on disk and the header agree."""
import json, os, re, struct, sys
from collections import Counter
from PIL import Image

TILESET = 'crystal_forest_cave'
CAMEL = 'CrystalForestCave'
LAYOUT = 'IlexForest_Layout'
NPT = 640       # tiles in the primary tileset
BASE = 0x280    # first secondary metatile
MAX_TILES = 1024 - NPT
# Sideways offset of each row of the tree (row 0 = top of the tip, 16 = top of
# the crown) for the three leans to the right; the leans to the left mirror them.
LEAN = ([1] * 8 + [0] * 24,
        [1] * 16 + [0] * 16,
        [2] * 8 + [1] * 16 + [0] * 8)
# the order the frames play in: 0 = upright, n = LEAN[n-1], -n = the same to the left
SEQUENCE = (0, 0, 0, 1, 2, 3, 3, 3, 2, 1, 0, 0, 0, -1, -2, -3, -3, -3, -2, -1)
STEP_FRAMES = 10                 # video frames per step of SEQUENCE
LEANS = [0] + list(range(1, len(LEAN) + 1)) + [-k for k in range(1, len(LEAN) + 1)]


def offset(row, k):
    return 0 if not k else (LEAN[abs(k) - 1][row] * (1 if k > 0 else -1))


class Forest:
    def __init__(self, repo):
        self.repo = repo
        self.pd = os.path.join(repo, 'data/tilesets/primary/general')
        self.sd = os.path.join(repo, 'data/tilesets/secondary', TILESET)
        pim = Image.open(os.path.join(self.pd, 'tiles.png'))
        self.sim = Image.open(os.path.join(self.sd, 'tiles.png'))
        self.ptiles = self._cut(pim)
        self.stiles = self._cut(self.sim)
        self.pmeta = open(os.path.join(self.pd, 'metatiles.bin'), 'rb').read()
        self.smeta = bytearray(open(os.path.join(self.sd, 'metatiles.bin'), 'rb').read())
        self.var = {}
        for line in open(os.path.join(self.sd, 'variants.txt')):
            if not line.startswith('#'):
                p = line.split()
                self.var[int(p[0], 16)] = p[2]

    @staticmethod
    def _cut(im):
        px, w = im.load(), im.width // 8
        return [tuple(px[(n % w) * 8 + i, (n // w) * 8 + j] for j in range(8) for i in range(8))
                for n in range(w * (im.height // 8))]

    def tile(self, t):
        if t < NPT:
            return self.ptiles[t]
        return self.stiles[t - NPT] if t - NPT < len(self.stiles) else (0,) * 64

    def meta(self, m):
        d, k = (self.pmeta, m) if m < BASE else (self.smeta, m - BASE)
        return struct.unpack_from('<8H', d, k * 16)

    def entry_px(self, v):
        d = self.tile(v & 0x3FF)
        return [[d[(7 - j if v & 0x800 else j) * 8 + (7 - i if v & 0x400 else i)] for i in range(8)] for j in range(8)]

    def layer(self, m, n):
        """16x16 colour indices of one layer of a metatile."""
        e, g = self.meta(m), [[0] * 16 for _ in range(16)]
        for q in range(4):
            d = self.entry_px(e[n * 4 + q])
            for j in range(8):
                g[(q // 2) * 8 + j][(q % 2) * 8:(q % 2) * 8 + 8] = d[j]
        return g

    def tip_side(self, m):
        """'L' or 'R' when the square carries that half of a tip."""
        v = self.var.get(m, '')
        if '|tip' in v:
            return v[-1]
        if v[:1] in ('T', 'L', 'X') and v[1:2] in ('L', 'R'):
            return v[1]
        return None

    def crown_side(self, m):
        """'L' or 'R' when the square is that half of a crown under a tip."""
        v = self.var.get(m, '')
        return v[1] if v[:1] == 'U' and v[1:2] in ('L', 'R') and '|' not in v else None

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


def plan(f):
    """-> (moving {(metatile, layer, quarter): 7 frames of 64 colour indices}, problems)."""
    problems, moving = [], {}
    ids = {v: k for k, v in f.var.items()}
    if 'TL' not in ids or 'TR' not in ids:
        return {}, ['%s has no tree tip (TL/TR)' % TILESET]
    left, right = f.layer(ids['TL'], 1), f.layer(ids['TR'], 1)
    tip = [left[j] + right[j] for j in range(16)]          # the tip alone, 32x16, 0 = clear
    sq = f.squares()

    def pal0(m, n, quarters):
        e = f.meta(m)
        return all(e[n * 4 + q] >> 12 == 0 for q in quarters)

    def put(m, n, grids, rows):
        """grids: per lean the layer's 16x16 after it; rows: which half moves."""
        for q in ((0, 1) if rows == 'top' else (0, 1, 2, 3)):
            frames = tuple(tuple(g[(q // 2) * 8 + j][(q % 2) * 8 + i] for j in range(8) for i in range(8))
                           for g in grids)
            if any(fr != frames[0] for fr in frames):
                moving[(m, n, q)] = frames

    # ---- tips: a shape of its own in front of its background -----------------
    for m in sorted(f.var):
        s = f.tip_side(m)
        if not s:
            continue
        x0 = 0 if s == 'L' else 16
        top = f.layer(m, 1)
        n = 1 if all(top[j][i] for j in range(16) for i in range(16) if tip[j][x0 + i]) else 0
        g = f.layer(m, n)
        if not pal0(m, n, range(4)):
            problems.append('metatile %03X (%s): the tip is not in palette 0' % (m, f.var[m]))
            continue
        grids = []
        for k in LEANS:
            new = [row[:] for row in g]
            for j in range(16):
                d = offset(j, k)
                if not d:
                    continue
                for i in range(16):
                    X = x0 + i
                    if 0 <= X - d < 32 and tip[j][X - d]:
                        # the tip, moved: its own pixel, or the other half's
                        new[j][i] = g[j][i - d] if 0 <= i - d < 16 else tip[j][X - d]
                    elif tip[j][X]:                         # uncovered
                        if n == 1:
                            new[j][i] = 0                   # the layer below shows
                        else:
                            a = i
                            while 0 <= a < 16 and tip[j][x0 + a]:
                                a += 1 if d < 0 else -1
                            new[j][i] = g[j][min(15, max(0, a))]
            grids.append(new)
        put(m, n, grids, 'all')

    # ---- crowns: the top half's rows move as a whole --------------------------
    def comp(m):
        """(top half of the square as seen, which layer shows each 8x8)."""
        b, t = f.layer(m, 0), f.layer(m, 1)
        return [[t[j][i] or b[j][i] for i in range(16)] for j in range(8)]

    beside = {}
    for (x, y), m in sq.items():
        s = f.crown_side(m)
        if s:
            for dx in (-1, 1):
                if (x + dx, y) in sq:
                    beside.setdefault((m, dx), Counter())[sq[(x + dx, y)]] += 1
    for m in sorted(f.var):
        s = f.crown_side(m)
        if not s:
            continue
        if not all(offset(16 + j, k) == 0 for j in range(8, 16) for k in LEANS):
            problems.append('LEAN moves the lower half of the crown, whose tiles are mirrored')
        e = f.meta(m)
        if not pal0(m, 0, (0, 1)) or not pal0(m, 1, (0, 1)):
            problems.append('metatile %03X (%s): the crown is not in palette 0' % (m, f.var[m]))
            continue
        me = comp(m)
        edge = f.var[m].endswith('E')                       # the tree ends on its outer side
        outer = -1 if s == 'L' else 1
        side = {}
        for dx in (-1, 1):
            c = beside.get((m, dx))
            other = c.most_common(1)[0][0] if c else None
            # past the inner side is always the other half; past the outer side
            # the next tree, unless this is the tree's edge
            side[dx] = comp(other) if other is not None and not (edge and dx == outer) else None
        shown = [1 if any(f.entry_px(e[4 + q])[j][i] for j in range(8) for i in range(8)) else 0 for q in (0, 1)]
        grids = {0: [], 1: []}
        for k in LEANS:
            new = [row[:] for row in me]
            for j in range(8):
                d = offset(16 + j, k)
                for i in range(16):
                    a = i - d
                    if 0 <= a < 16:
                        new[j][i] = me[j][a]
                    else:
                        o = side[-1 if a < 0 else 1]
                        new[j][i] = o[j][a % 16] if o else me[j][0 if a < 0 else 15]
            for n in (0, 1):
                g = f.layer(m, n)
                for q in (0, 1):
                    if shown[q] == n:
                        for j in range(8):
                            g[j][q * 8:q * 8 + 8] = new[j][q * 8:q * 8 + 8]
                grids[n].append(g)
        for q in (0, 1):
            # an upper-layer tile that takes the whole picture must not go clear
            # anywhere (the layer below would show through)
            if shown[q] and any(grids[1][a][j][q * 8 + i] == 0 and me[j][q * 8 + i] != 0
                                for a in range(len(LEANS)) for j in range(8) for i in range(8)):
                problems.append('metatile %03X (%s): a clear pixel moves into the crown' % (m, f.var[m]))
        put(m, 0, grids[0], 'top')
        put(m, 1, grids[1], 'top')
    return moving, sorted(set(problems))


def old_block(repo):
    """(first tile, count, frame 0 of each) from the header on disk, or None."""
    path = os.path.join(repo, 'src/data/ilex_tree_sway.h')
    if not os.path.exists(path):
        return None
    t = open(path).read()
    a = re.search(r'#define ILEX_SWAY_FIRST_TILE (\d+)', t)
    b = re.search(r'#define ILEX_SWAY_TILES (\d+)', t)
    c = re.search(r'sIlexSwayFrames\[[^=]*=\s*\{\s*\{(.*?)\n    \},', t, re.S)
    if not (a and b and c):
        return None
    words = [int(w, 16) for w in re.findall(r'0x[0-9A-F]{4}', c.group(1))]
    data = struct.pack('<%dH' % len(words), *words)
    tiles = [tuple(v for byte in data[n * 32:n * 32 + 32] for v in (byte & 15, byte >> 4)) for n in range(int(b.group(1)))]
    return int(a.group(1)), int(b.group(1)), tiles


def apply(repo='.', write=True):
    """Give the moving tiles their block and write the header. Works on a
    freshly built tileset and on one that already has its block.
    -> (number of tiles, problems, whether anything on disk differs)."""
    f = Forest(repo)
    old = old_block(repo)
    while len(f.stiles) > 1 and not any(f.stiles[-1]):       # the picture is padded to whole rows
        f.stiles.pop()
    keep = len(f.stiles)
    if old and old[0] - NPT + old[1] == len(f.stiles) and f.stiles[old[0] - NPT:] == old[2]:
        keep = old[0] - NPT                                  # the old block goes; it is rebuilt below
    moving, problems = plan(f)
    if problems:
        return 0, problems, False
    block, index = [], {}
    for key in sorted(moving):
        frames = moving[key]
        if frames not in index:
            index[frames] = len(block)
            block.append(frames)
    if keep + len(block) > MAX_TILES:
        return 0, ['%s: no room for %d moving tiles' % (TILESET, len(block))], False
    meta = bytearray(f.smeta)
    for (m, n, q), frames in moving.items():
        struct.pack_into('<H', meta, (m - BASE) * 16 + (n * 4 + q) * 2, NPT + keep + index[frames])
    for k in range(len(meta) // 2):                          # nothing else may use the old block
        v = struct.unpack_from('<H', meta, k * 2)[0] & 0x3FF
        if NPT + keep <= v < NPT + len(f.stiles) and keep < len(f.stiles) and (k // 8 + BASE, k % 8 // 4, k % 4) not in moving:
            return 0, ['metatile %03X still uses a tile of the old block' % (k // 8 + BASE)], False
    tiles = f.stiles[:keep] + [fr[0] for fr in block]
    on_disk = Forest._cut(f.sim)
    while len(on_disk) > 1 and not any(on_disk[-1]):
        on_disk.pop()
    img = Image.new('P', (128, (len(tiles) + 15) // 16 * 8), 0)
    px = img.load()
    for i, t in enumerate(tiles):
        for k, v in enumerate(t):
            px[(i % 16) * 8 + k % 8, (i // 16) * 8 + k // 8] = v
    img.putpalette(f.sim.getpalette())
    head = text(NPT + keep, block)
    hpath = os.path.join(repo, 'src/data/ilex_tree_sway.h')
    mpath, tpath = os.path.join(f.sd, 'metatiles.bin'), os.path.join(f.sd, 'tiles.png')
    differs = (bytes(meta) != bytes(f.smeta) or tiles != on_disk
               or not os.path.exists(hpath) or open(hpath).read() != head)
    if write and differs:
        open(mpath, 'wb').write(bytes(meta))
        img.save(tpath)
        open(hpath, 'w').write(head)
    if write:
        hook(repo)
    return len(block), [], differs


def pack(t):
    """64 colour indices -> the 32 bytes of a 4bpp tile, as 16 u16."""
    b = bytes(t[i] | t[i + 1] << 4 for i in range(0, 64, 2))
    return struct.unpack('<16H', b)


def text(first, block):
    n = len(LEAN)
    seq = [v if v >= 0 else n - v for v in SEQUENCE]
    out = ['// Generated by porting/crystal_art/ilex_sway.py (rebuild.py runs it). Do not edit.',
           '// The swaying trees of Ilex Forest: every 8x8 tile that moves has a tile of',
           '// its own in one block of the forest\'s tileset; a frame is that whole block',
           '// (0 = upright, then %d leaning right and %d leaning left).' % (n, n),
           '',
           '#define ILEX_SWAY_FIRST_TILE %d' % first,
           '#define ILEX_SWAY_TILES %d' % len(block),
           '#define ILEX_SWAY_FRAMES %d' % len(LEANS),
           '#define ILEX_SWAY_STEPS %d' % len(seq),
           '#define ILEX_SWAY_STEP_FRAMES %d' % STEP_FRAMES,
           '',
           'static const u8 sIlexSwaySteps[ILEX_SWAY_STEPS] = {%s};' % ', '.join(map(str, seq)),
           '',
           'static const u16 sIlexSwayFrames[ILEX_SWAY_FRAMES][ILEX_SWAY_TILES * 16] = {']
    for k in range(len(LEANS)):
        out.append('    {')
        for frames in block:
            out.append('        %s,' % ', '.join('0x%04X' % v for v in pack(frames[k])))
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


def main():
    repo = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
    check = '--check' in sys.argv
    n, problems, differs = apply(repo, write=not check)
    if problems:
        raise SystemExit('ilex_sway: ' + '\n           '.join(problems))
    if check and differs:
        raise SystemExit('ilex_sway: the tileset or src/data/ilex_tree_sway.h is out of date (run rebuild.py)')
    print('ilex_sway: %d tiles sway' % n)


if __name__ == '__main__':
    main()
