#!/usr/bin/env python3
"""Render every map reachable in Crystal to PNG (whole layout, both layers),
with its connected neighbours' edges, plus contact sheets for review.

    python3 regress/render_maps.py [OUTDIR]

Writes OUTDIR/maps/<MAP>.png and OUTDIR/sheets/sheet_NN.png. The per-map
images are what to look at for clipped tiles, missing water/land
transitions and odd tiles; warp_sweep.py's in-game screenshots cover what
the camera shows on arrival."""
import os, sys
from multiprocessing import Pool
from PIL import Image, ImageDraw
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(REPO, 'porting', 'crystal_art', 'tools'))
import mapdata as MD
from render import render_map

OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, '..', 'out', 'regress', 'render')


def one(args):
    mid, layout = args
    p = os.path.join(OUT, 'maps', mid + '.png')
    try:
        render_map(REPO, layout).save(p)
        return mid, None
    except BaseException as ex:      # render.py exits on unknown tilesets
        return mid, repr(ex)


def sheets(mids):
    os.makedirs(os.path.join(OUT, 'sheets'), exist_ok=True)
    cell, per = 480, 6
    for n in range(0, len(mids), per):
        S = Image.new('RGB', (cell * 3, (cell + 14) * 2), (40, 40, 40))
        d = ImageDraw.Draw(S)
        for k, mid in enumerate(mids[n:n + per]):
            p = os.path.join(OUT, 'maps', mid + '.png')
            if not os.path.exists(p):
                continue
            im = Image.open(p)
            z = max(1, min(cell // im.width, cell // im.height))
            im = im.resize((im.width * z, im.height * z), Image.NEAREST)
            im.thumbnail((cell, cell), Image.NEAREST)
            x, y = (k % 3) * cell, (k // 3) * (cell + 14)
            S.paste(im, (x, y + 14))
            d.text((x + 2, y + 1), mid[4:], fill=(255, 255, 0))
        S.save(os.path.join(OUT, 'sheets', 'sheet_%02d.png' % (n // per)))


if __name__ == '__main__':
    os.makedirs(os.path.join(OUT, 'maps'), exist_ok=True)
    M = MD.maps()
    import json
    names = {l['id']: l['name'] for l in json.load(open(os.path.join(REPO, 'data/layouts/layouts.json')))['layouts'] if l}
    mids = sorted(MD.reachable())
    todo = [(m, names[M[m]['layout']]) for m in mids
            if os.environ.get('FORCE') or not os.path.exists(os.path.join(OUT, 'maps', m + '.png'))]
    with Pool(int(os.environ.get('JOBS', '2'))) as P:
        for mid, err in P.imap_unordered(one, todo):
            if err:
                print(mid, err, flush=True)
    sheets(mids)
    print('%d maps -> %s' % (len(mids), OUT))
