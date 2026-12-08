"""Town buildings on FireRed's floor plans (frlg_town.py): both Game Corners,
Celadon's prize room, the two cafés, Goldenrod's Bike Shop, the Safari
Zone's main office.

Each room: in by the town's door onto the mat, every person (next to him, or
across the counter he stands behind), every sign and machine (read, and
solid), out by the mat. Celadon's LEFTOVERS on the counter's plate, once;
the Bike Shop's Bicycle.
Save + Continue inside the Game Corner and the café.
Screenshots go to out/regress/<emu>/town/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/town.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/town.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from kanto import (objects, templates, base, pos, goto, talk, talk_to, busy, script, flag, face, has_item, _passable,
                   path_to, DIRS)  # noqa: E402
import endgame as EG  # noqa: E402
import lab as L  # noqa: E402
from lab import check, where, MAPS, enter, leave  # noqa: E402

SHOTS = os.path.join(OUT, 'regress', L.EMU, 'town')
os.makedirs(SHOTS, exist_ok=True)
ROOMS = ['MAP_CELADON_GAME_CORNER', 'MAP_GOLDENROD_CITY_GAME_CORNER', 'MAP_CELADON_GAME_CORNER_PRIZE_ROOM',
         'MAP_CELADON_CAFE', 'MAP_OLIVINE_CAFE', 'MAP_GOLDENROD_CITY_BIKE_SHOP', 'MAP_SAFARI_ZONE_MAIN_OFFICE']
SAVE_AT = {'MAP_CELADON_GAME_CORNER': (8, 12), 'MAP_OLIVINE_CAFE': (6, 5)}


def settle(e):
    """Back out of a vendor's menu, if one is left open."""
    for _ in range(12):
        if not busy(e):
            return
        e.press('B', 2, 20)


def people(e, mapc):
    name = MAPS[mapc]['name']
    here = templates(e)
    for lid, o in enumerate(MAPS[mapc]['object_events'], 1):
        if lid not in here or (o['flag'] != '0' and flag(e, o['flag'])):
            continue
        texts, how = [], 'next to'
        try:
            for _ in range(8):      # (somebody who walks about can step away as the player turns to him)
                try:
                    texts = talk_to(e, lid, answers=(False, False))
                except RuntimeError:
                    if o['movement_type'].startswith('MOVEMENT_TYPE_FACE'):
                        raise
                if texts or o['movement_type'].startswith('MOVEMENT_TYPE_FACE'):
                    break
                e.f(30)
            if not texts:
                raise RuntimeError
        except RuntimeError:
            # behind a counter: from two squares away, across it
            how = 'across the counter from'
            ok = _passable(e)
            for _ in range(6):
                x, y = {p[0]: (p[1], p[2]) for p in objects(e)}.get(lid) or here[lid][:2]
                for d, (dx, dy) in DIRS.items():
                    sx, sy = x - 2 * dx, y - 2 * dy
                    if ok(sx, sy) and not ok(x - dx, y - dy) and path_to(e, sx, sy) is not None:
                        goto(e, sx, sy)
                        face(e, d)
                        texts = talk(e, answers=(False, False))
                        break
                if texts:
                    break
                e.f(40)         # a cook who walks about: wait for him
        if not texts:
            print('     object %d at %s, player at %s' % (lid, {p[0]: (p[1], p[2]) for p in objects(e)}.get(lid), pos(e)))
        settle(e)
        check('%s: talk to object %d (%s), %s him' % (name, lid, o['script'], how), bool(texts) and not busy(e),
              texts[:1])


MACHINES = ('CardFlip', 'SlotMachine', 'SlotsMachine', 'SodaCan')     # (the soda can stands on a card machine)


def signs(e, mapc):
    name = MAPS[mapc]['name']
    ok = _passable(e)
    seats = {(o['x'], o['y']) for o in MAPS[mapc]['object_events']}
    state = OUT + '/town_machine_%s.ss' % L.EMU
    for b in MAPS[mapc].get('bg_events', []):
        x, y = b['x'], b['y']
        spot, taken = None, False
        for d in ('UP', 'LEFT', 'RIGHT', 'DOWN'):
            dx, dy = DIRS[d]
            if (x - dx, y - dy) in seats:
                taken = True
            elif ok(x - dx, y - dy) and path_to(e, x - dx, y - dy) is not None:
                spot = (x - dx, y - dy), d
                break
        if not spot:
            # (a machine somebody sits at is his)
            check('%s: reach the sign at (%d,%d)' % (name, x, y), taken, 'somebody sits there' if taken else '')
            continue
        sq, d = spot
        goto(e, *sq)
        face(e, d)
        e.f(20, d); e.f(10)
        check('%s: (%d,%d) is solid' % (name, x, y), where(e) == (mapc, sq), where(e))
        if b['script'] == 'CeladonCafeTrashcan':
            texts = talk(e)
            check('%s: the LEFTOVERS lie on the counter\'s plate (%d,%d)' % (name, x, y),
                  has_item(e, 'ITEM_LEFTOVERS') and flag(e, 'FLAG_FOUND_LEFTOVERS_IN_CELADON_CAFE') and not busy(e),
                  texts[:1])
            texts = talk(e)
            check('%s: the plate is empty afterwards' % name, any('empty plate' in t for t in texts) and not busy(e)
                  and has_item(e, 'ITEM_LEFTOVERS') and not has_item(e, 'ITEM_LEFTOVERS', 2), texts[:1])
            continue
        if any(k in b['script'] for k in MACHINES):
            # a machine starts its game: see that it does, then go back to before
            e.ss(state)
            e.press('A', 2, 4)
            started = False
            for _ in range(60):
                e.f(4)
                if busy(e) or e.cb2() != e.sym['CB2_Overworld']:
                    started = True
                    break
            check('%s: %s at (%d,%d) starts from %s' % (name, b['script'], x, y, sq), started)
            e.ls(state); e.f(2)
            continue
        texts = talk(e, answers=(False, False))
        settle(e)
        check('%s: read %s at (%d,%d) from %s' % (name, b['script'], x, y, sq), bool(texts) and not busy(e), texts[:1])


def room(e, mapc):
    name = MAPS[mapc]['name']
    enter(e, mapc)
    w = MAPS[mapc]['warp_events'][0]
    check('%s: in by the door, onto the mat' % name, where(e) == (mapc, (w['x'], w['y'])) and not busy(e), where(e))
    if where(e)[0] != mapc:
        return
    e.shot(os.path.join(SHOTS, name + '.png'))
    people(e, mapc)
    signs(e, mapc)
    if mapc == 'MAP_GOLDENROD_CITY_BIKE_SHOP':
        script(e, '\tclearflag FLAG_GOT_BICYCLE\n\treleaseall\n\tend\n')
        goto(e, 7, 3)
        face(e, 'RIGHT')
        texts = talk(e, answers=(True,))
        check('%s: the clerk lends the Bicycle across the counter' % name, flag(e, 'FLAG_GOT_BICYCLE') and not busy(e),
              texts[-1:])
    if mapc in SAVE_AT:
        goto(e, *SAVE_AT[mapc])
        ok = EG.save_and_continue(e)
        check('%s: save + continue inside' % name, ok and where(e) == (mapc, SAVE_AT[mapc]), where(e))
    leave(e, mapc)


def main():
    e = Emu(save=OUT + '/town_save.sav')
    base(e)
    script(e, '\tadditem ITEM_COIN_CASE\n\tclearflag FLAG_FOUND_LEFTOVERS_IN_CELADON_CAFE\n\treleaseall\n\tend\n')
    only = sys.argv[1:]
    for mapc in ROOMS:
        if not only or any(o.lower() in mapc.lower() for o in only):
            room(e, mapc)
    e.quit()
    print('%d failures' % len(L.fails))
    sys.exit(1 if L.fails else 0)


if __name__ == '__main__':
    main()
