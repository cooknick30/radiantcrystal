"""Events a Crystal guide relies on, played in game: the Goldenrod Underground
switch doors (and save + Continue behind them), Shuckie, the Magikarp
measurer, the Move Deleter, Mom's bank, the Dept. Store's happiness TM, Kenya
the Spearow and its mail, the catching tutorial, the haircut brothers, the
Monday bargain shop, the rooftop sale, a phone trainer's gift and the Dragon
Shrine's Dratini.
Exit status 1 on any failure. Scenes can be named on the command line.

    python3 porting/playtest/regress/guide_events.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/guide_events.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (const, objects, base, pos, map_name, goto, face, talk, talk_to, wait_idle, busy,  # noqa: E402
                   flag, has_item, script)
import endgame as EG  # noqa: E402

fails = []


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got != '' else ''), flush=True)
    if not ok:
        fails.append(what)


def said(texts, part):
    return any(part in t.replace('\\n', ' ').replace('\\l', ' ').replace('\\p', ' ') for t in texts)


def party(e):
    p = e.sym['gPlayerParty']
    return [decode_mon(e.r(p + 100 * i, 100)) for i in range(e.r8(e.sym['gPlayerPartyCount']))]


def species(e):
    return [m['species'] for m in party(e)]


def keep(e, n):
    """Cut the party down to its first n."""
    p = e.sym['gPlayerParty']
    for i in range(100 * n, 600):
        e.w8(p + i, 0)
    e.w8(e.sym['gPlayerPartyCount'], n)


def swap(e, a, b):
    p = e.sym['gPlayerParty']
    A, B = e.r(p + 100 * a, 100), e.r(p + 100 * b, 100)
    for i in range(100):
        e.w8(p + 100 * a + i, B[i])
        e.w8(p + 100 * b + i, A[i])


def clock(e, days, tod=None):
    """Make today one of `days` (0 Sunday .. 6 Saturday), and the time of day
    `tod` (a TIME_ constant's name), by the save's own clock offset, which no
    emulator's clock has a say in."""
    off = e.r32(e.sym['gSaveBlock2Ptr']) + 0x98      # localTimeOffset: days, hours, minutes, seconds, dayOfWeek
    def ask(special):
        script(e, '\tspecialvar VAR_RESULT, %s\n\tend\n' % special, frames=6)
        return e.r16(e.sym['gSpecialVar_Result'])
    for h in range(24) if tod else [e.r8(off + 2)]:
        e.w8(off + 2, h)
        if tod and ask('Crystal_GetTimeOfDay') != const(tod):
            continue
        for k in range(7):
            e.w8(off + 5, k)
            if ask('Crystal_GetWeekday') in days and (not tod or ask('Crystal_GetTimeOfDay') == const(tod)):
                return True
    return False


def shop_opens(e):
    """After A on a clerk: does a shop screen come up? Leaves it again."""
    opened = False
    for _ in range(30):
        e.press('A', 2, 30)
        if e.cb2() != e.sym['CB2_Overworld']:
            opened = True
            break
    e.f(90)
    for _ in range(40):
        e.press('B', 2, 30)
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            break
    wait_idle(e)
    return opened and not busy(e)


def walkable(e):
    from enc import layout_info
    w, h, B = layout_info(e)
    return lambda x, y: B(x + 7, y + 7)[1] == 0


SWITCH_ROOM = 'MAP_GOLDENROD_UNDERGROUND_SWITCH_ROOM_ENTRANCES'


def doors(e):
    script(e, '\tsetflag FLAG_RADIO_TOWER_ROCKET_TAKEOVER\n')     # the grunts are gone
    warp(e, SWITCH_ROOM, 23, 4)
    ok = walkable(e)
    check('switch room: every door starts shut',
          not any(ok(x, y) for x, y in ((16, 6), (10, 6), (2, 6), (2, 10), (10, 10), (16, 10), (12, 8), (6, 8))))
    for n, sx in ((3, 2), (2, 10), (1, 16)):       # Crystal's order: 3, 2, 1
        goto(e, sx, 2)
        face(e, 'UP')
        t = talk(e)
        check('switch %d asks and turns on' % n, flag(e, 'FLAG_SWITCH_%d' % n) and len(t) >= 2, len(t))
    opened = [n for n in range(1, 12) if flag(e, 'FLAG_DOOR_%d_OPEN' % n)]
    ok = walkable(e)
    check('switches 3, 2, 1 on: doors moved', ok(2, 6) and ok(2, 7), opened)
    goto(e, 22, 11)
    check('walked through the doors to the warehouse stairs', pos(e) == (22, 11), pos(e))
    good = EG.save_and_continue(e)
    ok = walkable(e)
    check('save + Continue: still there, doors still open',
          good and (map_name(e), pos(e)) == (SWITCH_ROOM, (22, 11)) and ok(2, 6), (map_name(e), pos(e)))
    goto(e, 2, 2)
    face(e, 'UP')
    t = talk(e)
    ok = walkable(e)
    check('switch 3 off again: the doors move back', not flag(e, 'FLAG_SWITCH_3') and not flag(e, 'FLAG_DOOR_8_OPEN')
          and not ok(6, 8), (pos(e), t))


def shuckie(e):
    keep(e, 3)
    warp(e, 'MAP_MANIAS_HOUSE', 2, 6)
    t = talk_to(e, 1)
    mons = party(e)
    check('Mania hands over Shuckie', len(mons) == 4 and mons[3]['species'] == const('SPECIES_SHUCKLE')
          and mons[3]['level'] == 15 and mons[3]['item'] == const('ITEM_BERRY'), [(m['species'], m['level']) for m in mons])
    t = talk_to(e, 1)
    check('the same day he only asks you to look after it', said(t, 'Take good care') and len(party(e)) == 4)
    script(e, '\tclearflag FLAG_ENGINE_GOT_SHUCKIE_TODAY\n')
    t = talk_to(e, 1)                      # picks the first Pokémon: not Shuckie
    check('another Pokémon is not taken', len(party(e)) == 4, t[-1:])
    swap(e, 0, 3)
    t = talk_to(e, 1)
    check('a day later he takes Shuckie back', len(party(e)) == 3 and const('SPECIES_SHUCKLE') not in species(e), species(e))


def magikarp(e):
    keep(e, 3)
    script(e, '\tgivemon SPECIES_MAGIKARP, 20, ITEM_NONE\n')
    swap(e, 0, 3)
    warp(e, 'MAP_LAKE_OF_RAGE_MAGIKARP_HOUSE', 2, 6)
    talk_to(e, 1)
    t = talk_to(e, 1)
    check('the fishing guru measures a Magikarp (Elixer for a record)',
          said(t, 'measures') and (has_item(e, 'ITEM_ELIXER') or said(t, 'seen a bigger one')), t[-2:])


def deleter(e):
    warp(e, 'MAP_MOVE_DELETERS_HOUSE', 2, 6)
    t = talk_to(e, 1, answers=[False])
    check('the Move Deleter offers to delete a move', said(t, 'MOVE DELETER') and said(t, 'Come again'), t[:1])


def mom(e):
    script(e, '\tsetvar VAR_SCENE_PLAYERS_HOUSE_1F, 1\n\tsetflag FLAG_GAVE_MYSTERY_EGG_TO_ELM\n'
              '\tsetflag FLAG_GOT_A_POKEMON_FROM_ELM\n')
    warp(e, 'MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_1F', 6, 6)
    lid = next(o[0] for o in objects(e) if o[0] in (1, 2, 3, 4))
    t = talk_to(e, lid, choose=3)
    check('Mom opens her bank menu', said(t, 'What do you want to do?'), t[:1])


def happiness(e):
    check('clock: Sunday', clock(e, [0]))
    warp(e, 'MAP_GOLDENROD_CITY_DEPT_STORE_5F', 6, 6)      # FireRed's 5F: she is behind the counter's foot at (1,7)
    check('Sunday: the TM lady is on 5F', any(o[0] == 6 for o in objects(e)))
    goto(e, 1, 9)
    face(e, 'UP')
    t = talk(e)                            # the first Pokémon is a freshly given Mewtwo: friendship 0
    check('she gives TM21 Frustration to an unhappy Pokémon', has_item(e, 'ITEM_TM21') and not has_item(e, 'ITEM_TM27'), t[-1:])
    warp(e, 'MAP_GOLDENROD_CITY_HOUSE1', 2, 6)
    t = talk_to(e, 1)
    check('the happiness rater reads the first Pokémon', said(t, 'MEWTWO') and said(t, "doesn't seem to like you"), t[-1:])


def kenya(e):
    keep(e, 3)
    warp(e, 'MAP_ROUTE35_GOLDENROD_GATEHOUSE', 4, 2)
    goto(e, 3, 5)                          # across the counter from the guard (FireRed's gate)
    face(e, 'LEFT')
    talk(e)
    mons = party(e)
    check('the gate guard gives Kenya the Spearow with mail',
          len(mons) == 4 and mons[3]['species'] == const('SPECIES_SPEAROW') and mons[3]['item'] != 0,
          [(m['species'], m['item']) for m in mons])
    warp(e, 'MAP_ROUTE31', 17, 9)
    t = talk_to(e, 1)                      # picks the first Pokémon: no mail
    check('Route 31: another Pokémon is refused', len(party(e)) == 4 and not has_item(e, 'ITEM_TM50'), t[-1:])
    swap(e, 0, 3)
    t = talk_to(e, 1)
    check('Route 31: Kenya handed over for TM50 Nightmare', len(party(e)) == 3 and has_item(e, 'ITEM_TM50'), t[-1:])


def tutorial(e):
    script(e, '\tsetflag FLAG_GAVE_MYSTERY_EGG_TO_ELM\n\tclearflag FLAG_LEARNED_TO_CATCH_POKEMON\n')
    warp(e, 'MAP_ROUTE29', 50, 14)
    t = talk_to(e, 1)
    check('Route 29: the catching tutorial plays', any('<BATTLE' in x for x in t) and flag(e, 'FLAG_LEARNED_TO_CATCH_POKEMON')
          and not busy(e), t[-1:])


def underground(e):
    U = 'MAP_GOLDENROD_CITY_UNDERGROUND'
    check('clock: Tuesday', clock(e, [2]))
    warp(e, U, 3, 3)
    warp(e, U, 6, 14)
    check('Tuesday: the older haircut brother is in', any(o[0] == 7 for o in objects(e)), objects(e))
    t = talk_to(e, 7)
    check('he cuts a Pokémon\'s hair', flag(e, 'FLAG_ENGINE_GOLDENROD_UNDERGROUND_GOT_HAIRCUT') and said(t[-1:], 'MEWTWO looks'), t[-1:])
    base(e)
    check('clock: Sunday', clock(e, [0]))
    warp(e, U, 3, 3)
    warp(e, U, 6, 15)
    check('Sunday: the younger haircut brother is in', any(o[0] == 8 for o in objects(e)), objects(e))
    t = talk_to(e, 8)
    check('he cuts a Pokémon\'s hair too', flag(e, 'FLAG_ENGINE_GOLDENROD_UNDERGROUND_GOT_HAIRCUT') and said(t[-1:], 'MEWTWO looks'), t[-1:])
    base(e)
    check('clock: Monday morning', clock(e, [1], 'TIME_MORNING'))
    warp(e, U, 3, 3)
    warp(e, U, 6, 11)
    check('Monday morning: the bargain merchant is in', any(o[0] == 6 for o in objects(e)), objects(e))
    live = {o[0]: o for o in objects(e)}
    if 6 in live:
        face(e, 'RIGHT')
        e.press('A')
        e.f(40)
        check('the bargain shop opens', shop_opens(e))


def rooftop(e):
    script(e, '\tsetflag FLAG_ENGINE_GOLDENROD_DEPT_STORE_SALE_IS_ON\n')
    R = 'MAP_GOLDENROD_CITY_DEPT_STORE_ROOFTOP'
    for _ in range(4):
        warp(e, R, 13, 6)       # FireRed's roof: the stall is on the left, its clerk faces down
        goto(e, 3, 6)
        if map_name(e) == R and pos(e) == (3, 6):
            break       # (a walk round somebody in the way can end on the stairs down to 6F)
        e.f(45)
    check('rooftop: at the sale counter', map_name(e) == R and pos(e) == (3, 6), (map_name(e), pos(e)))
    check('rooftop sale: the clerk is there', any(o[0] == 1 for o in objects(e)), objects(e))
    face(e, 'UP')
    e.press('A')
    e.f(40)
    check('the rooftop sale opens', shop_opens(e))


def phone_gift(e):
    warp(e, 'MAP_ROUTE_27', 59, 13)
    talk_to(e, 6)                           # the battle, if he has not been beaten
    if busy(e):
        talk(e, press=False)
    talk_to(e, 6, answers=[True])           # registers his number
    script(e, '\tsetflag FLAG_ENGINE_JOSE_HAS_STAR_PIECE\n')
    had = has_item(e, 'ITEM_STAR_PIECE')
    t = talk_to(e, 6)
    check('Jose hands over the Star Piece he called about',
          not had and has_item(e, 'ITEM_STAR_PIECE') and not flag(e, 'FLAG_ENGINE_JOSE_HAS_STAR_PIECE'), t[-2:])
    t = talk_to(e, 6)
    check('and only once', not has_item(e, 'ITEM_STAR_PIECE', 2), t[-1:])


def dratini(e):
    keep(e, 3)
    script(e, '\tclearflag FLAG_GOT_DRATINI\n\tclearflag FLAG_ANSWERED_DRAGON_MASTER_QUIZ_WRONG\n'
              '\tsetflag FLAG_DRAGON_SHRINE_CLAIR\n\tsetvar VAR_SCENE_DRAGON_SHRINE, SCENE_DRAGONSHRINE_NOOP\n')
    warp(e, 'MAP_DRAGON_SHRINE', 4, 8)
    script(e, '\tclearflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1\n')
    t = talk_to(e, 1)
    mons = party(e)
    want = tuple(const(m) for m in ('MOVE_WRAP', 'MOVE_THUNDER_WAVE', 'MOVE_TWISTER', 'MOVE_EXTREME_SPEED'))
    check('Dragon Shrine: Dratini knows ExtremeSpeed after a perfect quiz',
          len(mons) == 4 and mons[3]['species'] == const('SPECIES_DRATINI') and mons[3]['moves'] == want,
          mons[3]['moves'] if len(mons) == 4 else t[-1:])


SCENES = [doors, shuckie, magikarp, deleter, mom, happiness, kenya, tutorial, underground, rooftop, phone_gift, dratini]


def main():
    which = sys.argv[1:]
    e = Emu(save=OUT + '/guide_events.sav')
    for scene in SCENES:
        if which and scene.__name__ not in which:
            continue
        print('== ' + scene.__name__, flush=True)
        base(e)
        try:
            scene(e)
        except Exception as ex:            # noqa: BLE001
            check('%s ran to its end' % scene.__name__, False, repr(ex))
    print('%d failed' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
