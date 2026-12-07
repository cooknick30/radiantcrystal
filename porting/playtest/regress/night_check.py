"""Find what the night palette overrides repaint on every outdoor map.

    python3 porting/playtest/regress/night_check.py [MAP_X,MAP_Y]

At night the game darkens every palette (TINT_NIGHT) and then pastes the
tilesets' night override palettes (lit windows, lamps) over some slots. When a
tileset's palettes were redrawn but its override was not, the override repaints
whatever now uses that slot: roofs, grass, water.

For each outdoor map, at a grid of camera spots, take the same view at 11am
and at 2am. Every pixel whose night colour is not the day colour darkened by
the night tint was repainted by an override. Writes, per map, one picture
(day | night | night with repainted pixels in magenta) to
out/regress/<emu>/night/ and the share of repainted pixels to night.json.
"""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.dirname(HERE))
import mapdata as MD
from PIL import Image
from live_seams import sprite_mask

EMU_NAME = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
REG = os.path.join(os.environ.get('PLAYTEST_OUT', os.path.join(os.path.dirname(HERE), 'out')), 'regress', EMU_NAME)
OUTD = os.path.join(REG, 'night')
os.makedirs(OUTD, exist_ok=True)
OUTDOOR = {'MAP_TYPE_TOWN', 'MAP_TYPE_CITY', 'MAP_TYPE_ROUTE', 'MAP_TYPE_OCEAN_ROUTE'}
NIGHT_Q = (153, 153, 235)     # Q_8_8(0.6), Q_8_8(0.6), Q_8_8(0.92)


def shot(e, mapc, x, y, t):
    from enc import warp
    from kanto import map_name
    e.time(t)
    warp(e, mapc, x, y)
    e.f(240)
    if map_name(e) != mapc:
        return None
    tmp = os.path.join(OUTD, '_t%d.png' % os.getpid())
    e.shot(tmp)
    return Image.open(tmp).convert('RGB'), sprite_mask(e)


def c5(v):
    return v >> 3


def repainted(day, night, mask):
    pd, pn = day.load(), night.load()
    out = set()
    for y in range(160):
        for x in range(240):
            if (x, y) in mask:
                continue
            d, n = pd[x, y], pn[x, y]
            exp = [(c5(d[i]) * NIGHT_Q[i]) >> 8 for i in range(3)]
            if any(abs(exp[i] - c5(n[i])) > 1 for i in range(3)):
                out.add((x, y))
    return out


def spots(L):
    xs = list(range(7, max(8, L.w - 7), 14)) or [L.w // 2]
    ys = list(range(4, max(5, L.h - 5), 9)) or [L.h // 2]
    return [(x, y) for y in ys for x in xs]


def main():
    from emu import Emu
    from kanto import base, UNIX
    only = [a for a in sys.argv[1:] if a.startswith('MAP_')]
    only = set(','.join(only).split(',')) if only else None
    M = MD.maps()
    e = Emu()
    base(e)
    res = {}
    for mid in sorted(MD.reachable()):
        m = M[mid]
        if (only and mid not in only) or m.get('map_type') not in OUTDOOR or not m['layout_obj'].blocks:
            continue
        rows = []
        tot = rep = 0
        for x, y in spots(m['layout_obj']):
            a = shot(e, mid, x, y, UNIX + 3600 * 9)
            b = shot(e, mid, x, y, UNIX)
            if not a or not b:
                continue
            r = repainted(a[0], b[0], a[1] | b[1])
            tot += 240 * 160; rep += len(r)
            if r:
                hl = b[0].copy(); px = hl.load()
                for p in r:
                    px[p] = (255, 0, 255)
                row = Image.new('RGB', (736, 160), (255, 255, 255))
                row.paste(a[0], (0, 0)); row.paste(b[0], (248, 0)); row.paste(hl, (496, 0))
                rows.append((len(r), (x, y), row))
        res[mid] = dict(share=rep / tot if tot else 0, spots=[(p, n) for n, p, _ in rows])
        if rows:
            rows.sort(key=lambda t: -t[0])
            rows = rows[:4]
            sheet = Image.new('RGB', (736, 168 * len(rows)), (255, 255, 255))
            for i, (_, _, row) in enumerate(rows):
                sheet.paste(row, (0, 168 * i))
            sheet.save(os.path.join(OUTD, mid + '.png'))
        print('%-36s %5.1f%% of pixels repainted at night' % (mid, 100 * res[mid]['share']), flush=True)
    json.dump(res, open(os.path.join(REG, 'night%s.json' % os.environ.get('SEAM_PART', '')), 'w'), indent=0)
    e.quit()


if __name__ == '__main__':
    main()
