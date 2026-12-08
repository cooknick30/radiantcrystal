"""Route gates on FireRed's floor plans, end to end: every gate left by each of
its mats or doors and entered again from outside, its guard and everybody
else talked to, the counters solid; then the scenes that walk somebody (the
bicycle checks, Route 43's toll both ways, the restless forest, the badge
check and the black belts in the Victory Road gate), the Underground Path's
stairs, the Bug-Catching Contest through the National Park's two gates
(joined at each, left early at each, time up, the results), and save +
Continue in one gate.
Screenshots go to out/regress/<emu>/gate/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/gate.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/gate.py
"""
import glob
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (objects, base, pos, map_name, goto, face, talk, talk_to, templates, wait_idle, busy,  # noqa: E402
                   script, var, flag, const, walk)
import endgame as EG  # noqa: E402
import battle_tower as BT  # noqa: E402
from pokecenter import weekday  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'gate')
os.makedirs(SHOTS, exist_ok=True)
fails = []
OPPOSITE = {'UP': 'DOWN', 'DOWN': 'UP', 'LEFT': 'RIGHT', 'RIGHT': 'LEFT'}
STEP = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def where(e):
    return map_name(e), pos(e)


def shot(e, name):
    e.shot(os.path.join(SHOTS, name + '.png'))


def push(e, d, frames=40):
    e.f(frames, d)
    wait_idle(e, 900)
    e.f(30)


MAPS = {}       # map constant -> map.json
for _f in sorted(glob.glob(ROMDIR + '/data/maps/*/map.json')):
    _m = json.load(open(_f))
    MAPS[_m['id']] = _m


def gates():
    lays = json.load(open(ROMDIR + '/data/layouts/layouts.json'))['layouts']
    ids = {l['id']: (l['width'], l['height']) for l in lays if l and l.get('secondary_tileset') == 'gTileset_FrlgGate'}
    return {mid: ids[m['layout']] for mid, m in MAPS.items() if m.get('layout') in ids}


def way_out(size, x, y):
    """Which way the player leaves by the warp square (x, y), and the square he steps onto it from."""
    w, h = size
    if y == 1:
        return 'UP', (x, 2)                     # the door in the back wall
    if y >= h - 3 and (w, h) != (13, 9):
        return 'DOWN', (x, y - 1)               # a mat on the bottom row
    if x == 1:
        return 'LEFT', (2, y)
    if x == w - 2:
        return 'RIGHT', (w - 3, y)
    return None, None                           # the Underground Path's stairs


def leave(e, d, sq, on):
    """From sq onto the warp square and out of it."""
    goto(e, *sq)
    here = map_name(e)
    for _ in range(4):
        push(e, d, 30)
        if map_name(e) != here:
            return True
    return False


def doors(e, mapc, size, moved):
    """Each exit: out by it, and back in from where it leads."""
    m = MAPS[mapc]
    seen = set()
    for i, w in enumerate(m['warp_events']):
        sq = (w['x'], w['y'])
        d, front = way_out(size, *sq)
        if sq in seen or d is None or w['dest_map'] == mapc:
            continue
        seen.add(sq)
        if sq in moved:             # somebody stands on it (the black belts)
            continue
        warp(e, mapc, *front)
        dest = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
        out = leave(e, d, front, sq)
        got = where(e)
        near = abs(got[1][0] - dest['x']) + abs(got[1][1] - dest['y']) <= 1
        check('%s: %s by (%d,%d) -> %s' % (m['name'], d.lower(), sq[0], sq[1], w['dest_map']),
              out and got[0] == w['dest_map'] and near, got)
        if not out or got[0] != w['dest_map']:
            continue
        if mapc == 'MAP_SAFARI_ZONE_FUCHSIA_GATE_BETA':
            continue                # Crystal's unused Safari Zone gate: Fuchsia's door is shut, nobody gets in
        # back in: onto the outside door from the square he came out on
        for back in (OPPOSITE[d], 'UP', 'DOWN', 'LEFT', 'RIGHT'):
            warp(e, w['dest_map'], dest['x'] - STEP[back][0], dest['y'] - STEP[back][1])
            if pos(e) != (dest['x'] - STEP[back][0], dest['y'] - STEP[back][1]):
                continue
            push(e, back, 30)
            if map_name(e) == mapc:
                break
        got = where(e)
        ins = [(v['x'], v['y']) for v in m['warp_events']]
        ok = got[0] == mapc and min(abs(got[1][0] - x) + abs(got[1][1] - y) for x, y in ins) <= 1
        check('%s: in again from %s' % (m['name'], w['dest_map']), ok and not busy(e), got)


# squares behind a counter -> where the player talks from, and which way he faces
OVER_COUNTER = {
    (13, 9): lambda x, y: ((x, 4), 'UP') if y == 2 else ((x, 6), 'DOWN') if y == 8 else None,
    (9, 11): lambda x, y: ((3, y), 'LEFT') if x == 1 else ((5, y), 'RIGHT') if x == 7 else None,
}


def people(e, mapc, size=None):
    name = MAPS[mapc]['name']
    shown = {o[0]: o[1:3] for o in objects(e)}
    for lid in sorted(templates(e)):
        if lid not in shown:
            continue
        texts = []
        over = OVER_COUNTER.get(size, lambda x, y: None)(*shown[lid])
        if over:
            for _ in range(4):
                goto(e, *over[0])
                if pos(e) == over[0]:
                    break
                e.f(60)             # somebody pacing the lane
            face(e, over[1])
            texts = talk(e)
            check('%s: talk to object %d at %s over the counter' % (name, lid, shown[lid]),
                  bool(texts) and not busy(e), texts[:1])
            continue
        for _ in range(4):
            try:
                texts = talk_to(e, lid)
            except RuntimeError as err:
                print('     ' + str(err))
            if texts:
                break
        check('%s: talk to object %d at %s' % (name, lid, shown[lid]), bool(texts) and not busy(e), texts[:1])


def solid(e, mapc, sq, d):
    goto(e, *sq)
    if pos(e) != sq:        # somebody stands there
        return
    e.f(30, d); e.f(10)
    check('%s: %s of %s is solid' % (MAPS[mapc]['name'], d.lower(), sq), where(e) == (mapc, sq), where(e))


def bicycle(e, mapc):
    """Without a bicycle the guard turns the player back on every row; with one he passes."""
    name = MAPS[mapc]['name']
    script(e, '\tremoveitem ITEM_BICYCLE, 1\n\tsetvar %s, 0\n\treleaseall\n\tend\n'
           % MAPS[mapc]['coord_events'][0]['var'])
    for y in (4, 5, 6):
        warp(e, mapc, 8, y)
        walk(e, 'LEFT', 2)
        e.f(20)
        stopped = busy(e)
        talk(e)
        wait_idle(e)
        check('%s: no bicycle, row %d: turned back' % (name, y), stopped and where(e) == (mapc, (7, y)),
              (stopped, where(e)))
        if y == 5:
            shot(e, name + '_bicycle_check')
    script(e, '\tadditem ITEM_BICYCLE, 1\n\treleaseall\n\tend\n')
    warp(e, mapc, 8, 5)
    goto(e, 3, 5)
    check('%s: with a bicycle: through' % name, where(e) == (mapc, (3, 5)) and not busy(e), where(e))


def toll(e):
    """Route 43's gate while Team Rocket holds it: stopped and charged, from the north and from the south."""
    C = 'MAP_ROUTE_43_GATE'
    m = MAPS[C]
    script(e, '\tclearflag FLAG_ROUTE_43_GATE_ROCKETS\n\tclearflag FLAG_CLEARED_ROCKET_HIDEOUT\n\treleaseall\n\tend\n')
    for tag, wi, d in (('southbound', 0, 'DOWN'), ('northbound', 2, 'UP')):
        w = m['warp_events'][wi]
        dest = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
        script(e, '\tsetvar VAR_SCENE_ROUTE_43_GATE, SCENE_ROUTE43GATE_ROCKET_SHAKEDOWN\n\treleaseall\n\tend\n')
        money = e.r32(e.r32(e.sym['gSaveBlock1Ptr']) + 0x490) ^ e.r32(e.r32(e.sym['gSaveBlock2Ptr']) + 0xAC)
        warp(e, w['dest_map'], dest['x'], dest['y'] - STEP[d][1])
        e.f(40, d)
        for _ in range(60):
            e.f(10)
            if map_name(e) == C and busy(e):
                break
        for _ in range(40):
            e.f(10)
            if sorted(o[1:3] for o in objects(e) if o[0] in (2, 3)) != [(3, 5), (5, 5)]:
                break
        e.f(150)
        shot(e, 'route43_toll_' + tag)
        rockets = sorted(o[1:3] for o in objects(e) if o[0] in (2, 3))
        me = pos(e)
        want = [(3, 3), (4, 3)] if tag == 'southbound' else [(3, 8), (4, 8)]
        check('toll %s: the grunts step in front of the player' % tag, rockets == want and me == ((4, 2) if tag == 'southbound' else (4, 9)),
              (me, rockets))
        texts = talk(e)
        wait_idle(e)
        e.f(30)
        after = e.r32(e.r32(e.sym['gSaveBlock1Ptr']) + 0x490) ^ e.r32(e.r32(e.sym['gSaveBlock2Ptr']) + 0xAC)
        rockets = sorted(o[1:3] for o in objects(e) if o[0] in (2, 3))
        check('toll %s: paid 1000, the grunts step back' % tag,
              money - after == 1000 and rockets == [(3, 5), (5, 5)] and not busy(e), (money - after, rockets, texts[:1]))
        # and on through the gate
        out = m['warp_events'][2 - wi]
        d2, front = way_out((9, 11), out['x'], out['y'])
        ok = leave(e, d2, front, (out['x'], out['y']))
        check('toll %s: on through to %s' % (tag, out['dest_map']), ok and map_name(e) == out['dest_map'], where(e))
    script(e, '\tsetflag FLAG_ROUTE_43_GATE_ROCKETS\n\tsetflag FLAG_CLEARED_ROCKET_HIDEOUT\n\tsetvar VAR_SCENE_ROUTE_43_GATE, SCENE_ROUTE43GATE_NOOP\n\treleaseall\n\tend\n')


def restless_forest(e):
    """Route 34's gate to Ilex Forest while the forest is restless: the woman by the mat turns the player back."""
    C = 'MAP_ROUTE34_ILEX_NORTH_GATEHOUSE'
    script(e, '\tsetflag FLAG_FOREST_IS_RESTLESS\n'
              '\tsetvar VAR_SCENE_ROUTE_34_ILEX_FOREST_GATE, SCENE_ROUTE34ILEXFORESTGATE_TEACHER_BLOCKS_IF_FOREST_IS_RESTLESS\n'
              '\treleaseall\n\tend\n')
    warp(e, C, 4, 6)
    who = {o[0]: o[1:3] for o in objects(e)}
    check('restless forest: the woman stands beside the mat', who.get(4) == (5, 9), who)
    goto(e, 4, 8)
    walk(e, 'DOWN', 1)
    for _ in range(40):
        e.f(10)
        if pos(e) == (4, 7):
            break
    shot(e, 'ilex_gate_restless')
    texts = talk(e) if busy(e) else []
    wait_idle(e)
    e.f(20)
    who = {o[0]: o[1:3] for o in objects(e)}
    check('restless forest: walked back up, the woman returns to her square',
          bool(texts) and where(e) == (C, (4, 7)) and who.get(4) == (5, 9), (where(e), who.get(4), texts[:1]))
    script(e, '\tclearflag FLAG_FOREST_IS_RESTLESS\n\treleaseall\n\tend\n')
    warp(e, C, 4, 6)
    ok = leave(e, 'DOWN', (4, 8), (4, 9))
    check('calm forest: out by the mat to Ilex Forest', ok and map_name(e) == 'MAP_ILEX_FOREST', where(e))


def victory_road(e):
    C = 'MAP_VICTORY_ROAD_GATE'
    BADGES = ['FLAG_BADGE0%d_GET' % i for i in range(1, 9)]
    script(e, '\tclearflag %s\n\tsetvar VAR_SCENE_VICTORY_ROAD_GATE, SCENE_VICTORYROADGATE_BADGE_CHECK\n'
              '\tclearflag FLAG_OPENED_MT_SILVER\n\tclearflag FLAG_FOUGHT_SNORLAX\n\treleaseall\n\tend\n' % BADGES[7])
    warp(e, C, 7, 8)
    shot(e, 'victory_road_gate')
    who = {o[0]: o[1:3] for o in objects(e)}
    check('league gate: guard by the door, a black belt on each side mat',
          who.get(1) == (6, 2) and who.get(2) == (4, 10) and who.get(3) == (10, 10), who)
    goto(e, 7, 3)
    walk(e, 'UP', 1)
    e.f(30)
    texts = talk(e, press=False) if busy(e) else []
    wait_idle(e)
    check('league gate: 7 badges: stopped in front of the door, stepped back', bool(texts) and where(e) == (C, (7, 3)),
          (where(e), texts[:1]))
    for lid, sq in ((2, (4, 9)), (3, (10, 9))):
        goto(e, *sq)
        e.f(40, 'DOWN'); e.f(20)
        check('league gate: black belt %d keeps his mat' % lid, where(e) == (C, sq), where(e))
    script(e, '\tsetflag %s\n\treleaseall\n\tend\n' % BADGES[7])
    goto(e, 7, 3)
    walk(e, 'UP', 1)
    e.f(30)
    texts = talk(e, press=False) if busy(e) else []
    wait_idle(e)
    check('league gate: 8 badges: let through', bool(texts) and where(e) == (C, (7, 2)), (where(e), texts[:1]))
    ok = leave(e, 'UP', (7, 2), (7, 1))
    check('league gate: the door leads to Victory Road', ok and map_name(e) == 'MAP_VICTORY_ROAD', where(e))
    script(e, '\tsetflag FLAG_OPENED_MT_SILVER\n\tsetflag FLAG_FOUGHT_SNORLAX\n\treleaseall\n\tend\n')
    doors(e, C, (15, 12), set())


def underground(e, mapc):
    m = MAPS[mapc]
    w = m['warp_events'][2]
    warp(e, mapc, 9, 4)
    goto(e, 8, 4)
    here = map_name(e)
    for _ in range(3):
        push(e, 'LEFT', 30)
        if map_name(e) != here:
            break
    dest = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
    got = where(e)
    check('%s: the stairs lead down to the Underground Path' % m['name'],
          got[0] == w['dest_map'] and abs(got[1][0] - dest['x']) + abs(got[1][1] - dest['y']) <= 1, got)
    # and back up
    for d in ('UP', 'DOWN', 'LEFT', 'RIGHT'):
        warp(e, w['dest_map'], dest['x'] - STEP[d][0], dest['y'] - STEP[d][1])
        if pos(e) != (dest['x'] - STEP[d][0], dest['y'] - STEP[d][1]):
            continue
        push(e, d, 30)
        if map_name(e) == mapc:
            break
    got = where(e)
    check('%s: back up the stairs' % m['name'], got[0] == mapc and abs(got[1][0] - 7) + abs(got[1][1] - 4) <= 1
          and not busy(e), got)
    shot(e, m['name'] + '_stairs')


def scene(e, answers=(), press=False):
    """Follow a scene that starts by itself (or by A): (texts, where everybody stood)."""
    seen = BT.Seen()
    if press:
        e.press('A', 2, 4)
    for _ in range(40):         # (it starts a moment after the player arrives)
        if busy(e):
            break
        e.f(2)
    texts = BT.drive(e, seen, list(answers) + [None])
    wait_idle(e)
    e.f(60)
    return texts, seen


G35, G36 = 'MAP_ROUTE35_NATIONAL_PARK_GATEHOUSE', 'MAP_ROUTE36_NATIONAL_PARK_GATEHOUSE'
CONTEST = 'MAP_NATIONAL_PARK_BUG_CATCHING_CONTEST'
CONTESTANTS = {2: (3, 5), 3: (5, 5), 4: (3, 6), 5: (7, 5), 6: (9, 5), 7: (6, 6), 8: (4, 6), 9: (9, 6), 10: (10, 6),
               11: (7, 6)}


def sign(e, mapc, at, d='UP'):
    goto(e, *at)
    face(e, d)
    texts = talk(e)
    wait_idle(e)
    check('%s: the contest\'s notice is read from %s' % (MAPS[mapc]['name'], at), bool(texts) and
          'Contest' in ' '.join(texts) and not busy(e), texts[:1])


def results(e, tag, texts):
    """The ceremony in Route 36's gate: the player among the contestants, the
    way from mat to mat free."""
    who = {o[0]: o[1:3] for o in objects(e)}
    there = {i: sq for i, sq in who.items() if i in CONTESTANTS}
    party = e.r8(e.sym['gPlayerPartyCount'])
    check('%s: the results are read out with the player beside the contestants' % tag,
          where(e) == (G36, (2, 6)) and not busy(e) and who.get(12) == (6, 2) and 1 not in who and
          len(there) >= 3 and all(CONTESTANTS[i] == sq for i, sq in there.items()) and
          any('winner' in t for t in texts) and not flag(e, 'FLAG_ENGINE_BUG_CONTEST_TIMER') and party == 6,
          (where(e), who, party, texts[-1:]))
    shot(e, 'park_gate_results_' + tag.split(':')[0].replace(' ', '_'))


def park(e):
    """The Bug-Catching Contest through the National Park's two gates."""
    reset = '\tclearflag FLAG_ENGINE_DAILY_BUG_CONTEST\n\tclearflag FLAG_ENGINE_BUG_CONTEST_TIMER\n\treleaseall\n\tend\n'
    people_at = lambda: {o[0]: o[1:3] for o in objects(e)}      # noqa: E731

    # a day without a contest: the everyday officers, the notices
    day = weekday(e, (0, 1, 3, 5))
    script(e, reset)
    warp(e, G36, 8, 5)
    who = people_at()
    check('park gates, no contest today (weekday %s): Route 36\'s officer behind the counter' % day,
          who.get(12) == (6, 2) and 1 not in who and not set(who) & set(CONTESTANTS), who)
    sign(e, G36, (9, 4))
    warp(e, G35, 4, 6)
    who = people_at()
    check('park gates, no contest today: Route 35\'s officer behind the counter, the boy in the lane',
          who.get(3) == (1, 4) and 2 in who and 1 not in who, who)
    sign(e, G35, (5, 2))

    # a contest day, joined at Route 35's gate from below the officer
    day = weekday(e, (2, 4, 6))
    script(e, reset)
    warp(e, G35, 4, 6)
    who = people_at()
    check('contest day (weekday %s): Route 35\'s contest officer beside the door' % day,
          who.get(1) == (3, 2) and 2 not in who and 3 not in who, who)
    shot(e, 'park_gate_35_contest_day')
    goto(e, 3, 3)
    face(e, 'UP')
    texts, seen = scene(e, [True, True], press=True)
    check('Route 35 gate: joined from below the officer: round him and out by the door into the contest',
          seen.has(G35, (4, 3), _1=(3, 2)) and seen.has(G35, (4, 2)) and seen.has(G35, (4, 1)) and
          where(e) == (CONTEST, (10, 47)) and flag(e, 'FLAG_ENGINE_BUG_CONTEST_TIMER') and not busy(e) and
          e.r8(e.sym['gPlayerPartyCount']) == 1, (where(e), texts[-1:]))
    # back in early: met in the doorway, steps down beside the officer; "no" sends him out again
    goto(e, 10, 47)
    e.f(30, 'DOWN')
    texts, seen = scene(e, [False])
    check('Route 35 gate: back early, not finished: beside the officer, then out by the door again',
          seen.has(G35, (4, 2), _1=(3, 2)) and not seen.has(G35, (4, 3)) and where(e) == (CONTEST, (10, 47)) and
          flag(e, 'FLAG_ENGINE_BUG_CONTEST_TIMER') and not busy(e), (where(e), texts[-1:]))
    # "yes": on to Route 36's gate for the results
    goto(e, 11, 47)
    e.f(30, 'DOWN')
    texts, seen = scene(e, [True])
    check('Route 35 gate: back early, finished: taken to Route 36\'s gate, onto the park\'s mat and beside the others',
          seen.has(G35, (4, 2), _1=(3, 2)) and seen.has(G36, (1, 5)) and seen.has(G36, (2, 5)), where(e))
    results(e, 'left at Route 35', texts)
    ok = leave(e, 'RIGHT', (10, 5), (11, 5))
    check('after the results: past the contestants and out to Route 36', ok and map_name(e) == 'MAP_ROUTE36',
          where(e))

    # joined at Route 36's gate
    script(e, reset)
    warp(e, G36, 8, 5)
    who = people_at()
    check('contest day: Route 36\'s contest officer above the park\'s mat', who.get(1) == (1, 4) and 12 not in who and
          not set(who) & set(CONTESTANTS), who)
    shot(e, 'park_gate_36_contest_day')
    goto(e, 2, 4)
    face(e, 'LEFT')
    texts, seen = scene(e, [True, True], press=True)
    check('Route 36 gate: joined: into the contest', where(e) == (CONTEST, (33, 18)) and
          flag(e, 'FLAG_ENGINE_BUG_CONTEST_TIMER') and not busy(e), (where(e), texts[-1:]))
    goto(e, 33, 18)
    e.f(30, 'RIGHT')
    texts, seen = scene(e, [False])
    check('Route 36 gate: back early, not finished: asked on the mat below the officer, then out again',
          seen.has(G36, (1, 5), _1=(1, 4)) and where(e) == (CONTEST, (33, 18)) and not busy(e),
          (where(e), texts[-1:]))
    goto(e, 33, 19)
    e.f(30, 'RIGHT')
    texts, seen = scene(e, [True])
    check('Route 36 gate: back early, finished: down and across to the others',
          seen.has(G36, (1, 5), _1=(1, 4)) and seen.has(G36, (1, 6)), where(e))
    results(e, 'left at Route 36', texts)
    ok = EG.save_and_continue(e)
    check('park gate: save + continue among the contestants', ok and where(e) == (G36, (2, 6)), where(e))
    ok = leave(e, 'LEFT', (2, 5), (1, 5))
    check('after the results: out by the park\'s mat', ok and map_name(e) == 'MAP_NATIONAL_PARK', where(e))

    # joined at Route 35's gate from beside the officer; the contest's time runs out
    script(e, reset)
    warp(e, G35, 4, 6)
    goto(e, 4, 2)
    face(e, 'LEFT')
    texts, seen = scene(e, [True, True], press=True)
    check('Route 35 gate: joined from beside the officer: straight out by the door',
          seen.has(G35, (4, 1)) and not seen.has(G35, (4, 3)) and where(e) == (CONTEST, (10, 47)) and not busy(e),
          (where(e), texts[-1:]))
    script(e, '\tgoto Crystal_EventScript_BugContestWarpToResults\n', frames=2)
    texts, seen = scene(e)
    results(e, 'time up', texts)
    script(e, reset)


def main():
    e = Emu(save=OUT + '/gate_save.sav')
    base(e)
    # no wild Pokémon on the routes and in the forest outside the doors
    script(e, '\tsetvar VAR_REPEL_STEP_COUNT, 250\n\treleaseall\n\tend\n')
    todo = gates()
    check('27 gates on FireRed\'s plans', len(todo) == 27, len(todo))
    weekday(e, (0, 1, 3, 5))        # no Bug-Catching Contest today (it has its own part: park)
    only = sys.argv[1:]

    for mapc, size in sorted(todo.items()):
        if only and mapc not in only or mapc == 'MAP_VICTORY_ROAD_GATE':
            continue
        m = MAPS[mapc]
        first = m['warp_events'][0]
        d, front = way_out(size, first['x'], first['y'])
        warp(e, mapc, *front)
        shot(e, m['name'])
        doors(e, mapc, size, set())
        checked = size == (13, 9) and m.get('coord_events')
        if checked:         # the guard's line is checked below
            script(e, '\tadditem ITEM_BICYCLE, 1\n\treleaseall\n\tend\n')
        warp(e, mapc, *front)
        people(e, mapc, size)
        if size == (13, 9):
            for x in (2, 6, 10):
                solid(e, mapc, (x, 4), 'UP')
                solid(e, mapc, (x, 6), 'DOWN')
            if checked:
                bicycle(e, mapc)
                script(e, '\tremoveitem ITEM_BICYCLE, 1\n\treleaseall\n\tend\n')
        elif size == (9, 11):
            for y in (2, 5, 9):
                solid(e, mapc, (3, y), 'LEFT')
                solid(e, mapc, (5, y), 'RIGHT')
            for x in (3, 5):
                goto(e, x, 9)
                e.f(40, 'DOWN'); e.f(40)
                check('%s: (%d,9) beside the mat stays inside' % (m['name'], x), where(e) == (mapc, (x, 9)), where(e))
        else:
            underground(e, mapc)

    if not only or 'toll' in only:
        toll(e)
    if not only or 'forest' in only:
        restless_forest(e)
    if not only or 'league' in only:
        victory_road(e)
    if not only or 'park' in only:
        park(e)

    if not only or 'save' in only:
        C = 'MAP_ROUTE_7_SAFFRON_GATE'
        warp(e, C, 8, 6)
        ok = EG.save_and_continue(e)
        check('save + continue', ok and where(e) == (C, (8, 6)), where(e))
        shot(e, 'after_continue')
        people(e, C, (13, 9))
        ok = leave(e, 'RIGHT', (10, 5), (11, 5))
        check('after continue: out by the east mat', ok and map_name(e) == 'MAP_SAFFRON_CITY', where(e))

    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
