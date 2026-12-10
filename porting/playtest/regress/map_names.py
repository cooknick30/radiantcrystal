"""The name popup and the save screen name every place, as Crystal's landmark
sign does (engine/events/map_name_sign.asm).

Places with no region map section of their own (the Burned Tower, the Battle
Tower, Tohjo Falls, the Fast Ship, Lavender's Radio Tower, a Pokemon Center's
2F) once showed an empty box. Walks into each, checks that the popup comes up
(or stays away where Crystal shows none) and reads the name the game gives the
place; then checks every map's data for a popup with no name behind it, and
that a save made in the Burned Tower still names it after Continue.
Screenshots go to out/regress/<emu>/map_names/.

    python3 porting/playtest/regress/map_names.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/map_names.py
"""
import sys, os, re, json, glob
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
from midgame_saves import save_reset_continue

EMU = os.environ.get('EMU_HOST', 'mgba')
SHOTS = os.path.join(OUT, 'regress', EMU, 'map_names')
os.makedirs(SHOTS, exist_ok=True)
bad = []

# (map, x, y, map entered from or None, its door x, y, name, popup on walking in)
PLACES = [
    ('MAP_BURNED_TOWER_1F', 16, 8, 'MAP_ECRUTEAK_CITY', 8, 6, 'BURNED TOWER', True),
    ('MAP_BURNED_TOWER_B1F', 10, 9, 'MAP_ECRUTEAK_CITY', 8, 6, 'BURNED TOWER', True),
    ('MAP_TIN_TOWER_1F', 9, 14, 'MAP_ECRUTEAK_CITY', 37, 9, 'TIN TOWER', True),
    ('MAP_BATTLE_TOWER_OUTSIDE', 8, 20, None, 0, 0, 'BATTLE TOWER', True),
    ('MAP_BATTLE_TOWER_1F', 7, 8, 'MAP_BATTLE_TOWER_OUTSIDE', 8, 9, 'BATTLE TOWER', False),
    ('MAP_ROUTE_40_BATTLE_TOWER_GATE', 4, 5, 'MAP_ROUTE_40', 9, 5, 'BATTLE TOWER', False),
    ('MAP_TOHJO_FALLS', 13, 15, 'MAP_ROUTE_27', 26, 5, 'TOHJO FALLS', True),
    ('MAP_FAST_SHIP_1F', 25, 8, 'MAP_OLIVINE_PORT', 7, 5, 'FAST SHIP', True),
    ('MAP_FAST_SHIP_B1F', 10, 8, 'MAP_OLIVINE_PORT', 7, 5, 'FAST SHIP', False),
    ('MAP_LAV_RADIO_TOWER_1F', 8, 6, 'MAP_LAVENDER_TOWN', 14, 5, 'LAV RADIO TOWER', False),
    ('MAP_POKECENTER_2F', 6, 5, 'MAP_ECRUTEAK_CITY', 23, 27, 'ECRUTEAK CITY', False),
    ('MAP_POKECENTER_2F', 6, 5, 'MAP_PEWTER_CITY', 13, 25, 'PEWTER CITY', False),
    ('MAP_SEAFOAM_GYM', 6, 5, 'MAP_ROUTE_20', 38, 7, 'SEAFOAM ISLANDS', True),
    ('MAP_ECRUTEAK_CITY', 20, 20, None, 0, 0, 'ECRUTEAK CITY', True),
    ('MAP_RADIO_TOWER_1F', 3, 8, 'MAP_GOLDENROD_CITY', 5, 15, 'RADIO TOWER', False),
    ('MAP_POWER_PLANT', 5, 15, 'MAP_ROUTE_10_NORTH', 3, 9, 'POWER PLANT', False),
]


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def flat(s):
    return re.sub(r'\s+', ' ', s.split('$')[0]).strip()


def popup_up(e):
    return (e.sym['Task_MapNamePopup'] & ~1) in tasks(e)


def place_name(e):
    """The name the popup and the save screen print (GetCurrentMapName)."""
    script(e, '\tspecial Crystal_BufferLandmarkName\n')
    return flat(decode(e.r(e.sym['gStringVar1'], 32)))


def walk_in(e, mapc, x, y, shot=None):
    """Warps as a door does and says whether the name popup came up."""
    run_script(e, '\twarp %s, 255, %d, %d\n\twaitstate\n\tend\n' % (mapc, x, y))
    seen = arrived = 0
    for i in range(700):
        e.f(1)
        if not arrived and i > 60 and e.cb2() == e.sym['CB2_Overworld'] and not e.r8(e.sym['sScriptContext2Enabled']):
            arrived = i
        if popup_up(e):
            seen += 1
            if seen == 50 and shot:
                e.shot(os.path.join(SHOTS, shot + '.png'))
        elif seen or (arrived and i > arrived + 90):
            break
    for _ in range(400):
        if not popup_up(e):
            break
        e.f(1)
    e.f(20)
    return seen > 0


def setup(e):
    base(e)
    # the story scenes that start on walking in (Eusine, the rival) are over
    script(e, '\tsetvar VAR_SCENE_BURNED_TOWER_1F, SCENE_BURNEDTOWER1F_NOOP\n\tsetvar VAR_SCENE_MOUNT_MOON, SCENE_MOUNTMOON_NOOP\n')


def visit(e, place):
    mapc, x, y, frm, dx, dy, name, popup = place
    setup(e)
    if frm:
        walk_in(e, frm, dx, dy)
        script(e, '\tsetescapewarp %s, 255, %d, %d\n' % (frm, dx, dy))
    up = walk_in(e, mapc, x, y, '%s_%s' % (mapc, frm or 'x'))
    label = '%s%s' % (mapc, ' (from %s)' % frm if frm else '')
    check('%s: arrived' % label, map_name(e) == mapc, map_name(e))
    check('%s: popup %s' % (label, 'shows' if popup else 'stays away'), up == popup)
    got = place_name(e)
    check('%s: named %s' % (label, name), got == name, repr(got))


def data_sweep():
    """No map that shows a popup is left without a name."""
    src = open(os.path.join(ROMDIR, 'src/region_map.c')).read()
    named = set(re.findall(r'\{(MAP_\w+), sUnlistedName_', src))
    none = []
    for f in sorted(glob.glob(os.path.join(ROMDIR, 'data/maps/*/map.json'))):
        j = json.load(open(f))
        if j['region_map_section'] == 'MAPSEC_NONE' and j['id'] not in named and j['id'] != 'MAP_POKECENTER_2F':
            none.append(j['id'])
    check('every map without a map section has a name of its own', not none, none)


def main():
    sav = os.path.join(OUT, 'map_names.sav')
    if os.path.exists(sav):
        os.remove(sav)
    e = Emu(save=sav)
    data_sweep()
    for place in PLACES:
        visit(e, place)

    # the ship's sign shows on boarding, not again on coming up from a cabin
    setup(e)
    walk_in(e, 'MAP_OLIVINE_PORT', 7, 5)
    check('Fast Ship: popup on boarding', walk_in(e, 'MAP_FAST_SHIP_1F', 25, 8))
    walk_in(e, 'MAP_FAST_SHIP_CABINS_SW_SSW_NW', 2, 3)
    check('Fast Ship: in a cabin', map_name(e) == 'MAP_FAST_SHIP_CABINS_SW_SSW_NW', map_name(e))
    check('Fast Ship: no popup again on leaving a cabin', not walk_in(e, 'MAP_FAST_SHIP_1F', 25, 8))

    # saved in the Burned Tower, reset, Continue: still named
    setup(e)
    walk_in(e, 'MAP_ECRUTEAK_CITY', 8, 6)
    script(e, '\tsetescapewarp MAP_ECRUTEAK_CITY, 255, 8, 6\n')
    walk_in(e, 'MAP_BURNED_TOWER_1F', 16, 8)
    check('save in the Burned Tower, reset, Continue', save_reset_continue(e) and map_name(e) == 'MAP_BURNED_TOWER_1F', map_name(e))
    e.shot(os.path.join(SHOTS, 'continue_burned_tower.png'))
    got = place_name(e)
    check('after Continue: named BURNED TOWER', got == 'BURNED TOWER', repr(got))
    # as in Crystal, no sign again between the rooms of one landmark
    check('after Continue: no popup again on walking down', not walk_in(e, 'MAP_BURNED_TOWER_B1F', 10, 9))
    walk_in(e, 'MAP_ECRUTEAK_CITY', 8, 6)
    check('after Continue: popup on coming back in', walk_in(e, 'MAP_BURNED_TOWER_1F', 16, 8, 'continue_back_in'))
    print('FAILED: ' + ', '.join(bad) if bad else 'all OK')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
