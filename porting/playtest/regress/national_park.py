"""The National Park's east gate, drawn as FireRed's gate house for a road
running east-west: the two squares of path above its door mat can still be
stood on, the building beside them is solid, each of the two door squares
leads into Route 36's gate and back out, and the south gate still works.
Screenshots go to out/regress/<emu>/national_park/. Exit status 1 on any failure.

    python3 porting/playtest/regress/national_park.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/national_park.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import base, UNIX, pos, map_name, walk  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'national_park')
os.makedirs(SHOTS, exist_ok=True)
PARK, G36, G35 = 'MAP_NATIONAL_PARK', 'MAP_ROUTE36_NATIONAL_PARK_GATEHOUSE', 'MAP_ROUTE35_NATIONAL_PARK_GATEHOUSE'
fails = []


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def main():
    e = Emu()
    base(e)
    e.time(UNIX)
    for y in (16, 17):
        warp(e, PARK, 32, y)
        walk(e, 'RIGHT', 1)
        e.f(30)
        check('on the path beside the gate at (33,%d)' % y, pos(e) == (33, y), pos(e))
        e.shot(os.path.join(SHOTS, 'porch_%d.png' % y))
        walk(e, 'RIGHT', 1)
        e.f(30)
        check('the gate beside (33,%d) is solid' % y, (map_name(e), pos(e)) == (PARK, (33, y)), pos(e))
    for y in (18, 19):
        warp(e, PARK, 32, y)
        walk(e, 'RIGHT', 2)
        e.f(200)
        check('in by the door square (33,%d)' % y, map_name(e) == G36, (map_name(e), pos(e)))
        walk(e, 'LEFT', 2)
        e.f(200)
        check('and out again', map_name(e) == PARK and pos(e)[0] == 33, (map_name(e), pos(e)))
        e.shot(os.path.join(SHOTS, 'out_%d.png' % y))
    warp(e, PARK, 10, 46)
    walk(e, 'DOWN', 2)
    e.f(200)
    check('the south gate', map_name(e) == G35, (map_name(e), pos(e)))
    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
