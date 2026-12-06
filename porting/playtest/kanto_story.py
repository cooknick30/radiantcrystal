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
    """Olivine -> S.S. Aqua -> Vermilion; blackoutmod on board and on arrival."""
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
    warp(e, 'MAP_VERMILION_GYM', 4, 16)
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
    warp(e, 'MAP_CERULEAN_GYM', 4, 14)
    goto(e, 3, 7, log=LOG)
    face(e, 'DOWN')
    e.f(8)
    talk(e, log=LOG)
    check(has_item(e, 'ITEM_MACHINE_PART'), 'found the Machine Part in the gym pool')
    check(flag(e, 'FLAG_FOUND_MACHINE_PART_IN_CERULEAN_GYM'), 'hidden-item flag set')
    warp(e, 'MAP_CERULEAN_GYM', 3, 7)
    face(e, 'DOWN')
    e.f(8)
    t = talk(e)
    check(not any('MACHINE PART' in x for x in t), 'the Machine Part is gone after re-entering')
    warp(e, 'MAP_POWER_PLANT', 2, 16)
    talk_to(e, 6, log=LOG)
    check(flag(e, 'FLAG_RESTORED_POWER_TO_KANTO'), 'power restored')
    check(has_item(e, 'ITEM_TM07'), 'TM07 Zap Cannon')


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
        f(e)
        e.ss(state(f.__name__))


if __name__ == '__main__':
    run(sys.argv[1:])
