# pc_visit.py: heal at every Johto/Kanto Pokémon Center and walk back out.
#
# Catches the nurse script going wrong after healing (a crash there once
# left the screen black and flashing), the heal animation, and the exit door.
# Each center: warp below the nurse, talk, answer YES, play to the end of the
# script, check the game is back in the overworld on the same map with no
# stray text, then walk out the door and check the town map loads.
#
#   python3 porting/playtest/regress/pc_visit.py [MAP_... ...]
#   EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/pc_visit.py
#
# Exits non-zero if any center fails; screenshots of failures go to
# $PLAYTEST_OUT/pc_visit_<map>.png.
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from kanto import *
import mapdata as MD


def centers():
    M = MD.maps()
    reach = MD.reachable()
    out = []
    for mid in sorted(reach):
        if not mid.endswith('_1F') or 'CENTER' not in mid:
            continue
        nurse = [o for o in M[mid]['object_events'] if o['graphics_id'] == 'OBJ_EVENT_GFX_NURSE']
        if nurse:
            out.append((mid, nurse[0]['x'], nurse[0]['y'], M[mid]['warp_events']))
    return out


def visit(e, mid, nx, ny, warps):
    warp(e, mid, nx, ny + 2)
    e.f(30)
    if busy(e):                          # a scene on entry (Bill in Ecruteak)
        talk(e, press=False)
        warp(e, mid, nx, ny + 2)
        e.f(30)
    face(e, 'UP')
    texts = talk(e, maxf=60 * 60)
    joined = ' '.join(texts)
    if map_name(e) != mid or busy(e):
        return 'script did not end in the center (now %s %s)' % (map_name(e), pos(e))
    if 'healed' not in joined and 'health' not in joined:
        return 'no heal message'
    if 'appears as if' in joined or 'playing' in joined:
        return 'stray Union Room text after healing'
    # out through the first door that leads outside
    door = next((w for w in warps if 'POKECENTER_2F' not in w['dest_map'] and 'POKEMON_CENTER_2F' not in w['dest_map']), None)
    if door is None:
        return None
    goto(e, door['x'], door['y'] - 1)
    e.f(24)
    for _ in range(90):
        e.f(1, 'DOWN')
        if map_name(e) != mid:
            break
    for _ in range(60):
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            break
        e.f(10)
    if map_name(e) != door['dest_map']:
        return 'walked out to %s, expected %s' % (map_name(e), door['dest_map'])
    if busy(e) or e.cb2() != e.sym['CB2_Overworld']:
        return 'stuck after leaving'
    return None


def main(only):
    e = Emu(save=os.path.join(OUT, 'pc_visit.sav'))
    base(e)
    start = os.path.join(OUT, 'pc_visit_base%s.ss' % SS_TAG)
    e.ss(start)
    bad = []
    for mid, nx, ny, warps in centers():
        if only and mid not in only:
            continue
        e.ls(start); e.f(5)
        try:
            err = visit(e, mid, nx, ny, warps)
        except Exception as ex:
            err = repr(ex)[:200]
        print('%-45s %s' % (mid, err or 'ok'), flush=True)
        if err:
            bad.append(mid)
            e.shot(os.path.join(OUT, 'pc_visit_%s.png' % mid))
    e.quit()
    print('%s: %d centers failed %s' % ('FAIL' if bad else 'PASS', len(bad), bad))
    return not bad


if __name__ == '__main__':
    sys.exit(0 if main(sys.argv[1:]) else 1)
