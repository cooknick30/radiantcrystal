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
        wide = Image.new('RGBA', (32, 16))
        wide.paste(b, (0, 0))
        wide.paste(b, (16, 0))
        wide.paste(cut, (x0, at_y))
        return wide.crop((half * 16, 0, half * 16 + 16, 16)), None
    return f
