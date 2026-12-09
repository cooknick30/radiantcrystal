"""Walk across map connections and check that the screen changes over in one
frame: the next map's tile art, its colours and the redrawn squares must all
reach video memory in the same frame.

    python3 porting/playtest/regress/seam_flicker.py [MAP_X,MAP_Y]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 ...   (VBA-M)

The step onto the next map takes several frames. If the new tiles and colours
are shown before the squares in view are redrawn for them (or the other way
round), the old squares show scrambled art for a few frames: a flicker over
the part of the screen the player came from. One edge tile per connection is
walked; a crossing fails when those three parts change on different frames.

Results: out/regress/<emu>/seam_flicker.json
"""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.dirname(HERE))
import mapdata as MD
import live_seams as LS

KEY = {'up': 'UP', 'down': 'DOWN', 'left': 'LEFT', 'right': 'RIGHT'}
TILES = (0x06005000, 0x3000)    # the map's own (secondary) tile art
MAPS = (0x0600E000, 0x1800)     # the three map layers
PAL = (0x05000000, 0x1A0)       # the 13 map palettes


def changed(a, b):
    return sum(1 for i in range(0, len(a), 2) if a[i:i + 2] != b[i:i + 2])


def walkable_edge(c, A, B):
    """Edge tiles of A along the shared edge from which a straight walk of two
    squares crosses onto B: no wall on the way, by the maps' own collision."""
    o = int(c['offset'])
    dx, dy = LS.DXY[c['direction']]
    if dx == 0:
        cells = [(x, 0 if dy < 0 else A.h - 1) for x in range(max(0, o), min(A.w, o + B.w))]
    else:
        cells = [(0 if dx < 0 else A.w - 1, y) for y in range(max(0, o), min(A.h, o + B.h))]
    out = []
    for ax, ay in cells:
        back = [(ax - k * dx, ay - k * dy) for k in range(3)]
        if any(not (0 <= x < A.w and 0 <= y < A.h) or A.collision(x, y) for x, y in back):
            continue
        bx, by = LS.a_to_b(c, A, B, ax + dx, ay + dy)
        if 0 <= bx < B.w and 0 <= by < B.h and not B.collision(bx, by):
            out.append((ax, ay))
    # the middle of an opening first: fewest surprises (ledges, water, signs)
    mid = len(out) // 2
    return out[mid:mid + 1] + out[:mid][::3] + out[mid + 1:][::3]


def main():
    from emu import Emu
    from enc import warp
    from kanto import base, UNIX, map_name, pos
    only = [a for a in sys.argv[1:] if a.startswith('MAP_')]
    only = set(','.join(only).split(',')) if only else None
    M = MD.maps()
    e = Emu()
    base(e)
    e.time(UNIX + 3600 * 9)
    res = []
    for mid in sorted(MD.reachable()):
        if only and mid not in only:
            continue
        A = M[mid]['layout_obj']
        for c in M[mid]['connections']:
            if c['map'] not in M or c['direction'] not in LS.DXY:
                continue
            B = M[c['map']]['layout_obj']
            dx, dy = LS.DXY[c['direction']]
            done = False
            for ax, ay in walkable_edge(c, A, B)[:4]:
                # start two squares back, so the player is walking at the edge
                sx, sy = ax - 2 * dx, ay - 2 * dy
                warp(e, mid, sx, sy)
                e.f(200)        # the map name sign goes away
                if map_name(e) != mid or pos(e) != (sx, sy):
                    continue
                prev = None
                frames = []     # (tile words, palette words, map words) changed per frame
                crossed = None
                for i in range(120):
                    e.f(1, KEY[c['direction']])
                    cur = (e.r(*TILES), e.r(*PAL), e.r(*MAPS))
                    if prev:
                        frames.append(tuple(changed(p, q) for p, q in zip(prev, cur)))
                    prev = cur
                    if crossed is None and map_name(e) != mid:
                        crossed = len(frames)
                    if crossed is not None and len(frames) > crossed + 10:
                        break
                if crossed is None or map_name(e) != c['map']:
                    continue
                done = True
                # Only the frames around the change of map count: the step
                # before it and the one after are 16 frames away. A tile
                # animation rewrites a few tiles; the change of map rewrites
                # most of them. Any square or colour that changes here belongs
                # to the crossing.
                win = list(enumerate(frames))[max(0, crossed - 6):crossed + 9]
                t = [i for i, f in win if f[0] > 0x400]
                p = [i for i, f in win if f[1] > 0]
                m = [i for i, f in win if f[2] > 0]
                when = sorted(set(t + p + m))
                bad = len(when) > 1
                r = dict(map=mid, dest=c['map'], dir=c['direction'], a=(ax, ay),
                         result='BAD' if bad else 'OK', tiles=t, palette=p, squares=m)
                if bad:
                    print('BAD %s (%d, %d) %s -> %s: tiles on frame %s, colours %s, squares %s' % (
                        mid, ax, ay, c['direction'], c['map'], t, p, m), flush=True)
                res.append(r)
                break
            if not done:
                res.append(dict(map=mid, dest=c['map'], dir=c['direction'], result='BLOCKED'))
    json.dump(res, open(os.path.join(LS.REG, 'seam_flicker.json'), 'w'), indent=0)
    n = {k: sum(1 for r in res if r['result'] == k) for k in ('OK', 'BAD', 'BLOCKED')}
    print('crossings walked: %d in one frame, %d spread over frames, %d connections not walkable' % (
        n['OK'], n['BAD'], n['BLOCKED']))
    e.quit()
    sys.exit(1 if n['BAD'] else 0)


if __name__ == '__main__':
    main()
