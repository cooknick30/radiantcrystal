"""Vermilion's Snorlax wakes to the Poké Flute channel from every side.

Crystal's Snorlax fills two squares by two and its check lists the squares
beside that. Here it stands on one square, and the two squares a player
coming from Route 11 can speak to it from (its right, and below it) were not
in the list: the channel played and Snorlax slept on.

For each square it can be spoken to from: it sleeps without the radio, the
channel plays after tuning to 20.0 and after the Pokégear is closed, it wakes,
is fought and is gone. Walking up from Route 11's side with the radio on works
too, and the Snorlax stays gone after save + Continue.

    python3 porting/playtest/regress/snorlax_flute.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/snorlax_flute.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (base, const, script, flag, objects, pos, map_name, goto, face, talk, radio, walk,
                   _passable)  # noqa: E402
import endgame as EG  # noqa: E402

SNORLAX, AT = 5, (34, 8)
STATE = os.path.join(OUT, 'snorlax_flute.ss')
bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def music(e):
    return e.r16(e.sym['sCurrentMapMusic'])


def there(e):
    return any(o[0] == SNORLAX for o in objects(e))


def main():
    flute = const('MUS_POKE_FLUTE_RADIO')
    e = Emu()
    base(e)
    script(e, '\tsetflag FLAG_ENGINE_EXPN_CARD\n\tclearflag FLAG_FOUGHT_SNORLAX\n'
              '\tclearflag FLAG_VERMILION_CITY_SNORLAX\n\treleaseall\n\tend\n')
    warp(e, 'MAP_VERMILION_CITY', 33, 8)
    e.ss(STATE)
    ok = _passable(e)
    sides = [(x, y, d) for x, y, d in ((33, 8, 'RIGHT'), (35, 8, 'LEFT'), (34, 9, 'UP')) if ok(x, y)]
    check('Snorlax can be spoken to from its left, its right and below', len(sides) == 3, sides)
    for x, y, d in sides:
        name = 'from (%d, %d)' % (x, y)
        e.ls(STATE); e.f(5)
        warp(e, 'MAP_VERMILION_CITY', x, y)
        face(e, d)
        t = talk(e)
        check('%s: it sleeps without the radio' % name,
              any('snoring' in s for s in t) and there(e) and not flag(e, 'FLAG_FOUGHT_SNORLAX'), t)
        st, song = radio(e, 20.0)
        check('%s: 20.0 is the Poké Flute channel' % name, song == flute, song)
        check('%s: it still plays with the Pokégear closed' % name, music(e) == flute, music(e))
        face(e, d)
        t = talk(e)
        check('%s: Snorlax woke up and was fought' % name,
              any('woke up' in s for s in t) and any('BATTLE' in s for s in t) and flag(e, 'FLAG_FOUGHT_SNORLAX'), t)
        check('%s: and is gone' % name, not there(e))

    # As a player does it: tune in a few squares away on Route 11's side, walk up, speak.
    e.ls(STATE); e.f(5)
    warp(e, 'MAP_VERMILION_CITY', 38, 9)
    radio(e, 20.0)
    goto(e, 35, 8)
    check('walking up with the radio on keeps the channel', pos(e) == (35, 8) and music(e) == flute, (pos(e), music(e)))
    face(e, 'LEFT')
    t = talk(e)
    check('and Snorlax wakes', any('woke up' in s for s in t) and flag(e, 'FLAG_FOUGHT_SNORLAX') and not there(e), t)
    walk(e, 'LEFT', 2)
    check('the way west is open', pos(e) == (33, 8), pos(e))
    EG.save_and_continue(e)
    check('after save + Continue Snorlax is still gone',
          map_name(e) == 'MAP_VERMILION_CITY' and not there(e) and flag(e, 'FLAG_FOUGHT_SNORLAX'), (map_name(e), pos(e)))
    walk(e, 'RIGHT', 2)
    check('and the way is still open', pos(e) == (35, 8), pos(e))
    e.quit()
    print('%d failed' % len(bad) if bad else 'all passed')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
