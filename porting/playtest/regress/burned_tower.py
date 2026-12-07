#!/usr/bin/env python3
"""Burned Tower's scripted hole and ladder (Crystal changeblock -> setmetatile).

    python3 porting/playtest/regress/burned_tower.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 ... (VBA-M)

1. Hole open (FLAG_HOLE_IN_BURNED_TOWER): step into it on 1F, land on B1F (10, 9).
2. Beasts not released: B1F (7, 15) is plain floor, no ladder.
3. Beasts released: take the B1F ladder up to 1F (7, 15) and back down.
Screenshots go to out/regress/<emu>/burned_tower_*.png. Exit status 1 on failure."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import Emu, OUT
from enc import warp
import kanto as K

EMU_NAME = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU_NAME)
os.makedirs(SHOTS, exist_ok=True)
fails = []


def check(what, ok, got):
    print(('ok   ' if ok else 'FAIL ') + what, got)
    if not ok:
        fails.append(what)


def behavior_at(e, x, y):
    """Metatile behaviour of map square (x, y) on the live map."""
    import struct
    from enc import layout_info
    w, h, B = layout_info(e)
    return B(x + 7, y + 7)[0]


def run(flags, clear, body):
    e = Emu()
    try:
        K.base(e, flags=flags, clear=clear)
        K.script(e, '\tsetvar VAR_SCENE_BURNED_TOWER_1F, SCENE_BURNEDTOWER1F_NOOP\n\treleaseall\n\tend\n')
        body(e)
    finally:
        e.quit()


def hole(e):
    warp(e, 'MAP_BURNED_TOWER_1F', 10, 11)
    K.wait_idle(e)
    K.walk(e, 'UP', 1, stop_on_script=False)
    e.shot(os.path.join(SHOTS, 'burned_tower_hole_1f.png'))
    K.walk(e, 'UP', 1, stop_on_script=False)
    for _ in range(60):
        e.f(10)
        if K.map_name(e) == 'MAP_BURNED_TOWER_B1F' and not K.busy(e):
            break
    e.shot(os.path.join(SHOTS, 'burned_tower_hole_b1f.png'))
    check('fall through the 1F hole', (K.map_name(e), K.pos(e)) == ('MAP_BURNED_TOWER_B1F', (10, 9)),
          (K.map_name(e), K.pos(e)))


def hidden(e):
    warp(e, 'MAP_BURNED_TOWER_B1F', 7, 13)
    K.wait_idle(e)
    e.shot(os.path.join(SHOTS, 'burned_tower_no_ladder.png'))
    K.walk(e, 'DOWN', 2, stop_on_script=False)
    e.f(60)
    check('no ladder before the beasts are released',
          K.map_name(e) == 'MAP_BURNED_TOWER_B1F', (K.map_name(e), K.pos(e)))


def ladder(e):
    warp(e, 'MAP_BURNED_TOWER_B1F', 7, 13)
    K.wait_idle(e)
    e.shot(os.path.join(SHOTS, 'burned_tower_ladder_b1f.png'))
    K.walk(e, 'DOWN', 2, stop_on_script=False)
    for _ in range(60):
        e.f(10)
        if K.map_name(e) == 'MAP_BURNED_TOWER_1F' and not K.busy(e):
            break
    e.shot(os.path.join(SHOTS, 'burned_tower_ladder_1f.png'))
    check('B1F ladder up to 1F', (K.map_name(e), K.pos(e)) == ('MAP_BURNED_TOWER_1F', (7, 15)),
          (K.map_name(e), K.pos(e)))
    K.walk(e, 'UP', 1, stop_on_script=False)
    K.walk(e, 'DOWN', 1, stop_on_script=False)
    for _ in range(60):
        e.f(10)
        if K.map_name(e) == 'MAP_BURNED_TOWER_B1F' and not K.busy(e):
            break
    check('1F ladder back down to B1F', (K.map_name(e), K.pos(e)) == ('MAP_BURNED_TOWER_B1F', (7, 15)),
          (K.map_name(e), K.pos(e)))


run(['FLAG_HOLE_IN_BURNED_TOWER'], [], hole)
run([], ['FLAG_RELEASED_THE_BEASTS'], hidden)
run(['FLAG_RELEASED_THE_BEASTS'], [], ladder)
print('FAILED: ' + ', '.join(fails) if fails else 'PASS')
sys.exit(1 if fails else 0)
