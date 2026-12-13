"""Red's house and Copycat's house on the player's house's rooms
(porting/crystal_art/kanto_house.py).

For each house, from a post-League save: in by the town's door onto the mat,
everybody downstairs talked to, every sign read from a square that can be
reached and found solid, the furniture bumped into, save + Continue inside,
up the stairs, the same upstairs, down the stairs again and out by the mat
to the door outside. Copycat's own story is played too: she asks for her
doll, and with the doll in the bag she hands over the Pass.
Screenshots go to out/regress/<emu>/kanto_house/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/kanto_house.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/kanto_house.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from kanto import base, pos, map_name, goto, busy, flag, has_item, templates, talk_to, script, path_to  # noqa: E402
import endgame as EG  # noqa: E402
import lab as L  # noqa: E402
from lab import check, where, MAPS, push, enter, leave, people, signs  # noqa: E402

SHOTS = os.path.join(OUT, 'regress', L.EMU, 'kanto_house')
os.makedirs(SHOTS, exist_ok=True)
STAIRS = (10, 2)        # on both floors
MAT = (4, 8)
# solid furniture: a free square beside it and the key that walks into it
SOLID_1F = [((6, 6), 'UP', 'the table'), ((11, 3), 'UP', 'the side of the stairs'), ((1, 6), 'DOWN', 'the plant'),
            ((7, 2), 'UP', 'the back wall')]
SOLID_2F = [((2, 7), 'UP', 'the foot of the bed'), ((6, 6), 'UP', 'the TV'), ((9, 4), 'UP', 'the stairs\' rail'),
            ((4, 2), 'UP', 'the bookshelf')]
HOUSES = [('MAP_REDS_HOUSE_1F', 'MAP_REDS_HOUSE_2F'), ('MAP_COPYCATS_HOUSE_1F', 'MAP_COPYCATS_HOUSE_2F')]


def shot(e, name):
    e.shot(os.path.join(SHOTS, name + '.png'))


def stairs(e, frm, to, up):
    if up:
        goto(e, STAIRS[0] - 1, STAIRS[1]); d = 'RIGHT'
    else:
        goto(e, STAIRS[0] + 1, STAIRS[1]); d = 'LEFT'
    e.f(24, d)
    for _ in range(60):
        if map_name(e) == to and e.cb2() == e.sym['CB2_Overworld']:
            break
        e.f(10)
    e.f(60)
    return map_name(e) == to


def bump(e, mapc, solid):
    name = MAPS[mapc]['name']
    for sq, d, what in solid:
        if path_to(e, *sq) is None:
            check('%s: reach %s beside %s' % (name, sq, what), False)
            continue
        goto(e, *sq)
        e.f(24, d); e.f(10)
        check('%s: %s is solid' % (name, what), where(e) == (mapc, sq), where(e))


def floor(e, mapc, solid, stand):
    name = MAPS[mapc]['name']
    # everybody stands on a square the player could walk on, and can be reached
    here = templates(e)
    check('%s: its people are there' % name, len(here) >= sum(1 for o in MAPS[mapc]['object_events'] if o['flag'] == '0'),
          sorted(here))
    people(e, mapc)
    signs(e, mapc)
    bump(e, mapc, solid)
    goto(e, *stand)
    shot(e, name)
    ok = EG.save_and_continue(e)
    check('%s: save + continue inside' % name, ok and where(e) == (mapc, stand) and not busy(e), where(e))


def house(e, f1, f2):
    n1 = MAPS[f1]['name']
    enter(e, f1)
    check('%s: in by the door, onto the mat' % n1, where(e) == (f1, MAT) and not busy(e), where(e))
    floor(e, f1, SOLID_1F, (6, 7))
    check('%s: up the stairs' % n1, stairs(e, f1, f2, True) and not busy(e), where(e))
    check('%s: arrives at the top of the stairs' % MAPS[f2]['name'], where(e) == (f2, STAIRS), where(e))
    floor(e, f2, SOLID_2F, (5, 3))
    check('%s: down the stairs' % MAPS[f2]['name'], stairs(e, f2, f1, False) and not busy(e), where(e))
    leave(e, f1)
    w = MAPS[f1]['warp_events'][0]
    door = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
    check('%s: comes out below its own door' % n1, pos(e) == (door['x'], door['y'] + 1), where(e))


def copycat(e):
    """Crystal's story: she wants her doll back, then trades it for the Pass."""
    f2 = 'MAP_COPYCATS_HOUSE_2F'
    e.ls(state('base')); e.f(5)
    script(e, '\tsetflag FLAG_RETURNED_MACHINE_PART\n\tclearflag FLAG_GOT_PASS_FROM_COPYCAT\n\tclearflag FLAG_RETURNED_LOST_ITEM_TO_COPYCAT\n')
    enter(e, 'MAP_COPYCATS_HOUSE_1F')
    stairs(e, 'MAP_COPYCATS_HOUSE_1F', f2, True)
    lid = next((i for i in (1, 6) if i in templates(e)), None)
    check('Copycat: she is in her room', lid is not None, sorted(templates(e)))
    if lid is None:
        return
    texts = talk_to(e, lid, answers=(False, False))
    check('Copycat: she talks (spinning on the spot) and lets go', bool(texts) and not busy(e), texts[:1])
    shot(e, 'copycat_talk')
    script(e, '\tadditem ITEM_LOST_ITEM\n')
    lid = next((i for i in (1, 6) if i in templates(e)), lid)
    texts = talk_to(e, lid, answers=(False, False))
    got = has_item(e, 'ITEM_PASS')
    check('Copycat: with the doll in the bag she hands over the Pass', got and not busy(e), texts[-1:])
    shot(e, 'copycat_pass')


def state(name):
    return os.path.join(OUT, 'kanto_house_%s_%s.ss' % (name, L.EMU))


def main():
    e = Emu()
    e.ls(OW_STATE); e.f(5)
    base(e)
    e.ss(state('base'))
    for f1, f2 in HOUSES:
        e.ls(state('base')); e.f(5)
        house(e, f1, f2)
    if 'nostory' not in sys.argv:
        copycat(e)
    print('%d failures' % len(L.fails))
    sys.exit(1 if L.fails else 0)


if __name__ == '__main__':
    main()
