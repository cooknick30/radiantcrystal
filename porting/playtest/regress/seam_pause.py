"""Walk across map connections and check the step onto the next map.

    python3 porting/playtest/regress/seam_pause.py [MAP_X,MAP_Y] [--bike] [--turn]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 ...   (VBA-M)

That step loads the next map while the screen stays as it is (seam_flicker.py
checks that it changes over in one frame), so it must be short. Two things
are checked for one edge tile of every connection:

  - the pause: the frames the step waits for the next map. It was 3 to 5;
    more than MAX_PAUSE fails.
  - the scenery past the maps' edges (fieldmap.c, FillBordersOfNearestMaps):
    on that step only the squares around the view are filled in, and the
    rest over the next frames. Every square the screen draws from must
    already hold what it will hold in the end, on every frame.

--bike rides across (the fastest the view can move); --turn turns to the
side on the far square, where the view runs along the edge.

Results: out/regress/<emu>/seam_pause[_bike][_turn].json
"""
import os, sys, json, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.dirname(HERE))
import mapdata as MD
import live_seams as LS
from seam_flicker import walkable_edge, KEY

MAX_PAUSE = 2
BIKE = '--bike' in sys.argv
TURN = '--turn' in sys.argv
SIDE = {'up': 'LEFT', 'down': 'RIGHT', 'left': 'UP', 'right': 'DOWN'}


def grid(e):
    w, h = struct.unpack('<ii', e.r('gBackupMapLayout', 8))
    return w, h, struct.unpack('<%dH' % (w * h), e.r('gBackupMapData', w * h * 2))


def camera(e):
    return struct.unpack('<hh', e.r(e.r32('gSaveBlock1Ptr'), 4))


def main():
    from emu import Emu
    from enc import warp
    from kanto import base, UNIX, map_name, pos, script, const
    only = [a for a in sys.argv[1:] if a.startswith('MAP_')]
    only = set(','.join(only).split(',')) if only else None
    M = MD.maps()
    e = Emu()
    base(e)
    e.time(UNIX + 3600 * 9)
    # no wild Pokemon on the way (the party is at level 100), and every
    # crossing starts from the same state: a trainer met on one walk must not
    # spoil the walks after it
    body = '\tsetvar VAR_REPEL_STEP_COUNT, 250\n'
    if BIKE:
        body += '\tadditem ITEM_BICYCLE\n'
    script(e, body)
    if BIKE:
        e.w16(e.r32('gSaveBlock1Ptr') + 0x496, const('ITEM_BICYCLE'))
    start = os.path.join(LS.REG, 'seam_pause%s.ss' % os.getpid())
    e.ss(start)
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
                sx, sy = ax - 2 * dx, ay - 2 * dy
                e.ls(start)
                e.f(2)
                warp(e, mid, sx, sy)
                e.f(200)
                if map_name(e) != mid or pos(e) != (sx, sy):
                    continue
                if BIKE:
                    e.press('SELECT', 2, 40)
                    if not e.r8('gPlayerAvatar') & 6:
                        continue        # no cycling here
                pause = 0
                crossed = None
                seen = []       # (camera, grid) on each frame from the crossing on
                key = KEY[c['direction']]
                for i in range(130):
                    e.f(1, key)
                    waiting = e.r8('gHoldVBlankTransfers')
                    pause += waiting
                    if crossed is None:
                        if map_name(e) != mid:
                            crossed = i
                            if TURN:
                                key = SIDE[c['direction']]
                    if crossed is not None:
                        if map_name(e) != c['map']:
                            break       # on to a third map
                        if not waiting:     # (while it waits, the screen still shows the frame before)
                            seen.append((camera(e), grid(e)))
                        if i > crossed + 32:
                            break
                if crossed is None or not seen:
                    continue
                done = True
                e.f(60)
                bad = []
                if map_name(e) == c['map']:
                    w, h, final = grid(e)
                    for n, ((cx, cy), (gw, gh, g)) in enumerate(seen):
                        if (gw, gh) != (w, h):
                            bad.append((n, gw, gh, w, h))
                            continue
                        for y in range(max(0, cy), min(h, cy + 16)):
                            for x in range(max(0, cx), min(w, cx + 16)):
                                if g[x + y * w] != final[x + y * w]:
                                    bad.append((n, x, y, g[x + y * w], final[x + y * w]))
                r = dict(map=mid, dest=c['map'], dir=c['direction'], a=(ax, ay), pause=pause,
                         unfilled=bad[:8], result='BAD' if bad or pause > MAX_PAUSE else 'OK')
                if r['result'] == 'BAD':
                    print('BAD %s (%d, %d) %s -> %s: waits %d frames%s' % (
                        mid, ax, ay, c['direction'], c['map'], pause,
                        '; squares drawn before they were filled in (frame, x, y, was, becomes): %s' % bad[:4] if bad else ''),
                        flush=True)
                res.append(r)
                break
            if not done:
                res.append(dict(map=mid, dest=c['map'], dir=c['direction'], result='BLOCKED'))
    name = 'seam_pause%s%s.json' % ('_bike' if BIKE else '', '_turn' if TURN else '')
    json.dump(res, open(os.path.join(LS.REG, name), 'w'), indent=0)
    n = {k: sum(1 for r in res if r['result'] == k) for k in ('OK', 'BAD', 'BLOCKED')}
    by = {}
    for r in res:
        if 'pause' in r:
            by[r['pause']] = by.get(r['pause'], 0) + 1
    print('crossings walked: %d ok, %d bad, %d connections not walkable; frames waited: %s' % (
        n['OK'], n['BAD'], n['BLOCKED'], ', '.join('%d x %d' % (v, k) for k, v in sorted(by.items()))))
    e.quit()
    os.remove(start)
    sys.exit(1 if n['BAD'] else 0)


if __name__ == '__main__':
    main()
