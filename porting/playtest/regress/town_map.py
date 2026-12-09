"""The Pokegear's map opens on the region the player is in, as in Crystal
(engine/pokegear/pokegear.asm PokegearMap_Init): Kanto's map in Kanto, Johto's
in Johto and on the Fast Ship, with the cursor on the place the player is at.

Opens the Pokegear's map card in towns, routes, caves and buildings of both
regions and reads the map shown, the cursor's square and the names on it.
Places with no section of their own (a Pokemon Center's 2F, Lavender's Radio
Tower, Tohjo Falls, the Burned Tower, the Battle Tower) are shown where they
were entered from. Then saves in Kanto, resets, Continues and checks again.
Screenshots go to out/regress/<emu>/town_map/.

    python3 porting/playtest/regress/town_map.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/town_map.py
"""
import sys, os, re, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
from midgame_saves import save_reset_continue

EMU = os.environ.get('EMU_HOST', 'mgba')
SHOTS = os.path.join(OUT, 'regress', EMU, 'town_map')
os.makedirs(SHOTS, exist_ok=True)
JOHTO, KANTO = 0, 1
NAME = {JOHTO: 'Johto', KANTO: 'Kanto'}
RM_REGION, RM_NAME1, RM_NAME2, RM_CURSOR = 8, 14, 34, 112   # struct RegionMap
MAP_CARD = 1
bad = []

# (map, x, y, map entered from or None, its door x, y, region, name on the cursor's square, landmark name or None)
PLACES = [
    ('MAP_ROUTE30', 7, 30, None, 0, 0, JOHTO, 'ROUTE 30', None),
    ('MAP_ECRUTEAK_CITY', 20, 20, None, 0, 0, JOHTO, 'ECRUTEAK CITY', 'TIN TOWER'),
    ('MAP_SILVER_CAVE_OUTSIDE', 20, 20, None, 0, 0, JOHTO, 'SILVER CAVE', None),
    ('MAP_BURNED_TOWER_1F', 16, 8, 'MAP_ECRUTEAK_CITY', 8, 6, JOHTO, 'ECRUTEAK CITY', 'TIN TOWER'),
    ('MAP_POKECENTER_2F', 6, 5, 'MAP_ECRUTEAK_CITY', 23, 27, JOHTO, 'ECRUTEAK CITY', 'TIN TOWER'),
    ('MAP_BATTLE_TOWER_OUTSIDE', 8, 20, None, 0, 0, JOHTO, 'ROUTE 40', None),
    ('MAP_BATTLE_TOWER_1F', 7, 8, 'MAP_BATTLE_TOWER_OUTSIDE', 8, 9, JOHTO, 'ROUTE 40', None),
    ('MAP_FAST_SHIP_1F', 25, 8, 'MAP_VERMILION_PORT', 7, 5, JOHTO, 'OLIVINE CITY', 'LIGHTHOUSE'),
    ('MAP_FAST_SHIP_B1F', 10, 8, 'MAP_OLIVINE_PORT', 7, 5, JOHTO, 'OLIVINE CITY', 'LIGHTHOUSE'),
    ('MAP_PALLET_TOWN', 9, 10, None, 0, 0, KANTO, 'PALLET TOWN', None),
    ('MAP_ROUTE_1', 8, 10, None, 0, 0, KANTO, 'ROUTE 1', None),
    ('MAP_VIRIDIAN_CITY', 20, 20, None, 0, 0, KANTO, 'VIRIDIAN CITY', None),
    ('MAP_CINNABAR_ISLAND', 10, 10, None, 0, 0, KANTO, 'CINNABAR ISLAND', None),
    ('MAP_ROUTE_26', 8, 40, None, 0, 0, KANTO, 'ROUTE 26', None),
    ('MAP_ROUTE_27', 30, 8, None, 0, 0, KANTO, 'ROUTE 27', None),
    ('MAP_ROUTE_28', 20, 8, None, 0, 0, KANTO, 'ROUTE 28', None),
    ('MAP_PEWTER_GYM', 4, 12, 'MAP_PEWTER_CITY', 16, 17, KANTO, 'PEWTER CITY', None),
    ('MAP_INDIGO_PLATEAU_POKECENTER_1F', 9, 12, 'MAP_ROUTE_23', 9, 5, KANTO, 'INDIGO PLATEAU', None),
    ('MAP_POKECENTER_2F', 6, 5, 'MAP_PEWTER_CITY', 13, 25, KANTO, 'PEWTER CITY', None),
    ('MAP_LAV_RADIO_TOWER_1F', 8, 6, 'MAP_LAVENDER_TOWN', 14, 5, KANTO, 'LAVENDER TOWN', 'POKéMON TOWER'),
    ('MAP_TOHJO_FALLS', 13, 15, 'MAP_ROUTE_27', 26, 5, KANTO, 'ROUTE 27', None),
    ('MAP_VICTORY_ROAD', 10, 60, 'MAP_ROUTE_23', 9, 13, KANTO, 'ROUTE 23', 'VICTORY ROAD'),
    ('MAP_ROCK_TUNNEL_1F', 15, 5, 'MAP_ROUTE_9', 48, 15, KANTO, 'ROUTE 10', 'ROCK TUNNEL'),
    ('MAP_MOUNT_MOON', 18, 1, 'MAP_ROUTE_3', 49, 13, KANTO, 'ROUTE 3', 'MT. MOON'),
    ('MAP_POWER_PLANT', 5, 15, 'MAP_ROUTE_10_NORTH', 3, 9, KANTO, 'ROUTE 10', 'POWER PLANT'),
    ('MAP_UNDERGROUND_PATH', 3, 5, 'MAP_ROUTE_5', 17, 15, KANTO, 'ROUTE 5', 'UNDERGROUND PATH'),
]


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def flat(s):
    return re.sub(r'\s+', ' ', s.split('$')[0]).strip()


def town_map(e, shot=None):
    """Opens the Pokegear's map card: (region shown, cursor square, name, landmark name)."""
    pg = e.sym['sPokegearStruct']
    wait_idle(e)
    open_pokegear(e)
    for _ in range(4):
        if e.r8(pg + 0x1A) == MAP_CARD:
            break
        e.press('SELECT', 2, 40)
    e.f(90)
    if e.r8(pg + 0x1A) != MAP_CARD:
        return None
    rm = e.r32(e.sym['gRegionMap'])
    cur = struct.unpack('<hh', e.r(rm + RM_CURSOR, 4))
    out = e.r8(rm + RM_REGION), cur, e.r8(rm), e.r8(rm + 1)
    if shot:
        e.shot(os.path.join(SHOTS, shot + '.png'))
    return out


def layouts():
    """{region: (primary bytes, secondary bytes)} and {mapsec id: its name on the map}."""
    lay = {}
    for r, n in ((JOHTO, 'johto'), (KANTO, 'kanto')):
        lay[r] = tuple(open(os.path.join(ROMDIR, 'graphics/region_map/mapsec_layout_%s_%s.bin' % (n, l)), 'rb').read()
                       for l in ('primary', 'secondary'))
    return lay


def sec_name(e, sec):
    """The name the map prints for a section (GetMapName's source)."""
    ptr = e.r32(e.sym['gRegionMapEntries'] + 8 * sec + 4)
    return flat(decode(e.r(ptr, 24)))


def visit(e, place, lay, none, tag=''):
    mapc, x, y, frm, dx, dy, region, name, mark = place
    base(e)
    # the story scenes that start on walking in (Eusine, the rival) are over
    script(e, '\tsetvar VAR_SCENE_BURNED_TOWER_1F, SCENE_BURNEDTOWER1F_NOOP\n\tsetvar VAR_SCENE_MOUNT_MOON, SCENE_MOUNTMOON_NOOP\n')
    if frm:
        script(e, '\tsetescapewarp %s, 255, %d, %d\n' % (frm, dx, dy))
    warp(e, mapc, x, y)
    label = '%s%s%s' % (tag, map_name(e), ' (from %s)' % frm if frm else '')
    got = town_map(e, '%s%s_%s' % (tag.strip().replace(' ', '_'), mapc, frm or 'x'))
    if got is None:
        check('%s: map card opens' % label, False)
        return
    shown, (cx, cy), sec1, sec2 = got
    check('%s: %s\'s map' % (label, NAME[region]), shown == region, NAME.get(shown, shown))
    on = 0 <= cx < 22 and 0 <= cy < 15
    check('%s: cursor on the map' % label, on, (cx, cy))
    if not on:
        return
    # what the map itself has on that square, and what the game shows for it
    want1, want2 = lay[shown][0][cx + cy * 22], lay[shown][1][cx + cy * 22]
    n1 = sec_name(e, sec1) if sec1 != none else ''
    n2 = sec_name(e, sec2) if sec2 != none else ''
    check('%s: cursor on %s' % (label, name), (sec1, sec2) == (want1, want2) and n1 == name, '%s at %s' % (n1 or 'nothing', (cx, cy)))
    check('%s: landmark %s' % (label, mark or 'none'), n2 == (mark or ''), n2 or 'none')
    close_pokegear(e)


def main():
    sav = os.path.join(OUT, 'town_map.sav')
    if os.path.exists(sav):
        os.remove(sav)
    e = Emu(save=sav)
    lay = layouts()
    none = int(re.search(r'#define MAPSEC_NONE\s+(0x[0-9A-Fa-f]+)',
                          open(ROMDIR + '/include/constants/region_map_sections.h').read()).group(1), 16)
    for place in PLACES:
        visit(e, place, lay, none)

    # no stray landmark names on Kanto's map (Route 27 once read ALPH CHAMBERS)
    base(e)
    ok = [sec_name(e, s) for s in sorted(set(lay[KANTO][1]) - {none})]
    check('Kanto\'s landmarks are Kanto\'s', not any('ALPH' in n or 'TOWER' in n and 'POK' not in n for n in ok), ok)

    # saved in Kanto, reset, Continue: still Kanto's map, same square
    base(e)
    warp(e, 'MAP_VIRIDIAN_CITY', 20, 20)
    before = town_map(e)
    close_pokegear(e)
    check('save in Kanto, reset, Continue', save_reset_continue(e) and map_name(e) == 'MAP_VIRIDIAN_CITY', map_name(e))
    after = town_map(e, 'continue_viridian')
    check('after Continue: Kanto\'s map, cursor on Viridian City', after == before and after is not None and after[0] == KANTO
          and sec_name(e, after[2]) == 'VIRIDIAN CITY', after)
    close_pokegear(e)
    print('FAILED: ' + ', '.join(bad) if bad else 'all OK')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
