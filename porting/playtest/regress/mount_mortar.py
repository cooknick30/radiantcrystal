#!/usr/bin/env python3
"""Mt. Mortar: every square behaves as in Crystal, and everything can be reached.

    python3 porting/playtest/regress/mount_mortar.py [collision] [reach] [doors] [walk] [save]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 ... (VBA-M)

- collision: on each of the four floors, every square of the map as the running
  game holds it is checked against pokecrystal's collision for that square:
  wall or open, water, waterfall, the one-way plateau rims, ladders and exits.
- reach: starting at the three Route 42 entrances with Surf, Waterfall and
  Strength, a flood over the live maps (through their ladders and cave
  mouths) must reach every item ball, hidden item, trainer, boulder and warp.
- doors: walks in through each of Route 42's three cave mouths and out again.
- walk: on each floor the player walks with the D-pad from every warp to the
  item balls and trainers that can be reached on foot from it, picks the items
  up and fights the trainers; no step may be refused on the way.
- save: saves and continues on each floor; the player and every square of the
  map must be the same afterwards.

Screenshots go to out/regress/<emu>/mount_mortar_*.png. Exit status 1 on failure."""
import json
import os
import re
import sys
from collections import deque
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), '..', 'crystal_port'))
from emu import Emu, OUT
from enc import warp, layout_info
import kanto as K
import endgame as EG

ROM = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
EMU_NAME = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU_NAME)
os.makedirs(SHOTS, exist_ok=True)
fails, count = [], [0]

FLOORS = ['MountMortar1FOutside', 'MountMortar1FInside', 'MountMortar2FInside', 'MountMortarB1F']
ENTRANCES = [('MountMortar1FOutside', 3, 33), ('MountMortar1FOutside', 17, 33), ('MountMortar1FOutside', 37, 33)]
DIRS = K.DIRS
WATER = K.WATER
MB_WATERFALL = 0x13
JUMPS = {0x38: 'RIGHT', 0x39: 'LEFT', 0x3A: 'UP', 0x3B: 'DOWN'}
HOPS = {'HOP_DOWN': 'S', 'HOP_LEFT': 'W', 'HOP_RIGHT': 'E', 'HOP_DOWN_LEFT': 'SW', 'HOP_DOWN_RIGHT': 'SE'}
_SIDES = {0x30: 'E', 0x31: 'W', 0x32: 'N', 0x33: 'S'}
_OUT = {'UP': 'N', 'DOWN': 'S', 'LEFT': 'W', 'RIGHT': 'E'}
_IN = {'UP': 'S', 'DOWN': 'N', 'LEFT': 'E', 'RIGHT': 'W'}


def check(what, ok, got=''):
    count[0] += 1
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got != '' else ''), flush=True)
    if not ok:
        fails.append(what)
    return ok


def map_json(name):
    return json.load(open(os.path.join(ROM, 'data', 'maps', name, 'map.json')))


def behaviours():
    out = {}
    for line in open(os.path.join(ROM, 'include', 'constants', 'metatile_behaviors.h')):
        m = re.match(r'#define (MB_\w+)\s+(0x[0-9A-Fa-f]+|\d+)', line)
        if m:
            out[m.group(1)] = int(m.group(2), 0)
    return out


def crystal_squares(label):
    """Crystal's collision name of every square of a map."""
    from crystal import Crystal
    c = crystal_squares.c = getattr(crystal_squares, 'c', None) or Crystal(
        os.environ.get('POKECRYSTAL', os.path.join(ROM, '.deps', 'pokecrystal')))
    info = c.maps[label]
    coll = c.tileset(info.tileset)['collision']
    data = c.blocks(info)
    out = [[None] * (info.width * 2) for _ in range(info.height * 2)]
    for by in range(info.height):
        for bx in range(info.width):
            b = data[by * info.width + bx]
            cl = coll[b] if b < len(coll) else ['WALL'] * 4
            for qi, (dx, dy) in enumerate(((0, 0), (1, 0), (0, 1), (1, 1))):
                out[by * 2 + dy][bx * 2 + dx] = cl[qi]
    return out


class Floor:
    """One floor as the running game holds it."""
    def __init__(self, e, name):
        self.name = name
        self.json = map_json(name)
        wx = self.json['warp_events'][0]
        warp(e, self.json['id'], wx['x'], wx['y'])
        e.f(30)
        w, h, B = layout_info(e)
        self.w, self.h = w - 15, h - 14
        self.sq = [[B(x + 7, y + 7) for x in range(self.w)] for y in range(self.h)]
        self.warps = {(v['x'], v['y']): (v['dest_map'], int(v['dest_warp_id'])) for v in self.json['warp_events']}
        self.boulders = {(o['x'], o['y']) for o in self.json['object_events'] if 'BOULDER' in o['graphics_id']}
        self.things = [(o['x'], o['y'], o['script']) for o in self.json['object_events']]
        self.hidden = [(b['x'], b['y']) for b in self.json.get('bg_events', []) if b['type'] == 'hidden_item']

    def inside(self, p):
        return 0 <= p[0] < self.w and 0 <= p[1] < self.h

    def beh(self, p):
        return self.sq[p[1]][p[0]][0]

    def solid(self, p):
        return self.sq[p[1]][p[0]][1] != 0


def collision(e, floors):
    MB = behaviours()
    import convert_maps as cm
    for f in floors.values():
        want = crystal_squares(f.name)
        check('%s: size as in Crystal' % f.name, (f.w, f.h) == (len(want[0]), len(want)), (f.w, f.h))
        bad = []
        kinds = {}
        for y in range(f.h):
            for x in range(f.w):
                beh, solid, _ = cm.collision(want[y][x])
                # ledges: Crystal hops off the square before the lip; this engine
                # jumps over the lip itself, so the lip carries the jump
                if want[y][x] in HOPS:
                    beh = 'MB_NORMAL'
                for d, (dx, dy) in (('S', (0, 1)), ('W', (-1, 0)), ('E', (1, 0))):
                    if 0 <= x - dx < f.w and 0 <= y - dy < f.h and d in HOPS.get(want[y - dy][x - dx], ''):
                        beh = {'S': 'MB_JUMP_SOUTH', 'W': 'MB_JUMP_WEST', 'E': 'MB_JUMP_EAST'}[d]
                        break
                got = f.sq[y][x]
                kinds[want[y][x]] = kinds.get(want[y][x], 0) + 1
                if (got[0], got[1] != 0) != (MB[beh], solid):
                    bad.append((x, y, want[y][x], '%02X/%d' % got))
        check('%s: all %d squares collide as in Crystal' % (f.name, f.w * f.h), not bad, bad[:8])
        print('     ' + ', '.join('%s %d' % kv for kv in sorted(kinds.items())))


def reach(e, floors):
    """Flood from the Route 42 entrances with Surf, Waterfall and Strength."""
    ids = {f.json['id']: f for f in floors.values()}
    seen = set(ENTRANCES)
    todo = deque(ENTRANCES)
    while todo:
        name, x, y = todo.popleft()
        f = floors[name]
        p = (x, y)
        if p in f.warps:
            dest, wid = f.warps[p]
            if dest in ids:
                d = ids[dest]
                dw = d.json['warp_events'][wid]
                n = (d.name, dw['x'], dw['y'])
                if n not in seen:
                    seen.add(n)
                    todo.append(n)
        for dname, (dx, dy) in DIRS.items():
            q = (x + dx, y + dy)
            if not f.inside(q):
                continue
            if f.beh(q) in JUMPS:                # a ledge: over the lip, onto the square beyond
                if JUMPS[f.beh(q)] != dname:
                    continue
                q = (q[0] + dx, q[1] + dy)
                if not f.inside(q) or f.solid(q):
                    continue
            elif f.solid(q) or _OUT[dname] in _SIDES.get(f.beh(p), '') or _IN[dname] in _SIDES.get(f.beh(q), ''):
                continue
            n = (name, q[0], q[1])
            if n not in seen:
                seen.add(n)
                todo.append(n)
    for f in floors.values():
        here = {(x, y) for (n, x, y) in seen if n == f.name}
        for (x, y) in f.warps:
            check('%s: warp at %d,%d can be reached' % (f.name, x, y), (x, y) in here)
        for (x, y, script) in f.things:
            near = any((x + dx, y + dy) in here for dx, dy in DIRS.values())
            check('%s: %s at %d,%d can be reached' % (f.name, script.replace(f.name, '').strip('_'), x, y), near)
        for (x, y) in f.hidden:
            near = (x, y) in here or any((x + dx, y + dy) in here for dx, dy in DIRS.values())
            check('%s: hidden item at %d,%d can be reached' % (f.name, x, y), near)
        falls = sum(1 for y in range(f.h) for x in range(f.w) if f.beh((x, y)) == MB_WATERFALL)
        if falls:
            check('%s: the %d waterfall squares can be reached' % (f.name, falls),
                  all((x, y) in here for y in range(f.h) for x in range(f.w) if f.beh((x, y)) == MB_WATERFALL))


def plan(f, start, goals, blocked):
    """Presses from start to a goal square on foot: [(direction, square after it)]."""
    prev = {start: None}
    todo = deque([start])
    while todo:
        p = todo.popleft()
        if p in goals:
            out = []
            while prev[p]:
                p0, d = prev[p]
                out.append((d, p))
                p = p0
            return out[::-1]
        if p in f.warps and p != start:
            continue
        for d, (dx, dy) in DIRS.items():
            q = (p[0] + dx, p[1] + dy)
            if not f.inside(q) or q in blocked:
                continue
            if f.beh(q) in JUMPS:
                if JUMPS[f.beh(q)] != d:
                    continue
                q = (q[0] + dx, q[1] + dy)
                if not f.inside(q) or f.solid(q) or q in blocked:
                    continue
            elif f.solid(q) or f.beh(q) in WATER or f.beh(q) == MB_WATERFALL \
                    or _OUT[d] in _SIDES.get(f.beh(p), '') or _IN[d] in _SIDES.get(f.beh(q), ''):
                continue
            if q not in prev:
                prev[q] = (p, d)
                todo.append(q)
    return None


def walk(e, floors):
    """With the D-pad: from each warp to the item balls and trainers within reach on foot."""
    for f in floors.values():
        done = set()
        objs = {lid: o for lid, o in enumerate(f.json['object_events'], 1)}
        for (wx, wy) in sorted(f.warps):
            for lid, o in objs.items():
                if lid in done or 'BOULDER' in o['graphics_id']:
                    continue
                warp(e, f.json['id'], wx, wy)
                e.f(20)
                blocked = {(x, y) for (l, x, y, g) in K.objects(e) if l != 255} | \
                          {(v['x'], v['y']) for l, v in objs.items() if l not in done or 'BOULDER' in v['graphics_id']}
                goals = {(o['x'] + dx, o['y'] + dy) for dx, dy in DIRS.values()}
                steps = plan(f, K.pos(e), goals, blocked)
                if steps is None:
                    continue
                what = o['script'].replace(f.name, '').strip('_')
                refused = None
                for d, after in steps:
                    for _ in range(4):                # a wild Pokemon or a trainer's challenge
                        K.walk(e, d)                  # can cut a step short: play it, step again
                        if K.busy(e):
                            K.talk(e, press=False)
                            K.wait_idle(e)
                        if K.pos(e) == after:
                            break
                    if K.pos(e) != after:
                        refused = (d, after, K.pos(e))
                        break
                live = {l: (x, y) for (l, x, y, g) in K.objects(e)}
                if refused and lid in live and abs(live[lid][0] - K.pos(e)[0]) + abs(live[lid][1] - K.pos(e)[1]) == 1:
                    done.add(lid)                     # a trainer who came over and fought
                    check('%s: walked from the warp at %d,%d towards %s, who came over to battle'
                          % (f.name, wx, wy, what), True, K.pos(e))
                    continue
                if refused:
                    check('%s: %d steps from the warp at %d,%d to %s' % (f.name, len(steps), wx, wy, what), False, refused)
                    e.shot(os.path.join(SHOTS, 'mount_mortar_fail_%s_%d.png' % (f.name, lid)))
                    continue
                px, py = K.pos(e)
                if abs(px - o['x']) + abs(py - o['y']) == 1:
                    want = {(0, -1): 'UP', (0, 1): 'DOWN', (-1, 0): 'LEFT', (1, 0): 'RIGHT'}[(o['x'] - px, o['y'] - py)]
                    for _ in range(5):                # a wild Pokemon can turn up on the last step
                        if K.busy(e):                 # or while turning: play it, then turn again
                            K.talk(e, press=False)
                            K.wait_idle(e)
                        K.face(e, want)
                        if K.busy(e):
                            continue
                        K.talk(e)
                        K.wait_idle(e)
                        if o['flag'] in ('0', 0) or K.flag(e, o['flag']):
                            break
                done.add(lid)
                got = K.flag(e, o['flag']) if o['flag'] not in ('0', 0) else True
                check('%s: %d steps from the warp at %d,%d to %s at %d,%d, every step taken'
                      % (f.name, len(steps), wx, wy, what, o['x'], o['y']), got, K.pos(e))
        e.shot(os.path.join(SHOTS, 'mount_mortar_walk_%s.png' % f.name))
        print('     %s: %d of %d objects reached on foot (the rest need Surf, Waterfall or Strength: see reach)'
              % (f.name, len(done), len(objs)))


def grid(e):
    g = e.sym['gBackupMapLayout']
    w, h, p = e.r32(g), e.r32(g + 4), e.r32(g + 8)
    return w, h, e.r(p, w * h * 2)


def save(e, floors):
    for f in floors.values():
        w = f.json['warp_events'][-1]
        warp(e, f.json['id'], w['x'], w['y'])
        e.f(60)
        e.shot(os.path.join(SHOTS, 'mount_mortar_save_%s_1.png' % f.name))
        before = (K.map_name(e), K.pos(e), grid(e))
        ok = EG.save_and_continue(e)
        e.f(60)
        e.shot(os.path.join(SHOTS, 'mount_mortar_save_%s_2.png' % f.name))
        after = (K.map_name(e), K.pos(e), grid(e))
        check('%s: save and Continue comes back to the same square' % f.name, ok and before[:2] == after[:2], after[:2])
        check('%s: every square of the map is the same after Continue' % f.name, before[2] == after[2])
        d = [k for k in DIRS if K.path_to(e, K.pos(e)[0] + DIRS[k][0], K.pos(e)[1] + DIRS[k][1])]
        p0 = K.pos(e)
        if d:
            K.walk(e, d[0])
            check('%s: the player can walk on after Continue' % f.name, K.pos(e) != p0, K.pos(e))


def doors(e, floors):
    """In through each of Route 42's three cave mouths and out again, on foot."""
    r42 = map_json('Route42')
    out = floors['MountMortar1FOutside']
    for i, w in enumerate(r42['warp_events']):
        if w['dest_map'] != out.json['id']:
            continue
        inside = out.json['warp_events'][int(w['dest_warp_id'])]
        warp(e, r42['id'], w['x'], w['y'] + 1)
        e.f(30)
        K.walk(e, 'UP')
        for _ in range(60):
            e.f(10)
            if not K.busy(e) and K.map_name(e) != 'MAP_ROUTE42':
                break
        e.f(40)
        check('Route 42 cave mouth at %d,%d leads into Mt. Mortar at %d,%d' % (w['x'], w['y'], inside['x'], inside['y']),
              (K.map_name(e), K.pos(e)) == (out.json['id'], (inside['x'], inside['y'])), (K.map_name(e), K.pos(e)))
        e.shot(os.path.join(SHOTS, 'mount_mortar_door_%d_in.png' % i))
        K.walk(e, 'DOWN')
        for _ in range(60):
            e.f(10)
            if not K.busy(e) and K.map_name(e) == r42['id']:
                break
        e.f(40)
        check('and back out onto Route 42 at %d,%d' % (w['x'], w['y']),
              (K.map_name(e), K.pos(e)[0]) == (r42['id'], w['x']) and K.pos(e)[1] in (w['y'], w['y'] + 1), (K.map_name(e), K.pos(e)))
        e.shot(os.path.join(SHOTS, 'mount_mortar_door_%d_out.png' % i))


SCENES = {'collision': collision, 'reach': reach, 'doors': doors, 'walk': walk, 'save': save}

if __name__ == '__main__':
    e = Emu(save=os.path.join(OUT, 'mount_mortar_%s.sav' % EMU_NAME))
    K.base(e)
    floors = {n: Floor(e, n) for n in FLOORS}
    for scene in sys.argv[1:] or list(SCENES):
        print('== ' + scene, flush=True)
        SCENES[scene](e, floors)
    e.quit()
    print('%d checks, %d failed' % (count[0], len(fails)))
    for f in fails:
        print('  FAIL ' + f)
    sys.exit(1 if fails else 0)
