"""The Fast Ship on FireRed's S.S. Anne (frlg_ship.py).

1F: boarding at Olivine (the sailor beside the door lets the player in and
steps in front of it), the worried gentleman's scene from each of the three
squares below the passage, every doorway and door into its cabin and back,
the stairs, the captain's corridor (cut off from the rest: its door and its
own stairs), the two sailors, and leaving by the sailor at the door from
below him, from his left and from his right.
Screenshots go to out/regress/<emu>/ship/. Exit status 1 on any failure.

    python3 porting/playtest/regress/ship.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/ship.py
"""
import os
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
    check('1F: boarded, two squares in from the door', where(e) == (F1, (27, 4)) and not busy(e), where(e))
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
        stand = (x + (1 if how == 'LEFT' else -1), y)
        goto(e, *stand)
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
        t = talk_to(e, lid)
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


def main():
    e = Emu(save=OUT + '/ship_save.sav')
    base(e)
    only = sys.argv[1:]
    for fn in (boarding, gentleman, doors, sailors, leave):
        if not only or fn.__name__ in only or fn in (boarding, gentleman):
            fn(e)
    e.quit()
    print('%d failures' % len(L.fails))
    sys.exit(1 if L.fails else 0)


if __name__ == '__main__':
    main()
