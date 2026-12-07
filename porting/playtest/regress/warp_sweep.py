"""Walk through every warp and map connection of every reachable map.

    python3 porting/playtest/regress/warp_sweep.py [workers] [MAP_X,MAP_Y]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 ... (VBA-M)

From a post-League save, for each map:
  - warp in, screenshot the map (out/regress/<emu>/maps/<MAP>.png)
  - for each warp: stand next to it (or on it, for arrow/stair warps), walk
    into it, and check the game lands on the destination map at the
    destination warp, that the overworld comes back (no freeze) and that the
    player can walk off the arrival tile
  - for each connection: stand on the edge, walk across, check the map changes
Results go to out/regress/<emu>/warps.json; a summary is printed.
"""
import os, sys, json, time, struct, traceback
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.dirname(HERE))
import mapdata as MD

EMU_NAME = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
REG = os.path.join(os.environ.get('PLAYTEST_OUT', os.path.join(os.path.dirname(HERE), 'out')), 'regress', EMU_NAME)
os.makedirs(os.path.join(REG, 'maps'), exist_ok=True)
os.makedirs(os.path.join(REG, 'fail'), exist_ok=True)

# Maps that are only entered inside a scripted sequence (the story run covers
# them): teleporting in starts the sequence itself.
SCRIPTED_ONLY = {
    'MAP_HALL_OF_FAME': 'Hall of Fame sequence and credits (story run)',
    'MAP_DRAGON_SHRINE': "the Elder's quiz (story run)",
    'MAP_BATTLE_TOWER_ELEVATOR': 'Battle Tower challenge flow',
    'MAP_BATTLE_TOWER_HALLWAY': 'Battle Tower challenge flow',
    'MAP_BATTLE_TOWER_BATTLE_ROOM': 'Battle Tower challenge flow',
}

OPPD = {'UP': 'DOWN', 'DOWN': 'UP', 'LEFT': 'RIGHT', 'RIGHT': 'LEFT'}
DXY = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}
CONN_DIR = {'up': 'UP', 'down': 'DOWN', 'left': 'LEFT', 'right': 'RIGHT'}


def setup(e):
    from kanto import base
    base(e)


def cur_map(e):
    from kanto import map_id
    return map_id(e)


SCRIPTS_RUN = [0]


def settle(e, maxf=60 * 60 * 4):
    """Run until the overworld is back and no script holds the player.
    Plays through any script/battle that starts. Returns False on a hang."""
    from kanto import busy, talk
    fr = 0
    talks = 0
    while fr < maxf:
        if not busy(e):
            e.f(4)
            if not busy(e):
                return True
        if e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']:
            SCRIPTS_RUN[0] += 1
            talks += 1
            if talks > 3:
                return False      # a scene that never lets go (or needs input we do not give)
            try:
                talk(e, press=False, maxf=60 * 60 * 3)
            except Exception:
                return False
        e.f(10); fr += 10
    return not busy(e)


def teleport(e, mapc, x, y):
    from enc import warp
    warp(e, mapc, x, y)
    return settle(e)


def remove_npcs(e):
    """Deactivate every object but the player (so nobody blocks a doorway)."""
    pid = e.r8(e.sym['gPlayerAvatar'] + 5)
    for i in range(16):
        if i == pid:
            continue
        a = e.sym['gObjectEvents'] + 0x24 * i
        b = e.r8(a)
        if b & 1:
            e.w8(a, b & ~1)


def runtime_tile(e, x, y):
    from enc import layout_info
    w, h, B = layout_info(e)
    gx, gy = x + 7, y + 7
    if not (0 <= gx < w and 0 <= gy < h):
        return None, None
    return B(gx, gy)


def press_dir(e, d, frames=40):
    """Hold a direction until the player moves or a warp starts."""
    from kanto import pos
    p0, m0 = pos(e), cur_map(e)
    for i in range(frames):
        e.f(1, d)
        if pos(e) != p0 or cur_map(e) != m0 or e.cb2() != e.sym['CB2_Overworld']:
            break
    e.f(4)


def wait_map_change(e, m0, maxf=600):
    for _ in range(maxf // 10):
        e.f(10)
        if cur_map(e) != m0 and e.cb2() == e.sym['CB2_Overworld']:
            break
    return settle(e)


def can_leave(e):
    """From the arrival tile, try each direction; True if the player moves or warps."""
    from kanto import pos
    for d in ('DOWN', 'UP', 'LEFT', 'RIGHT'):
        p0, m0 = pos(e), cur_map(e)
        press_dir(e, d, 30)
        e.f(20)
        if pos(e) != p0 or cur_map(e) != m0:
            return True
    return False


def warp_test(e, mid, i, w, M, ids, shot_dir):
    from kanto import pos, busy
    res = dict(map=mid, warp=i, x=w['x'], y=w['y'], dest=w['dest_map'], dest_warp=w['dest_warp_id'])
    if not teleport(e, mid, w['x'], w['y'] + 1 if w['y'] + 1 < M[mid]['layout_obj'].h else w['y']):
        res['result'] = 'FREEZE_ON_ENTRY'
        return res
    remove_npcs(e)
    b, c = runtime_tile(e, w['x'], w['y'])
    res['behavior'] = MD.MBNAME.get(b, b)
    arrow = [d for d, s in MD.ARROW_WARP.items() if b in s]
    if arrow:
        d = arrow[0]
        teleport(e, mid, w['x'], w['y']); remove_npcs(e)
        # standing on an arrow warp: walk in its direction
        m0 = cur_map(e)
        press_dir(e, d, 30)
        tried = 'arrow ' + d
    elif b in MD.STEP_WARP or b == MD.MB.get('MB_CRACKED_FLOOR_HOLE'):
        tried = None
        for d in ('UP', 'LEFT', 'RIGHT', 'DOWN'):   # direction of travel into the warp
            dx, dy = DXY[d]
            sx, sy = w['x'] - dx, w['y'] - dy
            sb, scol = runtime_tile(e, sx, sy)
            if sb is None or scol != 0 or sb in MD.WATER or sb in MD.STEP_WARP:
                continue
            if (sx, sy) != pos(e):
                teleport(e, mid, sx, sy); remove_npcs(e)
            if pos(e) != (sx, sy):
                continue
            m0 = cur_map(e)
            press_dir(e, d, 30)
            e.f(20)
            tried = 'step ' + d
            if cur_map(e) != m0 or e.cb2() != e.sym['CB2_Overworld'] or busy(e) or pos(e) == (w['x'], w['y']):
                break
            res.setdefault('blocked_from', []).append(d)
        if tried is None:
            res['result'] = 'NO_APPROACH'
            return res
    else:
        res['result'] = 'NOT_A_WARP_TILE'
        return res
    res['how'] = tried
    SCRIPTS_RUN[0] = 0
    if not wait_map_change(e, m0):
        res['result'] = 'FREEZE'
        e.shot(os.path.join(REG, 'fail', '%s_w%d_freeze.png' % (mid, i)))
        return res
    now = cur_map(e)
    res['arrived'] = now
    if now == m0 and w['dest_map'] != mid:
        res['result'] = 'NO_WARP'
        e.shot(os.path.join(REG, 'fail', '%s_w%d_nowarp.png' % (mid, i)))
        return res
    exp = ids.get(w['dest_map'])
    if exp is not None and now != exp:
        res['result'] = 'WRONG_MAP'
        return res
    dw = int(w['dest_warp_id'])
    dwarps = M[w['dest_map']]['warp_events']
    p = pos(e)
    res['arrive_pos'] = p
    hole = b == MD.MB.get('MB_CRACKED_FLOOR_HOLE')
    if not hole and dw < len(dwarps) and abs(dwarps[dw]['x'] - p[0]) + abs(dwarps[dw]['y'] - p[1]) > 1:
        res['expected_pos'] = (dwarps[dw]['x'], dwarps[dw]['y'])
        if SCRIPTS_RUN[0]:
            res['note'] = 'a script ran on arrival and moved the player'
        else:
            res['result'] = 'WRONG_SPOT'
            e.shot(os.path.join(REG, 'fail', '%s_w%d_spot.png' % (mid, i)))
            return res
    shot = os.path.join(shot_dir, w['dest_map'] + '.png')
    if not os.path.exists(shot):
        e.shot(shot)
    remove_npcs(e)
    if not can_leave(e):
        res['result'] = 'STUCK_ON_ARRIVAL'
        e.shot(os.path.join(REG, 'fail', '%s_w%d_stuck.png' % (mid, i)))
        return res
    res['result'] = 'OK'
    return res


def conn_test(e, mid, c, M, ids):
    from kanto import pos
    d = CONN_DIR.get(c['direction'])
    res = dict(map=mid, conn=c['direction'], dest=c['map'])
    if d is None or c['map'] not in M:
        res['result'] = 'SKIP'
        return res
    L, T = M[mid]['layout_obj'], M[c['map']]['layout_obj']
    off = int(c['offset'])
    # candidate edge tiles on this map whose neighbour across the seam is walkable
    cands = []
    if d in ('UP', 'DOWN'):
        y = 0 if d == 'UP' else L.h - 1
        ty = T.h - 1 if d == 'UP' else 0
        for x in range(L.w):
            tx = x - off
            if 0 <= tx < T.w and L.collision(x, y) == 0 and T.collision(tx, ty) == 0 \
                    and L.behavior(x, y) not in MD.WATER and T.behavior(tx, ty) not in MD.WATER:
                cands.append((x, y))
    else:
        x = 0 if d == 'LEFT' else L.w - 1
        tx = T.w - 1 if d == 'LEFT' else 0
        for y in range(L.h):
            ty = y - off
            if 0 <= ty < T.h and L.collision(x, y) == 0 and T.collision(tx, ty) == 0 \
                    and L.behavior(x, y) not in MD.WATER and T.behavior(tx, ty) not in MD.WATER:
                cands.append((x, y))
    if not cands:
        res['result'] = 'NO_LAND_CROSSING'   # water-only seam (Surf) or blocked
        return res
    x, y = cands[len(cands) // 2]
    res['at'] = (x, y)
    if not teleport(e, mid, x, y):
        res['result'] = 'FREEZE_ON_ENTRY'
        return res
    remove_npcs(e)
    m0 = cur_map(e)
    press_dir(e, d, 30)
    if not wait_map_change(e, m0, 120):
        res['result'] = 'FREEZE'
        return res
    if cur_map(e) != ids.get(c['map']):
        res['result'] = 'NO_CROSSING'
        e.shot(os.path.join(REG, 'fail', '%s_conn_%s.png' % (mid, c['direction'])))
        return res
    res['result'] = 'OK'
    return res


def map_ids():
    from kanto import const
    out = {}
    for l in open(os.path.join(MD.ROOT, 'include', 'constants', 'map_groups.h')):
        import re
        m = re.match(r'#define (MAP_\w+)\s+\((\d+) \| \((\d+) << 8\)\)', l)
        if m:
            out[m.group(1)] = int(m.group(2)) | int(m.group(3)) << 8
    return out


def worker(chunk, q=None):
    from emu import Emu
    e = Emu(save=os.path.join(REG, 'sweep_%d.sav' % os.getpid()))
    setup(e)
    base = os.path.join(REG, 'base_%d.ss' % os.getpid())
    e.ss(base)
    M = MD.maps()
    ids = map_ids()
    out = []
    for mid in chunk:
        m = M[mid]
        if mid in SCRIPTED_ONLY:
            out.append(dict(map=mid, result='SKIP', why=SCRIPTED_ONLY[mid]))
            continue
        L = m['layout_obj']
        # overview screenshot from the first warp (or the map centre)
        e.ls(base); e.f(2)
        w0 = m['warp_events'][0] if m['warp_events'] else dict(x=L.w // 2, y=L.h // 2)
        t0 = time.time()
        ok = teleport(e, mid, w0['x'], w0['y'])
        e.shot(os.path.join(REG, 'maps', mid + '.png'))
        if not ok:
            out.append(dict(map=mid, result='FREEZE_ON_ENTRY'))
            continue
        for i, w in enumerate(m['warp_events']):
            if w['dest_map'] in MD.SPECIAL_DEST or w['dest_map'] not in M:
                continue
            if w['dest_map'] in SCRIPTED_ONLY:
                out.append(dict(map=mid, warp=i, dest=w['dest_map'], result='SKIP', why=SCRIPTED_ONLY[w['dest_map']]))
                continue
            for attempt in range(2):     # a failed warp gets one clean retry
                e.ls(base); e.f(2 + 7 * attempt)
                try:
                    r = warp_test(e, mid, i, w, M, ids, os.path.join(REG, 'maps'))
                except Exception as ex:
                    r = dict(map=mid, warp=i, result='ERROR', error=repr(ex)[:300])
                if r['result'] not in ('NO_WARP', 'FREEZE', 'ERROR', 'STUCK_ON_ARRIVAL', 'WRONG_SPOT'):
                    break
                r['retried'] = True
            out.append(r)
        for c in m['connections']:
            e.ls(base); e.f(2)
            try:
                r = conn_test(e, mid, c, M, ids)
            except Exception as ex:
                r = dict(map=mid, conn=c['direction'], result='ERROR', error=repr(ex)[:300])
            out.append(r)
        print('%-45s %5.1fs %s' % (mid, time.time() - t0, ' '.join(r['result'] for r in out if r.get('map') == mid)), flush=True)
    e.quit()
    return out


if __name__ == '__main__':
    args = [a for a in sys.argv[1:]]
    n = int(args[0]) if args and args[0].isdigit() else 1
    only = next((a.split(',') for a in args if a.startswith('MAP_')), None)
    scope = sorted(only or MD.reachable())
    from emu import Emu
    e0 = Emu(save=os.path.join(REG, 'setup.sav')); setup(e0); e0.quit()   # makes the shared base state once
    if n <= 1:
        res = worker(scope)
    else:
        from multiprocessing import Pool
        chunks = [scope[k::n] for k in range(n)]
        with Pool(n) as p:
            res = [r for part in p.map(worker, chunks) for r in part]
    json.dump(res, open(os.path.join(REG, 'warps%s.json' % ('_partial' if only else '')), 'w'), indent=1)
    from collections import Counter
    print(Counter(r['result'] for r in res))
    for r in res:
        if r['result'] not in ('OK',):
            print(' ', r)
