"""Twelve old Johto rooms on Emerald's and FireRed's rooms (johto_house.py):
Violet's two houses, Ecruteak's two houses, Kurt's house, the Mahogany Mart,
the Mt. Moon gift shop, Route 39's barn, the Dance Theater, Ecruteak's Tin
Tower entrance, the Wise Trio's room, the Dragon Shrine.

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
- Tin Tower entrance: the sage steps up or down to stay between the player
  and the door; once he lets the player by, the door leads to the Wise
  Trio's room and back.
- Wise Trio's room: without the Clear Bell the sage at the way out walks the
  player back in; with it, the three sages fight whoever crosses the arena,
  Koji steps aside, and the way out leads to the tower's path and back.
- Dragon Shrine: the Master's test from the door (a wrong answer is asked
  again), Clair's walk in and out, the Rising Badge.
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
from kanto import (base, const, pos, map_name, goto, talk, busy, script, flag, var, face, has_item, path_to,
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
GATE, TRIO, SHRINE = 'MAP_ECRUTEAK_TIN_TOWER_ENTRANCE', 'MAP_WISE_TRIOS_ROOM', 'MAP_DRAGON_SHRINE'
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


def tin_tower_entrance(e):
    door, _, _, _, trio = MAPS[GATE]['warp_events'][:5]
    back = MAPS[TRIO]['warp_events'][2]
    # the sage bars the door (a new game's state: the lower one of the two stands there)
    run(e, '\tsetvar VAR_SCENE_ECRUTEAK_TIN_TOWER_ENTRANCE, SCENE_ECRUTEAKTINTOWERENTRANCE_SAGE_BLOCKS\n'
           '\tsetflag FLAG_RANG_CLEAR_BELL_1\n\tclearflag FLAG_RANG_CLEAR_BELL_2\n'
           '\tclearflag FLAG_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER\n\tclearflag FLAG_FOUGHT_SUICUNE\n'
           '\tclearflag FLAG_CLEARED_RADIO_TOWER\n\tclearflag FLAG_ECRUTEAK_TIN_TOWER_ENTRANCE_WANDERING_SAGE\n')
    arrives(e, GATE, ((8, 13), (9, 13), (10, 13)))
    e.shot(os.path.join(SHOTS, 'EcruteakTinTowerEntrance.png'))
    people = lambda: {o[0]: (o[1], o[2]) for o in T.objects(e)}     # noqa: E731
    goto(e, 2, 4)
    check('Tin Tower entrance: one sage stands in front of the door', people().get(2) == (4, 4) and 1 not in people(),
          people())
    e.f(16, 'RIGHT')
    scene(e)
    push(e, 'RIGHT')
    check('Tin Tower entrance: on the lower square the sage stays in front of the player', where(e) == (GATE, (3, 4))
          and (4, 4) in people().values() and not busy(e), (where(e), people()))
    e.f(16, 'UP')
    scene(e)
    push(e, 'RIGHT')
    check('Tin Tower entrance: on the upper square he steps up and bars it', where(e) == (GATE, (3, 3)) and
          (4, 3) in people().values() and (4, 4) not in people().values() and not busy(e), (where(e), people()))
    e.f(16, 'DOWN')
    scene(e)
    push(e, 'RIGHT')
    check('Tin Tower entrance: back on the lower square he steps down again', where(e) == (GATE, (3, 4)) and
          (4, 4) in people().values() and (4, 3) not in people().values() and not busy(e), (where(e), people()))
    usual(e, GATE, (1, 6), None, way_out=False)
    for x in (8, 9, 10):
        goto(e, x, 13)
        push(e, 'DOWN')
        check('Tin Tower entrance: the mat square (%d,13) leads out to %s' % (x, door['dest_map']),
              map_name(e) == door['dest_map'], where(e))
        enter(e, GATE)
    # he has heard the Clear Bell: the lower square is free
    run(e, '\tsetvar VAR_SCENE_ECRUTEAK_TIN_TOWER_ENTRANCE, SCENE_ECRUTEAKTINTOWERENTRANCE_NOOP\n'
           '\tsetflag FLAG_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER\n')
    leave(e, GATE)
    run(e, '\tclearflag FLAG_RANG_CLEAR_BELL_1\n\tsetflag FLAG_RANG_CLEAR_BELL_2\n')
    enter(e, GATE)
    goto(e, 4, 4)
    check('Tin Tower entrance: let by, the sage stands on the upper square', people().get(1) == (4, 3) and
          2 not in people(), people())
    e.f(16, 'RIGHT')
    check('Tin Tower entrance: the lower square of the door\'s mat is reached', where(e) == (GATE, (5, 4)), where(e))
    e.f(16, 'RIGHT')
    wait_idle(e)
    e.f(30)
    check('Tin Tower entrance: the door leads to the Wise Trio\'s room, onto its left walkway',
          where(e) == (TRIO, (back['x'], back['y'])) and not busy(e), where(e))
    e.f(16, 'LEFT')
    wait_idle(e)
    e.f(30)
    check('Tin Tower entrance: and back: on the door\'s mat, free', where(e) == (GATE, (trio['x'], trio['y'])) and
          not busy(e), where(e))
    goto(e, 1, 6)
    ok = EG.save_and_continue(e)
    check('Tin Tower entrance: save + continue inside', ok and where(e) == (GATE, (1, 6)), where(e))


def wise_trio(e):
    out = MAPS[TRIO]['warp_events'][0]
    people = lambda: {o[0]: (o[1], o[2]) for o in T.objects(e)}     # noqa: E731
    # without the Clear Bell: the sage at the way out walks the player back in
    run(e, '\tsetvar VAR_SCENE_WISE_TRIOS_ROOM, SCENE_WISETRIOSROOM_SAGE_BLOCKS\n\tremoveitem ITEM_CLEAR_BELL, 1\n'
           '\tclearflag FLAG_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER\n\tclearflag FLAG_FOUGHT_SUICUNE\n')
    warp(e, TRIO, 1, 6)
    e.f(40)
    e.shot(os.path.join(SHOTS, 'WiseTriosRoom.png'))
    goto(e, 9, 6)
    check('Wise Trio: without the Clear Bell the three stand about, one on the way out', people().get(3) == (15, 6) and
          1 in people() and 2 in people() and 4 not in people(), people())
    T.people(e, TRIO)
    goto(e, 14, 5)
    e.f(16, 'RIGHT')
    texts, seen = scene(e)
    check('Wise Trio: on the way out the sage walks the player back in and returns to his post',
          seen.has(TRIO, (15, 5), _3=(15, 6)) and seen.has(TRIO, (13, 5), _3=(14, 5)) and people().get(3) == (15, 6)
          and where(e) == (TRIO, (13, 5)) and not busy(e) and bool(texts), (where(e), people(), texts[-1:]))
    goto(e, 14, 6)
    push(e, 'RIGHT')
    check('Wise Trio: he stands on the other square that leads out', where(e) == (TRIO, (14, 6)), where(e))
    # with the Clear Bell: the three fight
    run(e, '\tadditem ITEM_CLEAR_BELL, 1\n' + ''.join('\tcleartrainerflag TRAINER_SAGE_%s\n' % n
                                                      for n in ('GAKU', 'MASA', 'KOJI')))
    warp(e, TRIO, 1, 6)
    e.f(40)
    goto(e, 5, 6)
    here = people()
    check('Wise Trio: with the Clear Bell two stand on the arena, Koji on the walkway that leads out',
          here.get(4) == (7, 4) and here.get(5) == (7, 8) and here.get(6) == (13, 5) and 3 not in here, here)
    ok = T._passable(e)
    check('Wise Trio: the arena is crossed only through the three squares between Gaku and Masa',
          [y for y in range(11) if ok(7, y)] == [5, 6, 7] and [y for y in range(11) if ok(0, y)] == [5, 6],
          [y for y in range(11) if ok(7, y)])
    check('Wise Trio: nobody walks out unseen by Koji: one square beside him, the one he looks at',
          [y for y in range(11) if ok(13, y)] == [6] and [y for y in range(11) if ok(15, y)] == [5, 6],
          [y for y in range(11) if ok(13, y)])
    beaten = lambda: [n for n in ('GAKU', 'MASA', 'KOJI')       # noqa: E731
                      if flag(e, const('TRAINER_FLAGS_START') + const('TRAINER_SAGE_' + n))]
    goto(e, 6, 6)
    e.f(16, 'RIGHT')
    texts, seen = scene(e)
    check('Wise Trio: Gaku and Masa step up to whoever walks between them and fight him together',
          texts.count('<BATTLE outcome=1>') == 1 and beaten() == ['GAKU', 'MASA'] and people().get(4) == (7, 5) and
          people().get(5) == (7, 7) and where(e) == (TRIO, (7, 6)) and not busy(e),
          ([t for t in texts if 'BATTLE' in t], beaten(), people(), where(e)))
    goto(e, 12, 6)
    e.f(16, 'RIGHT')
    texts, seen = scene(e)
    check('Wise Trio: Koji fights on the walkway, then steps aside and lets the player by',
          texts.count('<BATTLE outcome=1>') == 1 and flag(e, 'FLAG_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER') and
          beaten() == ['GAKU', 'MASA', 'KOJI'] and where(e) == (TRIO, (13, 6)) and people().get(6) == (14, 6) and
          var(e, 'VAR_SCENE_WISE_TRIOS_ROOM') == const('SCENE_WISETRIOSROOM_NOOP') and not busy(e),
          ([t for t in texts if 'BATTLE' in t], beaten(), people(), where(e)))
    goto(e, 15, 5)
    ok = EG.save_and_continue(e)
    check('Wise Trio: save + continue on the way out', ok and where(e) == (TRIO, (15, 5)), where(e))
    for (x, y), w in (((15, 5), MAPS[TRIO]['warp_events'][0]), ((15, 6), MAPS[TRIO]['warp_events'][1])):
        if map_name(e) != TRIO:
            warp(e, TRIO, 13, 5)
            e.f(40)
        goto(e, x, y)
        push(e, 'RIGHT')
        wait_idle(e)
        e.f(30)
        there = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
        check('Wise Trio: (%d,%d) leads out to the tower\'s path' % (x, y), map_name(e) == out['dest_map'] and
              abs(pos(e)[0] - there['x']) + abs(pos(e)[1] - there['y']) <= 1, where(e))
        push(e, 'LEFT')
        wait_idle(e)
        e.f(30)
        check('Wise Trio: and back in from there: onto (%d,%d)' % (x, y), where(e) == (TRIO, (x, y)) and not busy(e),
              where(e))


def dragon_shrine(e):
    run(e, '\tsetvar VAR_SCENE_DRAGON_SHRINE, SCENE_DRAGONSHRINE_TAKE_TEST\n\tsetflag FLAG_DRAGON_SHRINE_CLAIR\n'
           '\tclearflag FLAG_BADGE08_GET\n\tclearflag FLAG_ANSWERED_DRAGON_MASTER_QUIZ_WRONG\n')
    warp(e, SHRINE, 7, 12)
    seen = BT.Seen()
    for _ in range(40):
        if busy(e):
            break
        e.f(2)
    # (the third question's first answer is the wrong one: it is asked again)
    texts = BT.drive(e, seen, [None], choices=[0, 0, 0, 1, 0, 1])
    e.shot(os.path.join(SHOTS, 'DragonShrine.png'))
    check('Dragon Shrine: the player walks up the steps to the Master, who steps down to him',
          seen.has(SHRINE, (8, 6), _1=(8, 5), _2=(4, 4), _3=(11, 4)), where(e))
    check('Dragon Shrine: a wrong answer is asked again, the test is passed',
          flag(e, 'FLAG_ANSWERED_DRAGON_MASTER_QUIZ_WRONG') and len(texts) > 8, len(texts))
    check('Dragon Shrine: Clair comes up beside the player, backs away from the Master, comes back',
          seen.has(SHRINE, (8, 6), _4=(7, 11)) and seen.has(SHRINE, (8, 6), _4=(7, 6), _1=(8, 5)) and
          seen.has(SHRINE, (8, 6), _4=(5, 6), _1=(5, 5)) and seen.has(SHRINE, (8, 6), _4=(7, 6), _1=(8, 5)))
    check('Dragon Shrine: the Rising Badge is handed over, Clair leaves by the door, the player is free',
          flag(e, 'FLAG_BADGE08_GET') and seen.has(SHRINE, (8, 6), _4=(7, 12)) and
          not any(o[0] == 4 for o in seen.at[-1][2]) and where(e) == (SHRINE, (8, 6)) and not busy(e) and
          var(e, 'VAR_SCENE_DRAGON_SHRINE') == 1, (where(e), texts[-1:]))
    usual(e, SHRINE, (5, 4), None, way_out=False)
    warp(e, SHRINE, 8, 10)
    e.f(40)
    here = {o[0]: (o[1], o[2]) for o in T.objects(e)}
    check('Dragon Shrine: on the next visit the Master sits at the back, the elders at his sides',
          here.get(1) == (8, 4) and here.get(2) == (4, 4) and here.get(3) == (11, 4) and 4 not in here, here)
    T.people(e, SHRINE)
    stuck = []
    for (x, y), d in (((9, 6), 'DOWN'), ((5, 6), 'DOWN'), ((9, 8), 'UP'), ((9, 5), 'RIGHT'), ((7, 4), 'UP')):
        goto(e, x, y)
        push(e, d)
        stuck.append(where(e) == (SHRINE, (x, y)))
    check('Dragon Shrine: the platform is left only by the steps', all(stuck), stuck)
    w = MAPS[SHRINE]['warp_events'][0]
    goto(e, 7, 12)
    push(e, 'DOWN')
    wait_idle(e)
    check('Dragon Shrine: the mat leads out to %s' % w['dest_map'], map_name(e) == w['dest_map'], where(e))


STEPS = [tatami, kurt, mahogany_mart, gift_shop, barn, dance_theater, tin_tower_entrance, wise_trio, dragon_shrine]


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
