"""Play Crystal's Johto story headless, scene by scene, from a brand-new game.

    python3 porting/playtest/johto_story.py [step ...]     # default: every step in order
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 ...   # on VBA-M

Each step starts from the previous step's save state (out/johto_<step>.ss) and
saves its own, so one step can be rerun after a fix. The player walks between
the scenes' trigger points inside a map, but travels between towns by warp
(the warp sweep covers every door and route on its own). After the starter a
strong party is added so battles always end; every story battle is still
played to the end. Each step checks the flags/vars the scene must set, and a
step that hangs or does not set them fails loudly. Screenshots of each scene's
end go to out/johto_<step>.png.
"""
import sys, os, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kanto import *

LOG = lambda s: print(s, flush=True)
STEPS = []
UNIX = 1700000000 - 1700000000 % 86400 + 7 * 86400 + 14 * 3600   # a day at 2pm


def step(fn):
    STEPS.append(fn)
    return fn


def state(name):
    return os.path.join(OUT, 'johto_%s.ss' % name)


FAILS = []


def check(cond, what):
    print('  [%s] %s' % ('ok' if cond else 'FAIL', what), flush=True)
    if not cond:
        FAILS.append(what)
    assert cond, what


def at(e, mapc):
    check(map_name(e) == mapc, 'on %s (at %s %s)' % (mapc, map_name(e), pos(e)))


def enter(e, x, y, d=None):
    """Walk onto warp (x, y) and through it; returns the new map."""
    m0 = map_name(e)
    try:
        goto(e, x, y, log=LOG)
    except RuntimeError:
        pass
    for dd in ([d] if d else []) + ['UP', 'DOWN', 'LEFT', 'RIGHT']:
        if map_name(e) != m0:
            break
        for _ in range(30):
            e.f(1, dd)
            if map_name(e) != m0 or e.cb2() != e.sym['CB2_Overworld']:
                break
        e.f(10)
    for _ in range(60):
        if map_name(e) != m0 and e.cb2() == e.sym['CB2_Overworld']:
            break
        e.f(10)
    e.f(30)
    return map_name(e)


def walkto(e, x, y):
    """goto, then let the last step finish (a step takes 16 frames; kanto.step
    returns after 14) and play any scene its trigger started."""
    goto(e, x, y, log=LOG)
    e.f(24)
    if busy(e):
        scene(e)


def npc(e, lid, *answers, **kw):
    """Talk to object `lid`; when nothing is adjacent-reachable (a clerk behind
    a counter), talk across the counter from two tiles away."""
    try:
        return talk_to(e, lid, answers=answers, log=LOG, **kw)
    except RuntimeError:
        pass
    live = {o[0]: (o[1], o[2]) for o in objects(e)}
    x, y = live.get(lid) or templates(e)[lid][:2]
    from kanto import _passable
    ok = _passable(e)
    for d, (dx, dy) in DIRS.items():
        sx, sy = x - 2 * dx, y - 2 * dy
        if ok(sx, sy) and path_to(e, sx, sy) is not None:
            walkto(e, sx, sy)
            face(e, d)
            return talk(e, answers=answers, log=LOG, **kw)
    raise RuntimeError('cannot reach %d at %s' % (lid, (x, y)))


def go(e, mapc, x, y):
    """Warp, then play anything that starts on arrival (phone calls, scenes)."""
    warp(e, mapc, x, y)
    if busy(e):
        scene(e)


def scene(e, *answers, **kw):
    """Play the script that is running now."""
    return talk(e, answers=answers, press=False, log=LOG, **kw)


def strong_party(e):
    body = ''.join('\tgivemon %s, %d, ITEM_NONE\n' % m for m in PARTY[1:5])
    script(e, body, 60)
    # lead with the Lv.100 so story battles never need a switch
    a = e.sym['gPlayerParty']
    p0, p1 = e.r(a, 100), e.r(a + 100, 100)
    e.w(a, p1); e.w(a + 100, p0)
    sb2 = e.r32('gSaveBlock2Ptr')
    o = e.r16(sb2 + 0x14)
    e.w16(sb2 + 0x14, (o & ~7) | 2 | 1 << 9 | 1 << 10)   # fast text, SET style, no animations


# ---------------------------------------------------------------- New Bark

@step
def newgame(e):
    """Fresh game: the player's room, down to Mom (Pokégear)."""
    e.ls(OW_STATE); e.f(5)
    at(e, 'MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_2F')
    enter(e, 7, 0, 'UP')
    at(e, 'MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_1F')
    walkto(e, 8, 4)   # Mom's scene
    if busy(e):
        scene(e)
    check(flag(e, 'FLAG_SYS_POKEGEAR_GET'), 'Mom gave the Pokégear')


@step
def starter(e):
    enter(e, 7, 7, 'DOWN')
    at(e, 'MAP_NEW_BARK_TOWN')
    enter(e, 6, 3, 'UP')
    at(e, 'MAP_NEW_BARK_TOWN_PROFESSOR_ELMS_LAB')
    if busy(e):
        scene(e)
    else:
        talk(e, press=False, log=LOG)
    talk_to(e, 1, log=LOG)            # Elm: the errand
    talk_to(e, 3, answers=(True, False), log=LOG)   # Cyndaquil, no nickname
    check(flag(e, 'FLAG_SYS_POKEMON_GET'), 'got the starter')
    talk_to(e, 1, log=LOG)
    walkto(e, 4, 8)            # aide's Potion
    if busy(e):
        scene(e)
    check(var(e, 'VAR_SCENE_ELMS_LAB') != 0, 'Elm\'s lab scene advanced (%d)' % var(e, 'VAR_SCENE_ELMS_LAB'))
    strong_party(e)


@step
def mr_pokemon(e):
    go(e, 'MAP_ROUTE30', 17, 6)
    enter(e, 17, 5, 'UP')
    at(e, 'MAP_ROUTE30_MR_POKEMONS_HOUSE')
    if busy(e):
        scene(e)
    talk_to(e, 1, log=LOG)
    if busy(e):
        scene(e)
    check(flag(e, 'FLAG_SYS_POKEDEX_GET'), 'Oak gave the Pokédex')
    check(has_item(e, 'ITEM_MYSTERY_EGG'), 'got the Mystery Egg')


@step
def rival1(e):
    """Rival steals a starter and battles at Cherrygrove."""
    go(e, 'MAP_CHERRYGROVE_CITY', 36, 6)
    walkto(e, 33, 6)
    check(var(e, 'VAR_SCENE_CHERRYGROVE_CITY') != 1, 'rival scene done (scene var %d)' % var(e, 'VAR_SCENE_CHERRYGROVE_CITY'))


@step
def elm_balls(e):
    """Back at the lab: the officer, the Mystery Egg handed over, Poké Balls."""
    go(e, 'MAP_NEW_BARK_TOWN', 6, 4)
    enter(e, 6, 3, 'UP')
    if busy(e):
        scene(e)
    at(e, 'MAP_NEW_BARK_TOWN_PROFESSOR_ELMS_LAB')
    walkto(e, 4, 5)   # the officer
    talk_to(e, 1, log=LOG)
    walkto(e, 4, 8)
    check(has_item(e, 'ITEM_POKE_BALL'), 'got Poké Balls')


@step
def sprout_tower(e):
    """Sprout Tower: rival at the top, the Elder gives HM05 Flash."""
    go(e, 'MAP_SPROUT_TOWER_3F', 10, 13)
    walkto(e, 11, 9)
    talk_to(e, 3, log=LOG)
    check(flag(e, 'FLAG_GOT_HM05_FLASH'), 'got HM05 Flash')


@step
def falkner(e):
    go(e, 'MAP_VIOLET_CITY_GYM', 4, 14)
    talk_to(e, 1, log=LOG)
    check(flag(e, 'FLAG_BEAT_FALKNER') and flag(e, 'FLAG_BADGE01_GET'), 'Zephyr Badge')


@step
def togepi_egg(e):
    """Leaving the gym, Elm calls; his aide waits in the Violet Pokémon Center with the egg."""
    go(e, 'MAP_VIOLET_CITY', 18, 18)
    for _ in range(4):
        walk(e, 'DOWN'); e.f(30)
        if busy(e):
            scene(e)
            break
    check(not flag(e, 'FLAG_FORCED_CALL_ELM_AIDE_IN_VIOLET'), 'Elm called about his aide')
    walkto(e, 31, 26)
    enter(e, 31, 25, 'UP')
    at(e, 'MAP_VIOLET_CITY_POKEMON_CENTER_1F')
    if busy(e):
        scene(e)
    if not flag(e, 'FLAG_GOT_TOGEPI_EGG_FROM_ELMS_AIDE'):
        talk_to(e, 5, log=LOG)
    check(flag(e, 'FLAG_GOT_TOGEPI_EGG_FROM_ELMS_AIDE'), 'got the egg from Elm\'s aide')


@step
def slowpoke_well(e):
    """Kurt and the Rockets in Slowpoke Well."""
    go(e, 'MAP_AZALEA_TOWN', 9, 6)
    enter(e, 9, 5, 'UP')
    if busy(e):
        scene(e)
    if map_name(e) == 'MAP_AZALEA_TOWN_KURTS_HOUSE':
        talk_to(e, 1, log=LOG)
    go(e, 'MAP_AZALEA_TOWN', 31, 8)
    enter(e, 31, 7, 'UP')
    at(e, 'MAP_SLOWPOKE_WELL_B1F')
    for lid in (2, 3, 4, 1):
        if not flag(e, 'FLAG_CLEARED_SLOWPOKE_WELL'):
            try:
                talk_to(e, lid, log=LOG)
            except RuntimeError as ex:
                LOG('  (%s)' % ex)
    check(flag(e, 'FLAG_CLEARED_SLOWPOKE_WELL'), 'cleared Slowpoke Well')


@step
def bugsy(e):
    go(e, 'MAP_AZALEA_TOWN_GYM', 4, 14)
    talk_to(e, 1, log=LOG)
    check(flag(e, 'FLAG_BEAT_BUGSY') and flag(e, 'FLAG_BADGE02_GET'), 'Hive Badge')


@step
def rival2(e):
    """Rival at the west end of Azalea."""
    go(e, 'MAP_AZALEA_TOWN', 7, 10)
    walkto(e, 5, 10)
    check(var(e, 'VAR_SCENE_AZALEA_TOWN') != const('SCENE_AZALEATOWN_RIVAL_BATTLE'), 'Azalea rival scene done')


@step
def ilex_cut(e):
    """Ilex Forest: bring the Farfetch'd back, HM01 Cut from the Charcoal master."""
    # the herding puzzle is skipped up to the last push (position 9 -> 10)
    script(e, '\tsetvar VAR_CRYSTAL_FARFETCHD_POSITION, 9\n')
    go(e, 'MAP_ILEX_FOREST', 10, 36)
    face(e, 'UP')
    talk(e, log=LOG)
    check(flag(e, 'FLAG_HERDED_FARFETCHD'), 'Farfetch\'d herded back to the apprentice')
    for _ in range(3):
        if not flag(e, 'FLAG_GOT_HM01_CUT'):
            talk_to(e, 3, log=LOG)
    check(flag(e, 'FLAG_GOT_HM01_CUT'), 'got HM01 Cut')


@step
def bike(e):
    go(e, 'MAP_GOLDENROD_CITY_BIKE_SHOP', 2, 6)
    npc(e, 1)
    check(flag(e, 'FLAG_GOT_BICYCLE'), 'got the Bicycle')


@step
def whitney(e):
    go(e, 'MAP_GOLDENROD_CITY_GYM', 8, 4)
    npc(e, 1)
    check(flag(e, 'FLAG_BEAT_WHITNEY'), 'beat Whitney')
    talk_to(e, 3, log=LOG)   # the lass: go and talk to her again
    talk_to(e, 1, log=LOG)
    check(flag(e, 'FLAG_BADGE03_GET'), 'Plain Badge')


@step
def sudowoodo(e):
    """Squirtbottle from the flower shop, then the Sudowoodo on Route 36."""
    go(e, 'MAP_GOLDENROD_CITY', 29, 6)   # entering Goldenrod sends Floria to the tree
    go(e, 'MAP_ROUTE36', 33, 13)
    npc(e, 8)                       # Floria at the odd tree
    check(flag(e, 'FLAG_MET_FLORIA'), 'met Floria on Route 36')
    go(e, 'MAP_GOLDENROD_CITY', 29, 6)
    enter(e, 29, 5, 'UP')
    at(e, 'MAP_GOLDENROD_CITY_FLOWER_SHOP')
    npc(e, 2)                       # Floria back at the shop
    npc(e, 1)
    check(flag(e, 'FLAG_GOT_SQUIRTBOTTLE'), 'got the Squirtbottle')
    go(e, 'MAP_ROUTE36', 35, 10)
    npc(e, 3)
    check(flag(e, 'FLAG_FOUGHT_SUDOWOODO'), 'fought the Sudowoodo')


# ---------------------------------------------------------------- Ecruteak, Olivine, Cianwood

@step
def burned_tower(e):
    """Rival in the Burned Tower, the fall to B1F, the three beasts flee."""
    go(e, 'MAP_BURNED_TOWER_1F', 12, 9)
    walkto(e, 11, 9)
    for _ in range(40):
        if map_name(e) == 'MAP_BURNED_TOWER_B1F':
            break
        e.f(15)
        if busy(e):
            scene(e)
    at(e, 'MAP_BURNED_TOWER_B1F')
    walkto(e, 10, 6)
    check(flag(e, 'FLAG_RELEASED_THE_BEASTS'), 'the beasts were released')


@step
def morty(e):
    go(e, 'MAP_ECRUTEAK_CITY', 6, 28)
    enter(e, 6, 27, 'UP')
    at(e, 'MAP_ECRUTEAK_GYM')
    go(e, 'MAP_ECRUTEAK_GYM', 5, 2)
    npc(e, 1)
    check(flag(e, 'FLAG_BEAT_MORTY') and flag(e, 'FLAG_BADGE04_GET'), 'Fog Badge')


@step
def surf(e):
    """The five Kimono Girls, then HM03 Surf from the gentleman."""
    go(e, 'MAP_DANCE_THEATER', 5, 12)
    for lid in (1, 2, 3, 4, 5):
        npc(e, lid)
    npc(e, 6)
    check(flag(e, 'FLAG_GOT_HM03_SURF'), 'got HM03 Surf')


@step
def lighthouse(e):
    go(e, 'MAP_OLIVINE_LIGHTHOUSE_6F', 8, 10)
    npc(e, 1)
    check(flag(e, 'FLAG_JASMINE_EXPLAINED_AMPHYS_SICKNESS'), 'Jasmine explained Amphy\'s sickness')


@step
def cianwood(e):
    """Suicune and Eusine, Chuck, Fly from Chuck's wife, the SecretPotion."""
    go(e, 'MAP_CIANWOOD_CITY', 11, 17)
    walkto(e, 11, 16)
    check(flag(e, 'FLAG_SAW_SUICUNE_AT_CIANWOOD_CITY'), 'saw Suicune at Cianwood')
    go(e, 'MAP_CIANWOOD_GYM', 4, 2)
    npc(e, 1)
    check(flag(e, 'FLAG_BEAT_CHUCK') and flag(e, 'FLAG_BADGE05_GET'), 'Storm Badge')
    go(e, 'MAP_CIANWOOD_CITY', 10, 45)
    npc(e, 10)
    check(flag(e, 'FLAG_GOT_HM02_FLY'), 'got HM02 Fly')
    go(e, 'MAP_CIANWOOD_PHARMACY', 2, 5)
    npc(e, 1)
    check(flag(e, 'FLAG_GOT_SECRETPOTION_FROM_PHARMACY'), 'got the SecretPotion')


@step
def amphy(e):
    go(e, 'MAP_OLIVINE_LIGHTHOUSE_6F', 8, 10)
    npc(e, 1)
    check(not has_item(e, 'ITEM_SECRETPOTION'), 'gave the SecretPotion')
    go(e, 'MAP_OLIVINE_GYM', 5, 5)
    npc(e, 1)
    check(flag(e, 'FLAG_BEAT_JASMINE') and flag(e, 'FLAG_BADGE06_GET'), 'Mineral Badge')


# ---------------------------------------------------------------- driver

def run(names):
    e = Emu(save=os.path.join(OUT, 'johto.sav'))
    e.time(UNIX)
    rom = os.path.getmtime(ROMDIR + '/CrystalDust_legacy.gba')
    if not os.path.exists(OW_STATE) or os.path.getmtime(OW_STATE) < rom:
        import subprocess
        subprocess.run([sys.executable, os.path.join(HERE, 'boot.py')], check=True, capture_output=True)
    order = [f.__name__ for f in STEPS]
    first = order.index(names[0])
    if first > 0:
        e.ls(state(order[first - 1])); e.f(5)
    results = []
    for n in names:
        fn = STEPS[order.index(n)]
        LOG('== %s: %s' % (n, (fn.__doc__ or '').strip().split('\n')[0]))
        t0 = time.time()
        try:
            fn(e)
            ok = True
        except Exception as ex:
            ok = False
            LOG('  ERROR %r' % ex)
        e.shot(os.path.join(OUT, 'johto_%s.png' % n))
        e.ss(state(n))
        results.append((n, ok, time.time() - t0))
        if not ok:
            break
    e.quit()
    LOG('\n'.join('%-14s %s %.0fs' % (n, 'PASS' if ok else 'FAIL', t) for n, ok, t in results))
    return all(ok for _, ok, _ in results)


if __name__ == '__main__':
    order = [f.__name__ for f in STEPS]
    args = sys.argv[1:]
    if args and args[0].endswith('-'):
        names = order[order.index(args[0][:-1]):]
    else:
        names = args or order
    sys.exit(0 if run(names) else 1)
