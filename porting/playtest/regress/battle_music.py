"""Battle music follows Crystal (engine/battle/start_battle.asm PlayBattleMusic).

Kanto's own wild and trainer themes play in Kanto, Johto's in Johto; leaders,
Rockets, the rival and the champion keep their own theme wherever they are.

  * static: every map's region, as the game works it out, against the landmark
    Crystal gives the same map (needs the pokecrystal checkout);
  * live: starts a wild and a trainer battle on maps of both regions and reads
    the song that is playing; then saves in Kanto, resets, Continues and checks
    again.

    python3 porting/playtest/regress/battle_music.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/battle_music.py
"""
import sys, os, re, json, glob
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
from midgame_saves import save_reset_continue

bad = []
JOHTO, KANTO = 'Johto', 'Kanto'
WILD = {JOHTO: ('MUS_VS_JOHTO_WILD', 'MUS_VS_JOHTO_WILD_NIGHT'), KANTO: ('MUS_VS_KANTO_WILD',)}
TRAINER = {JOHTO: ('MUS_VS_JOHTO_TRAINER',), KANTO: ('MUS_VS_KANTO_TRAINER',)}
SONGS = ['MUS_VS_JOHTO_WILD', 'MUS_VS_JOHTO_WILD_NIGHT', 'MUS_VS_KANTO_WILD', 'MUS_VS_JOHTO_TRAINER',
         'MUS_VS_KANTO_TRAINER', 'MUS_VS_JOHTO_LEADER', 'MUS_VS_KANTO_LEADER', 'MUS_VS_ROCKET',
         'MUS_VS_RIVAL', 'MUS_VS_CHAMPION', 'MUS_VS_SUICUNE']

# (map, x, y, region in Crystal)
PLACES = [
    ('MAP_ROUTE30', 7, 30, JOHTO),
    ('MAP_ROUTE_1', 8, 10, KANTO),
    ('MAP_VIRIDIAN_CITY', 20, 20, KANTO),
    ('MAP_ROUTE_27', 30, 8, KANTO),
    ('MAP_ROUTE_26', 8, 40, KANTO),
    ('MAP_ROUTE_28', 20, 8, KANTO),
    ('MAP_TOHJO_FALLS', 13, 15, KANTO),
    ('MAP_VICTORY_ROAD', 10, 60, KANTO),
    ('MAP_ROCK_TUNNEL_1F', 15, 5, KANTO),
    ('MAP_SILVER_CAVE_OUTSIDE', 20, 20, JOHTO),
    ('MAP_SILVER_CAVE_ROOM_1', 9, 30, JOHTO),
    ('MAP_FAST_SHIP_1F', 25, 8, JOHTO),
]
# (trainer, music in Johto, music in Kanto)
FIXED = [
    ('TRAINER_BROCK', 'MUS_VS_KANTO_LEADER'),
    ('TRAINER_FALKNER', 'MUS_VS_JOHTO_LEADER'),
    ('TRAINER_WILL', 'MUS_VS_JOHTO_LEADER'),
    ('TRAINER_CHAMPION_LANCE', 'MUS_VS_CHAMPION'),
    ('TRAINER_RED_RED1', 'MUS_VS_CHAMPION'),
    ('TRAINER_ROCKET_SLOWPOKE_WELL_1', 'MUS_VS_ROCKET'),
    ('TRAINER_RIVAL1_3_CHIKORITA', 'MUS_VS_RIVAL'),
    ('TRAINER_RIVAL2_2_CHIKORITA', 'MUS_VS_CHAMPION'),
]
ORDINARY = 'TRAINER_JOEY_1'


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


# ---- static: every map against Crystal's landmark ----

def crystal_regions(crystal):
    """{MapName: region} from pokecrystal: data/maps/maps.asm gives each map a
    landmark; RegionCheck calls Kanto everything from PALLET_TOWN on but the
    Fast Ship. Indoor maps (LANDMARK_SPECIAL) take the region of the map they
    are entered from, so they are left to the live part."""
    marks = re.findall(r'^\s+const (LANDMARK_\w+)', open(os.path.join(crystal, 'constants/landmark_constants.asm')).read(), re.M)
    first = marks.index('LANDMARK_PALLET_TOWN')
    out = {}
    for name, mark in re.findall(r'^\s+map (\w+),(?:[^,\n]+,){2}\s*(\w+),', open(os.path.join(crystal, 'data/maps/maps.asm')).read(), re.M):
        if mark not in marks or mark == 'LANDMARK_SPECIAL':
            continue
        out[name] = KANTO if marks.index(mark) >= first and mark != 'LANDMARK_FAST_SHIP' else JOHTO
    return out


def game_region(m, sec):
    """Radio_GetRegion (src/radio.c), which the battle music asks."""
    lo, hi = sec['MAPSEC_PALLET_TOWN'], sec['MAPSEC_POWER_PLANT']
    s = sec.get(m['region_map_section'], -1)
    if lo <= s <= hi or m['region_map_section'] in ('MAPSEC_ROUTE_26', 'MAPSEC_ROUTE_27', 'MAPSEC_ROUTE_28', 'MAPSEC_VICTORY_ROAD'):
        return KANTO
    if m['name'] in ('LavRadioTower1F', 'TohjoFalls'):
        return KANTO
    return JOHTO


def static(crystal):
    want = crystal_regions(crystal)
    sec = {k: int(v, 0) for k, v in re.findall(r'#define (MAPSEC_\w+)\s+(0x[0-9A-Fa-f]+)', open(ROMDIR + '/include/constants/region_map_sections.h').read())}
    src = open(ROMDIR + '/src/radio.c').read()
    check('Radio_GetRegion still reads as this test models it',
          'mapsec >= MAPSEC_PALLET_TOWN && mapsec <= MAPSEC_POWER_PLANT' in src
          and 'PlayerIsOnMap(MAP_LAV_RADIO_TOWER_1F) || PlayerIsOnMap(MAP_TOHJO_FALLS)' in src)
    n, wrong = 0, []
    for f in sorted(glob.glob(ROMDIR + '/data/maps/*/map.json')):
        m = json.load(open(f))
        if m['name'] not in want:
            continue
        n += 1
        got = game_region(m, sec)
        if got != want[m['name']]:
            wrong.append('%s: %s, Crystal %s' % (m['name'], got, want[m['name']]))
    check('%d maps have Crystal\'s region' % n, n > 250 and not wrong, '; '.join(wrong[:20]))


# ---- live ----

def playing(e):
    """Name of the battle song the BGM player holds."""
    head = e.r32(e.sym['gMPlayInfo_BGM'])
    table = e.sym['gSongTable']
    for s in SONGS:
        if e.r32(table + 8 * const(s)) == head:
            return s
    for i in range(700):
        if e.r32(table + 8 * i) == head:
            return 'song %d' % i
    return 'unknown %#x' % head


def song_of(e, body):
    """Starts the battle script and returns the song once the battle is on."""
    run_script(e, body)
    cbs = BATTLE_CB2(e)
    for _ in range(600):
        e.f(2)
        if e.cb2() in cbs:
            break
    else:
        return 'no battle'
    e.f(240)
    return playing(e)


def wild(e):
    return song_of(e, '\tsetwildbattle SPECIES_RATTATA, 5, ITEM_NONE\n\tdowildbattle\n\treleaseall\n\tend\n')


def trainer(e, t):
    return song_of(e, '\ttrainerbattle_no_intro %s, TLose\n\treleaseall\n\tend\nTLose:\n\t.string "LOST$"\n' % t)


def at(e, place):
    base(e)
    warp(e, *place[:3])
    return map_name(e)


def live():
    sav = os.path.join(OUT, 'battle_music.sav')
    if os.path.exists(sav):
        os.remove(sav)
    e = Emu(save=sav)
    for place in PLACES:
        mapc, region = place[0], place[3]
        name = at(e, place)
        got = wild(e)
        check('%s (%s): wild battle' % (name, region), got in WILD[region], got)
        at(e, place)
        got = trainer(e, ORDINARY)
        check('%s (%s): trainer battle' % (name, region), got in TRAINER[region], got)
    for place in (PLACES[0], PLACES[1]):
        for t, want in FIXED:
            name = at(e, place)
            got = trainer(e, t)
            check('%s: %s' % (name, t), got == want, got)
    for place in (PLACES[0], PLACES[1]):
        name = at(e, place)
        got = song_of(e, '\tsetwildbattle SPECIES_SUICUNE, 40, ITEM_NONE\n\tdowildbattle\n\treleaseall\n\tend\n')
        check('%s: Suicune' % name, got == 'MUS_VS_SUICUNE', got)

    # Saved in Kanto, reset, Continue: still Kanto's music; then on to Johto.
    name = at(e, PLACES[1])
    check('save in Kanto, reset, Continue', save_reset_continue(e) and map_name(e) == name, map_name(e))
    e.ss(os.path.join(OUT, 'battle_music_continue.ss'))
    got = wild(e)
    check('after Continue in Kanto: wild battle', got in WILD[KANTO], got)
    e.ls(os.path.join(OUT, 'battle_music_continue.ss')); e.f(2)
    got = trainer(e, ORDINARY)
    check('after Continue in Kanto: trainer battle', got in TRAINER[KANTO], got)
    e.ls(os.path.join(OUT, 'battle_music_continue.ss')); e.f(2)
    warp(e, *PLACES[0][:3])
    got = wild(e)
    check('after Continue, back in Johto: wild battle', got in WILD[JOHTO], got)


def main():
    crystal = os.environ.get('CRYSTAL_DIR') or os.path.join(ROMDIR, '.deps/pokecrystal')
    if os.path.isdir(crystal):
        static(crystal)
    else:
        print('skip static part: no pokecrystal checkout at %s' % crystal, flush=True)
    live()
    print('FAILED: ' + ', '.join(bad) if bad else 'all OK')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
