"""Johto outdoor tileset (pokecrystal gfx/tilesets/johto.png).

Indices are metatile ids in the crystal_johto_* secondary tilesets
(render them with porting/crystal_art/sheet.py). G(n) is a General
primary-tileset metatile (FireRed art).
"""
import os
from PIL import Image
from art import SMALL_TREE, G, A, over, flat, roof, region, hflip, toponly, piece, template_variants, dirt, DIRT_ART, dirt_chooser, sign_on_ground

DIRT = dirt()   # FireRed route dirt (Crystal's paths)

H = 'johto_house.png'   # FireRed's Pallet Town house, re-cut (make_johto_art.py)

RULES = {
    # ground
    0x281: DIRT,          # path -> town paving
    0x282: G(0x001),          # grass
    0x283: G(0x00D),          # tall grass
    0x284: G(0x004),          # flowers (animated)
    0x285: G(0x004),
    0x2E1: G(0x001),          # grass, hop down
    0x2E8: G(0x001),
    0x2E9: G(0x001),
    0x2F0: G(0x001),
    0x2F2: G(0x001),
    0x2E4: DIRT,          # path, hops
    0x2E5: DIRT,
    0x2EB: DIRT,
    0x2EE: DIRT,
    0x2F9: DIRT,
    # trees
    0x286: G(0x005),
    0x287: G(0x005),
    0x2CF: SMALL_TREE,          # headbutt tree
    # water
    0x28B: G(0x12B),
    0x28A: G(0x118),          # rocks in the sea
    0x2DF: G(0x123),          # top edge
    0x2F5: G(0x123),
    0x2F6: G(0x12A),          # rock on the left
    0x2F8: G(0x12C),          # rock on the right
    0x2F4: G(0x120),
    0x2F7: G(0x121),
    0x308: G(0x131),
    0x309: G(0x130),
    # ledges
    0x2E2: G(0x087),
    0x2ED: G(0x087),
    # mountain: plateau floor and cliff faces
    0x2FC: G(0x071),
    0x2FB: G(0x070),
    0x2FD: G(0x072),
    0x302: G(0x079),
    0x2FF: G(0x069),
    0x292: G(0x068),
    0x293: G(0x06A),
    0x294: G(0x078),
    0x295: G(0x07A),
    # signs
    0x2E0: over(DIRT, toponly(G(0x003))),   # signs stand on the path
}

# ---- traditional houses (Violet, Ecruteak) -------------------------------------
# Same house kit: dark wooden shingle roof, plaster walls, one wall row.
SHINGLE = ((156, 115, 82), (90, 57, 41))
RULES.update({
    0x2D1: roof(A(H, 0, 0), colors=SHINGLE), 0x2D0: roof(A(H, 1, 0), colors=SHINGLE), 0x2D2: roof(A(H, 2, 0), colors=SHINGLE),
    0x2C2: roof(A(H, 3, 0), colors=SHINGLE), 0x2C3: roof(A(H, 4, 0), colors=SHINGLE), 0x2C6: roof(A(H, 5, 0), colors=SHINGLE),
    0x2C4: roof(A(H, 3, 0), colors=SHINGLE), 0x2C8: roof(A(H, 5, 0), colors=SHINGLE),
    0x2C5: roof(A(H, 4, 0), colors=SHINGLE), 0x2C7: roof(A(H, 4, 0), colors=SHINGLE),
    0x2D3: A(H, 0, 2), 0x2D4: A(H, 1, 2), 0x2D5: A(H, 3, 2), 0x2CB: A(H, 2, 2),
    0x2C9: A(H, 0, 2), 0x2CA: A(H, 1, 2), 0x2CC: A(H, 1, 2),
    0x2CD: A(H, 0, 2), 0x2CE: A(H, 3, 2),
    # thatched roofs
    0x28C: roof(A(H, 0, 0), 'YELLOW'), 0x28D: roof(A(H, 1, 0), 'YELLOW'), 0x290: roof(A(H, 2, 0), 'YELLOW'),
    0x28E: roof(A(H, 3, 0), 'YELLOW'), 0x28F: roof(A(H, 4, 0), 'YELLOW'), 0x291: roof(A(H, 5, 0), 'YELLOW'),
})

# ---- ledges and thin rock walls ---------------------------------------------
PATH, GRASS = DIRT, G(0x001)
LIP = (0, 9, 16, 16)                                    # the lip of FireRed's ledge 0x87
LIP_DOWN = piece(G(0x087), LIP, at=(0, 9))
# thin vertical ledges: the rock faces of FireRed's cliff sides (0x85 / 0x84)
LIP_LEFT = piece(G(0x085), (0, 0, 8, 16), at=(0, 0))    # face on the left
LIP_RIGHT = piece(G(0x086), (8, 0, 16, 16), at=(8, 0))    # face on the right: tiles downwards
LIP_RIGHT_TOP = piece(G(0x084), (8, 0, 16, 16), at=(8, 0))   # its rounded top end
RULES.update({
    0x2ED: over(PATH, LIP_DOWN),
    0x2E3: over(PATH, LIP_LEFT), 0x2E7: over(GRASS, LIP_LEFT),
    0x2E6: over(PATH, LIP_RIGHT), 0x2EA: over(GRASS, LIP_RIGHT),
    0x2EC: over(PATH, LIP_LEFT, LIP_DOWN), 0x2F1: over(GRASS, LIP_LEFT, LIP_DOWN),
    0x2EF: over(PATH, LIP_RIGHT, LIP_DOWN), 0x2F3: over(GRASS, LIP_RIGHT, LIP_DOWN),
    # cliff corners
    0x2FE: G(0x068), 0x300: G(0x06A), 0x301: G(0x078), 0x303: G(0x07A),
    0x305: G(0x0B2), 0x304: G(0x0B3),
    0x306: G(0x0A9),                                    # cave mouth
    # white fences
    0x297: G(0x0E7), 0x2DB: G(0x0EC), 0x2DD: G(0x0ED),
    0x2DC: over(PATH, toponly(G(0x0F4))), 0x2DE: over(PATH, toponly(G(0x0F5))),
    0x2FA: over(GRASS, A('cut_tree.png', 0, 0)),        # Cut tree
})

# ---- context variants -------------------------------------------------------
TREES = {0x286, 0x287}


def _tree(cell):
    """Crystal's forest blocks are 2x2 trees; FireRed's forest is 32px trees
    that overlap the row above. Pick the FireRed piece by position."""
    side = 'L' if cell.x % 2 == 0 else 'R'
    partner = cell.at(1 if side == 'L' else -1, 0) in TREES
    up = cell.at(0, -1) in TREES or cell.outside(0, -1)
    down = cell.at(0, 1) in TREES or cell.outside(0, 1)
    if not partner or (not up and not down):
        return 'single'
    if not up:
        return 'top' + side
    if not down:
        return 'bottom' + side
    return ('upper' if cell.at(0, 0) == 0x287 else 'lower') + side


TREE_ART = {
    'single': SMALL_TREE,
    'topL': G(0x00E), 'topR': G(0x00F),
    'upperL': G(0x01C), 'upperR': G(0x01D),
    'lowerL': G(0x014), 'lowerR': G(0x015),
    'bottomL': G(0x024), 'bottomR': G(0x025),
    # forest edges: the side away from the forest shows grass, not a cut tree
    'upperLE': G(0x01E), 'upperRE': G(0x01F),
    'lowerLE': G(0x016), 'lowerRE': G(0x017),
}


def edged(chooser, trees):
    """Wrap a tree chooser: a forest piece with no tree beside it on its
    outer side takes FireRed's edge piece."""
    def f(cell):
        n = chooser(cell)
        if n and n[:5] in ('upper', 'lower'):
            dx = -1 if n.endswith('L') else 1
            if not cell.outside(dx, 0) and cell.at(dx, 0) not in trees:
                n += 'E'
        return n
    return f


def _grass(cell):
    return 'g%d%d' % (cell.x % 2, cell.y % 2)


GRASS_ART = {'g00': G(0x008), 'g10': G(0x009), 'g01': G(0x010), 'g11': G(0x011)}

VARIANTS = {
    0x286: (edged(_tree, TREES), TREE_ART),
    0x287: (edged(_tree, TREES), TREE_ART),
    0x282: (_grass, GRASS_ART),
}
# the grass with its tufts, as the other outdoor tilesets borrow it: without
# this tileset's treetops (add_canopy below), which go by its own tree squares
GRASS_TUFTS = VARIANTS[0x282]

# ---- houses -----------------------------------------------------------------
# art/johto_house.png (make_johto_art.py): FireRed's Pallet Town house re-cut to
# Crystal's modular pieces. Roofs take each town's Crystal roof colors.
H = 'johto_house.png'
RULES.update({
    0x2AE: roof(A(H, 0, 0)), 0x2AF: roof(A(H, 1, 0)), 0x2B2: roof(A(H, 2, 0)),   # roof, top row
    0x2B0: roof(A(H, 3, 0)), 0x2B1: roof(A(H, 4, 0)), 0x2B3: roof(A(H, 5, 0)),   # roof, eaves
    0x2A3: roof(A(H, 6, 0)), 0x2A4: roof(A(H, 7, 0)), 0x2A9: roof(A(H, 8, 0)),   # one-row roof
    0x2AB: A(H, 0, 1),        # upper wall: left edge
    0x2B5: A(H, 1, 1),        # left edge + window
    0x2B6: A(H, 2, 1),        # window, right half
    0x2AC: A(H, 3, 1),        # plain
    0x2B8: A(H, 4, 1),        # window, left half
    0x2B9: A(H, 5, 1),        # window + right edge
    0x30A: A(H, 6, 1),        # right edge
    0x2A5: A(H, 0, 2),        # lower wall: left
    0x2A6: A(H, 1, 2),        # plain
    0x2A8: A(H, 2, 2),        # door
    0x2AA: A(H, 3, 2),        # right
})

# ---- Poke Marts and Pokemon Centers ------------------------------------------
# Crystal draws both with the town's house roof and brick walls; a 4x4 building
# with a MART or POKe sign becomes FireRed's Mart or Center instead
# (art/johto_mart_center.png, door in the second column like Crystal's).
MART_SIGN, PC_SIGN = 0x2AD, 0x2B4
MART_PC = {'mart': (MART_SIGN, 0), 'pc': (PC_SIGN, 4)}
template_variants(VARIANTS, [[0x2AE, 0x2AF, 0x2AF, 0x2B2],
                             [0x2B0, 0x2B1, 0x2B1, 0x2B3],
                             [0x2A7, 0x29C, 0x29C, 0x29D],
                             [0x2A0, 0x2A8, None, 0x2A2]], MART_PC, 'johto_mart_center.png')

# ---- gate houses and the brick walk (Routes 26/27/32) --------------------------
from art import F  # noqa: E402

RULES.update({
    0x2A7: A(H, 0, 1), 0x29E: A(H, 1, 1), 0x29F: A(H, 4, 1), 0x29A: A(H, 4, 1),
    0x29B: A(H, 5, 1), 0x29C: A(H, 3, 1), 0x29D: A(H, 6, 1),
    0x2A0: A(H, 0, 2), 0x2A1: A(H, 1, 2), 0x2A2: A(H, 3, 2),
    0x296: PATH, 0x298: PATH, 0x299: PATH,                  # gate entrance mats
    0x288: F('frlg_saffron_city.png', 0x2E9),               # brick walkway
})

# ---- gyms: FireRed's gym front (art/frlg_gym.png), door on the left -------------
from art import room_variants, gym_front  # noqa: E402

room_variants(RULES, VARIANTS, {}, 'gym', '''
2AE 2AF 2AF 2AF 2AF 2B2
2B0 2B1 2B1 2B1 2B1 2B3
2B5 2B6 2B7 2AC 2B8 2B9
2A5 2A6 2A8 2A6 2A6 2AA
''', '''
00 1052 03 04 05 06
20 1252 23 24 25 26
30 1352 33 34 35 36
40 1452 43 44 45 46
''', gym_front)

# ---- last GBC pieces: the Burned Tower front, path edges, whirlpools ----------
RULES.update({
    0x2BA: roof(A(H, 0, 0)), 0x2BB: roof(A(H, 1, 0)), 0x2BE: roof(A(H, 1, 0)), 0x2BF: roof(A(H, 2, 0)),
    0x2BC: roof(A(H, 3, 0)), 0x2BD: roof(A(H, 4, 0)), 0x2C0: roof(A(H, 4, 0)), 0x2C1: roof(A(H, 5, 0)),
    0x2D6: A(H, 0, 1), 0x2D7: A(H, 7, 1), 0x2D9: A(H, 7, 1), 0x2DA: A(H, 6, 1),
    0x2D8: A(H, 0, 2),
    0x307: PATH,
    # Olivine Lighthouse balcony
    0x30B: A(H, 0, 1), 0x30C: A(H, 7, 1), 0x30F: A(H, 7, 1), 0x310: A(H, 6, 1),
    0x30D: A(H, 0, 2), 0x30E: A(H, 1, 2), 0x311: A(H, 1, 2), 0x312: A(H, 3, 2),
})


def _whirlpool(tiles):
    """Crystal's whirlpool swirl painted over the FireRed sea in sea blues."""
    def f(ctx):
        base, _ = G(0x12B)(ctx)
        im = base.convert('RGBA').copy()
        ts = ctx.c.tileset('TILESET_' + ctx.base.upper())
        p = im.load()
        cols = {0: (230, 245, 255), 2: (74, 123, 205), 3: (41, 74, 148)}
        for k, t in enumerate(tiles):
            px = ctx.c.tile_pixels(ts, t)
            ox, oy = (k % 2) * 8, (k // 2) * 8
            for y in range(8):
                for x in range(8):
                    v = px[y][x]
                    if v in cols:
                        p[ox + x, oy + y] = cols[v] + (255,)
        return im, None
    return f


RULES[0x289] = _whirlpool((0x32, 0x33, 0x42, 0x43))


# ---- dirt rims and signs on grass --------------------------------------------
GRASSY = {0x282, 0x283, 0x284, 0x285, 0x286, 0x287, 0x2CF, 0x2E1, 0x2E8, 0x2E9, 0x2F0, 0x2F2,
          0x2E7, 0x2EA, 0x2F1, 0x2F3, 0x2FA, 0x2E2}
PATHS = {0x281, 0x2E4, 0x2E5, 0x2EB, 0x2EE, 0x2F9, 0x307, 0x296, 0x298, 0x299, 0x2E0, 0x2E3, 0x2E6, 0x2EC, 0x2EF}
VARIANTS[0x281] = (dirt_chooser(GRASSY, PATHS), DIRT_ART)


# signs stand on whatever is beside them: grass, or the path with its rims
VARIANTS[0x2E0] = sign_on_ground(GRASSY, PATHS, GRASS, toponly(G(0x003)))


# ---- FireRed forest grammar ---------------------------------------------------
# FireRed tiles a tree column (two metatiles wide) as
#     T  U  (L U)*  B
# T (0x0E/0x0F) is a tree tip standing on grass, U (0x1C/0x1D) a crown drawn
# over the trunk of the tree above, L (0x14/0x15) the body between crowns and
# B (0x24/0x25) the trunk and shadow on the grass below. Edge columns use
# 0x1E/0x1F, 0x16/0x17, 0x26/0x27 so the side facing grass shows leaves, not
# a cut tree. A FireRed column always has odd height; Crystal's 2x2 trees
# give even columns, so the tip T goes on the top layer of the square above
# the forest (the player walks behind it, as in FireRed) whenever that square
# can take it (CANOPY quads); otherwise the forest's first row is T.
FOREST_ART = {
    'TL': G(0x00E), 'TR': G(0x00F),
    'UL': G(0x01C), 'UR': G(0x01D), 'ULE': G(0x01E), 'URE': G(0x01F),
    'LL': G(0x014), 'LR': G(0x015), 'LLE': G(0x016), 'LRE': G(0x017),
    'BL': G(0x024), 'BR': G(0x025), 'BLE': G(0x026), 'BRE': G(0x027),
    'single': SMALL_TREE,
    # the top crown of a column standing at the water's edge: FireRed's 0xFA/0xFB
    # (a crown on grass with the sand line of the shore along its top), under the
    # water square that carries the tip (FireRed's 0x10A/0x10B: open water + tip)
    'WL': G(0x0FA), 'WR': G(0x0FB), 'WLE': G(0x0FA), 'WRE': G(0x0FB),
}


def _dome(rule, side):
    """A crown piece (U) whose top is rounded off: the top of a tree column
    that has no room above it for its tip. side 'L' or 'R' of the 32px pair."""
    def f(ctx):
        b, t = rule(ctx)
        grass, _ = G(0x001)(ctx)
        im = b.convert('RGBA').copy()
        if t is not None:
            im.alpha_composite(t)
        p, g = im.load(), grass.convert('RGBA').load()
        for x in range(16):
            X = x + (0 if side == 'L' else 16)
            u = (X - 15.5) / 16.5
            top = 9 * (1 - (1 - u * u) ** 0.5)
            for y in range(16):
                if y < top - 0.5:
                    p[x, y] = g[x, y]
                elif y < top + 0.5:
                    p[x, y] = (56, 88, 16, 255)
        return im, None
    return f


FOREST_ART.update({'RL': _dome(G(0x01C), 'L'), 'RR': _dome(G(0x01D), 'R'),
                   'RLE': _dome(G(0x01E), 'L'), 'RRE': _dome(G(0x01F), 'R')})


def _tree(q, trees):
    """A tree square. Past the map edge a map goes by its border blocks, but
    where another map really lies there and has no tree, there is none."""
    return q in trees and getattr(q, 'real', None) in (None,) + tuple(trees)


def _column(cell, trees, dx):
    """For a tree half whose partner is at -dx: rows of the tree pair above
    (k) and below (d) this one, and whether the pair runs off the map top."""
    def pair(dy):
        return (not cell.outside(0, dy) and _tree(cell.at(0, dy), trees)
                and _tree(cell.at(-dx, dy), trees))
    k = 0
    while pair(-k - 1):
        k += 1
    d = 0
    while pair(d + 1):
        d += 1
    return k, d, cell.outside(0, -k - 1)


def forest(trees, canopy, side_of=None, water=(), tops=None):
    """Chooser for tree quadrants. Roles are counted up from the bottom of
    each tree column (B, U, L, U, L, ...), so a trunk always follows a crown.
    The top row of a column whose next role would be L becomes the tip T;
    one whose next role is U gets its tip on the square above (add_canopy)
    when that square can carry it, and otherwise stays a crown behind
    whatever stands above it."""
    def side(cell):
        return side_of(cell) if side_of else ('L' if cell.x % 2 == 0 else 'R')

    def wet_above(cell, dx):
        # a border square can't carry the tip (every border square is alike)
        return (not cell.outside(0, -1) and cell.at(0, -1) in water and cell.at(-dx, -1) in water
                and not getattr(cell.at(0, -1), 'border', False) and not getattr(cell.at(-dx, -1), 'border', False))

    tops = canopy if tops is None else tops       # what can carry the tip of a crown (U)

    def room(cell, dx):
        # both squares above can carry the tip (a border square can't: every
        # border square is alike)
        return all(cell.at(x, -1) in tops and not getattr(cell.at(x, -1), 'border', False) for x in (0, -dx))

    def f(cell):
        s = side(cell)
        dx = -1 if s == 'L' else 1                  # outer side; the partner is at -dx
        if cell.at(-dx, 0) not in trees:            # half a tree on its own
            return 'single'
        k, d, top_out = _column(cell, trees, dx)
        bottom_out = cell.outside(0, d + 1)
        if top_out or bottom_out:
            # the forest runs on past the map edge (into the border blocks or the
            # next map): roles follow the row's parity, U on even rows, L on odd,
            # like the border blocks (row 0 U, row 1 L), so it joins seamlessly
            role = 'B' if d == 0 and not bottom_out else ('U' if cell.y % 2 == 0 else 'L')
            if k == 0 and not top_out:              # its top is inside the map
                if role == 'L':
                    role = 'T'
                elif wet_above(cell, dx):
                    role = 'W'                      # FireRed's crown on the shore, tip in the water
                elif not room(cell, dx):
                    role = 'R'
            edge = 'E' if role != 'T' and not cell.outside(dx, 0) and cell.at(dx, 0) not in trees else ''
            return role + s + edge
        if k == 0 and d == 0 and (top_out or cell.at(0, -1) not in canopy or cell.at(-dx, -1) not in canopy):
            return 'single'                         # a one-row tree with no room for its tip
        if d == 0:
            role = 'B'
        elif d % 2:
            role = 'U'
            if k == 0 and not top_out and wet_above(cell, dx):
                role = 'W'                          # FireRed's crown on the shore, tip in the water
            elif k == 0 and not top_out and not room(cell, dx):
                role = 'R'                          # no room for the tip: round the crown off
        else:
            role = 'T' if k == 0 and not top_out else 'L'
        edge = 'E' if role != 'T' and not cell.outside(dx, 0) and cell.at(dx, 0) not in trees else ''
        return role + s + edge
    return f


def add_canopy(variants, rules, quads, trees, side_of=None, plain=(), tops=None):
    """Give each quad in `quads` a tree-tip variant for when a tree column
    whose top row is a crown (U) starts right below it. Keeps the quad's own
    variants (grass tufts, dirt rims) except for quads in `plain`, whose tip
    variant is drawn on the plain rule to stay under the metatile limit."""
    def side(cell):
        return side_of(cell) if side_of else ('L' if cell.x % 2 == 0 else 'R')
    tip = {'L': toponly(G(0x00E)), 'R': toponly(G(0x00F))}
    quads_set = set(quads) & set(rules)
    for q in quads:
        if q not in rules:
            continue
        old = variants.get(q)
        oc, oart = old if old else (None, {})
        keep = q not in plain

        def choose(cell, oc=oc, keep=keep):
            name = oc(cell) if oc else None
            if cell.outside(0, 1) or cell.at(0, 0) in trees:
                return name
            c2 = Cell(cell.grid, cell.W, cell.H, cell.x, cell.y + 1)
            s = side(c2)
            px = 1 if s == 'L' else -1              # partner column
            if (not _tree(c2.at(0, 0), trees) or not _tree(c2.at(px, 0), trees)
                    or cell.at(px, 0) not in (quads_set if tops is None else tops)):
                return name
            if getattr(c2.at(0, 0), 'border', False) and cell.at(px, 0) not in quads:
                return name                         # tips_over() gives its half no tip over a border tree
            k, d, _ = _column(c2, trees, -px)
            if c2.outside(0, d + 1):                # runs off the map bottom: row parity
                if c2.y % 2:
                    return name
            elif d % 2 == 0 and d:                  # that column starts with its own tip
                return name
            elif d == 0 and cell.at(px, 0) not in quads:
                # a one-row tree is pointed only with canopy over both its
                # halves (forest()): half a tip beside a cut tree, say, is none
                return name
            return '%s|tip%s' % ((name if keep else None) or '', s)
        art = dict(oart)
        for n, r in [(None, rules[q])] + (list(oart.items()) if keep else []):
            for s in 'LR':
                art['%s|tip%s' % (n or '', s)] = above(over(r, tip[s]))
        variants[q] = (choose, art)


from art import Cell, above  # noqa: E402

CANOPY = {0x2CF, 0x282, 0x283, 0x281,          # (not flowers: a tip would hide them)
          0x2E1, 0x2E8, 0x2E9, 0x2F0, 0x2F2,
          0x2E4, 0x2E5, 0x2EB, 0x2EE, 0x2F9, 0x2E2, 0x2ED}
TOPS = set(CANOPY)                             # grows in tips_over() below
VARIANTS[0x286] = (forest(TREES, CANOPY, tops=TOPS), FOREST_ART)
VARIANTS[0x287] = (forest(TREES, CANOPY, tops=TOPS), FOREST_ART)
add_canopy(VARIANTS, RULES, CANOPY, TREES, tops=TOPS)


# ---- rocks, boulders and roof corners on the ground around them ------------------
# FireRed's sea rock (0x118) sits on a darker water square: lift it onto the sea.
# Boulders (0x292-0x295) and roof corners carry a square of grass: on dirt or in
# the sea they take that ground instead (art.ground_variants).
from art import is_sheet_grass, keep, not_water, ground_variants, not_grass  # noqa: E402
SEA = G(0x12B)
# Crystal's buoy squares (solid sea) carry four little rocks, one per corner, so
# a buoy line reads as a wall; FireRed's sea rock (top right of 0x118) four times.
_BUOY = keep(G(0x118), not_water)
RULES[0x28A] = over(SEA, *(piece(_BUOY, (8, 0, 16, 8), at=(x, y)) for y in (0, 8) for x in (0, 8)))
WATERY = {0x28B, 0x28A, 0x2DF, 0x2F5, 0x2F6, 0x2F8, 0x2F4, 0x2F7, 0x308, 0x309, 0x289}
DIRTY = {0x281, 0x2E4, 0x2E5, 0x2EB, 0x2EE, 0x2F9, 0x307, 0x296, 0x298, 0x299, 0x2E0, 0x2E3, 0x2E6, 0x2EC, 0x2EF}
BOULDER = {0x292, 0x293, 0x294, 0x295,                              # boulders,
           0x2FC, 0x2FB, 0x2FD, 0x302, 0x2FF, 0x2FE, 0x300, 0x301, 0x303, 0x305, 0x304}   # cliffs
ROOF_CORNERS = {0x2D1, 0x2D2, 0x28C, 0x290, 0x2AE, 0x2B2, 0x2A3, 0x2A9, 0x2BA, 0x2BF,
                # the Mart / Center fronts (template variants) have grass corners too
                0x2AF, 0x2B0, 0x2B1, 0x2B3, 0x2A7, 0x29C, 0x29D, 0x2A0, 0x2A8, 0x2A2, 0x2AD, 0x2B4,
                0x2A4,                                        # one-row roof middle
                0x2A5, 0x2A6, 0x2AA, 0x2B5, 0x2B6, 0x2B7, 0x2B8, 0x2B9, 0x2AC}   # gym front
# One height of a mountain against the next: the edge pieces above carry the
# ground beside the rock, and between two heights that ground showed as a wedge
# of grass or sand in every corner. Where rock lies on a piece's outer side it
# is FireRed's piece for an edge on rock (General metatiles: no palette room needed).
CLIFFS = {0x2FC, 0x2FB, 0x2FD, 0x302, 0x2FF, 0x2FE, 0x300, 0x301, 0x303, 0x305, 0x304}


def _on_rock(old, *sides):
    def choose(cell):
        if all(not cell.outside(dx, dy) and cell.at(dx, dy) in CLIFFS for dx, dy in sides):
            return 'rock'
        return old(cell) if old else None
    return choose


for _q, _sides, _art in ((0x2FB, ((-1, 0),), 0x073), (0x2FD, ((1, 0),), 0x075),
                         (0x2FF, ((0, -1),), 0x06C), (0x302, ((0, 1),), 0x07C),
                         (0x2FE, ((0, -1), (-1, 0)), 0x06B), (0x300, ((0, -1), (1, 0)), 0x06D),
                         (0x301, ((-1, 0),), 0x07B), (0x303, ((1, 0),), 0x07D)):
    _old, _names = VARIANTS.get(_q, (None, {}))
    VARIANTS[_q] = (_on_rock(_old, *_sides), dict(_names, rock=G(_art)))
BOULDER |= {0x297, 0x2DB, 0x2DD}                                      # white fences
ground_variants(VARIANTS, RULES, BOULDER, [('sea', WATERY, SEA), ('dirt', DIRTY, DIRT)],
                pred=lambda c: not not_grass(c[:3]), grassy=GRASSY)
ground_variants(VARIANTS, RULES, ROOF_CORNERS, [('dirt', DIRTY, DIRT)], grass=GRASS, grassy=GRASSY, pred=is_sheet_grass)


# Shores: every water square gets FireRed's rim on each side that meets land.
from art import shore_variants  # noqa: E402
SHORE_WATER = {0x28B, 0x2DF, 0x2F4, 0x2F5, 0x2F6, 0x2F7, 0x2F8, 0x308, 0x309}
shore_variants(VARIANTS, RULES, SHORE_WATER, SHORE_WATER | {0x28A, 0x289, 0x292, 0x293, 0x294, 0x295})


# ---- ledges: FireRed's ledge lip, joined at corners, rounded at the ends ------
# Every ledge square is drawn from one band: the lip of FireRed's ledge 0x87
# (rows 9-15). Side ledges are the same band turned on its side, so the rock
# reads the same all round; an L corner joins the two with a rounded outer
# corner, and wherever a ledge stops (no ledge square continues it) the band
# ends in a rounded, outlined cap instead of FireRed's upturned horn.
from art import _chain, is_sheet_grass  # noqa: E402

LEDGE_OUTLINE = (88, 56, 64)
_CAP = {9: 2, 10: 1, 14: 1, 15: 2}          # band row -> pixels cut at a rounded end


def _flat(rule, ctx):
    b, t = rule(ctx)
    im = b.convert('RGBA').copy()
    if t is not None:
        im.alpha_composite(t.convert('RGBA'))
    return im


def ledge_band(kind, bg, caps=()):
    """kind 'H' (lip along the bottom), 'R'/'L' (side ledge with its face on
    the right/left), 'RD'/'LD' (corner: side ledge turning into the bottom
    lip); caps: the ends that stop here ('w', 'e' for the bottom lip, 'n',
    's' for a side ledge)."""
    caps = set(caps)

    def f(ctx):
        out = _flat(bg, ctx)
        p = out.load()
        S = _flat(G(0x087), ctx).load()
        pix = {}
        cap_edge = set()
        for y in range(16):
            for x in range(16):
                srcs = []
                if 'D' in kind or kind == 'H':
                    if 9 <= y <= 15:
                        c = _CAP.get(y, 0)
                        cut = ('w' in caps and x < c) or ('e' in caps and x > 15 - c)
                        if not cut:
                            srcs.append(('h', S[x, y]))
                            if ('w' in caps and x == c) or ('e' in caps and x == 15 - c):
                                cap_edge.add((x, y))
                if kind[0] in 'RL':
                    k = x if kind[0] == 'R' else 15 - x          # band row across the face
                    if 9 <= k <= 15:
                        c = _CAP.get(k, 0)
                        cut = ('n' in caps and y < c) or ('s' in caps and y > 15 - c)
                        if not cut:
                            srcs.append(('v', S[y, k]))
                            if ('n' in caps and y == c) or ('s' in caps and y == 15 - c):
                                cap_edge.add((x, y))
                if not srcs:
                    continue
                if len(srcs) == 2:                       # the corner square both bands cover
                    k = x if kind[0] == 'R' else 15 - x
                    ox = 15 - x if kind[0] == 'R' else x    # distance from the outer corner
                    d = ox + (15 - y)
                    if d <= 2:
                        continue
                    if d == 3:
                        cap_edge.add((x, y))
                    pix[(x, y)] = srcs[0][1] if y >= k else srcs[1][1]
                else:
                    pix[(x, y)] = srcs[0][1]
        for (x, y), c in pix.items():
            p[x, y] = LEDGE_OUTLINE + (255,) if (x, y) in cap_edge else c
        return out, None
    return f


# The steps Crystal draws where one walks through a ledge: the ground, with
# stone steps in the ledge's own colours where its lip would run.
def ledge_steps(bg):
    def f(ctx):
        out = _flat(bg, ctx)
        p = out.load()
        S = _flat(G(0x087), ctx).load()
        band = sorted({S[x, y] for y in range(10, 15) for x in range(16)}, key=lambda c: sum(c[:3]))
        dark, light = band[0], band[-1]
        mid = band[len(band) // 2]
        for y in range(9, 16):
            for x in range(16):
                p[x, y] = LEDGE_OUTLINE + (255,) if x in (0, 15) else (dark if y in (9, 12, 15) else light if y in (10, 13) else mid)
        return out, None
    return f


def ledge_kit(variants, rules, kinds, bgs, path_lips=()):
    """Ledge squares {quad: kind} with backgrounds {quad: rule}. Each one
    caps the ends no ledge square continues; path_lips are bottom lips on a
    path, which also take the path's grass fringe (dirt chooser)."""
    H = {q for q, k in kinds.items() if k == 'H'}
    RD = {q for q, k in kinds.items() if k == 'RD'}
    LD = {q for q, k in kinds.items() if k == 'LD'}
    R = {q for q, k in kinds.items() if k == 'R'}
    L = {q for q, k in kinds.items() if k == 'L'}
    join = {   # side of a square -> what continues the band through it
        'H': {'w': H | LD, 'e': H | RD},
        'RD': {'w': H | LD, 'n': R},
        'LD': {'e': H | RD, 'n': L},
        'R': {'n': R | H, 's': R | RD},     # a side ledge may hang from a bottom lip
        'L': {'n': L | H, 's': L | LD},
    }
    step = {'w': (-1, 0), 'e': (1, 0), 'n': (0, -1), 's': (0, 1)}
    for q, kind in kinds.items():
        sides = join[kind]
        path = q in path_lips
        rules[q] = ledge_band(kind, bgs[q])

        def choose(cell, sides=sides, path=path):
            caps = ''.join(sd for sd, ok in sides.items()
                           if not cell.outside(*step[sd]) and cell.at(*step[sd]) not in ok)
            fr = ''
            if path:
                fr = '%d%d%d' % (cell.at(0, -1) in GRASSY if not cell.outside(0, -1) else 0,
                                 (cell.at(-1, 0) in GRASSY or cell.at(-1, 0) in H - set(path_lips))
                                 if not cell.outside(-1, 0) else 0,
                                 (cell.at(1, 0) in GRASSY or cell.at(1, 0) in H - set(path_lips))
                                 if not cell.outside(1, 0) else 0)
                if fr == '000':
                    fr = ''
            if not caps and not fr:
                return None
            return 'lg' + caps + ('/' + fr if fr else '')
        ch, names = _chain(variants, q)
        ch.choosers.append(choose)
        capsets = sorted({''.join(sd for i, sd in enumerate(sides) if m >> i & 1) for m in range(1 << len(sides))})
        for caps in capsets:
            for fr in ([''] + ['%d%d%d' % (n, w, e) for n in (0, 1) for w in (0, 1) for e in (0, 1)][1:]
                       if path else ['']):
                if not caps and not fr:
                    continue
                bg = dirt(fr[0] == '1', False, fr[1] == '1', fr[2] == '1') if fr else bgs[q]
                names['lg' + caps + ('/' + fr if fr else '')] = ledge_band(kind, bg, caps)


ledge_kit(VARIANTS, RULES,
          {0x2E2: 'H', 0x2ED: 'H', 0x2E7: 'L', 0x2E3: 'L', 0x2EA: 'R', 0x2E6: 'R',
           0x2F1: 'LD', 0x2EC: 'LD', 0x2F3: 'RD', 0x2EF: 'RD'},
          {0x2E2: GRASS, 0x2ED: PATH, 0x2E7: GRASS, 0x2E3: PATH, 0x2EA: GRASS, 0x2E6: PATH,
           0x2F1: GRASS, 0x2EC: PATH, 0x2F3: GRASS, 0x2EF: PATH},
          path_lips={0x2ED})

# the other path squares (beside hops and ledges) get the path's grass fringe too
for _q in (0x296, 0x298, 0x299, 0x2E4, 0x2E5, 0x2EB, 0x2EE, 0x2F9, 0x307):
    if RULES.get(_q) is DIRT:
        _ch, _names = _chain(VARIANTS, _q)
        _ch.choosers.append(dirt_chooser(GRASSY, PATHS))
        _names.update(DIRT_ART)


# ---- boulders at the shore: the ground under each corner of the rock --------------
# FireRed's boulder (0x68/0x6A/0x78/0x7A) stands on a square of grass. Each 8x8
# corner of a boulder square now takes the ground beside that corner (sea,
# dirt or grass; land wins a tie, so two rocks side by side share one ground),
# and in the sea the rock's grey ground shadow becomes the water's own shade.
import itertools  # noqa: E402

BOULDER_QUADS = (0x292, 0x293, 0x294, 0x295)
_ROCK_GRASS = {(112, 200, 160), (64, 176, 136)}
_ROCK_SHADOW = (120, 120, 128)
_WATER_SHADE = (48, 96, 176)
_ROCK_COLS = {(144, 104, 104), (184, 144, 136), (232, 208, 192), (216, 192, 160), (120, 72, 72), (88, 56, 64)}


def _ground_of(v):
    """Ground a square shows around a rock (None: trees, buildings, rocks)."""
    return 's' if v in WATERY else 'd' if v in DIRTY else 'g' if v in GRASSY else None


def _pick(kinds):
    kinds = [k for k in kinds if k]
    land = [k for k in kinds if k != 's']
    if land and len(land) >= len(kinds) - len(land):
        return max(sorted(set(land)), key=land.count)
    return 's' if kinds else None


from art import shore_rule, unshade  # noqa: E402

_KIND_BITS = {'o': (0, 0, 0), 'e': (0, 1, 0), 's': (1, 0, 0), 'c': (1, 1, 0), 'i': (0, 0, 1)}
_BIT = {'N': 0, 'NE': 1, 'E': 2, 'SE': 3, 'S': 4, 'SW': 5, 'W': 6, 'NW': 7}


def _quarter_mask(qx, qy, kind):
    h, v, d = _KIND_BITS[kind]
    sides = ('W' if qx == 0 else 'E', 'N' if qy == 0 else 'S', ('N' if qy == 0 else 'S') + ('W' if qx == 0 else 'E'))
    return sum(1 << _BIT[sd] for sd, on in zip(sides, (h, v, d)) if on)


def _boulder_rule(rock, ground):
    """ground: four quarter tokens, 'd' / 'g' or 's' + shore kind (o/e/s/c/i)."""
    def f(ctx):
        im = _flat(rock, ctx)
        p = im.load()
        g = {'d': _flat(DIRT, ctx).load(), 'g': _flat(GRASS, ctx).load()}
        for i, tok in enumerate(ground):
            qx, qy = i % 2, i // 2
            src = g[tok[0]] if tok[0] in g else _flat(shore_rule(_quarter_mask(qx, qy, tok[1])), ctx).load()
            for y in range(qy * 8, qy * 8 + 8):
                for x in range(qx * 8, qx * 8 + 8):
                    c = p[x, y][:3]
                    if c in _ROCK_GRASS:
                        p[x, y] = src[x, y]
                    elif c == _ROCK_SHADOW and tok[0] == 's':
                        p[x, y] = _WATER_SHADE + (255,)
            if tok[1:] == 'v':                      # land over/under water: FireRed's rim on its edge
                rim = _flat(unshade(G(0x123)), ctx).load()
                for r in range(4):
                    y = qy * 8 + (4 + r if qy == 1 else 3 - r)
                    for x in range(qx * 8, qx * 8 + 8):
                        if p[x, y][:3] not in _ROCK_COLS:
                            p[x, y] = rim[x, r]
        return im, None
    return f


def _boulder_choose(cell):
    def kind(a, b):
        return None if cell.outside(a, b) else _ground_of(cell.at(a, b))

    def land(a, b):
        return not cell.outside(a, b) and cell.at(a, b) not in WATERY and cell.at(a, b) not in BOULDER_QUADS
    out = []
    for qy in (0, 1):
        for qx in (0, 1):
            dx, dy = (-1 if qx == 0 else 1), (-1 if qy == 0 else 1)
            # the ground beside it in its row, else above / below it, else diagonal
            # (past the other half of the same rock: two steps)
            side = kind(dx, 0) if cell.outside(dx, 0) or cell.at(dx, 0) not in BOULDER_QUADS else kind(2 * dx, 0)
            k = side or kind(0, dy) or kind(dx, dy)
            if k is None:
                k = _pick([kind(a, b) for a in range(-2, 3) for b in range(-2, 3)])
            k = k or 'g'
            if k != 's' and kind(0, dy) == 's':
                k += 'v'
            if k == 's':                            # the shore rim where land meets this water
                h, v, d = land(dx, 0), land(0, dy), land(dx, dy)
                k += 'c' if h and v else 'e' if v else 's' if h else 'i' if d else 'o'
            out.append(k)
    return None if out == ['g'] * 4 else 'rock' + '.'.join(out)


_TOKENS = ['d', 'g', 'dv', 'gv'] + ['s' + k for k in 'oesci']
for _q in BOULDER_QUADS:
    _rock = RULES[_q]
    VARIANTS[_q] = (_boulder_choose, {'rock' + '.'.join(k): _boulder_rule(_rock, k)
                                      for k in itertools.product(_TOKENS, repeat=4) if list(k) != ['g'] * 4})


# ---- tree tops at the water's edge ------------------------------------------------
# FireRed (Cerulean, Route 11, the Sevii Islands) stands a forest right at the
# water like this, top down:  0x10A/0x10B  open water with the tree tip over it
#                             0xFA/0xFB    top crown, the shore's sand line behind it
#                             then the usual L, U, ... B.
# The water square above such a column has no rock rim on its tree side.
from art import shore_rule  # noqa: E402

_DIRS = ((0, -1), (1, -1), (1, 0), (1, 1), (0, 1), (-1, 1), (-1, 0), (-1, -1))


def water_tips(variants, rules, water, wet, trees, chooser, side_of=None):
    """Water squares in `water` over the top of a tree column that `chooser`
    (a forest chooser) gives role W: open water toward the trees, FireRed's
    rims elsewhere, and the tip over it (drawn over the player)."""
    def side(cell):
        return side_of(cell) if side_of else ('L' if cell.x % 2 == 0 else 'R')

    def wtop(cell, dx):
        if cell.outside(dx, 1) or cell.at(dx, 1) not in trees:
            return None
        n = chooser(Cell(cell.grid, cell.W, cell.H, cell.x + dx, cell.y + 1))
        return n if n and n[0] == 'W' else None

    def mask(cell):
        out = 0
        for i, (dx, dy) in enumerate(_DIRS):
            land = not cell.outside(dx, dy) and cell.at(dx, dy) not in wet
            if land and dy == 1 and wtop(cell, dx):
                land = False                        # the shore line is on the crown below
            if land:
                out |= 1 << i
        for d, a, b in ((1, 0, 2), (3, 2, 4), (5, 4, 6), (7, 6, 0)):
            if out >> a & 1 or out >> b & 1:
                out &= ~(1 << d)
        return out

    tip = {'L': toponly(G(0x00E)), 'R': toponly(G(0x00F))}
    for q in water:
        oc, oart = variants.get(q, (None, {}))

        def choose(cell, oc=oc):
            n = wtop(cell, 0)
            if not n:
                return oc(cell) if oc else None
            return 'wtip%02X%s' % (mask(cell), side(Cell(cell.grid, cell.W, cell.H, cell.x, cell.y + 1)))
        art = dict(oart)
        for m in range(256):
            for sd in 'LR':
                # (rim flattened into the water: the tip needs the top layer's one palette)
                art['wtip%02X%s' % (m, sd)] = above(over(flat(shore_rule(m)), tip[sd]))
        variants[q] = (choose, art)


_WET = SHORE_WATER | {0x28A, 0x289, 0x292, 0x293, 0x294, 0x295}
VARIANTS[0x286] = (forest(TREES, CANOPY, water=SHORE_WATER, tops=TOPS), FOREST_ART)
VARIANTS[0x287] = (forest(TREES, CANOPY, water=SHORE_WATER, tops=TOPS), FOREST_ART)
water_tips(VARIANTS, RULES, SHORE_WATER, _WET, TREES, forest(TREES, CANOPY, water=SHORE_WATER, tops=TOPS))


# ---- rocks at the water: the whole rock stands in the sea ------------------------
# Crystal's 2x2 rock blocks at Cherrygrove and along the coast sit in the water
# or on its edge. GBA sea rocks (Emerald's 0x15E/0x15F/0x16E/0x16F, the same
# pointed rock as FireRed's boulder cut to two squares) stand in open water.
# So a rock with any water around its 2x2 block is drawn on water in all four
# squares: FireRed's rim wherever its squares meet land (the rock counts as
# water, so the shore runs around it as one piece and two rocks side by side
# share the same water), its grass and ground shadow turned into the water's
# own shade. Rocks with no water around keep the ground beside them (above).
_ROCK_POS = {0x292: (0, 0), 0x293: (1, 0), 0x294: (0, 1), 0x295: (1, 1)}
_ROCK_WET = WATERY | set(BOULDER_QUADS)


def _rock_in_sea(rock, m):
    """A boulder standing in the water: the water (with the rock's shadow) on
    the bottom layer, the shore rim and the rock on the middle layer, so a
    reflection shows on the water only. A strip of water one or two pixels
    wide between the rock and the bank reads as an outline gone wrong, so
    there the bank's rim is carried on to the rock: the rock leans on the
    bank and water shows only in the pockets beside it."""
    def f(ctx):
        im = _flat(rock, ctx)
        p = im.load()
        sb, st = shore_rule(m)(ctx)
        bot = sb.convert('RGBA').copy()
        top = st.convert('RGBA').copy() if st is not None else Image.new('RGBA', (16, 16), (0, 0, 0, 0))
        b, t = bot.load(), top.load()
        rim = [[t[x, y][3] > 0 for y in range(16)] for x in range(16)]

        def solid(x, y):
            return p[x, y][:3] not in _ROCK_GRASS and p[x, y][:3] != _ROCK_SHADOW
        for bit, line in ((0, lambda i, j: (i, j)), (4, lambda i, j: (i, 15 - j)),
                          (6, lambda i, j: (j, i)), (2, lambda i, j: (15 - j, i))):
            if not m >> bit & 1:
                continue
            for i in range(16):
                j = 0
                while j < 16 and rim[line(i, j)[0]][line(i, j)[1]]:
                    j += 1
                if j < 2 or j > 13:
                    continue
                k = j
                while k < 16 and k - j <= 2 and not solid(*line(i, k)):
                    k += 1
                if k == j or k - j > 2 or k >= 16:
                    continue                    # the rock is not that close on this line
                body = t[line(i, j - 2)]
                for jj in range(j - 1, k):
                    t[line(i, jj)] = body
        for y in range(16):
            for x in range(16):
                c = p[x, y][:3]
                if c in _ROCK_GRASS:
                    continue
                if c == _ROCK_SHADOW:
                    if not t[x, y][3]:
                        b[x, y] = _WATER_SHADE + (255,)
                else:
                    t[x, y] = p[x, y]
        return bot, top
    return f


def _rock_mask(cell):
    out = 0
    for i, (dx, dy) in enumerate(_DIRS):
        if not cell.outside(dx, dy) and cell.at(dx, dy) not in _ROCK_WET:
            out |= 1 << i
    for d, a, b in ((1, 0, 2), (3, 2, 4), (5, 4, 6), (7, 6, 0)):
        if out >> a & 1 or out >> b & 1:
            out &= ~(1 << d)
    return out


def _rock_sides(ox, oy):
    """The squares along each side of the 2x2 rock whose corner is at (ox, oy)."""
    return [[(ox, oy - 1), (ox + 1, oy - 1)], [(ox + 2, oy), (ox + 2, oy + 1)],
            [(ox, oy + 2), (ox + 1, oy + 2)], [(ox - 1, oy), (ox - 1, oy + 1)]]


def _rock_out(cell, ox, oy):
    """Water along two or more sides: the rock stands out in the water."""
    return sum(any(not cell.outside(dx, dy) and cell.at(dx, dy) in WATERY for dx, dy in side)
               for side in _rock_sides(ox, oy)) >= 2


def _rock_choose(cell, old=VARIANTS[0x292][0]):
    """A boulder is drawn in the water when it stands out in it, or leans on
    one that does and touches water itself; one with water along a single
    side sits on the bank, as before."""
    px, py = _ROCK_POS.get(cell.at(0, 0), (0, 0))
    ox, oy = -px, -py
    sea = _rock_out(cell, ox, oy)
    if not sea:
        ring = [(dx, dy) for dy in range(oy - 1, oy + 3) for dx in range(ox - 1, ox + 3)
                if not (ox <= dx <= ox + 1 and oy <= dy <= oy + 1)]
        if any(not cell.outside(dx, dy) and cell.at(dx, dy) in WATERY for dx, dy in ring):
            for side in _rock_sides(ox, oy):
                for dx, dy in side:
                    if cell.outside(dx, dy) or cell.at(dx, dy) not in _ROCK_POS:
                        continue
                    qx, qy = _ROCK_POS[cell.at(dx, dy)]
                    sea = sea or _rock_out(cell, dx - qx, dy - qy)
    return 'sea%02X' % _rock_mask(cell) if sea else old(cell)


for _q in BOULDER_QUADS:
    _art = dict(VARIANTS[_q][1])
    _art.update({'sea%02X' % m: _rock_in_sea(RULES[_q], m) for m in range(256)})
    VARIANTS[_q] = (_rock_choose, _art)


# ---- the Pokemon Center's roof top on the square above (FireRed's full height) ----
from art import overhang  # noqa: E402
MART_PC_TEMPLATE = [[0x2AE, 0x2AF, 0x2AF, 0x2B2],
                    [0x2B0, 0x2B1, 0x2B1, 0x2B3],
                    [0x2A7, 0x29C, 0x29C, 0x29D],
                    [0x2A0, 0x2A8, None, 0x2A2]]


def PC_ROOF_TOP(tx):
    return A('johto_mart_center.png', 4 + tx, 4)


overhang(VARIANTS, RULES, MART_PC_TEMPLATE, MART_PC, 'pc', PC_ROOF_TOP)


# ---- tree tips over whatever stands above a forest ------------------------------
# A FireRed tree column always ends in its pointed tip. Where the square above
# the column is not plain ground (flowers, a ledge, a boulder, a wall or roof
# behind the trees), the tip still goes on that square's top layer, in front of
# it, as the tree stands nearer the viewer; a rounded-off crown read as a tree
# cut off. Signs keep their square so they stay readable.
def tips_over(variants, rules, tops, trees, skip=(), side_of=None, hidden=(), ground=None):
    tip = {'L': toponly(G(0x00E)), 'R': toponly(G(0x00F))}
    extra = (set(rules) | set(variants)) - set(trees) - set(tops) - set(skip)

    def side(cell):
        return side_of(cell) if side_of else ('L' if cell.x % 2 == 0 else 'R')
    tops |= extra
    for q in extra:
        oc, oart = variants.get(q, (None, {}))

        def choose(cell, oc=oc, oart=oart):
            name = oc(cell) if oc else None
            if cell.outside(0, 1):
                return name
            c2 = Cell(cell.grid, cell.W, cell.H, cell.x, cell.y + 1)
            s = side(c2)
            px = 1 if s == 'L' else -1
            if not _tree(c2.at(0, 0), trees) or not _tree(c2.at(px, 0), trees) or cell.at(px, 0) not in tops:
                return name
            if getattr(c2.at(0, 0), 'border', False):
                return name                         # border trees: fixed blocks, drawn as they are
            k, d, _ = _column(c2, trees, -px)
            if c2.outside(0, d + 1):
                if c2.y % 2:
                    return name
            elif d % 2 == 0:                        # its own tip, or a one-row tree
                return name
            # (a name the square has no art for stands for its plain look)
            return '%s|tip%s' % (name if name in oart else '', s)
        art = dict(oart)
        for n, r in ([(None, rules[q])] if q in rules else []) + list(oart.items()):
            for sd in 'LR':
                # a flower under a tip is all but hidden, and its tile is animated:
                # the tip stands on plain ground there instead
                art['%s|tip%s' % (n or '', sd)] = _tip_on(ground if q in hidden else r, tip[sd], q)
        variants[q] = (choose, art)


def _tip_on(rule, tip, q=None):
    """rule with a tree tip on its top layer, over the player. A tile has one
    palette, so the tip must have the top layer to itself: whatever the rule
    drew there is moved down onto its bottom layer."""
    def f(ctx):
        b, t = rule(ctx)
        if t is not None and t.getbbox() is not None:
            b = b.convert('RGBA').copy()
            b.alpha_composite(t.convert('RGBA'))
        tb, tt = tip(ctx)
        top = tb.convert('RGBA').copy()
        if tt is not None:
            top.alpha_composite(tt.convert('RGBA'))
        top.info['above'] = True
        return b, top
    return f


# the cut tree and the berry tree keep the square to themselves: a forest
# under them keeps its rounded crown. (Rocks, ledges and fences were here too
# while the palettes had no room for a tip beside them; gba._pack_tight has.)
_TIP_SKIP = {0x2FC, 0x2DC}
tips_over(VARIANTS, RULES, TOPS, TREES, skip=set(SHORE_WATER) | {0x2E0} | _TIP_SKIP, hidden={0x284, 0x285}, ground=GRASS)


# ---- FireRed's Mart and Center at their own size (art.footprint) ---------------
FOOTPRINT = dict(template=MART_PC_TEMPLATE, signs={'mart': MART_SIGN, 'pc': PC_SIGN},
                 sheet='frlg_mart_center.png', grass=GRASS, dirt=DIRT, dirty=DIRTY, grassy=GRASSY,
                 # a tree a wing cuts in half: what is left of it becomes small trees
                 trees=TREES, bush=SMALL_TREE, grass_quad=0x282,
                 narrow='johto_mart_center.png',      # the four-square Center, for tight spots
                 # what a wing may cover: ground, trees, a ledge's end, a fence's end
                 allowed=(GRASSY | PATHS | DIRTY | TREES | {0x2ED, 0x2E2, 0x297, 0x2DB, 0x2DD}) - {0x2E0})
