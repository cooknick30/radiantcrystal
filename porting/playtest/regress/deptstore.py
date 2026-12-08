"""The Goldenrod and Celadon Dept Stores on FireRed's floor plans, end to end:
in by the town's door and out by either of FireRed's doors, every staircase
up to the top floor and back down, the elevator to every floor, every clerk's
shop over its counter (the room beside the buy menu keeps its colours),
everyone else talked to, the vending machines, save + Continue on a floor.
Screenshots go to out/regress/<emu>/deptstore/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/deptstore.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/deptstore.py
"""
import json
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import objects, base, pos, map_name, goto, face, talk, talk_to, templates, wait_idle, busy, script  # noqa: E402
import endgame as EG  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'deptstore')
os.makedirs(SHOTS, exist_ok=True)
fails = []

# where the player stands to talk to someone behind a counter: their square -> (stand, face)
# by floor (the town's 1F is its own)
OVER_COUNTER = {'1F': {(6, 10): ((6, 12), 'UP')},
                '2F': {(1, 6): ((3, 6), 'LEFT'), (1, 8): ((1, 10), 'UP')},
                '3F': {(10, 9): ((10, 7), 'DOWN')}, '4F': {(3, 13): ((3, 11), 'DOWN')},
                '5F': {(1, 6): ((3, 6), 'LEFT'), (1, 7): ((1, 9), 'UP')}, '6F': {}}
STORES = {
    'GOLDENROD': dict(town='MAP_GOLDENROD_CITY', floor='MAP_GOLDENROD_CITY_DEPT_STORE_%s',
                      elevator='MAP_GOLDENROD_CITY_DEPT_STORE_ELEVATOR', b1f=True),
    'CELADON': dict(town='MAP_CELADON_CITY', floor='MAP_CELADON_DEPT_STORE_%s',
                    elevator='MAP_CELADON_DEPT_STORE_ELEVATOR', b1f=False),
}
# (stairs up: square, direction to push) per floor; the stairs down are the other side
UP = {'1F': ((4, 2), 'LEFT'), '2F': ((9, 2), 'RIGHT'), '3F': ((3, 2), 'LEFT'),
      '4F': ((9, 2), 'RIGHT'), '5F': ((3, 2), 'LEFT')}
DOWN = {'2F': ((3, 2), 'LEFT'), '3F': ((9, 2), 'RIGHT'), '4F': ((3, 2), 'LEFT'),
        '5F': ((9, 2), 'RIGHT'), '6F': ((9, 2), 'RIGHT')}


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def where(e):
    return map_name(e), pos(e)


def shot(e, name):
    e.shot(os.path.join(SHOTS, name + '.png'))


def push(e, d, frames=40):
    e.f(frames, d)
    wait_idle(e, 900)
    e.f(30)


def settle(e):
    wait_idle(e, 900)
    e.f(30)


def in_shop(e, tag):
    """After A on a clerk: open the buy menu if there is one, check its colours, leave."""
    shot(e, tag + '_room')
    opened = False
    for _ in range(30):
        e.press('A', 2, 30)
        if e.cb2() != e.sym['CB2_Overworld']:
            opened = True
            break
        if not busy(e):
            break
    if opened:
        e.f(90)
        shot(e, tag + '_shop')
        room = set(Image.open(os.path.join(SHOTS, tag + '_room.png')).convert('RGB').getdata())
        pane = set(Image.open(os.path.join(SHOTS, tag + '_shop.png')).convert('RGB').crop((0, 40, 80, 96)).getdata())
        check('%s: the room beside the shop\'s list keeps its colours' % tag, pane <= room, sorted(pane - room)[:4])
        for _ in range(30):
            e.press('B', 2, 30)
            if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
                break
    else:
        for _ in range(30):
            if not busy(e):
                break
            e.press('B', 2, 30)
    wait_idle(e)
    return opened


def people(e, tag, floor):
    shown = {o[0]: o[1:3] for o in objects(e) if o[0] != 255}
    counters = OVER_COUNTER[floor]
    for lid, t in sorted(templates(e).items()):
        if lid not in shown:
            continue
        at = shown[lid]
        if tuple(t[:2]) in counters:
            stand, d = counters[tuple(t[:2])]
            goto(e, *stand)
            face(e, d)
            e.press('A'); e.f(40)
            ok = busy(e) or e.cb2() != e.sym['CB2_Overworld']
            shop = in_shop(e, '%s_%d' % (tag, lid))
            check('%s: object %d at %s answers over the counter%s' % (tag, lid, at, ' (shop)' if shop else ''),
                  ok and not busy(e) and where(e)[1] == stand, where(e))
            continue
        texts = []
        for _ in range(4):
            try:
                texts = talk_to(e, lid)
            except RuntimeError as err:
                print('     ' + str(err))
            if texts:
                break
        check('%s: talk to object %d at %s' % (tag, lid, at), bool(texts), texts[:1])


def door_of(town, mapc):
    m = json.load(open(ROMDIR + '/data/maps/%s/map.json' % {
        'MAP_GOLDENROD_CITY': 'GoldenrodCity', 'MAP_CELADON_CITY': 'CeladonCity'}[town]))
    w = next(w for w in m['warp_events'] if w['dest_map'] == mapc)
    return w['x'], w['y']


def elevator_to(e, s, index, want):
    """Ride the elevator: the panel, pick menu entry `index`, walk out."""
    goto(e, 0, 3)
    face(e, 'UP')
    e.press('A'); e.f(60)
    for _ in range(index):      # the list opens on its first entry
        e.press('DOWN', 2, 8)
    e.press('A'); e.f(30)
    for _ in range(60):
        e.f(10)
        if not busy(e):
            break
    settle(e)
    goto(e, 2, 5)
    push(e, 'DOWN')
    settle(e)
    check('%s elevator -> %s' % (s, want), where(e)[0] == want and where(e)[1] in ((6, 1), (6, 2), (15, 6)), where(e))


def store(e, s, d):
    F = lambda f: d['floor'] % f  # noqa: E731
    dx, dy = door_of(d['town'], F('1F'))
    warp(e, d['town'], dx, dy + 1)
    push(e, 'UP')
    check('%s: town door -> FireRed\'s left door' % s, where(e) == (F('1F'), (2, 14)), where(e))
    shot(e, s + '_1F_in')
    floors = ['1F', '2F', '3F', '4F', '5F', '6F']
    for k, f in enumerate(floors):
        if k:
            check('%s: stairs up -> %s' % (s, f), where(e)[0] == F(f), where(e))
        e.f(30)
        shot(e, '%s_%s' % (s, f))
        people(e, '%s %s' % (s, f), f)
        if f == '6F':
            break
        (x, y), dirn = UP[f]
        goto(e, x, y)
        push(e, dirn)
        settle(e)
    # the vending machines on the top floor
    spot = (10, 6) if s == 'GOLDENROD' else (11, 4)
    goto(e, *spot)
    face(e, 'UP')
    texts = talk(e, answers=[False, False, False])
    for _ in range(12):
        if not busy(e):
            break
        e.press('B', 2, 20)
    wait_idle(e)
    check('%s 6F: vending machine' % s, any('vending' in t.lower() for t in texts) and not busy(e), texts[:1])
    # back down by the stairs
    for f in reversed(floors[1:]):
        if s == 'CELADON' and f == '6F':
            goto(e, 15, 6)
            push(e, 'RIGHT')
        else:
            (x, y), dirn = DOWN[f]
            goto(e, x, y)
            push(e, dirn)
        settle(e)
        below = floors[floors.index(f) - 1]
        check('%s: stairs down %s -> %s' % (s, f, below), where(e)[0] == F(below), where(e))
    # the elevator from each floor to the next, from 1F up to 6F
    menu = (['B1F'] if d['b1f'] else []) + floors
    for k, nxt in enumerate(floors[1:]):
        goto(e, 6, 2)
        push(e, 'UP')
        settle(e)
        check('%s %s: elevator door -> elevator' % (s, floors[k]), where(e)[0] == d['elevator'], where(e))
        if not k:
            shot(e, s + '_elevator')
        elevator_to(e, s, menu.index(nxt), F(nxt))
    if s == 'CELADON':      # the roof has no elevator door: down the stairs, then 5F's elevator to 1F
        goto(e, 15, 6)
        push(e, 'RIGHT')
        settle(e)
    goto(e, 6, 2)
    push(e, 'UP')
    settle(e)
    elevator_to(e, s, menu.index('1F'), F('1F'))
    # out by FireRed's right door
    warp(e, F('1F'), 6, 6)
    settle(e)
    goto(e, 10, 14)
    push(e, 'DOWN')
    check('%s: right door -> town' % s, where(e)[0] == d['town'], where(e))


def main():
    e = Emu(save=OUT + '/deptstore_save.sav')
    base(e)
    script(e, '\tsetflag FLAG_GOLDENROD_UNDERGROUND_WAREHOUSE_BLOCKED_OFF\n\tend\n')
    for s, d in STORES.items():
        store(e, s, d)
    # save + Continue on a floor
    warp(e, 'MAP_GOLDENROD_CITY_DEPT_STORE_3F', 6, 6)
    settle(e)
    goto(e, 5, 12)
    ok = EG.save_and_continue(e)
    check('save + continue', ok and where(e) == ('MAP_GOLDENROD_CITY_DEPT_STORE_3F', (5, 12)), where(e))
    shot(e, 'after_continue')
    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
