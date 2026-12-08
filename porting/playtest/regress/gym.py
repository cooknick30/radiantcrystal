"""Kanto's gyms and the Fighting Dojo on FireRed's floor plans, end to end:
each room entered from its city, everybody in it walked to from the door and
talked to (so the way through Koga's unseen walls, Blue's partitions and
Lt. Surge's switched-off beam is open), the statues, cans and scrolls read,
the Machine Part found, every trainer's line of sight starting his battle,
every one of Saffron's warp panels stepped on, the Rocket's scene in
Cerulean, and save + Continue.
Screenshots go to out/regress/<emu>/gym/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/gym.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/gym.py
    ... gym.py MAP_PEWTER_GYM sight rocket save      (only these)
"""
import glob
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (objects, base, pos, map_name, goto, face, talk, talk_to, templates, wait_idle, busy,  # noqa: E402
                   script, flag, const, has_item, BATTLE_CB2)
import endgame as EG  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'gym')
os.makedirs(SHOTS, exist_ok=True)
fails = []
STEP = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}
GYMS = ['MAP_PEWTER_GYM', 'MAP_CERULEAN_GYM', 'MAP_VERMILION_GYM', 'MAP_CELADON_GYM', 'MAP_FUCHSIA_GYM',
        'MAP_SAFFRON_GYM', 'MAP_VIRIDIAN_GYM', 'MAP_FIGHTING_DOJO']
SIZES = {'MAP_PEWTER_GYM': (13, 16), 'MAP_CERULEAN_GYM': (17, 20), 'MAP_VERMILION_GYM': (11, 21),
         'MAP_CELADON_GYM': (13, 20), 'MAP_FUCHSIA_GYM': (15, 23), 'MAP_SAFFRON_GYM': (29, 25),
         'MAP_VIRIDIAN_GYM': (20, 24), 'MAP_FIGHTING_DOJO': (13, 16)}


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
LAYOUTS = {l['id']: l for l in json.load(open(ROMDIR + '/data/layouts/layouts.json'))['layouts'] if l}


def blocks(mapc):
    lay = LAYOUTS[MAPS[mapc]['layout']]
    d = open(os.path.join(ROMDIR, lay['blockdata_filepath']), 'rb').read()
    g = struct.unpack('<%dH' % (len(d) // 2), d)
    return lay['width'], lay['height'], g


def floor(mapc, x, y):
    """A square the player walks on (no wall, not water)."""
    w, h, g = blocks(mapc)
    return 0 <= x < w and 0 <= y < h and not g[y * w + x] & 0xC00 and g[y * w + x] >> 12 == 3


def scripts(mapc):
    return open(os.path.join(ROMDIR, 'data/maps', MAPS[mapc]['name'], 'scripts.inc')).read()


def settle(e, beaten=True):
    """Everybody at home, the story's scenes over, every trainer beaten (or not)."""
    body = ['\tsetflag FLAG_CERULEAN_GYM_ROCKET', '\tclearflag FLAG_TRAINERS_IN_CERULEAN_GYM',
            '\tsetvar VAR_SCENE_CERULEAN_GYM, SCENE_CERULEANGYM_NOOP', '\tclearflag FLAG_VIRIDIAN_GYM_BLUE',
            '\tclearflag FLAG_PICKED_UP_FOCUS_BAND', '\tclearflag FLAG_FOUND_MACHINE_PART_IN_CERULEAN_GYM',
            '\tremoveitem ITEM_MACHINE_PART, 1']
    for mapc in GYMS:
        s = scripts(mapc)
        for t in sorted(set(re.findall(r'\bTRAINER_[A-Z0-9_]+', s))):
            body.append('\t%s %s' % ('settrainerflag' if beaten else 'cleartrainerflag', t))
        for f in sorted(set(re.findall(r'\bFLAG_ENGINE_[A-Z]+BADGE\b', s))):
            body.append('\tsetflag ' + f)
    for i in range(0, len(body), 40):
        script(e, '\n'.join(body[i:i + 40]) + '\n\treleaseall\n\tend\n')


def enter(e, mapc):
    """In by the city's door."""
    m = MAPS[mapc]
    w = m['warp_events'][0]
    dest = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
    warp(e, w['dest_map'], dest['x'], dest['y'] + 1)
    push(e, 'UP', 30)
    got = where(e)
    check('%s: in by the door from %s' % (m['name'], w['dest_map']),
          got == (mapc, (w['x'], w['y'])) and not busy(e), got)
    return (w['x'], w['y'])


def leave(e, mapc):
    m = MAPS[mapc]
    w = m['warp_events'][0]
    goto(e, w['x'], w['y'] - 1)
    for _ in range(4):
        push(e, 'DOWN', 30)
        if map_name(e) != mapc:
            break
    dest = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
    got = where(e)
    if got[0] != w['dest_map']:
        shot(e, m['name'] + '_stuck')
        print('     busy', busy(e), objects(e))
    check('%s: out by the mat to %s' % (m['name'], w['dest_map']),
          got[0] == w['dest_map'] and abs(got[1][0] - dest['x']) + abs(got[1][1] - dest['y']) <= 1, got)


def beside(mapc, x, y):
    for d, (dx, dy) in STEP.items():
        if floor(mapc, x - dx, y - dy):
            return (x - dx, y - dy), d
    return None, None


def people(e, mapc, by_warp=False):
    name = MAPS[mapc]['name']
    here = templates(e)
    for lid, o in enumerate(MAPS[mapc]['object_events'], 1):
        if o['script'] == 'CeruleanGym_ObjectEvent':        # the Rocket has left
            continue
        shown = {lid: (o['x'], o['y'])}
        if lid not in here:
            check('%s: object %d (%s) is in' % (name, lid, o['script']), False, sorted(here))
            continue
        if by_warp:             # Saffron: another room
            sq, d = beside(mapc, *shown[lid])
            warp(e, mapc, *sq)
        texts = []
        for _ in range(4):
            try:
                texts = talk_to(e, lid)
            except RuntimeError as err:
                print('     ' + str(err))
            if texts:
                break
        fought = any('<BATTLE' in t for t in texts)
        check('%s: walk to object %d at %s and talk' % (name, lid, shown[lid]),
              bool(texts) and not busy(e) and (not fought or mapc == 'MAP_FUCHSIA_GYM'), texts[:1])     # (Janine's doubles fight when unmasked)


def signs(e, mapc):
    name = MAPS[mapc]['name']
    for b in MAPS[mapc].get('bg_events', []):
        if b['type'] == 'hidden_item':
            sq, d = beside(mapc, b['x'], b['y'])
            goto(e, *sq)
            face(e, d)
            texts = talk(e)
            check('%s: the hidden %s at (%d,%d), found from %s' % (name, b['item'], b['x'], b['y'], sq),
                  bool(texts) and has_item(e, b['item']) and not busy(e), texts[:1])
            continue
        sq = (b['x'], b['y'] + 1)
        goto(e, *sq)
        if pos(e) != sq:
            check('%s: reach the square below the sign at (%d,%d)' % (name, b['x'], b['y']), False, pos(e))
            continue
        face(e, 'UP')
        texts = talk(e)
        check('%s: read (%d,%d)' % (name, b['x'], b['y']), bool(texts) and not busy(e), texts[:1])
        e.f(20, 'UP'); e.f(10)
        check('%s: (%d,%d) is solid' % (name, b['x'], b['y']), where(e) == (mapc, sq), where(e))


def step_on(e, d, to):
    e.f(24, d)
    for _ in range(120):
        e.f(5)
        if pos(e) == to and not busy(e):
            break
    e.f(20)


def panels(e):
    """Saffron: each warp panel sends the player to its partner."""
    C = 'MAP_SAFFRON_GYM'
    m = MAPS[C]
    for i, w in enumerate(m['warp_events']):
        if w['dest_map'] != C:
            continue
        sq, d = beside(C, w['x'], w['y'])
        warp(e, C, *sq)
        to = m['warp_events'][int(w['dest_warp_id'])]
        step_on(e, d, (to['x'], to['y']))
        check('Saffron: panel %d (%d,%d) -> panel %s (%d,%d)' % (i, w['x'], w['y'], w['dest_warp_id'], to['x'], to['y']),
              where(e) == (C, (to['x'], to['y'])) and not busy(e), where(e))
        if i == 2:
            shot(e, 'saffron_panel')


def sight(e, only):
    """Each trainer's line of sight: standing in it starts his battle."""
    settle(e, beaten=False)
    state = OUT + '/gym_sight_%s.ss' % EMU
    e.ss(state)
    for mapc in GYMS:
        if only and mapc not in only and 'sight' not in only:
            continue
        m = MAPS[mapc]
        for o in m['object_events']:
            d = o['movement_type'].replace('MOVEMENT_TYPE_FACE_', '')
            if o['trainer_type'] != 'TRAINER_TYPE_NORMAL' or d not in STEP:
                continue
            n = int(o['trainer_sight_or_berry_tree_id'])
            far = None
            for k in range(1, n + 1):
                sq = (o['x'] + STEP[d][0] * k, o['y'] + STEP[d][1] * k)
                if not floor(mapc, *sq):
                    break
                far = sq
            if far is None:
                check('%s: %s sees a square' % (m['name'], o['script']), False)
                continue
            warp(e, mapc, *far)
            e.f(20)
            seen = busy(e)
            fought = False
            for i in range(300):        # he walks up, says his piece, the battle begins
                if e.cb2() in BATTLE_CB2(e):
                    fought = True
                    break
                e.f(4, 'A') if i % 4 == 0 else e.f(4)
            check('%s: %s at (%d,%d) sees the player on %s and battles' % (m['name'], o['script'], o['x'], o['y'], far),
                  seen and fought, (seen, fought, where(e)))
            e.ls(state); e.f(2)         # (the battle itself is not this test's)
    settle(e)


def rocket(e):
    """The Rocket who runs out of Cerulean's gym when the player first comes in."""
    C = 'MAP_CERULEAN_GYM'
    script(e, '\tclearflag FLAG_CERULEAN_GYM_ROCKET\n\tsetflag FLAG_TRAINERS_IN_CERULEAN_GYM\n'
              '\tclearflag FLAG_MET_ROCKET_GRUNT_AT_CERULEAN_GYM\n'
              '\tsetvar VAR_SCENE_CERULEAN_GYM, SCENE_CERULEANGYM_GRUNT_RUNS_OUT\n\treleaseall\n\tend\n')
    w = MAPS[C]['warp_events'][0]
    dest = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
    warp(e, w['dest_map'], dest['x'], dest['y'] + 1)
    e.f(30, 'UP')
    for _ in range(60):
        e.f(5)
        if map_name(e) == C:
            break
    spots = []
    for _ in range(40):         # he runs down the walkway and into the player
        e.f(4)
        who = {o[0]: o[1:3] for o in objects(e)}
        if 1 in who and who[1] not in spots:
            spots.append(who[1])
        if who.get(1) == (8, 17):
            break
    shot(e, 'cerulean_rocket')
    check('rocket: runs down the walkway to the player on the mat',
          spots[-1:] == [(8, 17)] and pos(e) == (8, 18) and all(floor(C, *s) for s in spots), spots)
    texts = talk(e, press=False)
    wait_idle(e)
    e.f(30)
    who = {o[0]: o[1:3] for o in objects(e)}
    check('rocket: says his piece and is gone', len(texts) >= 3 and 1 not in who and not busy(e)
          and flag(e, 'FLAG_MET_ROCKET_GRUNT_AT_CERULEAN_GYM') and where(e) == (C, (8, 18)), (texts[:1], who, where(e)))
    shot(e, 'cerulean_rocket_gone')
    leave(e, C)
    settle(e)


def main():
    e = Emu(save=OUT + '/gym_save.sav')
    base(e)
    settle(e)
    only = sys.argv[1:]
    for mapc in GYMS:
        lay = LAYOUTS[MAPS[mapc]['layout']]
        check('%s is FireRed\'s room' % MAPS[mapc]['name'], (lay['width'], lay['height']) == SIZES[mapc]
              and lay['secondary_tileset'].startswith('gTileset_FrlgGym'), (lay['width'], lay['height']))

    for mapc in GYMS:
        if only and mapc not in only:
            continue
        m = MAPS[mapc]
        enter(e, mapc)
        shot(e, m['name'])
        people(e, mapc, by_warp=mapc == 'MAP_SAFFRON_GYM')
        if mapc == 'MAP_SAFFRON_GYM':
            enter(e, mapc)
        signs(e, mapc)
        shot(e, m['name'] + '_2')
        leave(e, mapc)
        if mapc == 'MAP_SAFFRON_GYM':
            panels(e)
        if mapc == 'MAP_FIGHTING_DOJO':
            check('Dojo: the Focus Band is taken', has_item(e, 'ITEM_FOCUS_BAND'))

    if not only or 'rocket' in only:
        rocket(e)
    if not only or 'sight' in only or any(a in GYMS for a in only):
        sight(e, only)

    if not only or 'save' in only:
        C = 'MAP_CELADON_GYM'
        warp(e, C, 6, 12)
        ok = EG.save_and_continue(e)
        check('save + continue in Celadon\'s gym', ok and where(e) == (C, (6, 12)), where(e))
        shot(e, 'after_continue')
        people(e, C)
        leave(e, C)
        C = 'MAP_SAFFRON_GYM'
        warp(e, C, 14, 13)
        ok = EG.save_and_continue(e)
        check('save + continue in Sabrina\'s room', ok and where(e) == (C, (14, 13)), where(e))
        goto(e, 17, 15)
        to = MAPS[C]['warp_events'][int(next(w for w in MAPS[C]['warp_events'] if (w['x'], w['y']) == (18, 15))['dest_warp_id'])]
        step_on(e, 'RIGHT', (to['x'], to['y']))
        check('after continue: Sabrina\'s panel works', where(e) == (C, (to['x'], to['y'])), where(e))

    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
