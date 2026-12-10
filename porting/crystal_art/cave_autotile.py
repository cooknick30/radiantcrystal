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

A spec that names its edge squares (`drops`: which way the ground falls away
from each, see CaveTiler.edges) is drawn from those instead of from three
fixed heights: the cave tileset does, so a plateau standing on a plateau and
a cave whose floor is light ground come out with their own cliffs and walls.

Only art changes: collision comes from Crystal, untouched.
"""
from PIL import Image

from art import flat, quads, shore_mask, shore_rule

LOW, RAISED_H, ROCK_H = 0, 1, 2
_DIR = {'N': (0, -1), 'S': (0, 1), 'W': (-1, 0), 'E': (1, 0)}
_BACK = {'N': 'S', 'S': 'N', 'W': 'E', 'E': 'W'}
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
        if d == 'SE':                         # where a step down meets a step to the right
            return quads((M(0x2E2), 1, 1), (M(0x292), 1, 1), (M(0x299), 1, 1), (M(0x29A), 1, 1))
        if d == 'SW':
            return quads((M(0x290), 0, 1), (M(0x2E0), 0, 1), (M(0x298), 0, 1), (M(0x299), 0, 1))
        return quads((M(0x2DA), 1, 0), (M(0x292), 1, 0), (M(0x2DA), 1, 1), (M(0x292), 1, 1))

    art = {}
    for t in 'rp':
        for row in ('top', 'mid', 'rimbot', 'face', 'thin'):
            for lk in ('side', 'rim', 'c', 'v'):
                for rk in ('side', 'rim', 'c', 'v'):
                    art['%s_%s_%s_%s' % (t, row, lk, rk)] = block(t, row, lk, rk)
    for d in ('S', 'W', 'E', 'SE', 'SW'):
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
                 mouth=None, void=None, studs=None, drops=None, mass=()):
        self.coll = coll
        # drops: which way the ground falls away from each edge square (see edges());
        # mass: rock squares that stack into one wall (no drop from one onto the next)
        self.drops = drops
        self.mass = set(mass)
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
        if self.drops is not None:
            out = self.edges(grid)
            self._cache[key] = (grid, out)
            return out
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

    # ---- caves drawn from their edge squares (drops given) ---------------------------
    # Crystal's edge squares say which way the ground falls: a plateau's top
    # rim (north lower), its stud column on the left (west lower), the dark
    # side on the right (east lower), the rock face along its front (south
    # lower). A plateau can stand on another plateau, and a floor can be light
    # ground as well as dark, so what a square is drawn with does not give its
    # height. Each square is drawn from the drops of the edge squares instead:
    # an edge square shows its side or face where it drops, floor beside it gets
    # a rim, and rock with no edge of its own stands above the ground beside it.
    # No height is carried across the map, so terraces that do not add up in
    # Crystal's own map (Silver Cave) cannot leave a seam.

    def _lips(self, grid):
        H, W = len(grid), len(grid[0])
        lips = {}
        for y in range(H):
            for x in range(W):
                c = self.coll.get(grid[y][x])
                if c in _HOP_STEP:
                    dx, dy, d = _HOP_STEP[c]
                    if 0 <= x + dx < W and 0 <= y + dy < H and grid[y + dy][x + dx] in self.studs:
                        lips[(x + dx, y + dy)] = d
        # a corner hop (down and to one side) has a lip below, beside and at the corner
        for y in range(H):
            for x in range(W):
                sx = {'HOP_DOWN_RIGHT': 1, 'HOP_DOWN_LEFT': -1}.get(self.coll.get(grid[y][x]))
                if sx:
                    for dx, dy, d in ((sx, 0, 'E' if sx > 0 else 'W'), (0, 1, 'S'),
                                      (sx, 1, 'SE' if sx > 0 else 'SW')):
                        if 0 <= x + dx < W and y + dy < H and grid[y + dy][x + dx] in self.studs:
                            lips.setdefault((x + dx, y + dy), d)
        return lips

    def edges(self, grid):
        coll = self.coll
        H, W = len(grid), len(grid[0])
        lips = self._lips(grid)

        def inside(x, y):
            return 0 <= x < W and 0 <= y < H

        def raw(x, y):
            return () if (x, y) in lips else self.drops.get(grid[y][x], ())

        # a drop counts unless it points off the map or onto more of the same wall
        drop = {}
        for y in range(H):
            for x in range(W):
                for d in raw(x, y):
                    dx, dy = _DIR[d]
                    nx, ny = x + dx, y + dy
                    if not inside(nx, ny):
                        continue
                    if grid[ny][nx] in self.mass and _BACK[d] not in raw(nx, ny):
                        continue
                    drop[(x, y, dx, dy)] = True

        # ground that can be walked to (a rim square cannot be crossed on its north side)
        def walk(q):
            return q in coll and coll[q] != 'WALL'

        seen = set()
        todo = [(x, y) for y in range(H) for x in range(W)
                if grid[y][x] not in self.light and grid[y][x] in coll and self.walkable(grid[y][x])]
        seen.update(todo)
        while todo:
            x, y = todo.pop()
            if grid[y][x] in self.exits:
                continue
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nx, ny = x + dx, y + dy
                if not inside(nx, ny) or (nx, ny) in seen or not walk(grid[ny][nx]) or (nx, ny) in lips:
                    continue
                if dy == -1 and coll[grid[y][x]] == 'UP_WALL' or dy == 1 and coll[grid[ny][nx]] == 'UP_WALL':
                    continue
                seen.add((nx, ny))
                todo.append((nx, ny))
        return {'drop': drop, 'seen': seen, 'lips': lips, 'H': H, 'W': W}

    def _rock(self, a, grid, x, y):
        """Solid rock with no edge of its own: it stands above the floor beside it."""
        q = grid[y][x]
        return (x, y) not in a['seen'] and q not in self.on_ground and q not in self.wet \
            and (x, y) not in a['lips'] and not any((x, y, dx, dy) in a['drop'] for dx, dy in _DIR.values())

    def _low(self, a, grid, x, y, dx, dy):
        """Is the square at (dx, dy) from (x, y) lower than it?"""
        nx, ny = x + dx, y + dy
        if not (0 <= nx < a['W'] and 0 <= ny < a['H']):
            return False
        q, nq = grid[y][x], grid[ny][nx]
        if nq in self.wet:
            # floor that runs into a pool stays floor (the pool draws its own bank);
            # rock beside water shows its side or face
            return q not in self.wet and (x, y) not in a['seen']
        if q in self.wet:
            return False
        if (x, y, dx, dy) in a['drop']:
            return True
        # otherwise only plain rock stands above its neighbour: the ground beside it
        return nq != self.mouth and ((nx, ny) in a['seen'] or nq in self.on_ground or (nx, ny) in a['lips']) \
            and self._rock(a, grid, x, y)

    def _name_edges(self, a, grid, x, y):
        q = grid[y][x]
        if (x, y) in a['lips']:
            return 'ledge' + a['lips'][(x, y)]
        if q in self.water or q in self.on_ground:
            return None
        if q != self.mouth and q in self.coll and self.walkable(q) and q not in self.light:
            return None                         # dark floor, hop squares, the way out
        t = 'p' if (x, y) in a['seen'] and q != self.mouth else 'r'

        def low(dx, dy):
            return self._low(a, grid, x, y, dx, dy)

        def rim(dx, dy):
            # the next square is this floor's edge: it is no lower, and falls away beyond
            nx, ny = x + dx, y + dy
            if t != 'p' or not (0 <= nx < a['W'] and 0 <= ny < a['H']) or grid[ny][nx] in self.wet:
                return False
            return not low(dx, dy) and self._low(a, grid, nx, ny, dx, dy) \
                and not self._low(a, grid, nx, ny, -dx, -dy)

        n, s = low(0, -1), low(0, 1)
        if q == self.mouth:
            row = 'face'
        elif n and s:
            row = 'thin'
        elif s:
            row = 'face'
        elif n:
            row = 'top'
        elif rim(0, 1):
            row = 'rimbot'
        else:
            row = 'mid'

        def kind(dx):
            if low(dx, 0):
                return 'side'
            if rim(dx, 0):
                return 'rim'
            # nothing lower beside or below, but the square beside drops to the south or
            # the square below drops to that side: the corner where a face meets a side
            # (a neighbour that stands above this square does not count)
            if row == 'mid' and 0 <= x + dx < a['W'] and y + 1 < a['H'] and (
                    self._low(a, grid, x + dx, y, 0, 1) and not self._low(a, grid, x + dx, y, -dx, 0)
                    or self._low(a, grid, x, y + 1, dx, 0) and not self._low(a, grid, x, y + 1, 0, -1)):
                return 'v'
            return 'c'
        lk, rk = kind(-1), kind(1)
        if q == self.exit_mat:
            return 'mat' if row in ('top', 'thin') else None
        if row == 'top' and t == 'r':
            if x + 1 < a['W'] and grid[y][x + 1] == self.exit_mat:
                return 'exitL'
            if 0 <= x - 1 and grid[y][x - 1] == self.exit_mat:
                return 'exitR'
        name = '%s_%s_%s_%s' % (t, row, lk, rk)
        return 'mouth|' + name if q == self.mouth else name

    def name(self, a, grid, x, y):
        if 'drop' in a:
            return self._name_edges(a, grid, x, y)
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
