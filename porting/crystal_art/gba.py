"""Turn 16x16 RGB(A) metatile art into a GBA secondary tileset.

The Crystal map converter keeps one metatile per Crystal block quadrant. This
module takes the art for each of those metatiles as two RGBA layers (bottom,
top), and writes tiles.png, palettes/07..12.pal, metatiles.bin and
metatile_attributes.bin for a secondary tileset that sits on top of the
General primary tileset:

- 8x8 tiles that already exist in General (same pixels, same palette, any
  flip) are referenced there, so General's animated water and flowers keep
  animating and cost no secondary space;
- tiles whose colors all fit one of General's palettes use that palette;
- everything else gets packed into the six secondary palettes, merging the
  closest colors when the art has more colors than fit.
"""
import math
import os
import random
import struct
import sys

from PIL import Image

NUM_TILES_IN_PRIMARY = 640
NUM_PRIMARY_PALS = 7
NUM_SECONDARY_PALS = 6
MAX_SECONDARY_TILES = 1024 - 640
LAYER_NORMAL, LAYER_COVERED, LAYER_SPLIT = 0, 1, 2
# MB_POND_WATER, MB_SOOTOPOLIS_DEEP_WATER, MB_PUDDLE, MB_UNUSED_SOOTOPOLIS_DEEP_WATER_2,
# MB_ICE, MB_REFLECTION_UNDER_BRIDGE (MetatileBehavior_IsReflective / IsIce)
REFLECTIVE = {0x10, 0x14, 0x16, 0x1A, 0x20, 0x2B}
# Palette colours the day/night system repaints at night (lit windows, see
# data/tilesets/overrides.inc, gTilesetPalOverrides_General): General's
# palette 2 colour 15 and colours 10-14 of the first secondary palette (7).
# Art must not use them, or it turns window-yellow in the evening.
NIGHT_LIT = {2: {15}, 7: {10, 11, 12, 13, 14}}
FIRST_SEC_PAL_COLORS = min(NIGHT_LIT[NUM_PRIMARY_PALS]) - 1     # colours 1-9 only


def c5(rgb):
    """8-bit RGB -> GBA 5-bit RGB tuple."""
    return (rgb[0] >> 3, rgb[1] >> 3, rgb[2] >> 3)


def c8(c):
    return (c[0] << 3, c[1] << 3, c[2] << 3)


def read_jasc(path):
    v = open(path).read().split()
    n = int(v[2])
    nums = list(map(int, v[3:3 + n * 3]))
    return [tuple(nums[i:i + 3]) for i in range(0, n * 3, 3)]


def write_jasc(path, colors):
    lines = ['JASC-PAL', '0100', '16'] + ['%d %d %d' % c for c in colors]
    with open(path, 'w', newline='\r\n') as f:
        f.write('\n'.join(lines) + '\n')


def _flips(px):
    """px: 64-tuple row-major. Yields (pixels, hflip, vflip)."""
    rows = [px[i * 8:i * 8 + 8] for i in range(8)]
    yield px, 0, 0
    yield tuple(v for r in rows for v in r[::-1]), 1, 0
    yield tuple(v for r in rows[::-1] for v in r), 0, 1
    yield tuple(v for r in rows[::-1] for v in r[::-1]), 1, 1


class Primary:
    """The General primary tileset: tiles, palettes, metatiles."""

    def __init__(self, tdir):
        img = Image.open(os.path.join(tdir, 'tiles.png'))
        self.tw = img.width // 8
        self.px = img.load()
        self.ntiles = (img.width // 8) * (img.height // 8)
        self.pals = [[c5(c) for c in read_jasc(os.path.join(tdir, 'palettes', '%02d.pal' % i))]
                     for i in range(NUM_PRIMARY_PALS)]
        meta = open(os.path.join(tdir, 'metatiles.bin'), 'rb').read()
        self.meta = [struct.unpack_from('<8H', meta, i * 16) for i in range(len(meta) // 16)]
        # color-pixel signature -> (tile, pal, hflip, vflip) for every (tile, pal) General uses
        self.lookup = {}
        seen = set()
        for ent in self.meta:
            for v in ent:
                t, pal = v & 0x3FF, v >> 12
                if (t, pal) in seen or t >= self.ntiles or pal >= NUM_PRIMARY_PALS:
                    continue
                seen.add((t, pal))
                idx = self.tile_indices(t)
                if all(i == 0 for i in idx):
                    continue
                sig = tuple(None if i == 0 else self.pals[pal][i] for i in idx)
                for fpx, h, vf in _flips(sig):
                    self.lookup.setdefault(fpx, (t, pal, h, vf))

    def tile_indices(self, t):
        tx, ty = (t % self.tw) * 8, (t // self.tw) * 8
        return tuple(self.px[tx + x, ty + y] for y in range(8) for x in range(8))

    def metatile_layers(self, n):
        """Return (bottom, top) RGBA 16x16 images of General metatile n."""
        ent = self.meta[n]
        out = []
        for layer in range(2):
            im = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
            p = im.load()
            for q in range(4):
                v = ent[layer * 4 + q]
                t, hf, vf, pal = v & 0x3FF, v & 0x400, v & 0x800, v >> 12
                if t >= self.ntiles:
                    continue
                idx = self.tile_indices(t)
                for y in range(8):
                    for x in range(8):
                        i = idx[(7 - y if vf else y) * 8 + (7 - x if hf else x)]
                        if i:
                            p[(q % 2) * 8 + x, (q // 2) * 8 + y] = c8(self.pals[pal][i]) + (255,)
            out.append(im)
        return out[0], out[1]


def _day_colors(pal, pi):
    """Colours of primary palette pi that keep their colour at night."""
    return {c for i, c in enumerate(pal) if i and i not in NIGHT_LIT.get(pi, ())}


def _tile_sigs(im):
    """RGBA 16x16 -> four 64-tuples of 5-bit colors (None = transparent)."""
    p = im.load()
    out = []
    for q in range(4):
        ox, oy = (q % 2) * 8, (q // 2) * 8
        sig = []
        for y in range(8):
            for x in range(8):
                r, g, b, a = p[ox + x, oy + y]
                sig.append(c5((r, g, b)) if a >= 128 else None)
        out.append(tuple(sig))
    return out


def _dist(a, b):
    # perceptual-ish weighting
    return 3 * (a[0] - b[0]) ** 2 + 4 * (a[1] - b[1]) ** 2 + 2 * (a[2] - b[2]) ** 2


class TilesetTooBig(Exception):
    pass


# FireRed's rock colours (5-bit): merged last, so a crowded tileset does not
# grey out its boulders and cliffs
KEEP_COLORS = {(18, 13, 13), (23, 18, 17), (29, 26, 24), (27, 24, 20), (15, 9, 9), (11, 7, 8), (15, 15, 16)}


_CAPS = [FIRST_SEC_PAL_COLORS] + [15] * (NUM_SECONDARY_PALS - 1)


def _maximal(sets):
    out = []
    for s in sorted(set(sets), key=lambda s: (-len(s), sorted(s))):
        if not any(s <= k for k in out):
            out.append(s)
    return out


def _settle(sets, seed=0, iters=120000, start=None):
    """Sort colour sets into the secondary palettes with as few colours too
    many as it can find (simulated annealing; the same every run).
    Returns (colours too many, [colour set of each palette])."""
    rnd = random.Random(seed)
    cols = sorted(set().union(*sets)) if sets else []
    bit = {c: 1 << i for i, c in enumerate(cols)}
    masks = [sum(bit[c] for c in s) for s in sets]
    nb, n = len(_CAPS), len(masks)
    members = [set() for _ in _CAPS]
    union = [0] * nb
    where = [0] * n

    def over(b, m):
        return max(0, m.bit_count() - _CAPS[b])

    first = [None if start is None else sum(bit[c] for c in p if c in bit) for p in start or _CAPS]
    for i in sorted(range(n), key=lambda i: -masks[i].bit_count()):
        m = masks[i]
        home = None
        if start is not None:
            home = next((b for b in range(nb) if m & ~first[b] == 0), None)
        if home is None:
            home = min(range(nb), key=lambda b: (over(b, union[b] | m), (m & ~union[b]).bit_count()))
        where[i] = home
        members[home].add(i)
        union[home] |= m
    cost = sum(over(b, union[b]) for b in range(nb))
    best = (cost, list(union))
    hot = 0.4 if start else 1.5
    rand, randrange, exp = rnd.random, rnd.randrange, math.exp
    for it in range(iters):
        if cost == 0:
            break
        i = randrange(n)
        a, b = where[i], randrange(nb)
        if a == b:
            continue
        m = masks[i]
        ua = 0
        for k in members[a]:
            if k != i:
                ua |= masks[k]
        ub = union[b] | m
        d = over(a, ua) + over(b, ub) - over(a, union[a]) - over(b, union[b])
        if d <= 0 or rand() < exp(-d / (hot * (1 - it / iters) + 0.05)):
            where[i] = b
            members[a].discard(i)
            members[b].add(i)
            union[a], union[b] = ua, ub
            cost += d
            if cost < best[0]:
                best = (cost, list(union))
    return best[0], [{c for c in cols if bit[c] & u} for u in best[1]]


def _pack_tight(pending, remap, held, link):
    """Fit the colour sets of the tiles in `pending` into the secondary
    palettes: sort them as well as can be found, and only where a palette
    still has colours too many, merge the closest two colours in it.
    Colours in `held` (squares the next map shows too) are merged last and
    never given up for another. When one does go, the merge is noted in
    `link` ({colour: colour}, one for all tilesets), and every tileset that
    shows the colour at a map edge makes the same merge, so the two sides
    of the edge stay alike. Adds the merges to remap; returns
    (palettes, number of merges, the held colours as they end up)."""
    freq = {}
    for sig in pending:
        for c in sig:
            if c is not None:
                freq[c] = freq.get(c, 0) + 1

    def sets_now():
        return _maximal(frozenset(remap.get(c, c) for c in sig if c is not None) for sig in pending)

    def over_of(bins):
        return sum(max(0, len(b) - cap) for b, cap in zip(bins, _CAPS))

    def follow():
        # merges other tilesets made of colours that show at a map edge here
        while True:
            x = next((x for x in sorted({remap.get(c, c) for c in held}) if x in link), None)
            if x is None:
                return
            if os.environ.get('PACK_DEBUG'):
                print('  follow %s -> %s' % (x, link[x]), file=sys.stderr)
            for c in list(freq):
                if remap.get(c, c) == x:
                    remap[c] = link[x]

    follow()
    sets = sets_now()
    cost, bins = min((_settle(sets, seed) for seed in range(4)), key=lambda r: r[0])
    merges = 0
    while cost:
        live = {remap.get(c, c) for c in held}
        used, was = {}, {}
        for c, f in freq.items():
            used[remap.get(c, c)] = used.get(remap.get(c, c), 0) + f
            was.setdefault(remap.get(c, c), []).append(c)
        best = None
        for bi, b in enumerate(bins):
            if len(b) <= _CAPS[bi]:
                continue
            cols = sorted(b)
            for i, x in enumerate(cols):
                for y in cols[i + 1:]:
                    keep, drop = (x, y) if used[x] >= used[y] else (y, x)
                    if drop in live and keep not in live:
                        keep, drop = drop, keep     # a square the next map shows too keeps its colour
                    # The less the colour changes the better, and the fewer
                    # tiles change with it; how far it moves counts most, so
                    # that a rare but distinct colour (the red stripes of
                    # Sprout Tower's roof) is not the first to go.
                    # Measured from the colours the art has, not from what
                    # earlier merges made of them: or a colour drifts away
                    # in small steps (a cream gable into the tan of its roof).
                    d = max(_dist(c, keep) for c in was[drop]) * used[drop] ** 0.25
                    if x in KEEP_COLORS or y in KEEP_COLORS:
                        d *= 4          # rocks and cliffs keep their shading
                    if x in live and y in live:
                        d *= 2          # both show at a map edge: every tileset has to follow
                    if best is None or d < best[0]:
                        best = (d, keep, drop)
        _, keep, drop = best
        if os.environ.get('PACK_DEBUG'):
            print('  merge %s -> %s  dist %.1f  tiles %d / %d%s' % (drop, keep, _dist(keep, drop), used[drop], used[keep],
                  '  (edge)' if drop in live else ''), file=sys.stderr)
        for c in list(freq):
            if remap.get(c, c) == drop:
                remap[c] = keep
        merges += 1
        if drop in live:
            for c, v in list(link.items()):
                if v == drop:
                    link[c] = keep
            link[drop] = keep
            follow()
        bins = [{remap.get(c, c) for c in b} for b in bins]
        sets = sets_now()
        cost, bins = min([_settle(sets, 0, 40000, start=bins), _settle(sets, merges, 40000)],
                         key=lambda r: r[0])
    return bins, merges, {remap.get(c, c) for c in held}


def build(out_dir, primary, metatiles, behaviors, shared=(), tight=False, link=None,
          pack_tries=0, keep_free=()):
    """Write a secondary tileset.

    metatiles: list of (bottom RGBA 16x16, top RGBA 16x16 or None).
    behaviors: list of int behavior values, one per metatile.
    The bottom layer must be fully opaque.
    tight: pack the colours with the slower packer, which merges far fewer
      of them (_pack_tight). The outdoor tilesets use it.
    shared: indices of squares that a map next door shows as well; with
      tight, their colours are the last to be merged, and merged alike in
      every tileset through `link` (see _pack_tight), so that both sides of
      a map edge keep the same look. A merge added to link by a later
      tileset asks for the earlier ones to be built again: stats['edge']
      has the colours to look for (rebuild.py does this).
    pack_tries: when the colour sets do not fit the palettes in the usual
    order, try this many other orders (always the same ones) before merging
    any colours. 0 leaves every existing tileset exactly as it packs today.
    keep_free: palette slots (7-12) the art must stay out of, for a room where
    something loads its own colours over them: the shop's buy menu takes slot
    11 while it shows the room beside its list. Needs a palette to spare.
    """
    # 1. signatures per layer
    layers = []
    for bottom, top in metatiles:
        b = _tile_sigs(bottom.convert('RGBA'))
        b = [tuple(c if c is not None else (0, 0, 0) for c in s) for s in b]
        t = _tile_sigs(top.convert('RGBA')) if top is not None else None
        if t is not None and all(all(c is None for c in s) for s in t):
            t = None
        layers.append((b, t))

    # 2. tiles that need a secondary palette
    def primary_fit(sig):
        if sig in primary.lookup:
            return ('pri',) + primary.lookup[sig]
        cols = {c for c in sig if c is not None}
        for pi, pal in enumerate(primary.pals):
            if cols <= _day_colors(pal, pi):
                return ('pripal', pi)
        return None

    pending = {}
    for b, t in layers:
        for sig in b + (t or []):
            if all(c is None for c in sig):
                continue
            if primary_fit(sig) is None:
                pending[sig] = None

    # 3. pack color sets into 6 palettes, merging colors until they fit
    remap = {}

    def mapped(sig):
        return tuple(None if c is None else remap.get(c, c) for c in sig)

    def try_pack():
        sets = {}
        for sig in pending:
            s = frozenset(c for c in mapped(sig) if c is not None)
            if len(s) > 15:
                return None
            sets[s] = sets.get(s, 0) + 1
        def place(order):
            pals = []
            for s in order:
                if any(s <= p for p in pals):
                    continue
                best, bi = None, -1
                for i, p in enumerate(pals):
                    u = p | s
                    if len(u) <= 15 and (best is None or len(u) - len(p) < best):
                        best, bi = len(u) - len(p), i
                if bi >= 0:
                    pals[bi] = pals[bi] | s
                elif len(pals) < NUM_SECONDARY_PALS:
                    pals.append(set(s))
                else:
                    return None
            # the first secondary palette has only colours 1-9 that stay put at night:
            # it gets the smallest set (or none, when a palette is free)
            if len(pals) < NUM_SECONDARY_PALS:
                pals.insert(0, set())
            small = min(range(len(pals)), key=lambda i: len(pals[i]))
            if len(pals[small]) > FIRST_SEC_PAL_COLORS:
                return None
            pals.insert(0, pals.pop(small))
            return pals

        pals = place(sorted(sets, key=lambda s: -len(s)))
        if pals is None and pack_tries:
            # largest sets first spreads shared colours over every palette; another
            # order often fits where that one does not
            order = sorted(sets, key=lambda s: (-len(s), sorted(s)))
            rng = random.Random(0)
            for _ in range(pack_tries):
                rng.shuffle(order)
                pals = place(order)
                if pals is not None:
                    break
        return pals

    freq = {}
    for sig in pending:
        for c in sig:
            if c is not None:
                freq[c] = freq.get(c, 0) + 1
    merges = 0
    edge = set()
    if tight:
        held = set()
        for k in shared:
            b, t = layers[k]
            for sig in b + (t or []):
                if sig in pending:
                    held.update(c for c in sig if c is not None)
        if os.environ.get('PACK_DEBUG'):
            print('pack', out_dir, file=sys.stderr)
        pals, merges, edge = _pack_tight(pending, remap, held, {} if link is None else link)
        if os.environ.get('PACK_DEBUG'):
            for c in sorted(freq):
                if remap.get(c, c) != c:
                    print('  remap %s -> %s  tiles %d' % (c, remap[c], freq[c]), file=sys.stderr)
    else:
        pals = try_pack()
    while pals is None:
        # merge the closest pair of colors still in use
        cols = sorted({remap.get(c, c) for c in freq})
        best = None
        for i, a in enumerate(cols):
            for b2 in cols[i + 1:]:
                d = _dist(a, b2)
                if a in KEEP_COLORS or b2 in KEEP_COLORS:
                    d *= 4          # rocks and cliffs keep their shading
                if best is None or d < best[0]:
                    best = (d, a, b2)
        _, a, b2 = best
        fa = sum(f for c, f in freq.items() if remap.get(c, c) == a)
        fb = sum(f for c, f in freq.items() if remap.get(c, c) == b2)
        keep, drop = (a, b2) if fa >= fb else (b2, a)
        for c in list(freq):
            if remap.get(c, c) == drop:
                remap[c] = keep
        merges += 1
        pals = try_pack()
    pal_lists = [sorted(p) for p in pals]
    for slot in sorted(keep_free):
        i = slot - NUM_PRIMARY_PALS
        if i >= len(pal_lists) or not pal_lists[i]:
            continue
        if len(pal_lists) >= NUM_SECONDARY_PALS:
            raise ValueError('no palette to spare to keep slot %d free' % slot)
        pal_lists.insert(i, [])

    # 4. emit tiles
    sec_tiles = [tuple([0] * 64)]
    sec_lookup = {sec_tiles[0]: (0, 0, 0)}

    def sec_tile(idx):
        for fpx, h, v in _flips(idx):
            if fpx in sec_lookup:
                t, h0, v0 = sec_lookup[fpx]
                return t, h ^ h0, v ^ v0
        sec_tiles.append(idx)
        n = len(sec_tiles) - 1
        sec_lookup[idx] = (n, 0, 0)
        return n, 0, 0

    def entry(sig):
        if all(c is None for c in sig):
            return NUM_TILES_IN_PRIMARY
        f = primary_fit(sig)
        if f and f[0] == 'pri':
            _, t, pal, h, v = f
            return t | (h << 10) | (v << 11) | (pal << 12)
        if f and f[0] == 'pripal':
            pi = f[1]
            pal = primary.pals[pi]
            usable = [i for i in range(1, len(pal)) if i not in NIGHT_LIT.get(pi, ())]
            idx = tuple(0 if c is None else next(i for i in usable if pal[i] == c) for c in sig)
            pslot = pi
        else:
            m = mapped(sig)
            s = {c for c in m if c is not None}
            pi = next(i for i, p in enumerate(pal_lists) if s <= set(p))
            idx = tuple(0 if c is None else 1 + pal_lists[pi].index(c) for c in m)
            pslot = NUM_PRIMARY_PALS + pi
        t, h, v = sec_tile(idx)
        return (NUM_TILES_IN_PRIMARY + t) | (h << 10) | (v << 11) | (pslot << 12)

    meta_out, attr_out = [], []
    for (b, t), beh, (_, top_im) in zip(layers, behaviors, metatiles):
        ents = [entry(s) for s in b]
        ents += [entry(s) for s in t] if t else [NUM_TILES_IN_PRIMARY] * 4
        meta_out.append(ents)
        # a top layer marked 'above' (tree tips) draws over the player (split);
        # any other top layer stays under objects (covered)
        layer = LAYER_NORMAL if not t else LAYER_SPLIT if top_im is not None and top_im.info.get('above') else LAYER_COVERED
        if not t and (beh & 0xFF) in REFLECTIVE:
            # the player's reflection draws between the bottom background and
            # the middle one: a normal square puts its art on the middle one,
            # over the reflection, so reflective squares are covered (art on
            # the bottom background, an empty top)
            layer = LAYER_COVERED
        attr_out.append(beh | (layer << 12))

    if len(sec_tiles) > MAX_SECONDARY_TILES:
        raise TilesetTooBig(f'{out_dir}: {len(sec_tiles)} tiles > {MAX_SECONDARY_TILES}')

    # 5. write files
    os.makedirs(os.path.join(out_dir, 'palettes'), exist_ok=True)
    rows = (len(sec_tiles) + 15) // 16
    img = Image.new('P', (128, rows * 8), 0)
    px = img.load()
    for i, t in enumerate(sec_tiles):
        tx, ty = (i % 16) * 8, (i // 16) * 8
        for k, v in enumerate(t):
            px[tx + k % 8, ty + k // 8] = v
    # Preview palette: the first secondary palette, so the PNG is readable.
    prev = [(0, 0, 0)] + [c8(c) for c in (pal_lists[0] if pal_lists else [])]
    prev += [(0, 0, 0)] * (256 - len(prev))
    img.putpalette([v for c in prev for v in c])
    img.save(os.path.join(out_dir, 'tiles.png'))
    for i in range(NUM_SECONDARY_PALS):
        cols = pal_lists[i] if i < len(pal_lists) else []
        full = [(255, 0, 255)] + [c8(c) for c in cols]
        full += [(0, 0, 0)] * (16 - len(full))
        write_jasc(os.path.join(out_dir, 'palettes', '%02d.pal' % (NUM_PRIMARY_PALS + i)), full)
    with open(os.path.join(out_dir, 'metatiles.bin'), 'wb') as f:
        for e in meta_out:
            f.write(struct.pack('<8H', *e))
    with open(os.path.join(out_dir, 'metatile_attributes.bin'), 'wb') as f:
        for a in attr_out:
            f.write(struct.pack('<H', a))
    if tight:       # with the merges taken over from the neighbours
        merges = sum(1 for c, v in remap.items() if c != v)
    worst = max([_dist(c, v) ** 0.5 for c, v in remap.items()] or [0])
    return dict(tiles=len(sec_tiles), palettes=len(pal_lists), merges=merges, edge=edge, worst=worst)
