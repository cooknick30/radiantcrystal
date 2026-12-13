"""The man in the Indigo Plateau's Center who teleports you home stays there
after the League. Crystal sends him (and his Abra) away for good once the
Hall of Fame is entered; Radiant Crystal keeps him (Nick's choice).

  1. A save that entered the Hall of Fame on an older build has his hide flag
     set: walking into the Center brings him and the Abra back, NO keeps the
     player there, they are still there after save + Continue, and YES
     teleports the player home to New Bark Town.
  2. The Hall of Fame's own script no longer hides him: played from Lance
     leading the player in up to the credits, his flag stays clear.

    python3 porting/playtest/regress/teleport_guy.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/teleport_guy.py

Screenshots go to $PLAYTEST_OUT/teleport_guy_<emulator>_<name>.png.
"""
import sys, os, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
I = 'MAP_INDIGO_PLATEAU_POKECENTER_1F'
MAN, ABRA = 5, 6
bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def where(e):
    return map_name(e), pos(e)


def shot(e, name):
    e.shot(os.path.join(OUT, 'teleport_guy_%s_%s.png' % (EMU, name)))


def here(e):
    """Local ids of the people standing in the room right now."""
    return {o[0] for o in objects(e)}


def save_and_continue(e):
    run_script(e, '\tspecial SaveGame\n\twaitstate\n\treleaseall\n\tend\n')
    e.f(150)
    for _ in range(40):
        e.press('A', 2, 20)
        if not e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']:
            break
    e.f(10, 'A', 'B', 'START', 'SELECT')
    menu = False
    for i in range(300):
        e.f(20)
        if e.cb2() == e.sym['CB2_MainMenu']:
            e.f(150)
            menu = True
            break
        e.press('A' if i % 4 else 'START')
    for _ in range(300 if menu else 0):
        e.press('A', 2, 18)
        if e.cb2() == e.sym['CB2_Overworld'] and not e.r8(e.sym['sScriptContext2Enabled']):
            break
    e.f(60)
    return menu and e.cb2() == e.sym['CB2_Overworld']


def old_save(e):
    base(e)
    script(e, '\tsetflag FLAG_BEAT_ELITE_FOUR\n\tsetflag FLAG_TELEPORT_GUY\n\tend\n')
    check('old save: League beaten and the man hidden, as older builds left it',
          flag(e, 'FLAG_BEAT_ELITE_FOUR') and flag(e, 'FLAG_TELEPORT_GUY'))
    r23 = json.load(open(ROMDIR + '/data/maps/Route23/map.json'))
    dx, dy = [(w['x'], w['y']) for w in r23['warp_events'] if w['dest_map'] == I][0]
    warp(e, 'MAP_ROUTE_23', dx, dy + 1)
    e.f(40, 'UP'); wait_idle(e, 900); e.f(30)
    check('walked into the Center from Route 23', where(e)[0] == I, where(e))
    check('the man and his Abra are in the room', {MAN, ABRA} <= here(e), sorted(here(e)))
    check('his hide flag is cleared', not flag(e, 'FLAG_TELEPORT_GUY'))
    goto(e, 7, 15)
    e.f(20)
    shot(e, 'in_center')

    texts = talk_to(e, MAN, answers=[False])
    check('NO: the player stays', bool(texts) and where(e)[0] == I and not busy(e), (texts[:1], where(e)))
    spot = where(e)
    check('saved, reset and continued', save_and_continue(e))
    check('after Continue: same place', where(e) == spot, where(e))
    check('after Continue: the man and his Abra are still there',
          {MAN, ABRA} <= here(e) and not flag(e, 'FLAG_TELEPORT_GUY'), sorted(here(e)))
    shot(e, 'after_continue')

    texts = talk_to(e, ABRA)
    check('the Abra answers', bool(texts) and where(e)[0] == I, texts[:1])
    texts = talk_to(e, MAN, answers=[True])
    for _ in range(60):
        e.f(10)
        if where(e)[0] != I and not busy(e):
            break
    check('YES: home to New Bark Town', where(e) == ('MAP_NEW_BARK_TOWN', (13, 6)) and not busy(e), where(e))
    shot(e, 'new_bark')
    walk(e, 'DOWN', 1)
    check('and can walk on from there', where(e) == ('MAP_NEW_BARK_TOWN', (13, 7)), where(e))

    # back at the Plateau on a later visit: he is there every time
    warp(e, 'MAP_ROUTE_23', dx, dy + 1)
    e.f(40, 'UP'); wait_idle(e, 900); e.f(30)
    check('next visit: the man and his Abra are there again', where(e)[0] == I and {MAN, ABRA} <= here(e), sorted(here(e)))


def hall_of_fame(e):
    base(e)
    script(e, '\tclearflag FLAG_TELEPORT_GUY\n\tclearflag FLAG_BEAT_ELITE_FOUR\n'
              '\tsetvar VAR_SCENE_HALL_OF_FAME, SCENE_HALLOFFAME_ENTER\n\tend\n')
    check('before the Hall of Fame: League not beaten, man not hidden',
          not flag(e, 'FLAG_BEAT_ELITE_FOUR') and not flag(e, 'FLAG_TELEPORT_GUY'))
    run_script(e, '\twarp MAP_HALL_OF_FAME, 255, 5, 12\n\twaitstate\n\tend\n')
    credits = {e.sym[n] for n in ('CB2_StartCreditsSequence', 'CB2_RunCreditsSequence', 'CB2_CrystalCredits') if n in e.sym}
    got = False
    for i in range(1500):
        if e.cb2() in credits:
            got = True
            break
        e.press('A', 2, 8) if i > 20 and (busy(e) or e.cb2() != e.sym['CB2_Overworld']) else e.f(10)
    check('the Hall of Fame record leads into the credits', got, where(e))
    check('the League is beaten', flag(e, 'FLAG_BEAT_ELITE_FOUR'))
    check('the Hall of Fame did not hide the man', not flag(e, 'FLAG_TELEPORT_GUY'))


def main():
    e = Emu(save=os.path.join(OUT, 'teleport_guy_%s.sav' % EMU))
    old_save(e)
    hall_of_fame(e)
    e.quit()
    print('FAILED: %s' % bad if bad else 'PASS')
    sys.exit(1 if bad else 0)


main()
