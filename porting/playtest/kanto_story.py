"""Play the first half of Crystal's Kanto post-game headless and check each step.

    python3 porting/playtest/kanto_story.py [step ...]     # default: every step in order

Each step starts from the previous step's save state (out/story_<step>.ss) so a
single step can be rerun after a fix. Steps print the dialogue they see and fail
loudly (AssertionError) when the game does not do what Crystal does.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kanto import *

LOG = lambda s: print(s, flush=True)
STEPS = []


def step(fn):
    STEPS.append(fn)
    return fn


def state(name):
    return os.path.join(OUT, 'story_%s.ss' % name)


def check(cond, what):
    print('  [%s] %s' % ('ok' if cond else 'FAIL', what), flush=True)
    assert cond, what


@step
def ship(e):
    """Olivine -> S.S. Aqua -> Vermilion; blackoutmod on board and on arrival.
    Starts from the Johto run's post-credits save when there is one (Elm hands
    over the S.S. Ticket), otherwise from the generic base state."""
    johto = os.path.join(OUT, 'johto_hall_of_fame.ss')
    if os.path.exists(johto):
        e.ls(johto); e.f(5)
        warp(e, 'MAP_NEW_BARK_TOWN_PROFESSOR_ELMS_LAB', 5, 4)
        talk_to(e, 1, log=LOG)
        check(has_item(e, 'ITEM_S_S_TICKET'), 'Elm gave the S.S. Ticket after the Hall of Fame')
    else:
        base(e)
    warp(e, 'MAP_OLIVINE_PORT', 7, 17)
    walk(e, 'UP', 2)
    t = talk(e, press=False, log=LOG)
    check(map_name(e) == 'MAP_FAST_SHIP_1F', 'boarded the Fast Ship')
    check(last_heal(e)[0] == 'MAP_FAST_SHIP_CABINS_SW_SSW_NW', 'blackoutmod FAST_SHIP_CABINS_SW_SSW_NW')
    # The first trip's lost-granddaughter errand is Johto content: skip it.
    script(e, '\tsetflag FLAG_FAST_SHIP_FOUND_GIRL\n\tsetvar VAR_SCENE_FAST_SHIP_1F, SCENE_FASTSHIP1F_NOOP\n')
    warp(e, 'MAP_FAST_SHIP_CABINS_SW_SSW_NW', 6, 2)
    face(e, 'RIGHT')
    t = talk(e, log=LOG)
    check(flag(e, 'FLAG_FAST_SHIP_HAS_ARRIVED'), 'ship arrived after resting')
    warp(e, 'MAP_FAST_SHIP_1F', 25, 4)
    walk(e, 'UP')
    face(e, 'UP')
    t = talk(e, log=LOG)
    check(map_name(e) == 'MAP_VERMILION_PORT', 'left the ship at Vermilion Port')
    check(last_heal(e)[0] == 'MAP_VERMILION_CITY', 'blackoutmod VERMILION_CITY')


@step
def surge(e):
    warp(e, 'MAP_VERMILION_GYM', 5, 18)
    talk_to(e, 1, log=LOG)
    check(flag(e, 'FLAG_ENGINE_THUNDERBADGE') and flag(e, 'FLAG_BEAT_LTSURGE'), 'Thunder Badge')
    for i in (2, 3, 4):
        talk_to(e, i, log=LOG)
    check(all(beaten(e, t) for t in ('TRAINER_GENTLEMAN_GREGORY', 'TRAINER_GUITARIST_VINCENT', 'TRAINER_JUGGLER_HORTON')),
          'Vermilion Gym trainers beaten')


@step
def power_plant(e):
    """Manager -> Cerulean Gym grunt -> Route 24 Rocket -> Machine Part -> power restored."""
    warp(e, 'MAP_POWER_PLANT', 2, 16)
    talk_to(e, 6, log=LOG)
    check(flag(e, 'FLAG_MET_MANAGER_AT_POWER_PLANT'), 'met the manager')
    goto(e, 5, 12, log=LOG)   # the guard gets the call from Cerulean
    warp(e, 'MAP_CERULEAN_CITY', 30, 24)
    walk(e, 'UP')
    talk(e, press=False, log=LOG)
    check(flag(e, 'FLAG_MET_ROCKET_GRUNT_AT_CERULEAN_GYM') and not flag(e, 'FLAG_ROUTE_24_ROCKET'), 'grunt ran out of the gym')
    warp(e, 'MAP_ROUTE_24', 8, 10)
    talk_to(e, 1, log=LOG)
    check(beaten(e, 'TRAINER_GRUNT_M_31') and flag(e, 'FLAG_ROUTE_24_ROCKET'), 'beat the Route 24 Rocket, who left')
    warp(e, 'MAP_CERULEAN_GYM', 8, 17)
    goto(e, 4, 10, log=LOG)
    face(e, 'LEFT')
    e.f(8)
    talk(e, log=LOG)
    check(has_item(e, 'ITEM_MACHINE_PART'), 'found the Machine Part in the gym pool')
    check(flag(e, 'FLAG_FOUND_MACHINE_PART_IN_CERULEAN_GYM'), 'hidden-item flag set')
    warp(e, 'MAP_CERULEAN_GYM', 4, 10)
    face(e, 'LEFT')
    e.f(8)
    t = talk(e)
    check(not any('MACHINE PART' in x for x in t), 'the Machine Part is gone after re-entering')
    warp(e, 'MAP_POWER_PLANT', 2, 16)
    talk_to(e, 6, log=LOG)
    check(flag(e, 'FLAG_RESTORED_POWER_TO_KANTO'), 'power restored')
    check(has_item(e, 'ITEM_TM07'), 'TM07 Zap Cannon')


@step
def misty(e):
    """Misty's date on Route 25 (Cerulean Cape) sends her back to her gym."""
    warp(e, 'MAP_ROUTE_25', 40, 6)
    goto(e, 42, 6, log=LOG)
    talk(e, press=False, log=LOG)
    check(not flag(e, 'FLAG_TRAINERS_IN_CERULEAN_GYM'), 'Misty and her trainers are back in the gym')
    warp(e, 'MAP_CERULEAN_GYM', 8, 17)
    talk_to(e, 2, log=LOG)
    check(flag(e, 'FLAG_ENGINE_CASCADEBADGE') and flag(e, 'FLAG_BEAT_MISTY'), 'Cascade Badge')
    for i in (3, 4, 5):
        talk_to(e, i, log=LOG)


@step
def expn_card(e):
    warp(e, 'MAP_LAV_RADIO_TOWER_1F', 2, 6)
    talk_to(e, 4, log=LOG)
    check(flag(e, 'FLAG_ENGINE_EXPN_CARD'), 'EXPN Card from the director')
    for f, show in ((16.5, 'PLACES_AND_PEOPLE'), (18.5, 'LETS_ALL_SING'), (20.0, 'POKE_FLUTE_RADIO')):
        warp(e, 'MAP_LAVENDER_TOWN', 5, 7)
        st, song = radio(e, f)
        print('  radio %.1f -> station %d, music %d' % (f, st, song), flush=True)
    check(song == const('MUS_POKE_FLUTE_RADIO'), 'Poke Flute channel plays in Kanto')
    warp(e, 'MAP_LAV_RADIO_TOWER_1F', 2, 6)
    st, song = radio(e, 20.0)
    check(song == const('MUS_POKE_FLUTE_RADIO'), 'and inside the Lavender Radio Tower')
    warp(e, 'MAP_GOLDENROD_CITY', 15, 28)
    st, song = radio(e, 20.0)
    check(song != const('MUS_POKE_FLUTE_RADIO'), 'but not in Johto')


@step
def snorlax(e):
    warp(e, 'MAP_VERMILION_CITY', 33, 8)
    face(e, 'RIGHT')
    t = talk(e, log=LOG)
    check(any('snoring' in x for x in t), 'Snorlax sleeps without the radio')
    st, song = radio(e, 20.0)
    check(song == const('MUS_POKE_FLUTE_RADIO'), 'tuned to the Poke Flute channel')
    face(e, 'RIGHT')
    t = talk(e, log=LOG)
    check(any('woke up' in x for x in t) and flag(e, 'FLAG_FOUGHT_SNORLAX'), 'Snorlax woke up and was fought')
    check(not any(o[0] == 5 for o in objects(e)), 'Snorlax is gone')


@step
def copycat(e):
    warp(e, 'MAP_COPYCATS_HOUSE_2F', 3, 1)
    talk_to(e, 1, log=LOG)
    check(flag(e, 'FLAG_MET_COPYCAT_FOUND_OUT_ABOUT_LOST_ITEM'), 'Copycat lost her doll')
    warp(e, 'MAP_POKEMON_FAN_CLUB', 2, 6)
    talk_to(e, 3, log=LOG)
    check(has_item(e, 'ITEM_LOST_ITEM'), 'got the Lost Item at the Fan Club')
    warp(e, 'MAP_COPYCATS_HOUSE_2F', 3, 1)
    talk_to(e, 1 if not flag(e, 'FLAG_COPYCAT_1') else 6, log=LOG)
    check(has_item(e, 'ITEM_PASS') and flag(e, 'FLAG_GOT_PASS_FROM_COPYCAT'), 'Magnet Train Pass')


@step
def magnet_train(e):
    warp(e, 'MAP_SAFFRON_MAGNET_TRAIN_STATION', 9, 12)
    goto(e, 9, 10, log=LOG)
    face(e, 'UP')
    talk(e, log=LOG)
    check(map_name(e) == 'MAP_GOLDENROD_CITY_MAGNET_TRAIN_STATION' and pos(e) == (9, 10), 'rode to Goldenrod')
    face(e, 'UP')
    talk(e, log=LOG)
    check(map_name(e) == 'MAP_SAFFRON_MAGNET_TRAIN_STATION' and pos(e) == (9, 10), 'rode back to Saffron')


def gym(e, mapc, x, y, leader, badge, tm=None, trainers=()):
    warp(e, mapc, x, y)
    for i in list(trainers) + [leader]:
        script(e, '\tspecial HealPlayerParty\n')   # the test party's PP, not the game's business
        talk_to(e, i, log=LOG)
    check(flag(e, badge), badge)
    if tm:
        check(has_item(e, tm), tm)


@step
def sabrina(e):
    gym(e, 'MAP_SAFFRON_GYM', 14, 22, 1, 'FLAG_ENGINE_MARSHBADGE')


@step
def erika(e):
    gym(e, 'MAP_CELADON_GYM', 6, 17, 1, 'FLAG_ENGINE_RAINBOWBADGE', 'ITEM_TM19', trainers=(5, 3, 2, 4))


@step
def janine(e):
    gfx = lambda n: const('OBJ_EVENT_GFX_' + n)
    looks = lambda: {o[0]: o[3] for o in objects(e)}
    warp(e, 'MAP_FUCHSIA_GYM', 9, 12)      # Linda (object 3) in view
    VARS = ['VAR_OBJ_GFX_ID_2', 'VAR_OBJ_GFX_ID_4', 'VAR_OBJ_GFX_ID_5', 'VAR_OBJ_GFX_ID_A']
    check([var(e, v) for v in VARS] == [gfx('JANINE')] * 4 and looks()[3] == gfx('JANINE'),
          'every trainer is disguised as Janine')
    gym(e, 'MAP_FUCHSIA_GYM', 7, 20, 1, 'FLAG_ENGINE_SOULBADGE', 'ITEM_TM06', trainers=(3, 2))
    # Beating Janine unmasks everyone (variablesprite + LoadUsedSpritesGFX)
    check([var(e, v) for v in VARS] == [gfx('LASS')] * 3 + [gfx('YOUNGSTER')]
          and all(g == gfx('LASS') for i, g in looks().items() if i in (2, 3, 4)),
          'disguised trainers unmasked on screen')


@step
def brock(e):
    gym(e, 'MAP_PEWTER_GYM', 6, 13, 1, 'FLAG_ENGINE_BOULDERBADGE', trainers=(2,))


# ---------------------------------------------------------------- Kanto end and Red
# endgame.py's scenes, chained onto this save instead of its own flag setup.

import endgame as EG


@step
def cinnabar(e):
    EG.fix_battle_syms(e)
    EG.talk_to(e, 'MAP_CINNABAR_ISLAND', 9, 6, log=LOG)
    check(flag(e, 'FLAG_BLUE_IN_CINNABAR'), 'Blue left Cinnabar for Viridian')


@step
def blaine(e):
    EG.talk_to(e, 'MAP_SEAFOAM_GYM', 5, 2, log=LOG)
    check(flag(e, 'FLAG_ENGINE_VOLCANOBADGE') and flag(e, 'FLAG_BEAT_BLAINE'), 'Volcano Badge')


@step
def blue(e):
    EG.talk_to(e, 'MAP_VIRIDIAN_GYM', 2, 2, log=LOG)
    check(flag(e, 'FLAG_ENGINE_EARTHBADGE') and flag(e, 'FLAG_BEAT_BLUE'), 'Earth Badge')


@step
def oak(e):
    EG.talk_to(e, 'MAP_OAKS_LAB', 4, 2, log=LOG)
    check(flag(e, 'FLAG_OPENED_MT_SILVER'), 'Oak opened Mt. Silver for 16 badges')


@step
def mt_silver(e):
    """Victory Road Gate -> Route 28 -> Mt. Silver -> Red -> credits -> save -> Continue."""
    warp(e, 'MAP_VICTORY_ROAD_GATE', 7, 9)
    EG.go(e, 4, 10, 'DOWN')
    check(EG.mapname(e) != 'VictoryRoadGate', 'the gate lets you through to Route 28')
    EG.edge(e, 'LEFT')
    EG.go(e, 23, 19)
    EG.go(e, 7, 8, 'DOWN')
    EG.go(e, 18, 11)
    EG.go(e, 15, 1); EG.go(e, 11, 5)
    EG.go(e, 9, 11); face(e, 'UP')
    check(EG.mapname(e) == 'SilverCaveRoom3', 'walked to Red')
    e.press('A'); e.f(10)
    msgs, out = EG.finish_script(e, log=LOG)
    check(out == 1, 'beat Red')
    EG.credits_to_field(e, log=LOG)
    where = EG.mapname(e), tuple(v - 7 for v in EG.player_pos(e))
    check(where == ('SilverCaveOutside', (23, 20)), 'back outside Mt. Silver after the credits (%s)' % (where,))
    check(EG.save_and_continue(e), 'save, reset and Continue')


STEP_NAMES = [f.__name__ for f in STEPS]


def run(names):
    e = Emu()
    e.time(UNIX)
    for f in STEPS:
        if names and f.__name__ not in names:
            continue
        i = STEPS.index(f)
        print('== %s' % f.__name__, flush=True)
        if i > 0:
            e.ls(state(STEPS[i - 1].__name__))
            e.f(5)
        script(e, '\tspecial HealPlayerParty\n')
        f(e)
        e.ss(state(f.__name__))


if __name__ == '__main__':
    run(sys.argv[1:])
