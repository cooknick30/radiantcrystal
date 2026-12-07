"""Crystal cave tileset (Union Cave, Mt. Mortar, Whirl Islands...): FireRed cave art.

Crystal builds its caves from three kinds of ground: the dark lower floor,
a light raised floor, and one-square chains of rock studs between them. The
light ground is both the walkable raised floor (items and trainers stand on
it, ladders lead onto it) and the solid rock that fills the map around the
rooms. Drawn square for square, the studs read as thin brown lines.

FireRed's Victory Road has the same three things: floor, raised floor with a
rim and a cliff face under it, and rock with height. So every square is drawn
from what it is part of, worked out over the whole map:

- light ground that can be walked to (from the floor, a ladder, stairs, a
  cave mouth or the water) is RAISED floor; the rest is ROCK;
- a stud square belongs to the raised floor it rings (its cliff), to the
  rock next to it (the rock's edge), or, between two floors, is a low ridge;
- rock and raised floor are drawn as FireRed's 3x3 pieces (rounded top edge,
  flat top, rock face where they drop to the floor), each square picked from
  what is lower around it;
- ledges get a short rock step, water gets FireRed's pond rims, boulders
  stand on the floor, the exit mat sits in a gap of the rock.

Collision is untouched: only the art of each square changes.
"""
from PIL import Image

from art import F, G, flat, quads, shore_mask, shore_rule

C = 'frlg_cave.png'


def M(n):
    return F(C, n)


# Crystal collision of each cave quadrant (pokecrystal data/tilesets/cave_collision.asm,
# in the order convert_maps gives the quadrants metatile ids)
COLL = dict(zip(range(0x280, 0x2B1), (
    'WALL FLOOR TALL_GRASS WALL UP_WALL WALL FLOOR WALL WALL LADDER LADDER WALL WALL WALL WATER WALL '
    'WALL FLOOR CAVE WARP_CARPET_DOWN WALL WALL LADDER LADDER WATER WATER WATER WATERFALL WALL WALL WALL WALL '
    'WALL WALL WATER WATER WALL HOP_DOWN_LEFT WALL WALL HOP_DOWN HOP_DOWN_RIGHT WALL WALL HOP_LEFT HOP_RIGHT '
    'WATER WATER PIT').split()))

FLOOR = 0x281
PLATEAU = 0x286
BOULDER = 0x295
BIG = (0x29E, 0x29F, 0x2A0, 0x2A1)          # 2x2 boulder: top left, top right, bottom left, bottom right
EXIT_MAT = 0x294                            # the yellow mat in the wall at a cave exit
MOUTH = 0x292                               # dark cave mouth in a rock face
VOID = 0x280
LADDERS = {0x289, 0x28A, 0x296, 0x297}
WARPS = LADDERS | {0x291, 0x292, 0x293, 0x2B0}
EXITS = {0x292, 0x293, 0x2B0}
# squares that stand on whatever ground is around them: on a raised floor they
# count as raised, so its rim and cliff go round them, not round each one
ON_GROUND = LADDERS | {0x291, 0x2B0, BOULDER, *BIG}
HOPS = {q: c for q, c in COLL.items() if c.startswith('HOP_')}
WET = {q for q, c in COLL.items() if c in ('WATER', 'WATERFALL')}
WATER = {q for q, c in COLL.items() if c == 'WATER'}
STUDS = {q for q, c in COLL.items() if c in ('WALL', 'UP_WALL')} - {BOULDER, VOID, *BIG}

# ---- plain squares (scripts that set a metatile, and anything the map pass leaves) ----
RULES = {
    FLOOR: M(0x281),
    0x293: M(0x281),                         # floor at a cave exit (the warp square)
    0x2A5: M(0x281), 0x2A8: M(0x281), 0x2A9: M(0x281), 0x2AC: M(0x281), 0x2AD: M(0x281),   # hop squares
    PLATEAU: M(0x291),
    BOULDER: M(0x282),
    BIG[0]: M(0x29F), BIG[1]: M(0x29F), BIG[2]: M(0x2A7), BIG[3]: M(0x2A7),
    0x291: M(0x284),                         # stairs
    EXIT_MAT: M(0x2C9),
    0x289: M(0x31B), 0x28A: M(0x31B), 0x296: M(0x31B), 0x297: M(0x31B),   # ladders
    0x29B: G(0x12F),                         # waterfall
    0x2B0: M(0x286),                         # pit
}
for _q in STUDS:
    RULES[_q] = M(0x291)

# ---- FireRed pieces ------------------------------------------------------------
# rows of (left side, left rim, centre, right rim, right side)
ROCK = {
    'top': (0x288, 0x289, 0x289, 0x289, 0x28A),
    'mid': (0x290, 0x291, 0x291, 0x291, 0x292),
    'rimbot': (0x290, 0x291, 0x291, 0x291, 0x292),
    'face': (0x298, 0x299, 0x299, 0x299, 0x29A),
}
RAISED = {
    'top': (0x288, 0x2D0, 0x2D1, 0x2D2, 0x28A),
    'mid': (0x290, 0x2D8, 0x2D9, 0x2DA, 0x292),
    'rimbot': (0x290, 0x2E0, 0x2E1, 0x2E2, 0x292),
    'face': (0x298, 0x299, 0x299, 0x299, 0x29A),
}
TABLES = {'r': ROCK, 'p': RAISED}
_COL = {('L', 'side'): 0, ('L', 'rim'): 1, ('L', 'c'): 2, ('R', 'c'): 2, ('R', 'rim'): 3, ('R', 'side'): 4}


def _piece(table, row, side, kind):
    if kind == 'v':                           # rock face turning into a side below this square
        return 0x29C if side == 'L' else 0x29B
    return TABLES[table][row][_COL[(side, kind)]]


def _half(own, other):
    # a side or rim piece is a whole square wide: it fills the other half too
    # unless that half has an edge of its own
    if own != 'c':
        return own
    return other if other in ('side', 'rim') else 'c'


def _block(table, row, lk, rk):
    rows = ('top', 'face') if row == 'thin' else (row, row)
    lh, rh = _half(lk, rk), _half(rk, lk)
    lside = 'L' if lh == lk or lh == 'v' else 'R'
    rside = 'R' if rh == rk or rh == 'v' else 'L'
    tl = (M(_piece(table, rows[0], lside, lh)), 0, 0)
    tr = (M(_piece(table, rows[0], rside, rh)), 1, 0)
    bl = (M(_piece(table, rows[1], lside, lh)), 0, 1)
    br = (M(_piece(table, rows[1], rside, rh)), 1, 1)
    return quads(tl, tr, bl, br)


def _ledge(d):
    """A short rock step on the floor for Crystal's cave ledges, dropping
    towards d (S, W or E): the raised floor's rim, then its rock face."""
    if d == 'S':
        return quads((M(0x2E1), 0, 1), (M(0x2E1), 1, 1), (M(0x299), 0, 1), (M(0x299), 1, 1))
    if d == 'W':
        return quads((M(0x290), 0, 0), (M(0x2D8), 0, 0), (M(0x290), 0, 1), (M(0x2D8), 0, 1))
    return quads((M(0x2DA), 1, 0), (M(0x292), 1, 0), (M(0x2DA), 1, 1), (M(0x292), 1, 1))


def _arch(ctx):
    """A cave mouth: a dark arch in the rock face, opening onto the floor."""
    im = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
    p = im.load()
    half = {3: 2, 4: 4, 5: 5, 6: 5}
    for y in range(3, 16):
        w = half.get(y, 6)
        for x in range(8 - w - 1, 8 + w + 1):
            edge = x in (8 - w - 1, 8 + w) or y == 3
            p[x, y] = (82, 49, 65, 255) if edge else (0, 0, 0, 255)
    return im, None


ART = {}
for _t in 'rp':
    for _row in ('top', 'mid', 'rimbot', 'face', 'thin'):
        for _lk in ('side', 'rim', 'c', 'v'):
            for _rk in ('side', 'rim', 'c', 'v'):
                ART['%s_%s_%s_%s' % (_t, _row, _lk, _rk)] = _block(_t, _row, _lk, _rk)
for _d in 'SWE':
    ART['ledge' + _d] = _ledge(_d)
ART['floor'] = M(0x281)
ART['exitL'] = M(0x2C8)                     # rock edge beside the exit mat
ART['exitR'] = M(0x2CA)
ART['mat'] = M(0x2C9)
for _n in [n for n in ART if n[:2] in ('r_', 'p_')]:
    ART['mouth|' + _n] = flat(ART[_n], _arch)
RULES[MOUTH] = flat(M(0x299), _arch)
for _m in range(1, 256):
    ART['shore%02X' % _m] = shore_rule(_m)
ART['shore00'] = shore_rule(0)


# ---- the map pass ---------------------------------------------------------------
LOW, RAISED_H, ROCK_H = 0, 1, 2
_HOP_STEP = {'HOP_DOWN': (0, 1, 'S'), 'HOP_LEFT': (-1, 0, 'W'), 'HOP_RIGHT': (1, 0, 'E')}
_cache = {}


def _walkable(q):
    c = COLL.get(q, 'WALL')
    return c not in ('WALL', 'UP_WALL')


def analyse(grid):
    """Per square: ('h', height) for rock/raised squares, or a fixed name."""
    key = id(grid)
    hit = _cache.get(key)
    if hit is not None and hit[0] is grid:
        return hit[1]
    H, W = len(grid), len(grid[0])

    def at(x, y):
        return grid[min(max(y, 0), H - 1)][min(max(x, 0), W - 1)]

    # ledge lips: the wall square a hop square jumps over
    lips = {}
    for y in range(H):
        for x in range(W):
            c = COLL.get(grid[y][x])
            if c in _HOP_STEP:
                dx, dy, d = _HOP_STEP[c]
                if 0 <= x + dx < W and 0 <= y + dy < H and grid[y + dy][x + dx] in STUDS:
                    lips[(x + dx, y + dy)] = d
    # light ground that can be walked to is raised floor
    seen = set()
    todo = [(x, y) for y in range(H) for x in range(W)
            if grid[y][x] != PLATEAU and grid[y][x] in COLL and _walkable(grid[y][x])]
    seen.update(todo)
    while todo:
        x, y = todo.pop()
        if grid[y][x] in EXITS:           # a cave mouth or exit at the edge leads off the map, not onto the rock
            continue
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, ny = x + dx, y + dy
            if 0 <= nx < W and 0 <= ny < H and (nx, ny) not in seen and _walkable(grid[ny][nx]) \
                    and (nx, ny) not in lips:
                seen.add((nx, ny))
                todo.append((nx, ny))
    height = [[None] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            q = grid[y][x]
            if q == PLATEAU:
                height[y][x] = RAISED_H if (x, y) in seen else ROCK_H
            elif q not in COLL or q == VOID:
                height[y][x] = ROCK_H        # a neighbouring tileset's square or the black void
    for y in range(H):
        for x in range(W):
            if grid[y][x] in ON_GROUND and any(
                    0 <= x + dx < W and 0 <= y + dy < H and grid[y + dy][x + dx] == PLATEAU
                    and height[y + dy][x + dx] == RAISED_H for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                height[y][x] = RAISED_H
    # studs: the cliff of the raised floor they ring, the edge of the rock, or a ridge
    for y in range(H):
        for x in range(W):
            q = grid[y][x]
            if (q not in STUDS and q not in (EXIT_MAT, MOUTH)) or (x, y) in lips:
                continue
            near = [height[y + dy][x + dx] if 0 <= x + dx < W and 0 <= y + dy < H else ROCK_H
                    for dy in (-1, 0, 1) for dx in (-1, 0, 1) if dx or dy]
            orth = [height[y + dy][x + dx] if 0 <= x + dx < W and 0 <= y + dy < H else ROCK_H
                    for dx, dy in ((0, -1), (-1, 0), (1, 0), (0, 1))]
            if q == MOUTH:                  # an opening in the rock face, wherever it stands
                height[y][x] = -ROCK_H
            elif RAISED_H in near and ROCK_H not in orth:
                height[y][x] = -RAISED_H     # stud of a raised floor (resolved below)
            else:
                height[y][x] = -ROCK_H
    for y in range(H):
        for x in range(W):
            if height[y][x] is not None and height[y][x] < 0:
                height[y][x] = -height[y][x]
    out = {'height': height, 'lips': lips, 'H': H, 'W': W}
    _cache[key] = (grid, out)
    return out


def _h(a, x, y):
    if not (0 <= x < a['W'] and 0 <= y < a['H']):
        return ROCK_H
    return a['height'][y][x] or LOW


def _name(a, grid, x, y):
    q = grid[y][x]
    if (x, y) in a['lips']:
        return 'ledge' + a['lips'][(x, y)]
    if q in WATER:
        return None
    h = a['height'][y][x]
    if not h or q in ON_GROUND:
        return None
    t = 'p' if h == RAISED_H else 'r'

    def op(dx, dy):
        return _h(a, x + dx, y + dy) < h

    n, s = op(0, -1), op(0, 1)
    if q == MOUTH:
        row = 'face'
    elif n and s:
        row = 'thin'
    elif s:
        row = 'face'
    elif n:
        row = 'top'
    elif t == 'p' and op(0, 2) and _h(a, x, y + 1) == h:
        row = 'rimbot'
    else:
        row = 'mid'

    def kind(dx):
        if op(dx, 0):
            return 'side'
        if t == 'p' and _h(a, x + dx, y) == h and op(2 * dx, 0):
            return 'rim'
        if row == 'mid' and op(dx, 1) and not op(0, 1):
            return 'v'
        return 'c'
    lk, rk = kind(-1), kind(1)
    if q == EXIT_MAT:
        return 'mat' if row in ('top', 'thin') else None
    if row == 'top' and t == 'r':
        if 0 <= x + 1 < a['W'] and grid[y][x + 1] == EXIT_MAT:
            return 'exitL'
        if 0 <= x - 1 and grid[y][x - 1] == EXIT_MAT:
            return 'exitR'
    name = '%s_%s_%s_%s' % (t, row, lk, rk)
    return 'mouth|' + name if q == MOUTH else name


def choose(cell):
    a = analyse(cell.grid)
    q = cell.grid[cell.y][cell.x]
    if q in WATER:
        m = shore_mask(cell, WET)
        return 'shore%02X' % m
    return _name(a, cell.grid, cell.x, cell.y)


VARIANTS = {q: (choose, ART) for q in COLL}
