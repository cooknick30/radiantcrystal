"""The Tin Tower and the Burned Tower's 1F in the pagoda's art
(porting/crystal_art/tin_tower.py), which keeps Crystal's floor plan square
for square:

- plans: every square of every floor has the collision and the behaviour it
  had in Crystal's layout (read from the files, no game needed);
- stairs: every stairway and warp mat, stepped onto from the square beside
  it, leads where its warp says; 1F's stairs are not there without the
  Rainbow Wing and are there with it;
- ledges: every ledge is hopped from its high side and stops the player on
  its low side;
- items: every item ball and hidden item, a sage on 1F;
- saves: save + Continue on every floor;
- pillar: the pillar sways on every floor;
- burned: the Burned Tower's item, a save there, its way out;
- roof: the roof's squares are Crystal's, the stairs up and down, the deck's
  rails, a save there, Ho-Oh's battle starts.
Exit status 1 on any failure.

    python3 porting/playtest/regress/tin_tower.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/tin_tower.py
"""
import os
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
FLOORS = ['MAP_TIN_TOWER_%dF' % n for n in range(1, 10)]
STEP = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}
BACK = {'UP': 'DOWN', 'DOWN': 'UP', 'LEFT': 'RIGHT', 'RIGHT': 'LEFT'}
JUMP = {0x38: 'RIGHT', 0x39: 'LEFT', 0x3B: 'DOWN'}        # MB_JUMP_EAST, _WEST, _SOUTH
WARPS = (0x61, 0x65, 0x67)                                # ladder, arrow mat, warp pad
SAVE_AT = {1: (9, 13), 2: (9, 3), 3: (10, 15), 4: (3, 5), 5: (3, 5), 6: (3, 10), 7: (3, 10), 8: (3, 5), 9: (8, 9)}


def u16s(path):
    d = open(os.path.join(REPO, path), 'rb').read()
    return struct.unpack('<%dH' % (len(d) // 2), d)


def floor_file(n):
    """(Crystal's plan, the layout now) of floor n: rows of block values."""
    a = u16s('porting/crystal_art/tower_plans/TinTower%dF.bin' % n)
    b = u16s('data/layouts/TinTower%dF/map.bin' % n)
    return [a[y * 20:y * 20 + 20] for y in range(18)], [b[y * 20:y * 20 + 20] for y in range(18)]


OLD = u16s('data/tilesets/secondary/crystal_tower_cave/metatile_attributes.bin')
NEW = u16s('data/tilesets/secondary/johto_tin_tower/metatile_attributes.bin')


def behaviour(n, x, y):
    g = floor_file(n)[1]
    return NEW[(g[y][x] & 0x3FF) - 640] & 0x1FF if 0 <= x < 20 and 0 <= y < 18 else 0


def passable(n, x, y):
    g = floor_file(n)[1]
    return 0 <= x < 20 and 0 <= y < 18 and not (g[y][x] >> 10) & 3


def plain(n, x, y):
    """A square to stand on: floor that is no stairs, mat or ledge and has nobody on it."""
    here = {(o['x'], o['y']) for o in MAPS[FLOORS[n - 1]]['object_events']}
    return passable(n, x, y) and behaviour(n, x, y) not in WARPS + tuple(JUMP) and (x, y) not in here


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


def plans(e):
    burned = u16s('data/tilesets/secondary/cd_pagoda_burned/metatile_attributes.bin')
    for name, new in [('TinTower%dF' % n, NEW) for n in range(1, 10)] + [('BurnedTower1F', burned)]:
        a = u16s('porting/crystal_art/tower_plans/%s.bin' % name)
        b = u16s('data/layouts/%s/map.bin' % name)
        bad = [(i % 20, i // 20) for i in range(360)
               if a[i] & 0xFC00 != b[i] & 0xFC00
               or OLD[(a[i] & 0x3FF) - 640] & 0x1FF != new[(b[i] & 0x3FF) - 640] & 0x1FF]
        check('%s: every square keeps Crystal\'s collision and behaviour' % name, not bad, bad[:6])


def burned(e):
    """The Burned Tower's 1F (the hole and the ladder have their own test, burned_tower.py)."""
    mapc = 'MAP_BURNED_TOWER_1F'
    run(e, '\tsetvar VAR_SCENE_BURNED_TOWER_1F, SCENE_BURNEDTOWER1F_NOOP\n\tsetflag FLAG_HOLE_IN_BURNED_TOWER\n')
    for o in MAPS[mapc]['object_events']:
        if o['script'] == 'BurnedTower1FHPUp':
            run(e, '\tclearflag %s\n' % o['flag'])
            g = u16s('data/layouts/BurnedTower1F/map.bin')
            d = next(d for d, (dx, dy) in STEP.items()
                     if not (g[(o['y'] - dy) * 20 + o['x'] - dx] >> 10) & 3)
            place(e, mapc, o['x'] - STEP[d][0], o['y'] - STEP[d][1])
            face(e, d)
            texts = talk(e)
            check('Burned Tower 1F: the HP Up at (%d,%d) is picked up' % (o['x'], o['y']),
                  bool(texts) and flag(e, o['flag']) and not busy(e), texts[:1])
    place(e, mapc, 9, 13)
    ok = EG.save_and_continue(e)
    quiet(e)
    check('Burned Tower 1F: save + continue at (9,13)', ok and where(e) == (mapc, (9, 13)), where(e))
    place(e, mapc, 9, 14)
    e.f(16, 'DOWN')
    e.f(30, 'DOWN')
    settle(e)
    check('Burned Tower 1F: the mat at (9,15) leads out to Ecruteak', map_name(e) == 'MAP_ECRUTEAK_CITY', where(e))


def stairs(e):
    run(e, '\tsetflag FLAG_GOT_RAINBOW_WING\n\tsetvar VAR_SCENE_TIN_TOWER_1F, SCENE_TINTOWER1F_NOOP\n')
    for n in range(1, 10):
        mapc = FLOORS[n - 1]
        for w in MAPS[mapc]['warp_events']:
            x, y = w['x'], w['y']
            if behaviour(n, x, y) == 0x65:          # the mat out: stood on, then down
                place(e, mapc, x, y - 1)
                e.f(16, 'DOWN')
                e.f(30, 'DOWN')
                settle(e)
                check('%dF: the mat at (%d,%d) leads out to %s' % (n, x, y, w['dest_map']),
                      map_name(e) == w['dest_map'], where(e))
                continue
            d = next((d for d, (dx, dy) in STEP.items() if plain(n, x - dx, y - dy)), None)
            if d is None:
                check('%dF: a square beside the warp at (%d,%d)' % (n, x, y), False)
                continue
            there = w['dest_map'], (MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]['x'],
                                    MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]['y'])
            place(e, mapc, x - STEP[d][0], y - STEP[d][1])
            e.f(20, d)
            settle(e)
            check('%dF: the %s at (%d,%d), stepped onto going %s, leads to %s (%d,%d)'
                  % (n, 'warp mat' if behaviour(n, x, y) == 0x67 else 'stairs', x, y, d.lower(), there[0],
                     there[1][0], there[1][1]), where(e) == there, where(e))
    run(e, '\tclearflag FLAG_GOT_RAINBOW_WING\n')
    place(e, FLOORS[0], 10, 3)
    e.f(20, 'UP')
    settle(e)
    check('1F: without the Rainbow Wing there are no stairs at (10,2), only floor', where(e) == (FLOORS[0], (10, 2)),
          where(e))
    run(e, '\tsetflag FLAG_GOT_RAINBOW_WING\n')


def ledges(e):
    for n in range(1, 10):
        mapc = FLOORS[n - 1]
        for y in range(18):
            for x in range(20):
                d = JUMP.get(behaviour(n, x, y))
                if not d:
                    continue
                dx, dy = STEP[d]
                high, low = (x - dx, y - dy), (x + dx, y + dy)
                if plain(n, *high) and passable(n, *low):
                    place(e, mapc, *high)
                    e.f(20, d)
                    e.f(50)
                    check('%dF: the ledge at (%d,%d) is hopped %s from %s to %s' % (n, x, y, d.lower(), high, low),
                          where(e) == (mapc, low) and not busy(e), where(e))
                if plain(n, *low):
                    place(e, mapc, *low)
                    e.f(20, BACK[d])
                    e.f(30)
                    check('%dF: the ledge at (%d,%d) stops the player coming from %s' % (n, x, y, low),
                          where(e) == (mapc, low), where(e))


def items(e):
    for n in range(1, 10):
        mapc = FLOORS[n - 1]
        things = [(o['x'], o['y'], o['flag'], None) for o in MAPS[mapc]['object_events']
                  if o['flag'].startswith('FLAG_TIN_TOWER_%dF' % n) and n > 1]
        things += [(b['x'], b['y'], None, b['item']) for b in MAPS[mapc].get('bg_events', [])
                   if b['type'] == 'hidden_item']
        if things:
            run(e, ''.join('\tclearflag %s\n' % f for _, _, f, _ in things if f)
                + ''.join('\tclearflag %s\n' % b['flag'] for b in MAPS[mapc].get('bg_events', [])
                          if b['type'] == 'hidden_item'))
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
    run(e, '\tclearflag FLAG_TIN_TOWER_1F_WISE_TRIO_2\n')
    place(e, FLOORS[0], 9, 2)
    face(e, 'UP')
    texts = talk(e)
    check('1F: the sage at (9,1) speaks', bool(texts) and not busy(e), texts[:1])


def saves(e):
    for n in range(1, 10):
        at = SAVE_AT[n]
        if not plain(n, *at):
            check('%dF: %s is a square to save on' % (n, at), False)
            continue
        place(e, FLOORS[n - 1], *at)
        ok = EG.save_and_continue(e)
        quiet(e)
        check('%dF: save + continue at %s' % (n, at), ok and where(e) == (FLOORS[n - 1], at), where(e))


def pillar(e):
    first, count = 0x06000000 + (640 + 1) * 32, 17
    for n in range(1, 10):
        place(e, FLOORS[n - 1], *SAVE_AT[n])
        e.f(60)
        seen = []
        for _ in range(16):
            e.f(16)
            seen.append(bytes(e.r(first, count * 32)))
        check('%dF: the pillar sways (5 different drawings, the same 8 steps round and round)' % n,
              len(set(seen)) == 5 and seen[:8] == seen[8:], len(set(seen)))


def roof(e):
    """The roof: Crystal's squares, the way up and down, the deck's edges, a save, Ho-Oh."""
    mapc, w = 'MAP_TIN_TOWER_ROOF', 20
    old = u16s('data/tilesets/secondary/crystal_tower_out_g15/metatile_attributes.bin')
    new = u16s('data/tilesets/secondary/johto_tin_tower_roof/metatile_attributes.bin')
    a = u16s('porting/crystal_art/tower_plans/TinTowerRoof.bin')
    b = u16s('data/layouts/TinTowerRoof/map.bin')
    bad = [(i % w, i // w) for i in range(len(a))
           if a[i] & 0xFC00 != b[i] & 0xFC00 or old[(a[i] & 0x3FF) - 640] & 0x1FF != new[(b[i] & 0x3FF) - 640] & 0x1FF]
    check('Roof: every square keeps Crystal\'s collision and behaviour', len(a) == len(b) and not bad, bad[:6])
    deck = {(i % w, i // w) for i in range(len(b)) if not (b[i] >> 10) & 3}
    check('Roof: the deck is Crystal\'s walk, two squares wide from (8,5) to (9,13)',
          deck == {(x, y) for x in (8, 9) for y in range(5, 14)}, sorted(deck)[:4])
    run(e, '\tsetflag FLAG_GOT_RAINBOW_WING\n\tsetvar VAR_SCENE_TIN_TOWER_1F, SCENE_TINTOWER1F_NOOP\n'
           '\tsetflag FLAG_TIN_TOWER_ROOF_HO_OH\n')
    up = next(v for v in MAPS['MAP_TIN_TOWER_9F']['warp_events'] if v['dest_map'] == mapc)
    d = next(d for d, (dx, dy) in STEP.items() if plain(9, up['x'] - dx, up['y'] - dy))
    place(e, 'MAP_TIN_TOWER_9F', up['x'] - STEP[d][0], up['y'] - STEP[d][1])
    e.f(20, d)
    settle(e)
    check('9F: the stairs at (%d,%d) lead up to the roof (9,13)' % (up['x'], up['y']), where(e) == (mapc, (9, 13)),
          where(e))
    for at, d in (((9, 12), 'DOWN'), ((8, 13), 'RIGHT')):
        place(e, mapc, *at)
        e.f(20, d)
        e.f(60)
        settle(e)
        check('Roof: the way down at (9,13), stepped onto going %s, leads to 9F (%d,%d)' % (d.lower(), up['x'], up['y']),
              where(e) == ('MAP_TIN_TOWER_9F', (up['x'], up['y'])), where(e))
    for at, d in (((8, 8), 'LEFT'), ((9, 8), 'RIGHT'), ((8, 5), 'UP'), ((9, 5), 'UP'), ((8, 13), 'DOWN')):
        place(e, mapc, *at)
        e.f(24, d)
        e.f(20)
        check('Roof: the rail stops the player going %s from %s' % (d.lower(), at), where(e) == (mapc, at), where(e))
    place(e, mapc, 8, 5)
    e.f(16 * 9 + 8, 'DOWN')
    e.f(20)
    check('Roof: the deck is walked from end to end', where(e) == (mapc, (8, 13)), where(e))
    place(e, mapc, 8, 9)
    ok = EG.save_and_continue(e)
    quiet(e)
    check('Roof: save + continue at (8,9)', ok and where(e) == (mapc, (8, 9)), where(e))
    run(e, '\tadditem ITEM_RAINBOW_WING\n\tclearflag FLAG_FOUGHT_HO_OH\n\tclearflag FLAG_TIN_TOWER_ROOF_HO_OH\n')
    place(e, mapc, 9, 6)
    face(e, 'UP')
    e.f(8, 'A')
    seen = False
    for _ in range(120):
        e.f(10, 'A')
        e.f(6)
        if e.r8(e.sym['gMain'] + 0x439) & 2:
            seen = True
            break
    species = e.r16(e.sym['gBattleMons'] + 0x58) if seen else 0
    check('Roof: Ho-Oh stands at (9,5) and a talk from (9,6) starts its battle', seen, species)


STEPS = [plans, stairs, ledges, items, saves, pillar, burned, roof]


def main():
    e = Emu(save=OUT + '/tin_tower_save.sav')
    base(e)
    quiet(e)
    only = sys.argv[1:]
    for step in STEPS:
        if not only or step.__name__ in only:
            step(e)
    e.quit()
    print('%d failures' % len(L.fails))
    sys.exit(1 if L.fails else 0)


if __name__ == '__main__':
    main()
