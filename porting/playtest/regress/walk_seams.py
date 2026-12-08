"""Walk across every map connection with real key presses and compare the map
the game then holds in memory with the one it builds on a fresh arrival.

    python3 porting/playtest/regress/walk_seams.py [MAP_X,MAP_Y]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 ...   (VBA-M)

live_seams.py warps to both sides of an edge, so it never runs the code that
carries the screen over when the player steps onto the next map (CameraMove:
the saved view is copied into the new map's grid). Here the player stands on
A's edge tile, steps across, and the whole grid around the new map
(gBackupMapLayout) must equal the grid after a warp to that same tile (by
metatile and wall, an undefined square counting as the border block it is
drawn with): any square that differs is scenery that changes at the step, or
again after save + Continue. Edge tiles the player cannot cross are skipped.

Results: out/regress/<emu>/walk_seams<part>.json
"""
import os, sys, json, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.dirname(HERE))
import mapdata as MD
import live_seams as LS

KEY = {'up': 'UP', 'down': 'DOWN', 'left': 'LEFT', 'right': 'RIGHT'}


def grid(e):
    """(width, height, [(metatile id, wall?)]) of the map grid as the game
    draws it: an undefined square shows the current map's border block."""
    g = e.sym['gBackupMapLayout']
    w, h, p = e.r32(g), e.r32(g + 4), e.r32(g + 8)
    raw = struct.unpack('<%dH' % (w * h), e.r(p, w * h * 2))
    lay = e.r32(e.sym['gMapHeader'])
    bw, bh = e.r8(lay + 0x18), e.r8(lay + 0x19)
    border = struct.unpack('<%dH' % (bw * bh), e.r(e.r32(lay + 8), bw * bh * 2))
    out = []
    for i, v in enumerate(raw):
        if v & 0x3FF == 0x3FF:
            x, y = i % w, i // w
            v = border[(x - 7) % bw + ((y - 7) % bh) * bw] | 0xC00
        out.append((v & 0x3FF, bool(v & 0xC00)))
    return w, h, out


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
            for ax, ay in LS.edge_positions(c, A, B):
                bx, by = LS.a_to_b(c, A, B, ax + dx, ay + dy)
                warp(e, mid, ax, ay)
                e.f(60)
                if map_name(e) != mid or pos(e) != (ax, ay):
                    continue
                for _ in range(16):
                    e.f(4, KEY[c['direction']])
                    if map_name(e) != mid:
                        break
                e.f(40)
                if map_name(e) != c['map'] or pos(e) != (bx, by):
                    res.append(dict(map=mid, dest=c['map'], dir=c['direction'], a=(ax, ay), result='BLOCKED'))
                    continue
                walked = grid(e)
                warp(e, c['map'], bx, by)
                e.f(60)
                fresh = grid(e)
                w, h, d1 = walked
                d2 = fresh[2]
                bad = [(i % w, i // w) for i in range(len(d1)) if d1[i] != d2[i]] \
                    if walked[:2] == fresh[:2] else [(-1, -1)]
                # on screen right after the step: 7 squares to the sides, 5 up and down
                px, py = bx + 7, by + 7
                seen = [q for q in bad if abs(q[0] - px) <= 7 and abs(q[1] - py) <= 5]
                r = dict(map=mid, dest=c['map'], dir=c['direction'], a=(ax, ay), b=(bx, by),
                         result='BAD' if bad else 'OK', squares=len(bad), on_screen=len(seen))
                if bad:
                    print('BAD %s (%d, %d) %s -> %s: %d squares differ, %d on screen' % (
                        mid, ax, ay, c['direction'], c['map'], len(bad), len(seen)), flush=True)
                res.append(r)
    json.dump(res, open(os.path.join(LS.REG, 'walk_seams%s.json' % os.environ.get('SEAM_PART', '')), 'w'), indent=0)
    n = {k: sum(1 for r in res if r['result'] == k) for k in ('OK', 'BAD', 'BLOCKED')}
    print('crossings walked: %d ok, %d differ, %d edge tiles blocked' % (n['OK'], n['BAD'], n['BLOCKED']))
    e.quit()


if __name__ == '__main__':
    main()
