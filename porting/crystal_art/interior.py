"""Small pixel tools for the interior specs (Pokémon Centers, Marts, houses).

FireRed's rooms have two-square back walls and wing counters that Crystal's
one-square-shorter rooms have no room for, so a few FireRed pieces need small
edits: floor shading taken off, a counter end capped, a wall colour swapped.
Each helper wraps a rule (see art.py) and returns a rule.
"""


def _layers(rule, ctx):
    b, t = rule(ctx)
    return b.convert('RGBA').copy(), (t.convert('RGBA').copy() if t is not None else None)


def floor_from(rule, floor, colors, rows=range(16)):
    """rule with every pixel in `colors` (FireRed's shaded floor) replaced by
    the pixel of `floor` at the same spot, on the given rows only."""
    colors = set(colors)

    def f(ctx):
        b, t = _layers(rule, ctx)
        fb, _ = _layers(floor, ctx)
        p, q = b.load(), fb.load()
        for y in rows:
            for x in range(16):
                if p[x, y][:3] in colors:
                    p[x, y] = q[x, y]
        return b, t
    return f


def floor_under(rule, floor, colors):
    """rule with the floor round its furniture redrawn as `floor`: every pixel
    in `colors` (FireRed's floor shaded by a back wall) that reaches the
    square's edge through pixels of those colours. The same greys inside the
    furniture's outline stay."""
    colors = set(colors)

    def f(ctx):
        b, t = _layers(rule, ctx)
        fb, _ = _layers(floor, ctx)
        p, q = b.load(), fb.load()
        todo = [(x, y) for x in range(16) for y in range(16) if x in (0, 15) or y in (0, 15)]
        seen = set()
        while todo:
            x, y = todo.pop()
            if (x, y) in seen or not (0 <= x < 16 and 0 <= y < 16) or p[x, y][:3] not in colors:
                continue
            seen.add((x, y))
            todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
        for x, y in seen:
            p[x, y] = q[x, y]
        return b, t
    return f


def floor_beside(rule, floor, colors, outline):
    """rule with `floor` drawn wherever a pixel in `colors` lies outside the
    object's outline on its row (left of the first or right of the last pixel
    in `outline`; anywhere on a row with no outline): floor lines of the room
    the object was drawn for, which share their colours with the object."""
    colors, outline = set(colors), set(outline)

    def f(ctx):
        b, t = _layers(rule, ctx)
        fb, _ = _layers(floor, ctx)
        p, q = b.load(), fb.load()
        for y in range(16):
            xs = [x for x in range(16) if p[x, y][:3] in outline]
            for x in range(16):
                if p[x, y][:3] in colors and (not xs or x < xs[0] or x > xs[-1]):
                    p[x, y] = q[x, y]
        return b, t
    return f


def rows_from(rule, other, rows):
    """rule with the given pixel rows copied from other (bottom layers)."""
    def f(ctx):
        b, t = _layers(rule, ctx)
        ob, _ = _layers(other, ctx)
        for y in rows:
            b.paste(ob.crop((0, y, 16, y + 1)), (0, y))
            if t is not None:
                t.paste((0, 0, 0, 0), (0, y, 16, y + 1))
        return b, t
    return f


def paint(rule, pixels):
    """Set single pixels: pixels is {(x, y): (r, g, b)} on the bottom layer."""
    def f(ctx):
        b, t = _layers(rule, ctx)
        p = b.load()
        for (x, y), c in pixels.items():
            p[x, y] = tuple(c) + (255,)
            if t is not None:
                t.load()[x, y] = (0, 0, 0, 0)
        return b, t
    return f


def replace(rule, mapping, rows=range(16)):
    """Swap exact colours {(r,g,b): (r,g,b)} on the given rows of both layers."""
    def f(ctx):
        out = []
        for im in _layers(rule, ctx):
            if im is not None:
                p = im.load()
                for y in rows:
                    for x in range(16):
                        c = p[x, y]
                        if c[3] and c[:3] in mapping:
                            p[x, y] = tuple(mapping[c[:3]]) + (c[3],)
            out.append(im)
        return tuple(out)
    return f


def uncap(variants, quads_names, make):
    """After art.ceiling(): squares whose art already carries FireRed's
    moulding get it without the extra cap. quads_names: [(crystal quad,
    variant name, art id)]."""
    for q, name, a in quads_names:
        variants[q][1][name + '|ceil'] = make(a)


def fit_rows(box, at_y):
    """The rows of box (x0, y0, x1, y1) that object_on_wall keeps so the cut
    fits between row at_y and the square's bottom (its top and bottom rows
    kept, the middle sampled). field_effect.c's heal monitor sprite is cut
    the same way (tools/fit_monitor.py)."""
    rows = list(range(box[1], box[3]))
    return _sample(rows, min(len(rows), 16 - at_y), 3, 3)


def object_on_wall(bg, tl, tr, bl, br, box, at_y, half):
    """One half (0 left, 1 right) of a two-square-wide wall object cut from
    FireRed's 32x32 art (tl, tr, bl, br) by box (x0, y0, x1, y1) and drawn at
    row at_y over the wall art bg, so an object two squares tall in FireRed
    (the Pokémon Center TV) fits Crystal's one-square wall."""
    from PIL import Image

    def f(ctx):
        b, _ = _layers(bg, ctx)
        big = Image.new('RGBA', (32, 32))
        for rule, xy in ((tl, (0, 0)), (tr, (16, 0)), (bl, (0, 16)), (br, (16, 16))):
            rb, rt = _layers(rule, ctx)
            if rt is not None:
                rb.alpha_composite(rt)
            big.paste(rb, xy)
        x0, y0, x1, y1 = box
        cut = big.crop(box)
        keep = fit_rows(box, at_y)
        if len(keep) < y1 - y0:     # taller than the room left under the cap
            short = Image.new('RGBA', (x1 - x0, len(keep)))
            for k, r in enumerate(keep):
                short.paste(cut.crop((0, r - y0, x1 - x0, r - y0 + 1)), (0, k))
            cut = short
        wide = Image.new('RGBA', (32, 16))
        wide.paste(b, (0, 0))
        wide.paste(b, (16, 0))
        wide.paste(cut, (x0, at_y))
        return wide.crop((half * 16, 0, half * 16 + 16, 16)), None
    return f


def unshade_like(rule, shaded, normal):
    """Where rule's pixels match FireRed's shaded floor square `shaded`
    pixel for pixel, draw the plain floor `normal` instead: the shadow
    FireRed drops under its two-square walls, which in Crystal's shorter
    rooms only shows in patches."""
    def f(ctx):
        b, t = _layers(rule, ctx)
        sb, _ = _layers(shaded, ctx)
        nb, _ = _layers(normal, ctx)
        p, s, n = b.load(), sb.load(), nb.load()
        for y in range(16):
            for x in range(16):
                if p[x, y][:3] == s[x, y][:3]:
                    p[x, y] = n[x, y]
        return b, t
    return f


def plain_parquet(make):
    """Rule maker over FireRed's generic-building maker `make` whose parquet
    has no grey nail dots (they read as a grid of seams over a whole room)
    and no wall shading (it only shows in patches in Crystal's rooms), on
    the floor and under furniture alike."""
    from art import recolor
    # the square's own edge is FireRed's darkest olive, the lines between its
    # planks a lighter one: drawn alike, the planks run on from square to
    # square instead of every square showing a dark frame (a grid of seams)
    floor = recolor(make(0x001), {(123, 123, 123): (164, 148, 49), (131, 115, 16): (164, 148, 49)})

    def m(n):
        if n >= 0x280:
            return make(n)
        return unshade_like(unshade_like(make(n), make(0x001), floor), make(0x009), floor)
    return m


def _sample(rows, n, head=3, tail=3):
    """n rows out of rows (in order): the first head and last tail rows kept,
    the middle sampled evenly."""
    if len(rows) <= n:
        return list(rows)
    mid = rows[head:len(rows) - tail]
    k = n - head - tail
    picked = [mid[round(i * (len(mid) - 1) / max(k - 1, 1))] for i in range(k)] if k > 0 else []
    return rows[:head] + picked + rows[len(rows) - tail:]


class Wall:
    """FireRed's two-square back wall (upper, lower metatiles) drawn in one
    square: the moulding's rows top, the skirting's rows bottom and a few rows
    of wall between. obj() squeezes a wall object (window, picture, bookcase,
    sink) into the same square, keeping its frame and dropping rows from its
    middle, so it shows whole instead of cut off by the room's top edge."""

    def __init__(self, make, upper, lower, top=(0, 2, 5), skirting=(24, 25, 29, 31)):
        self.make, self.upper, self.lower = make, upper, lower
        self.top, self.skirting = list(top), list(skirting)

    def _column(self, ctx, upper, lower):
        from PIL import Image
        col = Image.new('RGBA', (16, 32))
        for rule, y in ((self.make(upper), 0), (self.make(lower), 16)):
            b, t = _layers(rule, ctx)
            if t is not None:
                b.alpha_composite(t)
            col.paste(b, (0, y))
        return col

    def _rule(self, upper, lower, pick):
        from PIL import Image

        def f(ctx):
            col = self._column(ctx, upper, lower)
            wall = self._column(ctx, self.upper, self.lower)
            keep = pick(col, wall)
            assert len(keep) == 16, keep
            out = Image.new('RGBA', (16, 16))
            for k, r in enumerate(keep):
                out.paste(col.crop((0, r, 16, r + 1)), (0, k))
            return out, None
        return f

    def plain(self):
        n = 16 - len(self.top) - len(self.skirting)
        first = max(self.top) + 3
        return self._rule(self.upper, self.lower,
                          lambda col, wall: self.top + list(range(first, first + n)) + self.skirting)

    def obj(self, upper, lower, standing=False):
        """standing: the object goes on into the square below (a bookcase,
        a sink), so its bottom rows stay as they are."""
        def pick(col, wall):
            diff = [r for r in range(32) if r > max(self.top)
                    and list(col.crop((0, r, 16, r + 1)).getdata()) != list(wall.crop((0, r, 16, r + 1)).getdata())]
            if standing:
                rows = list(range(diff[0] if diff else 16, 32))
                return self.top + _sample(rows, 16 - len(self.top), 3, 4)
            rows = [r for r in range(diff[0], diff[-1] + 1)] if diff else []
            n = 16 - len(self.top) - len(self.skirting)
            body = _sample(rows, n)
            if len(body) < n:     # small object: wall rows around it
                pad = n - len(body)
                above = [r for r in range(max(self.top) + 1, body[0])][-(pad // 2):] if pad // 2 else []
                below = [r for r in range(body[-1] + 1, min(self.skirting))][:pad - len(above)]
                body = above + body + below
            return self.top + body + self.skirting
        return self._rule(upper, lower, pick)


def narrow(left, right):
    """A one-square object from a two-square one: the right half of left's
    square beside the right half of right's square (FireRed's windows are
    drawn off-centre, starting halfway into their left square)."""
    def f(ctx):
        lb, _ = _layers(left, ctx)
        rb, _ = _layers(right, ctx)
        out = lb.copy()
        out.paste(lb.crop((8, 0, 16, 16)), (0, 0))
        out.paste(rb.crop((8, 0, 16, 16)), (8, 0))
        return out, None
    return f


def tone(rule, dark, light, gamma=1.0):
    """Recolour a rule onto a dark..light ramp by brightness (absolute, so
    tiles toned alike keep their relative shading). Alpha is kept."""
    def f(ctx):
        out = []
        for im in _layers(rule, ctx):
            if im is not None:
                p = im.load()
                for y in range(16):
                    for x in range(16):
                        r, g, b, a = p[x, y]
                        k = ((r * 3 + g * 6 + b) / 2550) ** gamma
                        p[x, y] = tuple(int(dark[i] + (light[i] - dark[i]) * k) for i in range(3)) + (a,)
            out.append(im)
        return tuple(out)
    return f


def boxes(rule, rects):
    """Fill rectangles [(x0, y0, x1, y1, (r, g, b))] (inclusive) on the bottom layer."""
    def f(ctx):
        b, t = _layers(rule, ctx)
        p = b.load()
        for x0, y0, x1, y1, c in rects:
            for y in range(y0, y1 + 1):
                for x in range(x0, x1 + 1):
                    p[x, y] = tuple(c) + (255,)
        return b, t
    return f


def key_out(rule, colors):
    """rule with the given (r, g, b) colours made transparent (to lay a piece
    from one sheet over another sheet's floor with art.over)."""
    colors = set(colors)

    def f(ctx):
        b, t = _layers(rule, ctx)
        p = b.load()
        for y in range(16):
            for x in range(16):
                if p[x, y][:3] in colors:
                    p[x, y] = (0, 0, 0, 0)
        return b, t
    return f


def solid(color):
    """A flat 16x16 square."""
    from PIL import Image

    def f(ctx):
        return Image.new('RGBA', (16, 16), tuple(color) + (255,)), None
    return f


def fit_under(rule, bg, top, head=3, tail=3):
    """rule's 16 rows sampled into rows top..15 over bg's top rows: an object
    on Crystal's one-square wall that would otherwise lose its top to the
    ceiling moulding (art.ceiling)."""
    from PIL import Image

    def f(ctx):
        b, t = _layers(rule, ctx)
        if t is not None:
            b.alpha_composite(t)
        out, _ = _layers(bg, ctx)
        for k, r in enumerate(_sample(list(range(16)), 16 - top, head, tail)):
            out.paste(b.crop((0, r, 16, r + 1)), (0, top + k))
        return out, None
    return f


def squeeze(make, upper, lower, head=3, tail=4):
    """A two-square-tall object (upper over lower) squeezed into one square,
    dropping rows from its middle (a potted plant in a one-square spot)."""
    from PIL import Image

    def f(ctx):
        col = Image.new('RGBA', (16, 32))
        for rule, y in ((make(upper), 0), (make(lower), 16)):
            b, t = _layers(rule, ctx)
            if t is not None:
                b.alpha_composite(t)
            col.paste(b, (0, y))
        keep = _sample(list(range(32)), 16, head, tail)
        out = Image.new('RGBA', (16, 16))
        for k, r in enumerate(keep):
            out.paste(col.crop((0, r, 16, r + 1)), (0, k))
        return out, None
    return f


def stack(*parts):
    """One square from pixel rows of other rules: parts are (rule, rows),
    top to bottom, 16 rows in all (both layers flattened)."""
    from PIL import Image

    def f(ctx):
        out = Image.new('RGBA', (16, 16))
        k = 0
        for rule, rows in parts:
            b, t = _layers(rule, ctx)
            if t is not None:
                b.alpha_composite(t)
            for r in rows:
                out.paste(b.crop((0, r, 16, r + 1)), (0, k))
                k += 1
        assert k == 16, k
        return out, None
    return f


def columns(rule, cols, rows=range(16)):
    """rule with whole pixel columns set: cols is {x: (r, g, b)}, on rows."""
    def f(ctx):
        b, t = _layers(rule, ctx)
        p = b.load()
        for x, c in cols.items():
            for y in rows:
                p[x, y] = tuple(c) + (255,)
        if t is not None:
            tp = t.load()
            for x in cols:
                for y in rows:
                    tp[x, y] = (0, 0, 0, 0)
        return b, t
    return f


def only_colors(rule, colors):
    """Just the pixels of rule in colors (others transparent), to draw over
    another rule with art.over (a beam, a sparkle)."""
    from PIL import Image
    colors = set(colors)

    def f(ctx):
        b, t = _layers(rule, ctx)
        if t is not None:
            b.alpha_composite(t)
        out = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
        p, o = b.load(), out.load()
        for y in range(16):
            for x in range(16):
                if p[x, y][:3] in colors:
                    o[x, y] = p[x, y]
        return out, None
    return f


def straddle(left, right):
    """A square centred on the seam between two: left's right half beside
    right's left half (FireRed's door mat is drawn across three squares; two
    of these make it two squares wide, Crystal's exit)."""
    def f(ctx):
        lb, _ = _layers(left, ctx)
        rb, _ = _layers(right, ctx)
        out = lb.copy()
        out.paste(lb.crop((8, 0, 16, 16)), (0, 0))
        out.paste(rb.crop((0, 0, 8, 16)), (8, 0))
        return out, None
    return f


# the rooms' void (Crystal's black, quadrant 0x280, the border around every
# interior) as the game draws it; FireRed's is pure black
VOID_RGB = (56, 56, 56)


def void_black(rule):
    """rule with FireRed's pure black drawn in the rooms' own void colour, so
    frame pieces (slanted wall corners, the door frame under the mat) run
    into the border around the room without a seam."""
    def f(ctx):
        b, t = _layers(rule, ctx)
        for im in (b, t):
            if im is None:
                continue
            p = im.load()
            for y in range(16):
                for x in range(16):
                    if p[x, y][3] >= 128 and p[x, y][:3] == (0, 0, 0):
                        p[x, y] = VOID_RGB + (255,)
        return b, t
    return f
