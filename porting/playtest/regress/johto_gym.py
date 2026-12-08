"""Johto's gyms end to end: the five drawn with Emerald's and FireRed's gym art
on Crystal's floor plans (porting/crystal_art/johto_gym.py) and the three on
CrystalDust's rooms (crystaldust_gym.py).

Offline, for johto_gym.py's rooms: every square is Crystal's (wall, floor,
ice, pit...), read from pret/pokecrystal, and nothing outside Crystal's room
is open.

In the game, per room: in by the town's door; every step the player can take
from every square he can come to rest on lands where the floor plan says (a
slide over Pryce's ice ends on the same square as in Crystal, a step off
Morty's unseen path drops the player back to the entrance); every ladder and
hole leads where its warp says; everybody in the room is reached and talked
to, the statues are read, every trainer's line of sight starts his battle,
out by the mat; save + Continue inside.
Scenes: Chuck's boulders give way to Strength; Clair's three boulders fall
through their holes and become the stepping stones downstairs; Bridget
walks up when Whitney has been made to cry.
Screenshots go to out/regress/<emu>/johto_gym/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/johto_gym.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/johto_gym.py
    ... johto_gym.py mahogany violet sight scenes save      (only these)
"""
import collections
import importlib
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (objects, base, pos, map_name, face, talk, templates, wait_idle, busy,  # noqa: E402
                   script, flag, BATTLE_CB2)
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
CONSTS = JG.ff.consts(os.path.join(ROMDIR, 'include/constants/metatile_behaviors.h'))
MB = {}
for _k, _v in CONSTS.items():
    MB.setdefault(_v, _k)
# room name -> (map folder, primary tileset folder, secondary tileset folder)
ROOMS = {name: (g.MAP, 'general', g.TILESET) for name, g in GYMS.items()}
ROOMS.update(violet=('VioletCity_Gym', 'building', 'violet_gym'), azalea=('AzaleaTown_Gym', 'building', 'azalea_gym'),
             goldenrod=('GoldenrodCity_Gym', 'building', 'goldenrod_gym'))
ORDER = ['violet', 'azalea', 'goldenrod', 'ecruteak', 'cianwood', 'olivine', 'mahogany', 'blackthorn_1f', 'blackthorn_2f']
assert sorted(ORDER) == sorted(ROOMS)
BOULDER = 'OBJ_EVENT_GFX_PUSHABLE_BOULDER'
STRENGTH = '\tsetflag FLAG_SYS_USE_STRENGTH\n\treleaseall\n\tend\n'
GONE = {'EcruteakGym_ObjectEvent'}          # the old man who bars the way before the Burned Tower: left by now
LEAVES = ('MB_LADDER', 'MB_NON_ANIMATED_DOOR', 'MB_CRACKED_FLOOR_HOLE')


def mapc_of(folder):
    return next(c for c, m in MAPS.items() if m['name'] == folder)


class Plan:
    """The room as built: what each square is, and where a step from it ends."""
    def __init__(self, name):
        folder, pri, sec = ROOMS[name]
        self.name, self.mapc = name, mapc_of(folder)
        self.m = MAPS[self.mapc]
        self.w, self.h, self.g = KG.blocks(self.mapc)
        attrs = [JG.ff.u(os.path.join(ROMDIR, 'data/tilesets', kind, d, 'metatile_attributes.bin'), 'H')
                 for kind, d in (('primary', pri), ('secondary', sec))]
        self.beh = [MB[(attrs[0][v & 0x3FF] if v & 0x3FF < JG.NPM else attrs[1][(v & 0x3FF) - JG.NPM]) & 0xFF]
                    for v in self.g]
        self.objects = [(lid, o) for lid, o in enumerate(self.m['object_events'], 1) if o['script'] not in GONE]
        self.people = {(o['x'], o['y']) for _, o in self.objects}
        self.warps = {}         # square -> (map, (x, y)) it leads to
        for w in self.m['warp_events']:
            dest = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
            self.warps[(w['x'], w['y'])] = (w['dest_map'], (dest['x'], dest['y']))
        self.mat = sorted({sq for sq in self.warps if self.kind(*sq).endswith('_ARROW_WARP')})
        # where the player comes into the room: the mat, and wherever a ladder or a hole of another room ends
        ends = {(d['x'], d['y']) for mm in MAPS.values() if mm is not self.m for w in mm.get('warp_events') or []
                if w['dest_map'] == self.mapc for d in [self.m['warp_events'][int(w['dest_warp_id'])]]}
        self.doors = self.mat + sorted(ends - set(self.mat))

    def open(self, x, y):
        return (0 <= x < self.w and 0 <= y < self.h and not self.g[y * self.w + x] & 0xC00
                and (x, y) not in self.people)

    def kind(self, x, y):
        return self.beh[y * self.w + x]

    def leaves(self, sq):
        """The map and square a step onto sq takes the player to, if it is a ladder or a hole."""
        if sq in self.warps and self.kind(*sq) in LEAVES:
            return self.warps[sq]

    def step(self, sq, d):
        """Where pressing d once on sq ends: a step, a slide over ice, a fall back to the entrance."""
        dx, dy = STEP[d]
        x, y = sq
        if not self.open(x + dx, y + dy) or (d == 'UP' and self.kind(x, y) == 'MB_IMPASSABLE_NORTH'):
            return sq
        x, y = x + dx, y + dy
        while self.kind(x, y) == 'MB_ICE' and self.open(x + dx, y + dy):
            x, y = x + dx, y + dy
        to = self.leaves((x, y))
        if to and to[0] == self.mapc:
            return to[1]
        return (x, y)

    def reach(self, starts):
        """{square the player can stand on: (the door he came in by, the presses that get him there)}."""
        seen = {sq: (sq, []) for sq in starts}
        q = collections.deque(starts)
        while q:
            sq = q.popleft()
            if (self.kind(*sq).endswith('_ARROW_WARP') or self.leaves(sq)) and sq not in starts:
                continue
            for d in STEP:
                to = self.step(sq, d)
                if to not in seen:
                    seen[to] = (seen[sq][0], seen[sq][1] + [d])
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


def steps(e, plan):
    """Every press from every resting square ends where the plan says."""
    name, mapc = plan.m['name'], plan.mapc
    rest = plan.reach(plan.doors)
    bad, n, falls = [], 0, 0
    for sq in sorted(rest):
        if plan.kind(*sq).endswith('_ARROW_WARP') or (plan.leaves(sq) and plan.leaves(sq)[0] != mapc):
            continue
        for d in STEP:
            dx, dy = STEP[d]
            nxt = (sq[0] + dx, sq[1] + dy)
            to = plan.step(sq, d)
            if plan.kind(*to).endswith('_ARROW_WARP') or (plan.open(*nxt) and plan.leaves(nxt)
                                                           and plan.leaves(nxt)[0] != mapc):
                continue                        # out of the room: leave() and links()
            if to == sq and plan.kind(*sq) != 'MB_ICE':
                continue                        # a bump into a wall from plain floor
            warp(e, mapc, *sq)
            got = press(e, d)
            n += 1
            falls += plan.open(*nxt) and plan.leaves(nxt) is not None
            if got != to or map_name(e) != mapc:
                bad.append('%s %s -> %s, plan %s' % (sq, d, got, to))
    check('%s: %d presses from its %d resting squares end where the floor plan says%s'
          % (name, n, len(rest), ' (%d of them falls back to the entrance)' % falls if falls else ''), not bad, bad[:6])
    return rest


def links(e, plan, rest):
    """Each ladder and hole that leaves the room leads where its warp says."""
    name, mapc = plan.m['name'], plan.mapc
    for sq, (dest_map, dest) in sorted(plan.warps.items()):
        if dest_map == mapc or plan.kind(*sq) not in LEAVES:
            continue
        near = [((sq[0] - dx, sq[1] - dy), d) for d, (dx, dy) in STEP.items() if (sq[0] - dx, sq[1] - dy) in rest]
        if not near:
            check('%s: the %s at %s can be walked up to' % (name, plan.kind(*sq), sq), False)
            continue
        warp(e, mapc, *near[0][0])
        got = press(e, near[0][1])
        there = where(e)
        check('%s: the %s at %s leads to %s %s' % (name, plan.kind(*sq), sq, dest_map, dest),
              there[0] == dest_map and abs(there[1][0] - dest[0]) + abs(there[1][1] - dest[1]) <= 1 and not busy(e), there)


def people(e, plan, rest):
    name, mapc = plan.m['name'], plan.mapc
    here = None
    for lid, o in plan.objects:
        if o['graphics_id'] == BOULDER:
            continue
        spot = (o['x'], o['y'])
        near = [(len(rest[(spot[0] - dx, spot[1] - dy)][1]), (spot[0] - dx, spot[1] - dy), d)
                for d, (dx, dy) in STEP.items() if (spot[0] - dx, spot[1] - dy) in rest]
        if not near:
            # behind boulders (Chuck's) or over lava (Clair's): the scenes below open the way
            side = [((spot[0] - dx, spot[1] - dy), d) for d, (dx, dy) in STEP.items()
                    if plan.open(spot[0] - dx, spot[1] - dy)]
            warp(e, mapc, *side[0][0])
            face(e, side[0][1])
            texts = talk(e)
            check('%s: object %d (%s) at %s, behind the room\'s puzzle: talk' % (name, lid, o['script'], spot),
                  bool(texts) and not busy(e) and not any('<BATTLE' in t for t in texts), texts[:1])
            continue
        _, sq, d = min(near)
        door, keys = rest[sq]
        warp(e, mapc, *door)
        if here is None:
            here = templates(e)
        got = follow(e, plan, door, keys)
        face(e, d)
        texts = talk(e) if got == sq else []
        fought = any('<BATTLE' in t for t in texts)
        check('%s: from %s to object %d (%s) at %s in %d presses, and talk'
              % (name, door, lid, o['script'], spot, len(keys)),
              got == sq and lid in here and bool(texts) and not busy(e) and not fought, (got, texts[:1]))


def signs(e, plan, rest):
    name, mapc = plan.m['name'], plan.mapc
    for b in plan.m.get('bg_events', []):
        sq = (b['x'], b['y'] + 1)
        if sq not in rest:
            check('%s: the square below the sign at (%d,%d) is reached' % (name, b['x'], b['y']), False)
            continue
        door, keys = rest[sq]
        warp(e, mapc, *door)
        got = follow(e, plan, door, keys)
        face(e, 'UP')
        texts = talk(e)
        check('%s: read (%d,%d)' % (name, b['x'], b['y']), got == sq and bool(texts) and not busy(e), texts[:1])
        e.f(20, 'UP'); e.f(10)
        check('%s: (%d,%d) is solid and says nothing when walked into' % (name, b['x'], b['y']),
              where(e) == (mapc, sq) and not busy(e), (where(e), busy(e)))


def settle(e, beaten=True):
    """Everybody at home, the gyms' scenes over, every trainer and leader beaten (or the trainers not)."""
    body = ['\tsetflag FLAG_ECRUTEAK_GYM_GRAMPS', '\tsetvar VAR_SCENE_ECRUTEAK_GYM, SCENE_ECRUTEAKGYM_NOOP',
            '\tclearflag FLAG_OLIVINE_GYM_JASMINE', '\tsetvar VAR_SCENE_GOLDENROD_GYM, SCENE_GOLDENRODGYM_NOOP',
            '\tclearflag FLAG_BOULDER_IN_BLACKTHORN_GYM_1', '\tclearflag FLAG_BOULDER_IN_BLACKTHORN_GYM_2',
            '\tclearflag FLAG_BOULDER_IN_BLACKTHORN_GYM_3']
    for name in ORDER:
        s = KG.scripts(mapc_of(ROOMS[name][0]))
        for t in sorted(set(re.findall(r'\bTRAINER_[A-Z0-9_]+', s)) - {'TRAINER_TYPE_NORMAL'}):
            body.append('\t%s %s' % ('settrainerflag' if beaten else 'cleartrainerflag', t))
        for f in sorted(set(re.findall(r'\bFLAG_BEAT_[A-Z0-9_]+', s))):       # the leader's own flag
            body.append('\tsetflag ' + f)
    for i in range(0, len(body), 40):
        script(e, '\n'.join(body[i:i + 40]) + '\n\treleaseall\n\tend\n')


def sight(e, only):
    """Each trainer's line of sight: standing at its far end starts his battle."""
    settle(e, beaten=False)
    state = OUT + '/johto_gym_sight_%s.ss' % EMU
    e.ss(state)
    for name in ORDER:
        if only and name not in only and 'sight' not in only:
            continue
        plan = Plan(name)
        m = plan.m
        for lid, o in plan.objects:
            d = o['movement_type'].replace('MOVEMENT_TYPE_FACE_', '')
            if o['trainer_type'] != 'TRAINER_TYPE_NORMAL' or d not in STEP:
                continue
            far = None
            for k in range(1, int(o['trainer_sight_or_berry_tree_id']) + 1):
                sq = (o['x'] + STEP[d][0] * k, o['y'] + STEP[d][1] * k)
                if not plan.open(*sq) or plan.leaves(sq):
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


def who(e):
    return {o[0]: (o[1], o[2]) for o in objects(e)}


def strength(e):
    """Cianwood: the three boulders across the hall give way, and the way to Chuck is open."""
    plan = Plan('cianwood')
    C = plan.mapc
    rocks = [(o['x'], o['y'], lid) for lid, o in plan.objects if o['graphics_id'] == BOULDER]
    row = sorted(b for b in rocks if b[1] == max(r[1] for r in rocks))        # the three across the hall
    moved = []
    for x, y, lid in row:
        warp(e, C, x, y + 1)
        script(e, STRENGTH)             # (the game forgets Strength on every way into a room)
        face(e, 'UP')
        e.f(30, 'UP'); wait_idle(e, 600); e.f(40)
        moved.append(who(e).get(lid))
    shot(e, 'CianwoodGym_boulders')
    check('Cianwood: Strength pushes each of the three boulders one square up',
          moved == [(x, y - 1) for x, y, lid in row], moved)
    x, y, _ = row[-1]                   # the player stands under the last one pushed
    got = press(e, 'UP')
    check('Cianwood: the player follows through the gap', got == (x, y) and map_name(e) == C, got)
    warp(e, 'MAP_CIANWOOD_CITY', 8, 44)         # the boulders are back when the room is entered again
    warp(e, C, *plan.doors[0])
    e.f(20)
    back = who(e)
    check('Cianwood: the boulders are back in their row on coming in again',
          all(back.get(lid) == (x, y) or lid not in back for x, y, lid in row), back)


def boulders(e):
    """Blackthorn: each boulder pushed into its hole upstairs is a stepping stone over the lava downstairs."""
    up, down = Plan('blackthorn_2f'), Plan('blackthorn_1f')
    U, D = up.mapc, down.mapc
    holes = {sq: dest for sq, (dm, dest) in up.warps.items() if up.kind(*sq) == 'MB_CRACKED_FLOOR_HOLE'}
    flagged = [(lid, o) for lid, o in up.objects if o['graphics_id'] == BOULDER and o['flag'] != '0']
    check('Blackthorn 2F: three holes, three boulders that can fall', len(holes) == 3 and len(flagged) == 3,
          (holes, len(flagged)))
    stones = []
    for lid, o in flagged:
        hole = min(holes, key=lambda h: abs(h[0] - o['x']) + abs(h[1] - o['y']))
        # put the boulder beside its hole with the player behind it, and push once
        others = {(p['x'], p['y']) for l, p in up.objects if l != lid}

        def free(sq):
            x, y = sq
            return (0 <= x < up.w and 0 <= y < up.h and not up.g[y * up.w + x] & 0xC00 and sq not in others
                    and not up.leaves(sq))
        side = next(((hole[0] - dx, hole[1] - dy), (hole[0] - 2 * dx, hole[1] - 2 * dy), d)
                    for d, (dx, dy) in STEP.items()
                    if free((hole[0] - dx, hole[1] - dy)) and free((hole[0] - 2 * dx, hole[1] - 2 * dy)))
        warp(e, U, *side[1])
        # (setobjectxy only moves a boulder that is on screen: one that is not is put there and brought in)
        script(e, '\tsetobjectxyperm %d, %d, %d\n\taddobject %d\n\tsetobjectxy %d, %d, %d\n'
               % (lid, side[0][0], side[0][1], lid, lid, side[0][0], side[0][1]) + STRENGTH)
        e.f(20)
        face(e, side[2])
        e.f(30, side[2])
        texts = talk(e, press=False)
        wait_idle(e, 900); e.f(30)
        gone = lid not in who(e)
        check('Blackthorn 2F: boulder %d pushed %s into the hole at %s falls (%s)' % (lid, side[2], hole, o['flag']),
              gone and flag(e, o['flag']) and bool(texts) and where(e)[0] == U, (gone, texts[:1], where(e)))
        if lid == flagged[0][0]:
            shot(e, 'BlackthornGym2F_boulder_fell')
        stones.append(o['flag'])
    # downstairs: the squares the ON_LOAD script changes
    src = KG.scripts(D)
    lines = [(int(x), int(y), int(n), solid == 'TRUE')
             for x, y, n, solid in re.findall(r'setmetatile (\d+), (\d+), (\d+), (TRUE|FALSE)', src)]
    warp(e, D, *down.doors[0])
    e.f(20)
    from enc import layout_info
    w, h, B = layout_info(e)
    grid = struct.unpack('<%dH' % (w * h), e.r(struct.unpack('<iiI', e.r('gBackupMapLayout', 12))[2], 2 * w * h))
    live = [(grid[(x + 7) + (y + 7) * w] & 0x3FF, bool(grid[(x + 7) + (y + 7) * w] & 0xC00)) for x, y, n, solid in lines]
    check('Blackthorn 1F: with the three boulders down, the 12 squares of its script are in the room',
          live == [(n, solid) for x, y, n, solid in lines], live[:4])
    room_shot.room(e, D, pad=1).save(os.path.join(SHOTS, 'BlackthornGym1F_stones_room.png'))
    # every stone can be stood on and crossed: the open squares the script makes that lava covers in the layout
    for x, y, n, solid in lines:
        if solid or not down.g[y * down.w + x] & 0xC00:
            continue
        ways = [((x - dx, y - dy), d, (x + dx, y + dy)) for d, (dx, dy) in STEP.items()
                if down.open(x - dx, y - dy) and down.open(x + dx, y + dy)]
        ends = [((x - dx, y - dy), d) for d, (dx, dy) in STEP.items() if down.open(x - dx, y - dy)]
        if ways:
            frm, d, to = ways[0]
            warp(e, D, *frm)
            a = press(e, d)
            b = press(e, d)
            check('Blackthorn 1F: over the stone at (%d,%d) from %s to %s' % (x, y, frm, to), (a, b) == ((x, y), to), (a, b))
        else:
            frm, d = ends[0]
            warp(e, D, *frm)
            a = press(e, d)
            check('Blackthorn 1F: onto the stone at (%d,%d) from %s' % (x, y, frm), a == (x, y), a)
    shot(e, 'BlackthornGym1F_stone')
    settle(e)


def bridget(e):
    """Goldenrod: after Whitney has been made to cry, the lass beside her walks up and speaks."""
    plan = Plan('goldenrod')
    C = plan.mapc
    (t,) = plan.m['coord_events']
    script(e, '\tsetvar VAR_SCENE_GOLDENROD_GYM, SCENE_GOLDENRODGYM_WHITNEY_STOPS_CRYING\n\treleaseall\n\tend\n')
    lid = next(l for l, o in plan.objects if o['script'] == 'GoldenrodGym_TrainerLassBridget')
    home = next((o['x'], o['y']) for l, o in plan.objects if l == lid)
    warp(e, C, t['x'], t['y'] - 1)
    sv4 = e.sym['gStringVar4']
    e.w8(sv4, 0xFF)
    e.f(8, 'DOWN')
    spots, texts = [], []
    for _ in range(80):
        e.f(4)
        p = who(e).get(lid)
        if p and p not in spots:
            spots.append(p)
        if e.r8(sv4) != 0xFF and len(spots) > 1:
            texts.append(decode(e.r(sv4, 400)))
            break
    shot(e, 'GoldenrodGym_bridget')
    texts += talk(e, press=False)
    wait_idle(e, 900); e.f(30)
    check('Goldenrod: Bridget walks from %s to below the player on the trigger, speaks and walks back' % (home,),
          spots[:2] == [home, (t['x'], t['y'] + 1)] and bool(texts) and who(e).get(lid) == home
          and where(e) == (C, (t['x'], t['y'])) and not busy(e), (spots, texts[:1], who(e).get(lid), where(e)))
    settle(e)


def main():
    only = sys.argv[1:]
    crystal = os.environ.get('POKECRYSTAL') or os.path.join(ROMDIR, '.deps', 'pokecrystal')
    for name, gym in GYMS.items():
        lay = LAYOUTS[MAPS[mapc_of(gym.MAP)]['layout']]
        rows = gym.room(JG.S)[0]
        check('%s is drawn by johto_gyms/%s.py' % (gym.MAP, name),
              (lay['width'], lay['height']) == (len(rows[0]), len(rows))
              and lay['secondary_tileset'] == 'gTileset_' + ''.join(w.capitalize() for w in gym.TILESET.split('_')))
        bad = JG.same_as_crystal(crystal, gym)
        check('%s: every square is what it is in Crystal' % gym.MAP, not bad, bad[:5])
        plan = Plan(name)
        rows_ok = all(sq.solid or (not plan.g[y * plan.w + x] & 0xC00 and plan.kind(x, y) == MB[CONSTS[sq.beh]])
                      for y, r in enumerate(rows) for x, sq in enumerate(r))
        check('%s: the layout on disk is the module\'s' % gym.MAP, rows_ok)
    for name in ('violet', 'azalea', 'goldenrod'):
        lay = LAYOUTS[MAPS[mapc_of(ROOMS[name][0])]['layout']]
        check('%s is CrystalDust\'s room' % ROOMS[name][0], lay['primary_tileset'] == 'gTileset_Building'
              and lay['secondary_tileset'] == 'gTileset_%sGym' % name.capitalize(), lay['secondary_tileset'])

    e = Emu(save=OUT + '/johto_gym_save_%s.sav' % EMU)      # (one each: the two emulators' runs may overlap)
    base(e)
    settle(e)
    for name in ORDER:
        if only and name not in only:
            continue
        plan = Plan(name)
        mapc, m = plan.mapc, plan.m
        if plan.mat:
            door = KG.enter(e, mapc)
            check('%s: the door is its mat' % m['name'], door in plan.doors, door)
        else:
            warp(e, mapc, *plan.doors[0])
        shot(e, m['name'])
        room_shot.room(e, mapc, pad=1).save(os.path.join(SHOTS, m['name'] + '_room.png'))
        rest = steps(e, plan)
        links(e, plan, rest)
        people(e, plan, rest)
        signs(e, plan, rest)
        shot(e, m['name'] + '_2')
        if plan.mat:
            warp(e, mapc, plan.doors[0][0], plan.doors[0][1] - 1)
            KG.leave(e, mapc)

    if not only or 'scenes' in only:
        strength(e)
        boulders(e)
        bridget(e)

    if not only or 'sight' in only or any(a in ROOMS for a in only):
        sight(e, only)

    if not only or 'save' in only:
        for name in ORDER:
            plan = Plan(name)
            rest = plan.reach(plan.doors)
            sq = next(s for s in sorted(rest, key=lambda s: len(rest[s][1]))
                      if s not in plan.warps and len(rest[s][1]) >= 2)
            warp(e, plan.mapc, *sq)
            ok = EG.save_and_continue(e)
            check('%s: save + continue' % plan.m['name'], ok and where(e) == (plan.mapc, sq), where(e))
            shot(e, plan.m['name'] + '_after_continue')
            d = next(d for d in STEP if plan.step(sq, d) != sq and not plan.leaves(plan.step(sq, d))
                     and not plan.kind(*plan.step(sq, d)).endswith('_ARROW_WARP'))
            got = press(e, d)
            check('%s: after continue a press ends where the plan says' % plan.m['name'], got == plan.step(sq, d), got)

    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
