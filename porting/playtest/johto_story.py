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


def meet(e, mapc, lid, *answers, **kw):
    """Warp next to object `lid` of map `mapc` (from map.json) and talk to it."""
    sys.path.insert(0, os.path.join(HERE, 'regress'))
    import mapdata as MD
    m = MD.maps()[mapc]
    o = [o for i, o in enumerate(m['object_events']) if o.get('local_id', i + 1) == lid][0]
    L = m['layout_obj']
    for dx, dy in ((0, 1), (-1, 0), (1, 0), (0, -1)):
        x, y = o['x'] + dx, o['y'] + dy
        if L.collision(x, y) == 0 and L.behavior(x, y) not in MD.WATER:
            go(e, mapc, x, y)
            return npc(e, lid, *answers, **kw)
    raise RuntimeError('no free tile next to %s object %d' % (mapc, lid))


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
    enter(e, 11, 2, 'LEFT')     # FireRed's room: the stairs are stepped onto from their right
    at(e, 'MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_1F')
    walkto(e, 9, 2)   # Mom's scene: the first step off the stairs
    if busy(e):
        scene(e)
    check(flag(e, 'FLAG_SYS_POKEGEAR_GET'), 'Mom gave the Pokégear')


@step
def starter(e):
    enter(e, 4, 8, 'DOWN')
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
    walkto(e, 6, 9)            # aide's Potion
    if busy(e):
        scene(e)
    check(var(e, 'VAR_SCENE_ELMS_LAB') != 0, 'Elm\'s lab scene advanced (%d)' % var(e, 'VAR_SCENE_ELMS_LAB'))
    strong_party(e)
    # leave town to the west: Mom runs out with the Running Shoes
    enter(e, 6, 12, 'DOWN')
    at(e, 'MAP_NEW_BARK_TOWN')
    walkto(e, 2, 8)
    walkto(e, 1, 8)
    check(flag(e, 'FLAG_SYS_B_DASH'), 'Mom gave the Running Shoes on the way out of town')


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
    walkto(e, 6, 7)   # the officer
    talk_to(e, 1, log=LOG)
    walkto(e, 6, 9)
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
    go(e, 'MAP_VIOLET_CITY_GYM', 6, 14)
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
    go(e, 'MAP_AZALEA_TOWN_GYM', 6, 16)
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
    go(e, 'MAP_GOLDENROD_CITY_GYM', 8, 6)
    npc(e, 1)
    check(flag(e, 'FLAG_BEAT_WHITNEY'), 'beat Whitney')
    talk_to(e, 3, log=LOG)   # the lass: go and talk to her again
    talk_to(e, 1, log=LOG)
    check(flag(e, 'FLAG_BADGE03_GET'), 'Plain Badge')


@step
def radio_card(e):
    """The Radio Tower quiz: five answers for the Pokégear's Radio Card."""
    meet(e, 'MAP_RADIO_TOWER_1F', 6, True, True, True, False, True, False)
    check(flag(e, 'FLAG_SYS_HAS_RADIO_CARD'), 'Radio Card')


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
    for _ in range(5):              # Floria wanders: she may step away as we turn to her
        npc(e, 2)                   # Floria back at the shop
        if flag(e, 'FLAG_TALKED_TO_FLORIA_AT_FLOWER_SHOP'):
            break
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
    go(e, 'MAP_ECRUTEAK_GYM', 5, 3)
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
    go(e, 'MAP_CIANWOOD_GYM', 4, 4)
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


# ---------------------------------------------------------------- Mahogany

def run_label(e, label):
    """Start a map's own event script (one the player would trigger by Surf etc.)."""
    run_script(e, '\tgoto %s\n' % label)
    e.f(4)
    return scene(e)


@step
def lake_of_rage(e):
    """The red Gyarados, then Lance asks for help."""
    go(e, 'MAP_LAKE_OF_RAGE', 18, 28)
    run_label(e, 'LakeOfRage_RedGyarados')   # the player surfs up to it in the game
    check(has_item(e, 'ITEM_RED_SCALE'), 'got the Red Scale')
    go(e, 'MAP_LAKE_OF_RAGE', 21, 30)
    npc(e, 1)
    check(flag(e, 'FLAG_DECIDED_TO_HELP_LANCE'), 'agreed to help Lance')


@step
def rocket_hideout(e):
    """Lance opens the stairs in the Mahogany shop; the hideout's scenes and the Electrodes."""
    go(e, 'MAP_MAHOGANY_TOWN', 11, 8)
    enter(e, 11, 7, 'UP')
    at(e, 'MAP_MAHOGANY_MART_1F')
    if busy(e):
        scene(e)
    check(var(e, 'VAR_SCENE_MAHOGANY_MART_1F') != 0 or flag(e, 'FLAG_MAHOGANY_MART_LANCE_AND_DRAGONITE'), 'Lance uncovered the stairs')
    for lid in (4, 4, 5, 5, 3):            # the two password grunts (battle, then talk), the Murkrow
        meet(e, 'MAP_TEAM_ROCKET_BASE_B3F', lid)
    check(flag(e, 'FLAG_LEARNED_SLOWPOKETAIL') and flag(e, 'FLAG_LEARNED_RATICATE_TAIL'), 'learned both passwords')
    go(e, 'MAP_TEAM_ROCKET_BASE_B3F', 8, 11)
    walkto(e, 8, 10)                       # rival
    go(e, 'MAP_TEAM_ROCKET_BASE_B3F', 10, 9)
    walkto(e, 10, 8)                       # Petrel in the boss room
    go(e, 'MAP_TEAM_ROCKET_BASE_B2F', 14, 10)
    walkto(e, 14, 11)                      # Ariana, Lance arrives
    for lid in (5, 6, 7):
        meet(e, 'MAP_TEAM_ROCKET_BASE_B2F', lid)
    check(flag(e, 'FLAG_CLEARED_ROCKET_HIDEOUT'), 'cleared the Rocket hideout')


@step
def pryce(e):
    go(e, 'MAP_MAHOGANY_GYM', 7, 4)
    npc(e, 1)
    check(flag(e, 'FLAG_BEAT_PRYCE') and flag(e, 'FLAG_BADGE07_GET'), 'Glacier Badge')


# ---------------------------------------------------------------- Radio Tower

@step
def radio_tower(e):
    """The Rocket takeover: fake director, Basement Key, the real director's Card Key, Archer."""
    check(not flag(e, 'FLAG_RADIO_TOWER_ROCKET_TAKEOVER'), 'Rockets took over the Radio Tower after the 7th badge')
    go(e, 'MAP_GOLDENROD_CITY', 5, 16)
    enter(e, 5, 15, 'UP')
    at(e, 'MAP_RADIO_TOWER_1F')
    go(e, 'MAP_RADIO_TOWER_5F', 1, 4)
    walkto(e, 0, 4)
    check(has_item(e, 'ITEM_BASEMENT_KEY'), 'got the Basement Key')
    meet(e, 'MAP_GOLDENROD_UNDERGROUND_WAREHOUSE', 4)
    check(has_item(e, 'ITEM_CARD_KEY'), 'got the Card Key')
    go(e, 'MAP_RADIO_TOWER_3F', 14, 6)
    face(e, 'UP')
    talk(e, log=LOG)
    check(flag(e, 'FLAG_USED_THE_CARD_KEY_IN_THE_RADIO_TOWER'), 'opened the shutter with the Card Key')
    go(e, 'MAP_RADIO_TOWER_5F', 15, 6)
    walkto(e, 16, 6)
    for _ in range(5):
        if flag(e, 'FLAG_CLEARED_RADIO_TOWER'):
            break
        npc(e, 1)
    check(flag(e, 'FLAG_CLEARED_RADIO_TOWER'), 'cleared the Radio Tower')


# ---------------------------------------------------------------- Blackthorn

@step
def clair(e):
    go(e, 'MAP_BLACKTHORN_GYM_1F', 5, 6)
    npc(e, 1)
    check(flag(e, 'FLAG_BEAT_CLAIR'), 'beat Clair')
    check(not flag(e, 'FLAG_BADGE08_GET'), 'Clair holds the badge until the Dragon Shrine test')


@step
def dragon_den(e):
    """The Dragon Shrine quiz, the Rising Badge, Clair's TM24 at the Den."""
    go(e, 'MAP_DRAGONS_DEN_B1F', 19, 31)
    walkto(e, 19, 30)
    enter(e, 19, 29, 'UP')
    at(e, 'MAP_DRAGON_SHRINE')
    scene(e, choose=[0, 0, 1, 0, 1])
    check(not flag(e, 'FLAG_ANSWERED_DRAGON_MASTER_QUIZ_WRONG'), 'answered the quiz right')
    check(flag(e, 'FLAG_BADGE08_GET'), 'Rising Badge')
    for _ in range(3):
        if map_name(e) != 'MAP_DRAGON_SHRINE':
            break
        enter(e, 7, 12, 'DOWN')
    at(e, 'MAP_DRAGONS_DEN_B1F')
    if busy(e):
        scene(e)
    check(flag(e, 'FLAG_GOT_TM24_DRAGONBREATH'), 'got TM24 from Clair')


# ---------------------------------------------------------------- League

@step
def victory_road(e):
    heal(e)
    go(e, 'MAP_VICTORY_ROAD', 12, 9)
    walkto(e, 12, 8)
    check(var(e, 'VAR_SCENE_VICTORY_ROAD') == const('SCENE_VICTORYROAD_NOOP'), 'rival battle at Victory Road')


def heal(e):
    script(e, '\tspecial HealPlayerParty\n', 30)


def e4_room(e, room, beat, nxt):
    at(e, room)
    heal(e)
    if busy(e):
        scene(e)
    for _ in range(3):
        if flag(e, beat):
            break
        npc(e, 1)
    check(flag(e, beat), beat)
    walkto(e, 6, 3)
    enter(e, 6, 2, 'UP')
    at(e, nxt)


@step
def elite_four(e):
    """Walk the League from the Indigo Plateau Pokémon Center to the Hall of Fame."""
    go(e, 'MAP_INDIGO_PLATEAU_POKECENTER_1F', 4, 4)
    enter(e, 4, 1, 'UP')
    e4_room(e, 'MAP_WILLS_ROOM', 'FLAG_BEAT_ELITE_4_WILL', 'MAP_KOGAS_ROOM')
    e4_room(e, 'MAP_KOGAS_ROOM', 'FLAG_BEAT_ELITE_4_KOGA', 'MAP_BRUNOS_ROOM')
    e4_room(e, 'MAP_BRUNOS_ROOM', 'FLAG_BEAT_ELITE_4_BRUNO', 'MAP_KARENS_ROOM')
    e4_room(e, 'MAP_KARENS_ROOM', 'FLAG_BEAT_ELITE_4_KAREN', 'MAP_LANCES_ROOM')
    heal(e)
    if busy(e):
        scene(e)
    walkto(e, 6, 10)
    for _ in range(3):
        if flag(e, 'FLAG_BEAT_CHAMPION_LANCE'):
            break
        if busy(e):
            scene(e)
        else:
            npc(e, 1)
    check(flag(e, 'FLAG_BEAT_CHAMPION_LANCE'), 'beat Lance')
    credits = {e.sym[n] for n in ('CB2_StartCreditsSequence', 'CB2_RunCreditsSequence', 'CB2_CrystalCredits') if n in e.sym}
    for _ in range(600):
        if e.cb2() in credits:
            break
        if map_name(e) == 'MAP_HALL_OF_FAME' or busy(e) or e.cb2() != e.sym['CB2_Overworld']:
            e.press('A', 2, 8)
        else:
            e.f(10)
    check(e.cb2() in credits, 'Hall of Fame led into the credits')
    LOG('  Hall of Fame -> credits')


@step
def hall_of_fame(e):
    """Credits, back to the title, Continue: the game must restart at home in New Bark."""
    seen = set(); fr = 0
    while fr < 60 * 60 * 15:
        e.f(30); fr += 30
        seen.add(e.cb2())
        if e.sym['CB2_MainMenu'] in seen and e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            break
        if fr % 300 == 0:
            e.press('A')
        if fr % 3000 == 0:
            e.shot(os.path.join(OUT, 'johto_credits%d.png' % (fr // 3000)))
    LOG('  %d frames, now %s %s' % (fr, map_name(e), pos(e)))
    check(e.sym['CB2_MainMenu'] in seen, 'credits ended at the title menu')
    check(map_name(e).startswith('MAP_NEW_BARK_TOWN'), 'Continue puts you in New Bark')
    check(flag(e, 'FLAG_SYS_GAME_CLEAR'), 'game clear flag set')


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
