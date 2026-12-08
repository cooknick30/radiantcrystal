"""Seven work rooms on FireRed's and Emerald's rooms (frlg_facility.py): Mr.
Pokémon's house, the Ruins of Alph research center, Earl's Academy, the
Trainer House's basement, the Underground Path, Silph Co.'s lobby, the Power
Plant.

Each room: in by its way in, every person (next to him, or across the counter
he stands behind), every sign (read, and solid), save + continue inside, out.
And each room's scene, played from the start:
- Mr. Pokémon's: the walk up to him, the Mystery Egg, Oak, the Pokédex, Oak
  out by the door.
- research center: the scientist at the door, to the computer and back, the
  Unown Dex.
- Trainer House: asked on either square past the stairs; declined, the player
  is put back on the stairs' foot; accepted, he walks onto the carpet, wins,
  walks back; asked again, he is turned away.
- Power Plant: the guard's phone call on either square inside the door.
- Underground Path: both stairs, both ways; both hidden items.
- Silph Co.: the stairs and the elevator are shut.
Screenshots go to out/regress/<emu>/facility/.
Exit status 1 on any failure.

    python3 porting/playtest/regress/facility.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/facility.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (base, pos, map_name, goto, talk, busy, script, flag, var, face, has_item, wait_idle)  # noqa: E402
import endgame as EG  # noqa: E402
import lab as L  # noqa: E402
import town as T  # noqa: E402
import battle_tower as BT  # noqa: E402
from lab import check, where, MAPS, enter, leave, push  # noqa: E402

SHOTS = os.path.join(OUT, 'regress', L.EMU, 'facility')
os.makedirs(SHOTS, exist_ok=True)
MR, LAB, SCHOOL, HOUSE, TUNNEL, SILPH, PLANT = (
    'MAP_ROUTE30_MR_POKEMONS_HOUSE', 'MAP_RUINS_OF_ALPH_RESEARCH_CENTER', 'MAP_VIOLET_CITY_EARLS_ACADEMY',
    'MAP_TRAINER_HOUSE_B1F', 'MAP_UNDERGROUND_PATH', 'MAP_SILPH_CO_1F', 'MAP_POWER_PLANT')


def run(e, body):
    script(e, body + '\treleaseall\n\tend\n')


def scene(e, answers=()):
    """Follow a scene that starts by itself: (texts, where everybody stood)."""
    seen = BT.Seen()
    for _ in range(40):         # (it starts a moment after the player arrives)
        if busy(e):
            break
        e.f(2)
    texts = BT.drive(e, seen, list(answers) + [None])
    return texts, seen


def usual(e, mapc, save_at, way_out=True):
    name = MAPS[mapc]['name']
    e.shot(os.path.join(SHOTS, name + '.png'))
    T.people(e, mapc)
    L.signs(e, mapc)
    goto(e, *save_at)
    ok = EG.save_and_continue(e)
    check('%s: save + continue inside' % name, ok and where(e) == (mapc, save_at), where(e))
    if way_out:
        leave(e, mapc)


def mr_pokemon(e):
    run(e, '\tsetvar VAR_SCENE_MR_POKEMONS_HOUSE, SCENE_MRPOKEMONSHOUSE_MEET_MR_POKEMON\n'
           '\tclearflag FLAG_MR_POKEMONS_HOUSE_OAK\n\tclearflag FLAG_SYS_POKEDEX_GET\n'
           '\tclearflag FLAG_GOT_MYSTERY_EGG_FROM_MR_POKEMON\n\tremoveitem ITEM_MYSTERY_EGG, 1\n')
    enter(e, MR)
    texts, seen = scene(e)
    check('Mr. Pokémon: in by the door, the scene starts on the mat', seen.has(MR, (7, 9), _1=(3, 5), _2=(6, 5)),
          where(e))
    check('Mr. Pokémon: the player walks up to him', seen.has(MR, (3, 6), _1=(3, 5), _2=(6, 5)))
    check('Mr. Pokémon: Oak steps beside the player, then leaves by the door',
          seen.has(MR, (3, 6), _2=(4, 6)) and seen.has(MR, (3, 6), _2=(7, 9)))
    check('Mr. Pokémon: the Mystery Egg and the Pokédex are handed over, the player is free',
          has_item(e, 'ITEM_MYSTERY_EGG') and flag(e, 'FLAG_SYS_POKEDEX_GET') and not busy(e) and
          where(e) == (MR, (3, 6)) and var(e, 'VAR_SCENE_MR_POKEMONS_HOUSE') == 1, (where(e), texts[-1:]))
    usual(e, MR, (9, 7))


def research_center(e):
    run(e, '\tsetvar VAR_SCENE_RUINS_OF_ALPH_RESEARCH_CENTER, SCENE_RUINSOFALPHRESEARCHCENTER_GET_UNOWN_DEX\n'
           '\tclearflag FLAG_RUINS_OF_ALPH_RESEARCH_CENTER_SCIENTIST\n\tclearflag FLAG_ENGINE_UNOWN_DEX\n')
    enter(e, LAB)
    texts, seen = scene(e)
    check('research center: the scientist meets the player at the door', seen.has(LAB, (7, 9), _3=(7, 8)), where(e))
    check('research center: he goes to the computer, comes back, and returns to it', seen.has(LAB, (7, 9), _3=(7, 7))
          and seen.at and seen.at[-1][2] >= {(3, 7, 7)}, seen.at[-1:])
    check('research center: the Unown Dex is handed over, the player is free', flag(e, 'FLAG_ENGINE_UNOWN_DEX') and
          not busy(e) and var(e, 'VAR_SCENE_RUINS_OF_ALPH_RESEARCH_CENTER') == 0, texts[-1:])
    usual(e, LAB, (5, 8))


def academy(e):
    run(e, '\tclearflag FLAG_EARLS_ACADEMY_EARL\n')
    enter(e, SCHOOL)
    check('academy: in by the door, onto the mat', where(e)[0] == SCHOOL and where(e)[1] in ((5, 10), (6, 10)) and
          not busy(e), where(e))
    usual(e, SCHOOL, (9, 4))


def trainer_house(e):
    run(e, '\tclearflag FLAG_ENGINE_FOUGHT_IN_TRAINER_HALL_TODAY\n')
    stairs = MAPS[HOUSE]['warp_events'][0]
    up = MAPS[stairs['dest_map']]['warp_events'][int(stairs['dest_warp_id'])]
    warp(e, HOUSE, 3, 2)
    e.f(40)
    e.shot(os.path.join(SHOTS, 'TrainerHouseB1F.png'))
    # declined, from the left square
    e.f(16, 'LEFT')
    texts, seen = scene(e, [False])
    check('Trainer House: asked on the square left of the stairs; declined: back on their foot, free',
          seen.has(HOUSE, (2, 2)) and where(e) == (HOUSE, (3, 2)) and not busy(e) and len(texts) >= 2,
          (where(e), texts[-1:]))
    # accepted, from the square below
    e.f(16, 'DOWN')
    texts, seen = scene(e, [True])
    check('Trainer House: asked on the square below the stairs; accepted: onto the carpet, facing the opponent',
          seen.has(HOUSE, (3, 3)) and seen.has(HOUSE, (4, 5), _2=(7, 5)), where(e))
    check('Trainer House: the battle is won, the player walks back to the stairs\' foot, free',
          '<BATTLE outcome=1>' in texts and where(e) == (HOUSE, (3, 2)) and not busy(e) and
          flag(e, 'FLAG_ENGINE_FOUGHT_IN_TRAINER_HALL_TODAY'), (where(e), [t for t in texts if 'BATTLE' in t]))
    e.f(16, 'DOWN')
    texts, seen = scene(e)
    check('Trainer House: a second battle the same day is refused: back on the stairs\' foot', seen.has(HOUSE, (3, 3)) and
          where(e) == (HOUSE, (3, 2)) and not busy(e) and bool(texts), (where(e), texts[-1:]))
    # (as in Crystal, nobody gets past the receptionist without a battle: she is the one to talk to)
    face(e, 'RIGHT')
    texts = talk(e)
    check('Trainer House: talk to the receptionist beside the stairs', bool(texts) and not busy(e), texts[:1])
    ok = EG.save_and_continue(e)
    check('Trainer House: save + continue inside', ok and where(e) == (HOUSE, (3, 2)), where(e))
    push(e, 'UP')
    check('Trainer House: the stairs lead up to the first floor', map_name(e) == stairs['dest_map'], where(e))
    for d in ('UP', 'RIGHT', 'LEFT', 'DOWN'):       # and back down
        if map_name(e) != HOUSE:
            warp(e, stairs['dest_map'], up['x'] - (d == 'RIGHT') + (d == 'LEFT'), up['y'] - (d == 'DOWN') + (d == 'UP'))
            e.f(30)
            push(e, d)
    check('Trainer House: down the first floor\'s stairs: onto their foot', where(e) == (HOUSE, (3, 2)) and not busy(e),
          where(e))


def underground_path(e):
    top, bottom = MAPS[TUNNEL]['warp_events']
    run(e, ''.join('\tclearflag %s\n' % b['flag'] for b in MAPS[TUNNEL]['bg_events']))
    warp(e, TUNNEL, 3, 6)
    e.f(40)
    e.shot(os.path.join(SHOTS, 'UndergroundPath.png'))
    for b in MAPS[TUNNEL]['bg_events']:
        had = has_item(e, b['item'])
        goto(e, b['x'], b['y'] + 1)
        face(e, 'UP')
        texts = talk(e)
        check('Underground Path: the hidden %s at (%d,%d)' % (b['item'], b['x'], b['y']),
              has_item(e, b['item']) and not had and flag(e, b['flag']) and not busy(e), texts[-1:])
    for w, side, d, back in ((top, (3, 3), 'RIGHT', 'top'), (bottom, (4, 25), 'LEFT', 'bottom')):
        goto(e, *side)
        push(e, d)
        check('Underground Path: the %s stairs lead out to %s' % (back, w['dest_map']), map_name(e) == w['dest_map'],
              where(e))
        there = MAPS[w['dest_map']]['warp_events'][int(w['dest_warp_id'])]
        for d2 in ('RIGHT', 'LEFT', 'DOWN', 'UP'):
            if map_name(e) == TUNNEL:
                break
            warp(e, w['dest_map'], there['x'] - (d2 == 'RIGHT') + (d2 == 'LEFT'),
                 there['y'] - (d2 == 'DOWN') + (d2 == 'UP'))
            e.f(30)
            push(e, d2)
        wait_idle(e)
        e.f(30)
        check('Underground Path: back down them: beside the %s stairs, free' % back, map_name(e) == TUNNEL and
              abs(pos(e)[0] - w['x']) + abs(pos(e)[1] - w['y']) <= 1 and not busy(e), where(e))
    goto(e, 5, 14)
    ok = EG.save_and_continue(e)
    check('Underground Path: save + continue inside', ok and where(e) == (TUNNEL, (5, 14)), where(e))


def silph_co(e):
    enter(e, SILPH)
    check('Silph Co.: in by the door, onto the mat', where(e) == (SILPH, (8, 20)) and not busy(e), where(e))
    for (x, y), what in (((31, 3), 'the stairs up'), ((22, 4), 'the elevator')):
        goto(e, x, y)
        push(e, 'UP')
        check('Silph Co.: %s: shut' % what, where(e) == (SILPH, (x, y)), where(e))
    goto(e, 30, 3)
    push(e, 'UP')
    check('Silph Co.: the guard stands in the way to the stairs', where(e) == (SILPH, (30, 3)), where(e))
    usual(e, SILPH, (12, 18))


def power_plant(e):
    for n, x in enumerate((7, 8)):
        run(e, '\tsetvar VAR_SCENE_POWER_PLANT, SCENE_POWERPLANT_GUARD_GETS_PHONE_CALL\n')
        enter(e, PLANT)
        if n == 0:
            check('Power Plant: in by the door, onto the mat', where(e)[0] == PLANT and where(e)[1] in ((7, 9), (8, 9))
                  and not busy(e), where(e))
        goto(e, x, 9)
        e.f(16, 'UP')
        texts, seen = scene(e)
        check('Power Plant: the guard\'s phone call on (%d,8): he goes to the staff and back to his post' % x,
              seen.has(PLANT, (x, 8), _1=(9, 6)) and seen.at[-1][2] >= {(1, 9, 8)} and len(texts) >= 2, texts[-1:])
        check('Power Plant: after the call the player is free', where(e) == (PLANT, (x, 8)) and not busy(e) and
              var(e, 'VAR_SCENE_POWER_PLANT') == 0, where(e))
        if n == 0:
            leave(e, PLANT)
    usual(e, PLANT, (1, 8))


STEPS = [mr_pokemon, research_center, academy, trainer_house, underground_path, silph_co, power_plant]


def main():
    e = Emu(save=OUT + '/facility_save.sav')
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
