"""Professor Elm's and Professor Oak's labs on FireRed's lab floor plan.

Oak's lab: in by the door, every person, every sign, out again, save +
Continue. Elm's lab from a brand-new game: the walk up to Elm, "where are you
going?" on each square of the line, each starter taken from every side of the
table (the walk back to Elm), the aide's Potion on each square of his line,
the healing machine, the officer from each square of his line, the Mystery
Egg, the aide's Poke Balls on each square, every sign, the door, save +
Continue; then the lab late in the game.
Screenshots go to out/regress/<emu>/lab/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/lab.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/lab.py
"""
import glob
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (objects, templates, base, pos, map_name, goto, talk, talk_to, wait_idle, busy, script, flag, var,
                   walk, face, has_item, _passable, DIRS)  # noqa: E402
import endgame as EG  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'lab')
os.makedirs(SHOTS, exist_ok=True)
fails = []
ELM = 'MAP_NEW_BARK_TOWN_PROFESSOR_ELMS_LAB'
OAK = 'MAP_OAKS_LAB'
MAPS = {}
for _f in sorted(glob.glob(ROMDIR + '/data/maps/*/map.json')):
    _m = json.load(open(_f))
    MAPS[_m['id']] = _m


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def where(e):
    return map_name(e), pos(e)


def shot(e, name):
    e.shot(os.path.join(SHOTS, name + '.png'))


def state(name):
    return os.path.join(OUT, 'lab_%s_%s.ss' % (name, EMU))


def push(e, d, frames=30):
    e.f(frames, d)
    wait_idle(e, 900)
    e.f(20)


def scene(e, *answers, **kw):
    return talk(e, answers=answers, press=False, **kw)


def people_at(e):
    return {o[0]: tuple(o[1:3]) for o in objects(e)}


def enter(e, mapc):
    """In through the town's door: returns where the player lands."""
    w = MAPS[mapc]['warp_events'][0]
    door = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
    warp(e, w['dest_map'], door['x'], door['y'] + 1)
    for _ in range(4):
        if map_name(e) == mapc:
            break
        e.f(30, 'UP')
        for _ in range(40):
            if map_name(e) == mapc and e.cb2() == e.sym['CB2_Overworld']:
                break
            e.f(10)
    e.f(40)


def leave(e, mapc):
    name = MAPS[mapc]['name']
    w = MAPS[mapc]['warp_events'][0]
    goto(e, w['x'], w['y'])
    for _ in range(3):
        if map_name(e) != mapc:
            break
        push(e, 'DOWN')
    check('%s: the mat leads out to %s' % (name, w['dest_map']), map_name(e) == w['dest_map'], where(e))


def people(e, mapc, skip=()):
    name = MAPS[mapc]['name']
    here = templates(e)
    for lid, o in enumerate(MAPS[mapc]['object_events'], 1):
        if lid in skip or lid not in here or (o['flag'] != '0' and flag(e, o['flag'])):
            continue
        texts = []
        for _ in range(3):      # a wandering person can step away as the player turns to him
            try:
                texts = talk_to(e, lid, answers=(False, False))
            except RuntimeError as err:
                print('     ' + str(err))
            if texts or busy(e):
                break
        check('%s: walk to object %d (%s) and talk' % (name, lid, o['script']), bool(texts) and not busy(e), texts[:1])


def signs(e, mapc):
    name = MAPS[mapc]['name']
    ok = _passable(e)
    from kanto import path_to
    for b in MAPS[mapc].get('bg_events', []):
        x, y = b['x'], b['y']
        spot = None
        for d in ('UP', 'LEFT', 'RIGHT', 'DOWN'):
            dx, dy = DIRS[d]
            if ok(x - dx, y - dy) and path_to(e, x - dx, y - dy) is not None:
                spot = (x - dx, y - dy), d
                break
        if not spot:
            check('%s: reach the sign at (%d,%d)' % (name, x, y), False)
            continue
        sq, d = spot
        goto(e, *sq)
        face(e, d)
        texts = talk(e, answers=(False,))
        check('%s: read %s at (%d,%d) from %s' % (name, b['script'], x, y, sq), bool(texts) and not busy(e), texts[:1])
        e.f(20, d); e.f(10)
        check('%s: (%d,%d) is solid' % (name, x, y), where(e) == (mapc, sq), where(e))


def oaks_lab(e):
    base(e)
    enter(e, OAK)
    w = MAPS[OAK]['warp_events'][0]
    check('Oak\'s lab: in by the door, onto the mat', where(e) == (OAK, (w['x'], w['y'])), where(e))
    shot(e, 'oak_in')
    people(e, OAK)
    signs(e, OAK)
    goto(e, 4, 5)
    ok = EG.save_and_continue(e)
    check('Oak\'s lab: save + continue inside', ok and where(e) == (OAK, (4, 5)), where(e))
    who = people_at(e)
    check('Oak\'s lab: everyone in place after continue',
          all(who.get(i) == (o['x'], o['y']) for i, o in enumerate(MAPS[OAK]['object_events'], 1)
              if o['movement_type'] in ('MOVEMENT_TYPE_FACE_DOWN', 'MOVEMENT_TYPE_FACE_UP', 'MOVEMENT_TYPE_NONE')), who)
    leave(e, OAK)


def elm_late(e):
    """Late in the game: Elm, the aide, the signs."""
    base(e)
    script(e, '\tsetvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_NOOP\n\tsetflag FLAG_GOT_A_POKEMON_FROM_ELM\n'
              '\tsetflag FLAG_CYNDAQUIL_POKEBALL_IN_ELMS_LAB\n\tsetflag FLAG_TOTODILE_POKEBALL_IN_ELMS_LAB\n'
              '\treleaseall\n\tend\n')
    enter(e, ELM)
    w = MAPS[ELM]['warp_events'][0]
    check('Elm\'s lab (late): in by the door, onto the mat', where(e) == (ELM, (w['x'], w['y'])) and not busy(e),
          where(e))
    people(e, ELM)
    signs(e, ELM)
    leave(e, ELM)


def elm_story(e):
    e.ls(OW_STATE); e.f(5)
    enter(e, ELM)
    seen = []
    texts = scene(e, True, log=lambda line: seen.append((pos(e), people_at(e).get(1))))
    check('Elm\'s lab: the walk up to Elm at his PC', bool(seen) and seen[0] == ((4, 2), (3, 2)), seen[:1])
    check('Elm\'s lab: Elm ends in front of his desk, the player is free',
          people_at(e).get(1) == (6, 3) and var(e, 'VAR_SCENE_ELMS_LAB') == 1 and not busy(e), (people_at(e), texts[-1:]))
    shot(e, 'elm_intro')
    e.ss(state('intro'))

    for x in (5, 6, 7):
        e.ls(state('intro')); e.f(2)
        goto(e, x, 6)
        walk(e, 'DOWN', 1, stop_on_script=False)
        e.f(4)
        texts = scene(e)
        check('Elm\'s lab: leaving without a Pokémon at x=%d: called back' % x,
              bool(texts) and where(e) == (ELM, (x, 6)) and not busy(e), (where(e), texts[:1]))

    # each ball, from every square it can be reached from
    table = {(o['x'], o['y']) for o in MAPS[ELM]['object_events'][2:5]}
    ok = _passable(e)
    done = None
    for lid in (3, 4, 5):
        o = MAPS[ELM]['object_events'][lid - 1]
        for d in ('UP', 'DOWN', 'LEFT', 'RIGHT'):
            dx, dy = DIRS[d]
            sq = (o['x'] - dx, o['y'] - dy)
            if sq in table or not ok(*sq):
                continue
            e.ls(state('intro')); e.f(2)
            goto(e, *sq)
            face(e, d)
            texts = talk(e, answers=(True, False))
            got = flag(e, 'FLAG_GOT_A_POKEMON_FROM_ELM')
            check('Elm\'s lab: ball %d taken from %s: walked back to Elm' % (lid, sq),
                  got and where(e) == (ELM, (6, 4)) and var(e, 'VAR_SCENE_ELMS_LAB') == 5 and not busy(e)
                  and lid not in people_at(e), (where(e), texts[-1:]))
            if got and done is None:
                done = True
                shot(e, 'elm_starter')
                e.ss(state('starter'))
    if not done:
        return

    for x in (5, 6, 7):
        e.ls(state('starter')); e.f(2)
        goto(e, x, 8)
        walk(e, 'DOWN', 1, stop_on_script=False)
        e.f(10)
        seen = []
        texts = scene(e, log=lambda line: seen.append(people_at(e).get(2)))
        check('Elm\'s lab: the aide\'s Potion at x=%d' % x,
              has_item(e, 'ITEM_POTION') and bool(seen) and seen[0] == (x, 10) and people_at(e).get(2) == (2, 10)
              and var(e, 'VAR_SCENE_ELMS_LAB') == 2 and where(e) == (ELM, (x, 9)) and not busy(e),
              (seen[:1], people_at(e).get(2), where(e)))
    goto(e, 1, 6)
    face(e, 'UP')
    mon = e.sym['gPlayerParty']
    e.w16(mon + 0x56, 1)
    texts = talk(e, answers=(True,))
    check('Elm\'s lab: the healing machine heals', bool(texts) and e.r16(mon + 0x56) == e.r16(mon + 0x58) > 1
          and not busy(e), (texts[:2], e.r16(mon + 0x56)))
    goto(e, 4, 6)
    ok_ = EG.save_and_continue(e)
    check('Elm\'s lab: save + continue inside', ok_ and where(e) == (ELM, (4, 6)) and people_at(e).get(1) == (6, 3),
          (where(e), people_at(e)))
    leave(e, ELM)

    # back from Mr. Pokémon: the officer
    script(e, '\tsetflag FLAG_GOT_MYSTERY_EGG_FROM_MR_POKEMON\n\tadditem ITEM_MYSTERY_EGG\n'
              '\tsetflag FLAG_ELM_CALLED_ABOUT_STOLEN_POKEMON\n\tclearflag FLAG_COP_IN_ELMS_LAB\n'
              '\tsetvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_MEET_OFFICER\n\treleaseall\n\tend\n')
    enter(e, ELM)
    check('Elm\'s lab: the officer stands in front of Elm', people_at(e).get(6) == (6, 4) or templates(e).get(6, (0, 0))[:2] == (6, 4),
          templates(e).get(6))
    e.ss(state('officer'))
    for x in (5, 6, 7):
        e.ls(state('officer')); e.f(2)
        goto(e, x, 8)
        walk(e, 'UP', 1, stop_on_script=False)
        e.f(10)
        seen = []
        texts = scene(e, log=lambda line: seen.append(pos(e)))
        check('Elm\'s lab: the officer\'s questions from x=%d, then he leaves' % x,
              bool(seen) and seen[0] == (5, 4) and var(e, 'VAR_SCENE_ELMS_LAB') == 2 and 6 not in people_at(e)
              and where(e) == (ELM, (5, 4)) and not busy(e), (seen[:1], where(e), sorted(people_at(e))))
    shot(e, 'elm_officer_gone')
    texts = talk_to(e, 1, answers=(True,))
    check('Elm\'s lab: Elm takes the Mystery Egg', flag(e, 'FLAG_GAVE_MYSTERY_EGG_TO_ELM')
          and var(e, 'VAR_SCENE_ELMS_LAB') == 6 and people_at(e).get(1) == (6, 3) and not busy(e),
          (people_at(e).get(1), texts[-1:]))
    e.ss(state('egg'))
    for x in (5, 6, 7):
        e.ls(state('egg')); e.f(2)
        goto(e, x, 8)
        walk(e, 'DOWN', 1, stop_on_script=False)
        e.f(10)
        seen = []
        texts = scene(e, log=lambda line: seen.append(people_at(e).get(2)))
        check('Elm\'s lab: the aide\'s Poké Balls at x=%d' % x,
              has_item(e, 'ITEM_POKE_BALL', 5) and bool(seen) and seen[0] == (x, 10)
              and people_at(e).get(2) == (2, 10) and var(e, 'VAR_SCENE_ELMS_LAB') == 2 and not busy(e),
              (seen[:1], people_at(e).get(2), where(e)))
    people(e, ELM)
    signs(e, ELM)
    leave(e, ELM)


def main():
    e = Emu(save=OUT + '/lab_save.sav')
    only = sys.argv[1:]
    for name, fn in (('oak', oaks_lab), ('late', elm_late), ('story', elm_story)):
        if not only or name in only:
            fn(e)
    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
