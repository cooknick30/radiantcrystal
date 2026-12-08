"""Goldenrod's Radio Tower on Emerald's Weather Institute (emerald_radio_tower.py).

Three visits:
  * before Team Rocket: the black belt stands under 2F's stairs and nobody gets past him;
  * the takeover, played as the story goes: every grunt, scientist and executive
    sees the player from where he stands and battles, the false director's scene
    on 5F, the barrier on 3F (shut, the slot without the CARD KEY, then with it),
    the boss in the studio and the director walking in with the CLEAR BELL;
  * afterwards: in by the city's door, the three clerks across the counter (the
    Lucky Number Man steps to his computer and back), every person and sign on
    every floor, the Ultra Ball, every staircase both ways, out by the mat;
  * Lavender's tower: in by the door, the receptionist across her counter,
    everybody and both signs, the officer before the stairs that lead nowhere.
Screenshots go to out/regress/<emu>/radio/. Exit status 1 on any failure.

    python3 porting/playtest/regress/radio.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/radio.py
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from kanto import (objects, templates, base, pos, map_name, goto, talk, talk_to, busy, script, flag, var,
                   walk, face, warp, has_item, beaten, path_to, _passable)  # noqa: E402
import lab as L  # noqa: E402
from lab import check, where, MAPS, push  # noqa: E402

SHOTS = os.path.join(OUT, 'regress', L.EMU, 'radio')
os.makedirs(SHOTS, exist_ok=True)
F = {n: 'MAP_RADIO_TOWER_%dF' % n for n in range(1, 6)}
FOLDER = {n: 'RadioTower_%dF' % n for n in range(1, 6)}
STEP = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}
ROCKETS, AFTER, CIVILIANS = ('FLAG_RADIO_TOWER_ROCKET_TAKEOVER', 'FLAG_RADIO_TOWER_CIVILIANS_AFTER',
                             'FLAG_GOLDENROD_CITY_CIVILIANS')
BLACK_BELT, CARD_KEY_USED = 'FLAG_RADIO_TOWER_BLACKBELT_BLOCKS_STAIRS', 'FLAG_USED_THE_CARD_KEY_IN_THE_RADIO_TOWER'
SCENE = 'VAR_SCENE_RADIO_TOWER_5F'
GATE = (14, 5)
SLOT = 'RadioTower3F_CardKeySlotScript'
CLERKS = (1, 5, 6)                  # 1F: behind the counter
COUNTER_ROW, CLERK_ROW = 8, 7
LOG = []


def trainers(n):
    """{object's script: TRAINER_x} of floor n."""
    s = open(os.path.join(ROMDIR, 'data/maps', FOLDER[n], 'scripts.inc')).read()
    return dict(re.findall(r'^(\w+)::\n\ttrainerbattle_single (\w+)', s, re.M))


def people(e):
    return {o[0]: tuple(o[1:3]) for o in objects(e)}


def name(mapc):
    return MAPS[mapc]['name']


def stairs(e, here, n):
    w = MAPS[here]['warp_events'][n]
    d = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
    goto(e, w['x'], w['y'] + 1, log=LOG)
    push(e, 'UP', 30)
    e.f(40)
    want = (w['dest_map'], (d['x'], d['y'] + 1))
    check('%s: the stairs at (%d,%d) lead to %s, one step out of its stairs at (%d,%d)'
          % (name(here), w['x'], w['y'], name(w['dest_map']), d['x'], d['y']),
          where(e) == want and not busy(e), where(e))


def set_state(e, body):
    script(e, body + '\treleaseall\n\tend\n')
    e.f(10)


# ---- before the takeover ---------------------------------------------------------------
def before(e):
    base(e)
    set_state(e, '\tclearflag %s\n\tsetflag %s\n\tsetflag %s\n\tclearflag %s\n' % (BLACK_BELT, ROCKETS, AFTER, CIVILIANS))
    warp(e, F[2], 5, 3)
    e.f(30)
    w = MAPS[F[2]]['warp_events'][0]
    check('2F before the takeover: the black belt stands under the stairs to 3F',
          people(e).get(7) == (w['x'], w['y'] + 1), people(e))
    blocked = path_to(e, w['x'], w['y']) is None
    goto(e, w['x'], w['y'] + 2)
    push(e, 'UP', 30)
    check('2F before the takeover: no way past him', blocked and where(e) == (F[2], (w['x'], w['y'] + 2)), where(e))
    t = talk(e)
    check('2F before the takeover: he says why', bool(t) and not busy(e), t[:1])
    e.shot(os.path.join(SHOTS, '2f_black_belt.png'))


# ---- the takeover ----------------------------------------------------------------------
def seen_by(e, n, done):
    """Walk into the sight of every trainer of this floor that can be reached and has not battled."""
    mapc = F[n]
    ok = _passable(e)
    here = templates(e)
    for lid, o in enumerate(MAPS[mapc]['object_events'], 1):
        tr = trainers(n).get(o['script'])
        if not tr or lid not in here or (lid, n) in done or beaten(e, tr):
            if tr and beaten(e, tr):
                done.add((lid, n))
            continue
        d = o['movement_type'].replace('MOVEMENT_TYPE_FACE_', '')
        spot = None
        if d in STEP:
            dx, dy = STEP[d]
            for k in range(int(o['trainer_sight_or_berry_tree_id']), 0, -1):
                sq = (o['x'] + k * dx, o['y'] + k * dy)
                between = [(o['x'] + j * dx, o['y'] + j * dy) for j in range(1, k + 1)]
                if all(ok(*b) for b in between) and path_to(e, *sq) is not None:
                    spot = sq
                    break
            if spot is None:
                continue                    # (in the floor's other room)
            goto(e, *spot, log=LOG)
            if busy(e):
                talk(e, press=False, log=LOG)
            what = 'sees the player at %s' % (spot,)
        else:                               # he turns on the spot: walk up to him
            if path_to(e, o['x'], o['y'], adjacent=True) is None:
                continue
            talk_to(e, lid, log=LOG)
            what = 'battles when spoken to'
        done.add((lid, n))
        check('%s: %s at (%d,%d) %s and battles' % (name(mapc), tr, o['x'], o['y'], what),
              beaten(e, tr) and not busy(e), where(e))


def takeover(e):
    base(e)
    body = '\tclearflag %s\n\tsetflag %s\n\tsetflag %s\n\tsetflag %s\n\tclearflag %s\n' % (
        ROCKETS, AFTER, CIVILIANS, BLACK_BELT, CARD_KEY_USED)
    body += '\tclearflag FLAG_CLEARED_RADIO_TOWER\n\tsetvar %s, SCENE_RADIOTOWER5F_FAKE_DIRECTOR\n' % SCENE
    for n in F:
        body += ''.join('\tcleartrainerflag %s\n' % t for t in trainers(n).values())
    body += ''.join('\tcleartrainerflag %s\n' % t for t in ('TRAINER_EXECUTIVE_M_3', 'TRAINER_EXECUTIVE_M_1'))
    body += ''.join('\tremoveitem %s, 1\n' % i for i in ('ITEM_CARD_KEY', 'ITEM_BASEMENT_KEY', 'ITEM_CLEAR_BELL'))
    set_state(e, body)
    done = set()
    L.enter(e, F[1])
    mat = [(w['x'], w['y']) for w in MAPS[F[1]]['warp_events'][:2]]
    check('1F in the takeover: in by the city\'s door', map_name(e) == F[1] and pos(e) in mat, where(e))
    seen_by(e, 1, done)
    e.shot(os.path.join(SHOTS, '1f_takeover.png'))
    stairs(e, F[1], 2)
    seen_by(e, 2, done)
    e.shot(os.path.join(SHOTS, '2f_takeover.png'))
    stairs(e, F[2], 0)
    seen_by(e, 3, done)

    # the barrier on 3F
    x, y = GATE
    check('3F: the partition and its barrier shut the stairs to the studios off',
          path_to(e, x + 2, y) is None, where(e))
    goto(e, x - 1, y, log=LOG)
    push(e, 'RIGHT', 30)
    check('3F: no way through the barrier', where(e) == (F[3], (x - 1, y)), where(e))
    e.shot(os.path.join(SHOTS, '3f_barrier.png'))
    face(e, 'RIGHT')
    t = talk(e)
    check('3F: the slot without the CARD KEY', len(t) == 1 and not flag(e, CARD_KEY_USED) and not busy(e), t)

    # the false director first, as the story goes (he has the BASEMENT KEY)
    stairs(e, F[3], 1)
    seen_by(e, 4, done)
    stairs(e, F[4], 0)
    ev = next(c for c in MAPS[F[5]]['coord_events'] if c['script'] == 'RadioTower5F_FakeDirectorScript')
    goto(e, ev['x'], ev['y'] - 1, log=LOG)
    walk(e, 'DOWN', 1)
    t = talk(e, press=False, log=LOG)
    got = (people(e).get(1), has_item(e, 'ITEM_BASEMENT_KEY'), var(e, SCENE), beaten(e, 'TRAINER_EXECUTIVE_M_3'))
    check('5F: the false director sees the player at (%d,%d), walks up to him, battles and hands over the BASEMENT KEY'
          % (ev['x'], ev['y']), got == ((ev['x'], ev['y'] + 1), True, 1, True) and not busy(e), (got, t[:1]))
    e.shot(os.path.join(SHOTS, '5f_false_director.png'))
    stairs(e, F[5], 0)
    stairs(e, F[4], 1)

    # the CARD KEY opens the barrier
    set_state(e, '\tadditem ITEM_CARD_KEY, 1\n')
    goto(e, x - 1, y, log=LOG)
    face(e, 'RIGHT')
    t = talk(e)
    check('3F: the CARD KEY goes into the slot and the barrier is gone', len(t) == 2 and flag(e, CARD_KEY_USED)
          and not busy(e), t)
    e.shot(os.path.join(SHOTS, '3f_open.png'))
    goto(e, x + 1, y, log=LOG)
    check('3F: through the doorway', where(e) == (F[3], (x + 1, y)), where(e))
    goto(e, x, y, log=LOG)
    face(e, 'RIGHT')
    e.press('A'); e.f(30)
    check('3F: nothing to press in the open doorway', not busy(e), where(e))
    seen_by(e, 3, done)
    stairs(e, F[3], 2)
    seen_by(e, 4, done)
    stairs(e, F[4], 2)
    seen_by(e, 5, done)

    # the boss in the studio
    ev = next(c for c in MAPS[F[5]]['coord_events'] if c['script'] == 'RadioTower5FRocketBossScript')
    goto(e, ev['x'], ev['y'] - 1, log=LOG)
    walk(e, 'DOWN', 1)
    t = talk(e, press=False, log=LOG)
    got = (where(e), flag(e, 'FLAG_CLEARED_RADIO_TOWER'), has_item(e, 'ITEM_CLEAR_BELL'), var(e, SCENE),
           sorted(k for k in people(e) if k in (1, 2, 3)))
    check('5F: the boss calls the player over, battles; the director walks in with the CLEAR BELL and out again',
          got == ((F[5], (ev['x'] - 2, ev['y'])), True, True, 2, []) and not busy(e), (got, t[:1]))
    e.shot(os.path.join(SHOTS, '5f_after_boss.png'))
    every = {(lid, n) for n in F for lid, o in enumerate(MAPS[F[n]]['object_events'], 1)
             if o['script'] in trainers(n)}
    check('the takeover: all %d trainers battled' % len(every), done == every, sorted(every - done))


# ---- afterwards ------------------------------------------------------------------------
def room(e, n, talked, read):
    """Everybody and every sign that can be reached from here."""
    mapc = F[n]
    here = templates(e)
    for lid, o in enumerate(MAPS[mapc]['object_events'], 1):
        if (n, lid) in talked or lid not in here or (o['flag'] != '0' and flag(e, o['flag'])):
            continue
        if (n, lid) in [(1, c) for c in CLERKS] or path_to(e, o['x'], o['y'], adjacent=True) is None:
            continue
        if o['script'].endswith('BuenaPrizeReceptionist'):
            set_state(e, '\tremoveitem ITEM_BLUE_CARD, 1\n')      # (with BUENA's card she opens her list of prizes)
        t = []
        for _ in range(4):              # (one who wanders may step away as the player turns to him)
            try:
                t = t or talk_to(e, lid, answers=(False, False), log=LOG)
            except RuntimeError as err:
                print('     ' + str(err))
        talked.add((n, lid))
        item = o['graphics_id'].endswith('ITEM_BALL')
        check('%s: object %d (%s) %s' % (name(mapc), lid, o['script'], 'is picked up' if item else 'talks'),
              bool(t) and not busy(e) and (not item or has_item(e, 'ITEM_ULTRA_BALL')), t[:1])
    ok = _passable(e)
    for k, b in enumerate(MAPS[mapc].get('bg_events', [])):
        if (n, k) in read or b['script'] == SLOT:
            continue
        spot = None
        for d in ('UP', 'LEFT', 'RIGHT', 'DOWN'):
            dx, dy = STEP[d]
            sq = (b['x'] - dx, b['y'] - dy)
            if ok(*sq) and path_to(e, *sq) is not None:
                spot = sq, d
                break
        if not spot:
            continue
        goto(e, *spot[0], log=LOG)
        face(e, spot[1])
        t = talk(e, answers=(False,))
        read.add((n, k))
        check('%s: read %s at (%d,%d) from %s' % (name(mapc), b['script'], b['x'], b['y'], spot[0]),
              bool(t) and not busy(e), t[:1])
        e.f(20, spot[1]); e.f(10)
        check('%s: (%d,%d) is solid' % (name(mapc), b['x'], b['y']), where(e) == (mapc, spot[0]), where(e))


def afterwards(e):
    base(e)
    set_state(e, '\tsetflag %s\n\tclearflag %s\n\tclearflag %s\n\tsetflag %s\n\tsetflag %s\n\tsetvar %s, SCENE_RADIOTOWER5F_NOOP\n'
              '\tclearflag FLAG_RADIO_TOWER_5F_ULTRA_BALL\n\tremoveitem ITEM_ULTRA_BALL, 99\n'
              % (ROCKETS, AFTER, CIVILIANS, BLACK_BELT, CARD_KEY_USED, SCENE))
    talked, read = set(), set()
    L.enter(e, F[1])
    mat = [(w['x'], w['y']) for w in MAPS[F[1]]['warp_events'][:2]]
    check('1F: in by the city\'s door, onto the mat', map_name(e) == F[1] and pos(e) in mat and not busy(e), where(e))
    e.shot(os.path.join(SHOTS, '1f.png'))
    # the clerks: across the counter, and no way in behind it
    for lid in CLERKS:
        o = MAPS[F[1]]['object_events'][lid - 1]
        check('1F: object %d (%s) stands behind the counter, facing the door' % (lid, o['script']),
              people(e).get(lid) == (o['x'], CLERK_ROW) and o['movement_type'].endswith('FACE_DOWN')
              and path_to(e, o['x'], o['y'], adjacent=True) is None, people(e).get(lid))
        goto(e, o['x'], COUNTER_ROW + 1, log=LOG)
        face(e, 'UP')
        t = talk(e, answers=(False, False))
        talked.add((1, lid))
        check('1F: object %d (%s) talks across the counter' % (lid, o['script']), bool(t) and not busy(e), t[:1])
        check('1F: object %d is back in his place' % lid, people(e).get(lid) == (o['x'], CLERK_ROW), people(e).get(lid))
    e.shot(os.path.join(SHOTS, '1f_counter.png'))
    room(e, 1, talked, read)
    # up through the left of the tower, down again, up through the right
    for n, k in ((1, 2), (2, None), (2, 0), (3, None), (3, 1), (4, None), (4, 0), (5, None), (5, 0), (4, 1),
                 (3, 2), (4, None), (4, 2), (5, None), (5, 1), (4, 3), (3, 0), (2, 1)):
        if k is None:
            room(e, n, talked, read)
            e.shot(os.path.join(SHOTS, '%df_%d.png' % (n, len(talked))))
        else:
            stairs(e, F[n], k)
    want_people = {(n, lid) for n in F for lid, o in enumerate(MAPS[F[n]]['object_events'], 1)
                   if o['flag'] not in (ROCKETS, BLACK_BELT)}
    want_signs = {(n, k) for n in F for k, b in enumerate(MAPS[F[n]].get('bg_events', [])) if b['script'] != SLOT}
    check('afterwards: all %d people met' % len(want_people), talked == want_people, sorted(want_people ^ talked))
    check('afterwards: all %d signs read' % len(want_signs), read == want_signs, sorted(want_signs ^ read))
    L.leave(e, F[1])


def lavender(e):
    base(e)
    mapc = 'MAP_LAV_RADIO_TOWER_1F'
    m = MAPS[mapc]
    L.enter(e, mapc)
    mat = [(w['x'], w['y']) for w in m['warp_events']]
    check('Lavender: in by the town\'s door, onto the mat', map_name(e) == mapc and pos(e) in mat and not busy(e), where(e))
    o = m['object_events'][0]
    check('Lavender: the receptionist stands behind the counter, facing the door',
          people(e).get(1) == (o['x'], CLERK_ROW) and o['movement_type'].endswith('FACE_DOWN')
          and path_to(e, o['x'], o['y'], adjacent=True) is None, people(e).get(1))
    goto(e, o['x'], COUNTER_ROW + 1)
    face(e, 'UP')
    t = talk(e, answers=(False, False))
    check('Lavender: she talks across the counter', bool(t) and not busy(e), t[:1])
    L.people(e, mapc, skip=(1,))
    L.signs(e, mapc)
    officer = m['object_events'][1]
    check('Lavender: the officer stands before the stairs, and they are shut',
          people(e).get(2) == (officer['x'], officer['y']) and path_to(e, officer['x'], officer['y'] - 1) is None,
          people(e).get(2))
    e.shot(os.path.join(SHOTS, 'lavender.png'))
    L.leave(e, mapc)


def main():
    e = Emu(save=os.path.join(OUT, 'radio_%s.sav' % L.EMU))
    for part in (before, takeover, afterwards, lavender):
        if len(sys.argv) > 1 and part.__name__ not in sys.argv[1:]:
            continue
        part(e)
    e.quit()
    print('%d FAILED' % len(L.fails) if L.fails else 'all passed')
    sys.exit(1 if L.fails else 0)


if __name__ == '__main__':
    main()
