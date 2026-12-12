"""The ways past the Pokemon Centers that stand in a tight spot (Nick could
not get past Route 10's Center on its right; tools/walk_audit.py found the
Center on Route 32 closing off the corner behind it too):

* Route 10: from the Center's door round its right side, where the fence
  was taken away, up onto Route 9 and back down again, with keys;
* Route 32: from the Center's door up the path on its left to the corner
  above it;
* both doors still lead into their Centers, the wing of Route 10's Center is
  a wall, and a save made on the way past it continues there.
Screenshots go to out/regress/<emu>/center_paths/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/center_paths.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/center_paths.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import base, pos, map_name, wait_idle, UNIX  # noqa: E402
import endgame as EG  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'center_paths')
os.makedirs(SHOTS, exist_ok=True)
fails = []


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def here(e):
    return (map_name(e),) + tuple(pos(e))


def walk(e, keys):
    """One step per letter (U, D, L, R), as a player would press them."""
    for k in keys:
        e.f(10, {'U': 'UP', 'D': 'DOWN', 'L': 'LEFT', 'R': 'RIGHT'}[k])
        wait_idle(e, 600)
        e.f(8)


def solid(e, x, y):
    g = e.sym['gBackupMapLayout']
    w, p = e.r32(g), e.r32(g + 8)
    return bool(e.r16(p + ((y + 7) * w + x + 7) * 2) & 0xC00)


e = Emu(save=os.path.join(OUT, 'center_paths_%s.sav' % EMU))
base(e)
e.time(UNIX + 3600 * 9)

# ---- Route 10: the Center between the Rock Tunnel's mouth and the fence ----
warp(e, 'MAP_ROUTE_10_NORTH', 12, 2)
e.f(120)
check('Route 10: the Center\'s right wing is a wall', solid(e, 14, 0) and solid(e, 14, 1))
check('Route 10: the squares the fence stood on beside it are open',
      not any(solid(e, 15, y) for y in (0, 1, 2, 3)))
e.shot(os.path.join(SHOTS, 'route10_door.png'))
walk(e, 'RRR')
check('Route 10: walks from the door to the Center\'s right corner', here(e) == ('MAP_ROUTE_10_NORTH', 15, 2), here(e))
walk(e, 'UU')
e.shot(os.path.join(SHOTS, 'route10_beside_center.png'))
check('Route 10: walks up past the Center\'s right side', here(e) == ('MAP_ROUTE_10_NORTH', 15, 0), here(e))
walk(e, 'UUU')
check('Route 9: comes out above the Center', here(e) == ('MAP_ROUTE_9', 55, 15), here(e))
walk(e, 'LUU')
e.shot(os.path.join(SHOTS, 'route9_above_center.png'))
check('Route 9: and on up the route', here(e) == ('MAP_ROUTE_9', 54, 13), here(e))
walk(e, 'DDRDDDDD')
check('Route 10: and the same way back down', here(e) == ('MAP_ROUTE_10_NORTH', 15, 2), here(e))
walk(e, 'U')
check('save beside the Center, Continue', EG.save_and_continue(e))
check('still beside the Center', here(e) == ('MAP_ROUTE_10_NORTH', 15, 1), here(e))
e.shot(os.path.join(SHOTS, 'route10_after_continue.png'))
walk(e, 'L')
check('the wing still stops the player after Continue', here(e) == ('MAP_ROUTE_10_NORTH', 15, 1), here(e))
walk(e, 'DLLLU')
e.f(240)
check('Route 10: the door leads into the Center', map_name(e) == 'MAP_ROUTE_10_POKECENTER_1F', map_name(e))

# ---- Route 32: the Center by Union Cave, with the way up on its left ----
warp(e, 'MAP_ROUTE32', 11, 74)
e.f(120)
e.shot(os.path.join(SHOTS, 'route32_door.png'))
walk(e, 'LL')
check('Route 32: walks to the path left of the Center', here(e) == ('MAP_ROUTE32', 9, 74), here(e))
walk(e, 'UUUUUUU')
e.shot(os.path.join(SHOTS, 'route32_corner.png'))
check('Route 32: walks up it to the corner above the Center', here(e) == ('MAP_ROUTE32', 9, 67), here(e))
walk(e, 'RR')       # (Frieda stands on 12,67 on Fridays)
check('Route 32: and into the corner where Frieda stands on Fridays', here(e) == ('MAP_ROUTE32', 11, 67), here(e))
walk(e, 'LLDDDDDDDRRU')
e.f(240)
check('Route 32: the door leads into the Center', map_name(e) == 'MAP_ROUTE32_POKEMON_CENTER_1F', map_name(e))
e.quit()
print('%d failed' % len(fails))
sys.exit(1 if fails else 0)
