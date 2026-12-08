"""Sprout Tower on CrystalDust's rooms, end to end: the way a guide walks it
(in from Violet City, up the middle ladder, down the right one, round the
back, up the left one, up to 3F, the rival's scene, the Elder and his HM),
every ladder both ways, everybody and every item and statue on each floor,
each sage's battle, save + Continue on a floor, the swaying pillar.
Screenshots go to out/regress/<emu>/johto_tower/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/johto_tower.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/johto_tower.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (base, const, pos, map_name, goto, busy, script, flag, var, face, has_item, objects,  # noqa: E402
                   wait_idle, path_to)
import endgame as EG  # noqa: E402
import kanto as K  # noqa: E402
import lab as L  # noqa: E402
import town as T  # noqa: E402
import battle_tower as BT  # noqa: E402
from lab import check, where, MAPS, enter  # noqa: E402

SHOTS = os.path.join(OUT, 'regress', L.EMU, 'johto_tower')
os.makedirs(SHOTS, exist_ok=True)
F1, F2, F3 = 'MAP_SPROUT_TOWER_1F', 'MAP_SPROUT_TOWER_2F', 'MAP_SPROUT_TOWER_3F'
SAGES = ('CHOW', 'NICO', 'EDMOND', 'JIN', 'TROY', 'NEAL')
ITEMS = ('FLAG_SPROUT_TOWER_1F_PARLYZ_HEAL', 'FLAG_SPROUT_TOWER_2F_X_ACCURACY', 'FLAG_SPROUT_TOWER_3F_POTION',
         'FLAG_SPROUT_TOWER_3F_ESCAPE_ROPE')
STEP = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}
BACK = {'UP': 'DOWN', 'DOWN': 'UP', 'LEFT': 'RIGHT', 'RIGHT': 'LEFT'}


def run(e, body):
    script(e, body + '\treleaseall\n\tend\n')


def quiet(e):
    """No wild Pokémon while the test walks (the tower has them on every square)."""
    e.w8(e.sym['sWildEncountersDisabled'], 1)


def place(e, mapc, x, y):
    warp(e, mapc, x, y)
    e.f(40)
    quiet(e)


def scene(e, answers=(), press=False):
    """Follow a scene that starts by itself (or by A): (texts, where everybody stood)."""
    seen = BT.Seen()
    if press:
        e.press('A', 2, 4)
    for _ in range(40):
        if busy(e):
            break
        e.f(2)
    texts = BT.drive(e, seen, list(answers) + [None])
    wait_idle(e)
    e.f(30)
    quiet(e)
    return texts, seen


def beaten(e, yes):
    run(e, ''.join('\t%s TRAINER_%s\n' % ('settrainerflag' if yes else 'cleartrainerflag', n) for n in SAGES))


def climb(e, x, y):
    """Onto the ladder at (x, y): where it leads."""
    here = map_name(e)
    goto(e, x, y)
    for _ in range(60):
        if map_name(e) != here and e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            break
        e.f(10)
    e.f(30)
    quiet(e)
    return where(e)


def guide(e):
    """The walk a Crystal guide describes."""
    run(e, ''.join('\tclearflag %s\n' % f for f in ITEMS) + '\tclearflag FLAG_RIVAL_SPROUT_TOWER\n'
        '\tsetvar VAR_SCENE_SPROUT_TOWER_3F, SCENE_SPROUTTOWER3F_RIVAL_ENCOUNTER\n'
        '\tcleartrainerflag TRAINER_LI\n\tclearflag FLAG_GOT_HM05_FLASH\n\tremoveitem ITEM_HM05, 1\n')
    beaten(e, True)
    enter(e, F1)
    quiet(e)
    check('guide: in from Violet City, onto the mat', where(e) == (F1, (9, 17)) and not busy(e), where(e))
    e.shot(os.path.join(SHOTS, 'SproutTower_1F.png'))
    check('guide: up the ladder in the pillar\'s room', climb(e, 5, 7) == (F2, (5, 6)), where(e))
    e.shot(os.path.join(SHOTS, 'SproutTower_2F.png'))
    check('guide: across 2F and down the ladder at the right wall', climb(e, 17, 4) == (F1, (17, 5)), where(e))
    check('guide: round the back of 1F and up the ladder at the left wall', climb(e, 1, 8) == (F2, (1, 8)),
          where(e))
    check('guide: down the left side of 2F and up to 3F', climb(e, 11, 16) == (F3, (10, 16)), where(e))
    e.shot(os.path.join(SHOTS, 'SproutTower_3F.png'))
    ok = T._passable(e)
    check('3F: the only way past the pillar is the square where the rival\'s scene starts',
          [x for x in range(19) if ok(x, 10)] == [11] and ok(11, 11), [x for x in range(19) if ok(x, 10)])
    goto(e, 11, 12)
    e.f(16, 'UP')
    texts, seen = scene(e)
    who = {o[0] for o in objects(e)}
    check('3F: the rival\'s scene: the player walks up, the rival steps to the Elder, comes over and leaves',
          seen.has(F3, (11, 11), _7=(9, 5)) and seen.has(F3, (11, 7), _7=(9, 4)) and
          seen.has(F3, (11, 7), _7=(11, 6)) and 7 not in who and where(e) == (F3, (11, 7)) and not busy(e) and
          var(e, 'VAR_SCENE_SPROUT_TOWER_3F') != const('SCENE_SPROUTTOWER3F_RIVAL_ENCOUNTER') and len(texts) >= 2,
          (where(e), sorted(who), len(texts)))
    e.shot(os.path.join(SHOTS, 'SproutTower_3F_after_rival.png'))
    goto(e, 9, 4)
    face(e, 'UP')
    texts, seen = scene(e, press=True)
    check('3F: the Elder battles and hands over HM05', texts.count('<BATTLE outcome=1>') == 1 and
          has_item(e, 'ITEM_HM05') and flag(e, 'FLAG_GOT_HM05_FLASH') and not busy(e),
          ([t for t in texts if 'BATTLE' in t], has_item(e, 'ITEM_HM05')))
    check('guide: back down to 2F', climb(e, 10, 16) == (F2, (11, 16)), where(e))
    check('guide: and to 1F by the left ladder', climb(e, 1, 8) == (F1, (1, 8)), where(e))
    check('guide: and by the right ladder up again', climb(e, 17, 5) == (F2, (17, 4)), where(e))
    check('guide: down the middle ladder into the pillar\'s room', climb(e, 5, 6) == (F1, (5, 7)), where(e))
    goto(e, 9, 17)
    for _ in range(3):
        if map_name(e) != F1:
            break
        L.push(e, 'DOWN')
    check('guide: out by the mat to Violet City', map_name(e) == 'MAP_VIOLET_CITY', where(e))


def floors(e):
    """Everybody, every item and every statue, floor by floor."""
    run(e, ''.join('\tclearflag %s\n' % f for f in ITEMS) + '\tsetflag FLAG_RIVAL_SPROUT_TOWER\n'
        '\tsetvar VAR_SCENE_SPROUT_TOWER_3F, SCENE_SPROUTTOWER3F_NOOP\n\tsettrainerflag TRAINER_LI\n')
    beaten(e, True)
    for mapc, starts, save_at in ((F1, [(1, 6), (9, 16)], (9, 13)), (F2, [(5, 5), (2, 8)], (2, 10)),
                                  (F3, [(9, 16)], (9, 7))):
        ladders = {(w['x'], w['y']) for w in MAPS[mapc]['warp_events']}
        real = K._passable
        # (the walker must go round the ladders, not over them: a ladder square takes him to another floor)
        K._passable = lambda e, real=real, ladders=ladders: (
            lambda ok: lambda x, y: (x, y) not in ladders and ok(x, y))(real(e))
        for at in starts:               # (the parts of a floor the rails keep apart)
            place(e, mapc, *at)
            part = dict(MAPS[mapc])
            ok = T._passable(e)

            def beside(o):          # (a square next to it that the player walks to from here)
                return any(ok(o['x'] + dx, o['y'] + dy) and path_to(e, o['x'] + dx, o['y'] + dy) is not None
                           for dx, dy in STEP.values())
            here = [o for o in MAPS[mapc]['object_events'] if beside(o)]
            whole = MAPS[mapc]
            signs = []
            try:
                MAPS[mapc] = dict(part, object_events=[o if o in here else dict(o, flag='FLAG_TEMP_1F')
                                                       for o in whole['object_events']])
                run(e, '\tsetflag FLAG_TEMP_1F\n')
                T.people(e, mapc)
                # (an item can lie in front of a statue: the statues are looked up once it is picked up)
                ok = T._passable(e)
                signs = [b for b in whole.get('bg_events', []) if beside(b)]
                MAPS[mapc] = dict(MAPS[mapc], bg_events=signs)
                L.signs(e, mapc)
            finally:
                MAPS[mapc] = whole
            done.setdefault(mapc, set()).update(o['script'] for o in here)
            done.setdefault(mapc + ' signs', set()).update((b['x'], b['y']) for b in signs)
        everybody = {o['script'] for o in MAPS[mapc]['object_events'] if o['flag'] != 'FLAG_RIVAL_SPROUT_TOWER'}
        squares = {(b['x'], b['y']) for b in MAPS[mapc].get('bg_events', [])}
        check('%s: everybody, every item and every statue is reached from some part of the floor' % MAPS[mapc]['name'],
              done[mapc] >= everybody and done[mapc + ' signs'] == squares,
              (sorted(everybody - done[mapc]), sorted(squares - done[mapc + ' signs'])))
        goto(e, *save_at)
        K._passable = real
        ok = EG.save_and_continue(e)
        quiet(e)
        check('%s: save + continue' % MAPS[mapc]['name'], ok and where(e) == (mapc, save_at), where(e))
    check('the four items were picked up', all(flag(e, f) for f in ITEMS), [flag(e, f) for f in ITEMS])


done = {}


def ladders(e):
    """Each ladder from each end: off it and on again leads back."""
    for mapc in (F1, F2, F3):
        for i, w in enumerate(MAPS[mapc]['warp_events']):
            if not w['dest_map'].startswith('MAP_SPROUT_TOWER'):
                continue
            there = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
            place(e, mapc, w['x'], w['y'])
            ok = T._passable(e)
            d = next(d for d, (dx, dy) in STEP.items() if ok(w['x'] + dx, w['y'] + dy))
            e.f(16, d)
            e.f(10)
            stepped = where(e) == (mapc, (w['x'] + STEP[d][0], w['y'] + STEP[d][1]))
            got = climb(e, w['x'], w['y'])
            check('%s: the ladder at (%d,%d), stepped off %s and on again, leads to %s (%d,%d)'
                  % (MAPS[mapc]['name'], w['x'], w['y'], d.lower(), w['dest_map'], there['x'], there['y']),
                  stepped and got == (w['dest_map'], (there['x'], there['y'])) and not busy(e), got)


def sages(e):
    """Each sage's battle: four by walking into his sight, two from the square next to him."""
    beaten(e, False)
    run(e, '\tsetflag FLAG_RIVAL_SPROUT_TOWER\n\tsetvar VAR_SCENE_SPROUT_TOWER_3F, SCENE_SPROUTTOWER3F_NOOP\n')
    # (map, where the test sets the player down, the step into sight, the sage, where he stands)
    for mapc, at, d, who, lid in ((F1, (1, 2), 'RIGHT', 'CHOW', 5), (F2, (2, 16), 'RIGHT', 'EDMOND', 2),
                                  (F3, (11, 16), 'UP', 'JIN', 1), (F3, (10, 14), 'UP', 'NEAL', 4)):
        place(e, mapc, *at)
        e.f(16, d)
        texts, seen = scene(e)
        check('%s: %s sees the player step %s from %s and battles' % (MAPS[mapc]['name'], who, d.lower(), at),
              texts.count('<BATTLE outcome=1>') == 1 and flag(e, const('TRAINER_FLAGS_START') + const('TRAINER_' + who))
              and not busy(e), ([t for t in texts if 'BATTLE' in t], where(e)))
    # (set down next to him: he turns and challenges, or the player speaks first)
    for mapc, at, d, who in ((F2, (12, 6), 'UP', 'NICO'), (F3, (7, 11), 'UP', 'TROY')):
        place(e, mapc, *at)
        texts, seen = scene(e)
        if not any('BATTLE' in t for t in texts):
            face(e, d)
            texts, seen = scene(e, press=True)
        check('%s: %s battles the player standing next to him' % (MAPS[mapc]['name'], who),
              texts.count('<BATTLE outcome=1>') == 1 and
              flag(e, const('TRAINER_FLAGS_START') + const('TRAINER_' + who)) and not busy(e),
              ([t for t in texts if 'BATTLE' in t], where(e)))


def pillar(e):
    """The pillar sways: its tiles in video memory change every 16 frames, the tiles after them never."""
    first, count = 0x06000000 + (640 + 1) * 32, 17
    for mapc, at in ((F1, (9, 13)), (F2, (2, 10)), (F3, (9, 7))):
        place(e, mapc, *at)
        e.f(60)
        seen, rest = [], set()
        for _ in range(16):
            e.f(16)
            seen.append(bytes(e.r(first, count * 32)))
            rest.add(bytes(e.r(first + count * 32, (74 - 1 - count) * 32)))
        check('%s: the pillar sways (5 different drawings, the same 8 steps round and round), the other tiles stay'
              % MAPS[mapc]['name'], len(set(seen)) == 5 and seen[:8] == seen[8:] and len(rest) == 1,
              (len(set(seen)), len(rest)))


STEPS = [guide, floors, ladders, sages, pillar]


def main():
    e = Emu(save=OUT + '/johto_tower_save.sav')
    base(e)
    only = sys.argv[1:]
    for step in STEPS:
        if not only or step.__name__ in only:
            step(e)
    e.quit()
    print('%d failures' % len(L.fails))
    sys.exit(1 if L.fails else 0)


if __name__ == '__main__':
    main()
