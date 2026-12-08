"""Johto's gyms in Emerald's gym art (porting/crystal_art/johto_gym.py), end to end.

Offline: every square of every room is Crystal's (wall, floor, ice, pit...),
read from pret/pokecrystal, and nothing outside Crystal's room is open.

In the game, per gym: in by the town's door; every step the player can take
from every square he can come to rest on lands where Crystal's floor plan
says (so a slide over Pryce's ice ends on the same square as in Crystal);
everybody in the room is reached from the door and talked to, the statues are
read, every trainer's line of sight starts his battle, out by the mat; save +
Continue inside.
Screenshots go to out/regress/<emu>/johto_gym/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/johto_gym.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/johto_gym.py
    ... johto_gym.py mahogany sight save      (only these)
"""
import collections
import importlib
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (objects, base, pos, map_name, face, talk, templates, wait_idle, busy,  # noqa: E402
                   script, const, BATTLE_CB2)
import endgame as EG  # noqa: E402
import gym as KG  # noqa: E402  (Kanto's gyms: the same checks' helpers)
import room_shot  # noqa: E402
sys.path.insert(0, os.path.join(ROMDIR, 'porting', 'crystal_art'))
import johto_gym as JG  # noqa: E402

EMU = KG.EMU
SHOTS = os.path.join(OUT, 'regress', EMU, 'johto_gym')
os.makedirs(SHOTS, exist_ok=True)
KG.SHOTS = SHOTS
fails = KG.fails
check, where, shot, MAPS, LAYOUTS, STEP = KG.check, KG.where, KG.shot, KG.MAPS, KG.LAYOUTS, KG.STEP
GYMS = {name: importlib.import_module('johto_gyms.' + name) for name in JG.GYMS}
MB = {v: k for k, v in JG.ff.consts(os.path.join(ROMDIR, 'include/constants/metatile_behaviors.h')).items()}


def mapc_of(gym):
    return next(c for c, m in MAPS.items() if m['name'] == gym.MAP)


class Plan:
    """The room as built: what each square is, and where a step from it ends."""
    def __init__(self, gym):
        self.mapc = mapc_of(gym)
        self.w, self.h, self.g = KG.blocks(self.mapc)
        attr = JG.ff.u(os.path.join(ROMDIR, 'data/tilesets/secondary', gym.TILESET, 'metatile_attributes.bin'), 'H')
        self.beh = [MB[attr[(v & 0x3FF) - JG.NPM] & 0xFF] for v in self.g]
        self.people = {(o['x'], o['y']) for o in MAPS[self.mapc]['object_events']}

    def open(self, x, y):
        return (0 <= x < self.w and 0 <= y < self.h and not self.g[y * self.w + x] & 0xC00
                and (x, y) not in self.people)

    def kind(self, x, y):
        return self.beh[y * self.w + x]

    def step(self, sq, d):
        """Where pressing d once on sq ends: a step, or a slide over ice."""
        dx, dy = STEP[d]
        x, y = sq
        if not self.open(x + dx, y + dy):
            return sq
        x, y = x + dx, y + dy
        while self.kind(x, y) == 'MB_ICE' and self.open(x + dx, y + dy):
            x, y = x + dx, y + dy
        return (x, y)

    def reach(self, start):
        """{square the player can stand on: the presses that get him there}."""
        seen = {start: []}
        q = collections.deque([start])
        while q:
            sq = q.popleft()
            if self.kind(*sq).endswith('_ARROW_WARP') and sq != start:
                continue
            for d in STEP:
                to = self.step(sq, d)
                if to not in seen:
                    seen[to] = seen[sq] + [d]
                    q.append(to)
        return seen


def press(e, d):
    """One press of d, held until the step (or the slide) is over."""
    face(e, d)
    p0 = pos(e)
    for _ in range(24):
        e.f(1, d)
        if pos(e) != p0:
            break
    still, last = 0, pos(e)
    for _ in range(400):
        e.f(4)
        still = still + 1 if pos(e) == last and not busy(e) else 0
        last = pos(e)
        if still >= 6:
            break
    return last


def follow(e, plan, sq, keys):
    for d in keys:
        sq = plan.step(sq, d)
        got = press(e, d)
        if got != sq:
            return got
    return sq


def steps(e, gym, plan, door):
    """Every press from every resting square ends where the plan says."""
    name, mapc = MAPS[plan.mapc]['name'], plan.mapc
    rest = plan.reach(door)
    bad, n = [], 0
    for sq in sorted(rest):
        for d in STEP:
            to = plan.step(sq, d)
            if plan.kind(*to).endswith('_ARROW_WARP') or plan.kind(*sq).endswith('_ARROW_WARP'):
                continue
            if to == sq and plan.kind(*sq) != 'MB_ICE':
                continue                        # a bump into a wall from plain floor
            warp(e, mapc, *sq)
            got = press(e, d)
            n += 1
            if got != to or map_name(e) != mapc:
                bad.append('%s %s -> %s, plan %s' % (sq, d, got, to))
    check('%s: %d presses from its %d resting squares end where Crystal\'s floor plan says' % (name, n, len(rest)),
          not bad, bad[:6])
    return rest


def people(e, gym, plan, door, rest):
    name, mapc = MAPS[plan.mapc]['name'], plan.mapc
    here = None
    for lid, o in enumerate(MAPS[mapc]['object_events'], 1):
        spot = (o['x'], o['y'])
        near = [(len(rest[(spot[0] - dx, spot[1] - dy)]), (spot[0] - dx, spot[1] - dy), d)
                for d, (dx, dy) in STEP.items() if (spot[0] - dx, spot[1] - dy) in rest]
        if not near:
            check('%s: object %d (%s) at %s can be walked up to from the door' % (name, lid, o['script'], spot), False)
            continue
        _, sq, d = min(near)
        warp(e, mapc, *door)
        if here is None:
            here = templates(e)
        got = follow(e, plan, door, rest[sq])
        face(e, d)
        texts = talk(e) if got == sq else []
        fought = any('<BATTLE' in t for t in texts)
        check('%s: from the door to object %d (%s) at %s in %d presses, and talk'
              % (name, lid, o['script'], spot, len(rest[sq])),
              got == sq and lid in here and bool(texts) and not busy(e) and not fought, (got, texts[:1]))


def signs(e, gym, plan, door, rest):
    name, mapc = MAPS[plan.mapc]['name'], plan.mapc
    for b in MAPS[mapc].get('bg_events', []):
        sq = (b['x'], b['y'] + 1)
        if sq not in rest:
            check('%s: the square below the sign at (%d,%d) is reached' % (name, b['x'], b['y']), False)
            continue
        warp(e, mapc, *door)
        got = follow(e, plan, door, rest[sq])
        face(e, 'UP')
        texts = talk(e)
        check('%s: read (%d,%d)' % (name, b['x'], b['y']), got == sq and bool(texts) and not busy(e), texts[:1])


def settle(e, beaten=True):
    body = []
    for gym in GYMS.values():
        s = KG.scripts(mapc_of(gym))
        for t in sorted(set(re.findall(r'\bTRAINER_[A-Z0-9_]+', s))):
            body.append('\t%s %s' % ('settrainerflag' if beaten else 'cleartrainerflag', t))
        for f in sorted(set(re.findall(r'\bFLAG_BEAT_[A-Z0-9_]+', s))):       # the leader's own flag
            body.append('\tsetflag ' + f)
    for i in range(0, len(body), 40):
        script(e, '\n'.join(body[i:i + 40]) + '\n\treleaseall\n\tend\n')


def sight(e, only):
    """Each trainer's line of sight: standing in it starts his battle."""
    settle(e, beaten=False)
    state = OUT + '/johto_gym_sight_%s.ss' % EMU
    e.ss(state)
    for name, gym in GYMS.items():
        if only and name not in only and 'sight' not in only:
            continue
        plan = Plan(gym)
        m = MAPS[plan.mapc]
        for o in m['object_events']:
            d = o['movement_type'].replace('MOVEMENT_TYPE_FACE_', '')
            if o['trainer_type'] != 'TRAINER_TYPE_NORMAL' or d not in STEP:
                continue
            far = None
            for k in range(1, int(o['trainer_sight_or_berry_tree_id']) + 1):
                sq = (o['x'] + STEP[d][0] * k, o['y'] + STEP[d][1] * k)
                if not plan.open(*sq):
                    break
                far = sq
            if far is None:             # (he faces a wall: Crystal's own)
                continue
            warp(e, plan.mapc, *far)
            e.f(20)
            seen = busy(e)
            fought = False
            for i in range(300):
                if e.cb2() in BATTLE_CB2(e):
                    fought = True
                    break
                e.f(4, 'A') if i % 4 == 0 else e.f(4)
            check('%s: %s at (%d,%d) sees the player on %s and battles' % (m['name'], o['script'], o['x'], o['y'], far),
                  seen and fought, (seen, fought, where(e)))
            e.ls(state); e.f(2)
    settle(e)


def main():
    only = sys.argv[1:]
    crystal = os.environ.get('POKECRYSTAL') or os.path.join(ROMDIR, '.deps', 'pokecrystal')
    for name, gym in GYMS.items():
        lay = LAYOUTS[MAPS[mapc_of(gym)]['layout']]
        rows = gym.room(JG.S)[0]
        check('%s is drawn by johto_gyms/%s.py' % (gym.MAP, name),
              (lay['width'], lay['height']) == (len(rows[0]), len(rows))
              and lay['secondary_tileset'] == 'gTileset_' + ''.join(w.capitalize() for w in gym.TILESET.split('_')))
        bad = JG.same_as_crystal(crystal, gym)
        check('%s: every square is what it is in Crystal' % gym.MAP, not bad, bad[:5])
        plan = Plan(gym)
        dx, dy = gym.OFFSET
        rows_ok = all((not sq.solid, sq.beh) == (not plan.g[y * plan.w + x] & 0xC00, plan.kind(x, y)) or sq.solid
                      for y, r in enumerate(rows) for x, sq in enumerate(r))
        check('%s: the layout on disk is the module\'s' % gym.MAP, rows_ok)

    e = Emu(save=OUT + '/johto_gym_save.sav')
    base(e)
    settle(e)
    for name, gym in GYMS.items():
        if only and name not in only:
            continue
        plan = Plan(gym)
        mapc = plan.mapc
        m = MAPS[mapc]
        door = KG.enter(e, mapc)
        shot(e, m['name'])
        room_shot.room(e, mapc, pad=1).save(os.path.join(SHOTS, m['name'] + '_room.png'))
        rest = steps(e, gym, plan, door)
        people(e, gym, plan, door, rest)
        signs(e, gym, plan, door, rest)
        shot(e, m['name'] + '_2')
        warp(e, mapc, door[0], door[1] - 1)
        KG.leave(e, mapc)

    if not only or 'sight' in only or any(a in GYMS for a in only):
        sight(e, only)

    if not only or 'save' in only:
        for name, gym in GYMS.items():
            plan = Plan(gym)
            w = MAPS[plan.mapc]['warp_events'][0]
            sq = (w['x'], w['y'] - 2)
            warp(e, plan.mapc, *sq)
            ok = EG.save_and_continue(e)
            check('%s: save + continue' % gym.MAP, ok and where(e) == (plan.mapc, sq), where(e))
            shot(e, gym.MAP + '_after_continue')
            got = press(e, 'UP')
            check('%s: after continue a press ends where the plan says' % gym.MAP, got == plan.step(sq, 'UP'), got)

    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
