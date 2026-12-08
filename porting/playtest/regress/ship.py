"""The Fast Ship on FireRed's S.S. Anne (frlg_ship.py).

1F: boarding at Olivine (the sailor beside the door lets the player in and
steps in front of it), the worried gentleman's scene from each of the three
squares below the passage, every doorway and door into its cabin and back,
the stairs, the captain's corridor (cut off from the rest: its door and its
own stairs), the two sailors, and leaving by the sailor at the door from
below him, from his left and from his right.
The first trip played through: the sailor who bars B1F's right wing on either
square, his lazy mate found in his cabin (from two sides: both ways out), the
way through B1F to the captain's corridor, the girl in the captain's cabin,
the scene in her grandfather's cabin, the METAL COAT, docking, the gangway.
Every passenger of each of the three trips walked to from his room's door and
talked to, a trainer's sight in a north and in a south cabin, the bed, the
bins, the square a blacked-out player wakes on.
Screenshots go to out/regress/<emu>/ship/. Exit status 1 on any failure.

    python3 porting/playtest/regress/ship.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/ship.py
"""
import glob
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from kanto import (objects, templates, base, pos, map_name, goto, talk, talk_to, wait_idle, busy, script, flag, var,
                   walk, face, warp, const)  # noqa: E402
import lab as L  # noqa: E402
from lab import check, where, MAPS, push  # noqa: E402

SHOTS = os.path.join(OUT, 'regress', L.EMU, 'ship')
os.makedirs(SHOTS, exist_ok=True)
F1 = 'MAP_FAST_SHIP_1F'
B1 = 'MAP_FAST_SHIP_B1F'
CN, CW, CE = ('MAP_FAST_SHIP_CABINS_' + n for n in ('NNW_NNE_NE', 'SW_SSW_NW', 'SE_SSE_CAPTAINS_CABIN'))
TRIPS = ['FLAG_FAST_SHIP_PASSENGERS_' + n for n in ('FIRST_TRIP', 'EASTBOUND', 'WESTBOUND')]
LAYOUTS = {l['id']: l for l in json.load(open(ROMDIR + '/data/layouts/layouts.json'))['layouts'] if l}
STEP = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}


def floor(mapc, x, y):
    lay = LAYOUTS[MAPS[mapc]['layout']]
    d = open(os.path.join(ROMDIR, lay['blockdata_filepath']), 'rb').read()
    g = struct.unpack('<%dH' % (len(d) // 2), d)
    w, h = lay['width'], lay['height']
    return 0 <= x < w and 0 <= y < h and not g[y * w + x] & 0xC00


def beside(mapc, x, y):
    for d, (dx, dy) in STEP.items():
        if floor(mapc, x - dx, y - dy):
            return (x - dx, y - dy), d
    return None, None


def trainers():
    out = set()
    for mapc in (B1, CN, CW, CE):
        out |= set(re.findall(r'\bTRAINER_[A-Z0-9_]+', open(os.path.join(
            ROMDIR, 'data/maps', MAPS[mapc]['name'], 'scripts.inc')).read()))
    return sorted(out)
LOG = lambda s: None  # noqa: E731


def state(name):
    return os.path.join(OUT, 'ship_%s_%s.ss' % (name, L.EMU))


def people(e):
    return {o[0]: tuple(o[1:3]) for o in objects(e)}


def board(e):
    """Olivine's gangway, first trip."""
    warp(e, 'MAP_OLIVINE_PORT', 7, 17)
    walk(e, 'UP', 2)
    talk(e, press=False, log=LOG)
    for _ in range(60):
        if map_name(e) == F1 and not busy(e):
            break
        e.f(10)
    e.f(30)


def boarding(e):
    board(e)
    check('1F: boarded, below the sailor', where(e) == (F1, (27, 3)) and not busy(e), where(e))
    check('1F: the sailor stands in front of the door again', people(e).get(1) == (27, 2), people(e))
    check('1F: first trip: the gentleman waits for the player', var(e, 'VAR_SCENE_FAST_SHIP_1F') ==
          const('SCENE_FASTSHIP1F_MEET_GRANDPA'), var(e, 'VAR_SCENE_FAST_SHIP_1F'))
    e.shot(os.path.join(SHOTS, 'boarded.png'))
    e.ss(state('boarded'))
    # nobody gets past the sailor onto the door
    for x in (26, 28):
        goto(e, x, 2)
        push(e, 'UP')
        check('1F: no way onto the door from (%d,2)' % x, where(e) == (F1, (x, 2)), where(e))


def gentleman(e):
    for x in (26, 27, 28):
        e.ls(state('boarded')); e.f(5)
        goto(e, x, 7)
        e.f(20, 'DOWN')
        e.f(60)
        e.shot(os.path.join(SHOTS, 'gentleman_%d.png' % x))
        for _ in range(40):
            if not busy(e):
                break
            e.press('A', 2, 30)
        e.f(30)
        check('1F: the gentleman runs into the player at (%d,8) and off to the right wing' % x,
              where(e) == (F1, (x + 1, 8)) and not busy(e) and 4 not in people(e)
              and var(e, 'VAR_SCENE_FAST_SHIP_1F') == const('SCENE_FASTSHIP1F_NOOP')
              and flag(e, 'FLAG_FAST_SHIP_1F_GENTLEMAN'),
              (where(e), people(e)))
    e.ss(state('met'))


def through(e, n, how):
    """Warp n of 1F: there by `how` ('DOWN' doorway, 'UP' door, 'LEFT'/'RIGHT' stairs) and back."""
    w = MAPS[F1]['warp_events'][n]
    x, y = w['x'], w['y']
    if how == 'DOWN':
        goto(e, x, y)
        stand = (x, y)
    elif how == 'UP':
        goto(e, x, y + 1)
        stand = (x, y + 1)
    else:
        goto(e, x + (1 if how == 'LEFT' else -1), y)
        stand = (x, y)          # stairs set the player down on their own square
    for _ in range(3):
        if map_name(e) != F1:
            break
        push(e, how, 40)
    e.f(40)
    there = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
    check('1F: warp %d at (%d,%d) leads to %s' % (n, x, y, w['dest_map']), map_name(e) == w['dest_map'], where(e))
    if map_name(e) != w['dest_map']:
        return
    e.shot(os.path.join(SHOTS, 'warp%d_there.png' % n))
    back = {'DOWN': 'UP', 'UP': 'DOWN', 'LEFT': 'RIGHT', 'RIGHT': 'LEFT'}[how]
    # back the way the far side leaves: its own door, mat or stairs
    for d in (back, 'UP', 'DOWN', 'LEFT', 'RIGHT'):
        if map_name(e) == F1:
            break
        goto(e, *pos(e))
        push(e, d, 40)
        e.f(40)
    check('1F: and back from there beside warp %d' % n, where(e) == (F1, stand) and not busy(e), where(e))


def doors(e):
    e.ls(state('met')); e.f(5)
    for n in (1, 2, 3, 4):
        through(e, n, 'DOWN')
    for n in (5, 6, 7, 8):
        through(e, n, 'UP')
    through(e, 11, 'LEFT')
    # the captain's corridor: not reachable from the rest of the deck
    try:
        goto(e, 3, 20)
        reached = pos(e) == (3, 20)
    except Exception:
        reached = False
    check('1F: the captain\'s corridor is cut off from the deck', not reached, where(e))
    warp(e, F1, 2, 20)
    e.shot(os.path.join(SHOTS, 'captains_corridor.png'))
    through(e, 9, 'UP')
    through(e, 10, 'RIGHT')


def sailors(e):
    e.ls(state('met')); e.f(5)
    for lid in (2, 3):
        for _ in range(4):          # sailor 3 walks about: he may step away as the player turns to him
            t = talk_to(e, lid)
            if t:
                break
        check('1F: sailor %d talks' % lid, bool(t) and not busy(e), t[:1])


def leave(e):
    for x, y, d in ((27, 3, 'UP'), (26, 2, 'RIGHT'), (28, 2, 'LEFT')):
        e.ls(state('met')); e.f(5)
        script(e, '\tsetflag FLAG_FAST_SHIP_HAS_ARRIVED\n\tsetflag FLAG_FAST_SHIP_FOUND_GIRL\n\treleaseall\n\tend\n')
        goto(e, x, y)
        face(e, d)
        talk(e, log=LOG)
        for _ in range(60):
            if map_name(e) != F1 and not busy(e):
                break
            e.f(10)
        check('1F: the sailor lets the player out from (%d,%d)' % (x, y), map_name(e) == 'MAP_VERMILION_PORT', where(e))


def stairs(e, here, x, y, d, there, at):
    """Onto the stairs at (x,y) pressing d."""
    goto(e, x - STEP[d][0], y - STEP[d][1])
    for _ in range(3):
        if map_name(e) != here:
            break
        push(e, d, 40)
    e.f(40)
    check('%s: the stairs at (%d,%d) lead to %s %s' % (here[4:], x, y, there[4:], at),
          where(e) == (there, at) and not busy(e), where(e))


def lazy_sailor(e, side):
    """Found in the bottom cabin of the north cabins: he battles, then leaves by the door."""
    top = MAPS[CN]['warp_events'][2]['y'] - 1
    lid = 5
    x, y = MAPS[CN]['object_events'][lid - 1]['x'], MAPS[CN]['object_events'][lid - 1]['y']
    check('north cabins: the lazy sailor is in', people(e).get(lid) is not None, people(e))
    dx, dy = STEP[side]
    goto(e, x - dx, y - dy)
    for _ in range(20):            # he looks around: wait until he stands still on his square
        if people(e).get(lid) == (x, y):
            break
        e.f(10)
    face(e, side)
    t = talk(e, log=LOG)
    e.f(30)
    check('north cabins: the lazy sailor battles and leaves, talked to facing %s' % side,
          any('<BATTLE' in s for s in t) and lid not in people(e) and not busy(e)
          and flag(e, 'FLAG_FAST_SHIP_LAZY_SAILOR')
          and var(e, 'VAR_SCENE_FAST_SHIP_B1F') == const('SCENE_FASTSHIPB1F_NOOP'), (t[:1], people(e)))
    return top


def story(e):
    """The first trip from the gentleman on."""
    e.ls(state('met')); e.f(5)
    w = MAPS[F1]['warp_events']
    stairs(e, F1, w[11]['x'], w[11]['y'], 'LEFT', B1, (35, 4))
    # the sailor on duty bars whichever of the wing's two squares the player comes down on
    for x in (35, 36, 35):
        goto(e, x, 6)
        e.f(60)
        for _ in range(30):
            if not busy(e):
                break
            e.f(10)
        got = sorted(v for k, v in people(e).items() if k in (1, 2))
        check('B1F: the sailor bars (%d,7) when the player stands above it' % x, got == [(x, 7)] and not busy(e), got)
        push(e, 'DOWN', 30)
        check('B1F: no way past him from (%d,6)' % x, where(e) == (B1, (x, 6)), where(e))
    e.shot(os.path.join(SHOTS, 'b1f_sailor.png'))
    face(e, 'DOWN')
    t = talk(e, log=LOG)
    check('B1F: the sailor asks for his mate', bool(t) and not busy(e), t[:1])
    try:
        goto(e, 30, 14)
        reached = pos(e) == (30, 14)
    except Exception:
        reached = False
    check('B1F: the corridor cannot be reached yet', not reached, where(e))
    stairs(e, B1, 35, 4, 'RIGHT', F1, (w[11]['x'], w[11]['y']))
    # the lazy sailor: in the third north cabin (1F's warp 3)
    goto(e, w[3]['x'], w[3]['y'])
    push(e, 'DOWN', 40); e.f(40)
    check('1F: the doorway to the lazy sailor\'s cabin', map_name(e) == CN, where(e))
    e.ss(state('lazy'))
    lazy_sailor(e, 'RIGHT')
    e.ls(state('lazy')); e.f(5)
    lazy_sailor(e, 'DOWN')
    push(e, 'UP', 5)
    goto(e, MAPS[CN]['warp_events'][2]['x'], MAPS[CN]['warp_events'][2]['y'] + 1)
    push(e, 'UP', 40); e.f(40)
    check('north cabins: out by the door', where(e) == (F1, (w[3]['x'], w[3]['y'])), where(e))
    stairs(e, F1, w[11]['x'], w[11]['y'], 'LEFT', B1, (35, 4))
    goto(e, 30, 14)
    check('B1F: past the sailor now', where(e) == (B1, (30, 14)) and not busy(e), where(e))
    stairs(e, B1, 3, 14, 'LEFT', F1, (w[10]['x'], w[10]['y']))
    goto(e, w[9]['x'], w[9]['y'] + 1)
    push(e, 'UP', 40); e.f(40)
    out = MAPS[CE]['warp_events'][4]
    check('1F: the captain\'s door', where(e) == (CE, (out['x'], out['y'])) and not busy(e), where(e))
    e.shot(os.path.join(SHOTS, 'captain.png'))
    for b in MAPS[CE]['bg_events']:
        sq, d = beside(CE, b['x'], b['y'])
        goto(e, *sq); face(e, d)
        t = talk(e)
        check('captain\'s cabin: the bin at (%d,%d)' % (b['x'], b['y']), bool(t) and not busy(e), t[:1])
    e.ss(state('captain'))
    t = talk_to(e, 4, log=LOG)
    e.f(30)
    mat = MAPS[CE]['warp_events'][2]
    got = (where(e), people(e).get(2), people(e).get(3))
    check('the girl is taken to her grandfather: the player on the mat, he steps up, she beside him',
          got == ((CE, (mat['x'], mat['y'])), (mat['x'], mat['y'] - 1), (mat['x'] + 1, mat['y'] - 2)) and not busy(e)
          and 4 not in people(e), got)
    check('... the METAL COAT, and the ship docks', has('ITEM_METAL_COAT', e) and flag(e, 'FLAG_FAST_SHIP_HAS_ARRIVED')
          and flag(e, 'FLAG_FAST_SHIP_FOUND_GIRL'), t[-2:])
    e.shot(os.path.join(SHOTS, 'grandfather.png'))
    for lid in (2, 3):
        for _ in range(4):          # sailor 3 walks about: he may step away as the player turns to him
            t = talk_to(e, lid)
            if t:
                break
        check('grandfather\'s cabin: object %d talks afterwards' % lid, bool(t) and not busy(e), t[:1])
    # the captain, now that the girl no longer stands between him and the room
    warp(e, CE, out['x'], out['y'])
    t = talk_to(e, 1)
    check('captain\'s cabin: the captain talks', bool(t) and not busy(e) and 4 not in people(e), t[:1])
    warp(e, CE, mat['x'], mat['y'] - 1)
    goto(e, mat['x'], mat['y'])
    push(e, 'DOWN', 40); e.f(40)
    check('grandfather\'s cabin: out over the mat', where(e) == (F1, (w[8]['x'], w[8]['y'] + 1)), where(e))
    goto(e, 27, 3)
    face(e, 'UP')
    talk(e, log=LOG)
    for _ in range(60):
        if map_name(e) != F1 and not busy(e):
            break
        e.f(10)
    check('1F: down the gangway at Vermilion', map_name(e) == 'MAP_VERMILION_PORT', where(e))


def has(item, e):
    from kanto import has_item
    return has_item(e, item)


def room_door(mapc, o):
    """Where the player comes into the room object o is in."""
    if mapc == B1:
        return (35, 5)
    w = min(MAPS[mapc]['warp_events'], key=lambda w: abs(w['y'] - o['y']) + (100 if w['y'] > o['y'] + 6 else 0))
    lay = LAYOUTS[MAPS[mapc]['layout']]
    d = open(os.path.join(ROMDIR, lay['blockdata_filepath']), 'rb').read()
    door = w['y'] + 1 < lay['height'] and floor(mapc, w['x'], w['y'] + 1)
    return (w['x'], w['y'] + 1) if door else (w['x'], w['y'])


def passengers(e):
    e.ls(state('met')); e.f(5)
    body = ['\tsettrainerflag ' + t for t in trainers()]
    body += ['\tsetvar VAR_SCENE_FAST_SHIP_B1F, SCENE_FASTSHIPB1F_NOOP']
    script(e, '\n'.join(body) + '\n\treleaseall\n\tend\n')
    for trip in TRIPS:
        script(e, ''.join('\t%s %s\n' % ('clearflag' if f == trip else 'setflag', f) for f in TRIPS)
               + '\treleaseall\n\tend\n')
        for mapc in (B1, CN, CW, CE):
            name = MAPS[mapc]['name']
            for lid, o in enumerate(MAPS[mapc]['object_events'], 1):
                if o['flag'] != trip:
                    continue
                warp(e, mapc, *room_door(mapc, o))
                texts = []
                for _ in range(3):
                    try:
                        texts = talk_to(e, lid)
                    except RuntimeError as err:
                        print('     ' + str(err))
                    if texts:
                        break
                check('%s, %s: walk from the door to object %d at (%d,%d) and talk'
                      % (name, trip[26:].lower(), lid, o['x'], o['y']),
                      bool(texts) and not busy(e) and not any('<BATTLE' in t for t in texts), texts[:1])
            if mapc != B1 and trip == TRIPS[0]:
                e.shot(os.path.join(SHOTS, name + '.png'))


def sight(e):
    """A trainer not yet beaten sees the player coming in: north cabin (Noland), south cabin (Colin)."""
    for mapc, n, trainer, d in ((CN, 1, 'TRAINER_HIKER_NOLAND', 'RIGHT'), (CE, 0, 'TRAINER_POKEFAN_M_COLIN', 'UP')):
        e.ls(state('met')); e.f(5)
        script(e, '\tcleartrainerflag %s\n' % trainer
               + ''.join('\t%s %s\n' % ('clearflag' if f == TRIPS[0] else 'setflag', f) for f in TRIPS)
               + '\treleaseall\n\tend\n')
        w = MAPS[mapc]['warp_events'][n]
        there = MAPS[F1]['warp_events'][int(w['dest_warp_id'])]
        if d == 'UP':           # in over the mat from 1F's door
            warp(e, F1, there['x'], there['y'] + 1)
            push(e, 'UP', 40)
        else:                   # in by the door from 1F's doorway
            warp(e, F1, there['x'], there['y'] - 1)
            push(e, 'DOWN', 40)
        e.f(40)
        check('%s: in from 1F' % MAPS[mapc]['name'], map_name(e) == mapc and not busy(e), where(e))
        walk(e, d, 1)
        t = talk(e, press=False, log=LOG)
        from kanto import beaten
        check('%s: %s sees the player and battles' % (MAPS[mapc]['name'], trainer),
              any('<BATTLE' in s for s in t) and beaten(e, trainer) and not busy(e), t[:1])


def bed(e):
    e.ls(state('met')); e.f(5)
    for b in MAPS[CW]['bg_events']:
        for d, (dx, dy) in STEP.items():
            sq = (b['x'] - dx, b['y'] - dy)
            if not floor(CW, *sq) or any((s['x'], s['y']) == sq for s in MAPS[CW]['bg_events']):
                continue
            warp(e, CW, *sq)
            face(e, d)
            t = talk(e)
            check('north-west cabin: the bed at (%d,%d), slept in from %s' % (b['x'], b['y'], sq),
                  len(t) >= 2 and not busy(e) and where(e) == (CW, sq), t[:1])
    e.shot(os.path.join(SHOTS, 'bed.png'))
    src = open(os.path.join(ROMDIR, 'src/data/heal_locations.h')).read()
    x, y = map(int, re.search(r'HEAL_LOCATION_FAST_SHIP_CABINS_SW_SSW_NW - 1\] = \{[^,]+,[^,]+, (\d+), (\d+)\}', src).groups())
    check('north-west cabin: a blacked-out player wakes beside the bed at (%d,%d)' % (x, y),
          floor(CW, x, y) and any(abs(b['x'] - x) + abs(b['y'] - y) == 1 for b in MAPS[CW]['bg_events']), (x, y))
    # B1F's bins
    script(e, '\tsetvar VAR_SCENE_FAST_SHIP_B1F, SCENE_FASTSHIPB1F_NOOP\n\treleaseall\n\tend\n')
    for b in MAPS[B1]['bg_events']:
        sq, d = beside(B1, b['x'], b['y'])
        warp(e, B1, *sq)
        face(e, d)
        t = talk(e)
        check('B1F: the bin at (%d,%d)' % (b['x'], b['y']), bool(t) and not busy(e), t[:1])
        push(e, d, 20)
        check('B1F: the bin at (%d,%d) is solid' % (b['x'], b['y']), where(e) == (B1, sq), where(e))


def main():
    e = Emu(save=OUT + '/ship_save.sav')
    base(e)
    only = sys.argv[1:]
    for fn in (boarding, gentleman, doors, sailors, leave, story, passengers, sight, bed):
        if not only or fn.__name__ in only or fn in (boarding, gentleman):
            fn(e)
    e.quit()
    print('%d failures' % len(L.fails))
    sys.exit(1 if L.fails else 0)


if __name__ == '__main__':
    main()
