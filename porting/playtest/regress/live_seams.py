"""Check every map connection as the running game draws it.

    python3 porting/playtest/regress/live_seams.py [MAP_X,MAP_Y] [--night] [--outside]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 ...   (VBA-M)

For each connection A -> B, stand on A's edge tile and screenshot, then stand
on the tile across the edge in B and screenshot again. The camera moved by
exactly one tile, so the two screens must show the same picture shifted by
16 px. Where they differ (outside sprites), the game draws one of the two maps
differently depending on which side the player is on: typically B's strip
seen from A is drawn with A's tileset or palettes, or the reverse. These are
the "patchwork at the map edge" bugs that offline map renders cannot show.

With --outside the squares that lie in neither map count too (marked N): the
scenery past the maps' edges, which the game fills in from the nearest map
(fieldmap.c, FillBordersOfNearestMaps), must not change at a crossing either.

Results: out/regress/<emu>/live_seams[_night].json and one picture per bad
spot in out/regress/<emu>/live_seams[_night]/ (left: from A, right: from B,
mismatching tiles outlined in red).
"""
import os, sys, json, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.dirname(HERE))
import mapdata as MD
from PIL import Image, ImageDraw

EMU_NAME = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
NIGHT = '--night' in sys.argv
MORNING = '--morning' in sys.argv
OUTSIDE = '--outside' in sys.argv
TAG = '_night' if NIGHT else '_morning' if MORNING else ''
REG = os.path.join(os.environ.get('PLAYTEST_OUT', os.path.join(os.path.dirname(HERE), 'out')), 'regress', EMU_NAME)
OUTD = os.path.join(REG, 'live_seams' + TAG)
os.makedirs(OUTD, exist_ok=True)

PX, PY = 112, 72          # screen pixel of the player's tile (top-left)
DXY = {'up': (0, -1), 'down': (0, 1), 'left': (-1, 0), 'right': (1, 0)}
SETTLE = 240              # frames after a warp before the shot (same each side; lets the map-name popup close)


def sprite_mask(e):
    """Set of (x, y) screen pixels covered by visible sprites."""
    oam = e.r(0x07000000, 1024)
    m = set()
    SIZES = {(0, 0): (8, 8), (0, 1): (16, 16), (0, 2): (32, 32), (0, 3): (64, 64),
             (1, 0): (16, 8), (1, 1): (32, 8), (1, 2): (32, 16), (1, 3): (64, 32),
             (2, 0): (8, 16), (2, 1): (8, 32), (2, 2): (16, 32), (2, 3): (32, 64)}
    for i in range(128):
        a0, a1 = struct.unpack('<HH', oam[i * 8:i * 8 + 4])
        mode = (a0 >> 8) & 3
        if mode == 2:
            continue
        y, x = a0 & 0xFF, a1 & 0x1FF
        shape, size = a0 >> 14, a1 >> 14
        if shape == 3:
            continue
        w, h = SIZES[(shape, size)]
        if mode == 3:
            w, h = w * 2, h * 2
        if x >= 240: x -= 512
        if y >= 160: y -= 256
        for yy in range(max(0, y), min(160, y + h)):
            for xx in range(max(0, x), min(240, x + w)):
                m.add((xx, yy))
    return m


def shoot(e, mapc, x, y):
    from enc import warp
    from kanto import busy, map_name, pos
    warp(e, mapc, x, y)
    e.f(SETTLE)
    if map_name(e) != mapc or pos(e) != (x, y):
        return None
    tmp = os.path.join(OUTD, '_t%d.png' % os.getpid())
    e.shot(tmp)
    im = Image.open(tmp).convert('RGB')
    return im, sprite_mask(e)


def a_to_b(c, A, B, ax, ay):
    o = int(c['offset'])
    d = c['direction']
    if d == 'up':    return ax - o, ay + B.h
    if d == 'down':  return ax - o, ay - A.h
    if d == 'left':  return ax + B.w, ay - o
    if d == 'right': return ax - A.w, ay - o


def edge_positions(c, A, B):
    """A-side edge tiles, every 6 tiles along the shared part of the edge."""
    o = int(c['offset'])
    d = c['direction']
    if d in ('up', 'down'):
        lo, hi = max(0, o), min(A.w, o + B.w)
        ay = 0 if d == 'up' else A.h - 1
        xs = list(range(lo, hi, 6)) + [hi - 1]
        return [(x, ay) for x in sorted(set(xs))]
    lo, hi = max(0, o), min(A.h, o + B.h)
    ax = 0 if d == 'left' else A.w - 1
    ys = list(range(lo, hi, 5)) + [hi - 1]
    return [(ax, y) for y in sorted(set(ys))]


def owner(c, A, B, ax, ay, sx, sy):
    """Which map the world tile at screen tile offset (sx, sy) from A's (ax, ay) is in."""
    tx, ty = ax + sx, ay + sy
    if 0 <= tx < A.w and 0 <= ty < A.h:
        return 'A'
    bx, by = a_to_b(c, A, B, tx, ty)
    if 0 <= bx < B.w and 0 <= by < B.h:
        return 'B'
    return 'N' if OUTSIDE else None


def compare(c, A, B, ax, ay, sa, sb):
    imA, mA = sa
    imB, mB = sb
    dx, dy = DXY[c['direction']]
    pa, pb = imA.load(), imB.load()
    bad = []
    # screen tile columns/rows visible in A's shot
    for sy in range(-5, 6):
        for sx in range(-7, 8):
            who = owner(c, A, B, ax, ay, sx, sy)
            if who is None:
                continue
            x0, y0 = PX + 16 * sx, PY + 16 * sy
            diff = tot = 0
            for yy in range(y0, y0 + 16):
                for xx in range(x0, x0 + 16):
                    xb, yb = xx - 16 * dx, yy - 16 * dy
                    if not (0 <= xx < 240 and 0 <= yy < 160 and 0 <= xb < 240 and 0 <= yb < 160):
                        continue
                    if (xx, yy) in mA or (xb, yb) in mB:
                        continue
                    tot += 1
                    if pa[xx, yy] != pb[xb, yb]:
                        diff += 1
            if tot >= 64 and diff > tot * 0.15:
                bad.append((sx, sy, who, diff, tot))
    return bad


def picture(path, sa, sb, c, bad):
    imA, imB = sa[0].copy(), sb[0].copy()
    dx, dy = DXY[c['direction']]
    da, db = ImageDraw.Draw(imA), ImageDraw.Draw(imB)
    for sx, sy, who, _, _ in bad:
        x0, y0 = PX + 16 * sx, PY + 16 * sy
        da.rectangle((x0, y0, x0 + 15, y0 + 15), outline=(255, 0, 0))
        db.rectangle((x0 - 16 * dx, y0 - 16 * dy, x0 - 16 * dx + 15, y0 - 16 * dy + 15), outline=(255, 0, 0))
    out = Image.new('RGB', (488, 160), (255, 255, 255))
    out.paste(imA, (0, 0)); out.paste(imB, (248, 0))
    out.resize((976, 320), Image.NEAREST).save(path)


def main():
    from emu import Emu
    from kanto import base, UNIX
    only = [a for a in sys.argv[1:] if a.startswith('MAP_')]
    only = set(','.join(only).split(',')) if only else None
    M = MD.maps()
    reach = MD.reachable()
    e = Emu()
    base(e)
    # the post-League save's in-game clock reads 2am at UNIX
    e.time(UNIX + (0 if NIGHT else 3600 * 5 if MORNING else 3600 * 9))
    res = []
    for mid in sorted(reach):
        if only and mid not in only:
            continue
        m = M[mid]
        A = m['layout_obj']
        for c in m['connections']:
            if c['map'] not in M or c['direction'] not in DXY:
                continue
            B = M[c['map']]['layout_obj']
            for ax, ay in edge_positions(c, A, B):
                dx, dy = DXY[c['direction']]
                bx, by = a_to_b(c, A, B, ax + dx, ay + dy)
                sa = shoot(e, mid, ax, ay)
                sb = shoot(e, c['map'], bx, by)
                if not sa or not sb:
                    res.append(dict(map=mid, dest=c['map'], dir=c['direction'], a=(ax, ay), b=(bx, by), result='SKIP'))
                    continue
                bad = compare(c, A, B, ax, ay, sa, sb)
                r = dict(map=mid, dest=c['map'], dir=c['direction'], a=(ax, ay), b=(bx, by),
                         result='BAD' if bad else 'OK', tiles=bad)
                if bad:
                    p = os.path.join(OUTD, '%s_%s_%d_%d.png' % (mid, c['direction'], ax, ay))
                    picture(p, sa, sb, c, bad)
                    r['pic'] = p
                    print('BAD %s %s -> %s at %s: %d tiles (%s)' % (mid, c['direction'], c['map'], (ax, ay), len(bad),
                          ','.join(sorted({b[2] for b in bad}))), flush=True)
                res.append(r)
    json.dump(res, open(os.path.join(REG, 'live_seams%s%s.json' % (TAG, os.environ.get('SEAM_PART', ''))), 'w'), indent=0)
    n = {k: sum(1 for r in res if r['result'] == k) for k in ('OK', 'BAD', 'SKIP')}
    print('spots checked: %d ok, %d mismatched, %d skipped' % (n['OK'], n['BAD'], n['SKIP']))
    e.quit()


if __name__ == '__main__':
    main()
