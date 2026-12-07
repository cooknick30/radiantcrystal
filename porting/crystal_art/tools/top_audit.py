#!/usr/bin/env python3
"""Top-wall audit: in every converted interior, the top row is Crystal's
one-square back wall, which should read as one continuous FireRed wall: its
moulding along the top, objects standing whole under it. This flags

  seam  -- a top-row square whose shared edge with its neighbour jumps in
           colour far more than the pixels just inside both squares (a wall
           piece cut off, two wall styles butted together);
  cap   -- a top-row square whose top pixel rows differ from the room's usual
           moulding (a square left without the cap, or an object poking above
           it).

    python3 porting/crystal_art/tools/top_audit.py [--sheet out.png] [--repo .] [substr]

Prints one line per flagged layout (worst first) and, with --sheet, draws the
top rows of the flagged layouts with the flagged squares outlined."""
import collections
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render import render_map  # noqa: E402
from PIL import Image, ImageDraw  # noqa: E402

CAP_ROWS = 3        # pixel rows that carry the moulding
SEAM = 3.0          # edge jump / inside jump ratio that counts as a seam
SEAM_MIN = 40       # and the edge jump itself (summed RGB, mean over the column)
CAP_DIFF = 60       # mean summed-RGB distance from the room's usual moulding


def _d(a, b):
    return abs(a[0] - b[0]) + abs(a[1] - b[1]) + abs(a[2] - b[2])


def _col(p, x, y0, y1):
    return [p[x, y] for y in range(y0, y1)]


def _jump(c1, c2):
    return sum(_d(a, b) for a, b in zip(c1, c2)) / len(c1)


def audit(im):
    """[(x, kind, score)] for the top row of a rendered map."""
    p = im.load()
    W = im.width // 16
    flags = []
    # seams between neighbouring top-row squares
    for x in range(1, W):
        e = x * 16
        edge = _jump(_col(p, e - 1, 0, 16), _col(p, e, 0, 16))
        inside = max(_jump(_col(p, e - 2, 0, 16), _col(p, e - 1, 0, 16)),
                     _jump(_col(p, e, 0, 16), _col(p, e + 1, 0, 16)), 8)
        if edge >= SEAM_MIN and edge / inside >= SEAM:
            flags.append((x, 'seam', round(edge / inside, 1)))
    # moulding: the room's most common top strip, per pixel row
    strips = [tuple(tuple(p[x * 16 + i, y] for i in range(16)) for y in range(CAP_ROWS)) for x in range(W)]
    rows = [collections.Counter(tuple(s[y]) for s in strips) for y in range(CAP_ROWS)]
    usual = [r.most_common(1)[0][0] for r in rows]
    for x, s in enumerate(strips):
        dist = sum(_d(a, b) for y in range(CAP_ROWS) for a, b in zip(s[y], usual[y])) / (16 * CAP_ROWS)
        if dist >= CAP_DIFF:
            flags.append((x, 'cap', round(dist)))
    return flags


def main():
    args = sys.argv[1:]
    sheet = args[args.index('--sheet') + 1] if '--sheet' in args else None
    repo = args[args.index('--repo') + 1] if '--repo' in args else '.'
    rest = [a for i, a in enumerate(args) if a not in ('--sheet', '--repo') and (i == 0 or args[i - 1] not in ('--sheet', '--repo'))]
    sub = rest[0] if rest else ''
    L = [l for l in json.load(open(os.path.join(repo, 'data/layouts/layouts.json')))['layouts']
         if l and l.get('secondary_tileset', '').startswith('gTileset_Crystal')
         and l['secondary_tileset'].endswith('In') and sub in l['name']]
    out = []
    for l in L:
        try:
            im = render_map(repo, l['name']).convert('RGB')
        except Exception:
            continue
        f = audit(im)
        if f:
            out.append((len(f), l, im, f))
    out.sort(key=lambda t: -t[0])
    total = 0
    for n, l, im, f in out:
        total += n
        print('%-48s %-28s %s' % (l['name'].replace('_Layout', ''), l['secondary_tileset'][16:],
                                  ' '.join('%d:%s' % (x, k) for x, k, _ in f)))
    print('%d of %d interiors flagged, %d squares' % (len(out), len(L), total))
    if sheet and out:
        cw, rh = 330, 50
        o = Image.new('RGB', (2 * cw, ((len(out) + 1) // 2) * rh), (30, 30, 30))
        d = ImageDraw.Draw(o)
        for k, (n, l, im, f) in enumerate(out):
            x0, y0 = k % 2 * cw, k // 2 * rh
            d.text((x0 + 2, y0), l['name'].replace('_Layout', '')[:50], fill=(255, 255, 0))
            o.paste(im.crop((0, 0, min(im.width, cw - 4), 32)), (x0, y0 + 12))
            for x, kind, _ in f:
                if x * 16 < cw - 4:
                    c = (255, 0, 255) if kind == 'cap' else (0, 255, 255)
                    if kind == 'seam':
                        d.line((x0 + x * 16, y0 + 12, x0 + x * 16, y0 + 28), fill=c)
                    else:
                        d.rectangle((x0 + x * 16, y0 + 12, x0 + x * 16 + 15, y0 + 27), outline=c)
        o.save(sheet)


if __name__ == '__main__':
    main()
