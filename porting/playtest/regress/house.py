"""The player's house on FireRed's floor plans (frlg_house.py).

From a brand-new game: the bedroom (PC, radio, bookshelf, the Town Map, the
bed walked around), down the stairs, Mom's scene from each of the two squares
at the foot of the stairs (she walks over, gives the Pokégear, walks back),
the kitchen's signs and the TV, Mom and the neighbour talked to, out by the
mat, back in, up the stairs. Mom at the cabinet in the morning, at the table
by day, at the worktop at night. Every decoration set up in the bedroom (the
beds, carpets, plants and posters drawn and solid where they should be; the
console, the dolls and the big doll looked at). Save + Continue on both
floors.
Screenshots go to out/regress/<emu>/house/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/house.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/house.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (objects, templates, base, pos, map_name, goto, talk, talk_to, wait_idle, busy, script, flag, var,
                   walk, face, _passable, path_to, DIRS, UNIX)  # noqa: E402
import endgame as EG  # noqa: E402
import lab as L  # noqa: E402
from lab import check, where, MAPS, push, scene, people_at  # noqa: E402

SHOTS = os.path.join(OUT, 'regress', L.EMU, 'house')
os.makedirs(SHOTS, exist_ok=True)
F1 = 'MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_1F'
F2 = 'MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_2F'
TOWN = 'MAP_NEW_BARK_TOWN'
STAIRS = (10, 2)        # on both floors
MAT = (4, 8)


def shot(e, name):
    e.shot(os.path.join(SHOTS, name + '.png'))


def state(name):
    return os.path.join(OUT, 'house_%s_%s.ss' % (name, L.EMU))


def settle(e):
    for _ in range(12):
        if not busy(e) and e.cb2() == e.sym['CB2_Overworld']:
            return
        e.press('B', 2, 20)


def read_signs(e, mapc, skip=()):
    name = MAPS[mapc]['name']
    ok = _passable(e)
    for b in MAPS[mapc].get('bg_events', []):
        if b['script'] in skip:
            continue
        x, y = b['x'], b['y']
        spot = None
        for d in ('UP', 'LEFT', 'RIGHT', 'DOWN'):
            dx, dy = DIRS[d]
            if b['player_facing_dir'] == 'BG_EVENT_PLAYER_FACING_NORTH' and d != 'UP':
                continue
            if ok(x - dx, y - dy) and path_to(e, x - dx, y - dy) is not None:
                spot = (x - dx, y - dy), d
                break
        if not spot:
            check('%s: reach the sign at (%d,%d)' % (name, x, y), False)
            continue
        sq, d = spot
        goto(e, *sq)
        face(e, d)
        e.f(20, d); e.f(10)
        check('%s: (%d,%d) is solid' % (name, x, y), where(e) == (mapc, sq), where(e))
        if b['script'] == 'PlayersHouse2F_PlayersHousePCScript':
            # the PC's own menu: opens, and B leaves it with the room as it was
            before = os.path.join(SHOTS, '_pc_before.png'); after = os.path.join(SHOTS, '_pc_after.png')
            e.shot(before)
            e.press('A', 2, 60)
            opened = busy(e)
            shot(e, 'bedroom_pc_menu')
            settle(e)
            e.f(30)
            e.shot(after)
            same = open(before, 'rb').read() == open(after, 'rb').read()
            check('%s: the PC at (%d,%d) opens its menu from %s and shuts again' % (name, x, y, sq),
                  opened and not busy(e) and where(e) == (mapc, sq))
            check('%s: the room looks the same after the PC' % name, same)
            continue
        if b['script'] == 'PlayersHouse2F_PlayersHousePosterScript':
            # the Town Map opens the map of Johto
            e.press('A', 2, 90)
            opened = busy(e) or e.cb2() != e.sym['CB2_Overworld']
            shot(e, 'bedroom_town_map')
            for _ in range(20):
                if not busy(e) and e.cb2() == e.sym['CB2_Overworld']:
                    break
                e.press('B', 2, 30)
            check('%s: the Town Map at (%d,%d) is looked at from %s' % (name, x, y, sq),
                  opened and not busy(e) and where(e) == (mapc, sq))
            continue
        texts = talk(e, answers=(False,))
        settle(e)
        check('%s: read %s at (%d,%d) from %s' % (name, b['script'], x, y, sq), bool(texts) and not busy(e), texts[:1])


def stairs(e, frm, to):
    """Walk onto the stairs of floor frm; True when the player comes out on floor to."""
    if frm == F1:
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


def new_game(e):
    e.time(UNIX)
    e.ls(OW_STATE); e.f(5)
    check('new game: starts in the bedroom, free to move', map_name(e) == F2 and not busy(e), where(e))
    shot(e, 'bedroom_new_game')
    ok = _passable(e)
    # the bed: walked around on every side, never through
    around = [(1, 4), (2, 4), (3, 4), (1, 5), (3, 5), (1, 7), (2, 7), (3, 7)]
    reach = [sq for sq in around if path_to(e, *sq) is not None]
    check('bedroom: every square around the bed is reached', reach == around, reach)
    goto(e, 2, 7); e.f(20, 'UP'); e.f(10)
    check('bedroom: the foot of the bed is solid', pos(e) == (2, 7), pos(e))
    goto(e, 2, 4); e.f(20, 'DOWN'); e.f(10)
    check('bedroom: no walking over the pillow from behind', pos(e) == (2, 4), pos(e))
    shot(e, 'bedroom_behind_bed')
    goto(e, 6, 6); e.f(20, 'UP'); e.f(10)
    check('bedroom: the TV is solid', pos(e) == (6, 6), pos(e))
    read_signs(e, F2, skip=('PlayersHouse2F_PlayersHouseBigDollScript',))
    check('bedroom: listened to the radio', flag(e, 'FLAG_LISTENED_TO_INITIAL_RADIO'))
    goto(e, 5, 3)
    okc = EG.save_and_continue(e)
    check('bedroom: save + continue inside', okc and where(e) == (F2, (5, 3)), where(e))
    check('new game: down the stairs into the house', stairs(e, F2, F1), where(e))
    e.f(30)
    at = where(e)
    print('     at the foot of the stairs:', at, 'busy' if busy(e) else 'free')
    shot(e, 'downstairs_arrive')
    e.ss(state('arrive'))

    # Mom's scene from each square beside the foot of the stairs
    for name, sq, d in (('left of the stairs', (9, 2), 'LEFT'), ('below the stairs', (10, 3), 'DOWN')):
        e.ls(state('arrive')); e.f(2)
        if pos(e) != sq:
            walk(e, d, 1, stop_on_script=False)
        e.f(8)
        seen = []
        texts = scene(e, True, True, True, log=lambda line: seen.append((pos(e), people_at(e).get(1))))
        mom = people_at(e).get(1)
        check('Mom\'s scene %s: starts on %s, she comes over to (9,3)' % (name, sq),
              bool(seen) and all(p == sq for p, _ in seen) and (9, 3) in [m for _, m in seen], seen[:2])
        check('Mom\'s scene %s: the Pokégear, and the house is free again' % name,
              flag(e, 'FLAG_SYS_POKEGEAR_GET') and var(e, 'VAR_SCENE_PLAYERS_HOUSE_1F') == 1 and not busy(e)
              and where(e) == (F1, sq), (where(e), texts[-1:]))
        check('Mom\'s scene %s: she is back on her chair' % name, mom == (8, 4), mom)
        shot(e, 'mom_scene_' + ('left' if d == 'LEFT' else 'below'))
    e.ss(state('met'))
    texts = talk_to(e, 1, answers=(False, False))
    settle(e)
    check('downstairs: Mom at the table says her line', bool(texts) and not busy(e), texts[:1])
    read_signs(e, F1)
    goto(e, 6, 6)
    okc = EG.save_and_continue(e)
    check('downstairs: save + continue inside', okc and where(e) == (F1, (6, 6)), where(e))
    goto(e, *MAT)
    for _ in range(3):
        if map_name(e) != F1:
            break
        push(e, 'DOWN')
    door = MAPS[TOWN]['warp_events'][1]
    check('downstairs: the mat leads out to the house\'s door', where(e) == (TOWN, (door['x'], door['y'] + 1)), where(e))
    walk(e, 'UP', 1, stop_on_script=False)
    for _ in range(40):
        if map_name(e) == F1 and e.cb2() == e.sym['CB2_Overworld']:
            break
        e.f(10)
    e.f(40)
    check('downstairs: in by the door, onto the mat', where(e) == (F1, MAT) and not busy(e), where(e))
    check('up the stairs into the bedroom', stairs(e, F1, F2) and not busy(e), where(e))
    print('     at the top of the stairs:', where(e))
    shot(e, 'bedroom_arrive')
    check('and down again, no scene this time', stairs(e, F2, F1) and not busy(e), where(e))


def time_of_day(e, want):
    """Make it morning (0), day (1) or night (2) by the save's own clock
    offset, which no emulator's clock has a say in."""
    off = e.r32(e.sym['gSaveBlock2Ptr']) + 0x98 + 2         # localTimeOffset.hours
    for k in range(-12, 12):
        e.w8(off, k & 0xFF)
        script(e, '\tspecialvar VAR_RESULT, Crystal_GetTimeOfDay\n\tend\n')
        if e.r16(e.sym['gSpecialVar_Result']) == want:
            return True
    return False


def times(e):
    """Mom about the house, late in the game."""
    spots = {'morning': (0, (3, 2), 2), 'day': (1, (8, 4), 3), 'night': (2, (2, 2), 4)}
    for name, (tod, sq, lid) in spots.items():
        e.time(UNIX)
        base(e)
        check('the clock set to the %s' % name, time_of_day(e, tod))
        script(e, '\tsetvar VAR_SCENE_PLAYERS_HOUSE_1F, 1\n\tsetflag FLAG_PLAYERS_HOUSE_MOM_1\n'
                  '\tclearflag FLAG_PLAYERS_HOUSE_MOM_2\n\tclearflag FLAG_PLAYERS_HOUSE_1F_NEIGHBOR\n\treleaseall\n\tend\n')
        warp(e, F1, 4, 7)
        who = people_at(e)
        moms = {i: who[i] for i in (1, 2, 3, 4) if i in who}
        check('Mom in the %s: only at %s' % (name, sq), moms == {lid: sq}, moms)
        shot(e, 'mom_' + name)
        texts = talk_to(e, lid, answers=(False, False, False))
        settle(e)
        check('Mom in the %s: talked to' % name, bool(texts) and not busy(e), texts[:1])
        if 5 in who:
            texts = talk_to(e, 5, answers=(False,))
            settle(e)
            check('the neighbour at the table (%s): talked to' % name, who[5] == (5, 4) and bool(texts) and not busy(e),
                  (who[5], texts[:1]))
        else:
            check('the neighbour at the table (%s)' % name, False, who)


def decorate(e, name, body, checks):
    base(e)
    script(e, '\tsetflag FLAG_CRYSTAL_DECO_INITIALIZED\n' + body + '\treleaseall\n\tend\n')
    warp(e, F2, 5, 3)
    shot(e, 'deco_' + name)
    checks(e)


def decorations(e):
    def solid(what, sq, frm, d, want=True):
        def run(e):
            goto(e, *frm)
            e.f(20, d); e.f(12)
            moved = pos(e) != frm
            check('decorations: %s at %s is %s' % (what, sq, 'solid' if want else 'floor'), moved != want, pos(e))
        return run

    def look(what, lid=None, sign=None):
        def run(e):
            if lid:
                texts = talk_to(e, lid)
            else:
                goto(e, sign[0], sign[1] + 1); face(e, 'UP')
                texts = talk(e)
            settle(e)
            check('decorations: %s looked at' % what, bool(texts) and not busy(e), texts[:1])
        return run

    def both(*fs):
        def run(e):
            for f in fs:
                f(e)
        return run
    foot = solid('the bed\'s foot', (2, 6), (2, 7), 'UP')
    for k, bed in enumerate(('pink', 'polkadot', 'pikachu')):
        decorate(e, 'bed_' + bed, '\tsetvar VAR_CRYSTAL_DECO_BED, %d\n\tsetvar VAR_CRYSTAL_DECO_POSTER, %d\n'
                 '\tsetvar VAR_CRYSTAL_DECO_CARPET, %d\n\tsetvar VAR_CRYSTAL_DECO_PLANT, %d\n'
                 % (3 + k, 17 + k, 7 + k, 12 + k),
                 both(foot, solid('the plant', (11, 7), (10, 7), 'RIGHT'), solid('the plant\'s pot', (11, 8), (10, 8), 'RIGHT'),
                      look('the poster', sign=(11, 1)), solid('the TV on the carpet', (6, 5), (6, 6), 'UP')))
    decorate(e, 'bare', '\tsetvar VAR_CRYSTAL_DECO_BED, 0\n\tsetvar VAR_CRYSTAL_DECO_POSTER, 0\n'
             '\tsetvar VAR_CRYSTAL_DECO_CARPET, 10\n\tsetvar VAR_CRYSTAL_DECO_PLANT, 0\n',
             both(solid('where the bed stood', (2, 6), (2, 7), 'UP', want=False),
                  solid('where a plant would stand', (11, 7), (10, 7), 'RIGHT', want=False)))
    decorate(e, 'toys', '\tsetvar VAR_CRYSTAL_DECO_BED, 2\n\tsetvar VAR_CRYSTAL_DECO_POSTER, 16\n'
             '\tsetvar VAR_CRYSTAL_DECO_CARPET, 0\n\tsetvar VAR_CRYSTAL_DECO_PLANT, 0\n'
             '\tsetvar VAR_CRYSTAL_DECO_CONSOLE, 22\n\tsetvar VAR_CRYSTAL_DECO_LEFT_ORNAMENT, 30\n'
             '\tsetvar VAR_CRYSTAL_DECO_RIGHT_ORNAMENT, 32\n\tsetvar VAR_CRYSTAL_DECO_BIG_DOLL, 26\n',
             both(look('the console', lid=1), look('the left doll', lid=2), look('the right doll', lid=3),
                  look('the big doll', lid=4), look('the big doll, from its right half', sign=(10, 6)),
                  solid('the big doll\'s top left', (9, 5), (9, 4), 'DOWN'),
                  solid('the big doll\'s top right', (10, 5), (10, 4), 'DOWN'),
                  solid('the big doll\'s right half', (10, 6), (11, 6), 'LEFT')))
    goto(e, 8, 8)
    ok = EG.save_and_continue(e)
    check('decorations: save + continue in the decorated room', ok and where(e) == (F2, (8, 8)), where(e))
    who = people_at(e)
    check('decorations: the toys stand where they stood after continue',
          [who.get(i) for i in (1, 2, 3, 4)] == [(6, 6), (5, 5), (7, 5), (9, 6)], who)
    shot(e, 'deco_toys_continue')
    e.f(20, 'UP'); e.f(10)
    goto(e, 9, 4); e.f(20, 'DOWN'); e.f(12)
    check('decorations: the big doll is still solid after continue', pos(e) == (9, 4), pos(e))


def main():
    e = Emu(save=OUT + '/house_save.sav')
    only = sys.argv[1:]
    for name, part in (('new', new_game), ('times', times), ('deco', decorations)):
        if not only or name in only:
            part(e)
    e.quit()
    print('%d failures' % len(L.fails))
    sys.exit(1 if L.fails else 0)


if __name__ == '__main__':
    main()
