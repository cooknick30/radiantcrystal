"""FireRed-style cave autotiling shared by the cave specs (cave.py, ice_path.py).

Crystal draws its caves square by square: rock studs in one-square chains,
light ground that is either walkable floor or the solid rock that fills the
map. FireRed draws rock as 3x3 pieces with height (rounded top edge, flat
top, a face where it drops to the floor) and raised floor with a rim and a
cliff. CaveTiler works out over the whole map what every square is part of
and names the FireRed piece for it:

- squares in `light` that can be walked to (from the other walkable squares)
  are floor (`raised`: raised floor, as the cave's light plateau; otherwise
  the plain floor) and the rest are ROCK;
- a wall stud belongs to the raised floor it rings (its cliff) or the rock;
- rock and raised floor are drawn from the FireRed sheet's 3x3 pieces, each
  square picked from what is lower around it;
- ledges get a short rock step, water gets FireRed's pond rims, the exit mat
  sits in a gap of the rock, a cave mouth is an arch in the rock face.

Only art changes: collision comes from Crystal, untouched.
"""
from PIL import Image

from art import flat, quads, shore_mask, shore_rule

LOW, RAISED_H, ROCK_H = 0, 1, 2
_HOP_STEP = {'HOP_DOWN': (0, 1, 'S'), 'HOP_LEFT': (-1, 0, 'W'), 'HOP_RIGHT': (1, 0, 'E')}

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


def arch(ctx):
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


def pieces(M):
    """Every named piece, drawn with M (a FireRed cave sheet's square n)."""
    def block(table, row, lk, rk):
        rows = ('top', 'face') if row == 'thin' else (row, row)
        lh, rh = _half(lk, rk), _half(rk, lk)
        lside = 'L' if lh == lk or lh == 'v' else 'R'
        rside = 'R' if rh == rk or rh == 'v' else 'L'
        return quads((M(_piece(table, rows[0], lside, lh)), 0, 0),
                     (M(_piece(table, rows[0], rside, rh)), 1, 0),
                     (M(_piece(table, rows[1], lside, lh)), 0, 1),
                     (M(_piece(table, rows[1], rside, rh)), 1, 1))

    def ledge(d):
        """A short rock step on the floor for Crystal's cave ledges, dropping
        towards d (S, W or E): the raised floor's rim, then its rock face."""
        if d == 'S':
            return quads((M(0x2E1), 0, 1), (M(0x2E1), 1, 1), (M(0x299), 0, 1), (M(0x299), 1, 1))
        if d == 'W':
            return quads((M(0x290), 0, 0), (M(0x2D8), 0, 0), (M(0x290), 0, 1), (M(0x2D8), 0, 1))
        return quads((M(0x2DA), 1, 0), (M(0x292), 1, 0), (M(0x2DA), 1, 1), (M(0x292), 1, 1))

    art = {}
    for t in 'rp':
        for row in ('top', 'mid', 'rimbot', 'face', 'thin'):
            for lk in ('side', 'rim', 'c', 'v'):
                for rk in ('side', 'rim', 'c', 'v'):
                    art['%s_%s_%s_%s' % (t, row, lk, rk)] = block(t, row, lk, rk)
    for d in 'SWE':
        art['ledge' + d] = ledge(d)
    art['floor'] = M(0x281)
    art['exitL'] = M(0x2C8)                   # rock edge beside the exit mat
    art['exitR'] = M(0x2CA)
    art['mat'] = M(0x2C9)
    for n in [n for n in art if n[:2] in ('r_', 'p_')]:
        art['mouth|' + n] = flat(art[n], arch)
    for m in range(256):
        art['shore%02X' % m] = shore_rule(m)
    return art


class CaveTiler:
    """coll: Crystal collision of each quadrant this tiler draws.
    light: walkable quadrants that are rock unless they can be walked to;
    raised: walked-to light ground is raised floor (else plain floor).
    exits: walkable squares that lead off the map, not onto what is next to them.
    on_ground: squares that stand on the ground around them (ladders, boulders).
    exit_mat, mouth, void: the exit mat in the rock, a cave mouth, black void."""

    def __init__(self, M, coll, light, raised=True, exits=(), on_ground=(), exit_mat=None,
                 mouth=None, void=None, studs=None):
        self.coll = coll
        self.light = set(light)
        self.raised = raised
        self.exits = set(exits)
        self.on_ground = set(on_ground)
        self.exit_mat, self.mouth, self.void = exit_mat, mouth, void
        self.wet = {q for q, c in coll.items() if c in ('WATER', 'WATERFALL')}
        self.water = {q for q, c in coll.items() if c == 'WATER'}
        if studs is None:
            studs = {q for q, c in coll.items() if c in ('WALL', 'UP_WALL')} - {void}
        self.studs = set(studs)
        self.art = pieces(M)
        self._cache = {}

    def walkable(self, q):
        return self.coll.get(q, 'WALL') not in ('WALL', 'UP_WALL')

    def analyse(self, grid):
        """Per square: its height (None for low ground), and the ledge lips."""
        key = id(grid)
        hit = self._cache.get(key)
        if hit is not None and hit[0] is grid:
            return hit[1]
        coll, light = self.coll, self.light
        H, W = len(grid), len(grid[0])
        # ledge lips: the wall square a hop square jumps over
        lips = {}
        for y in range(H):
            for x in range(W):
                c = coll.get(grid[y][x])
                if c in _HOP_STEP:
                    dx, dy, d = _HOP_STEP[c]
                    if 0 <= x + dx < W and 0 <= y + dy < H and grid[y + dy][x + dx] in self.studs:
                        lips[(x + dx, y + dy)] = d
        # light ground that can be walked to is floor
        seen = set()
        todo = [(x, y) for y in range(H) for x in range(W)
                if grid[y][x] not in light and grid[y][x] in coll and self.walkable(grid[y][x])]
        seen.update(todo)
        while todo:
            x, y = todo.pop()
            if grid[y][x] in self.exits:      # leads off the map, not onto the rock next to it
                continue
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nx, ny = x + dx, y + dy
                if 0 <= nx < W and 0 <= ny < H and (nx, ny) not in seen and self.walkable(grid[ny][nx]) \
                        and (nx, ny) not in lips:
                    seen.add((nx, ny))
                    todo.append((nx, ny))
        reached = RAISED_H if self.raised else None
        height = [[None] * W for _ in range(H)]
        for y in range(H):
            for x in range(W):
                q = grid[y][x]
                if q in light:
                    height[y][x] = reached if (x, y) in seen else ROCK_H
                elif q not in coll or q == self.void:
                    height[y][x] = ROCK_H        # a neighbouring tileset's square or the black void
        if self.raised:
            for y in range(H):
                for x in range(W):
                    if grid[y][x] in self.on_ground and any(
                            0 <= x + dx < W and 0 <= y + dy < H and grid[y + dy][x + dx] in light
                            and height[y + dy][x + dx] == RAISED_H
                            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                        height[y][x] = RAISED_H
        # studs: the cliff of the raised floor they ring, or the edge of the rock
        for y in range(H):
            for x in range(W):
                q = grid[y][x]
                if (q not in self.studs and q not in (self.exit_mat, self.mouth)) or (x, y) in lips:
                    continue
                near = [height[y + dy][x + dx] if 0 <= x + dx < W and 0 <= y + dy < H else ROCK_H
                        for dy in (-1, 0, 1) for dx in (-1, 0, 1) if dx or dy]
                orth = [height[y + dy][x + dx] if 0 <= x + dx < W and 0 <= y + dy < H else ROCK_H
                        for dx, dy in ((0, -1), (-1, 0), (1, 0), (0, 1))]
                if q == self.mouth:             # an opening in the rock face, wherever it stands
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
        self._cache[key] = (grid, out)
        return out

    @staticmethod
    def _h(a, x, y):
        if not (0 <= x < a['W'] and 0 <= y < a['H']):
            return ROCK_H
        return a['height'][y][x] or LOW

    def name(self, a, grid, x, y):
        q = grid[y][x]
        if (x, y) in a['lips']:
            return 'ledge' + a['lips'][(x, y)]
        if q in self.water:
            return None
        h = a['height'][y][x]
        if not h or q in self.on_ground:
            return None
        t = 'p' if h == RAISED_H else 'r'
        _h = self._h

        def op(dx, dy):
            return _h(a, x + dx, y + dy) < h

        n, s = op(0, -1), op(0, 1)
        if q == self.mouth:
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
        if q == self.exit_mat:
            return 'mat' if row in ('top', 'thin') else None
        if row == 'top' and t == 'r':
            if 0 <= x + 1 < a['W'] and grid[y][x + 1] == self.exit_mat:
                return 'exitL'
            if 0 <= x - 1 and grid[y][x - 1] == self.exit_mat:
                return 'exitR'
        name = '%s_%s_%s_%s' % (t, row, lk, rk)
        return 'mouth|' + name if q == self.mouth else name

    def choose(self, cell):
        q = cell.grid[cell.y][cell.x]
        if q in self.water:
            return 'shore%02X' % shore_mask(cell, self.wet)
        return self.name(self.analyse(cell.grid), cell.grid, cell.x, cell.y)

    def variants(self):
        return {q: (self.choose, self.art) for q in self.coll}
