"""Both Magnet Train stations on Emerald's Cable Car station (emerald_station.py).

Each station: in by the city's door, everybody in the hall talked to, the
officer without a PASS and before the power is back, then the ride: the
officer steps up beside the train's door, the player walks into it, the other
station comes up with its officer waiting beside the door, the player walks
down into the hall and the officer back into the passage. And the same ride
back. No way into the passage past the officer; out by the mat.
Screenshots go to out/regress/<emu>/station/. Exit status 1 on any failure.

    python3 porting/playtest/regress/station.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/station.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from kanto import (objects, templates, base, pos, map_name, goto, talk, talk_to, busy, script, flag, var,
                   walk, face, warp, const)  # noqa: E402
import lab as L  # noqa: E402
from lab import check, where, MAPS, push  # noqa: E402

SHOTS = os.path.join(OUT, 'regress', L.EMU, 'station')
os.makedirs(SHOTS, exist_ok=True)
GOLDENROD, SAFFRON = 'MAP_GOLDENROD_CITY_MAGNET_TRAIN_STATION', 'MAP_SAFFRON_MAGNET_TRAIN_STATION'
SCENE = {GOLDENROD: 'VAR_SCENE_GOLDENROD_MAGNET_TRAIN_STATION', SAFFRON: 'VAR_SCENE_SAFFRON_MAGNET_TRAIN_STATION'}
PASSAGE = (8, 6)        # the officer's square
HALL = (8, 7)           # below him


def people(e):
    return {o[0]: tuple(o[1:3]) for o in objects(e)}


def enter(e, mapc):
    m = MAPS[mapc]
    w = m['warp_events'][0]
    dest = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
    warp(e, w['dest_map'], dest['x'], dest['y'] + 1)
    push(e, 'UP', 40); e.f(40)
    mat = [(v['x'], v['y']) for v in m['warp_events'][:2]]
    check('%s: in by the city\'s door' % m['name'], map_name(e) == mapc and pos(e) in mat and not busy(e), where(e))


def hall(e, mapc):
    name = MAPS[mapc]['name']
    for lid, o in enumerate(MAPS[mapc]['object_events'], 1):
        if lid == 1:
            continue
        t = []
        for _ in range(4):          # (some wander: one may step away as the player turns to him)
            t = t or talk_to(e, lid)
        check('%s: object %d (%s) talks' % (name, lid, o['graphics_id'][15:].lower()), bool(t) and not busy(e), t[:1])
    goto(e, *HALL)
    check('%s: the officer stands in the passage' % name, people(e).get(1) == PASSAGE, people(e))
    push(e, 'UP', 30)
    check('%s: no way past him' % name, where(e) == (mapc, HALL), where(e))


def ride(e, here, there):
    name = MAPS[here]['name']
    goto(e, *HALL)
    face(e, 'UP')
    e.press('A')
    saw = None
    for _ in range(900):
        e.f(4, 'A') if _ % 4 == 0 else e.f(4)
        if map_name(e) == here and pos(e) == (8, 3) and saw is None:
            saw = people(e).get(1)
            e.shot(os.path.join(SHOTS, name + '_boarding.png'))
        if map_name(e) == there and not busy(e):
            break
    e.f(30)
    check('%s: the officer steps up beside the door, the player walks into the train' % name, saw == (9, 4), saw)
    got = (where(e), people(e).get(1), var(e, SCENE[there]))
    check('%s: the ride ends in the other station\'s hall, its officer back in the passage' % name,
          got == ((there, HALL), PASSAGE, 0) and not busy(e), got)
    e.shot(os.path.join(SHOTS, name + '_arrived.png'))
    push(e, 'UP', 30)
    check('%s: ... and no way past him there' % name, where(e) == (there, HALL), where(e))
    t = talk(e, answers=[False])
    check('%s: ... who offers the ride back' % name, bool(t) and where(e) == (there, HALL) and not busy(e), t[:1])


def leave(e, mapc):
    m = MAPS[mapc]
    w = m['warp_events'][0]
    goto(e, w['x'], w['y'])
    push(e, 'DOWN', 40); e.f(40)
    check('%s: out by the mat' % m['name'], map_name(e) == w['dest_map'] and not busy(e), where(e))
    # in again: the officer is where he belongs
    push(e, 'UP', 40); e.f(40)
    check('%s: and in again, the officer in the passage' % m['name'],
          map_name(e) == mapc and templates(e)[1][:2] == PASSAGE, (where(e), templates(e).get(1)))


def main():
    e = Emu(save=OUT + '/station_save.sav')
    base(e)
    # before the power is back, and without a PASS
    script(e, '\tclearflag FLAG_RESTORED_POWER_TO_KANTO\n\tclearflag FLAG_GOLDENROD_TRAIN_STATION_GENTLEMAN\n'
              '\tclearflag FLAG_SAFFRON_TRAIN_STATION_POPULATION\n\tremoveitem ITEM_PASS, 1\n\treleaseall\n\tend\n')
    enter(e, GOLDENROD)
    goto(e, *HALL); face(e, 'UP')
    t = talk(e)
    check('Goldenrod: no train before the power is back', bool(t) and where(e) == (GOLDENROD, HALL) and not busy(e), t[:1])
    script(e, '\tsetflag FLAG_RESTORED_POWER_TO_KANTO\n\treleaseall\n\tend\n')
    t = talk(e)
    check('Goldenrod: no ride without a PASS', len(t) >= 2 and where(e) == (GOLDENROD, HALL) and not busy(e), t[-1:])
    t = talk(e, answers=[False])
    check('Goldenrod: the ride turned down', bool(t) and where(e) == (GOLDENROD, HALL) and not busy(e), t[-1:])
    script(e, '\tadditem ITEM_PASS\n\treleaseall\n\tend\n')
    hall(e, GOLDENROD)
    ride(e, GOLDENROD, SAFFRON)
    check('Saffron: everybody is in', len(templates(e)) == len(MAPS[SAFFRON]['object_events']), templates(e))
    hall(e, SAFFRON)
    leave(e, SAFFRON)
    ride(e, SAFFRON, GOLDENROD)
    check('Goldenrod: everybody is in', len(templates(e)) == len(MAPS[GOLDENROD]['object_events']), templates(e))
    hall(e, GOLDENROD)
    leave(e, GOLDENROD)
    e.quit()
    print('%d failures' % len(L.fails))
    sys.exit(1 if L.fails else 0)


if __name__ == '__main__':
    main()
