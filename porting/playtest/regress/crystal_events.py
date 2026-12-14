"""Crystal's smaller events, played in game: the three trainers whose script
follows their battle at once (Slowpoke Well's boss Grunt, Sages Gaku and
Masa), Earl's blackboard, the starters' pictures in Elm's lab, Bill's phone
number, Elm's and Mom's special phone calls, the radios on shelves, Cianwood's
photographer and seer, the Trainer House battle and the Celebi of the Ilex
Forest shrine (with the GS Ball's way through Kurt's house), the GS Ball handed
over in Goldenrod's Pokemon Center after the Hall of Fame, plus a save and
Continue with a call still due.
Exit status 1 on any failure. Scenes can be named on the command line.

    python3 porting/playtest/regress/crystal_events.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/crystal_events.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp  # noqa: E402
from kanto import (const, objects, base, pos, map_name, goto, face, talk, talk_to, wait_idle, busy,  # noqa: E402
                   flag, has_item, script, tasks, multichoice_open, walk, yesno_open)
from battle import run_battle  # noqa: E402
from guide_events import said, party, species, keep, swap, clock  # noqa: E402

EMU = os.environ.get('EMU_HOST', 'h')
SHOTS = os.path.join(OUT, 'regress', 'mgba' if EMU == 'h' else 'vbam', 'crystal_events')
os.makedirs(SHOTS, exist_ok=True)
fails = []


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got != '' else ''), flush=True)
    if not ok:
        fails.append(what)


def flat(t):
    return t.replace('\\n', ' ').replace('\\l', ' ').replace('\\p', ' ')


def after_battle(texts):
    """What was said after the battle, in the same conversation."""
    i = max((n for n, t in enumerate(texts) if '<BATTLE' in t), default=None)
    return None if i is None else [flat(t) for t in texts[i + 1:]]


def shown(e):
    return flat(decode(e.r(e.sym['gStringVar4'], 400)))


def task_on(e, name):
    return (e.sym[name] & ~1) in tasks(e)


def grid_open(e):
    return task_on(e, 'Task_HandleMultichoiceGridInput')


def music(e):
    return e.r16(e.sym['sCurrentMapMusic'])


def grunt(e):
    script(e, '\tclearflag FLAG_SLOWPOKE_WELL_ROCKETS\n\tclearflag FLAG_CLEARED_SLOWPOKE_WELL\n'
              '\tcleartrainerflag TRAINER_ROCKET_SLOWPOKE_WELL_BOSS\n\tsetflag FLAG_SLOWPOKE_WELL_KURT\n')
    warp(e, 'MAP_SLOWPOKE_WELL_B1F', 5, 5)
    walk(e, 'UP')
    walk(e, 'UP')          # into his sight
    e.f(20)
    t = talk(e, press=not busy(e))
    rest = after_battle(t)
    check('Slowpoke Well: the boss Grunt battles', rest is not None, t[:1])
    check('his script follows the battle at once: the Rockets leave, Kurt takes you home',
          flag(e, 'FLAG_CLEARED_SLOWPOKE_WELL') and map_name(e) == 'MAP_AZALEA_TOWN_KURTS_HOUSE'
          and flag(e, 'FLAG_SLOWPOKE_WELL_ROCKETS') is not None and not busy(e), (map_name(e), pos(e), rest))


def sages(e):
    script(e, '\tsetflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_1\n\tclearflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_2\n'
              '\tcleartrainerflag TRAINER_SAGE_GAKU\n\tcleartrainerflag TRAINER_SAGE_MASA\n'
              '\tsettrainerflag TRAINER_SAGE_KOJI\n\tsetflag FLAG_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER\n\tclearflag FLAG_FOUGHT_SUICUNE\n\tsetvar VAR_SCENE_WISE_TRIOS_ROOM, SCENE_WISETRIOSROOM_NOOP\n')
    warp(e, 'MAP_WISE_TRIOS_ROOM', 12, 6)
    for lid, name in ((4, 'Gaku'), (5, 'Masa')):
        t = talk_to(e, lid)
        rest = after_battle(t)
        check('Sage %s battles, then speaks his after-battle line at once' % name,
              bool(rest) and not busy(e), (t[:1], rest))
        t = talk_to(e, lid)
        check('talked to again he repeats it without a battle',
              after_battle(t) is None and bool(t) and flat(t[-1]) == rest[-1] if rest else False, t[-1:])


def wait_grid(e, maxf=600, press=False):
    for i in range(maxf // 4):
        if grid_open(e):
            e.f(10)
            return True
        e.f(4, 'A') if press and i % 6 == 0 else e.f(4)
    return False


def blackboard(e):
    warp(e, 'MAP_VIOLET_CITY_EARLS_ACADEMY', 5, 8)
    goto(e, 4, 3)
    face(e, 'UP')
    e.w8(e.sym['gStringVar4'], 0xFF)
    e.press('A', 2, 10)
    check('Earl\'s blackboard opens its menu', wait_grid(e), shown(e))
    e.shot(SHOTS + '/blackboard.png')
    for n, word in ((0, 'poison'), (1, 'paralysis'), (2, 'sleep'), (3, 'burn'), (4, 'frozen')):
        e.w8(e.sym['sMenu'] + 2, n)
        e.press('A', 2, 40)
        text = shown(e)
        back = wait_grid(e, press=True)
        check('blackboard entry %d explains %s, then the menu is back' % (n + 1, word), back and word in text.lower(), text[:60])
    e.w8(e.sym['sMenu'] + 2, 5)
    e.press('A', 2, 40)
    check('QUIT closes the blackboard', not busy(e))
    e.press('A', 2, 10)
    wait_grid(e)
    e.press('B', 2, 40)
    check('B closes it too', not busy(e))


def starters(e):
    script(e, '\tclearflag FLAG_GOT_A_POKEMON_FROM_ELM\n\tclearflag FLAG_CYNDAQUIL_POKEBALL_IN_ELMS_LAB\n'
              '\tclearflag FLAG_TOTODILE_POKEBALL_IN_ELMS_LAB\n\tclearflag FLAG_CHIKORITA_POKEBALL_IN_ELMS_LAB\n'
              '\tsetvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_NOOP\n')
    warp(e, 'MAP_NEW_BARK_TOWN_PROFESSOR_ELMS_LAB', 6, 8)
    for x, name in ((8, 'Cyndaquil'), (9, 'Totodile'), (10, 'Chikorita')):
        goto(e, x, 5)
        face(e, 'UP')
        e.press('A', 2, 90)
        on = task_on(e, 'Task_PokemonPicWindow')
        e.shot(SHOTS + '/starter_%s.png' % name.lower())
        t = talk(e, press=False, answers=[False])
        check('Elm\'s lab: %s\'s picture is shown with its ball, and put away' % name,
              on and not task_on(e, 'Task_PokemonPicWindow') and said(t, name.upper()) and not busy(e), (on, t[:1]))


def bill(e):
    script(e, '\tclearflag FLAG_PHONE_CARD_BILL\n')
    warp(e, 'MAP_GOLDENROD_CITY_BILLS_FAMILYS_HOUSE', 3, 6)
    t = []
    for _ in range(8):      # (she walks about: she can step away as the player turns to her)
        t = talk_to(e, 3, answers=[False])
        if t:
            break
        e.f(30)
    check('Bill\'s sister offers his number; refused', not flag(e, 'FLAG_PHONE_CARD_BILL') and len(t) >= 2, t[-1:])
    t = talk_to(e, 3, answers=[True])
    script(e, '\tsetvar VAR_0x8008, PHONE_CONTACT_BILL\n\tsetvar VAR_RESULT, TRUE\n'
              '\tspecialvar VAR_0x8009, Crystal_RegisterCellNum\n\tend\n', frames=6)
    check('accepted: Bill\'s number is on the phone', flag(e, 'FLAG_PHONE_CARD_BILL') and said(t, 'BILL')
          and e.r16(e.sym['gSpecialVar_0x8009']) == 0, t[-2:])
    n = len(t)
    t = talk_to(e, 3)
    check('after that she only talks about his PC', 0 < len(t) < n, t)


def call(e, answers=()):
    """Take the phone call that is due: its lines, the first included (the
    engine starts a special call the moment the player stands free)."""
    for _ in range(60):
        if busy(e):
            break
        e.f(4)
    else:
        return []
    e.f(120)        # the ring, then the first line
    first = decode(e.r(e.sym['gStringVar4'], 400))
    return [first] + talk(e, press=False, answers=answers)


def calls(e):
    script(e, '\tsetflag FLAG_PHONE_CARD_ELM\n\tsetflag FLAG_PHONE_CARD_MOM\n'
              '\tsetflag FLAG_TALKED_TO_MOM_AFTER_MYSTERY_EGG_QUEST\n')
    warp(e, 'MAP_ROUTE31', 20, 10)
    check('nothing is due yet', not busy(e))
    script(e, '\tsetflag FLAG_FORCED_CALL_ELM_MASTER_BALL\n')
    t = call(e)
    check('Elm\'s call after the Dragon Shrine', not flag(e, 'FLAG_FORCED_CALL_ELM_MASTER_BALL') and said(t, 'something here')
          and not busy(e), t[-1:])
    script(e, '\tsetflag FLAG_FORCED_CALL_ELM_ROCKETS\n')
    t = call(e)
    check('Elm\'s call about the radio broadcasts', not flag(e, 'FLAG_FORCED_CALL_ELM_ROCKETS')
          and said(t, 'TEAM ROCKET') and not busy(e), t[-1:])
    script(e, '\tclearflag FLAG_TALKED_TO_MOM_AFTER_MYSTERY_EGG_QUEST\n\tclearflag FLAG_SYS_MOM_BANKING_ENABLED\n')
    warp(e, 'MAP_VIOLET_CITY', 20, 20)
    warp(e, 'MAP_ROUTE31', 20, 10)      # the route's callback makes her call due
    t = call(e, answers=[True])
    check('Mom\'s worried call: she starts saving your money',
          not flag(e, 'FLAG_FORCED_CALL_MOM_WORRIED') and flag(e, 'FLAG_TALKED_TO_MOM_AFTER_MYSTERY_EGG_QUEST')
          and flag(e, 'FLAG_SYS_MOM_BANKING_ENABLED') and said(t, 'long trip') and not busy(e), t[:1])
    warp(e, 'MAP_VIOLET_CITY', 20, 20)
    warp(e, 'MAP_ROUTE31', 20, 10)
    check('she does not call twice', not flag(e, 'FLAG_FORCED_CALL_MOM_WORRIED'))
    # the seventh badge's std script makes the Rocket call due
    script(e, '\tcall Crystal_Std_RadioTowerRocketsScript_Call\n'
              '\tclearflag FLAG_ENGINE_ROCKETS_IN_RADIO_TOWER\n\tclearflag FLAG_GOLDENROD_CITY_CIVILIANS\n'
              '\tclearflag FLAG_RADIO_TOWER_BLACKBELT_BLOCKS_STAIRS\n\tsetflag FLAG_RADIO_TOWER_ROCKET_TAKEOVER\n'
              '\tclearflag FLAG_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_EAST\n', frames=4)
    t = call(e)
    check('the seventh badge makes Elm\'s Rocket call due', said(t, 'TEAM ROCKET') and not busy(e), t[:1])


def saved_call(e):
    import endgame as EG
    script(e, '\tsetflag FLAG_PHONE_CARD_ELM\n')
    warp(e, 'MAP_POKE_SEERS_HOUSE', 3, 6)
    script(e, '\tsetflag FLAG_FORCED_CALL_ELM_MASTER_BALL\n')
    EG.save_and_continue(e)
    check('a call due is kept by save and Continue, indoors', flag(e, 'FLAG_FORCED_CALL_ELM_MASTER_BALL')
          and map_name(e) == 'MAP_POKE_SEERS_HOUSE', (map_name(e), pos(e)))
    for _ in range(4):
        walk(e, 'LEFT'); e.f(30); walk(e, 'RIGHT'); e.f(30)
    check('Elm does not call indoors', flag(e, 'FLAG_FORCED_CALL_ELM_MASTER_BALL') and not busy(e))
    goto(e, 2, 7)
    walk(e, 'DOWN')
    t = call(e)
    check('he calls once outside', map_name(e) == 'MAP_CIANWOOD_CITY' and not flag(e, 'FLAG_FORCED_CALL_ELM_MASTER_BALL')
          and bool(t) and not busy(e), (map_name(e), t[-1:]))


def radios(e):
    warp(e, 'MAP_GOLDENROD_CITY_BILLS_FAMILYS_HOUSE', 3, 6)
    e.f(60)
    before = music(e)
    goto(e, 7, 2)
    face(e, 'UP')
    e.press('A', 2, 30)
    name = shown(e)
    e.f(260)
    on = task_on(e, 'Task_PlayRadioShow')
    e.shot(SHOTS + '/radio.png')
    check('a shelf radio plays the Lucky Channel', on and 'Lucky' in name and busy(e), name)
    e.press('B', 2, 60)
    check('B turns it off and the map\'s music comes back',
          not busy(e) and not task_on(e, 'Task_PlayRadioShow') and music(e) == before, (before, music(e)))
    script(e, '\tsetflag FLAG_GOT_A_POKEMON_FROM_ELM\n')
    warp(e, 'MAP_NEW_BARK_TOWN_NEIGHBORS_HOUSE', 3, 6)
    e.f(60)
    before = music(e)
    goto(e, 7, 2)
    face(e, 'UP')
    e.press('A', 2, 30)
    name = shown(e)
    e.f(200)
    check('the neighbours\' radio plays the Pokémon channel', task_on(e, 'Task_PlayRadioShow') and bool(name.strip()), name)
    e.press('A', 2, 60)
    check('A turns it off', not busy(e) and music(e) == before, (before, music(e)))


def photo(e):
    warp(e, 'MAP_CIANWOOD_PHOTO_STUDIO', 3, 6)
    t = talk_to(e, 1, answers=[False])
    check('Photo Studio: refusing the photo', len(t) == 2 and not busy(e), t)
    goto(e, 2, 4)
    face(e, 'UP')
    e.w8(e.sym['gStringVar4'], 0xFF)
    for _ in range(6):
        e.press('A', 2, 30)
        if busy(e):
            break
    seen, pic = [], False
    for i in range(900):
        if yesno_open(e):
            e.f(10)
            e.press('A', 2, 10)
        s = shown(e)
        if s.strip() and (not seen or seen[-1] != s):
            seen.append(s)
        if task_on(e, 'Task_PokemonPicWindow') and not pic:
            e.f(40)
            pic = True
            e.shot(SHOTS + '/photo.png')
        if not busy(e) and i > 60:
            break
        e.f(4, 'A') if i % 4 == 0 else e.f(4)
    check('Photo Studio: pick a Pokémon, the camera flashes, its picture is shown',
          pic and any('Hold' in s for s in seen) and any('Presto' in s for s in seen) and not busy(e)
          and not task_on(e, 'Task_PokemonPicWindow'), seen)
    keep(e, 3)
    script(e, '\tgiveegg SPECIES_TOGEPI\n')
    swap(e, 0, 3)
    t = talk_to(e, 1, answers=[True])
    check('an Egg is turned away', said(t, 'EGG') and not said(t, 'Presto') and not busy(e), t[-1:])


def seer(e):
    keep(e, 3)
    warp(e, 'MAP_ROUTE34', 10, 20)
    check('clock: night', clock(e, [0, 1, 2, 3, 4, 5, 6], 'TIME_NIGHT'))
    script(e, '\tgivemon SPECIES_PIDGEY, 12, ITEM_NONE\n')
    warp(e, 'MAP_POKE_SEERS_HOUSE', 3, 6)
    swap(e, 0, 3)
    t = [flat(x) for x in talk_to(e, 1)]
    check('the seer tells where a Pokémon was met', any('PIDGEY' in x and 'ROUTE 34' in x for x in t), t[1:2])
    check('and when, and at what level', any('Night' in x and 'level was 12' in x for x in t), t[2:3])
    check('and that it needs more care (no levels gained)', 'more care' in t[-1] and not busy(e), t[-1:])
    lv = e.sym['gPlayerParty'] + 84
    for level, word in ((30, 'more confident'), (60, 'much strength'), (100, 'mighty'), (112, 'dedication')):
        e.w8(lv, level)
        t = [flat(x) for x in talk_to(e, 1)]
        check('%d levels gained: "%s"' % (level - 12, word), word in t[-1] or word in ' '.join(t[-2:]), t[-1:])
    e.w8(lv, 12)
    # an old save's Pokémon has no time of day on record
    box = e.sym['gPlayerParty'] + 19
    e.w8(box, e.r8(box) & 0x3F)
    t = [flat(x) for x in talk_to(e, 1)]
    check('a Pokémon from before this update: the time is Unknown', any('Unknown' in x and 'level was 12' in x for x in t), t[2:3])
    script(e, '\tgiveegg SPECIES_TOGEPI\n')
    swap(e, 0, 4)
    t = talk_to(e, 1)
    check('an Egg: "you can\'t say you\'ve met it yet"', said(t, 'EGG') and not said(t, 'Incidentally') and not busy(e), t[-1:])


def trainer_house(e):
    script(e, '\tclearflag FLAG_ENGINE_FOUGHT_IN_TRAINER_HALL_TODAY\n')
    warp(e, 'MAP_TRAINER_HOUSE_B1F', 3, 1)
    e.f(30)
    foes = []
    for d in ('DOWN', 'DOWN'):
        if busy(e):
            break
        walk(e, d)
        e.f(20)
    t = talk(e, press=False, answers=[True], battle_log=foes.append)
    mons = [x for x in foes if 'ENEMY' in x]
    check('Trainer House: the receptionist sets up the battle with Cal',
          said(t, 'CAL') and after_battle(t) is not None and flag(e, 'FLAG_ENGINE_FOUGHT_IN_TRAINER_HALL_TODAY')
          and not busy(e), t[1:2])
    want = ['MEGANIUM L50', 'TYPHLOSION L50', 'FERALIGATR L50']
    check('Cal\'s party is Crystal\'s', len(mons) == 3 and all(any(w in m for m in mons) for w in want), mons)
    check('the player walks back to the stairs', pos(e) in ((3, 2), (2, 2), (3, 3)), pos(e))
    walk(e, 'LEFT')        # onto the other square beside the stairs' foot
    e.f(20)
    t = talk(e, press=False) if busy(e) else []
    check('a second battle the same day is refused', after_battle(t) is None and bool(t) and not busy(e), t[-1:])


def shrine(e, caught):
    """Use the GS Ball at the shrine; the wild Celebi is knocked out by the
    test's battle player, so `caught` writes the outcome a caught one leaves."""
    warp(e, 'MAP_ILEX_FOREST', 8, 25)
    # Every square of the forest floor has wild Pokemon: without a Repel the
    # two steps to the shrine now and then start a battle and nothing follows.
    script(e, '\tsetvar VAR_REPEL_STEP_COUNT, 250\n')
    goto(e, 8, 23)
    face(e, 'UP')
    e.w8(e.sym['gStringVar4'], 0xFF)
    for _ in range(6):                 # (an A just after the warp's fade can be missed)
        e.press('A', 2, 30)
        if busy(e):
            break
    seen, celebi, foes, fought = [], False, [], False
    for i in range(1500):
        if yesno_open(e):
            e.f(10)
            e.press('A', 2, 10)
        s = shown(e)
        if s.strip() and (not seen or seen[-1] != s):
            seen.append(s)
        if task_on(e, 'Task_CelebiShrineEvent') and not celebi:
            celebi = True
            for n in range(4):
                e.f(75)
                e.shot(SHOTS + '/celebi_%d.png' % n)
        if e.cb2() != e.sym['CB2_Overworld'] and e.r32('gBattleTypeFlags') is not None and not fought and celebi \
                and not task_on(e, 'Task_CelebiShrineEvent'):
            out = run_battle(e, log=foes.append)
            fought = True
            if caught:
                e.w8('gBattleOutcome', 7)      # B_OUTCOME_CAUGHT
            continue
        if not busy(e) and i > 60:
            break
        e.f(4, 'A') if i % 4 == 0 else e.f(4)
    return seen, celebi, [x for x in foes if 'ENEMY' in x]


def celebi(e):
    K = 'MAP_AZALEA_TOWN_KURTS_HOUSE'
    script(e, '\tsetflag FLAG_CLEARED_SLOWPOKE_WELL\n\tsetflag FLAG_CAN_GIVE_GS_BALL_TO_KURT\n\tadditem ITEM_GS_BALL\n'
              '\tclearflag FLAG_GAVE_GS_BALL_TO_KURT\n\tclearflag FLAG_FOREST_IS_RESTLESS\n'
              '\tclearflag FLAG_ENGINE_KURT_MAKING_BALLS\n\tsetflag FLAG_AZALEA_TOWN_KURT\n\tsetflag FLAG_ILEX_FOREST_KURT\n'
              '\tsetvar VAR_REPEL_STEP_COUNT, 250\n')
    warp(e, 'MAP_ILEX_FOREST', 8, 25)
    goto(e, 8, 23)
    face(e, 'UP')
    t = talk(e)
    check('before Kurt has looked at the GS Ball the shrine is only a shrine', has_item(e, 'ITEM_GS_BALL') and len(t) == 1, t)
    warp(e, K, 7, 6)
    t = talk_to(e, 1)
    check('Kurt takes the GS Ball to look at', flag(e, 'FLAG_GAVE_GS_BALL_TO_KURT') and not has_item(e, 'ITEM_GS_BALL'), t[-1:])
    warp(e, K, 7, 6)
    kurt = next(o[0] for o in objects(e) if o[0] in (1, 4))
    t = talk_to(e, kurt)
    check('the same day he is still checking it', not flag(e, 'FLAG_FOREST_IS_RESTLESS'), t[-1:])
    script(e, '\tclearflag FLAG_ENGINE_KURT_MAKING_BALLS\n')        # the next day
    warp(e, K, 7, 6)
    kurt = next(o[0] for o in objects(e) if o[0] in (1, 4))
    t = talk_to(e, kurt)
    check('a day later the ball shakes and Kurt runs out', flag(e, 'FLAG_FOREST_IS_RESTLESS')
          and not any(o[0] == kurt for o in objects(e)) and not busy(e), t[-1:])
    goto(e, 7, 7)
    walk(e, 'DOWN')
    e.f(60)
    t = talk(e, press=False) if busy(e) else []
    check('outside he hands the GS Ball back', map_name(e) == 'MAP_AZALEA_TOWN' and has_item(e, 'ITEM_GS_BALL')
          and flag(e, 'FLAG_ENGINE_FOREST_IS_RESTLESS'), (map_name(e), t[-1:]))
    import endgame as EG
    EG.save_and_continue(e)
    check('save and Continue keep the GS Ball and the restless forest', has_item(e, 'ITEM_GS_BALL')
          and flag(e, 'FLAG_FOREST_IS_RESTLESS') and flag(e, 'FLAG_ENGINE_FOREST_IS_RESTLESS'))
    seen, came, foes = shrine(e, caught=False)
    check('the shrine takes the GS Ball and Celebi floats down', came and not has_item(e, 'ITEM_GS_BALL'), seen)
    check('a wild Celebi at level 30 attacks', len(foes) == 1 and 'CELEBI L30' in foes[0], foes)
    check('not caught: nothing more happens, the forest is calm again', not busy(e) and not flag(e, 'FLAG_FOREST_IS_RESTLESS')
          and not flag(e, 'FLAG_ENGINE_FOREST_IS_RESTLESS') and not any('SHRINE were real' in x for x in seen), seen[-1:])
    goto(e, 8, 23)
    face(e, 'UP')
    t = talk(e)
    check('the shrine is only a shrine again', len(t) == 1 and not busy(e), t)
    # once more, as it was when Kurt handed the ball back
    script(e, '\tadditem ITEM_GS_BALL\n\tsetflag FLAG_FOREST_IS_RESTLESS\n\tsetflag FLAG_ENGINE_FOREST_IS_RESTLESS\n'
              '\tclearflag FLAG_AZALEA_TOWN_KURT\n\tsetflag FLAG_ILEX_FOREST_KURT\n\tclearflag FLAG_ILEX_FOREST_LASS\n')
    seen, came, foes = shrine(e, caught=True)
    check('caught: Kurt comes to see it', came and any('SHRINE were real' in x for x in seen) and not busy(e)
          and not any(o[0] == 6 for o in objects(e)), seen[-1:])
    script(e, '\tspecialvar VAR_RESULT, Crystal_CheckCaughtCelebi\n\tend\n', frames=6)
    check('CheckCaughtCelebi reads the battle\'s outcome', e.r16(e.sym['gSpecialVar_Result']) == 1)


def enter_goldenrod_center(e):
    """Walk in by the door from Goldenrod City; returns what was said on the way in."""
    warp(e, 'MAP_GOLDENROD_CITY', 16, 28)
    walk(e, 'UP', stop_on_script=False)
    for _ in range(150):
        e.f(4)
        if map_name(e) == 'MAP_GOLDENROD_CITY_POKEMON_CENTER_1F' and e.cb2() == e.sym['CB2_Overworld']:
            break
    e.f(40)
    return talk(e, press=False) if busy(e) else []


def gs_ball(e):
    """The GS Ball is handed over in Goldenrod's Pokemon Center once the Hall
    of Fame has been entered (Japan's mobile event, as the 3DS release ran it)."""
    C = 'MAP_GOLDENROD_CITY_POKEMON_CENTER_1F'
    GOT, KURT = 'FLAG_GOT_GS_BALL_FROM_GOLDENROD_POKEMON_CENTER', 'FLAG_CAN_GIVE_GS_BALL_TO_KURT'
    script(e, '\tclearflag FLAG_BEAT_ELITE_FOUR\n\tclearflag %s\n\tclearflag %s\n' % (GOT, KURT))
    t = enter_goldenrod_center(e)
    check('before the Hall of Fame nobody stops the player at the door', map_name(e) == C and pos(e)[1] == 8
          and not t and not has_item(e, 'ITEM_GS_BALL') and not flag(e, GOT), (map_name(e), pos(e), t))
    goto(e, 7, 6)
    goto(e, 8, 7)
    walk(e, 'DOWN', stop_on_script=False)
    e.f(30)
    check('nor on stepping onto the doorway squares', not busy(e) and not has_item(e, 'ITEM_GS_BALL'), pos(e))
    script(e, '\tsetflag FLAG_BEAT_ELITE_FOUR\n')
    t = enter_goldenrod_center(e)
    check('after the Hall of Fame the receptionist comes over as the player walks in',
          map_name(e) == C and any('GS BALL' in flat(x) for x in t), t)
    check('she hands over the GS Ball, and Kurt will look at it', has_item(e, 'ITEM_GS_BALL') and flag(e, GOT)
          and flag(e, KURT) and not busy(e), t[-1:])
    check('she is gone again', 2 not in [o[0] for o in objects(e)], objects(e))
    import endgame as EG
    EG.save_and_continue(e)
    check('save and Continue keep the GS Ball', map_name(e) == C and has_item(e, 'ITEM_GS_BALL') and flag(e, GOT)
          and flag(e, KURT) and not busy(e), (map_name(e), pos(e)))
    goto(e, 7, 6)
    goto(e, 7, 7)
    walk(e, 'DOWN', stop_on_script=False)
    e.f(30)
    check('the doorway squares do nothing more', not busy(e), pos(e))
    t = enter_goldenrod_center(e)
    check('and she does not come twice', not t and not busy(e), t)
    # the other way to meet her: the flag is set while the player is upstairs or already inside
    script(e, '\tclearflag %s\n\tclearflag %s\n\tremoveitem ITEM_GS_BALL\n' % (GOT, KURT))
    goto(e, 8, 6)
    goto(e, 8, 7)
    walk(e, 'DOWN', stop_on_script=False)
    e.f(30)
    t = talk(e, press=False) if busy(e) else []
    check('stepping onto the right doorway square starts it too', has_item(e, 'ITEM_GS_BALL') and flag(e, GOT)
          and any('GS BALL' in flat(x) for x in t) and not busy(e), t)
    # an old save made inside the Center after the League: walking around does not lock the game
    goto(e, 7, 5)
    check('the player walks freely afterwards', pos(e) == (7, 5) and not busy(e), pos(e))


SCENES = [grunt, sages, blackboard, starters, bill, calls, saved_call, radios, photo, seer, trainer_house, celebi, gs_ball]


def main():
    which = sys.argv[1:]
    e = Emu(save=OUT + '/crystal_events_%s.sav' % EMU)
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
