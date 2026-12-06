"""Battle background check: starts a battle in each area-matched map and
screenshots the battle scene (out/bg_<name>.png).

    python3 porting/playtest/bg_shots.py [name ...]
Runs on VBA-M too: EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so
"""
import sys, os, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kanto import *

def first_warp(m):
    j = json.load(open(os.path.join(ROMDIR, 'data/maps', m, 'map.json')))
    w = (j.get('warp_events') or [{}])[0]
    return w.get('x', 5), w.get('y', 5)

WILD = 'SPECIES_RATTATA'
# name, map dir, MAP_ const, battle ('wild', species) or ('trainer', TRAINER_X), optional x,y
CASES = [
    ('route29',      'Route29',        'MAP_ROUTE29',          ('wild', WILD)),
    ('union_cave',   'UnionCave_1F',   'MAP_UNION_CAVE_1F',    ('wild', 'SPECIES_ZUBAT')),
    ('ilex_forest',  'IlexForest',     'MAP_ILEX_FOREST',      ('wild', 'SPECIES_CELEBI')),
    ('sprout_tower', 'SproutTower_1F', 'MAP_SPROUT_TOWER_1F',  ('wild', WILD)),
    ('ruins_of_alph','RuinsOfAlph_InnerChamber', 'MAP_RUINS_OF_ALPH_INNER_CHAMBER', ('wild', 'SPECIES_UNOWN')),
    ('tin_tower',    'TinTower1F',     'MAP_TIN_TOWER_1F',     ('wild', 'SPECIES_SUICUNE')),
    ('tin_tower_roof','TinTowerRoof',  'MAP_TIN_TOWER_ROOF',   ('wild', 'SPECIES_HO_OH')),
    ('lighthouse',   'OlivineLighthouse1F', 'MAP_OLIVINE_LIGHTHOUSE_1F', ('wild', WILD)),
    ('rocket_base',  'TeamRocketBaseB1F', 'MAP_TEAM_ROCKET_BASE_B1F', ('wild', 'SPECIES_KOFFING')),
    ('radio_tower',  'RadioTower_1F',  'MAP_RADIO_TOWER_1F',   ('wild', 'SPECIES_KOFFING')),
    ('ice_path',     'IcePath1F',      'MAP_ICE_PATH_1F',      ('wild', 'SPECIES_SWINUB')),
    ('gym',          'VioletCity_Gym', 'MAP_VIOLET_CITY_GYM',  ('wild', 'SPECIES_PIDGEY')),
    ('gym_leader',   'VioletCity_Gym', 'MAP_VIOLET_CITY_GYM',  ('trainer', 'TRAINER_FALKNER')),
    ('indigo_rival', 'IndigoPlateauPokecenter1F', 'MAP_INDIGO_PLATEAU_POKECENTER_1F', ('wild', WILD)),
    ('will',         'WillsRoom',      'MAP_WILLS_ROOM',       ('trainer', 'TRAINER_WILL')),
    ('koga',         'KogasRoom',      'MAP_KOGAS_ROOM',       ('trainer', 'TRAINER_KOGA')),
    ('bruno',        'BrunosRoom',     'MAP_BRUNOS_ROOM',      ('trainer', 'TRAINER_BRUNO')),
    ('karen',        'KarensRoom',     'MAP_KARENS_ROOM',      ('trainer', 'TRAINER_KAREN')),
    ('lance',        'LancesRoom',     'MAP_LANCES_ROOM',      ('trainer', 'TRAINER_CHAMPION_LANCE')),
    ('red',          'SilverCaveRoom3','MAP_SILVER_CAVE_ROOM_3',('trainer', 'TRAINER_RED_RED1')),
]

def battle_script(kind, who):
    if kind == 'wild':
        return '\tsetwildbattle %s, 30, ITEM_NONE\n\tdowildbattle\n\treleaseall\n\tend\n' % who
    return ('\ttrainerbattle_no_intro %s, BgShotText\n\treleaseall\n\tend\n'
            'BgShotText:\n\t.string "Done.$"\n' % who)

def shoot(e, name, mapdir, mapc, battle):
    base(e)
    x, y = first_warp(mapdir)
    warp(e, mapc, x, y)
    run_script(e, battle_script(*battle))
    cbs = BATTLE_CB2(e)
    for i in range(200):
        e.f(10)
        if e.cb2() in cbs and i > 3:
            break
    e.f(330)   # slide-in done, first message up
    p = os.path.join(OUT, 'bg_%s.png' % name)
    e.shot(p)
    print(name, 'battle' if e.cb2() in cbs else 'NO BATTLE (cb2=%s)' % e.name(e.cb2()), p, flush=True)

if __name__ == '__main__':
    want = set(sys.argv[1:])
    e = Emu()
    for c in CASES:
        if not want or c[0] in want:
            shoot(e, *c)
    e.quit()
