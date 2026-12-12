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
import re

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
        self.rules = load_spec(base, crystal)
        self.covered = 0

    def art(self, index, tids):
        rule = self.rules.get(index + gba.NUM_TILES_IN_PRIMARY)
        if rule is None:
            return None
        self.covered += 1
        self.tids = tids                # Crystal tiles of the quadrant (crystal_object)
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


def F(sheet_name, n):
    """Metatile n (0x280-based) of a FireRed secondary tileset sheet made by
    make_johto_art.frlg_sheet, e.g. F('frlg_cave.png', 0x281)."""
    i = n - gba.NUM_TILES_IN_PRIMARY
    return A(sheet_name, i % 16, i // 16)


def E(sheet_name, n, pri_sheet=None):
    """Metatile n of an Emerald tileset sheet (em_<name>.png, secondary ids
    from 0x200; ids below 0x200 come from pri_sheet, e.g. em_building.png)."""
    if n < 0x200:
        return A(pri_sheet, n % 16, n // 16)
    i = n - 0x200
    return A(sheet_name, i % 16, i // 16)


def FR(sec_sheet, pri_sheet='frlg_building.png'):
    """Rule maker for FireRed interiors: ids below 0x280 come from the primary
    sheet (frlg_building.png, ids from 0), the rest from sec_sheet."""
    def rule(n):
        if n < gba.NUM_TILES_IN_PRIMARY:
            return A(pri_sheet, n % 16, n // 16)
        return F(sec_sheet, n)
    return rule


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


def toponly(rule):
    """Just the top layer of a rule, to draw over something else."""
    def f(ctx):
        b, t = rule(ctx)
        return (t if t is not None else Image.new('RGBA', (16, 16), (0, 0, 0, 0))), None
    return f


def piece(rule, box, at=(0, 0), rotate=0):
    """Cut box (x0, y0, x1, y1) out of a rule's flattened art, optionally
    rotate it (degrees counter-clockwise) and place it at `at` on a
    transparent 16x16 layer."""
    def f(ctx):
        b, t = rule(ctx)
        im = b.copy()
        if t is not None:
            im = Image.alpha_composite(im, t)
        cut = im.crop(box)
        if rotate:
            cut = cut.rotate(rotate, expand=True)
        out = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
        out.paste(cut, at)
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


def roof(rule, pal_name='ROOF', colors=None):
    """Recolor the roof-marked pixels (pure greys in the art: r==g==b, not black/white)
    to a ramp through the town's Crystal roof colors (or another Crystal palette's
    two middle shades)."""
    def f(ctx):
        if colors:
            light, dark = colors
        else:
            pal = ctx.gbc_pals.get(pal_name)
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

class Field(list):
    """A map's grid with `pad` squares of what lies around it on every side."""
    pad = 0


class Cell:
    def __init__(self, grid, W, H, x, y):
        self.grid, self.W, self.H, self.x, self.y = grid, W, H, x, y

    def own(self, dx, dy):
        """Is the neighbour a square of the map itself (not of what lies around it)?"""
        pad = getattr(self.grid, 'pad', 0)
        return pad <= self.x + dx < self.W - pad and pad <= self.y + dy < self.H - pad

    def at(self, dx, dy):
        """Base metatile index of a neighbour (clamped at the map edge)."""
        x = min(max(self.x + dx, 0), self.W - 1)
        y = min(max(self.y + dy, 0), self.H - 1)
        return self.grid[y][x]

    def outside(self, dx, dy):
        x, y = self.x + dx, self.y + dy
        return not (0 <= x < self.W and 0 <= y < self.H)


_variant_cache = {}
_inherit = {}     # base -> (parent base, {own index: parent index})


def _module(base):
    path = os.path.join(HERE, 'specs', base + '.py')
    if not os.path.exists(path):
        return None
    spec = importlib.util.spec_from_file_location('crystal_art_spec_' + base, path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def quad_keys(crystal, name):
    """Crystal block quadrants of a tileset in metatile order (as convert_maps.py)."""
    ts = crystal.tileset('TILESET_' + name.upper())
    meta, coll = ts['metatiles'], ts['collision']
    seen, out = set(), []
    for b in range(len(meta) // 16):
        blk = meta[b * 16:b * 16 + 16]
        cl = coll[b] if b < len(coll) else ['WALL'] * 4
        for qi, (qx, qy) in enumerate(((0, 0), (2, 0), (0, 2), (2, 2))):
            key = (tuple(blk[(qy + dy) * 4 + qx + dx] for dy in (0, 1) for dx in (0, 1)), cl[qi])
            if key not in seen:
                seen.add(key)
                out.append(key)
    return out


def _same_tiles(crystal, a, b, tids):
    ta, tb = crystal.tileset('TILESET_' + a.upper()), crystal.tileset('TILESET_' + b.upper())
    for t in tids:
        if 0x0A <= t < 0x13:   # roof tiles: drawn from the town's roof set either way
            continue
        if crystal.tile_pixels(ta, t) != crystal.tile_pixels(tb, t):
            return False
    return True


def load_spec(base, crystal=None):
    """Rules for a Crystal tileset. A spec with INHERIT = 'other' also takes
    the other tileset's rules and variants for every quadrant drawn with the
    same Crystal tiles (needs crystal the first time)."""
    if base in _spec_cache:
        return _spec_cache[base]
    mod = _module(base)
    rules = dict(getattr(mod, 'RULES', {})) if mod else {}
    variants = dict(getattr(mod, 'VARIANTS', {})) if mod else {}
    parent = getattr(mod, 'INHERIT', None) if mod else None
    if parent and crystal is not None:
        prules = load_spec(parent, crystal)
        pvariants = _variant_cache[parent]
        own, par = quad_keys(crystal, base), quad_keys(crystal, parent)
        exact = {k: i for i, k in enumerate(par)}
        loose = {}
        for i, k in enumerate(par):
            loose.setdefault(k[0], i)
        mapping = {}
        for i, k in enumerate(own):
            j = exact.get(k, loose.get(k[0]))
            if j is not None and _same_tiles(crystal, base, parent, k[0]):
                mapping[i + gba.NUM_TILES_IN_PRIMARY] = j + gba.NUM_TILES_IN_PRIMARY
        for m, pi in mapping.items():
            if m not in rules and pi in prules:
                rules[m] = prules[pi]
        _inherit[base] = (parent, mapping)
        back = {}
        for m, pi in mapping.items():
            back.setdefault(pi, []).append(m)
        for pi, (chooser, names) in pvariants.items():
            for m in back.get(pi, []):
                if m not in variants:
                    variants[m] = (_translated(base, chooser), names)
        # the spec's own finishing touches, with the parent's art in place
        if hasattr(mod, 'after_inherit'):
            mod.after_inherit(rules, variants, mapping)
    if crystal is not None:
        ledge_jumps(variants, quad_keys(crystal, base), getattr(mod, 'JUMP_ART', None) if mod else None)
        ld = getattr(mod, 'LOCKED_DOORS', None) if mod else None
        if ld:
            locked_doors(variants, quad_keys(crystal, base), *ld)
        fp = getattr(mod, 'FOOTPRINT', None) if mod else None
        if fp is not None:
            _footprints[base] = (fp, None, set())
        elif parent in _footprints:
            _footprints[base] = (_footprints[parent][0], _inherit[base][1], set(getattr(mod, 'FOOTPRINT_ALLOWED', ())))
            _fp_own_trees[base] = set(getattr(mod, 'FOOTPRINT_TREES', ()))
        if base in _footprints:
            _fp_walk[base] = {gba.NUM_TILES_IN_PRIMARY + i for i, k in enumerate(quad_keys(crystal, base))
                              if k[1] in ('FLOOR', 'TALL_GRASS', 'LONG_GRASS', 'DOOR', 'CAVE', 'STAIRCASE')
                              or k[1].startswith('WARP_CARPET')}
            footprint(base, rules, variants)
    _spec_cache[base] = rules
    _variant_cache[base] = variants
    return rules


# --- ledges -----------------------------------------------------------------
# Crystal hops from the ledge square the player stands on (its HOP_* collision)
# over the square beyond, which has the lip drawn on it. The GBA engine jumps
# when the player steps onto a jump square instead, so that the hop lands one
# square short. Here the jump behaviour moves onto the lip square the player
# hops over (the square next to a HOP square in its hop direction), and the
# HOP squares become plain ground (convert_maps: HOP_* -> MB_NORMAL), so the
# player jumps from the same square, over the lip, onto the same square as in
# Crystal, the way FireRed's own ledges work.
HOP_DIRS = {'HOP_DOWN': 'S', 'HOP_LEFT': 'W', 'HOP_RIGHT': 'E',
            'HOP_DOWN_LEFT': 'SW', 'HOP_DOWN_RIGHT': 'SE'}
JUMP_BEHAVIOR = {'S': 'MB_JUMP_SOUTH', 'W': 'MB_JUMP_WEST', 'E': 'MB_JUMP_EAST'}
_DIR_STEP = {'S': (0, 1), 'W': (-1, 0), 'E': (1, 0)}


class Jump:
    """A variant drawn like rule (None: like the base quadrant) that the
    player jumps over in one direction."""
    def __init__(self, rule, behavior):
        self.rule, self.behavior = rule, behavior

    def __call__(self, ctx):
        return self.rule(ctx)


def ledge_jumps(variants, keys, jump_art=None):
    """jump_art {'S'|'W'|'E': rule}: draw every jump square with these (a
    spec whose Crystal art has no lip of its own there)."""
    hops = {}
    for i, (_, coll) in enumerate(keys):
        if coll in HOP_DIRS:
            hops[i + gba.NUM_TILES_IN_PRIMARY] = HOP_DIRS[coll]
    if not hops:
        return

    def jump_dir(cell):
        for d in 'SWE':
            dx, dy = _DIR_STEP[d]
            if cell.outside(-dx, -dy):
                continue
            if d in hops.get(cell.at(-dx, -dy), ''):
                return d
        return None

    for i in range(len(keys)):
        q = i + gba.NUM_TILES_IN_PRIMARY
        oc, oart = variants.get(q, (None, {}))

        def choose(cell, oc=oc):
            name = oc(cell) if oc else None
            if name is not None and 'jump' in name:   # an inherited chooser did it already
                return name
            d = jump_dir(cell)
            if d is None:
                return name
            return 'jump' + d if name is None else '%s|jump%s' % (name, d)
        art = dict(oart)
        for d in 'SWE':
            fixed = jump_art.get(d) if jump_art else None
            art['jump' + d] = Jump(fixed, JUMP_BEHAVIOR[d])
            for n, r in oart.items():
                if 'jump' not in n:
                    art['%s|jump%s' % (n, d)] = Jump(fixed or r, JUMP_BEHAVIOR[d])
        variants[q] = (choose, art)


# --- locked doors -------------------------------------------------------------
# Crystal draws some houses as scenery with no door at all (five in Ecruteak,
# rows of them in Goldenrod, a few in Kanto). In FireRed's art a house with a
# blank front reads as a missing door, so such a house gets one that cannot be
# opened: checking it says it is locked. Only where the player can walk up to
# it, and nothing else about the square changes (it stays a wall).
LOCKED_DOOR_BEHAVIOR = 'MB_CLOSED_SOOTOPOLIS_DOOR'


def locked_doors(variants, keys, rule, rows):
    """rows: wall rows of a doorless house as Crystal quadrant ids, left to
    right, the door going on the second square. rule: the door's art."""
    walk = {i + gba.NUM_TILES_IN_PRIMARY for i, (_, coll) in enumerate(keys) if coll == 'FLOOR'}
    for q in {row[1] for row in rows}:
        mine = [row for row in rows if row[1] == q]
        oc, oart = variants.get(q, (None, {}))

        def choose(cell, oc=oc, mine=mine):
            for row in mine:
                if (all(not cell.outside(i - 1, 0) and cell.at(i - 1, 0) == v for i, v in enumerate(row))
                        and not cell.outside(0, 1) and cell.at(0, 1) in walk):
                    return 'locked'
            return oc(cell) if oc else None
        art = dict(oart)
        art['locked'] = Jump(rule, LOCKED_DOOR_BEHAVIOR)
        variants[q] = (choose, art)


def _translated(base, chooser):
    """Run a parent tileset's chooser on this tileset's grid, seen as parent ids."""
    def f(cell):
        mapping = _inherit[base][1]
        grid = Field([mapping.get(v, -1) for v in row] for row in cell.grid)
        grid.pad = getattr(cell.grid, 'pad', 0)
        return chooser(Cell(grid, cell.W, cell.H, cell.x, cell.y))
    return f


# Pseudo quadrants for the frame: the ring of squares drawn around an
# interior, outside its walkable area (fieldmap.c InitBackupMapLayoutFrame).
# CEIL is the row above the map (x = -1..W): Crystal's back wall is one
# square tall, so it shows the upper half of FireRed's two-square wall.
# SIDE_L/SIDE_R are the columns beside the map (rows 0..H-1) and BOTTOM the
# row below it (x = -1..W), for FireRed's slanted side walls, staircases that
# are wider than Crystal's and the door frame under the exit mat. A spec opts
# in with ceiling_row; a frame square its choosers leave unnamed keeps the
# map's border.
CEIL, SIDE_L, SIDE_R, BOTTOM = 0x3FE, 0x3FD, 0x3FC, 0x3FB
FRAME = (CEIL, SIDE_L, SIDE_R, BOTTOM)


def ceiling_row(variants, default, below, rooms=(), make=None, keep=()):
    """Opt a spec into the frame (see CEIL). default: the plain upper wall
    for the ceiling row; below: {Crystal quadrant on the top row: upper-half
    rule} for what stands or hangs there; rooms: [(name, quads, arts)]
    whole-room templates (as room_variants) drawn with make. A template may
    cover the whole frame: a first and last row of 3FE/3FB and a first and
    last column of 3FD/3FC around the room's quads, '.' where it adds
    nothing. The ceiling's corners and the sides and bottom keep the border
    unless a template names them, and so does the ceiling over the quadrants
    in keep (a room's void)."""
    names = {'plain': default}
    names.update({'over_%x' % q: r for q, r in below.items()})

    def choose(cell):
        q = cell.at(0, 1)
        if q in FRAME or q in keep:     # a corner, above a side column; a void
            return None
        return 'over_%x' % q if q in below else 'plain'
    variants[CEIL] = (_Chain([choose]), names)
    for name, quads, arts in rooms:
        room_variants({}, variants, {}, name + '_ceil', quads, arts, make)


def has_ceiling(base):
    try:
        return CEIL in load_variants(base)
    except Exception:
        return False


def load_variants(base):
    load_spec(base)
    return _variant_cache.get(base, {})


def variant_table(base, nbase, used=None):
    """[(base index, name, rule)] in metatile order, after the nbase quadrants.
    With used (a set of (index, name)), only those variants."""
    out = []
    variants = load_variants(base)
    if isinstance(used, list):      # a fixed order (convert_maps _slots): own variants only
        # (aliases and a neighbour's squares come back with rule None)
        return [(it[2], it[3], variants[it[2]][1][it[3]] if it[0] == 'v' and it[1] == base else None)
                for it in used]
    for idx in sorted(variants):
        _, names = variants[idx]
        for name in sorted(names):
            if used is None or (idx, name) in used:
                out.append((idx, name, names[name]))
    return out


def variant_names(base, grid):
    """Per cell, the (index, name) variant the choosers pick on grid, or None."""
    variants = load_variants(base)
    H, W = len(grid), len(grid[0]) if grid else 0
    out = [[None] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            v = variants.get(grid[y][x])
            if v:
                name = v[0](Cell(grid, W, H, x, y))
                if name is not None and name in v[1]:
                    out[y][x] = (grid[y][x], name)
    return out


def used_variants(base, grid):
    """The (index, name) variants the choosers pick on grid (base indices)."""
    variants = load_variants(base)
    H, W = len(grid), len(grid[0]) if grid else 0
    out = set()
    for y in range(H):
        for x in range(W):
            v = variants.get(grid[y][x])
            if v:
                name = v[0](Cell(grid, W, H, x, y))
                if name is not None and name in v[1]:
                    out.add((grid[y][x], name))
    return out


def apply_variants(base, grid, first_id, used=None):
    """grid: rows of base metatile indices (0x280-based). Returns a new grid
    with variant ids; variant k of variant_table gets id first_id + k."""
    variants = load_variants(base)
    if not variants:
        return grid
    ids = {}
    for k, (idx, name, rule) in enumerate(variant_table(base, None, used)):
        if rule is not None:
            ids.setdefault((idx, name), first_id + k)
    H, W = len(grid), len(grid[0])
    out = [row[:] for row in grid]
    for y in range(H):
        for x in range(W):
            v = variants.get(grid[y][x])
            if not v:
                continue
            name = v[0](Cell(grid, W, H, x, y))
            if name is not None and (grid[y][x], name) in ids:
                out[y][x] = ids[(grid[y][x], name)]
    return out


def template_chooser(template, kinds):
    """Chooser for template_variants: '<kind><tx><ty>' where the square sits
    at (tx, ty) of a full match of the template with one of the signs."""
    h, w = len(template), len(template[0])

    def choose(cell):
        # try every placement of the template that puts this square on a matching cell
        here = cell.at(0, 0)
        for ty in range(h):
            for tx in range(w):
                want = template[ty][tx]
                if want is not None and want != here:
                    continue
                x0, y0 = cell.x - tx, cell.y - ty
                if x0 < 0 or y0 < 0 or x0 + w > cell.W or y0 + h > cell.H:
                    continue
                kind = None
                ok = True
                for yy in range(h):
                    for xx in range(w):
                        q = cell.grid[y0 + yy][x0 + xx]
                        t = template[yy][xx]
                        if t is None:
                            kind = next((k for k, v in kinds.items() if v[0] == q), None)
                            ok = ok and kind is not None
                        elif q != t:
                            ok = False
                    if not ok:
                        break
                if ok and kind:
                    return '%s%d%d' % (kind, tx, ty)
        return None
    return choose


def template_variants(variants, template, kinds, sheet_name):
    """Whole-building art for a fixed Crystal block pattern.

    template: rows of quadrant indices, None where the building's sign goes.
    kinds: {name: (sign index, first column in sheet_name)}. Wherever the map
    has exactly this pattern with one of the signs, each square gets the
    matching 16x16 cell of the building's picture in sheet_name.
    """
    members = {q for row in template for q in row if q is not None} | {k[0] for k in kinds.values()}
    choose = template_chooser(template, kinds)
    for ty, row in enumerate(template):
        for tx, q in enumerate(row):
            for kind, (sign, col0) in kinds.items():
                quad = q if q is not None else sign
                entry = variants.setdefault(quad, (choose, {}))
                if entry[0] is not choose:
                    entry = (choose, entry[1])
                    variants[quad] = entry
                entry[1]['%s%d%d' % (kind, tx, ty)] = A(sheet_name, col0 + tx, ty)
    return members


def overhang(variants, rules, template, kinds, kind, strip, skip=()):
    """A building taller than its Crystal footprint (FireRed's Pokemon Center
    roof) draws its top on the square above, over whatever is there and over
    the player, as FireRed does. strip(tx) is the art for the square above
    column tx (top layer only). Every quad of the tileset gets a
    '<name>|<kind>top<tx>' variant for when the square below it is the top
    row of a match of template (see template_variants) of that kind."""
    tchoose = template_chooser(template, kinds)
    w = len(template[0])
    for q in (set(rules) | set(variants)) - set(skip):
        oc, oart = variants.get(q, (None, {}))

        def choose(cell, oc=oc):
            name = oc(cell) if oc else None
            if cell.outside(0, 1):
                return name
            n = tchoose(Cell(cell.grid, cell.W, cell.H, cell.x, cell.y + 1))
            if not n or n[:-2] != kind or n[-1] != '0':
                return name
            return '%s|%stop%s' % (name or '', kind, n[-2])
        art = dict(oart)
        for n, r in ([(None, rules[q])] if q in rules else []) + list(oart.items()):
            for tx in range(w):
                art['%s|%stop%d' % (n or '', kind, tx)] = above(over(r, strip(tx)))
        variants[q] = (choose, art)


# ---- FireRed's Mart and Center at their own size ------------------------------
# Crystal's Marts and Centers are four squares wide with the door in the second
# column. FireRed's Mart is four wide with its door in the third column, and its
# Center five wide with the door in the middle. A spec's FOOTPRINT puts
# FireRed's buildings in unchanged, in the first of these places that fits:
#   'L'  one square left of Crystal's front, so the door stays on Crystal's
#        door square. The square column on the left (the 'wing': a tree,
#        ground, a ledge's end) becomes part of the building and solid; the
#        Mart's fourth column becomes open ground.
#   'R'  (Center) on Crystal's four squares and the column on their right; the
#        door moves one square right.
#   'M'  (Mart) on Crystal's four squares; the door moves one square right.
#   'N'  (Center) on Crystal's four squares, drawn from the narrow Center of
#        fp['narrow'] (sheet with the four-square Center in columns 4-7, its
#        roof top in row 4): between a house, a cliff or trees.
# Where none fits (a building that lies across two maps), the old
# four-square front stays.
#   FOOTPRINT = dict(template=rows of quads (None: the sign), signs={'mart': q, 'pc': q},
#                    sheet=art sheet (make_johto_art.frlg_mart_and_center),
#                    allowed=quads a wing may cover,
#                    fence=quads of a fence that may be taken away beside a wing,
#                    grass=, dirt= (rules), dirty=, grassy= (quad
#                    sets that decide which ground shows at the corners and
#                    on the Mart's freed column))
# A tileset that inherits the spec may add FOOTPRINT_ALLOWED (its own quads)
# and FOOTPRINT_TREES (its own tree quads, for the rule below).
# A Center keeps Crystal's four squares (the old front, 'None' below) where
# FireRed's fifth column would take a tree, the end of the house next door
# or a cliff: Nick found the full building too big for those spots
# (2026-12-08) and chose the narrow one there. A Mart is four wide either way.
# No wing ever closes a way Crystal has (way() below, tools/walk_audit.py):
# Nick could not get past Route 10's Center on its right (2026-12-12).
# A wing that takes one column of a two-square tree would leave the other half
# standing, a tree cut down the middle. With trees= (tree quads), bush= (rule)
# and grass_quad= in the FOOTPRINT, the rest of such a tree becomes small
# round trees (still solid), and the forest around it is drawn as if the
# tree were not there (its neighbours end cleanly, no tip over the bushes).
DOOR_BEHAVIOR = 'MB_NON_ANIMATED_DOOR'
_footprints = {}
_fp_grids = {}
_fp_walk = {}          # base -> its quads one can walk on (Crystal's collision; no water, no jump ledges)
WAY_REACH = 4          # how far around a wing a way is looked for: less than the PAD of surroundings a map is seen with
_fp_own_trees = {}     # base -> tree quads in an inheriting tileset's own numbers (FOOTPRINT_TREES)


def _fp_cell(base, cell):
    """cell on the grid as the footprint's own tileset numbers it."""
    tr = _footprints[base][1]
    if tr is None:
        return cell
    hit = _fp_grids.get(base)
    if hit is None or hit[0] is not cell.grid:
        grid = Field([tr.get(v, -1) for v in row] for row in cell.grid)
        grid.pad = getattr(cell.grid, 'pad', 0)
        hit = _fp_grids[base] = (cell.grid, grid)
    return Cell(hit[1], cell.W, cell.H, cell.x, cell.y)


def _fp_tools(base):
    fp, tr, own_allowed = _footprints[base]
    T = fp['template']
    kinds = {k: (s, 0) for k, s in fp['signs'].items()}
    tchoose = template_chooser(T, kinds)
    members = {q for row in T for q in row if q is not None} | set(fp['signs'].values())
    allowed = set(fp['allowed'])
    trees, own_trees = set(fp.get('trees', ())), _fp_own_trees.get(base, set())
    walk = _fp_walk.get(base, set())
    fences = set(fp.get('fence', ()))

    def match(c, x, y):
        """(kind, tx, ty) of the template match that square (x, y) is part of."""
        if not (0 <= x < c.W and 0 <= y < c.H) or c.grid[y][x] not in members:
            return None
        n = tchoose(Cell(c.grid, c.W, c.H, x, y))
        return (n[:-2], int(n[-2]), int(n[-1])) if n else None

    def place(c, raw, ox, oy, kind, clear=None):
        """Where the building whose Crystal front has its top left at (ox, oy)
        goes: 'L', 'R', 'M' (see above) or None. clear (a set) is given the
        fence squares that are taken away to let the way past its wing."""
        pad = getattr(c.grid, 'pad', 0)

        def side(x):
            # (a front that stands wholly on the map above or below this one is
            # on one map whatever its columns: Cherrygrove's Center, seen from
            # Route 30, reaches past Route 30's own width)
            if oy + 4 <= pad or oy >= c.H - pad:
                return 0
            return -1 if x < pad else 1 if x >= c.W - pad else 0

        def real(x):
            """Column x, beside the front, lies on the same map (or the same
            one of its neighbours) as the front, and none of it is border."""
            return 0 <= x < c.W and side(x) == side(ox) and 0 <= oy and oy + 4 <= c.H and not any(
                getattr(c.grid[oy + ty][x], 'border', False) for ty in range(4))
        # a front may lie across the map above and the one below it (Route 10's
        # Center), never across two maps side by side
        if not (real(ox) and real(ox + 3)):
            return None

        def free(x, ok):
            return real(x) and all(
                (c.grid[oy + ty][x] in ok or raw[oy + ty][x] in own_allowed) and not match(c, x, oy + ty)
                for ty in range(4))
        def treeless(x):
            return not any(c.grid[oy + ty][x] in trees or raw[oy + ty][x] in own_trees for ty in range(4))
        def way(x, cleared=()):
            """Column x beside the front is a way through (with the squares
            of cleared opened, if any): walled off, two
            squares next to it that Crystal lets one walk between (around it
            or over it) would have no way to each other any more. Route 10's
            Center stands with a one-square path between it and the fence,
            and the Center on Route 32 beside the only way into a corner."""
            if not walk:
                return False
            wing = {(x, oy + ty) for ty in range(4)}
            front = {(ox + tx, oy + ty) for tx in range(4) for ty in range(4)}

            def open_(px, py):
                return 0 <= px < c.W and 0 <= py < c.H and (px, py) not in front \
                    and not getattr(raw[py][px], 'border', False) and (raw[py][px] in walk or (px, py) in cleared)
            ring = [(px, py) for px in (x - 1, x, x + 1) for py in range(oy - 1, oy + 5)
                    if (px, py) not in wing and open_(px, py)]

            def reach(start, over):
                seen, todo = {start}, [start]
                for px, py in todo:
                    for q in ((px + 1, py), (px - 1, py), (px, py + 1), (px, py - 1)):
                        if q not in seen and abs(q[0] - x) <= WAY_REACH and oy - WAY_REACH <= q[1] <= oy + 3 + WAY_REACH \
                                and open_(*q) and (over or q not in wing):
                            seen.add(q)
                            todo.append(q)
                return seen
            if any(open_(*w) for w in wing) and not ring:
                return True
            for i, a in enumerate(ring):
                was, now = reach(a, True), reach(a, False)
                if any(b in was and b not in now for b in ring[i + 1:]):
                    return True
            return False
        def fence(x, fx):
            """The fence squares in column fx, beside the wing in column x,
            that have to go so that the way the wing takes leads past it."""
            gone = {(fx, y) for y in range(oy - 1, oy + 5)
                    if 0 <= fx < c.W and 0 <= y < c.H and c.grid[y][fx] in fences and real(fx)
                    and not getattr(raw[y][fx], 'border', False)}
            if not gone or way(x, gone):
                return set()

            def is_fence(px, py):
                return 0 <= px < c.W and 0 <= py < c.H and c.grid[py][px] in fences
            # no single post is left standing at either end of the gap
            for y, dy in ((min(g[1] for g in gone) - 1, -1), (max(g[1] for g in gone) + 1, 1)):
                if is_fence(fx, y) and not (is_fence(fx, y + dy) or is_fence(fx - 1, y) or is_fence(fx + 1, y)):
                    gone.add((fx, y))
            return gone
        if kind == 'mart':
            return 'L' if free(ox - 1, allowed) and not way(ox - 1) else 'M'
        # a Center: its fifth column only on open ground, a ledge's or a fence's end
        ok = {x: free(x, allowed) and treeless(x) for x in (ox - 1, ox + 4)}
        if ok[ox - 1] and not way(ox - 1):
            return 'L'
        if ok[ox + 4] and not way(ox + 4):
            return 'R'
        # the way goes round the wing instead where only a fence is in it
        # (Nick, 2026-12-12, for Route 10's Center: "take the fence away")
        for x, fx, mode in ((ox - 1, ox - 2, 'L'), (ox + 4, ox + 5, 'R')):
            if ok[x]:
                gone = fence(x, fx)
                if gone:
                    if clear is not None:
                        clear |= gone
                    return mode
        return 'N' if fp.get('narrow') else None
    return fp, T, match, place


class _FootprintArt(dict):
    """A quadrant's variants plus the footprint's own, which are made when
    asked for (every name times every piece would not fit in memory)."""
    _top = re.compile(r'^(.*)\|pc([xrn])top(\d)$')
    _piece = re.compile(r'^(\|?)(mart|pc)([xrmn])(w?)(\d)(\d?)(\|dirt)?$')

    def _make(self, name):
        if not isinstance(name, str):
            return None
        fp = self.fp
        S = fp['sheet']
        if name in ('martxf', 'martxf|dirt'):
            return fp['dirt'] if name.endswith('|dirt') else fp['grass']
        if name == 'fpbush':
            return fp.get('bush')
        m = self._top.match(name)
        if m:
            under = self.base_rule if m.group(1) == '' else dict.get(self, m.group(1))
            sheet = fp['narrow'] if m.group(2) == 'n' else S
            return None if under is None else above(over(under, A(sheet, 4 + int(m.group(3)), 4)))
        m = self._piece.match(name)
        if not m:
            return None
        c0 = {'mart': 0, 'pc': 4}[m.group(2)]
        mode, behavior = m.group(3), None
        if m.group(4):          # a wing: '|pcxw<ty>' on the left, '|pcrw<ty>' on the right
            rule = A(S, c0 + (4 if mode == 'r' else 0), int(m.group(5)))
            # a wing takes the place of whatever stood there: never a ledge to jump
            behavior = 'MB_NORMAL'
        else:                   # '<kind><mode><tx><ty>'
            tx, ty = int(m.group(5)), int(m.group(6))
            rule = A(fp['narrow'], 4 + tx, ty) if mode == 'n' else A(S, c0 + tx + (1 if mode == 'x' else 0), ty)
            if mode in 'rm' and ty == 3 and tx in (1, 2):
                # the door has moved from Crystal's door square onto its sign square
                behavior = DOOR_BEHAVIOR if tx == 2 else 'MB_NORMAL'
        if m.group(7):
            rule = reground(rule, fp['dirt'], is_sheet_grass)
        return Jump(rule, behavior) if behavior else rule

    def __contains__(self, name):
        return dict.__contains__(self, name) or self._make(name) is not None

    def __missing__(self, name):
        rule = self._make(name)
        if rule is None:
            raise KeyError(name)
        self[name] = rule
        return rule


def footprint(base, rules, variants):
    """Wrap every quadrant's chooser for the tileset's FOOTPRINT (see above)."""
    fp, T, match, place = _fp_tools(base)
    dirty, grassy = set(fp['dirty']), set(fp['grassy'])
    top_re = re.compile(r'\|pc[xrn]?top\d$')
    LETTER = {'L': 'x', 'R': 'r', 'M': 'm', 'N': 'n'}

    def ground(name, c):
        around = [c.at(dx, dy) for dy in (-1, 0, 1) for dx in (-1, 0, 1) if (dx or dy) and not c.outside(dx, dy)]
        nd, ng = sum(v in dirty for v in around), sum(v in grassy for v in around)
        return name + '|dirt' if nd > ng or ng == 0 else name

    def placed(c, raw, x, y, want=None):
        """(kind, tx, ty, mode) of the placed building that Crystal's square
        (x, y) is part of; with want, only for that (tx, ty)."""
        m = match(c, x, y)
        if not m or (want is not None and ((want[0] is not None and m[1] != want[0]) or m[2] != want[1])):
            return None
        mode = place(c, raw, x - m[1], y - m[2], m[0])
        return m + (mode,) if mode else None

    trees, tr = set(fp.get('trees', ())), _footprints[base][1]
    gq = fp.get('grass_quad')
    if tr is not None and gq is not None:          # the grass quad as this tileset numbers it
        gq = min([m for m, pi in tr.items() if pi == gq], default=None)
    own_trees = _fp_own_trees.get(base, set())
    cut = {}

    def cut_trees(cell, c):
        """(the grid with every tree a wing cuts into taken out, the squares
        of those trees that are left standing, the fence squares taken out
        of a way's way): see above."""
        hit = cut.get(base)
        if hit is not None and hit[0] is cell.grid:
            return hit[1], hit[2], hit[3]
        left, gone, fenced = set(), set(), set()
        if trees and gq is not None and fp.get('bush') is not None:
            for y in range(c.H):
                for x in range(c.W):
                    if c.grid[y][x] != T[0][0]:
                        continue
                    m = match(c, x, y)
                    if not m or m[1:] != (0, 0):
                        continue
                    mode = place(c, cell.grid, x, y, m[0], fenced)
                    wx = x - 1 if mode == 'L' else x + 4 if mode == 'R' else None
                    if wx is None:
                        continue
                    wing = {(wx, y + ty) for ty in range(4)}
                    def tree(tx, ty):
                        return c.grid[ty][tx] in trees or cell.grid[ty][tx] in own_trees
                    for _, wy in sorted(wing):
                        if not tree(wx, wy):
                            continue
                        gone.add((wx, wy))
                        for bx, by in ((wx ^ 1, wy), (wx, wy ^ 1), (wx ^ 1, wy ^ 1)):
                            if 0 <= bx < c.W and 0 <= by < c.H and tree(bx, by) and (bx, by) not in wing \
                                    and not getattr(cell.grid[by][bx], 'border', False):
                                left.add((bx, by))
        grid = cell.grid
        if left or gone or fenced:
            grid = Field(list(row) for row in cell.grid)
            grid.pad = getattr(cell.grid, 'pad', 0)
            for bx, by in left | gone | fenced:
                grid[by][bx] = gq
        cut[base] = (cell.grid, grid, left, fenced)
        return grid, left, fenced

    for q in set(rules) | set(variants):
        oc, oart = variants.get(q, (None, {}))

        def choose(cell, oc=oc):
            c, raw = _fp_cell(base, cell), cell.grid
            pgrid, left, fenced = cut_trees(cell, c)
            b = placed(c, raw, c.x, c.y)
            if b:
                kind, tx, ty, mode = b
                if mode == 'L' and kind == 'mart' and tx == 3:
                    return ground('martxf', c)
                return ground('%s%s%d%d' % (kind, LETTER[mode], tx, ty), c)
            b = placed(c, raw, c.x + 1, c.y)
            if b and b[1] == 0 and b[3] == 'L':
                return ground('|%sxw%d' % (b[0], b[2]), c)
            b = placed(c, raw, c.x - 1, c.y)
            if b and b[1] == 3 and b[3] == 'R':
                return ground('|%srw%d' % (b[0], b[2]), c)
            if (c.x, c.y) in left:
                return 'fpbush'
            if (c.x, c.y) in fenced:        # a fence taken out of the way: plain ground
                return ground('martxf', c)
            if pgrid is not cell.grid:
                cell = Cell(pgrid, cell.W, cell.H, cell.x, cell.y)
            name = oc(cell) if oc else None
            # (a roof top an inherited chooser named goes by that tileset's
            # view of the ground; this one's own placing decides)
            if isinstance(name, str):
                name = top_re.sub('', name)
            top = None
            b = placed(c, raw, c.x, c.y + 1, (None, 0))
            if b and b[0] == 'pc':
                top = ('x', b[1] + 1) if b[3] == 'L' else ('n', b[1]) if b[3] == 'N' else ('r', b[1])
            if top is None:
                b = placed(c, raw, c.x + 1, c.y + 1, (0, 0))
                if b and b[0] == 'pc' and b[3] == 'L':
                    top = ('x', 0)
            if top is None:
                b = placed(c, raw, c.x - 1, c.y + 1, (3, 0))
                if b and b[0] == 'pc' and b[3] == 'R':
                    top = ('r', 4)
            if top is not None:
                return '%s|pc%stop%d' % (name or '', top[0], top[1])
            return name

        art = _FootprintArt(oart)
        art.fp, art.base_rule = fp, rules.get(q)
        variants[q] = (choose, art)


def footprint_edits(base, grid):
    """What a tileset's FOOTPRINT changes about a map's squares: ({(x, y):
    'wall', 'open' or (x2, y2)}, event moves). grid: rows of quadrants, the
    map alone or (a Field with pad) with what lies around it, which a front
    lying across two maps needs; coordinates are the map's own. A square given
    (x2, y2) is open like square (x2, y2) was; an event move is ('warp' or
    'sign', (x, y), (x2, y2)): the warp on the building's door, or what one
    reads on its MART / P.C sign, goes from the first square to the second,
    where FireRed's building has its door or sign."""
    if base not in _footprints or not grid:
        return {}, []
    fp, T, match, place = _fp_tools(base)
    H, W = len(grid), len(grid[0])
    pad = getattr(grid, 'pad', 0)
    c = _fp_cell(base, Cell(grid if isinstance(grid, Field) else Field(grid), W, H, 0, 0))
    out, doors = {}, []

    def own(x, y):
        return pad <= x < W - pad and pad <= y < H - pad

    def put(x, y, what):
        if own(x, y):
            if isinstance(what, tuple):
                what = (what[0] - pad, what[1] - pad) if own(*what) else 'open'
            out[(x - pad, y - pad)] = what

    def move(kind, a, b):
        if own(*a) and own(*b):
            doors.append((kind, (a[0] - pad, a[1] - pad), (b[0] - pad, b[1] - pad)))
    for y in range(H):
        for x in range(W):
            if c.grid[y][x] != T[0][0]:
                continue
            m = match(c, x, y)
            if not m or m[1:] != (0, 0):
                continue
            clear = set()
            mode = place(c, grid, x, y, m[0], clear)
            for fx, fy in clear:
                put(fx, fy, 'open')
            if mode == 'L':
                move('sign', (x + 2, y + 3), (x - 1, y + 3))
                for ty in range(4):
                    put(x - 1, y + ty, 'wall')
                    if m[0] == 'mart':
                        put(x + 3, y + ty, (x + 1, y + 4))
            elif mode in ('R', 'M'):
                if mode == 'R':
                    for ty in range(4):
                        put(x + 4, y + ty, 'wall')
                put(x + 1, y + 3, 'wall')
                put(x + 2, y + 3, (x + 1, y + 3))
                move('warp', (x + 1, y + 3), (x + 2, y + 3))
                move('sign', (x + 2, y + 3), (x, y + 3))
    return out, doors

def footprint_homes(base, grid):
    """Where each Mart's and Center's door warp and sign text belong, however
    the building was placed before: [('warp' or 'sign', squares it may be on
    now, the square it belongs on)], in the map's own coordinates. A building
    whose placing changes (a Center gone back to Crystal's four squares)
    takes its door and sign with it both ways."""
    if base not in _footprints or not grid:
        return []
    fp, T, match, place = _fp_tools(base)
    H, W = len(grid), len(grid[0])
    pad = getattr(grid, 'pad', 0)
    c = _fp_cell(base, Cell(grid if isinstance(grid, Field) else Field(grid), W, H, 0, 0))
    out = []

    def own(x, y):
        return pad <= x < W - pad and pad <= y < H - pad
    for y in range(H):
        for x in range(W):
            if c.grid[y][x] != T[0][0]:
                continue
            m = match(c, x, y)
            if not m or m[1:] != (0, 0):
                continue
            mode = place(c, grid, x, y, m[0])
            door = (x + 2, y + 3) if mode in ('R', 'M') else (x + 1, y + 3)
            sign = (x - 1, y + 3) if mode == 'L' else (x, y + 3) if mode in ('R', 'M') else (x + 2, y + 3)
            for what, cands, home in (('warp', [(x + 1, y + 3), (x + 2, y + 3)], door),
                                      ('sign', [(x - 1, y + 3), (x, y + 3), (x + 2, y + 3)], sign)):
                if own(*home) and all(own(*p) for p in cands):
                    out.append((what, [(px - pad, py - pad) for px, py in cands], (home[0] - pad, home[1] - pad)))
    return out


def _grid(text):
    return [[None if t == '.' else int(t, 16) for t in line.split()]
            for line in text.strip().splitlines() if line.strip()]


class _Rooms:
    """Chooser shared by every quadrant that appears in a room template."""
    def __init__(self):
        self.rooms = []   # (name, quads grid)

    def __call__(self, cell):
        here = cell.at(0, 0)
        for name, quads in self.rooms:
            h, w = len(quads), len(quads[0])
            for ty in range(h):
                for tx in range(w):
                    if quads[ty][tx] != here:
                        continue
                    x0, y0 = cell.x - tx, cell.y - ty
                    if x0 < 0 or y0 < 0 or x0 + w > cell.W or y0 + h > cell.H:
                        continue
                    if all(quads[yy][xx] is None or cell.grid[y0 + yy][x0 + xx] == quads[yy][xx]
                           for yy in range(h) for xx in range(w)):
                        return '%s_%d_%d' % (name, tx, ty)
        return None


def room_variants(rules, variants, base, name, quads, arts, make):
    """Whole-room art for a Crystal room layout that many maps share.

    quads: text grid of the Crystal metatile ids (hex, '.' = any), arts: the
    same-sized text grid of art ids for make(id) (e.g. FR(...)). base maps a
    Crystal id to its default art id; squares whose art differs from it get a
    variant used only where the map matches the whole template. Ids in base
    also become RULES."""
    for q, a in base.items():
        rules.setdefault(q, make(a))
    qg, ag = _grid(quads), _grid(arts)
    assert len(qg) == len(ag) and all(len(a) == len(b) for a, b in zip(qg, ag)), name
    for ty, row in enumerate(qg):
        for tx, q in enumerate(row):
            a = ag[ty][tx]
            if q is None or a is None or base.get(q) == a:
                continue
            chain, names = _chain(variants, q)
            rooms = next((c for c in chain.choosers if isinstance(c, _Rooms)), None)
            if rooms is None:
                rooms = _Rooms()
                chain.choosers.insert(0, rooms)   # whole rooms win over local rules
            if not any(n == name for n, _ in rooms.rooms):
                rooms.rooms.append((name, qg))
            names['%s_%d_%d' % (name, tx, ty)] = make(a)


class _Chain:
    """Several choosers for one quadrant; the first answer wins."""
    def __init__(self, choosers):
        self.choosers = choosers

    def __call__(self, cell):
        for c in self.choosers:
            name = c(cell)
            if name is not None:
                return name
        return None


def _chain(variants, q):
    chooser, names = variants.get(q, (None, {}))
    if not isinstance(chooser, _Chain):
        chooser = _Chain([chooser] if chooser else [])
    variants[q] = (chooser, names)
    return chooser, names


def below_wall(variants, floors, walls, rule, name='shade'):
    """Floor squares right under a back-wall square (or the map's top edge
    row 1 when the row above is wall) get rule, FireRed's shaded floor."""
    walls = set(walls)

    def choose(cell):
        return name if cell.at(0, -1) in walls and not cell.outside(0, -1) else None
    for q in floors:
        chain, names = _chain(variants, q)
        chain.choosers.append(choose)
        names[name] = rule


def halves(left, right):
    """Left 8px from one rule, right 8px from another."""
    def f(ctx):
        lb, lt = left(ctx)
        rb, rt = right(ctx)
        b = lb.copy()
        b.paste(rb.crop((8, 0, 16, 16)), (8, 0))
        t = None
        if lt is not None or rt is not None:
            from PIL import Image
            t = (lt or Image.new('RGBA', (16, 16))).copy()
            t.paste((rt or Image.new('RGBA', (16, 16))).crop((8, 0, 16, 16)), (8, 0))
        return b, t
    return f


def gym_front(n):
    """art/frlg_gym.png cells: n = row*16 + col, or 0x1000 + row*256 + left*16 + right
    for a cell made of two columns' halves."""
    if n >= 0x1000:
        row, l, r = (n >> 8) & 0xF, (n >> 4) & 0xF, n & 0xF
        return halves(A('frlg_gym.png', l, row), A('frlg_gym.png', r, row))
    return A('frlg_gym.png', n % 16, n // 16)


def quads(tl, tr, bl, br):
    """Assemble a metatile from four 8x8 quadrants; each argument is
    (rule, qx, qy): quadrant (qx, qy) of that rule's flattened art."""
    def f(ctx):
        out = Image.new('RGBA', (16, 16))
        for (rule, qx, qy), (ox, oy) in zip((tl, tr, bl, br), ((0, 0), (8, 0), (0, 8), (8, 8))):
            b, t = rule(ctx)
            im = b.copy()
            if t is not None:
                im = Image.alpha_composite(im, t)
            out.paste(im.crop((qx * 8, qy * 8, qx * 8 + 8, qy * 8 + 8)), (ox, oy))
        return out, None
    return f


# FireRed route dirt (general 0xD0-0xD2 / 0xE0-0xE2 is a 3x2 dirt patch with
# a grass rim): a plain centre and rims on any side facing grass.
_D = {k: G(0xD0 + k) for k in range(3)}
_E = {k: G(0xE0 + k) for k in range(3)}


def _inner(corner):
    """A plain dirt square with a small rounded grass corner poking in at
    `corner` ('nw', 'ne', 'sw', 'se'): where grass touches the dirt only
    diagonally. Shape from FireRed's own inner corners of its sand path
    (0x102-0x105), in this dirt's colours (FireRed's dirt patch has none)."""
    src = {'nw': 0x102, 'ne': 0x103, 'sw': 0x104, 'se': 0x105}[corner]
    sand_cols = {(112, 200, 160): (112, 200, 160),      # grass
                 (184, 224, 160): (168, 216, 160),      # the light rim
                 (216, 192, 136): (192, 168, 104)}      # the fringe line

    def f(ctx):
        plain = quads((_E[1], 0, 0), (_E[1], 1, 0), (_E[1], 0, 0), (_E[1], 1, 0))(ctx)[0]
        out = plain.convert('RGBA').copy()
        o = out.load()
        b, t = ctx.primary.metatile_layers(src)
        im = b.convert('RGBA')
        if t is not None:
            im = Image.alpha_composite(im, t.convert('RGBA'))
        p = im.load()
        x0 = 0 if corner[1] == 'w' else 8
        y0 = 0 if corner[0] == 'n' else 8
        for y in range(y0, y0 + 8):
            for x in range(x0, x0 + 8):
                c = sand_cols.get(p[x, y][:3])
                if c:
                    o[x, y] = c + (255,)
        return out, None
    return f


_INNER = {k: _inner(k) for k in ('nw', 'ne', 'sw', 'se')}


def dirt(n=False, s=False, w=False, e=False, diag=''):
    """diag: corners ('nw', 'ne', 'sw', 'se', space separated) where grass
    touches only diagonally; they get a small rounded grass corner."""
    d = set(diag.split())
    tl = (_D[0], 0, 0) if n and w else (_D[1], 0, 0) if n else (_E[0], 0, 0) if w else \
        (_INNER['nw'], 0, 0) if 'nw' in d else (_E[1], 0, 0)
    tr = (_D[2], 1, 0) if n and e else (_D[1], 1, 0) if n else (_E[2], 1, 0) if e else \
        (_INNER['ne'], 1, 0) if 'ne' in d else (_E[1], 1, 0)
    bl = (_E[0], 0, 1) if s and w else (_E[1], 0, 1) if s else (_D[0], 0, 1) if w else \
        (_INNER['sw'], 0, 1) if 'sw' in d else (_D[1], 0, 1)
    br = (_E[2], 1, 1) if s and e else (_E[1], 1, 1) if s else (_D[2], 1, 1) if e else \
        (_INNER['se'], 1, 1) if 'se' in d else (_D[1], 1, 1)
    return quads(tl, tr, bl, br)


def _dirt_name(n, s, w, e, diag):
    return '%d%d%d%d' % (n, s, w, e) + ('/' + diag.replace(' ', '') if diag else '')


_DIAGS = ['nw', 'ne', 'sw', 'se']


def _diag_sets(n, s, w, e):
    """The inner corners that can show beside these sides."""
    free = [c for c in _DIAGS if not ((c[0] == 'n' and n) or (c[0] == 's' and s) or
                                      (c[1] == 'w' and w) or (c[1] == 'e' and e))]
    return [' '.join(c for i, c in enumerate(free) if m >> i & 1) for m in range(1 << len(free))]


DIRT_ART = {_dirt_name(n, s, w, e, dg): dirt(n, s, w, e, dg)
            for n in (0, 1) for s in (0, 1) for w in (0, 1) for e in (0, 1)
            for dg in _diag_sets(n, s, w, e) if n or s or w or e or dg}


def sign_on_ground(grassy, dirty, grass, sign):
    """(chooser, art) for a sign: on grass when both sides are grass, else on
    the same rimmed dirt a path square there would get, so a sign at the
    edge of a path keeps the path's grass rim instead of a sand box."""
    dch = dirt_chooser(grassy, dirty)

    def f(cell):
        side = [cell.at(dx, 0) for dx in (-1, 1) if not cell.outside(dx, 0)]
        if side and all(v in grassy for v in side):
            return 'grass'
        n = dch(cell)
        return n if n in DIRT_ART else None
    art = {k: over(v, sign) for k, v in DIRT_ART.items()}
    art['grass'] = over(grass, sign)
    return f, art


def dirt_chooser(grassy, dirty=None):
    """Variant name for a dirt cell: rims where the neighbour is in `grassy`,
    and a rounded grass corner where grass touches it only diagonally and
    the two squares beside that corner are path too (in `dirty`), so the
    notch never sits against a building's or a rock's corner."""
    def g(cell, dx, dy):
        return int(not cell.outside(dx, dy) and cell.at(dx, dy) in grassy)

    def d(cell, dx, dy):
        return dirty is None or cell.outside(dx, dy) or cell.at(dx, dy) in dirty

    def f(cell):
        n, s, w, e = g(cell, 0, -1), g(cell, 0, 1), g(cell, -1, 0), g(cell, 1, 0)
        diag = ' '.join(c for c, (dx, dy) in zip(_DIAGS, ((-1, -1), (1, -1), (-1, 1), (1, 1)))
                        if g(cell, dx, dy) and not ((dy < 0 and n) or (dy > 0 and s) or (dx < 0 and w) or (dx > 0 and e))
                        and d(cell, dx, 0) and d(cell, 0, dy))
        if not (n or s or w or e or diag):
            return None
        return _dirt_name(n, s, w, e, diag)
    return f


# ---- small trees ----------------------------------------------------------------
# FireRed's small tree (General 0x005) is a hedge piece: its crown fills the
# metatile edge to edge with a flat top, so on its own (Crystal's small and
# headbutt trees) it reads as a tree cut off at the tile border. SMALL_TREE
# keeps its leaves, trunk and shadow but gives the crown a round outline
# inside the square.
_CROWN = [(6, 9), (3, 12), (2, 13), (1, 14), (0, 15), (0, 15), (0, 15), (1, 14), (3, 12)]


def SMALL_TREE(ctx):
    grass, _ = G(0x001)(ctx)
    src = G(0x005)(ctx)[0].convert('RGBA').load()     # leaf texture
    im = grass.convert('RGBA').copy()
    p = im.load()
    shade = [(56, 88, 16, 255), (56, 144, 48, 255), (128, 208, 96, 255), (184, 248, 136, 255)]
    shadow, shadow2 = (64, 176, 136, 255), (24, 160, 104, 255)
    trunk, trunk2 = (64, 56, 48, 255), (112, 96, 96, 255)
    for y in range(16):                       # shadow on the grass
        for x in range(16):
            if ((x - 7.5) / 6.6) ** 2 + ((y - 13.2) / 2.6) ** 2 <= 1:
                p[x, y] = shadow2 if ((x - 7.5) / 4.8) ** 2 + ((y - 13.0) / 1.7) ** 2 <= 1 else shadow
    for y in range(10, 15):                   # trunk
        for x in (6, 7, 8, 9):
            p[x, y] = trunk2 if x == 7 and y < 13 else trunk
    tex = {(56, 144, 48): 1, (128, 208, 96): 2, (184, 248, 136): 3, (56, 88, 16): 0}
    for y in range(16):
        for x in range(16):
            u, v = (x - 7.5) / 7.9, (y - 6.0) / 6.2
            r = u * u + v * v
            if r > 1:
                continue
            t = tex.get(src[x, min(y, 8)][:3], 2)
            lit = -0.55 * u - 0.75 * v           # light from the upper left
            k = 3 if lit > 0.35 else 2 if lit > -0.25 else 1
            k = max(1, min(3, round((k + t) / 2 + 0.01)))
            if r > 0.72 and (v > -0.2 or abs(u) > 0.6):
                k = 0 if v > 0 or abs(u) > 0.75 else 1
            elif r > 0.80:
                k = 1
            p[x, y] = shade[k]
    return im, None


def keep(rule, pred):
    """The rule's pixels (both layers flattened) for which pred((r, g, b)) holds;
    the rest transparent. For lifting an object off its ground."""
    def f(ctx):
        b, t = rule(ctx)
        im = b.convert('RGBA').copy()
        if t is not None:
            im.alpha_composite(t.convert('RGBA'))
        p = im.load()
        for y in range(16):
            for x in range(16):
                if p[x, y][3] < 128 or not pred(p[x, y][:3]):
                    p[x, y] = (0, 0, 0, 0)
        return im, None
    return f


def not_grass(c):
    r, g, b = c
    return not (g > r + 20 and g >= b)


def not_water(c):
    r, g, b = c
    return b - r < 40


# ---- objects that carry their own ground ------------------------------------------
# FireRed draws boulders and house-roof corners with a square of grass (Pallet's
# pale grass on the roofs). Where Crystal stands them on dirt, sand or water
# that square shows. ground_variants swaps the ground for what is around.
PALE_GRASS = {(189, 238, 213), (139, 213, 189), (148, 222, 189), (115, 205, 164),
              (164, 230, 197), (65, 180, 139)}     # and the grass tufts


def is_sheet_grass(c):
    """The grass colours of the building sheets (to within the GBA's 5-bit
    rounding, 8 per channel): a green roof stays a roof."""
    r, g, b = c[:3]
    return any(abs(r - pr) <= 8 and abs(g - pg) <= 8 and abs(b - pb) <= 8 for pr, pg, pb in PALE_GRASS)


def is_grass(c):
    r, g, b = c[:3]
    return tuple(c[:3]) in PALE_GRASS or (g > r + 20 and g >= b)


def reground(rule, ground, pred=is_grass):
    """rule with every pixel for which pred holds taken from ground instead."""
    def f(ctx):
        b, t = rule(ctx)
        gb, _ = ground(ctx)
        im = b.convert('RGBA').copy()
        p, g = im.load(), gb.convert('RGBA').load()
        for y in range(16):
            for x in range(16):
                if pred(p[x, y]):
                    p[x, y] = g[x, y]
        if t is not None:
            t = t.convert('RGBA').copy()
            q = t.load()
            for y in range(16):
                for x in range(16):
                    if q[x, y][3] >= 128 and pred(q[x, y]):
                        q[x, y] = (0, 0, 0, 0)
        return im, t
    return f


def ground_variants(variants, rules, quads, grounds, grass=None, pred=is_grass, grassy=()):
    """grounds: [(name, quad set, ground rule)], tried in order: a quadrant
    whose 8 neighbours touch one of those quads (water first, say) or are
    has more of that ground than of grassy quads around it gets that ground. Keeps existing variants; with grass, the
    plain rule's own grass becomes that ground too (Pallet's pale grass)."""
    for q in quads:
        if q not in rules and q not in variants:
            continue
        if grass is not None and q in rules:
            rules[q] = reground(rules[q], grass, pred)
        old = variants.get(q)
        oc, oart = old if old else (None, {})

        def choose(cell, oc=oc):
            name = oc(cell) if oc else None
            around = [cell.at(dx, dy) for dy in (-1, 0, 1) for dx in (-1, 0, 1)
                      if (dx or dy) and not cell.outside(dx, dy)]
            for gname, gset, _ in grounds:
                if gname == 'sea':
                    # water beside it; or only at a corner, when no ground lies
                    # along the two sides of that corner (a hill's corner on a
                    # sand island keeps the sand, not the sea a step away)
                    orth = [cell.at(dx, dy) for dx, dy in ((0, -1), (1, 0), (0, 1), (-1, 0))
                            if not cell.outside(dx, dy)]
                    land = set(grassy).union(*(g for n2, g, _ in grounds if n2 != 'sea'))
                    hit = any(v in gset for v in orth) or (
                        any(v in gset for v in around) and not any(v in land for v in orth))
                else:
                    nd, ng = sum(v in gset for v in around), sum(v in grassy for v in around)
                    hit = nd > ng or (grassy and ng == 0)    # no grass around at all: not grass
                if hit:
                    return gname if name is None else '%s|%s' % (name, gname)
            return name
        art = dict(oart)
        for gname, _, grule in grounds:
            if q in rules:
                art[gname] = reground(rules[q], grule, pred)
            for n, r in oart.items():
                art['%s|%s' % (n, gname)] = reground(r, grule, pred)
        variants[q] = (choose, art)



def crystal_object(ground, colors, background=None):
    """Crystal's own drawing of the quadrant (its GBC tiles), recoloured with
    colors {gbc rgb8: rgb8} and set on ground: the GBC background around the
    object (pixels of the background colours reachable from the square's
    edge) shows ground instead."""
    def f(ctx):
        ts = ctx.c.tileset('TILESET_' + ctx.base.upper())
        palmap = ts['palmap']
        names = ctx.c.PAL_NAMES
        im = Image.new('RGBA', (16, 16))
        p = im.load()
        for i, tid in enumerate(ctx.tids):
            px = ctx.c.tile_pixels(ts, tid) or [[0] * 8 for _ in range(8)]
            pal = ctx.gbc_pals[palmap[tid] if tid < len(palmap) and palmap[tid] in ctx.gbc_pals else names[0]]
            for y in range(8):
                for x in range(8):
                    r, g, b = pal[px[y][x]]
                    p[(i % 2) * 8 + x, (i // 2) * 8 + y] = (r * 255 // 31, g * 255 // 31, b * 255 // 31, 255)
        bg = background or set()
        seen, todo = set(), [(x, y) for x in range(16) for y in (0, 15)] + [(x, y) for y in range(16) for x in (0, 15)]
        while todo:
            x, y = todo.pop()
            if (x, y) in seen or not (0 <= x < 16 and 0 <= y < 16) or p[x, y][:3] not in bg:
                continue
            seen.add((x, y))
            todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
        gb, _ = ground(ctx)
        out = gb.convert('RGBA').copy()
        o = out.load()
        for y in range(16):
            for x in range(16):
                if (x, y) not in seen:
                    c = p[x, y][:3]
                    o[x, y] = tuple(colors.get(c, c)) + (255,)
        return out, None
    return f


def above(rule):
    """Draw the rule's top layer over the player (a tree tip in a walkable row)."""
    def f(ctx):
        b, t = rule(ctx)
        if t is not None:
            t = t.copy()
            t.info['above'] = True
        return b, t
    return f


# --- shores -----------------------------------------------------------------
# FireRed draws a rock rim with a shadow inside the water wherever a pond or
# the sea meets land (0x120-0x131). Each water square is built from four 8x8
# quarters, each picked from those pieces by the land around that corner, so
# the General tiles are reused (the water keeps animating). FireRed puts the
# bottom rim on the land square below; here it is the top rim flipped, so
# every land/water boundary is drawn on the water side.
_SHORE_TOP = {   # (qx, kind) -> (piece, quarter x)
    (0, 'corner'): (0x120, 0), (1, 'corner'): (0x121, 1),
    (0, 'edge'): (0x123, 0), (1, 'edge'): (0x123, 1),
    (0, 'side'): (0x12A, 0), (1, 'side'): (0x12C, 1),
    (0, 'inner'): (0x131, 0), (1, 'inner'): (0x130, 1),
    (0, 'open'): (0x12B, 0), (1, 'open'): (0x12B, 1),
}


def _shore_kind(h, v, d):
    return 'corner' if h and v else 'edge' if v else 'side' if h else 'inner' if d else 'open'


def shore_mask(cell, wet):
    """8 bits, land around the square: N NE E SE S SW W NW (1 = land).
    wet: a set of squares, or a function (cell, dx, dy) -> bool where a
    square is wet or dry by what stands around it (a boulder in the sea)."""
    out = 0
    is_wet = wet if callable(wet) else (lambda c, dx, dy: c.at(dx, dy) in wet)
    for i, (dx, dy) in enumerate(((0, -1), (1, -1), (1, 0), (1, 1), (0, 1), (-1, 1), (-1, 0), (-1, -1))):
        if not is_wet(cell, dx, dy):
            out |= 1 << i
    for d, a, b in ((1, 0, 2), (3, 2, 4), (5, 4, 6), (7, 6, 0)):
        if out >> a & 1 or out >> b & 1:     # a corner beside land shows no inner corner
            out &= ~(1 << d)
    return out


# FireRed's pond pieces shade the water under their rims; next to Crystal's
# open sea that reads as dark boxes along every shore and around every rock
SHADE = {(48, 96, 176), (64, 120, 184)}


def _open_water(ctx):
    return ctx.primary.metatile_layers(0x12B)[0].convert('RGBA')


def unshade(rule):
    """rule with FireRed's shaded water turned back into open water."""
    def f(ctx):
        b, t = rule(ctx)
        w = _open_water(ctx).load()
        out = []
        for im in (b, t):
            if im is None:
                out.append(None)
                continue
            im = im.convert('RGBA').copy()
            p = im.load()
            for y in range(16):
                for x in range(16):
                    if p[x, y][3] and p[x, y][:3] in SHADE:
                        p[x, y] = w[x, y]
            out.append(im)
        return tuple(out)
    return f


def shore_rule(mask):
    land = lambda i: bool(mask >> i & 1)   # noqa: E731
    N, NE, E, SE, S, SW, W, NW = (land(i) for i in range(8))

    def f(ctx):
        bot = Image.new('RGBA', (16, 16))
        top = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
        for qx in (0, 1):
            h = W if qx == 0 else E
            for qy in (0, 1):
                v = N if qy == 0 else S
                d = (NW if qx == 0 else NE) if qy == 0 else (SW if qx == 0 else SE)
                kind = _shore_kind(h, v, d)
                if qy == 1 and kind == 'side':
                    piece, sx, sy, flip = (0x12A if qx == 0 else 0x12C), qx * 8, 8, False
                elif qy == 1 and kind == 'open':
                    piece, sx, sy, flip = 0x12B, qx * 8, 8, False
                else:
                    piece, px = _SHORE_TOP[(qx, kind)]
                    sx, sy, flip = px * 8, 0, qy == 1
                b, t = ctx.primary.metatile_layers(piece)
                for src, dst in ((b, bot), (t, top)):
                    q = src.crop((sx, sy, sx + 8, sy + 8))
                    if flip:
                        q = q.transpose(Image.FLIP_TOP_BOTTOM)
                    dst.paste(q, (qx * 8, qy * 8))
        # two layers as in FireRed: the water (animated General tiles) below,
        # the rim on the middle layer, so a reflection shows on the water only
        # and the rim covers it, instead of the reflection starting on the rocks
        if top.getbbox() is None:
            return unshade(lambda _c: (bot, None))(ctx)
        bot, _ = unshade(lambda _c: (bot, None))(ctx)
        top = top.convert('RGBA').copy()
        p = top.load()
        for y in range(16):
            for x in range(16):
                if p[x, y][3] and p[x, y][:3] in SHADE:
                    p[x, y] = (0, 0, 0, 0)
        return bot, (top if top.getbbox() else None)
    return f


def shore_variants(variants, rules, water, wet, wet_at=None):
    """Every square in water gets FireRed rims on each side that meets land
    (any square not in wet, or for which wet_at(cell, dx, dy) is false).
    Squares with water all around keep their rule."""
    for q in water:
        assert q not in variants, hex(q)
        def choose(cell):
            m = shore_mask(cell, wet_at or wet)
            return 'shore%02X' % m if m else None
        art = {'shore%02X' % m: shore_rule(m) for m in range(1, 256)}
        rules[q] = shore_rule(0)
        variants[q] = (choose, art)
    # rocks and other wet squares: no dark box of shaded water around them
    for q in set(wet) - set(water):
        if q in rules:
            rules[q] = unshade(rules[q])
        if q in variants:
            c, art = variants[q]
            variants[q] = (c, {n: unshade(r) for n, r in art.items()})


# --- ceilings ---------------------------------------------------------------
def ceiling(variants, rules, cap, h, skip=()):
    """Crystal's back walls are one square tall, FireRed's two: the top row
    of a room shows the top h pixels of FireRed's upper wall piece cap (its
    white moulding) over whatever the square is, so the wall ends like a
    FireRed wall instead of in a hard cut against the black above it. Every
    square on the top row of a map gets it, objects on the wall included."""
    def capped(rule):
        def f(ctx):
            b, t = rule(ctx)
            b = b.copy()
            c, ct = cap(ctx)
            strip = c.convert('RGBA').crop((0, 0, 16, h))
            if ct is not None:
                strip.alpha_composite(ct.convert('RGBA').crop((0, 0, 16, h)))
            b.paste(strip, (0, 0))
            if t is not None:
                t = t.copy()
                t.paste((0, 0, 0, 0), (0, 0, 16, h))
            return b, t
        return f

    VOID = gba.NUM_TILES_IN_PRIMARY
    for q in (set(rules) | set(variants)) - set(skip):
        oc, oart = variants.get(q, (None, {}))

        def choose(cell, oc=oc, q=q):
            name = oc(cell) if oc else None
            # above: off the map, or the rooms' black border square (0x280)
            if not (cell.outside(0, -1) or cell.at(0, -1) == VOID) or q == VOID:
                return name
            return 'ceil' if name is None else '%s|ceil' % name
        art = dict(oart)
        if q in rules:
            art['ceil'] = capped(rules[q])
        for n, r in oart.items():
            art['%s|ceil' % n] = capped(r)
        variants[q] = (choose, art)
