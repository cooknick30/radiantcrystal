"""Olivine Lighthouse in the Sky Pillar's stone
(porting/crystal_art/lighthouse.py), which keeps Crystal's floor plan square
for square:

- plans: every square of every floor has the collision and the behaviour it
  had in Crystal's layout (read from the files, no game needed);
- ways: every ladder and every pit, stepped onto from the square beside it,
  leads where its warp says; the mat on 1F leads out to Olivine City;
- items: every item ball and the hidden item;
- people: the sailor on 1F and Jasmine on 6F speak;
- saves: save + Continue on every floor.
Exit status 1 on any failure.

    python3 porting/playtest/regress/lighthouse.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/lighthouse.py
"""
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import base, map_name, busy, script, flag, face, has_item, talk  # noqa: E402
import endgame as EG  # noqa: E402
import lab as L  # noqa: E402
from lab import check, where, MAPS  # noqa: E402

REPO = ROMDIR      # (emu's: the repository the ROM was built in)
NAMES = ['OlivineLighthouse%dF' % n for n in range(1, 7)]
FLOORS = ['MAP_OLIVINE_LIGHTHOUSE_%dF' % n for n in range(1, 7)]
STEP = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}
LADDER, MAT, PIT = 0x61, 0x65, 0x66
W, H = 20, 18


def u16s(path):
    d = open(os.path.join(REPO, path), 'rb').read()
    return struct.unpack('<%dH' % (len(d) // 2), d)


OLD = u16s('data/tilesets/secondary/crystal_lighthouse_cave/metatile_attributes.bin')
NEW = u16s('data/tilesets/secondary/em_sky_lighthouse/metatile_attributes.bin')
GRID = {n: u16s('data/layouts/%s/map.bin' % NAMES[n - 1]) for n in range(1, 7)}


def behaviour(n, x, y):
    return NEW[(GRID[n][y * W + x] & 0x3FF) - 640] & 0x1FF if 0 <= x < W and 0 <= y < H else 0


def passable(n, x, y):
    return 0 <= x < W and 0 <= y < H and not (GRID[n][y * W + x] >> 10) & 3


def plain(n, x, y):
    """A square to stand on: floor that is no ladder, pit or mat and has nobody on it."""
    here = {(o['x'], o['y']) for o in MAPS[FLOORS[n - 1]]['object_events']}
    return passable(n, x, y) and behaviour(n, x, y) not in (LADDER, MAT, PIT) and (x, y) not in here


def run(e, body):
    script(e, body + '\treleaseall\n\tend\n')


def quiet(e):
    e.w8(e.sym['sWildEncountersDisabled'], 1)


def place(e, mapc, x, y):
    warp(e, mapc, x, y)
    e.f(40)
    quiet(e)


def settle(e):
    for _ in range(80):
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            break
        e.f(10)
    e.f(40)
    quiet(e)


def beaten(e):
    """Nobody on the way challenges the player: every trainer here counts as beaten."""
    names = set()
    for name in NAMES:
        names |= set(re.findall(r'trainerbattle\w*\s+(TRAINER_\w+)',
                                open(os.path.join(REPO, 'data/maps', name, 'scripts.inc')).read()))
    run(e, ''.join('\tsettrainerflag %s\n' % t for t in sorted(names)))
    return names


def plans(e):
    for n, name in enumerate(NAMES, 1):
        a = u16s('porting/crystal_art/tower_plans/%s.bin' % name)
        b = GRID[n]
        bad = [(i % W, i // W) for i in range(W * H)
               if a[i] & 0xFC00 != b[i] & 0xFC00
               or OLD[(a[i] & 0x3FF) - 640] & 0x1FF != NEW[(b[i] & 0x3FF) - 640] & 0x1FF]
        check('%s: every square keeps Crystal\'s collision and behaviour' % name, not bad, bad[:6])


def ways(e):
    for n in range(1, 7):
        mapc = FLOORS[n - 1]
        for w in MAPS[mapc]['warp_events']:
            x, y = w['x'], w['y']
            kind = behaviour(n, x, y)
            if kind == MAT:                 # the mat out: stood beside, then down
                place(e, mapc, x, y - 1)
                e.f(16, 'DOWN')
                e.f(30, 'DOWN')
                settle(e)
                check('%dF: the mat at (%d,%d) leads out to %s' % (n, x, y, w['dest_map']),
                      map_name(e) == w['dest_map'], where(e))
                continue
            if kind not in (LADDER, PIT):   # (where a pit of the floor above lands)
                continue
            d = next((d for d, (dx, dy) in STEP.items() if plain(n, x - dx, y - dy)), None)
            if d is None:
                check('%dF: a square beside the warp at (%d,%d)' % (n, x, y), False)
                continue
            to = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
            there = w['dest_map'], (to['x'], to['y'])
            place(e, mapc, x - STEP[d][0], y - STEP[d][1])
            e.f(20, d)
            if kind == PIT:                 # (the fall: a pause, the drop, then the floor below)
                e.f(140)
            settle(e)
            check('%dF: the %s at (%d,%d), stepped onto going %s, leads to %s (%d,%d)'
                  % (n, 'ladder' if kind == LADDER else 'pit', x, y, d.lower(), there[0], there[1][0], there[1][1]),
                  where(e) == there, where(e))


def items(e):
    for n in range(1, 7):
        mapc = FLOORS[n - 1]
        things = [(o['x'], o['y'], o['flag'], None) for o in MAPS[mapc]['object_events']
                  if o['graphics_id'] == 'OBJ_EVENT_GFX_ITEM_BALL']
        hidden = [b for b in MAPS[mapc].get('bg_events', []) if b['type'] == 'hidden_item']
        things += [(b['x'], b['y'], None, b['item']) for b in hidden]
        if things:
            run(e, ''.join('\tclearflag %s\n' % f for _, _, f, _ in things if f)
                + ''.join('\tclearflag %s\n' % b['flag'] for b in hidden))
        for x, y, f, item in things:
            d = next((d for d, (dx, dy) in STEP.items() if plain(n, x - dx, y - dy)), None)
            if d is None:
                check('%dF: a square beside the item at (%d,%d)' % (n, x, y), False)
                continue
            place(e, mapc, x - STEP[d][0], y - STEP[d][1])
            face(e, d)
            texts = talk(e)
            got = flag(e, f) if f else has_item(e, item)
            check('%dF: the %s at (%d,%d) is picked up' % (n, 'item ball' if f else 'hidden ' + item, x, y),
                  bool(texts) and got and not busy(e), texts[:1])


def people(e):
    for n, who, at in ((1, 'OBJ_EVENT_GFX_SAILOR', 'UP'), (6, 'OBJ_EVENT_GFX_JASMINE', 'UP')):
        mapc = FLOORS[n - 1]
        o = next(o for o in MAPS[mapc]['object_events'] if o['graphics_id'] == who)
        if o['flag'] != '0':
            run(e, '\tclearflag %s\n' % o['flag'])
        place(e, mapc, o['x'] - STEP[at][0], o['y'] - STEP[at][1])
        face(e, at)
        texts = talk(e)
        check('%dF: %s at (%d,%d) speaks' % (n, who[14:].capitalize(), o['x'], o['y']),
              bool(texts) and not busy(e), texts[:1])


def saves(e):
    for n in range(1, 7):
        mapc = FLOORS[n - 1]
        folk = [(o['x'], o['y']) for o in MAPS[mapc]['object_events']]
        at = next((x, y) for y in range(H) for x in range(W)
                  if plain(n, x, y) and all(abs(x - a) + abs(y - b) > 3 for a, b in folk)
                  and all(plain(n, x + dx, y + dy) or not passable(n, x + dx, y + dy) for dx, dy in STEP.values()))
        place(e, mapc, *at)
        ok = EG.save_and_continue(e)
        quiet(e)
        check('%dF: save + continue at %s' % (n, at), ok and where(e) == (mapc, at), where(e))


STEPS = [plans, ways, items, people, saves]


def main():
    e = Emu(save=OUT + '/lighthouse_save.sav')
    base(e)
    quiet(e)
    beaten(e)
    only = sys.argv[1:]
    for step in STEPS:
        if not only or step.__name__ in only:
            step(e)
    e.quit()
    print('%d failures' % len(L.fails))
    sys.exit(1 if L.fails else 0)


if __name__ == '__main__':
    main()
