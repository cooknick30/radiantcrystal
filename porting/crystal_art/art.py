"""GBA art for Crystal's tilesets.

Each converted Crystal tileset keeps one metatile per Crystal block quadrant
(see porting/crystal_port/convert_maps.py). This module decides what those
metatiles look like. specs/<crystal tileset>.py lists, by metatile index
(as shown by sheet.py), which GBA art draws each quadrant:

    G(0x05)                      General primary metatile 0x05, both layers
    A('johto.png', 2, 3)         the 16x16 cell at column 2, row 3 of art/johto.png
    over(G(0x01), A(...))        art drawn on top of other art (top layer)
    flat(...)                    flatten all layers into the bottom layer
    roof(A(...))                 recolor a grey roof ramp to the town's roof colors

and region(...) maps a whole grid of metatile indices onto a rectangle of an
art sheet in one go. A quadrant with no rule keeps Crystal's original tiles,
so a tileset can be upgraded a piece at a time.
"""
import colorsys
import importlib.util
import os

from PIL import Image

import gba

HERE = os.path.dirname(os.path.abspath(__file__))
_primary_cache = {}
_sheet_cache = {}
_spec_cache = {}


def sheet(name):
    if name not in _sheet_cache:
        _sheet_cache[name] = Image.open(os.path.join(HERE, 'art', name)).convert('RGBA')
    return _sheet_cache[name]


class Context:
    """What one converted tileset needs to resolve its art rules."""

    def __init__(self, crystal, repo_root, base, roof, gbc_pals, info=None):
        self.c = crystal
        self.base = base            # Crystal tileset name, e.g. 'johto'
        self.roof = roof            # Crystal roof set ('new_bark', ...) or None
        self.gbc_pals = gbc_pals    # {name: [4 x (r, g, b) 0-31]}
        self.info = info
        pdir = os.path.join(repo_root, 'data/tilesets/primary/general')
        if pdir not in _primary_cache:
            _primary_cache[pdir] = gba.Primary(pdir)
        self.primary = _primary_cache[pdir]
        self.rules = load_spec(base)
        self.covered = 0

    def art(self, index, tids):
        rule = self.rules.get(index + gba.NUM_TILES_IN_PRIMARY)
        if rule is None:
            return None
        self.covered += 1
        return self.render(rule)

    def render(self, rule):
        bottom, top = rule(self)
        bottom = bottom.copy()
        if top is not None:
            top = top.copy()
        # bottom layer must be opaque: fill holes with the first opaque color
        return _opaque(bottom), top


def _opaque(im):
    p = im.load()
    fill = next((p[x, y] for y in range(16) for x in range(16) if p[x, y][3] >= 128), (0, 0, 0, 255))
    for y in range(16):
        for x in range(16):
            if p[x, y][3] < 128:
                p[x, y] = fill
    return im


# ---- rule constructors ------------------------------------------------------
# A rule is a function ctx -> (bottom RGBA, top RGBA or None).

def G(n):
    """General primary metatile n."""
    def f(ctx):
        b, t = ctx.primary.metatile_layers(n)
        empty = t.getbbox() is None
        return b, None if empty else t
    return f


def A(name, col, row, w=1, h=1, dx=0, dy=0):
    """16x16 cell of an art sheet (col,row in cells); dx,dy shift in pixels."""
    def f(ctx):
        im = sheet(name).crop((col * 16 + dx, row * 16 + dy, col * 16 + dx + 16, row * 16 + dy + 16))
        return im, None
    return f


def over(base, *layers):
    """Draw layers above base; they go to the top layer (base's top layer is merged in)."""
    def f(ctx):
        b, t = base(ctx)
        top = t.copy() if t is not None else Image.new('RGBA', (16, 16), (0, 0, 0, 0))
        for l in layers:
            lb, lt = l(ctx)
            top = Image.alpha_composite(top, lb)
            if lt is not None:
                top = Image.alpha_composite(top, lt)
        return b, top
    return f


def flat(base, *layers):
    """Everything flattened into the bottom layer."""
    def f(ctx):
        b, t = base(ctx)
        out = b.copy()
        if t is not None:
            out = Image.alpha_composite(out, t)
        for l in layers:
            lb, lt = l(ctx)
            out = Image.alpha_composite(out, lb)
            if lt is not None:
                out = Image.alpha_composite(out, lt)
        return out, None
    return f


def hflip(rule):
    def f(ctx):
        b, t = rule(ctx)
        return b.transpose(Image.FLIP_LEFT_RIGHT), (t.transpose(Image.FLIP_LEFT_RIGHT) if t else None)
    return f


def recolor(rule, mapping):
    """Swap exact colors: mapping {(r,g,b): (r,g,b)} in 8-bit."""
    def f(ctx):
        out = []
        for im in rule(ctx):
            if im is None:
                out.append(None)
                continue
            im = im.copy()
            p = im.load()
            for y in range(16):
                for x in range(16):
                    r, g, b, a = p[x, y]
                    if (r, g, b) in mapping:
                        p[x, y] = mapping[(r, g, b)] + (a,)
            out.append(im)
        return tuple(out)
    return f


def _lum(c):
    return 0.30 * c[0] + 0.59 * c[1] + 0.11 * c[2]


def roof(rule):
    """Recolor the roof-marked pixels (pure greys in the art: r==g==b, not black/white)
    to a ramp through the town's Crystal roof colors."""
    def f(ctx):
        pal = ctx.gbc_pals.get('ROOF')
        if not pal:
            return rule(ctx)
        light = tuple(v * 255 // 31 for v in pal[1])
        dark = tuple(v * 255 // 31 for v in pal[2])
        hl, ll, sl = colorsys.rgb_to_hls(*[v / 255 for v in light])
        hd, ld, sd = colorsys.rgb_to_hls(*[v / 255 for v in dark])
        out = []
        for im in rule(ctx):
            if im is None:
                out.append(None)
                continue
            im = im.copy()
            p = im.load()
            for y in range(16):
                for x in range(16):
                    r, g, b, a = p[x, y]
                    if a and r == g == b and 0 < r < 255:
                        t = r / 255  # 0 dark .. 1 light
                        h = hd + (hl - hd) * t
                        l = 0.18 + 0.72 * t
                        s = max(0.25, sd + (sl - sd) * t)
                        rr, gg, bb = colorsys.hls_to_rgb(h, l, s)
                        p[x, y] = (int(rr * 255) & ~7, int(gg * 255) & ~7, int(bb * 255) & ~7, a)
            out.append(im)
        return tuple(out)
    return f


def region(rules, name, col, row, grid, under=None):
    """Assign a grid of metatile indices (rows of ints, None to skip) to
    consecutive cells of an art sheet starting at (col, row)."""
    for r, line in enumerate(grid):
        for c, idx in enumerate(line):
            if idx is None:
                continue
            cell = A(name, col + c, row + r)
            rules[idx] = over(under, cell) if under else cell


# ---- context variants -------------------------------------------------------
# specs may define VARIANTS = {index: (chooser, {name: rule, ...})}. Each
# variant becomes an extra metatile after Crystal's own quadrants, and the map
# writer swaps it in wherever chooser(cell) returns that name. Scripts that
# set a metatile by Crystal block still get the plain index.

class Cell:
    def __init__(self, grid, W, H, x, y):
        self.grid, self.W, self.H, self.x, self.y = grid, W, H, x, y

    def at(self, dx, dy):
        """Base metatile index of a neighbour (clamped at the map edge)."""
        x = min(max(self.x + dx, 0), self.W - 1)
        y = min(max(self.y + dy, 0), self.H - 1)
        return self.grid[y][x]

    def outside(self, dx, dy):
        x, y = self.x + dx, self.y + dy
        return not (0 <= x < self.W and 0 <= y < self.H)


def load_variants(base):
    load_spec(base)
    path = os.path.join(HERE, 'specs', base + '.py')
    if not os.path.exists(path):
        return {}
    return _variant_cache.get(base, {})


_variant_cache = {}


def load_spec(base):
    if base in _spec_cache:
        return _spec_cache[base]
    path = os.path.join(HERE, 'specs', base + '.py')
    rules, variants = {}, {}
    if os.path.exists(path):
        spec = importlib.util.spec_from_file_location('crystal_art_spec_' + base, path)
        mod = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(mod)
        rules = mod.RULES
        variants = getattr(mod, 'VARIANTS', {})
    _spec_cache[base] = rules
    _variant_cache[base] = variants
    return rules


def variant_table(base, nbase):
    """[(base index, name, rule)] in metatile order, starting after nbase quadrants."""
    out = []
    for idx in sorted(load_variants(base)):
        _, names = load_variants(base)[idx]
        for name in sorted(names):
            out.append((idx, name, names[name]))
    return out


def apply_variants(base, grid, first_id):
    """grid: rows of base metatile indices (0x280-based). Returns a new grid
    with variant ids; variant k of variant_table gets id first_id + k."""
    variants = load_variants(base)
    if not variants:
        return grid
    ids = {}
    for k, (idx, name, _) in enumerate(variant_table(base, None)):
        ids[(idx, name)] = first_id + k
    H, W = len(grid), len(grid[0])
    out = [row[:] for row in grid]
    for y in range(H):
        for x in range(W):
            v = variants.get(grid[y][x])
            if not v:
                continue
            name = v[0](Cell(grid, W, H, x, y))
            if name is not None:
                out[y][x] = ids[(grid[y][x], name)]
    return out
