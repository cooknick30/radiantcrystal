"""The Tin Tower's own art, drawn here pixel by pixel (tin_tower.py cuts it
into squares).

No Game Boy Advance game has a pagoda like this one to borrow, so nothing in
this file is copied from another game: the pieces are drawn by the code below,
in the way FireRed draws a building's inside. A wall is a block seen from the
front and a little from above: a pale top with a dark outline, and a front
face where the floor lies south of it. Floors are polished planks, the wall
faces red lacquer with a gold band, the back wall plaster in a timber frame.

inside(K, w, h, pillar) -> one picture of a whole floor
roof(K, w, h)           -> one picture of the roof
pillar(shift)           -> the middle pillar, 32x48, leaning by `shift`
"""
from PIL import Image

# ---- colours ---------------------------------------------------------------
LINE = (48, 40, 48)                                                 # outlines
WOOD = [(248, 224, 144), (236, 200, 112), (212, 168, 84), (168, 124, 60)]     # floor planks, light to dark
RED = [(236, 104, 80), (204, 60, 52), (152, 36, 44), (100, 28, 40)]          # lacquer
GOLD = [(255, 244, 168), (244, 204, 80), (196, 148, 44)]
PLASTER = [(252, 248, 228), (232, 220, 192), (196, 180, 148)]
BOARD = (216, 202, 172)                                             # joints in a wall's top
STONE = [(224, 224, 232), (176, 176, 192), (120, 120, 144), (76, 76, 100)]
DARK = (28, 24, 32)                                                 # down a stairwell
BLACK = (0, 0, 0)
SKY = [(144, 204, 248), (184, 224, 252), (240, 248, 255)]           # sky, cloud shade, cloud
TILE = [(168, 176, 232), (128, 136, 208), (96, 104, 172), (64, 72, 124)]      # roof tiles

WALLISH = ('wall', 'plaque', 'grid', 'screen')
FACE_H = 10            # how much of a square a wall's front face takes
INSET = 3              # a wall one square thin with floor on both sides is this much narrower


def floor_px(x, y, dark=0):
    """Planks half a square deep; their ends meet at alternate places."""
    r = y % 8
    if r == 7:
        c = 2
    elif (x % 32) == (6 if (y // 8) % 2 == 0 else 22):
        c = 2
    elif r == 0:
        c = 0
    else:
        c = 1
    return WOOD[min(3, c + dark)]


def _put(px, x, y, c):
    px[x, y] = c + (255,)


# ---- pieces that stand on one square ----------------------------------------
def _steps_up(px, X, Y):
    """A flight of steps to the floor above: treads between two red strings."""
    for y in range(16):
        for x in range(16):
            if x in (0, 15):
                c = LINE
            elif x in (1, 14):
                c = RED[0] if y < 2 else RED[1]
            elif x in (2, 13):
                c = RED[2]
            else:
                c = (WOOD[0], WOOD[0], WOOD[1], WOOD[3])[y % 4]
            if y == 15 and 2 < x < 13:
                c = WOOD[3]
            _put(px, X + x, Y + y, c)
    for x in range(16):
        _put(px, X + x, Y, LINE)


def _steps_down(px, X, Y):
    """A stairwell: the steps go down into the dark."""
    for y in range(16):
        for x in range(16):
            if x in (0, 15) or y in (0, 15):
                c = LINE
            elif x in (1, 14) or y == 1:
                c = RED[1] if (x in (1, 14)) else RED[2]
            else:
                t = (y - 2) // 3                      # tread 0 (top, lit) .. 4 (deep)
                edge = (y - 2) % 3 == 2
                c = ((WOOD[1], WOOD[2], WOOD[3], RED[3], DARK)[min(t, 4)] if not edge
                     else (WOOD[3], WOOD[3], RED[3], DARK, DARK)[min(t, 4)])
            _put(px, X + x, Y + y, c)


def _lantern(px, X, Y):
    """A stone lantern with a lit window."""
    rows = [
        '......LLLL......',
        '.....L1221L.....',
        '...LLL1222LLL...',
        '..L1111222223L..',
        '.L112222222233L.',
        '.LLLLLLLLLLLLLL.',
        '...L1GgggG3L....',
        '...L1GYYgG3L....',
        '...L1GYYgG3L....',
        '...L1GgggG3L....',
        '..LLLLLLLLLLL...',
        '..L112222233L...',
        '...LL12223LL....',
        '....L12223L.....',
        '..LL1122233LL...',
        '..LLLLLLLLLLL...',
    ]
    rows = [r[:12] + r[12:] for r in rows]
    key = {'L': LINE, '1': STONE[0], '2': STONE[1], '3': STONE[2], 'G': STONE[3], 'g': GOLD[1], 'Y': GOLD[0]}
    for y, r in enumerate(rows):
        r = (r + '.' * 16)[:16]
        for x, ch in enumerate(r):
            if ch != '.':
                _put(px, X + x, Y + y, key[ch])
    for x in range(3, 13):          # its shadow on the floor
        pass


def _medallion(px, X, Y):
    """The warp square: a gold ring set in the floor round a red seal."""
    for y in range(16):
        for x in range(16):
            dx, dy = x - 7.5, y - 7.5
            d = (dx * dx + dy * dy) ** 0.5
            if d > 7.6:
                continue
            if d > 6.6:
                c = LINE
            elif d > 4.9:
                c = GOLD[0] if dx + dy < -3 else GOLD[2] if dx + dy > 4 else GOLD[1]
            elif d > 4.0:
                c = RED[3]
            elif d > 1.6:
                c = RED[0] if dx + dy < -2 else RED[1]
            else:
                c = GOLD[1] if d > 0.8 else GOLD[0]
            _put(px, X + x, Y + y, c)


def _mat(px, X, Y, wide):
    """The way out: a red mat with a gold hem, `wide` squares across."""
    w = wide * 16
    for y in range(2, 16):
        for x in range(1, w - 1):
            edge = x in (1, w - 2) or y == 2
            if edge:
                c = LINE
            elif x in (2, 3, w - 3, w - 4) or y in (3, 4):
                c = GOLD[1] if (x + y) % 4 else GOLD[2]
            elif x in (4, w - 5) or y == 5:
                c = RED[2]
            else:
                c = RED[1] if (x // 2 + y // 2) % 2 else RED[0]
            _put(px, X + x, Y + y, c)


def _ledge(px, X, Y, way):
    """A step down: the lip of the higher floor and its shadow."""
    for j in range(16):
        for i, c in enumerate((WOOD[0], WOOD[2], WOOD[3], WOOD[3], LINE)):
            x, y = {'s': (j, 11 + i), 'e': (11 + i, j), 'w': (4 - i, j)}[way]
            _put(px, X + x, Y + y, c)


def pillar(shift=(0, 0)):
    """The middle pillar (32x48, see-through round it): a red shaft with gold
    bands on a stone foot. `shift` leans the shaft sideways (the sway): how
    far its upper and its lower half stand off, in pixels."""
    im = Image.new('RGBA', (32, 48), (0, 0, 0, 0))
    px = im.load()
    for y in range(0, 42):
        x0 = 3 + shift[0 if y < 20 else 1]          # the shaft's outline columns
        x1 = x0 + 25
        for x in range(x0, x1 + 1):
            t = (x - x0) / (x1 - x0)
            if x in (x0, x1) or y == 0:
                c = LINE
            elif y in (4, 5, 34, 35) or y in (6, 33):
                band = y in (6, 33)
                c = RED[3] if band else (GOLD[0] if t < 0.3 else GOLD[1] if t < 0.75 else GOLD[2])
            else:
                # (the lower half is shaded a little wider, so that no tile of it is a
                # tile of the upper half: the two lean by different amounts)
                e = (0.1, 0.3, 0.7, 0.9) if y < 20 else (0.14, 0.34, 0.66, 0.86)
                c = RED[2] if t < e[0] else RED[0] if t < e[1] else RED[1] if t < e[2] else RED[2] if t < e[3] else RED[3]
            _put(px, x, y, c)
    for y in range(40, 48):                         # the foot does not move
        for x in range(1, 31):
            if y in (40, 47) or x in (1, 30):
                c = LINE
            elif y == 41:
                c = STONE[0]
            elif y < 45:
                c = STONE[1] if x < 23 else STONE[2]
            else:
                c = STONE[2] if x < 23 else STONE[3]
            _put(px, x, y, c)
    return im


# ---- a whole floor -----------------------------------------------------------
def inside(K, w, h, pillar_at=()):
    """K: {(x, y): kind} (tin_tower.plan's kinds). pillar_at: the squares the
    pillar stands on (drawn as floor here; tin_tower lays the pillar over)."""
    W, H = w * 16, h * 16
    pillar_at = set(pillar_at)

    def k(x, y):
        if not (0 <= x < w and 0 <= y < h):
            return 'void'
        if (x, y) in pillar_at:
            return 'floor'
        return K[(x, y)]

    def solid(x, y):
        return k(x, y) in WALLISH

    def open_(x, y):                # floor a wall can show its face or its narrow side to
        return not solid(x, y) and k(x, y) != 'void'

    TOP, FACE = {}, {}              # pixel -> True / row within the face
    for y in range(h):
        for x in range(w):
            if not solid(x, y):
                continue
            a = INSET if open_(x - 1, y) and open_(x + 1, y) else 0
            # the narrow part of a thin wall runs on under a wall that crosses it
            fh = 0
            if open_(x, y + 1):
                fh = 16 if k(x, y - 1) == 'void' else FACE_H
            for py in range(16):
                for qx in range(a, 16 - a):
                    p = (x * 16 + qx, y * 16 + py)
                    if py >= 16 - fh:
                        FACE[p] = (py - (16 - fh), fh, k(x, y))
                    else:
                        TOP[p] = True

    im = Image.new('RGBA', (W, H), BLACK + (255,))
    px = im.load()

    def body(p):
        return p in TOP or p in FACE

    for y in range(H):
        for x in range(W):
            sq = k(x // 16, y // 16)
            p = (x, y)
            if p in TOP:
                out = [d for d in ((0, -1), (-1, 0), (1, 0), (0, 1)) if not body((x + d[0], y + d[1]))]
                if out:
                    c = LINE
                else:
                    near = [d for d in ((0, -1), (-1, 0), (1, 0), (0, 1), (-1, -1), (1, -1), (-1, 1), (1, 1))
                            if not body((x + 2 * d[0], y + 2 * d[1])) or not body((x + d[0], y + d[1]))]
                    if any(d in near for d in ((0, -1), (-1, 0), (-1, -1))):
                        c = PLASTER[0]
                    elif near:
                        c = PLASTER[2]
                    elif (x, y + 1) in FACE:
                        c = PLASTER[2]
                    else:               # boards, a square wide
                        c = BOARD if x % 16 == 0 else PLASTER[1]
                _put(px, x, y, c)
            elif p in FACE:
                fy, fh, kind = FACE[p]
                side = not body((x - 1, y)) or not body((x + 1, y)) or (x - 1, y) in TOP or (x + 1, y) in TOP
                if fh == 16:        # the back wall: plaster in a timber frame
                    qx = x % 16
                    if fy == 0 or fy == 15 or side:
                        c = LINE
                    elif fy in (1, 2):
                        c = RED[0] if fy == 1 else RED[1]
                    elif fy == 3:
                        c = RED[3]
                    elif fy in (12, 13):
                        c = GOLD[1] if fy == 12 else GOLD[2]
                    elif fy == 14:
                        c = RED[2]
                    elif qx in (0, 15):
                        c = RED[2]
                    elif qx in (1, 14):
                        c = RED[1]
                    elif fy == 4:
                        c = PLASTER[2]
                    else:
                        c = PLASTER[0] if qx < 9 else PLASTER[1]
                    if kind == 'plaque' and 5 <= fy <= 10 and 4 <= qx <= 11:      # a gold plate
                        edge = fy in (5, 10) or qx in (4, 11)
                        c = LINE if edge else GOLD[0] if fy == 6 else GOLD[1] if (qx + fy) % 3 else GOLD[2]
                else:
                    if fy == fh - 1 or side:
                        c = LINE
                    elif fy == 0:
                        c = RED[3]
                    elif fy == 1:
                        c = RED[0]
                    elif fy == fh - 3:
                        c = GOLD[1]
                    elif fy == fh - 2:
                        c = GOLD[2]
                    elif x % 8 == 7:
                        c = RED[2]
                    else:
                        c = RED[1]
                _put(px, x, y, c)
            elif sq == 'void':
                _put(px, x, y, BLACK)
            else:
                # floor; darker just under a wall's face
                dark = 1 if ((x, y - 1) in FACE or (x, y - 2) in FACE) else 0
                _put(px, x, y, floor_px(x, y, dark))
    for y in range(h):
        for x in range(w):
            c = k(x, y)
            X, Y = x * 16, y * 16
            if c == 'up':
                _steps_up(px, X, Y)
            elif c in ('down', 'pit_ladder'):
                _steps_down(px, X, Y)
            elif c == 'statue':
                _lantern(px, X, Y)
            elif c == 'panel':
                _medallion(px, X, Y)
            elif c == 'mat' and k(x - 1, y) != 'mat':
                n = 1
                while k(x + n, y) == 'mat':
                    n += 1
                _mat(px, X, Y, n)
            elif c in ('ledge_s', 'ledge_e', 'ledge_w'):
                _ledge(px, X, Y, c[-1])
    return im


# ---- the roof ----------------------------------------------------------------
def _cloud(px, cx, cy, W, H, n=3):
    for i in range(n):
        ox, r = cx + i * 9 - (n - 1) * 4, 6 + (i % 2) * 2
        for y in range(-r, r + 1):
            for x in range(-r * 2, r * 2 + 1):
                if (x / 2.0) ** 2 + y * y <= r * r and 0 <= ox + x < W and 0 <= cy + y < H:
                    if px[ox + x, cy + y][:3] in (SKY[0], SKY[1], SKY[2]):
                        _put(px, ox + x, cy + y, SKY[1] if y > r - 3 else SKY[2])


def roof(K, w, h):
    """K: {(x, y): 'sky' | 'left' | 'right' | 'ridge' | 'cap' | 'deck' | 'down'}.
    The roof falls away west and east of a ridge; a railed deck lies along the
    ridge, with the way down at its south end."""
    W, H = w * 16, h * 16
    im = Image.new('RGBA', (W, H), SKY[0] + (255,))
    px = im.load()
    xs = [x for (x, y), c in K.items() if c != 'sky']
    ys = [y for (x, y), c in K.items() if c != 'sky']
    rx0, rx1, ry0, ry1 = min(xs) * 16, max(xs) * 16 + 15, min(ys) * 16, max(ys) * 16 + 15
    deck = [s for s, c in K.items() if c in ('deck', 'down')]
    dx0, dx1 = min(x for x, _ in deck) * 16, max(x for x, _ in deck) * 16 + 15
    dy0, dy1 = min(y for _, y in deck) * 16, max(y for _, y in deck) * 16 + 15
    mid = (dx0 + dx1 + 1) // 2
    # clouds drifting below, beside the roof
    for cx, cy in ((12, 40), (20, 150), (10, 250), (rx1 + 34, 20), (rx1 + 44, 110), (rx1 + 30, 200), (rx1 + 50, 270)):
        _cloud(px, cx, cy, W, H)
    for y in range(ry0, ry1 + 1):
        for x in range(rx0, rx1 + 1):
            left = x < mid
            d = (x - rx0) if left else (rx1 - x)          # from the eave
            e = min(y - ry0, ry1 - y)
            sh = 0 if left else 1                         # the east side lies in shade
            if d == 0 or e == 0:
                c = LINE
            elif d in (1, 2) or e in (1, 2):
                c = GOLD[1] if (d == 1 or e == 1) else GOLD[2]
            elif d == 3 or e == 3:
                c = TILE[3]
            else:
                course = (x - (rx0 if left else mid)) % 8     # tiles lie in courses along the ridge
                lap = (y + (4 if ((x - (rx0 if left else mid)) // 8) % 2 else 0)) % 8
                if course == (7 if left else 0):
                    c = TILE[2 + sh]
                elif course == (0 if left else 1):
                    c = TILE[0 + sh]
                elif lap == 7:
                    c = TILE[2 + sh]
                else:
                    c = TILE[1 + sh]
            _put(px, x, y, c)
    # the ridge: a row of gold caps between red boards
    for y in range(ry0 + 1, ry1):
        for x in range(mid - 8, mid + 8):
            i = x - (mid - 8)
            if i in (0, 15):
                c = LINE
            elif i in (1, 14):
                c = RED[1]
            elif i in (2, 13):
                c = RED[3]
            elif (y - ry0) % 8 == 0:
                c = GOLD[2]
            else:
                c = GOLD[0] if i < 6 else GOLD[1] if i < 11 else GOLD[2]
            _put(px, x, y, c)
    # the deck: planks inside a red rail, a little wider than the two squares walked on
    ex0, ex1, ey0, ey1 = dx0 - 5, dx1 + 5, dy0 - 5, dy1 + 5
    for y in range(ey0, ey1 + 3):
        for x in range(ex0, ex1 + 3):
            if y > ey1 or x > ex1:                        # its shadow on the tiles
                if x >= ex0 + 2 and y >= ey0 + 2:
                    _put(px, x, y, TILE[3])
                continue
            m = min(x - ex0, ex1 - x, y - ey0, ey1 - y)
            if m in (0, 4):
                c = LINE
            elif m == 1:
                c = RED[0]
            elif m == 2:
                c = RED[1]
            elif m == 3:
                c = RED[2]
            else:
                c = floor_px(x - dx0, y - dy0, 1 if m == 5 and (y - ey0 == 5) else 0)
            _put(px, x, y, c)
    # gold posts on the rail's corners and along it
    posts = [(ex0, ey0), (ex1 - 4, ey0), (ex0, ey1 - 4), (ex1 - 4, ey1 - 4)]
    for y in range(ey0 + 32, ey1 - 20, 32):
        posts += [(ex0, y), (ex1 - 4, y)]
    for X, Y in posts:
        for y in range(5):
            for x in range(5):
                edge = x in (0, 4) or y in (0, 4)
                _put(px, X + x, Y + y, LINE if edge else GOLD[0] if (x, y) == (1, 1) else GOLD[1] if x + y < 5 else GOLD[2])
    # an ornament where each ridge meets the deck
    for cy in (ey0 - 9, ey1 + 10):
        for y in range(-7, 8):
            for x in range(-7, 8):
                d = (x * x + y * y) ** 0.5
                if d <= 7.3:
                    c = LINE if d > 6.2 else GOLD[0] if x + y < -3 else GOLD[2] if x + y > 5 else GOLD[1]
                    if d < 2.5:
                        c = RED[0] if x + y < 0 else RED[1]
                    _put(px, mid + x, cy + y, c)
    for (x, y), c in K.items():
        if c == 'down':
            _steps_down(px, x * 16, y * 16)
    return im
