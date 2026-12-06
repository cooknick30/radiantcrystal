"""Johto outdoor tileset (pokecrystal gfx/tilesets/johto.png).

Indices are metatile ids in the crystal_johto_* secondary tilesets
(render them with porting/crystal_art/sheet.py). G(n) is a General
primary-tileset metatile (FireRed art).
"""
from art import G, A, over, flat, roof, region, hflip, toponly, piece

H = 'johto_house.png'   # FireRed's Pallet Town house, re-cut (make_johto_art.py)

RULES = {
    # ground
    0x281: G(0x16E),          # path -> town paving
    0x282: G(0x001),          # grass
    0x283: G(0x00D),          # tall grass
    0x284: G(0x004),          # flowers (animated)
    0x285: G(0x004),
    0x2E1: G(0x001),          # grass, hop down
    0x2E8: G(0x001),
    0x2E9: G(0x001),
    0x2F0: G(0x001),
    0x2F2: G(0x001),
    0x2E4: G(0x16E),          # path, hops
    0x2E5: G(0x16E),
    0x2EB: G(0x16E),
    0x2EE: G(0x16E),
    0x2F9: G(0x16E),
    # trees
    0x286: G(0x005),
    0x287: G(0x005),
    0x2CF: G(0x005),          # headbutt tree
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
    0x2E0: G(0x003),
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
PATH, GRASS = G(0x16E), G(0x001)
LIP = (0, 9, 16, 16)                                    # the lip of FireRed's ledge 0x87
LIP_DOWN = piece(G(0x087), LIP, at=(0, 9))
LIP_LEFT = piece(G(0x087), LIP, at=(0, 0), rotate=-90)  # face on the left
LIP_RIGHT = piece(G(0x087), LIP, at=(9, 0), rotate=90)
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
    'single': G(0x005),
    'topL': G(0x00E), 'topR': G(0x00F),
    'upperL': G(0x01C), 'upperR': G(0x01D),
    'lowerL': G(0x014), 'lowerR': G(0x015),
    'bottomL': G(0x024), 'bottomR': G(0x025),
}


def _grass(cell):
    return 'g%d%d' % (cell.x % 2, cell.y % 2)


GRASS_ART = {'g00': G(0x008), 'g10': G(0x009), 'g01': G(0x010), 'g11': G(0x011)}

VARIANTS = {
    0x286: (_tree, TREE_ART),
    0x287: (_tree, TREE_ART),
    0x282: (_grass, GRASS_ART),
}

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
ROOF_Q = {0x2AE, 0x2AF, 0x2B2, 0x2B0, 0x2B1, 0x2B3, 0x2A3, 0x2A4, 0x2A9}
BRICK_Q = {0x2A7, 0x29C, 0x29D, 0x2A0, 0x2A1, 0x2A2, 0x29A, 0x29B, 0x29E, 0x29F}
MART_SIGN, PC_SIGN = 0x2AD, 0x2B4
BUILDING_Q = ROOF_Q | BRICK_Q | {0x2A8, MART_SIGN, PC_SIGN}


def _building(cell):
    """('mart'|'pc', col, row) if this square is part of a 4x4 Mart/Center."""
    seen, todo = set(), [(cell.x, cell.y)]
    while todo:
        x, y = todo.pop()
        if (x, y) in seen or not (0 <= x < cell.W and 0 <= y < cell.H):
            continue
        if cell.grid[y][x] not in BUILDING_Q:
            continue
        seen.add((x, y))
        if len(seen) > 24:
            return None
        todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    xs = [p[0] for p in seen]
    ys = [p[1] for p in seen]
    x0, y0 = min(xs), min(ys)
    if max(xs) - x0 != 3 or max(ys) - y0 != 3 or len(seen) != 16:
        return None
    ids = {cell.grid[y][x] for x, y in seen}
    kind = 'mart' if MART_SIGN in ids else 'pc' if PC_SIGN in ids else None
    if kind is None:
        return None
    return '%s%d%d' % (kind, cell.x - x0, cell.y - y0)


MC = 'johto_mart_center.png'
TEMPLATE = [[0x2AE, 0x2AF, 0x2AF, 0x2B2],
            [0x2B0, 0x2B1, 0x2B1, 0x2B3],
            [0x2A7, 0x29C, 0x29C, 0x29D],
            [0x2A0, 0x2A8, None, 0x2A2]]   # None: the sign
for _r, _row in enumerate(TEMPLATE):
    for _c, _q in enumerate(_row):
        for _kind, _off, _sign in (('mart', 0, MART_SIGN), ('pc', 4, PC_SIGN)):
            q = _q if _q is not None else _sign
            VARIANTS.setdefault(q, (_building, {}))[1]['%s%d%d' % (_kind, _c, _r)] = A(MC, _off + _c, _r)


_plain_building = _building


def _building(cell):  # noqa: F811 - only names this quadrant has art for
    name = _plain_building(cell)
    if name is None:
        return None
    return name if name in VARIANTS[cell.at(0, 0)][1] else None


for _q in VARIANTS:
    if _q in BUILDING_Q:
        VARIANTS[_q] = (_building, VARIANTS[_q][1])
