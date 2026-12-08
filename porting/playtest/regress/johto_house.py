"""Nine old Johto rooms on Emerald's and FireRed's rooms (johto_house.py):
Violet's two houses, Ecruteak's two houses, Kurt's house, the Mahogany Mart,
the Mt. Moon gift shop, Route 39's barn, the Dance Theater.

Each room: in by the town's door, every person (next to him, or across the
counter he stands behind), every sign (read, and solid), save + continue
inside, out by the mat. And each room's scenes, played from the start:
- Kurt's: spoken to before the Slowpoke Well is cleared he runs out by the
  door, straight down or round the player; while he makes balls he and his
  granddaughter are in the workshop.
- Mahogany Mart: no stairs before Lance comes; Lance's scene (Dragonite's
  tackle, the walk to the pharmacist, the shelves give way to the stairs,
  Lance goes down them); the stairs lead down to the hideout and back; they
  are drawn again on the next visit; the owners' state.
- gift shop: both clerks sell, the morning one over the counter, the day one
  over the till.
- Dance Theater: nobody walks onto the stage; each Kimono Girl is fought from
  the floor below her; all five beaten, the gentleman hands over SURF.
Screenshots go to out/regress/<emu>/johto_house/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/johto_house.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/johto_house.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (base, pos, map_name, goto, talk, busy, script, flag, var, face, has_item, path_to,
                   wait_idle)  # noqa: E402
import endgame as EG  # noqa: E402
import lab as L  # noqa: E402
import town as T  # noqa: E402
import battle_tower as BT  # noqa: E402
from lab import check, where, MAPS, enter, leave, push  # noqa: E402

SHOTS = os.path.join(OUT, 'regress', L.EMU, 'johto_house')
os.makedirs(SHOTS, exist_ok=True)
KURT, MART, GIFT, BARN, THEATER = ('MAP_AZALEA_TOWN_KURTS_HOUSE', 'MAP_MAHOGANY_MART_1F', 'MAP_MOUNT_MOON_GIFT_SHOP',
                                   'MAP_ROUTE_39_BARN', 'MAP_DANCE_THEATER')
TATAMI = ['MAP_VIOLET_CITY_HOUSE1', 'MAP_VIOLET_CITY_HOUSE2', 'MAP_ECRUTEAK_ITEMFINDER_HOUSE',
          'MAP_ECRUTEAK_LUGIA_SPEECH_HOUSE']
STAIRS = 0x283      # METATILE_EmeraldHerbShop_Stairs_Bottom


def run(e, body):
    script(e, body + '\treleaseall\n\tend\n')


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
    return texts, seen


def signs(e, mapc):
    """lab.signs, but a radio says nothing yet (Crystal_Std_Radio2Script is a
    stub): it only has to be reached, be solid and leave the player free."""
    radios = [b for b in MAPS[mapc].get('bg_events', []) if 'Radio' in b.get('script', '')]
    rest = [b for b in MAPS[mapc].get('bg_events', []) if b not in radios]
    whole = MAPS[mapc].get('bg_events')
    try:
        MAPS[mapc]['bg_events'] = rest
        L.signs(e, mapc)
    finally:
        MAPS[mapc]['bg_events'] = whole
    for b in radios:
        x, y = b['x'], b['y']
        ok = path_to(e, x, y + 1) is not None
        if ok:
            goto(e, x, y + 1)
            face(e, 'UP')
            talk(e)
            e.f(20, 'UP')
            e.f(10)
        check('%s: the radio at (%d,%d): reached from below, solid, the player stays free' % (MAPS[mapc]['name'], x, y),
              ok and where(e) == (mapc, (x, y + 1)) and not busy(e), where(e))


def usual(e, mapc, save_at, mats, way_out=True):
    name = MAPS[mapc]['name']
    e.shot(os.path.join(SHOTS, name + '.png'))
    T.people(e, mapc)
    signs(e, mapc)
    goto(e, *save_at)
    ok = EG.save_and_continue(e)
    check('%s: save + continue inside' % name, ok and where(e) == (mapc, save_at), where(e))
    if way_out:
        leave(e, mapc)


def arrives(e, mapc, mats):
    enter(e, mapc)
    check('%s: in by the door, onto the mat' % MAPS[mapc]['name'], where(e)[0] == mapc and where(e)[1] in mats and
          not busy(e), where(e))


def tatami(e):
    for mapc in TATAMI:
        arrives(e, mapc, ((4, 8), (5, 8)))
        usual(e, mapc, (5, 6), ((4, 8), (5, 8)))


def kurt(e):
    # before the Slowpoke Well is cleared: he runs out
    for stand, d, path in (((6, 2), 'RIGHT', ((7, 4), (7, 7))), ((7, 3), 'UP', ((8, 2), (8, 7)))):
        run(e, '\tclearflag FLAG_CLEARED_SLOWPOKE_WELL\n\tclearflag FLAG_KURT_GAVE_YOU_LURE_BALL\n'
               '\tclearflag FLAG_KURTS_HOUSE_KURT_1\n\tsetflag FLAG_KURTS_HOUSE_KURT_2\n'
               '\tclearflag FLAG_AZALEA_TOWN_SLOWPOKETAIL_ROCKET\n\tclearflag FLAG_FOREST_IS_RESTLESS\n')
        arrives(e, KURT, ((7, 7), (8, 7)))
        goto(e, *stand)
        face(e, d)
        texts, seen = scene(e, press=True)
        check('Kurt: spoken to from %s he runs out by the door (%s)' % (stand, 'round the player' if d == 'UP' else
                                                                    'straight down'),
              all(seen.has(KURT, stand, _1=p) for p in path) and not busy(e) and
              flag(e, 'FLAG_AZALEA_TOWN_SLOWPOKETAIL_ROCKET') and
              not any(o[0] == 1 for o in seen.at[-1][2]), (where(e), texts[-1:]))
        leave(e, KURT)
    # the usual state: Kurt in the living room
    run(e, '\tsetflag FLAG_CLEARED_SLOWPOKE_WELL\n\tsetflag FLAG_KURT_GAVE_YOU_LURE_BALL\n'
           '\tclearflag FLAG_ENGINE_KURT_MAKING_BALLS\n\tclearflag FLAG_KURTS_HOUSE_SLOWPOKE\n'
           '\tclearflag FLAG_KURTS_HOUSE_GRANDDAUGHTER_1\n')
    enter(e, KURT)
    usual(e, KURT, (5, 6), ((7, 7), (8, 7)))
    # making balls: he and his granddaughter are in the workshop
    run(e, '\tsetflag FLAG_ENGINE_KURT_MAKING_BALLS\n')
    enter(e, KURT)
    here = {o[0]: (o[1], o[2]) for o in T.objects(e)}
    check('Kurt: while he makes balls he stands at the workshop\'s shelf, his granddaughter behind him',
          here.get(4) == (13, 2) and here.get(5) == (13, 4) and 1 not in here and 2 not in here, here)
    T.people(e, KURT)
    run(e, '\tclearflag FLAG_ENGINE_KURT_MAKING_BALLS\n')
    leave(e, KURT)


def mahogany_mart(e):
    stairs = MAPS[MART]['warp_events'][2]
    run(e, '\tsetvar VAR_SCENE_MAHOGANY_MART_1F, SCENE_MAHOGANYMART1F_NOOP\n'
           '\tclearflag FLAG_UNCOVERED_STAIRCASE_IN_MAHOGANY_MART\n\tclearflag FLAG_TEAM_ROCKET_BASE_POPULATION\n'
           '\tsetflag FLAG_MAHOGANY_MART_LANCE_AND_DRAGONITE\n\tsetflag FLAG_MAHOGANY_MART_OWNERS\n'
           '\tclearflag FLAG_DECIDED_TO_HELP_LANCE\n')
    arrives(e, MART, ((3, 7), (4, 7)))
    goto(e, 8, 2)
    push(e, 'UP')
    check('Mahogany Mart: before Lance comes the shelves stand where the stairs are', where(e) == (MART, (8, 2)) and
          BT.metatile(e, 8, 1) != STAIRS, (where(e), hex(BT.metatile(e, 8, 1))))
    usual(e, MART, (6, 5), ((3, 7), (4, 7)))
    # Lance's scene
    run(e, '\tsetvar VAR_SCENE_MAHOGANY_MART_1F, SCENE_MAHOGANYMART1F_LANCE_UNCOVERS_STAIRS\n'
           '\tclearflag FLAG_MAHOGANY_MART_LANCE_AND_DRAGONITE\n\tsetflag FLAG_DECIDED_TO_HELP_LANCE\n')
    enter(e, MART)
    texts, seen = scene(e)
    check('Mahogany Mart: Lance and Dragonite face the black belt as the player comes in',
          seen.has(MART, (3, 7), _3=(4, 5), _4=(3, 5), _2=(1, 5), _1=(7, 2)), seen.at[:1])
    check('Mahogany Mart: Dragonite tackles, the black belt is knocked back',
          seen.has(MART, (3, 7), _4=(2, 5)) and seen.has(MART, (3, 7), _2=(0, 5)))
    check('Mahogany Mart: Lance comes to the player, then leads him to the pharmacist',
          seen.has(MART, (3, 7), _3=(3, 6)) and seen.has(MART, (7, 4), _3=(7, 3), _1=(7, 2)))
    check('Mahogany Mart: the pharmacist is shoved aside, Lance stands below the shelves',
          seen.has(MART, (7, 2), _3=(8, 2), _1=(6, 2)))
    check('Mahogany Mart: the stairs are uncovered, Lance goes down them, the player is free',
          BT.metatile(e, 8, 1) == STAIRS and flag(e, 'FLAG_UNCOVERED_STAIRCASE_IN_MAHOGANY_MART') and
          not any(o[0] == 3 for o in seen.at[-1][2]) and where(e) == (MART, (7, 2)) and not busy(e) and
          var(e, 'VAR_SCENE_MAHOGANY_MART_1F') == 0, (where(e), hex(BT.metatile(e, 8, 1)), texts[-1:]))
    e.shot(os.path.join(SHOTS, 'MahoganyMart1F_stairs.png'))
    goto(e, 8, 2)
    push(e, 'UP')
    check('Mahogany Mart: the stairs lead down to %s' % stairs['dest_map'], map_name(e) == stairs['dest_map'],
          where(e))
    there = MAPS[stairs['dest_map']]['warp_events'][int(stairs['dest_warp_id'])]
    for d in ('UP', 'RIGHT', 'LEFT', 'DOWN'):
        if map_name(e) == MART:
            break
        warp(e, stairs['dest_map'], there['x'] - (d == 'RIGHT') + (d == 'LEFT'),
             there['y'] - (d == 'DOWN') + (d == 'UP'))
        e.f(30)
        push(e, d)
    wait_idle(e)
    e.f(30)
    check('Mahogany Mart: back up them: below the stairs, which are drawn, free', where(e) == (MART, (8, 2)) and
          BT.metatile(e, 8, 1) == STAIRS and not busy(e), (where(e), hex(BT.metatile(e, 8, 1))))
    ok = EG.save_and_continue(e)
    check('Mahogany Mart: save + continue below the stairs: they are drawn', ok and where(e) == (MART, (8, 2)) and
          BT.metatile(e, 8, 1) == STAIRS, where(e))
    leave(e, MART)
    enter(e, MART)
    here = {o[0]: (o[1], o[2]) for o in T.objects(e)}
    check('Mahogany Mart: on the next visit the stairs are drawn and the pharmacist does not stand in their way',
          BT.metatile(e, 8, 1) == STAIRS and here.get(1) == (7, 2) and path_to(e, 8, 2) is not None, here)
    T.people(e, MART)
    # the owners are back
    run(e, '\tsetflag FLAG_TEAM_ROCKET_BASE_POPULATION\n\tclearflag FLAG_MAHOGANY_MART_OWNERS\n')
    leave(e, MART)
    enter(e, MART)
    here = {o[0]: (o[1], o[2]) for o in T.objects(e)}
    check('Mahogany Mart: the owner stands behind the till', here.get(5) == (4, 2) and 1 not in here, here)
    T.people(e, MART)
    leave(e, MART)


def gift_shop(e):
    arrives(e, GIFT, ((3, 7), (4, 7)))
    # (morning and day people both, whatever the clock says)
    run(e, ''.join('\tclearflag FLAG_TEMP_%d\n\taddobject %d\n' % (n + 2, n) for n in (1, 2, 3, 4)))
    e.f(20)
    here = {o[0]: (o[1], o[2]) for o in T.objects(e)}
    check('gift shop: the clerks stand behind the counter and behind the till', here.get(1) == (2, 2) and
          here.get(2) == (4, 2), here)
    usual(e, GIFT, (8, 5), ((3, 7), (4, 7)))


def barn(e):
    arrives(e, BARN, ((4, 7),))
    here = {o[0]: (o[1], o[2]) for o in T.objects(e)}
    check('barn: MooMoo lies in the pen between the twins', here.get(3) == (2, 2) and here.get(1) == (1, 2) and
          here.get(2) == (3, 2), here)
    usual(e, BARN, (6, 6), ((4, 7),))


def dance_theater(e):
    girls = [o for o in MAPS[THEATER]['object_events'] if o['trainer_type'] != 'TRAINER_TYPE_NONE']
    run(e, ''.join('\tcleartrainerflag %s\n' % t for t in (
        'TRAINER_KIMONO_GIRL_NAOKO', 'TRAINER_KIMONO_GIRL_SAYO', 'TRAINER_KIMONO_GIRL_ZUKI', 'TRAINER_KIMONO_GIRL_KUNI',
        'TRAINER_KIMONO_GIRL_MIKI')) + '\tclearflag FLAG_GOT_HM03_SURF\n\tremoveitem ITEM_HM03, 1\n')
    arrives(e, THEATER, ((7, 13),))
    e.shot(os.path.join(SHOTS, 'DanceTheater.png'))
    check('Dance Theater: five Kimono Girls on the stage\'s front edge', len(girls) == 5 and
          all(g['y'] == 8 for g in girls), [(g['x'], g['y']) for g in girls])
    stuck = []
    for (x, y), d in (((1, 8), 'UP'), ((3, 8), 'RIGHT'), ((12, 8), 'LEFT'), ((14, 8), 'UP'), ((10, 9), 'UP')):
        goto(e, x, y)
        push(e, d)
        stuck.append(where(e) == (THEATER, (x, y)))
    check('Dance Theater: nobody walks onto the stage or its walkways', all(stuck) and
          all(path_to(e, x, y) is None for x, y in ((6, 6), (1, 5), (14, 5), (8, 3))), stuck)
    # the gentleman before the five are beaten
    surf = next(n for n, o in enumerate(MAPS[THEATER]['object_events'], 1) if o['script'] == 'DanceTheaterSurfGuy')
    texts = T.talk_to(e, surf)
    check('Dance Theater: the gentleman keeps SURF until the five are beaten', bool(texts) and
          not has_item(e, 'ITEM_HM03') and not busy(e), texts[:1])
    for g in girls:
        goto(e, g['x'], g['y'] + 1)
        face(e, 'UP')
        texts, _ = scene(e, press=True)
        check('Dance Theater: %s is fought from the floor below her' % g['script'].split('Girl')[-1],
              '<BATTLE outcome=1>' in texts and not busy(e), [t for t in texts if 'BATTLE' in t] or texts[:1])
    texts = T.talk_to(e, surf)
    check('Dance Theater: all five beaten, the gentleman hands over SURF', has_item(e, 'ITEM_HM03') and
          flag(e, 'FLAG_GOT_HM03_SURF') and not busy(e), texts[-1:])
    others = [n for n, o in enumerate(MAPS[THEATER]['object_events'], 1)
              if o['trainer_type'] == 'TRAINER_TYPE_NONE' and n != surf]
    for lid in others:
        texts = T.talk_to(e, lid)
        check('Dance Theater: talk to object %d' % lid, bool(texts) and not busy(e), texts[:1])
    L.signs(e, THEATER)
    goto(e, 10, 11)
    ok = EG.save_and_continue(e)
    check('Dance Theater: save + continue inside', ok and where(e) == (THEATER, (10, 11)), where(e))
    leave(e, THEATER)


STEPS = [tatami, kurt, mahogany_mart, gift_shop, barn, dance_theater]


def main():
    e = Emu(save=OUT + '/johto_house_save.sav')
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
