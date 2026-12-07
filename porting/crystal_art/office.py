"""Pixel tools for the office-style specs (Radio Towers, the Pokécom admin
room, Magnet Train stations): FireRed's Silph Co. furniture is drawn for
two-square-deep desks and counters, Crystal's are one square, so these cut
rows out of a column of FireRed squares and stack them in one square.
"""
from PIL import Image


def _flat(rule, ctx):
    b, t = rule(ctx)
    im = b.convert('RGBA').copy()
    if t is not None:
        im.alpha_composite(t.convert('RGBA'))
    return im


def stack(*parts):
    """parts: (rule, rows) pairs, top to bottom; the given pixel rows of each
    rule's flattened art are stacked into one square (16 rows in all)."""
    assert sum(len(r) for _, r in parts) == 16, parts

    def f(ctx):
        out = Image.new('RGBA', (16, 16))
        y = 0
        for rule, rows in parts:
            im = _flat(rule, ctx)
            for r in rows:
                out.paste(im.crop((0, r, 16, r + 1)), (0, y))
                y += 1
        return out, None
    return f


def cols(*parts):
    """parts: (rule, columns) pairs, left to right, like stack()."""
    assert sum(len(c) for _, c in parts) == 16, parts

    def f(ctx):
        out = Image.new('RGBA', (16, 16))
        x = 0
        for rule, cs in parts:
            im = _flat(rule, ctx)
            for c in cs:
                out.paste(im.crop((c, 0, c + 1, 16)), (x, 0))
                x += 1
        return out, None
    return f


def vflip(rule):
    def f(ctx):
        b, t = rule(ctx)
        return b.transpose(Image.FLIP_TOP_BOTTOM), (t.transpose(Image.FLIP_TOP_BOTTOM) if t is not None else None)
    return f


def refloor(rule, old, new):
    """rule's art with every pixel that matches the floor square `old` at the
    same spot replaced by `new`'s: moves a FireRed object onto another floor."""
    def f(ctx):
        im = _flat(rule, ctx)
        o, n = _flat(old, ctx), _flat(new, ctx)
        p, q, r = im.load(), o.load(), n.load()
        for y in range(16):
            for x in range(16):
                if p[x, y][:3] == q[x, y][:3]:
                    p[x, y] = r[x, y]
        return im, None
    return f
