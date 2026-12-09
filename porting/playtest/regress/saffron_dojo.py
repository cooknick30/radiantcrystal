"""Saffron's Fighting Dojo building (FireRed's dojo on Crystal's squares):
the squares of the front are walls but for Crystal's door square, the door
leads into the Dojo and back out, the Gym's door next to it still leads into
the Gym, and a save made in front of the door continues there.
Screenshots go to out/regress/<emu>/saffron_dojo/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/saffron_dojo.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/saffron_dojo.py
    ... saffron_dojo.py continue SAVEFILE     (Continue a save made in front of the door, e.g. by an older build)
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import base, pos, map_name, goto, wait_idle, UNIX  # noqa: E402
import endgame as EG  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'saffron_dojo')
os.makedirs(SHOTS, exist_ok=True)
fails = []
X0, Y0, DOOR = 22, 0, (26, 3)       # the building's top-left square and its door
GYM_DOOR = (34, 3)


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def push(e, d, frames=40):
    e.f(frames, d)
    wait_idle(e, 900)
    e.f(60)


def solid(e, x, y):
    """Is map square (x, y) a wall in the map as loaded?"""
    g = e.sym['gBackupMapLayout']
    w, p = e.r32(g), e.r32(g + 8)
    return bool(e.r16(p + ((y + 7) * w + x + 7) * 2) & 0xC00)


def enter(e, door, inside, name):
    goto(e, door[0], door[1] + 1)
    check('%s: stands below the door' % name, pos(e) == (door[0], door[1] + 1), pos(e))
    e.shot(os.path.join(SHOTS, name + '_outside.png'))
    push(e, 'UP')
    check('%s: the door leads inside' % name, map_name(e) == inside, map_name(e))
    e.shot(os.path.join(SHOTS, name + '_inside.png'))
    push(e, 'DOWN')
    check('%s: and back out below the door' % name,
          (map_name(e), pos(e)) == ('MAP_SAFFRON_CITY', (door[0], door[1] + 1)), (map_name(e), pos(e)))


def continued(e):
    seen = set()
    for i in range(400):
        e.f(20)
        seen.add(e.cb2())
        if e.cb2() == e.sym['CB2_Overworld'] and e.sym['CB2_MainMenu'] in seen:
            e.f(120)
            return True
        e.press('A' if i % 4 else 'START')
    return False


if len(sys.argv) > 2 and sys.argv[1] == 'continue':
    e = Emu(save=sys.argv[2])
    e.time(UNIX + 3600 * 9)
    check('an earlier save continues', continued(e))
    check('in front of the Dojo', (map_name(e), pos(e)) == ('MAP_SAFFRON_CITY', (DOOR[0], DOOR[1] + 1)),
          (map_name(e), pos(e)))
    e.shot(os.path.join(SHOTS, 'continued.png'))
    enter(e, DOOR, 'MAP_FIGHTING_DOJO', 'continued_dojo')
else:
    e = Emu(save=os.path.join(OUT, 'saffron_dojo_%s.sav' % EMU))
    base(e)
    e.time(UNIX + 3600 * 9)
    warp(e, 'MAP_SAFFRON_CITY', DOOR[0], DOOR[1] + 2)
    e.f(120)
    front = [(x, y) for y in range(Y0, Y0 + 4) for x in range(X0, X0 + 6)]
    walls = [p for p in front if solid(e, *p)]
    check('the building is walls but for the door', sorted(set(front) - set(walls)) == [DOOR],
          sorted(set(front) - set(walls)))
    check('the ground in front of it is open', not any(solid(e, x, Y0 + 4) for x in range(X0, X0 + 6)))
    enter(e, DOOR, 'MAP_FIGHTING_DOJO', 'dojo')
    enter(e, GYM_DOOR, 'MAP_SAFFRON_GYM', 'gym')
    goto(e, DOOR[0], DOOR[1] + 1)
    check('save in front of the Dojo, Continue', EG.save_and_continue(e))
    e.shot(os.path.join(SHOTS, 'after_continue.png'))
    enter(e, DOOR, 'MAP_FIGHTING_DOJO', 'dojo_after_continue')
e.quit()
print('%d failed' % len(fails))
sys.exit(1 if fails else 0)
