#!/usr/bin/env python3
"""Ice Path: the ice-sliding puzzles can be solved, end to end.

    python3 porting/playtest/regress/ice_path.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 ... (VBA-M)

Walks Ice Path from the Route 44 entrance to Blackthorn City the way a player
does: 1F -> B1F -> B2F (Mahogany side) -> B3F -> B2F (Blackthorn side) -> B1F
-> 1F -> Blackthorn, and slides across 1F's big ice room to the HM07 Waterfall
ball on the way. Each leg is planned on the live map (collision, ice, ledges and
the objects standing on it, read from the running game) with a model of the
slide: step onto ice and the player keeps going until something blocks the
way or the ice ends. Every move is then played in the game and the player must
stop exactly where the model says, and each leg must end on the next floor.
Screenshots go to out/regress/<emu>/ice_path_*.png. Exit status 1 on failure."""
import os
import sys
from collections import deque
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import Emu, OUT
from enc import warp, layout_info
import kanto as K

EMU_NAME = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU_NAME)
os.makedirs(SHOTS, exist_ok=True)
fails = []

MB_ICE = 0x20
JUMPS = {0x38: 'RIGHT', 0x39: 'LEFT', 0x3A: 'UP', 0x3B: 'DOWN'}
DIRS = K.DIRS
ARROWS = {0x62: 'RIGHT', 0x63: 'LEFT', 0x64: 'UP', 0x65: 'DOWN'}   # MB_*_ARROW_WARP
# one-way squares (MB_IMPASSABLE_*): the sides of a square that can't be crossed
_SIDES = {0x30: 'E', 0x31: 'W', 0x32: 'N', 0x33: 'S', 0x34: 'NE', 0x35: 'NW', 0x36: 'SE', 0x37: 'SW',
          0xC0: 'NS', 0xC1: 'WE'}
_OUT = {'UP': 'N', 'DOWN': 'S', 'LEFT': 'W', 'RIGHT': 'E'}
_IN = {'UP': 'S', 'DOWN': 'N', 'LEFT': 'E', 'RIGHT': 'W'}

# (map, start, goal square, (map, square) the goal leads to)
LEGS = [
    ('MAP_ICE_PATH_1F', (4, 19), (37, 5), ('MAP_ICE_PATH_B1F', (3, 15))),
    ('MAP_ICE_PATH_B1F', (3, 15), (17, 3), ('MAP_ICE_PATH_B2F_MAHOGANY_SIDE', (17, 1))),
    ('MAP_ICE_PATH_B2F_MAHOGANY_SIDE', (17, 1), (9, 11), ('MAP_ICE_PATH_B3F', (3, 5))),
    ('MAP_ICE_PATH_B3F', (3, 5), (15, 5), ('MAP_ICE_PATH_B2F_BLACKTHORN_SIDE', (3, 3))),
    ('MAP_ICE_PATH_B2F_BLACKTHORN_SIDE', (3, 3), (3, 15), ('MAP_ICE_PATH_B1F', (11, 27))),
    ('MAP_ICE_PATH_B1F', (11, 27), (5, 25), ('MAP_ICE_PATH_1F', (37, 13))),
    ('MAP_ICE_PATH_1F', (37, 13), (36, 27), ('MAP_BLACKTHORN_CITY', None)),
]
HM07 = (31, 7)
# B1F: Strength boulders (object id) and the hole each must drop through, onto
# B2F (Mahogany side), where they stop the player on the ice
BOULDERS = {1: (11, 2), 2: (4, 7), 3: (5, 12), 4: (12, 13)}           # 1F item ball, in the middle of the big ice room's puzzle


def check(what, ok, got):
    print(('ok   ' if ok else 'FAIL ') + what, got)
    if not ok:
        fails.append(what)


class Model:
    """The current map, read from the game."""
    def __init__(self, e):
        w, h, B = layout_info(e)
        self.w, self.h, self.B = w, h, B
        self.objs = {(x, y) for (lid, x, y, g) in K.objects(e) if lid != 255}
        self.objs |= _map_objects(e)          # the ones off screen aren't loaded yet
        # warp events on a warp square (a landing spot under a hole is plain ice)
        self.warps = {p for p in _warps(e) if self.beh(p) not in (0, MB_ICE)}

    def beh(self, p):
        return self.B(p[0] + 7, p[1] + 7)[0]

    def free_static(self, p):
        """In the map and passable, objects aside."""
        x, y = p
        return 0 <= x < self.w - 15 and 0 <= y < self.h - 14 and self.B(x + 7, y + 7)[1] == 0

    def free(self, p):
        return p not in self.objs and self.free_static(p)

    def step_ok(self, p, q, d):
        """The engine's one-way check (IsMetatileDirectionallyImpassable)."""
        return _OUT[d] not in _SIDES.get(self.beh(p), '') and _IN[d] not in _SIDES.get(self.beh(q), '')

    def move(self, p, d):
        """Where the player stops after pressing d at p (None: can't move)."""
        dx, dy = DIRS[d]
        q = (p[0] + dx, p[1] + dy)
        if not (0 <= q[0] < self.w - 15 and 0 <= q[1] < self.h - 14):
            return None
        if JUMPS.get(self.beh(q)) == d:
            q = (q[0] + dx, q[1] + dy)
            if not self.free(q):
                return None
        elif not self.free(q) or not self.step_ok(p, q, d):
            return None
        while self.beh(q) == MB_ICE and q not in self.warps:
            n = (q[0] + dx, q[1] + dy)
            if not self.free(n) or JUMPS.get(self.beh(n)) or not self.step_ok(q, n, d):
                break
            q = n
        return q

    def plan(self, start, goals):
        """Shortest list of presses from start to any goal square."""
        prev = {start: None}
        todo = deque([start])
        while todo:
            p = todo.popleft()
            if p in goals:
                out = []
                while prev[p]:
                    p, d, stop = prev[p]
                    out.append((d, stop))
                return out[::-1]
            if p in self.warps and p != start:
                continue                     # stepping on another warp leaves the map
            for d in DIRS:
                n = self.move(p, d)
                if n is not None and n not in prev:
                    prev[n] = (p, d, n)
                    todo.append(n)
        return None


def push_plan(m, start, boulder, hole, others):
    """Presses that push one boulder into its hole: [(dir, player after, boulder after)]."""
    def bfree(q):
        return m.free_static(q) and q not in others and not JUMPS.get(m.beh(q))

    def pfree(p, q, d):
        return m.free_static(q) and q not in others and q not in m.warps and m.step_ok(p, q, d)
    s0 = (start, boulder)
    prev = {s0: None}
    todo = deque([s0])
    while todo:
        st = todo.popleft()
        pp, bp = st
        if bp == hole:
            out = []
            while prev[st]:
                st0, d = prev[st]
                out.append((d,) + st)
                st = st0
            return out[::-1]
        if bp in m.warps:
            continue                        # dropped down the wrong hole
        for d, (dx, dy) in DIRS.items():
            n = (pp[0] + dx, pp[1] + dy)
            if n == bp:
                nb = (bp[0] + dx, bp[1] + dy)
                nxt = (pp, nb) if bfree(nb) else None
            else:
                nxt = (n, bp) if pfree(pp, n, d) else None
            if nxt and nxt not in prev:
                prev[nxt] = (st, d)
                todo.append(nxt)
    return None


def boulders(e):
    """B1F: push the four boulders down their holes (with Strength)."""
    K.script(e, '\tsetflag FLAG_SYS_USE_STRENGTH\n\treleaseall\n\tend\n')
    from itertools import permutations
    m = Model(e)
    # where the boulders stand (objects off screen aren't loaded, so from the map)
    import json
    from emu import ROMDIR
    ev = json.load(open(os.path.join(ROMDIR, 'data/maps/IcePathB1F/map.json')))['object_events']
    live = {b: (ev[b - 1]['x'], ev[b - 1]['y']) for b in BOULDERS}
    m.objs -= set(live.values())
    order = None
    for perm in permutations(BOULDERS):     # an order in which every boulder can be pushed in
        p, left, ok = K.pos(e), dict((b, live[b]) for b in BOULDERS), True
        for b in perm:
            plan = push_plan(m, p, left.pop(b), BOULDERS[b], set(left.values()))
            if plan is None:
                ok = False
                break
            p = plan[-1][1]
        if ok:
            order = perm
            break
    check('B1F: the boulders can be pushed into their holes', order is not None, order)
    if not order:
        return False
    for b in order:
        others = {v for k, v in live.items() if k != b}
        plan = push_plan(m, K.pos(e), live[b], BOULDERS[b], others)
        for i, (d, pp, bp) in enumerate(plan):
            if bp != live[b]:
                push(e, b, d)
                live[b] = bp
                if bp == BOULDERS[b]:
                    break
            else:
                got = press(e, d, pp)
                if got != pp:
                    e.shot(os.path.join(SHOTS, 'ice_path_b1f_boulder_stuck.png'))
                    check('B1F boulder %d: press %d (%s) stops at %s' % (b, i + 1, d, pp), False,
                          (got, K.objects(e), plan[max(0, i - 3):i + 1]))
                    return False
        for _ in range(60):                 # the boulder drops, the camera shakes, a message
            e.f(10)
            if K.busy(e):
                break
        K.talk(e, press=False)
        K.wait_idle(e)
        del live[b]
        check('B1F: boulder %d fell through to B2F' % b,
              K.flag(e, 'FLAG_BOULDER_IN_ICE_PATH_%d' % b) and not K.flag(e, 'FLAG_BOULDER_IN_ICE_PATH_%dA' % b),
              [o for o in K.objects(e) if o[0] == b])
    e.shot(os.path.join(SHOTS, 'ice_path_b1f_boulders.png'))
    return True


def push(e, b, d):
    """Walk into boulder b with Strength on: it moves one square, the player stays."""
    def where():
        return next(((o[1], o[2]) for o in K.objects(e) if o[0] == b), None)
    no_wild(e)
    b0 = where()
    for attempt in range(3):
        for _ in range(40):
            e.f(1, d)
            if where() != b0:
                break
        if where() != b0:
            break
        print('     (boulder %d did not move on try %d)' % (b, attempt + 1))
        e.f(30)
    for _ in range(30):
        e.f(4)
        if not K.busy(e):
            break
    e.f(16)


def _map_objects(e):
    """Squares of the current map's objects that are shown (their flag clear)."""
    import json
    from emu import ROMDIR
    name = K.map_name(e)
    for d in os.listdir(os.path.join(ROMDIR, 'data/maps')):
        f = os.path.join(ROMDIR, 'data/maps', d, 'map.json')
        if os.path.exists(f):
            m = json.load(open(f))
            if m.get('id') == name:
                return {(o['x'], o['y']) for o in m['object_events']
                        if o.get('flag') in (None, '0', 0) or not K.flag(e, o['flag'])}
    return set()


def _warps(e):
    import struct
    ev = e.r32(e.sym['gMapHeader'] + 4)
    n = e.r8(ev + 1)
    raw = e.r(e.r32(ev + 8), 8 * n) if n else b''
    return [struct.unpack('<hh', raw[i * 8:i * 8 + 4]) for i in range(n)]


def no_wild(e):
    """Keep a Repel going (VAR_REPEL_STEP_COUNT), so no wild battle or
    'Repel wore off' message stops a slide."""
    sb = e.r32('gSaveBlock1Ptr')
    e.w16(sb + K.SB1_VARS + 2 * (K.const('VAR_REPEL_STEP_COUNT') - 0x4000), 250)


def press(e, d, want, warping=False):
    """Press d once and wait until the player stops (or the map changes)."""
    no_wild(e)
    p0, m0 = K.pos(e), K.map_id(e)
    for _ in range(30):
        e.f(1, d)
        if K.pos(e) != p0 or K.map_id(e) != m0:
            break
    last, still = None, 0
    for _ in range(200):
        e.f(4)
        if warping and K.map_id(e) != m0:
            return
        p = K.pos(e)
        moving = e.r8(e.sym['gPlayerAvatar'] + 3)      # tileTransitionState: mid-step or mid-hop
        still = still + 1 if p == last and not moving else 0
        last = p
        if still >= 4 and not K.busy(e):
            break
    return last


def leg(e, mapc, start, goal, dest, name):
    m = Model(e)
    path = m.plan(start, {goal})
    check('%s: %s -> %s can be solved' % (name, start, goal), path is not None,
          '%d presses' % len(path) if path else 'no route')
    if not path:
        return False
    return play(e, m, path, name, dest)


def play(e, m, path, name, dest=None):
    for i, (d, stop) in enumerate(path):
        last = i == len(path) - 1
        if last and dest:
            press(e, d, stop, warping=True)
            arrow = ARROWS.get(m.beh(stop))
            if arrow and K.map_name(e) != dest[0]:
                press(e, arrow, stop, warping=True)   # an exit mat: walk on through it
            for _ in range(80):
                e.f(10)
                if K.map_name(e) == dest[0] and not K.busy(e):
                    break
            e.f(30)
            e.shot(os.path.join(SHOTS, 'ice_path_%s.png' % name))
            got = (K.map_name(e), K.pos(e))
            check('%s: arrives at %s' % (name, dest[0]), got[0] == dest[0] and dest[1] in (None, got[1]), got)
            return got[0] == dest[0]
        got = press(e, d, stop)
        if got != stop:
            e.shot(os.path.join(SHOTS, 'ice_path_%s_stuck.png' % name))
            check('%s: press %d (%s) stops at %s' % (name, i + 1, d, stop), False, got)
            return False
    print('ok   %s: all %d moves stopped where the slide model said' % (name, len(path)))
    return True


def hm07(e):
    """1F: slide to the HM07 ball and pick it up (the entrance at 4,19 first)."""
    m = Model(e)
    bx, by = HM07
    around = {(bx + dx, by + dy): d for d, (dx, dy) in
              (('DOWN', (0, -1)), ('UP', (0, 1)), ('RIGHT', (-1, 0)), ('LEFT', (1, 0)))}
    path = m.plan(K.pos(e), set(around))
    check('1F: the HM07 Waterfall ball can be reached', path is not None,
          '%d presses' % len(path) if path else 'no route')
    if not path or not play(e, m, path, 'hm07'):
        return
    K.face(e, around[K.pos(e)])
    K.talk(e)
    e.shot(os.path.join(SHOTS, 'ice_path_hm07.png'))
    check('1F: got HM07 Waterfall', K.flag(e, 'FLAG_GOT_HM07_WATERFALL'), K.pos(e))


def main():
    e = Emu()
    try:
        K.base(e, clear=['FLAG_GOT_HM07_WATERFALL'])
        warp(e, LEGS[0][0], *LEGS[0][1])
        K.script(e, '\tsetvar VAR_REPEL_STEP_COUNT, 250\n\treleaseall\n\tend\n')   # no wild battles
        K.wait_idle(e)
        e.shot(os.path.join(SHOTS, 'ice_path_start.png'))
        for i, (mapc, start, goal, dest) in enumerate(LEGS):
            name = '%d_%s' % (i + 1, mapc[len('MAP_'):].lower())
            check('%s: start at %s' % (name, start), (K.map_name(e), K.pos(e)) == (mapc, start),
                  (K.map_name(e), K.pos(e)))
            if i == 0:
                hm07(e)
                start = K.pos(e)
            if i == 1:
                if not boulders(e):
                    break
                start = K.pos(e)
            K.script(e, '\tsetvar VAR_REPEL_STEP_COUNT, 250\n\treleaseall\n\tend\n')
            if not leg(e, mapc, start, goal, dest, name):
                break
    finally:
        e.quit()
    print('FAILED: ' + ', '.join(fails) if fails else 'PASS')
    sys.exit(1 if fails else 0)


main()
