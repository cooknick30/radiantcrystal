"""Walk every outdoor map like a player and look at what the game draws.

    python3 porting/playtest/regress/walk_shots.py [MAP_X,MAP_Y] [--night|--morning] [--all]

For each map (outdoor maps by default; --all adds caves and interiors): warp
in, then walk (BFS over the live collision map, playing any battle or scene met
on the way) to waypoints spread over the whole map, taking a screenshot at
each one. The screenshots go into one contact sheet per map in
out/regress/<emu>/walk[_night]/<MAP>.png for review by eye.

On every tile walked over, the player is also drawn once visible and once
hidden: any part of the standing player sprite that the two frames do not
change was covered by a map tile drawn above sprites (a roof, a wall, a tree
trunk with the wrong layer type). Those tiles are listed in walk*.json with a
crop per tile in walk*/covered/, except where covering is expected (tall grass,
water, puddles, the grass/forest canopy tiles under which the player walks).
"""
import os, sys, json, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.dirname(HERE))
import mapdata as MD
from PIL import Image, ImageDraw

EMU_NAME = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
NIGHT = '--night' in sys.argv
MORNING = '--morning' in sys.argv
TAG = '_night' if NIGHT else '_morning' if MORNING else ''
REG = os.path.join(os.environ.get('PLAYTEST_OUT', os.path.join(os.path.dirname(HERE), 'out')), 'regress', EMU_NAME)
OUTD = os.path.join(REG, 'walk' + TAG)
os.makedirs(os.path.join(OUTD, 'covered'), exist_ok=True)
OUTDOOR = {'MAP_TYPE_TOWN', 'MAP_TYPE_CITY', 'MAP_TYPE_ROUTE', 'MAP_TYPE_OCEAN_ROUTE'}
SPR = (112, 56, 16, 32)   # the player's standing sprite on screen
# behaviours where part of the player is legitimately hidden (by a field effect sprite or overhang)
EXPECTED = {v for k, v in MD.MB.items() if any(s in k for s in ('GRASS', 'WATER', 'PUDDLE', 'SAND', 'BRIDGE', 'ASH', 'MARSH', 'SNOW', 'CURRENT'))}


def tmpshot(e):
    tmp = os.path.join(OUTD, '_t%d.png' % os.getpid())
    e.shot(tmp)
    return Image.open(tmp).convert('RGB')


def player_obj(e):
    oid = e.r8(e.sym['gPlayerAvatar'] + 5)
    return e.sym['gObjectEvents'] + 0x24 * oid


def set_invisible(e, on):
    a = player_obj(e) + 1
    b = e.r8(a)
    e.w8(a, (b | 0x20) if on else (b & ~0x20))


def player_pixels(e):
    """(screens with and without the player, set of sprite-rect pixels the player sprite changes)."""
    e.f(10)    # let the step and the camera finish
    a = tmpshot(e)
    set_invisible(e, True); e.f(2)
    b = tmpshot(e)
    set_invisible(e, False); e.f(4)
    pa, pb = a.load(), b.load()
    x0, y0, w, h = SPR
    return (a, b), {(x, y) for y in range(y0, y0 + h) for x in range(x0, x0 + w) if pa[x, y] != pb[x, y]}


def main():
    from emu import Emu
    from enc import warp, layout_info
    from kanto import base, UNIX, busy, talk, goto, pos, map_name, path_to, facing, _passable
    only = [a for a in sys.argv[1:] if a.startswith('MAP_')]
    only = set(','.join(only).split(',')) if only else None
    allmaps = '--all' in sys.argv
    M = MD.maps()
    e = Emu()
    base(e)
    e.time(UNIX + (0 if NIGHT else 3600 * 5 if MORNING else 3600 * 9))
    masks = {}       # facing -> full player mask (learned on open ground)
    res = {}
    for mid in sorted(MD.reachable()):
        m = M[mid]
        L = m['layout_obj']
        if only and mid not in only:
            continue
        if not only and not allmaps and m.get('map_type') not in OUTDOOR:
            continue
        if not L or not L.blocks or mid in ('MAP_HALL_OF_FAME', 'MAP_DRAGON_SHRINE'):
            continue
        # start on a walkable tile near the middle
        cands = sorted(((abs(x - L.w // 2) + abs(y - L.h // 2), x, y) for y in range(L.h) for x in range(L.w)
                        if not L.collision(x, y) and L.behavior(x, y) not in MD.WATER))
        if not cands:
            continue
        _, sx, sy = cands[0]
        warp(e, mid, sx, sy)
        e.f(200)
        if busy(e):
            try: talk(e, press=False, maxf=60 * 60)
            except Exception: pass
        if map_name(e) != mid:
            res[mid] = dict(error='warp landed on %s' % map_name(e))
            continue
        ok = _passable(e)
        reach = set()
        st = [pos(e)]
        while st:
            p = st.pop()
            if p in reach or not ok(*p):
                continue
            reach.add(p)
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                st.append((p[0] + dx, p[1] + dy))
        # waypoints: the reachable tile nearest each cell of a 10x7 grid
        cells = {}
        for x, y in reach:
            c = (x // 10, y // 7)
            d = abs(x % 10 - 5) + abs(y % 7 - 3)
            if c not in cells or d < cells[c][0]:
                cells[c] = (d, x, y)
        way = [(x, y) for _, x, y in cells.values()]
        # visit greedily nearest-first
        order, cur = [], pos(e)
        while way:
            way.sort(key=lambda p: abs(p[0] - cur[0]) + abs(p[1] - cur[1]))
            cur = way.pop(0); order.append(cur)
        shots, covered, seen = [], [], set()
        for wx, wy in order[:24]:
            try:
                p = path_to(e, wx, wy)
            except Exception:
                p = None
            if p is None:
                continue
            for d in p:
                from kanto import step
                p0 = pos(e)
                step(e, d)
                if busy(e):
                    try: talk(e, press=False, maxf=60 * 60 * 2)
                    except Exception: break
                    break
                if map_name(e) != mid:
                    break
                here = pos(e)
                if here == p0 or here in seen:
                    continue
                seen.add(here)
                f = facing(e)
                w_, h_, B = layout_info(e)
                beh, _ = B(here[0] + 7, here[1] + 7)
                img, px = player_pixels(e)
                if f not in masks and beh == MD.MB.get('MB_NORMAL') and len(px) > 120:
                    masks[f] = px
                if f in masks and beh not in EXPECTED:
                    hidden = masks[f] - px
                    if len(hidden) >= 8:
                        crop = Image.new('RGB', (232, 96), (255, 255, 255))
                        crop.paste(img[0].crop((64, 24, 176, 120)), (0, 0))
                        crop.paste(img[1].crop((64, 24, 176, 120)), (120, 0))
                        crop = crop.resize((464, 192), Image.NEAREST)
                        cp = os.path.join(OUTD, 'covered', '%s_%d_%d.png' % (mid, here[0], here[1]))
                        crop.save(cp)
                        covered.append(dict(pos=here, hidden=len(hidden), behavior=MD.MBNAME.get(beh, beh), pic=cp))
            if map_name(e) != mid:
                warp(e, mid, sx, sy); e.f(60)
                continue
            if busy(e):
                continue
            shots.append((pos(e), tmpshot(e)))
        if shots:
            cols = 4
            rows = (len(shots) + cols - 1) // cols
            sheet = Image.new('RGB', (cols * 244, rows * 174), (40, 40, 40))
            dr = ImageDraw.Draw(sheet)
            for i, (p, im) in enumerate(shots):
                x, y = (i % cols) * 244, (i // cols) * 174
                sheet.paste(im, (x, y))
                dr.text((x + 2, y + 161), '%s %s' % (mid[4:], p), fill=(255, 255, 0))
            sheet.save(os.path.join(OUTD, mid + '.png'))
        res[mid] = dict(shots=len(shots), tiles_walked=len(seen), covered=covered)
        print('%-36s %3d shots %4d tiles walked %3d covered' % (mid, len(shots), len(seen), len(covered)), flush=True)
        json.dump(res, open(os.path.join(REG, 'walk%s%s.json' % (TAG, os.environ.get('SEAM_PART', ''))), 'w'), indent=0)
    e.quit()


if __name__ == '__main__':
    main()
