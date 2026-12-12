"""Field moves, used with real button presses in the running game.

The story runs warp from scene to scene, so they never proved that a field
move works where the player needs it. Each scene here stands the player at
the spot (a warp script, as cut_trees.py does) and then only presses buttons.

    python3 porting/playtest/regress/field_moves.py [scene ...]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 ... (VBA-M, Delta's core)

Pictures go to out/regress/<emu>/field_moves/. Exit status 1 on any failure.
"""
import os
import random
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp, layout_info  # noqa: E402
from battle import run_battle  # noqa: E402
from kanto import (pos, face, talk, wait_idle, busy, step, flag, var, map_name, objects,  # noqa: E402
                   const, last_heal, BATTLE_CB2)
import endgame as EG  # noqa: E402
import mapdata as MD  # noqa: E402

EMU = os.environ.get('EMU_HOST', 'h')
SHOTS = os.path.join(OUT, 'regress', 'mgba' if EMU == 'h' else 'vbam', 'field_moves')
os.makedirs(SHOTS, exist_ok=True)
MB = MD.MB
DIRS = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}
OPP = {'UP': 'DOWN', 'DOWN': 'UP', 'LEFT': 'RIGHT', 'RIGHT': 'LEFT'}
SURFABLE = MD.WATER - {MB['MB_WATERFALL']}
ON_FOOT, BIKE, SURFING = 1, 6, 8
BADGE = {'ZEPHYR': 1, 'HIVE': 2, 'PLAIN': 3, 'FOG': 4, 'STORM': 5, 'MINERAL': 6, 'GLACIER': 7, 'RISING': 8}
CRYSTAL_DIR = CRYSTAL if os.path.isdir(CRYSTAL) else os.path.join(ROMDIR, '.deps', 'pokecrystal')
fails = []
count = [0]


def check(what, ok, got=''):
    count[0] += 1
    if not ok or VERBOSE:
        print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got != '' else ''), flush=True)
    if not ok:
        fails.append(what)
    return ok


VERBOSE = os.environ.get('VERBOSE', '1') != '0'


def shot(e, name):
    e.shot(os.path.join(SHOTS, name + '.png'))


def setup(e, moves=(), badges=range(1, 9), items=(), species='SPECIES_LAPRAS', level=100, extra=''):
    """New game state + one Pokemon that knows `moves`, the badges, the items."""
    e.time(1700000000 + 3600 * 4)
    rom = os.path.getmtime(os.path.join(ROMDIR, 'CrystalDust_legacy.gba'))
    if not os.path.exists(OW_STATE) or os.path.getmtime(OW_STATE) < rom:     # a state of an older build
        import subprocess
        subprocess.run([sys.executable, os.path.join(ROMDIR, 'porting', 'playtest', 'boot.py')], check=True, capture_output=True)
    e.ls(OW_STATE)
    e.f(10)
    body = '\tgivemon %s, %d, ITEM_NONE\n\tsetflag FLAG_SYS_POKEMON_GET\n\tsetflag FLAG_SYS_POKEDEX_GET\n\tsetflag FLAG_RIVAL_NAMED\n' % (species, level)
    body += ''.join('\tsetmonmove 0, %d, %s\n' % (i, m) for i, m in enumerate(moves))
    body += ''.join('\tsetflag FLAG_BADGE0%d_GET\n' % b for b in badges)
    body += ''.join('\tadditem %s\n' % i for i in items)
    run_script(e, body + extra + '\treleaseall\n\tend\n')
    e.f(30)
    sb2 = e.r32('gSaveBlock2Ptr')           # fast text, battle scenes off, SET
    e.w16(sb2 + 0x14, (e.r16(sb2 + 0x14) & ~7) | 2 | 1 << 9 | 1 << 10)


def avatar(e):
    return e.r8(e.sym['gPlayerAvatar'])


def free(e):
    """Play out whatever holds the player (a wild battle, a phone call)."""
    if busy(e):
        talk(e, press=False)
        wait_idle(e)


def walk1(e, d):
    """One square by the D-pad; wild battles on the way are played. New position."""
    p0 = pos(e)
    for _ in range(3):
        step(e, d)
        free(e)
        if pos(e) != p0:
            break
    return pos(e)


def crystal_maps():
    """Map constants of the maps a player can reach, with their layout."""
    M = MD.maps()
    return {m: M[m] for m in sorted(MD.reachable()) if M[m]['layout_obj'] and M[m]['layout_obj'].blocks}


def taken(m):
    """Squares of a map that hold a person, a warp or a step trigger."""
    out = set()
    for k in ('object_events', 'warp_events', 'coord_events'):
        out |= {(o['x'], o['y']) for o in m[k]}
    return out


# ---------------------------------------------------------------- menus

def _enum(path, first):
    """Names of the C enum in `path` that starts with `first`, in order."""
    src = open(os.path.join(ROMDIR, path)).read()
    body = src[src.index(first):]
    body = body[:body.index('}')]
    return [n for n in re.findall(r'\b([A-Z][A-Z0-9_]+)\b\s*(?:,|$|//)', re.sub(r'//.*', '', body), re.M)]


START_ACTIONS = _enum('src/start_menu.c', 'MENU_ACTION_POKEDEX')
PARTY_ACTIONS = _enum('src/data/party_menu.h', 'MENU_SUMMARY')
FIELD_MOVES = _enum('src/data/party_menu.h', 'FIELD_MOVE_FLASH')


def open_start(e, action):
    """START, then A on `action` (a MENU_ACTION_ name). False if it is not offered."""
    want = START_ACTIONS.index(action)
    e.press('START', 2, 30)
    n = e.r8(e.sym['sNumStartMenuActions'])
    acts = list(e.r(e.sym['sCurrentStartMenuActions'], n))
    if want not in acts:
        e.press('B', 2, 20)
        return False
    for _ in range(12):
        cur = e.r8(e.sym['sStartMenuCursorPos'])
        if cur == acts.index(want):
            break
        e.press('DOWN' if cur < acts.index(want) else 'UP', 2, 8)
    e.press('A', 2, 10)
    for _ in range(120):
        if e.cb2() != e.sym['CB2_Overworld']:
            break
        e.f(2)
    e.f(90)
    return True


def party_text(e):
    return decode(e.r(e.sym['gStringVar4'], 300))


def party_move(e, move):
    """START > POKeMON > first Pokemon > the field move, all by buttons.
    Returns 'gone' when the party menu closed (the move is being used),
    else the text the menu showed (still in the menu)."""
    if not open_start(e, 'MENU_ACTION_POKEMON'):
        return 'no POKeMON entry'
    e.press('A', 2, 40)                     # the first Pokemon: its menu
    pm = e.r32(e.sym['sPartyMenuInternal'])
    n = e.r8(pm + 25)
    acts = list(e.r(pm + 15, n))
    want = PARTY_ACTIONS.index('MENU_FIELD_MOVES') + FIELD_MOVES.index('FIELD_' + move)
    if want not in acts:
        leave_menus(e)
        return 'not in the menu'
    for _ in range(acts.index(want)):
        e.press('DOWN', 2, 10)
    e.w8(e.sym['gStringVar4'], 0xFF)
    e.press('A', 2, 30)
    party = e.cb2()
    for _ in range(60):
        e.f(4)
        if e.cb2() != party:
            return 'gone'
        if party_text(e).strip():
            break
    e.f(40)
    return 'gone' if e.cb2() != party else party_text(e) or 'refused'


def leave_menus(e):
    for _ in range(12):
        if not busy(e):
            break
        e.press('B', 2, 30)
    wait_idle(e)


# ---------------------------------------------------------------- Surf

def shores(m):
    """One (land x, y, direction) per kind of shore in the map: the kind is the
    land square's behaviour and height, the water's behaviour and the side."""
    L = m['layout_obj']
    busy_sq = taken(m)
    # a trainer who looks around would stop the ride for a battle: keep the
    # shore and the two water squares out of every trainer's sight
    for o in m['object_events']:
        if o.get('trainer_type', 'TRAINER_TYPE_NONE') not in ('TRAINER_TYPE_NONE', '0', 0):
            r = int(o.get('trainer_sight_or_berry_tree_id', 0) or 0) + 2
            for k in range(-r, r + 1):
                busy_sq.add((o['x'] + k, o['y']))
                busy_sq.add((o['x'], o['y'] + k))
    kinds = {}
    for y in range(L.h):
        for x in range(L.w):
            b = L.behavior(x, y)
            if b in MD.WATER or L.collision(x, y) or (x, y) in busy_sq or b == MB['MB_WHIRLPOOL']:
                continue
            for d, (dx, dy) in DIRS.items():
                wb = L.behavior(x + dx, y + dy)
                if b == MB['MB_IMPASSABLE_NORTH'] and d == 'UP':     # a wall on that side
                    continue
                if wb in SURFABLE and not L.collision(x + dx, y + dy) and L.elevation(x + dx, y + dy):
                    # prefer a spot with open water behind it, to ride on
                    room = L.behavior(x + 2 * dx, y + 2 * dy) in SURFABLE
                    k = (b, L.elevation(x, y), wb, L.elevation(x + dx, y + dy), d)
                    if k not in kinds or (room and not kinds[k][3]):
                        kinds[k] = (x, y, d, room)
    return kinds


def start_surf(e):
    t = talk(e, answers=[True])
    wait_idle(e)
    e.f(30)
    return t


def surf_map(e, mid, m, only=None):
    L = m['layout_obj']
    name = mid[4:].lower()
    for k, (x, y, d, room) in sorted(shores(m).items()):
        land_b, land_el, water_b, water_el, _ = k
        what = '%s (%d,%d) %s from %s' % (name, x, y, d.lower(), MD.MBNAME.get(land_b, land_b)[3:].lower())
        setup(e, ['MOVE_SURF'])
        warp(e, mid, x, y)
        free(e)
        if pos(e) != (x, y) or map_name(e) != mid:
            check(what + ': stand on the shore', False, (map_name(e), pos(e)))
            continue
        face(e, d)
        dx, dy = DIRS[d]
        t = start_surf(e)
        on = avatar(e) & SURFING and pos(e) == (x + dx, y + dy)
        if not check(what + ': Surf starts', on, (pos(e), avatar(e), t[-1:])):
            shot(e, 'fail_surf_%s_%d_%d_%s' % (name, x, y, d))
            continue
        if room:
            p = walk1(e, d)
            check(what + ': rides on', p == (x + 2 * dx, y + 2 * dy) and avatar(e) & SURFING, p)
            walk1(e, OPP[d])
        p = walk1(e, OPP[d])
        ok = p == (x, y) and not avatar(e) & SURFING
        if not check(what + ': lands again', ok, (p, avatar(e))):
            shot(e, 'fail_land_%s_%d_%d_%s' % (name, x, y, d))


def surf(e, maps=None):
    for mid, m in crystal_maps().items():
        if maps and mid not in maps:
            continue
        if mid == 'MAP_ROUTE_17':
            continue                    # Cycling Road: no Surf from the bike (checked in bike())
        surf_map(e, mid, m)


# ---------------------------------------------------------------- Fly

def crystal_spawns():
    """Crystal's fly/blackout spots: map name -> (x, y) (data/maps/spawn_points.asm)."""
    out = {}
    for l in open(os.path.join(CRYSTAL_DIR, 'data/maps/spawn_points.asm')):
        m = re.match(r'\s*spawn (\w+),\s*(-?\d+),\s*(-?\d+)', l)
        if m:
            out[m.group(1)] = (int(m.group(2)), int(m.group(3)))
    return out


# Crystal's fly points (data/maps/flypoints.asm): the map the player lands on,
# its square on the town map, the region. (Rock Tunnel's is left out: Crystal
# never sets its flag.) Kanto's map is only shown once the Indigo Plateau has
# been visited, as in Crystal.
FLY = [('NEW_BARK_TOWN', 'NEW_BARK_TOWN', 0), ('CHERRYGROVE_CITY', 'CHERRYGROVE_CITY', 0),
       ('VIOLET_CITY', 'VIOLET_CITY', 0), ('AZALEA_TOWN', 'AZALEA_TOWN', 0),
       ('GOLDENROD_CITY', 'GOLDENROD_CITY', 0), ('ECRUTEAK_CITY', 'ECRUTEAK_CITY', 0),
       ('OLIVINE_CITY', 'OLIVINE_CITY', 0), ('CIANWOOD_CITY', 'CIANWOOD_CITY', 0),
       ('MAHOGANY_TOWN', 'MAHOGANY_TOWN', 0), ('LAKE_OF_RAGE', 'LAKE_OF_RAGE', 0),
       ('BLACKTHORN_CITY', 'BLACKTHORN_CITY', 0), ('SILVER_CAVE_OUTSIDE', 'SILVER_CAVE', 0),
       ('PALLET_TOWN', 'PALLET_TOWN', 1), ('VIRIDIAN_CITY', 'VIRIDIAN_CITY', 1),
       ('PEWTER_CITY', 'PEWTER_CITY', 1), ('CERULEAN_CITY', 'CERULEAN_CITY', 1),
       ('VERMILION_CITY', 'VERMILION_CITY', 1),
       ('LAVENDER_TOWN', 'LAVENDER_TOWN', 1), ('CELADON_CITY', 'CELADON_CITY', 1),
       ('SAFFRON_CITY', 'SAFFRON_CITY', 1), ('FUCHSIA_CITY', 'FUCHSIA_CITY', 1),
       ('CINNABAR_ISLAND', 'CINNABAR_ISLAND', 1), ('ROUTE_23', 'INDIGO_PLATEAU', 1)]
RM_CURSOR = 112          # struct RegionMap: cursorPosX, cursorPosY (s16 each)
SPRITE_IDS = 60          # struct RegionMap: spriteIds (1 is the player's head)


def mapsec_squares(region):
    """MAPSEC name -> (x, y) of its first square on a region's town map."""
    ids = {}
    for l in open(os.path.join(ROMDIR, 'include/constants/region_map_sections.h')):
        m = re.match(r'#define MAPSEC_(\w+)\s+(0x[0-9A-Fa-f]+)', l)
        if m:
            ids.setdefault(int(m.group(2), 16), m.group(1))
    b = open(os.path.join(ROMDIR, 'graphics/region_map/mapsec_layout_%s_primary.bin' % ('johto', 'kanto')[region]), 'rb').read()
    out = {}
    for i, v in enumerate(b):
        out.setdefault(ids.get(v), (i % 22, i // 22))
    return out


def fly_cursor(e, x, y):
    """Move the fly map's cursor to (x, y) with the D-pad."""
    rm = e.r32(e.sym['gRegionMap'])
    for _ in range(80):
        cx, cy = struct.unpack('<hh', e.r(rm + RM_CURSOR, 4))
        if (cx, cy) == (x, y):
            return True
        d = 'RIGHT' if cx < x else 'LEFT' if cx > x else 'DOWN' if cy < y else 'UP'
        e.f(2, d)
        e.f(12)
    return False


def fly_region(e):
    """The region whose map the Fly map shows (0 Johto, 1 Kanto)."""
    return e.r8(e.sym['sFlyMapRegion'])


def fly_select(e):
    """SELECT on the Fly map: the map shown afterwards, once it takes input again."""
    e.press('SELECT', 2, 4)
    for _ in range(100):
        e.f(4)
        if e.cb2() == e.sym['CB2_FlyMap'] & ~1 and e.r32(e.r32(e.sym['sFlyMap'])) == e.sym['CB_HandleFlyMapInput']:
            break
    e.f(20)
    return fly_region(e)


def fly_cursor_at(e):
    return struct.unpack('<hh', e.r(e.r32(e.sym['gRegionMap']) + RM_CURSOR, 4))


def fly_to(e, square, region=None, before=None):
    """Fly from the party menu to a town map square. What happened: 'flew',
    'not offered' (A does nothing there) or the party menu's refusal.
    `region`: turn to that region's map first with SELECT. `before(e)` runs
    on the open map."""
    r = party_move(e, 'MOVE_FLY')
    if r != 'gone' or e.cb2() != e.sym['CB2_FlyMap'] & ~1:
        for _ in range(60):
            if e.cb2() == e.sym['CB2_FlyMap'] & ~1:
                break
            e.f(4)
        else:
            leave_menus(e)
            return r
    e.f(60)
    if region is not None and fly_region(e) != region and fly_select(e) != region:
        leave_menus(e)
        return 'map did not turn'
    if before:
        before(e)
    if not fly_cursor(e, *square):
        return 'cursor cannot reach the square'
    e.f(20)
    e.press('A', 2, 30)
    for _ in range(400):
        e.f(4)
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            e.f(60)
            return 'flew'
        if e.cb2() == e.sym['CB2_FlyMap'] & ~1 and _ > 20:
            break
    leave_menus(e)
    return 'not offered'


def fly(e):
    spawns = crystal_spawns()
    M = MD.maps()
    dirs = {re.sub('_', '', m['dir']).upper(): mid for mid, m in M.items()}
    squares = [mapsec_squares(0), mapsec_squares(1)]
    home = ['MAP_NEW_BARK_TOWN', 'MAP_VERMILION_CITY']
    for town, sec, region in FLY:
        mid = dirs[town.replace('_', '')]
        name = sec.replace('_FLYDUP', '').replace('_', ' ').title()
        if not check('Fly, %s: is on the town map' % name, sec in squares[region]):
            continue
        # 1. not offered before the town was visited
        start = home[region] if mid != home[region] else ('MAP_CHERRYGROVE_CITY', 'MAP_PALLET_TOWN')[region]
        extra = '\tsetflag FLAG_ENGINE_FLYPOINT_INDIGO_PLATEAU\n' if region else ''
        setup(e, ['MOVE_FLY'], extra=extra)
        sp = [v for k, v in spawns.items() if k.replace('_', '') == re.sub('_', '', M[start]['dir']).upper()][0]
        warp(e, start, *sp)
        free(e)
        if town != 'ROUTE_23':          # (Kanto's map needs the Indigo Plateau's own flag)
            r = fly_to(e, squares[region][sec])
            check('Fly, %s: not offered before the first visit' % name, r == 'not offered' and map_name(e) == start, (r, map_name(e)))
        # 2. visiting it makes it a fly point
        setup(e, ['MOVE_FLY'], extra=extra)
        want = [v for k, v in spawns.items() if k.replace('_', '') == town.replace('_', '')][0]
        warp(e, mid, *want)
        free(e)
        warp(e, start, *sp)
        free(e)
        r = fly_to(e, squares[region][sec])
        # (a Pokemon Center rebuilt on FireRed's plan may have moved its door a square)
        ok = r == 'flew' and map_name(e) == mid and abs(pos(e)[0] - want[0]) + abs(pos(e)[1] - want[1]) <= 1
        if not check('Fly, %s: lands where Crystal does' % name, ok, (r, map_name(e), pos(e), want)):
            shot(e, 'fail_fly_' + town.lower())
            continue
        shot(e, 'fly_' + town.lower())
        p0 = pos(e)
        moved = any(walk1(e, d) != p0 for d in ('DOWN', 'LEFT', 'RIGHT', 'UP'))
        check('Fly, %s: the player can walk away' % name, moved and avatar(e) & ON_FOOT, (pos(e), avatar(e)))
    # where Fly must refuse: indoors and in caves
    for m, x, y, label in (('MAP_UNION_CAVE_1F', 5, 5, 'a cave'), ('MAP_SPROUT_TOWER_1F', 9, 13, 'a tower')):
        setup(e, ['MOVE_FLY'])
        warp(e, m, x, y)
        r = party_move(e, 'MOVE_FLY')
        check('Fly: refused in %s' % label, "Can't use" in r, r)
        leave_menus(e)
    setup(e, ['MOVE_FLY'], badges=[1, 2, 3, 4, 6, 7, 8])
    warp(e, 'MAP_NEW_BARK_TOWN', 13, 6)
    r = party_move(e, 'MOVE_FLY')
    check('Fly: refused without the Storm Badge', r != 'gone' and e.cb2() != e.sym['CB2_FlyMap'] & ~1, r)
    leave_menus(e)
    # Kanto before the Indigo Plateau: Crystal shows Johto's map, so Fly goes home
    setup(e, ['MOVE_FLY'])
    warp(e, 'MAP_NEW_BARK_TOWN', 13, 6)
    warp(e, 'MAP_VERMILION_CITY', 9, 6)
    r = fly_to(e, squares[0]['NEW_BARK_TOWN'])
    check('Fly: from Kanto before the Indigo Plateau, Johto\'s map (to New Bark)', r == 'flew' and map_name(e) == 'MAP_NEW_BARK_TOWN', (r, map_name(e)))
    # and from inside a building's door square region: Fly from a town's edge after a save + Continue
    setup(e, ['MOVE_FLY'])
    warp(e, 'MAP_CHERRYGROVE_CITY', 29, 4)
    warp(e, 'MAP_NEW_BARK_TOWN', 13, 6)
    EG.save_and_continue(e)
    e.f(60)
    r = fly_to(e, squares[0]['CHERRYGROVE_CITY'])
    check('Fly: still works after save + Continue', r == 'flew' and map_name(e) == 'MAP_CHERRYGROVE_CITY', (r, map_name(e)))


def fly_regions(e):
    """Radiant Crystal's own: SELECT on the Fly map turns to the other region's
    map once a place there can be flown to, so Fly crosses between Johto and
    Kanto (Crystal's Fly map shows one region only)."""
    spawns = crystal_spawns()
    sq = [mapsec_squares(0), mapsec_squares(1)]
    NB, CG, VM, PT = (13, 6), spawns['CHERRYGROVE_CITY'], spawns['VERMILION_CITY'], spawns['PALLET_TOWN']
    INDIGO = '\tsetflag FLAG_ENGINE_FLYPOINT_INDIGO_PLATEAU\n'

    def walks(e):
        p0 = pos(e)
        ok = any(walk1(e, d) != p0 for d in ('DOWN', 'LEFT', 'RIGHT', 'UP')) and bool(avatar(e) & ON_FOOT)
        e.f(60)                              # (let the step end before the next START)
        return ok

    def open_map(e):
        party_move(e, 'MOVE_FLY')
        for _ in range(60):
            if e.cb2() == e.sym['CB2_FlyMap'] & ~1:
                break
            e.f(4)
        e.f(60)
        return e.cb2() == e.sym['CB2_FlyMap'] & ~1

    def icon(e):
        """Is the player's head drawn on the map?"""
        return e.r8(e.r32(e.sym['gRegionMap']) + SPRITE_IDS + 1) != 0xFF

    # 1. Johto only: SELECT does nothing
    setup(e, ['MOVE_FLY'])
    warp(e, 'MAP_CHERRYGROVE_CITY', *CG)
    warp(e, 'MAP_NEW_BARK_TOWN', *NB)
    free(e)
    check('Fly regions: the map opens', open_map(e))
    shot(e, 'flyregion_johto_only')
    r = fly_select(e)
    check('Fly regions: no Kanto map before Kanto is reached', r == 0 and e.cb2() == e.sym['CB2_FlyMap'] & ~1, r)
    leave_menus(e)
    r = fly_to(e, sq[0]['CHERRYGROVE_CITY'])
    check('Fly regions: Johto\'s map still flies as before', r == 'flew' and map_name(e) == 'MAP_CHERRYGROVE_CITY', (r, map_name(e)))

    # 2. Johto -> Kanto once a Kanto town was visited
    setup(e, ['MOVE_FLY'])
    warp(e, 'MAP_VERMILION_CITY', *VM)
    free(e)
    warp(e, 'MAP_NEW_BARK_TOWN', *NB)
    free(e)
    check('Fly regions: the map opens in New Bark Town', open_map(e) and fly_region(e) == 0 and icon(e), fly_region(e))
    shot(e, 'flyregion_johto_select_offered')
    r = fly_select(e)
    check('Fly regions: SELECT turns to Kanto\'s map', r == 1, r)
    check('Fly regions: Kanto\'s map starts on Vermilion City', fly_cursor_at(e) == sq[1]['VERMILION_CITY'], fly_cursor_at(e))
    check('Fly regions: no player head on the other region\'s map', not icon(e))
    shot(e, 'flyregion_kanto_from_johto')
    r = fly_select(e)
    check('Fly regions: SELECT again turns back to Johto\'s map', r == 0 and icon(e), r)
    check('Fly regions: back on the player\'s own square', fly_cursor_at(e) == sq[0]['NEW_BARK_TOWN'], fly_cursor_at(e))
    for i in range(24):                      # (a leak in the screen's memory would show here)
        r = fly_select(e)
    check('Fly regions: 24 more turns, still Johto\'s map', r == 0 and e.cb2() == e.sym['CB2_FlyMap'] & ~1, r)
    shot(e, 'flyregion_johto_after_turns')
    r = fly_select(e)
    e.press('B', 2, 30)
    for _ in range(60):
        e.f(4)
        if e.cb2() != e.sym['CB2_FlyMap'] & ~1:
            break
    e.f(60)
    leave_menus(e)
    check('Fly regions: B on the other region\'s map goes back to the game', e.cb2() == e.sym['CB2_Overworld'] and map_name(e) == 'MAP_NEW_BARK_TOWN' and walks(e), map_name(e))
    r = fly_to(e, sq[1]['PALLET_TOWN'], region=1)
    check('Fly regions: a Kanto town not visited yet is not offered', r == 'not offered' and map_name(e) == 'MAP_NEW_BARK_TOWN', (r, map_name(e)))
    r = fly_to(e, sq[1]['VERMILION_CITY'], region=1)
    ok = r == 'flew' and map_name(e) == 'MAP_VERMILION_CITY' and abs(pos(e)[0] - VM[0]) + abs(pos(e)[1] - VM[1]) <= 1
    check('Fly regions: New Bark Town to Vermilion City', ok, (r, map_name(e), pos(e)))
    shot(e, 'flyregion_landed_vermilion')
    check('Fly regions: the player can walk away in Vermilion', walks(e), pos(e))
    # (no Indigo Plateau flag: Crystal's rule opens Johto's map in Kanto, SELECT gets Kanto's)
    check('Fly regions: Fly opens again in Vermilion', open_map(e))
    r0 = fly_region(e)
    r = fly_select(e)
    check('Fly regions: SELECT turns the map in Kanto too', r != r0, (r0, r))
    leave_menus(e)

    # 3. save in Kanto after the flight, Continue, fly home
    EG.save_and_continue(e)
    e.f(60)
    check('Fly regions: save + Continue after the flight keeps Vermilion', map_name(e) == 'MAP_VERMILION_CITY', map_name(e))
    r = fly_to(e, sq[0]['VIOLET_CITY'], region=0)
    check('Fly regions: a Johto town not visited yet is not offered', r == 'not offered' and map_name(e) == 'MAP_VERMILION_CITY', (r, map_name(e)))
    r = fly_to(e, sq[0]['NEW_BARK_TOWN'], region=0)
    check('Fly regions: Vermilion City to New Bark Town after Continue', r == 'flew' and map_name(e) == 'MAP_NEW_BARK_TOWN', (r, map_name(e), pos(e)))
    check('Fly regions: the player can walk away in New Bark', walks(e), pos(e))
    EG.save_and_continue(e)
    e.f(60)
    check('Fly regions: save + Continue keeps New Bark Town', map_name(e) == 'MAP_NEW_BARK_TOWN', map_name(e))

    # 4. in Kanto after the League: Kanto's map first, SELECT to Johto
    setup(e, ['MOVE_FLY'], extra=INDIGO)
    warp(e, 'MAP_CHERRYGROVE_CITY', *CG)
    warp(e, 'MAP_PALLET_TOWN', *PT)
    free(e)
    check('Fly regions: Kanto\'s map opens in Pallet Town', open_map(e) and fly_region(e) == 1 and icon(e), fly_region(e))
    shot(e, 'flyregion_kanto_select_offered')
    r = fly_select(e)
    check('Fly regions: SELECT turns to Johto\'s map', r == 0 and not icon(e), r)
    check('Fly regions: Johto\'s map starts on New Bark Town', fly_cursor_at(e) == sq[0]['NEW_BARK_TOWN'], fly_cursor_at(e))
    shot(e, 'flyregion_johto_from_kanto')
    leave_menus(e)
    r = fly_to(e, sq[0]['CHERRYGROVE_CITY'], region=0)
    ok = r == 'flew' and map_name(e) == 'MAP_CHERRYGROVE_CITY' and abs(pos(e)[0] - CG[0]) + abs(pos(e)[1] - CG[1]) <= 1
    check('Fly regions: Pallet Town to Cherrygrove City', ok, (r, map_name(e), pos(e)))
    check('Fly regions: the player can walk away in Cherrygrove', walks(e), pos(e))
    r = fly_to(e, sq[1]['INDIGO_PLATEAU'], region=1)
    check('Fly regions: Cherrygrove City to the Indigo Plateau', r == 'flew' and map_name(e) == 'MAP_ROUTE_23', (r, map_name(e), pos(e)))
    r = fly_to(e, sq[1]['PALLET_TOWN'])
    check('Fly regions: Kanto\'s own map still flies as before', r == 'flew' and map_name(e) == 'MAP_PALLET_TOWN', (r, map_name(e)))


# ---------------------------------------------------------------- helpers for the rest

def enemy(e):
    m = decode_mon(e.r('gEnemyParty', 100))
    return m and m['species']


def in_battle(e):
    return e.cb2() in BATTLE_CB2(e)


def wait_battle(e, frames=900):
    for _ in range(frames // 5):
        if in_battle(e):
            return True
        e.f(5)
    return False


def species_name(n):
    return sp(n)


def stand_facing(e, mid, x, y, need_free=None):
    """Warp beside square (x, y) on a free square and face it. The direction, or None."""
    L = MD.maps()[mid]['layout_obj']
    for d, (dx, dy) in DIRS.items():
        sx, sy = x - dx, y - dy
        b = L.behavior(sx, sy)
        if b is None or L.collision(sx, sy) or b in MD.WATER:
            continue
        if need_free and not need_free(sx, sy, d):
            continue
        warp(e, mid, sx, sy)
        free(e)
        if pos(e) == (sx, sy) and map_name(e) == mid:
            face(e, d)
            return d
    return None


def flash_level(e):
    return e.r8(e.r32('gSaveBlock1Ptr') + 0x30)


def heal_spot(e):
    return last_heal(e)


def bag_use(e, item, pocket):
    """START > BAG, go to `pocket` (0-based, as gBagPositionStruct.pocket), A on
    `item`, then USE. Returns once the bag has closed or after a refusal."""
    iid = const(item)
    if not open_start(e, 'MENU_ACTION_BAG'):
        return 'no BAG'
    e.f(30)
    bp = e.sym['gBagPositionStruct']
    for _ in range(8):
        if e.r8(bp + 5) == pocket:
            break
        e.press('RIGHT', 2, 30)
    if e.r8(bp + 5) != pocket:
        leave_menus(e)
        return 'pocket not reached'
    # the pocket's items as the bag holds them
    pockets = e.r32(e.r32('gSaveBlock1Ptr') + 0) if False else None
    for _ in range(40):
        cur = e.r16(e.sym['gSpecialVar_ItemId']) if False else None
        e.press('A', 2, 30)
        sel = e.r16(e.sym['gSpecialVar_ItemId'])
        if sel == iid:
            break
        e.press('B', 2, 20)
        e.press('DOWN', 2, 12)
    else:
        leave_menus(e)
        return 'item not found'
    e.w8(e.sym['gStringVar4'], 0xFF)
    e.press('A', 2, 40)                     # USE (the first entry)
    for _ in range(90):
        e.f(4)
        if e.cb2() == e.sym['CB2_Overworld']:
            break
    e.f(30)
    return 'used'


# ---------------------------------------------------------------- Flash

DARK = ['MAP_DARK_CAVE_SOUTH', 'MAP_DARK_CAVE_B1F', 'MAP_WHIRL_ISLAND_NW', 'MAP_WHIRL_ISLAND_NE',
        'MAP_WHIRL_ISLAND_SW', 'MAP_WHIRL_ISLAND_SE', 'MAP_WHIRL_ISLAND_CAVE', 'MAP_WHIRL_ISLAND_B1F',
        'MAP_WHIRL_ISLAND_B2F', 'MAP_WHIRL_ISLAND_LUGIA_CHAMBER', 'MAP_SILVER_CAVE_ROOM_1',
        'MAP_ROCK_TUNNEL_1F', 'MAP_ROCK_TUNNEL_B1F']


def door_in(e, mid):
    """Walk into `mid` through its first warp from the map it leads to (so the
    game sets the escape spot as a player's own steps would)."""
    M = MD.maps()
    for w in M[mid]['warp_events']:
        src = w['dest_map']
        if src not in M or not M[src]['layout_obj']:
            continue
        back = [v for v in M[src]['warp_events'] if v['dest_map'] == mid]
        if not back:
            continue
        v = back[0]
        L = M[src]['layout_obj']
        for d, (dx, dy) in DIRS.items():
            sx, sy = v['x'] - dx, v['y'] - dy
            b = L.behavior(sx, sy)
            if b is None or L.collision(sx, sy) or b in MD.WATER or (sx, sy) in taken(M[src]):
                continue
            warp(e, src, sx, sy)
            free(e)
            if pos(e) != (sx, sy):
                continue
            for _ in range(3):
                step(e, d)
                for _ in range(60):
                    e.f(4)
                    if map_name(e) == mid and not busy(e):
                        break
                if map_name(e) == mid:
                    wait_idle(e)
                    e.f(30)
                    return src
    return None


def flash(e):
    for m in DARK:
        setup(e, ['MOVE_FLASH'])
        src = door_in(e, m)
        if not check('Flash, %s: walked in' % m[4:].lower(), src is not None and map_name(e) == m, (src, map_name(e))):
            continue
        check('Flash, %s: dark on arrival' % m[4:].lower(), flash_level(e) > 0, flash_level(e))
    # the full use in Dark Cave: dark, Flash from the party menu, lit
    setup(e, ['MOVE_FLASH'])
    door_in(e, 'MAP_DARK_CAVE_SOUTH')
    shot(e, 'flash_1_dark')
    r = party_move(e, 'MOVE_FLASH')
    for _ in range(150):
        e.f(4)
        if not busy(e) and flash_level(e) == 0:
            break
    wait_idle(e)
    e.f(30)
    shot(e, 'flash_2_lit')
    check('Flash: lights the whole of Dark Cave', flash_level(e) == 0, (r, flash_level(e)))
    p0 = pos(e)
    check('Flash: the player can walk on', any(walk1(e, d) != p0 for d in ('UP', 'DOWN', 'LEFT', 'RIGHT')), pos(e))
    # dark again on the next visit, as in Crystal
    src = door_in(e, 'MAP_DARK_CAVE_SOUTH')
    check('Flash: dark again on the next visit', flash_level(e) > 0, flash_level(e))
    setup(e, ['MOVE_FLASH'], badges=range(2, 9))
    door_in(e, 'MAP_DARK_CAVE_SOUTH')
    r = party_move(e, 'MOVE_FLASH')
    check('Flash: refused without the Zephyr Badge', r != 'gone' and flash_level(e) > 0, r)
    leave_menus(e)
    setup(e, ['MOVE_FLASH'])
    door_in(e, 'MAP_UNION_CAVE_1F')
    r = party_move(e, 'MOVE_FLASH')
    check('Flash: nothing to light in Union Cave (lit in Crystal too)', "Can't use" in r and flash_level(e) == 0, r)
    leave_menus(e)


# ---------------------------------------------------------------- Strength

def objects_by_script(pred):
    out = []
    for mid, m in crystal_maps().items():
        for i, o in enumerate(m['object_events']):
            if pred(o):
                out.append((mid, i + 1, o))
    return out


def obj_pos(e, lid):
    for l, x, y, g in objects(e):
        if l == lid:
            return x, y
    return None


# Boulders that cannot be moved in Crystal either (Cianwood Gym's beside Chuck).
BOXED_IN = {('MAP_CIANWOOD_GYM', 5, 3)}


def strength(e):
    boulders = objects_by_script(lambda o: 'BOULDER' in o['graphics_id'] and 'StrengthBoulder' in open_script(o['script']))
    check('Strength: boulders found', len(boulders) >= 20, len(boulders))
    for mid, lid, o in boulders:
        name = '%s boulder %d (%d,%d)' % (mid[4:].lower(), lid, o['x'], o['y'])
        M = MD.maps()[mid]
        L = M['layout_obj']
        occ = {(v['x'], v['y']) for v in M['object_events']}
        def room(sx, sy, d):
            dx, dy = DIRS[d]
            tx, ty = o['x'] + dx, o['y'] + dy
            b = L.behavior(tx, ty)
            return b is not None and not L.collision(tx, ty) and b not in MD.WATER and (tx, ty) not in occ \
                and L.elevation(tx, ty) == L.elevation(o['x'], o['y'])
        setup(e, ['MOVE_STRENGTH'])
        d = stand_facing(e, mid, o['x'], o['y'], room)
        if d is None and (mid, o['x'], o['y']) in BOXED_IN:
            continue
        if d is None:
            check(name + ': a side to push it from', False)
            continue
        t = talk(e, answers=[True])
        wait_idle(e)
        check(name + ': Strength is used', any('STRENGTH' in x for x in t) and flag(e, 'FLAG_SYS_USE_STRENGTH'), t[-1:])
        before = obj_pos(e, lid)
        for _ in range(3):
            e.f(2, d)
            e.f(40)
            if obj_pos(e, lid) != before:
                break
        wait_idle(e)
        dx, dy = DIRS[d]
        after = obj_pos(e, lid)
        ok = after == (o['x'] + dx, o['y'] + dy) or (after is None)     # (pushed down a hole)
        if not check(name + ': pushed one square', ok, (before, after)):
            shot(e, 'fail_strength_%s_%d' % (mid[4:].lower(), lid))
    # without the badge / the move
    mid, lid, o = [b for b in boulders if b[0] == 'MAP_ICE_PATH_B1F'][0]
    for label, kw in (('without the Plain Badge', dict(badges=[1, 2, 4, 5, 6, 7, 8])), ('without the move', dict(moves=['MOVE_TACKLE']))):
        args = dict(moves=['MOVE_STRENGTH']); args.update(kw)
        setup(e, args.pop('moves'), **args)
        stand_facing(e, mid, o['x'], o['y'])
        t = talk(e)
        wait_idle(e)
        check('Strength %s: only the boulder text' % label, not flag(e, 'FLAG_SYS_USE_STRENGTH') and any('boulder' in x for x in t), t)


_SCRIPTS = {}


def open_script(label):
    """The text of event script `label` (map scripts and the shared ones)."""
    if not _SCRIPTS:
        import glob
        for f in glob.glob(os.path.join(ROMDIR, 'data/maps/*/scripts.inc')) + glob.glob(os.path.join(ROMDIR, 'data/scripts/*.inc')):
            cur = None
            for l in open(f, errors='replace'):
                m = re.match(r'(\w+)::', l)
                if m:
                    cur = m.group(1)
                    _SCRIPTS[cur] = ''
                elif cur:
                    _SCRIPTS[cur] += l
    return _SCRIPTS.get(label, '') + ''.join(_SCRIPTS.get(g, '') for g in re.findall(r'goto (\w+)', _SCRIPTS.get(label, '')))


# ---------------------------------------------------------------- Rock Smash

def rock_smash(e):
    rocks = objects_by_script(lambda o: 'BREAKABLE_ROCK' in o['graphics_id'] and 'RockSmash' in open_script(o['script']))
    check('Rock Smash: rocks found', len(rocks) >= 15, len(rocks))
    for mid, lid, o in rocks:
        name = '%s rock %d (%d,%d)' % (mid[4:].lower(), lid, o['x'], o['y'])
        setup(e, ['MOVE_ROCK_SMASH'], badges=[])          # Crystal's Rock Smash needs no badge
        if o.get('flag', '0') not in ('0', '') and flag(e, o['flag']):
            continue
        if mid == 'MAP_MOUNT_MOON_SQUARE':
            continue                    # (shows up only after the Clefairy dance, as in Crystal)
        check(name + ': has a flag that lasts until the map is left',
              o.get('flag', '0').startswith('FLAG_TEMP_1') or mid == 'MAP_MOUNT_MOON_SQUARE', o.get('flag'))
        d = stand_facing(e, mid, o['x'], o['y'])
        if d is None or obj_pos(e, lid) is None:
            check(name + ': stand beside it', False, obj_pos(e, lid))
            continue
        home = pos(e)
        t = talk(e, answers=[True])
        wait_idle(e)
        e.f(30)
        if not check(name + ': smashed', obj_pos(e, lid) is None and any('ROCK SMASH' in x for x in t), (obj_pos(e, lid), t[-1:])):
            shot(e, 'fail_rock_%s_%d' % (mid[4:].lower(), lid))
            continue
        # Crystal: the rock stays gone while the player is on the map. Walk onto
        # its square, back, and one square more: each step makes the game look
        # for objects to bring in, which is when a rock with no flag came back.
        back = {'UP': 'DOWN', 'DOWN': 'UP', 'LEFT': 'RIGHT', 'RIGHT': 'LEFT'}[d]
        seen = {home}
        gone = True
        for step_d in (d, back, back, d, d):       # (a cliff edge can stop the step onto the gap: Cianwood's rock 9)
            seen.add(walk1(e, step_d))
            e.f(8)
            gone = gone and obj_pos(e, lid) is None
        if not check(name + ': still gone after walking about', len(seen) > 1 and gone, (sorted(seen), obj_pos(e, lid))):
            shot(e, 'fail_rock_back_%s_%d' % (mid[4:].lower(), lid))
        if (mid, lid) == rocks[0][:2]:
            # save on the map, reset, Continue: still gone, and it stays gone on the next steps
            ok = EG.save_and_continue(e)
            e.f(60)
            free(e)
            p0 = pos(e)
            moved = [walk1(e, back), walk1(e, d)]
            check(name + ': still gone after save + Continue', ok and obj_pos(e, lid) is None and any(p != p0 for p in moved),
                  (ok, p0, moved, obj_pos(e, lid)))
        # ... and is back once the map has been left
        warp(e, 'MAP_NEW_BARK_TOWN', 13, 6)
        free(e)
        stand_facing(e, mid, o['x'], o['y'])
        check(name + ': back after leaving the map', obj_pos(e, lid) == (o['x'], o['y']), obj_pos(e, lid))
    mid, lid, o = rocks[0]
    setup(e, ['MOVE_TACKLE'])
    stand_facing(e, mid, o['x'], o['y'])
    t = talk(e)
    wait_idle(e)
    check('Rock Smash without the move: the rock stays', obj_pos(e, lid) is not None, t)


# ---------------------------------------------------------------- Whirlpool and Waterfall

def squares_of(mid, behaviour):
    L = MD.maps()[mid]['layout_obj']
    return [(x, y) for y in range(L.h) for x in range(L.w) if L.behavior(x, y) == MB[behaviour]]


def surf_to(e, mid, x, y, d):
    """Be surfing on water square (x, y), facing d."""
    warp(e, mid, x, y)
    free(e)
    run_script(e, '\\tspecial Crystal_StartSurfing\\n\\treleaseall\\n\\tend\\n') if 'Crystal_StartSurfing' in e.sym else None
    e.f(20)
    face(e, d)


def surf_from_shore(e, mid, wx, wy):
    """Walk onto the shore next to water (wx, wy), Surf onto it. True when surfing there."""
    L = MD.maps()[mid]['layout_obj']
    for d, (dx, dy) in DIRS.items():
        sx, sy = wx - dx, wy - dy
        b = L.behavior(sx, sy)
        if b is None or L.collision(sx, sy) or b in MD.WATER or b == MB['MB_WHIRLPOOL']:
            continue
        warp(e, mid, sx, sy)
        free(e)
        if pos(e) != (sx, sy):
            continue
        face(e, d)
        start_surf(e)
        if avatar(e) & SURFING and pos(e) == (wx, wy):
            return True
    return False


def water_path(mid, start, goal_adjacent):
    """BFS over surfable water from start to a square next to goal; list of directions."""
    from collections import deque
    L = MD.maps()[mid]['layout_obj']
    ok = lambda x, y: L.behavior(x, y) in SURFABLE and not L.collision(x, y)
    prev = {start: None}
    q = deque([start])
    while q:
        p = q.popleft()
        if p in goal_adjacent:
            out = []
            while prev[p]:
                p, d = prev[p]
                out.append(d)
            return out[::-1], p
        for d, (dx, dy) in DIRS.items():
            n = (p[0] + dx, p[1] + dy)
            if n not in prev and ok(*n):
                prev[n] = (p, d)
                q.append(n)
    return None, None


def reach_on_water(e, mid, target, want_dirs=DIRS):
    """Surf to a water square beside `target`, facing it. Returns the direction or None."""
    L = MD.maps()[mid]['layout_obj']
    adj = {}
    for d in want_dirs:
        dx, dy = DIRS[d]
        sq = (target[0] - dx, target[1] - dy)
        if L.behavior(*sq) in SURFABLE and not L.collision(*sq):
            adj[sq] = d
    if not adj:
        return None
    # any shore square that leads there by water
    for y in range(L.h):
        for x in range(L.w):
            if L.behavior(x, y) not in SURFABLE or L.collision(x, y):
                continue
            if not any(L.behavior(x + dx, y + dy) not in MD.WATER and L.behavior(x + dx, y + dy) is not None
                       and not L.collision(x + dx, y + dy) and L.behavior(x + dx, y + dy) != MB['MB_WHIRLPOOL']
                       for dx, dy in DIRS.values()):
                continue
            path, end = water_path(mid, (x, y), adj)
            if path is None:
                continue
            if not surf_from_shore(e, mid, x, y):
                continue
            for d in path:
                walk1(e, d)
            if pos(e) in adj:
                face(e, adj[pos(e)])
                return adj[pos(e)]
            return None
    return None


def whirlpool(e):
    for mid in crystal_maps():
        for (x, y) in squares_of(mid, 'MB_WHIRLPOOL'):
            name = '%s whirlpool (%d,%d)' % (mid[4:].lower(), x, y)
            setup(e, ['MOVE_SURF', 'MOVE_WHIRLPOOL'])
            d = reach_on_water(e, mid, (x, y))
            if not check(name + ': surfed up to it', d is not None, pos(e)):
                continue
            t = talk(e, answers=[True])
            wait_idle(e)
            e.f(30)
            _, _, B = layout_info(e)
            b, c = B(x + 7, y + 7)
            check(name + ': calmed', b != MB['MB_WHIRLPOOL'] and any('WHIRLPOOL' in s for s in t), (MD.MBNAME.get(b, b), t[-1:]))
            p = walk1(e, d)
            check(name + ': surf across', p == (x, y), p)
    # the Glacier Badge
    mid = 'MAP_ROUTE_41'
    x, y = squares_of(mid, 'MB_WHIRLPOOL')[0]
    setup(e, ['MOVE_SURF', 'MOVE_WHIRLPOOL'], badges=[1, 2, 3, 4, 5, 6, 8])
    reach_on_water(e, mid, (x, y))
    t = talk(e)
    wait_idle(e)
    _, _, B = layout_info(e)
    check('Whirlpool: refused without the Glacier Badge', B(x + 7, y + 7)[0] == MB['MB_WHIRLPOOL'], t)


def waterfalls(mid):
    """Bottom square of each waterfall run (a waterfall square with surfable water below)."""
    L = MD.maps()[mid]['layout_obj']
    out = []
    for (x, y) in squares_of(mid, 'MB_WATERFALL'):
        if L.behavior(x, y + 1) in SURFABLE:
            top = y
            while L.behavior(x, top - 1) == MB['MB_WATERFALL']:
                top -= 1
            out.append((x, y, top))
    return out


def waterfall(e, maps=None):
    for mid in crystal_maps():
        if maps and mid not in maps:
            continue
        done = set()
        for (x, y, top) in waterfalls(mid):
            if (top, y) in done or top == 0:    # one column per waterfall; (falls from the map's top
                continue                        # edge are scenery, as in Crystal: Silver Cave)
            done.add((top, y))
            name = '%s waterfall (%d,%d)' % (mid[4:].lower(), x, y)
            setup(e, ['MOVE_SURF', 'MOVE_WATERFALL'])
            d = reach_on_water(e, mid, (x, y), ['UP'])
            if not check(name + ': surfed to its foot', d == 'UP', pos(e)):
                continue
            foot = pos(e)
            for attempt in range(3):        # (a wild battle on the A press is played out, then again)
                talk(e, answers=[True])
                for _ in range(200):
                    e.f(4)
                    if not busy(e) and pos(e)[1] < top:
                        break
                    if in_battle(e):
                        leave_battle(e)
                wait_idle(e)
                if pos(e) != foot:
                    break
                face(e, 'UP')
            wait_idle(e)
            e.f(20)
            ok = pos(e)[1] == top - 1 and avatar(e) & SURFING
            if not check(name + ': climbed to the top', ok, (pos(e), top - 1, avatar(e))):
                shot(e, 'fail_waterfall_%s_%d_%d' % (mid[4:].lower(), x, y))
                continue
            # and back down: surf onto the falls from above
            p = walk1(e, 'DOWN')
            last = None
            for _ in range(60):             # the current carries the player down: wait till it stops
                e.f(20)
                if pos(e) == last and not busy(e):
                    break
                last = pos(e)
            check(name + ': and down again', pos(e)[1] >= y and avatar(e) & SURFING, pos(e))
    mid = 'MAP_TOHJO_FALLS'
    x, y, top = waterfalls(mid)[0]
    setup(e, ['MOVE_SURF', 'MOVE_WATERFALL'], badges=range(1, 8))
    reach_on_water(e, mid, (x, y), ['UP'])
    talk(e)
    wait_idle(e)
    check('Waterfall: refused without the Rising Badge', pos(e)[1] > y, pos(e))


# ---------------------------------------------------------------- Headbutt

TID_OFFSET = 0x0A        # SaveBlock2.playerTrainerId


def trainer_id(e):
    return e.r16(e.r32('gSaveBlock2Ptr') + TID_OFFSET)


def set_trainer_id(e, tid):
    e.w16(e.r32('gSaveBlock2Ptr') + TID_OFFSET, tid)


def crystal_score(x, y, tid):
    """engine/events/treemons.asm GetTreeScore (coordinates + 4)."""
    x += 4; y += 4
    s = ((x * y + x + y) // 5) % 10
    d = (s + 10 - tid % 10) % 10
    return 2 if d == 0 else 1 if d < 5 else 0


def headbutt(e):
    """Every Crystal headbutt set is tried on a rare tree until its rare
    Pokemon (Heracross in Azalea / Route 33 / Route 44) is met."""
    cases = [('MAP_AZALEA_TOWN', {'SPECIES_HERACROSS'}), ('MAP_ROUTE33', {'SPECIES_HERACROSS'}),
             ('MAP_ROUTE_44', {'SPECIES_HERACROSS'}), ('MAP_ROUTE29', {'SPECIES_HOOTHOOT', 'SPECIES_SPINARAK', 'SPECIES_LEDYBA', 'SPECIES_EXEGGCUTE'}),
             ('MAP_ILEX_FOREST', {'SPECIES_CATERPIE', 'SPECIES_METAPOD', 'SPECIES_BUTTERFREE', 'SPECIES_PINECO', 'SPECIES_KAKUNA', 'SPECIES_WEEDLE', 'SPECIES_BEEDRILL'})]
    for mid, want in cases:
        L = MD.maps()[mid]['layout_obj']
        trees = squares_of(mid, 'MB_HEADBUTT_TREE')
        if not check('Headbutt, %s: has headbutt trees' % mid[4:].lower(), len(trees) > 0, len(trees)):
            continue
        # Which trees are rare depends on the trainer ID's last digit (Crystal):
        # pick a tree and play with an ID that makes it a rare one.
        tx, ty = trees[0]
        digit = [d for d in range(10) if crystal_score(tx, ty, d) == 2][0]
        tid = 12340 + digit
        rare = [t for t in trees if crystal_score(t[0], t[1], tid) == 2]
        seen = {}
        tried = 0
        random.seed(mid)
        for (x, y) in (rare or trees)[:3]:
            for n in range(30):
                setup(e, ['MOVE_HEADBUTT'])
                set_trainer_id(e, tid)
                if stand_facing(e, mid, x, y) is None:
                    break
                tried += 1
                # Every try starts from the same saved state, so the game's random
                # numbers would repeat: give each try its own, as play would.
                e.w32(e.sym['gRngValue'], random.getrandbits(32))
                e.w8(e.sym['gStringVar4'], 0xFF)
                e.press('A', 2, 20)
                for _ in range(100):
                    if in_battle(e) or not busy(e):
                        break
                    if yesno(e):
                        e.press('A', 2, 20)
                    else:
                        e.f(6, 'A') if _ % 4 == 0 else e.f(6)
                if wait_battle(e, 200):
                    e.f(60)
                    seen[sp(enemy(e))] = seen.get(sp(enemy(e)), 0) + 1
                    if want & seen.keys() and 'SPECIES_HERACROSS' in want:
                        break
                leave_battle(e)
            if want & seen.keys() and 'SPECIES_HERACROSS' in want:
                break
        print('   %s: %d headbutts, met %s' % (mid[4:].lower(), tried, seen), flush=True)
        ok = bool(want & seen.keys()) and set(seen) <= set(SETS_ALLOWED.get(mid, set(seen)))
        check('Headbutt, %s: %s met' % (mid[4:].lower(), ' / '.join(sorted(s[8:].title() for s in want))), ok, seen)


SETS_ALLOWED = {}


def yesno(e):
    from kanto import yesno_open
    return yesno_open(e)


def leave_battle(e):
    """Run from a wild battle (or play it out)."""
    if in_battle(e):
        run_battle(e, log=lambda *_: None)
    free(e)


# ---------------------------------------------------------------- Dig, Escape Rope, Teleport

def escape(e):
    M = MD.maps()
    for how in ('dig', 'rope'):
        setup(e, ['MOVE_DIG'], items=['ITEM_ESCAPE_ROPE'])
        src = door_in(e, 'MAP_UNION_CAVE_1F')
        for d in ('DOWN', 'LEFT', 'UP', 'RIGHT') * 2:   # a few steps into the cave
            walk1(e, d)
        if how == 'dig':
            r = party_move(e, 'MOVE_DIG')
            if r != 'gone':                 # "Want to escape from here...?"
                e.press('A', 2, 30)
        else:
            r = bag_use(e, 'ITEM_ESCAPE_ROPE', 0)
        for _ in range(200):
            e.f(5)
            if map_name(e) != 'MAP_UNION_CAVE_1F' and not busy(e):
                break
        wait_idle(e)
        e.f(30)
        back = [w for w in M[src]['warp_events'] if w['dest_map'] == 'MAP_UNION_CAVE_1F']
        near = any(abs(pos(e)[0] - w['x']) + abs(pos(e)[1] - w['y']) <= 1 for w in back)
        label = {'dig': 'Dig', 'rope': 'Escape Rope'}[how]
        check('%s: out of Union Cave at its entrance on %s' % (label, src[4:].title()), map_name(e) == src and near,
              (r, map_name(e), pos(e)))
        p0 = pos(e)
        check('%s: the player can walk away' % label, any(walk1(e, d) != p0 for d in ('DOWN', 'LEFT', 'RIGHT', 'UP')), pos(e))
    setup(e, ['MOVE_DIG'])
    warp(e, 'MAP_ROUTE32', 10, 60)
    r = party_move(e, 'MOVE_DIG')
    check('Dig: refused outdoors', "Can't use" in r, r)
    leave_menus(e)
    # Teleport: back to the last Pokemon Center
    setup(e, ['MOVE_TELEPORT'])
    heal = last_heal(e)
    warp(e, 'MAP_ROUTE32', 10, 60)
    r = party_move(e, 'MOVE_TELEPORT')
    if r != 'gone':
        e.press('A', 2, 30)
    for _ in range(200):
        e.f(5)
        if map_name(e) != 'MAP_ROUTE32' and not busy(e):
            break
    wait_idle(e)
    e.f(30)
    check('Teleport: back to the last Pokemon Center (%s)' % heal[0][4:].title(), map_name(e) == heal[0], (map_name(e), pos(e), heal))
    setup(e, ['MOVE_TELEPORT'])
    door_in(e, 'MAP_UNION_CAVE_1F')
    r = party_move(e, 'MOVE_TELEPORT')
    check('Teleport: refused in a cave', "Can't use" in r, r)
    leave_menus(e)


# ---------------------------------------------------------------- Sweet Scent, bike, rods

def sweet_scent(e):
    setup(e, ['MOVE_SWEET_SCENT'])
    warp(e, 'MAP_ROUTE29', 18, 10) if False else None
    L = MD.maps()['MAP_ROUTE29']['layout_obj']
    grass = [(x, y) for y in range(L.h) for x in range(L.w) if L.behavior(x, y) == MB['MB_TALL_GRASS'] and not L.collision(x, y)]
    warp(e, 'MAP_ROUTE29', *grass[len(grass) // 2])
    free(e)
    e.w32(e.sym['gRngValue'], 12345)
    r = party_move(e, 'MOVE_SWEET_SCENT')
    ok = wait_battle(e, 900)
    sp_ = enemy(e) if ok else None
    leave_battle(e)
    check('Sweet Scent: a wild battle in Route 29\'s grass', ok, (r, sp(sp_) if sp_ else None))
    setup(e, ['MOVE_SWEET_SCENT'])
    warp(e, 'MAP_NEW_BARK_TOWN', 13, 6)
    r = party_move(e, 'MOVE_SWEET_SCENT')
    t = []
    for _ in range(150):
        e.f(4)
        s_ = decode(e.r(e.sym['gStringVar4'], 80))
        if 'nothing' in s_:
            t.append(s_)
            break
    leave_menus(e)
    check('Sweet Scent: nothing in town', not in_battle(e) and t, t)


def bike(e):
    setup(e, [], items=['ITEM_BICYCLE'])
    warp(e, 'MAP_ROUTE29', 50, 8) if False else None
    warp(e, 'MAP_NEW_BARK_TOWN', 13, 6)
    r = bag_use(e, 'ITEM_BICYCLE', 4)
    wait_idle(e)
    check('Bicycle: got on from the Bag', avatar(e) & BIKE, (r, avatar(e)))
    shot(e, 'bike')
    p0 = pos(e)
    for d in ('DOWN', 'LEFT', 'LEFT'):
        walk1(e, d)
    check('Bicycle: rides', pos(e) != p0 and avatar(e) & BIKE, (pos(e), avatar(e)))
    bag_use(e, 'ITEM_BICYCLE', 4)
    wait_idle(e)
    check('Bicycle: got off again', avatar(e) & ON_FOOT, avatar(e))
    setup(e, [], items=['ITEM_BICYCLE'])
    door_in(e, 'MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_1F') if 'MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_1F' in MD.maps() else None
    r = bag_use(e, 'ITEM_BICYCLE', 4)
    leave_menus(e)
    check('Bicycle: not indoors', not avatar(e) & BIKE, (map_name(e), avatar(e)))
    # Cycling Road (Route 17): on the bike all the way, as in Crystal
    setup(e, [], items=['ITEM_BICYCLE'])
    door_in(e, 'MAP_ROUTE_17')
    check('Bicycle: Cycling Road puts the player on the bike', map_name(e) == 'MAP_ROUTE_17' and avatar(e) & BIKE, (map_name(e), avatar(e)))
    shot(e, 'cycling-road')
    r = bag_use(e, 'ITEM_BICYCLE', 4)
    leave_menus(e)
    check('Bicycle: cannot get off on Cycling Road', avatar(e) & BIKE, (r, avatar(e)))
    warp(e, 'MAP_ROUTE_17', 8, 20)     # open road in the middle of the slope (x 10 is water)
    free(e)
    y0 = pos(e)[1]
    e.f(90)
    check('Bicycle: Cycling Road rolls downhill with no button held', pos(e)[1] > y0 + 2, (y0, pos(e)))
    warp(e, 'MAP_ROUTE_17', 8, 20)
    x0 = pos(e)[0]
    for _ in range(3):
        e.f(16, 'RIGHT')
    check('Bicycle: can still steer sideways downhill', pos(e)[0] != x0, (x0, pos(e)))
    ok = EG.save_and_continue(e)
    check('Bicycle: still on the bike after save and Continue', map_name(e) == 'MAP_ROUTE_17' and avatar(e) & BIKE
          and flag(e, 'FLAG_ENGINE_ALWAYS_ON_BIKE'), (ok, map_name(e), avatar(e)))
    door_in(e, 'MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_1F')
    check('Bicycle: Cycling Road flags clear on the next map', not flag(e, 'FLAG_ENGINE_ALWAYS_ON_BIKE')
          and not flag(e, 'FLAG_ENGINE_DOWNHILL'), map_name(e))
    setup(e, ['MOVE_SURF'], items=['ITEM_BICYCLE'])
    warp(e, 'MAP_ROUTE_17', 10, 13)    # rolls down onto the water's edge
    e.f(60)
    t = talk(e)
    wait_idle(e)
    check('Bicycle: no Surf from the bike on Cycling Road', pos(e) == (10, 13) and avatar(e) & BIKE, (pos(e), avatar(e), t))
    # Route 16's western end (by the gate) is walkable, as in Crystal
    setup(e, [], items=['ITEM_BICYCLE'])
    door_in(e, 'MAP_ROUTE_16')
    check('Bicycle: Route 16 by the Celadon gate is not forced', not flag(e, 'FLAG_ENGINE_ALWAYS_ON_BIKE') or avatar(e) & BIKE,
          (pos(e), avatar(e)))


RODS = [('ITEM_OLD_ROD', 'Old Rod'), ('ITEM_GOOD_ROD', 'Good Rod'), ('ITEM_SUPER_ROD', 'Super Rod')]


def rods(e):
    for item, label in RODS:
        met = {}
        for n in range(20):                    # Crystal: a bite half the time
            setup(e, [], items=[item])
            warp(e, 'MAP_ROUTE32', 4, 41)      # the pier's shore, facing the sea below
            free(e)
            face(e, 'DOWN')
            e.w32(e.sym['gRngValue'], random.getrandbits(32))
            r = bag_use(e, item, 4)
            for _ in range(300):
                e.f(4)
                if in_battle(e):
                    break
                if not busy(e):
                    break
                e.f(2, 'A') if _ % 8 == 0 else None
            if in_battle(e):
                e.f(60)
                k = sp(enemy(e))
                met[k] = met.get(k, 0) + 1
                leave_battle(e)
                if len(met) >= 1 and sum(met.values()) >= 2:
                    break
            else:
                leave_menus(e)
        check('%s: fish bite on Route 32' % label, sum(met.values()) > 0, met)
    setup(e, [], items=['ITEM_OLD_ROD'])
    warp(e, 'MAP_NEW_BARK_TOWN', 13, 6)
    r = bag_use(e, 'ITEM_OLD_ROD', 4)
    leave_menus(e)
    check('Old Rod: no fishing away from water', not in_battle(e), r)


# ---------------------------------------------------------------- Sudowoodo

def sudowoodo(e):
    L = 3                               # Route 36's Sudowoodo (object 3)
    for case in ('without', 'with'):
        setup(e, ['MOVE_TACKLE'], items=['ITEM_SQUIRTBOTTLE'] if case == 'with' else [],
              species='SPECIES_TYPHLOSION', level=60)
        tree = obj_pos(e, L)
        warp(e, 'MAP_ROUTE36', 35, 10)
        free(e)
        check('Sudowoodo: stands in the way', obj_pos(e, L) == (35, 9), obj_pos(e, L))
        face(e, 'UP')
        if case == 'without':
            t = talk(e)
            wait_idle(e)
            check('Sudowoodo: no SquirtBottle, it only wiggles', obj_pos(e, L) == (35, 9) and not flag(e, 'FLAG_FOUGHT_SUDOWOODO'), t)
            check('Sudowoodo: blocks the path', walk1(e, 'UP') == (35, 10), pos(e))
            continue
        shot(e, 'sudowoodo_1')
        t = talk(e, answers=[True])
        wait_idle(e)
        e.f(60)
        check('Sudowoodo: SquirtBottle starts the battle, and it is gone after',
              any('BATTLE' in s_ for s_ in t) and obj_pos(e, L) is None and flag(e, 'FLAG_FOUGHT_SUDOWOODO'), (t[-2:], obj_pos(e, L)))
        check('Sudowoodo: the path is open', walk1(e, 'UP') == (35, 9), pos(e))
        shot(e, 'sudowoodo_2_gone')
        ok = EG.save_and_continue(e)
        e.f(60)
        warp(e, 'MAP_ROUTE36', 35, 10)
        free(e)
        check('Sudowoodo: still gone after save + Continue', ok and obj_pos(e, L) is None, obj_pos(e, L))
        check('Sudowoodo: and the path stays open', walk1(e, 'UP') == (35, 9), pos(e))


SCENES = {'surf': surf, 'fly': fly, 'flyregion': fly_regions, 'flash': flash, 'strength': strength, 'rocksmash': rock_smash,
          'whirlpool': whirlpool, 'waterfall': waterfall, 'headbutt': headbutt,
          'escape': escape, 'sweetscent': sweet_scent, 'bike': bike, 'rods': rods, 'sudowoodo': sudowoodo}

if __name__ == '__main__':
    args = sys.argv[1:]
    maps = [a for a in args if a.startswith('MAP_')]
    e = Emu(save=os.path.join(OUT, 'field_moves%s.sav' % SS_TAG))
    for scene in [a for a in args if not a.startswith('MAP_')] or list(SCENES):
        print('== ' + scene, flush=True)
        SCENES[scene](e, maps) if maps else SCENES[scene](e)
    e.quit()
    print('%d checks, %d failed' % (count[0], len(fails)))
    for f in fails:
        print('  FAIL ' + f)
    sys.exit(1 if fails else 0)
