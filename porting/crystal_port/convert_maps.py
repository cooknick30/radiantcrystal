#!/usr/bin/env python3
"""Convert Pokémon Crystal maps from pret/pokecrystal into this engine.

Geometry is exact: every Crystal 32x32 block becomes the same 2x2 grid of
16x16 metatiles, so walls, ledges, grass, water, warps and NPC positions
land on the same squares as in Crystal.

Each Crystal tileset becomes an Emerald secondary tileset whose metatiles
are Crystal's block quadrants, drawn with Crystal's own tiles and palettes.
That gives a playable map immediately; upgrading the look later means
redrawing a tileset's art, not touching any map.

Usage (from the repository root):
    python3 porting/crystal_port/convert_maps.py --crystal ../pokecrystal EcruteakCity Route37

Writes data/layouts/<Map>/, data/maps/<Map>/, data/tilesets/secondary/crystal_*/,
updates layouts.json, map_groups.json and the tileset .inc tables, and writes a
report of everything that still needs a person to port to
porting/crystal_port/reports/<Map>.md.
"""
import argparse
import glob
import json
import os
import re
import struct
import sys
from collections import OrderedDict

from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from crystal import Crystal  # noqa: E402
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'crystal_art'))
import art as crystal_art  # noqa: E402
import gba  # noqa: E402
import script_translate as st  # noqa: E402

NUM_TILES_IN_PRIMARY = 640
NUM_METATILES_IN_PRIMARY = 640
MAX_SECONDARY = 1024 - 640
FIRST_PAL_SLOT = 7  # secondary palettes are 7..12
PORT_GROUP = 'gMapGroup_CrystalPort'
# A map group holds at most 128 maps: warps store the map number as a signed byte.
MAX_GROUP_MAPS = 128


def port_groups(groups):
    """gMapGroup_CrystalPort, gMapGroup_CrystalPort2, ... in group order."""
    return [g for g in groups['group_order'] if g == PORT_GROUP or re.fullmatch(PORT_GROUP + r'\d+', g)]


def split_port_groups(groups):
    """Keep every port group within MAX_GROUP_MAPS; maps past the limit move to the next group."""
    names = port_groups(groups)
    maps = [m for g in names for m in groups[g]]
    n = 0
    while maps or n < len(names):
        name = PORT_GROUP if n == 0 else f'{PORT_GROUP}{n + 1}'
        if name not in groups:
            groups[name] = []
            groups['group_order'].append(name)
        groups[name] = maps[:MAX_GROUP_MAPS]
        maps = maps[MAX_GROUP_MAPS:]
        n += 1

# ---------------------------------------------------------------------------
# Crystal collision -> (behavior, impassable, elevation)
WATER = ('MB_POND_WATER', False, 1)
COLLISION = {
    'FLOOR': ('MB_NORMAL', False, 3),
    'WALL': ('MB_NORMAL', True, 3),
    'TALL_GRASS': ('MB_TALL_GRASS', False, 3),
    # FireRed has no long grass: the park's is drawn as tall grass, so it must rustle like it too
    'LONG_GRASS': ('MB_TALL_GRASS', False, 3),
    'WATER': WATER, 'WATER_21': WATER,
    'BUOY': ('MB_NORMAL', True, 1),
    'WHIRLPOOL': ('MB_WHIRLPOOL', True, 1),  # cleared with the Whirlpool field move
    'WATERFALL': ('MB_WATERFALL', False, 1),
    'WATERFALL_UP': ('MB_WATERFALL', False, 1),
    'ICE': ('MB_ICE', False, 3),
    'PIT': ('MB_CRACKED_FLOOR_HOLE', False, 3),
    'HOP_DOWN': ('MB_JUMP_SOUTH', False, 3),
    'HOP_LEFT': ('MB_JUMP_WEST', False, 3),
    'HOP_RIGHT': ('MB_JUMP_EAST', False, 3),
    'HOP_DOWN_LEFT': ('MB_JUMP_SOUTHWEST', False, 3),
    'HOP_DOWN_RIGHT': ('MB_JUMP_SOUTHEAST', False, 3),
    'UP_WALL': ('MB_IMPASSABLE_NORTH', False, 3),
    'LEFT_WALL': ('MB_IMPASSABLE_WEST', False, 3),
    'RIGHT_WALL': ('MB_IMPASSABLE_EAST', False, 3),
    'DOOR': ('MB_NON_ANIMATED_DOOR', False, 3),
    'STAIRCASE': ('MB_NON_ANIMATED_DOOR', False, 3),
    'CAVE': ('MB_NON_ANIMATED_DOOR', False, 3),
    # Crystal's warp panels teleport the player onto the destination panel (no step out)
    'WARP_PANEL': ('MB_AQUA_HIDEOUT_WARP', False, 3),
    'LADDER': ('MB_LADDER', False, 3),
    'WARP_CARPET_DOWN': ('MB_SOUTH_ARROW_WARP', False, 3),
    'WARP_CARPET_UP': ('MB_NORTH_ARROW_WARP', False, 3),
    'WARP_CARPET_LEFT': ('MB_WEST_ARROW_WARP', False, 3),
    'WARP_CARPET_RIGHT': ('MB_EAST_ARROW_WARP', False, 3),
    'COUNTER': ('MB_COUNTER', True, 3),
    'BOOKSHELF': ('MB_BOOKSHELF', True, 3),
    'MART_SHELF': ('MB_SHOP_SHELF', True, 3),
    'PC': ('MB_PC', True, 3),
    'RADIO': ('MB_RADIO', True, 3),
    'TOWN_MAP': ('MB_REGION_MAP', True, 3),
    'TV': ('MB_TELEVISION', True, 3),
    'WINDOW': ('MB_WINDOW', True, 3),
    'INCENSE_BURNER': ('MB_NORMAL', True, 3),
    'HEADBUTT_TREE': ('MB_HEADBUTT_TREE', True, 3),
    'CUT_TREE': ('MB_CUT_TREE', True, 3),  # cleared with the Cut field move (fldeff_cut.c)
}


def collision(name):
    if name in COLLISION:
        return COLLISION[name]
    # Unnamed values: Crystal treats low nibble 7/F as solid.
    try:
        v = int(name, 16)
    except ValueError:
        return ('MB_NORMAL', True, 3)
    return ('MB_NORMAL', (v & 0xF) in (7, 0xF), 3)


DIRECTIONS = {'north': 'up', 'south': 'down', 'west': 'left', 'east': 'right'}

MOVEMENT = {
    'SPRITEMOVEDATA_STANDING_DOWN': 'MOVEMENT_TYPE_FACE_DOWN',
    'SPRITEMOVEDATA_STANDING_UP': 'MOVEMENT_TYPE_FACE_UP',
    'SPRITEMOVEDATA_STANDING_LEFT': 'MOVEMENT_TYPE_FACE_LEFT',
    'SPRITEMOVEDATA_STANDING_RIGHT': 'MOVEMENT_TYPE_FACE_RIGHT',
    'SPRITEMOVEDATA_WANDER': 'MOVEMENT_TYPE_WANDER_AROUND',
    'SPRITEMOVEDATA_SWIM_WANDER': 'MOVEMENT_TYPE_WANDER_AROUND',
    'SPRITEMOVEDATA_WALK_UP_DOWN': 'MOVEMENT_TYPE_WANDER_UP_AND_DOWN',
    'SPRITEMOVEDATA_WALK_LEFT_RIGHT': 'MOVEMENT_TYPE_WANDER_LEFT_AND_RIGHT',
    'SPRITEMOVEDATA_SPINRANDOM_SLOW': 'MOVEMENT_TYPE_LOOK_AROUND',
    'SPRITEMOVEDATA_SPINRANDOM_FAST': 'MOVEMENT_TYPE_LOOK_AROUND',
    'SPRITEMOVEDATA_SPINCLOCKWISE': 'MOVEMENT_TYPE_ROTATE_CLOCKWISE',
    'SPRITEMOVEDATA_SPINCOUNTERCLOCKWISE': 'MOVEMENT_TYPE_ROTATE_COUNTERCLOCKWISE',
    'SPRITEMOVEDATA_STILL': 'MOVEMENT_TYPE_NONE',
    'SPRITEMOVEDATA_POKEMON': 'MOVEMENT_TYPE_FACE_DOWN',
    'SPRITEMOVEDATA_SUDOWOODO': 'MOVEMENT_TYPE_FACE_DOWN',
    'SPRITEMOVEDATA_BIGDOLL': 'MOVEMENT_TYPE_NONE',
    'SPRITEMOVEDATA_BIGDOLLSYM': 'MOVEMENT_TYPE_NONE',
    'SPRITEMOVEDATA_BIGDOLLASYM': 'MOVEMENT_TYPE_NONE',
    'SPRITEMOVEDATA_SMASHABLE_ROCK': 'MOVEMENT_TYPE_NONE',
    'SPRITEMOVEDATA_STRENGTH_BOULDER': 'MOVEMENT_TYPE_NONE',
}

# Crystal sprite -> nearest existing overworld graphic. Entries mapped to a
# stand-in are listed in each report so the art can be drawn later.
SPRITES = {
    'GAMEBOY_KID': 'GAMEBOY_KID', 'RIVAL': 'RIVAL', 'OAK': 'PROF_OAK', 'RED': 'RED',
    'BILL': 'BILL', 'KURT': 'KURT', 'MOM': 'MOM', 'ELM': 'PROF_ELM',
    'FALKNER': 'FALKNER', 'WHITNEY': 'WHITNEY', 'BUGSY': 'BUGSY',
    'BUG_CATCHER': 'BUG_CATCHER', 'YOUNGSTER': 'YOUNGSTER', 'LASS': 'LASS',
    'SUPER_NERD': 'SUPER_NERD', 'POKEFAN_F': 'POKEFAN_F', 'NURSE': 'NURSE',
    'LINK_RECEPTIONIST': 'LINK_RECEPTIONIST', 'SCIENTIST': 'SCIENTIST', 'SAGE': 'SAGE',
    'GENTLEMAN': 'GENTLEMAN', 'BLACK_BELT': 'BLACK_BELT', 'OFFICER': 'OFFICER',
    'SLOWPOKE': 'SLOWPOKE', 'SAILOR': 'SAILOR', 'SUDOWOODO': 'SUDOWOODO',
    'PIKACHU': 'PIKACHU', 'JIGGLYPUFF': 'JIGGLYPUFF', 'BUTTERFREE': 'BUTTERFREE',
    'LUGIA': 'LUGIA', 'HO_OH': 'HOOH', 'STANDING_YOUNGSTER': 'YOUNGSTER',
    'POKE_BALL': 'ITEM_BALL', 'ROCK': 'BREAKABLE_ROCK', 'BOULDER': 'PUSHABLE_BOULDER',
    'FISHER': 'FISHERMAN', 'GRAMPS': 'OLD_MAN', 'GRANNY': 'OLD_WOMAN',
    'SWIMMER_GUY': 'SWIMMER_M', 'SWIMMER_GIRL': 'SWIMMER_F',
    'ROCKET': 'ROCKET_GRUNT_M', 'ROCKET_GIRL': 'ROCKET_GRUNT_F', 'CLERK': 'MART_EMPLOYEE',
    'POKEFAN_M': 'FAT_MAN', 'RECEPTIONIST': 'LINK_RECEPTIONIST',
    # variable sprites, as InitializeEventsScript first sets them
    'OLIVINE_RIVAL': 'RIVAL', 'WEIRD_TREE': 'SUDOWOODO', 'AZALEA_ROCKET': 'ROCKET_GRUNT_M',
}
# Sprites drawn or imported for the port (porting/crystal_sprites).
SPRITES.update({
    'COOLTRAINER_M': 'COOLTRAINER_M', 'COOLTRAINER_F': 'COOLTRAINER_F', 'BEAUTY': 'BEAUTY',
    'ROCKER': 'ROCKER', 'BIKER': 'BIKER', 'CAPTAIN': 'CAPTAIN', 'GYM_GUIDE': 'GYM_GUIDE',
    'FISHING_GURU': 'FISHING_GURU', 'TEACHER': 'TEACHER', 'KIMONO_GIRL': 'KIMONO_GIRL',
    'TWIN': 'LITTLE_GIRL', 'PHARMACIST': 'SCIENTIST', 'ELDER': 'SAGE', 'CAL': 'COOLTRAINER_M',
    'FALKNER': 'FALKNER', 'MORTY': 'MORTY', 'CHUCK': 'CHUCK', 'JASMINE': 'JASMINE', 'PRYCE': 'PRYCE',
    'CLAIR': 'CLAIR', 'WILL': 'WILL', 'KOGA': 'KOGA', 'BRUNO': 'BRUNO', 'KAREN': 'KAREN',
    'LANCE': 'LANCE', 'BROCK': 'BROCK', 'MISTY': 'MISTY', 'SURGE': 'SURGE', 'ERIKA': 'ERIKA',
    'JANINE': 'JANINE', 'SABRINA': 'SABRINA', 'BLAINE': 'BLAINE', 'BLUE': 'BLUE', 'DAISY': 'DAISY',
    'REDS_MOM': 'REDS_MOM', 'KURT_OUTSIDE': 'KURT', 'CHRIS': 'GOLD_NORMAL', 'COPYCAT': 'KRIS_NORMAL',
    # variable sprites, as InitializeEventsScript first sets them: the disguised
    # Fuchsia Gym trainers all start out looking like Janine
    'JANINE_IMPERSONATOR': 'JANINE', 'FUCHSIA_GYM_1': 'JANINE', 'FUCHSIA_GYM_2': 'JANINE',
    'FUCHSIA_GYM_3': 'JANINE', 'FUCHSIA_GYM_4': 'JANINE',
    'SUICUNE': 'SUICUNE', 'ENTEI': 'ENTEI', 'RAIKOU': 'RAIKOU', 'VOLTORB': 'VOLTORB',
    'MACHOP': 'MACHOP', 'SURF': 'LAPRAS', 'POLIWAG': 'POLIWRATH', 'BIG_SNORLAX': 'SNORLAX',
    'POKEDEX': 'POKEDEX', 'TAUROS': 'MILTANK', 'GYARADOS': 'GYARADOS_RED', 'RHYDON': 'RHYDON',
    'ZUBAT': 'ZUBAT', 'DIGLETT': 'DIGLETT', 'DRAGON': 'DRAGONITE', 'EKANS': 'DRATINI',
    'JYNX': 'ABRA', 'ODDISH': 'BAYLEEF', 'FRUIT_TREE': 'FRUIT_TREE', 'CLEFAIRY': 'CLEFAIRY',
    'FAIRY': 'CLEFAIRY', 'BIRD': 'PIDGEY', 'MOLTRES': 'FEAROW', 'GROWLITHE': 'MEOWTH',
    'MONSTER': 'RHYDON',
})
# Crystal reuses one generic sprite for many species; these objects get the
# sprite of the Pokemon they actually are. Keyed by (Crystal map, script label),
# or (Crystal map, 1-based object number) where the script label is shared.
OBJECT_SPRITES = {
    ('IlexForest', 'IlexForestFarfetchdScript'): 'FARFETCHD',
    ('CharcoalKiln', 'CharcoalKilnFarfetchd'): 'FARFETCHD',
    ('Route28SteelWingHouse', 'CelebritysFearow'): 'FEAROW',
    ('CopycatsHouse2F', 'CopycatsDodrio'): 'DODUO',
    ('MrFujisHouse', 'MrFujisPidgey'): 'PIDGEY',
    ('MrFujisHouse', 'MrFujisNidorino'): 'NIDORINO',
    ('MrFujisHouse', 'MrFujisPsyduck'): 'PSYDUCK',
    ('TeamRocketBaseB3F', 'RocketBaseMurkrow'): 'MURKROW',
    ('ViridianNicknameSpeechHouse', 'Speary'): 'SPEAROW',
    ('ViridianNicknameSpeechHouse', 'Rattey'): 'RATTATA',
    ('CeladonMansion1F', 'CeladonMansion1FMeowth'): 'MEOWTH',
    ('CeladonMansion1F', 'CeladonMansion1FNidoranF'): 'NIDORAN_F',
    ('NationalPark', 'NationalParkPersian'): 'PERSIAN',
    ('PewterNidoranSpeechHouse', 'PewterNidoran'): 'NIDORAN_M',
    ('RadioTower4F', 'RadioTowerMeowth'): 'MEOWTH',
    ('CopycatsHouse1F', 'CopycatsHouse1FBlisseyScript'): 'CHANSEY',
    ('PokemonFanClub', 'PokemonFanClubClefairyDollScript'): 'CLEFAIRY_DOLL',
    ('OlivineLighthouse6F', 'OlivineLighthouseAmphy'): 'AMPHAROS',
    ('Route30', 6): 'RATTATA', ('Route30', 7): 'RATTATA',
    ('CopycatsHouse2F', 3): 'CLEFAIRY_DOLL', ('CopycatsHouse2F', 4): 'RHYDON', ('CopycatsHouse2F', 5): 'PIDGEY',
}
STAND_INS = {}

MUSIC = {
    'MUSIC_NEW_BARK_TOWN': 'MUS_NEW_BARK', 'MUSIC_ROUTE_29': 'MUS_ROUTE29',
    'MUSIC_CHERRYGROVE_CITY': 'MUS_CHERRYGROVE', 'MUSIC_ROUTE_30': 'MUS_ROUTE30',
    'MUSIC_VIOLET_CITY': 'MUS_VIOLET', 'MUSIC_AZALEA_TOWN': 'MUS_AZALEA',
    'MUSIC_GOLDENROD_CITY': 'MUS_GOLDENROD', 'MUSIC_ROUTE_34': 'MUS_ROUTE34',
    'MUSIC_ROUTE_36': 'MUS_ROUTE34', 'MUSIC_ROUTE_37': 'MUS_GSC_ROUTE38',
    'MUSIC_POKEMON_CENTER': 'MUS_POKE_CENTER', 'MUSIC_GYM': 'MUS_GYM',
    'MUSIC_UNION_CAVE': 'MUS_UNION_CAVE', 'MUSIC_DARK_CAVE': 'MUS_DARK_CAVE',
    'MUSIC_RUINS_OF_ALPH_INTERIOR': 'MUS_RUINS_OF_ALPH', 'MUSIC_SPROUT_TOWER': 'MUS_SPROUT_TOWER',
    'MUSIC_NATIONAL_PARK': 'MUS_NATIONAL_PARK', 'MUSIC_ELM_LAB': 'MUS_ELMS_LAB',
    'MUSIC_MOM': 'MUS_MOMS_THEME', 'MUSIC_GAME_CORNER': 'MUS_GAME_CORNER',
    'MUSIC_POKECOM_CENTER': 'MUS_POKECOM_CENTER', 'MUSIC_ROCKET_HIDEOUT': 'MUS_RG_ROCKET_HIDEOUT',
    'MUSIC_VICTORY_ROAD': 'MUS_VICTORY_ROAD', 'MUSIC_PEWTER_CITY': 'MUS_PEWTER',
    'MUSIC_ROCKET_OVERTURE': 'MUS_ROCKET_TAKEOVER', 'MUSIC_BUG_CATCHING_CONTEST': 'MUS_BUG_CATCHING_CONTEST',
    'MUSIC_HALL_OF_FAME': 'MUS_HALL_OF_FAME_ROOM', 'MUSIC_ROUTE_1': 'MUS_RG_ROUTE1',
    'MUSIC_ROUTE_3': 'MUS_RG_ROUTE3', 'MUSIC_ROUTE_12': 'MUS_RG_ROUTE11',
    'MUSIC_PALLET_TOWN': 'MUS_RG_PALLET', 'MUSIC_VIRIDIAN_CITY': 'MUS_RG_PEWTER',
    'MUSIC_CELADON_CITY': 'MUS_RG_CELADON', 'MUSIC_LAVENDER_TOWN': 'MUS_RG_LAVENDER',
    'MUSIC_VERMILION_CITY': 'MUS_RG_VERMILLION', 'MUSIC_MT_MOON': 'MUS_RG_MT_MOON',
    'MUSIC_OAK': 'MUS_OAKS_THEME', 'MUSIC_LAKE_OF_RAGE_ROCKET_RADIO': 'MUS_ROCKET_TAKEOVER',
    'MUSIC_CHERRYGROVE_CITY_': 'MUS_CHERRYGROVE',
    # Crystal songs with their own GBA version (porting/crystal_music, include/constants/songs.h)
    'MUSIC_ECRUTEAK_CITY': 'MUS_ECRUTEAK', 'MUSIC_LAKE_OF_RAGE': 'MUS_LAKE_OF_RAGE',
    'MUSIC_TIN_TOWER': 'MUS_TIN_TOWER', 'MUSIC_BURNED_TOWER': 'MUS_BURNED_TOWER',
    'MUSIC_LIGHTHOUSE': 'MUS_LIGHTHOUSE', 'MUSIC_DRAGONS_DEN': 'MUS_DRAGONS_DEN',
    'MUSIC_DANCING_HALL': 'MUS_DANCING_HALL', 'MUSIC_SS_AQUA': 'MUS_SS_AQUA',
    'MUSIC_MT_MOON_SQUARE': 'MUS_MT_MOON_SQUARE', 'MUSIC_INDIGO_PLATEAU': 'MUS_INDIGO_PLATEAU',
    'MUSIC_BATTLE_TOWER_LOBBY': 'MUS_BATTLE_TOWER_LOBBY', 'MUSIC_BATTLE_TOWER_THEME': 'MUS_BATTLE_TOWER',
    'MUSIC_ROUTE_2': 'MUS_ROUTE2', 'MUSIC_ROUTE_26': 'MUS_ROUTE26',
}
MUSIC_FALLBACK = {'TOWN': 'MUS_VIOLET', 'ROUTE': 'MUS_ROUTE30', 'INDOOR': 'MUS_VIOLET',
                  'GATE': 'MUS_VIOLET', 'CAVE': 'MUS_UNION_CAVE', 'DUNGEON': 'MUS_UNION_CAVE'}

MAP_TYPES = {'TOWN': 'MAP_TYPE_TOWN', 'ROUTE': 'MAP_TYPE_ROUTE', 'INDOOR': 'MAP_TYPE_INDOOR',
             'GATE': 'MAP_TYPE_INDOOR', 'CAVE': 'MAP_TYPE_UNDERGROUND',
             'DUNGEON': 'MAP_TYPE_UNDERGROUND', 'ENVIRONMENT_5': 'MAP_TYPE_INDOOR'}

# Crystal item names that the engine spells differently
ITEM_ALIASES = {'PARLYZ_HEAL': 'PARALYZE_HEAL', 'X_SPCL_ATK': 'X_SPECIAL', 'EXP_SHARE': 'EXP_SHARE',
                'BRIGHTPOWDER': 'BRIGHT_POWDER', 'TWISTEDSPOON': 'TWISTED_SPOON', 'BLACKGLASSES': 'BLACK_GLASSES',
                'SILVERPOWDER': 'SILVER_POWDER', 'NEVERMELTICE': 'NEVER_MELT_ICE', 'DEEPSEASCALE': 'DEEP_SEA_SCALE',
                'DEEPSEATOOTH': 'DEEP_SEA_TOOTH', 'ELIXER': 'ELIXIR', 'MAX_ELIXER': 'MAX_ELIXIR'}

STD_TEXT = {'PokecenterSignScript': 'PokecenterSignText', 'MartSignScript': 'MartSignText'}


def norm(s):
    s = s.lower().replace('pokemoncenter', 'pokecenter').replace('_', '')
    return re.sub(r'(city|town)', '', s)


def snake(label):
    """Route37 -> ROUTE_37 style, only used for new names."""
    s = re.sub(r'(?<=[a-z])(?=[A-Z0-9])|(?<=[0-9])(?=[A-Z])', '_', label)
    return s.upper()


def write_jasc(path, colors):
    lines = ['JASC-PAL', '0100', '16'] + ['%d %d %d' % c for c in colors]
    with open(path, 'w', newline='\r\n') as f:
        f.write('\n'.join(lines) + '\n')


def to8(c):
    r, g, b = c
    return (r * 255 // 31, g * 255 // 31, b * 255 // 31)


class Repo:
    def __init__(self, root):
        self.root = root
        self.layouts = json.load(open(self.p('data/layouts/layouts.json')))
        self.groups = json.load(open(self.p('data/maps/map_groups.json')))
        self.map_ids = {}
        for name in os.listdir(self.p('data/maps')):
            f = self.p('data/maps', name, 'map.json')
            if os.path.exists(f):
                self.map_ids[name] = json.load(open(f))['id']
        self.items = set(re.findall(r'#define (ITEM_\w+)', open(self.p('include/constants/items.h')).read()))
        self.flags = set()
        for fh in ('include/constants/flags.h', 'include/constants/crystal_flags.h'):
            if os.path.exists(self.p(fh)):
                self.flags |= set(re.findall(r'#define (FLAG_\w+)', open(self.p(fh)).read()))
        self.gfx = set(re.findall(r'#define (OBJ_EVENT_GFX_\w+)', open(self.p('include/constants/event_objects.h')).read()))
        self.songs = set(re.findall(r'#define (MUS_\w+)', open(self.p('include/constants/songs.h')).read()))
        self.mapsecs = set(re.findall(r'(MAPSEC_\w+)', open(self.p('include/constants/region_map_sections.h')).read()))
        self.fruit = set(re.findall(r'#define (FRUIT_TREE_\w+)', open(self.p('include/constants/fruit_trees.h')).read()))
        tj = self.p('porting/crystal_trainers/trainer_ids.json')
        self.trainer_ids = json.load(open(tj)) if os.path.exists(tj) else {}

    def p(self, *a):
        return os.path.join(self.root, *a)

    def save(self):
        with open(self.p('data/layouts/layouts.json'), 'w') as f:
            json.dump(self.layouts, f, indent=2)
            f.write('\n')
        with open(self.p('data/maps/map_groups.json'), 'w') as f:
            json.dump(self.groups, f, indent=2)
            f.write('\n')


class Report:
    def __init__(self, label):
        self.label = label
        self.items = OrderedDict()

    def add(self, section, line):
        self.items.setdefault(section, []).append(line)

    def write(self, path):
        out = [f'# {self.label}: items left to port by hand', '']
        if not self.items:
            out.append('Nothing left: every event converted automatically.')
        for sec, lines in self.items.items():
            out.append(f'## {sec}')
            out.append('')
            out.extend(f'- {l}' for l in lines)
            out.append('')
        open(path, 'w').write('\n'.join(out))


def square_ids(ts, grid):
    """grid of Crystal quadrant indices (and primary ids) -> metatile ids of
    tileset ts, with the art's context variants chosen on grid."""
    names = crystal_art.variant_names(ts['base'], grid)
    ids = ts['ids']
    out = []
    for y, row in enumerate(grid):
        o = []
        for x, v in enumerate(row):
            if v < NUM_METATILES_IN_PRIMARY:
                o.append(v)
                continue
            n = names[y][x]
            q = ('v', ts['base'], v, n[1]) if n else ('b', ts['base'], v)
            if q not in ids and n:
                q = ('b', ts['base'], v)
            o.append(ids.get(q, v))
        out.append(o)
    return out


_SOURCE_QUADS = {}


def source_squares(c, info, around=None):
    """A map's squares as Crystal has them: rows of (quadrant id, wall and
    elevation bits), the way MapConverter.convert() writes a layout. The
    rebuild reads map.bin back into quadrants, so this is what tells a square
    that was once written wrongly from a right one."""
    if info.tileset not in _SOURCE_QUADS:
        ts = c.tileset(info.tileset)
        meta, coll = ts['metatiles'], ts['collision']
        index, blocks = {}, []
        for b in range(len(meta) // 16):
            blk = meta[b * 16:b * 16 + 16]
            cl = coll[b] if b < len(coll) else ['WALL'] * 4
            quads = []
            for qi, (qx, qy) in enumerate(((0, 0), (2, 0), (0, 2), (2, 2))):
                key = (tuple(blk[(qy + dy) * 4 + qx + dx] for dy in (0, 1) for dx in (0, 1)), cl[qi])
                _, solid, elev = collision(cl[qi])
                quads.append((NUM_METATILES_IN_PRIMARY + index.setdefault(key, len(index)),
                              ((1 if solid else 0) << 10) | (elev << 12)))
            blocks.append(quads)
        _SOURCE_QUADS[info.tileset] = blocks
    blocks = _SOURCE_QUADS[info.tileset]
    data = c.blocks(info)
    out = [[None] * (info.width * 2) for _ in range(info.height * 2)]
    for by in range(info.height):
        for bx in range(info.width):
            b = data[by * info.width + bx]
            if b >= len(blocks):
                b = 0
            for qi, (dx, dy) in enumerate(((0, 0), (1, 0), (0, 1), (1, 1))):
                out[by * 2 + dy][bx * 2 + dx] = blocks[b][qi]
    # FireRed's Mart and Center stand one square left of Crystal's fronts
    # (art.footprint): the square column they take is wall, the one a Mart
    # leaves is open ground
    if hasattr(c, 'maps'):
        base = info.tileset[len('TILESET_'):].lower()
        crystal_art.load_spec(base, c)
        was = [row[:] for row in out]
        for (x, y), what in crystal_art.footprint_edits(base, footprint_grid(out, around))[0].items():
            q, bits = was[y][x]
            out[y][x] = (q, bits | 0x400 if what == 'wall' else 3 << 12 if what == 'open' else was[what[1]][what[0]][1])
    return out


def footprint_grid(src, around):
    """The grid art.footprint_edits reads: the map's quadrants, set into
    around (EdgeContext.padded: what lies around the map) when that is given,
    so that a front lying across two maps is seen whole."""
    quads = [[q for q, _ in row] for row in src]
    if around is None or len(around) != len(quads) + 2 * around.pad:
        return quads
    grid = crystal_art.Field(row[:] for row in around)
    grid.pad = around.pad
    for y, row in enumerate(quads):
        grid[y + grid.pad][grid.pad:grid.pad + len(row)] = row
    return grid


def checked(ids, what):
    """ids, after making sure each fits the 10 bits a map square has for it:
    a larger one would run into the wall bit and draw a primary metatile."""
    for row in ids:
        for n in row:
            if not 0 <= n < NUM_METATILES_IN_PRIMARY + MAX_SECONDARY:
                raise SystemExit(f'{what}: metatile id {n:#x} does not fit a map square')
    return ids


def variant_grid_in_context(ts, lay, edges, base_of):
    """Metatile ids for a whole layout, choosing variants with the border
    blocks and connected maps around it in view. Returns (map grid, border)."""
    W, H = lay['width'], lay['height']
    pad = edges.padded(lay['id'], base_of)
    grid = crop(square_ids(ts, pad), PAD, PAD, W, H)
    bf = square_ids(ts, edges.border_field(lay['id']))
    border = [[bf[PAD + r][PAD + c] for c in range(2)] for r in range(2)]
    return grid, border


def variant_grid(ts, grid):
    """Metatile ids for map.bin entries (see porting/crystal_art/art.py);
    collision and elevation bits are kept, and entries are first turned back
    into Crystal quadrants with the tileset's variants.txt as last built."""
    to_base = ts.get('old_variants', {})
    ids = [[to_base.get(e & 0x3FF, e & 0x3FF) for e in row] for row in grid]
    new = checked(square_ids(ts, ids), ts['label'])
    return [[(e & ~0x3FF) | n for e, n in zip(row, nrow)] for row, nrow in zip(grid, new)]


PAD = 6   # even, so row and column parity are kept
FAR_X, FAR_Y = 7, 6   # how far past a map's edge the screen can show (fieldmap.c: FillBordersOfNearestMaps)


# Towns above which the game draws another map's border block in place of
# their own (fieldmap.c, sFillerAbove: keep the two lists the same): layout ->
# the layout whose border block shows straight above it. Their own border is
# sea, and it lay behind the trees and houses of their top row.
FILLER_ABOVE = {
    'LAYOUT_CHERRYGROVE_CITY': 'LAYOUT_ROUTE30',
    'LAYOUT_GOLDENROD_CITY': 'LAYOUT_ROUTE35',
    'LAYOUT_OLIVINE_CITY': 'LAYOUT_ROUTE_39',
    'LAYOUT_VERMILION_CITY': 'LAYOUT_ROUTE_6',
}


class BorderQuad(int):
    """A border-block square in a padded grid. It compares and hashes as its
    quadrant index; choosers can tell it from a real map square (art drawn on
    it, like a tree tip, would not show: every border square is the same)."""
    border = True
    real = None     # where another map on another tileset lies there: its square, as one of
    #                 this tileset's (None when this tileset has no such square)


class EdgeContext:
    """What lies around each layout in game: the connected maps and, elsewhere,
    the 2x2 border blocks, as Crystal quadrant indices. Read once, before any
    tileset or layout is rewritten, so every map.bin is decoded with the
    variant table it was written with."""

    def __init__(self, repo):
        self.repo = repo
        self.same = None
        self.grids = {}          # layout label -> (base grid, border 2x2, secondary tileset)
        for lay in repo.layouts['layouts']:
            if not lay or not lay.get('secondary_tileset', '').startswith('gTileset_Crystal'):
                continue
            camel = lay['secondary_tileset'][len('gTileset_'):]
            name = re.sub(r'(?<!^)(?=[A-Z])', '_', camel).lower()
            vfile = repo.p('data/tilesets/secondary', name, 'variants.txt')
            to_base = {}
            if os.path.exists(vfile):
                for line in open(vfile):
                    if line.strip() and not line.startswith('#'):
                        a, b = line.split()[:2]
                        to_base[int(a, 16)] = int(b, 16)

            def read(key, w, h):
                data = open(repo.p(lay[key]), 'rb').read()
                if len(data) != w * h * 2:
                    return None
                v = struct.unpack('<%dH' % (w * h), data)
                return [[to_base.get(e & 0x3FF, e & 0x3FF) for e in v[y * w:(y + 1) * w]] for y in range(h)]
            self.grids[lay['id']] = (read('blockdata_filepath', lay['width'], lay['height']),
                                     read('border_filepath', 2, 2), lay['secondary_tileset'])
        self.conns = {}
        maps = {}
        for m in os.listdir(repo.p('data/maps')):
            f = repo.p('data/maps', m, 'map.json')
            if os.path.exists(f):
                j = json.load(open(f))
                maps[j['id']] = j
        for j in maps.values():
            if j.get('layout') in self.grids:
                self.conns[j['layout']] = [(c['direction'], c['offset'], maps[c['map']]['layout'])
                                           for c in (j.get('connections') or []) if c.get('map') in maps]

    def padded(self, lay_id, base_of):
        """The layout's base grid with PAD cells of surroundings on every side.
        base_of(secondary tileset label) is that tileset's Crystal base name;
        a connected map on another Crystal tileset counts as border, with the
        map's own square noted on it (BorderQuad.real) when self.same, a
        function (from base, to base, square) -> square or None, is set."""
        g, border, ts = self.grids[lay_id]
        H, W = len(g), len(g[0])
        out = crystal_art.Field([BorderQuad(border[(y + 8) & 1][(x + 8) & 1]) if border else 0
                                 for x in range(-PAD, W + PAD)] for y in range(-PAD, H + PAD))
        out.pad = PAD
        lender = self.grids.get(FILLER_ABOVE.get(lay_id), (None, None, None))
        if border and lender[1]:
            for y in range(-PAD, 0):
                for x in range(W):
                    q = lender[1][(y + 8) & 1][(x + 8) & 1]
                    if base_of(lender[2]) != base_of(ts):
                        q = self.same(base_of(lender[2]), base_of(ts), q) if self.same else None
                    if q is not None:
                        out[y + PAD][x + PAD] = BorderQuad(q)
        for d, off, other in self.conns.get(lay_id, []):
            og, _, ots = self.grids.get(other, (None, None, None))
            if not og:
                continue
            foreign = base_of(ots) != base_of(ts)
            if foreign and not self.same:
                continue
            oh, ow = len(og), len(og[0])
            for y in range(-PAD, H + PAD):
                for x in range(-PAD, W + PAD):
                    if d == 'up' and y < 0:
                        oy, ox = oh + y, x - off
                    elif d == 'down' and y >= H:
                        oy, ox = y - H, x - off
                    elif d == 'left' and x < 0:
                        oy, ox = y - off, ow + x
                    elif d == 'right' and x >= W:
                        oy, ox = y - off, x - W
                    else:
                        continue
                    if 0 <= oy < oh and 0 <= ox < ow:
                        if foreign:
                            # still drawn as border (the art of this map goes by its
                            # border blocks there), but choosers can ask what is real
                            q = BorderQuad(out[y + PAD][x + PAD])
                            q.real = self.same(base_of(ots), base_of(ts), og[oy][ox])
                            out[y + PAD][x + PAD] = q
                        else:
                            out[y + PAD][x + PAD] = og[oy][ox]
        for y in range(H):
            out[y + PAD][PAD:PAD + W] = g[y]
        # interiors whose art has a frame (art.CEIL): the ring of squares
        # around the map, drawn by the game from the layout's frame.bin
        # (fieldmap.c): the upper half of FireRed's two-square back wall
        # above the map, side walls beside it, the door frame below it
        if not self.conns.get(lay_id) and crystal_art.has_ceiling(base_of(ts)):
            for x in range(-1, W + 1):
                out[PAD - 1][PAD + x] = crystal_art.CEIL
                out[PAD + H][PAD + x] = crystal_art.BOTTOM
            for y in range(H):
                out[PAD + y][PAD - 1] = crystal_art.SIDE_L
                out[PAD + y][PAD + W] = crystal_art.SIDE_R
        return out

    def border_field(self, lay_id):
        """The border blocks tiled over a 2*PAD square (border row r on rows of parity r)."""
        _, border, _ = self.grids[lay_id]
        return [[border[y & 1][x & 1] for x in range(2 * PAD)] for y in range(2 * PAD)]


def crop(grid, x0, y0, w, h):
    return [row[x0:x0 + w] for row in grid[y0:y0 + h]]


# ---------------------------------------------------------------------------
class TilesetBuilder:
    """One Emerald secondary tileset per (Crystal tileset, roof, palette set)."""

    def __init__(self, crystal, repo):
        self.c = crystal
        self.repo = repo
        self.built = {}
        self.stats = {}
        self.link = {}      # colour merges the outdoor tilesets make alike (gba._pack_tight)

    def key(self, info):
        roof = self.c.roof_for_group(info.group) if info.tileset in ('TILESET_JOHTO', 'TILESET_JOHTO_MODERN') else None
        pals = self.c.map_palettes(info)
        pal_sig = tuple(tuple(map(tuple, pals[n])) for n in self.c.PAL_NAMES)
        return (info.tileset, roof, pal_sig)

    def get(self, info):
        k = self.key(info)
        if k not in self.built:
            self.built[k] = self._build(info, *k)
        return self.built[k]

    def _name(self, info, roof):
        base = self.c.tileset_name(info.tileset)
        env = {'TOWN': 'out', 'ROUTE': 'out', 'INDOOR': 'in', 'GATE': 'in'}.get(info.environment, 'cave')
        parts = ['crystal', base]
        if roof:
            parts.append(roof)
        parts.append(env)
        if env == 'out':
            parts.append('g%d' % info.group)
        return '_'.join(parts)

    def _base_art(self, tileset_const, roof, info, name='?'):
        """A Crystal tileset's quadrant keys, behaviours, block layout and
        art, with this roof and the map's palettes."""
        ts = self.c.tileset(tileset_const)
        palmap = ts['palmap']
        roof_tiles = self.c.roof_pixels(roof) if roof else None
        gbc_pals = self.c.map_palettes(info)

        pal_index = {n: i for i, n in enumerate(self.c.PAL_NAMES)}

        def tile_pal(tid):
            p = palmap[tid] if tid < len(palmap) else 'GRAY'
            return pal_index.get(p, 0)

        def pixels(tid):
            if roof_tiles and 0x0A <= tid < 0x0A + 9:
                return roof_tiles[tid - 0x0A]
            return self.c.tile_pixels(ts, tid)

        def quad_image(tids):
            """Crystal's own art for a quadrant: 16x16 RGBA in the map's day palettes."""
            im = Image.new('RGBA', (16, 16))
            p = im.load()
            for i, tid in enumerate(tids):
                px = pixels(tid) or [[0] * 8 for _ in range(8)]
                pal = gbc_pals[self.c.PAL_NAMES[tile_pal(tid)]]
                for y in range(8):
                    for x in range(8):
                        p[(i % 2) * 8 + x, (i // 2) * 8 + y] = to8(pal[px[y][x]]) + (255,)
            return im

        meta = ts['metatiles']
        coll = ts['collision']
        quad_ids = {}
        keys = []
        attrs = []
        block_quads = []
        for b in range(len(meta) // 16):
            blk = meta[b * 16:b * 16 + 16]
            cl = coll[b] if b < len(coll) else ['WALL'] * 4
            quads = []
            for qi, (qx, qy) in enumerate(((0, 0), (2, 0), (0, 2), (2, 2))):
                tids = tuple(blk[(qy + dy) * 4 + qx + dx] for dy in (0, 1) for dx in (0, 1))
                c = cl[qi]
                key = (tids, c)
                if key not in quad_ids:
                    keys.append(key)
                    behavior, _, _ = collision(c)
                    attrs.append(behavior)
                    quad_ids[key] = len(keys) - 1
                quads.append((quad_ids[key], c))
            block_quads.append(quads)

        if len(keys) > MAX_SECONDARY:
            raise SystemExit(f'{name}: {len(keys)} metatiles exceed {MAX_SECONDARY}')

        # Art: GBA art from porting/crystal_art where a quadrant has some,
        # Crystal's own tiles everywhere else.
        ctx = crystal_art.Context(self.c, self.repo.root, ts['name'], roof, gbc_pals, info)
        art = [ctx.art(i, key[0]) or (quad_image(key[0]), None) for i, key in enumerate(keys)]
        return dict(ts=ts, keys=keys, attrs=attrs, block_quads=block_quads, ctx=ctx, art=art)

    def _build(self, info, tileset_const, roof, _sig):
        name = self._name(info, roof)
        camel = ''.join(w.capitalize() for w in name.split('_'))
        B = self._base_art(tileset_const, roof, info, name)
        ts, keys, attrs, block_quads, ctx, art = (B[k] for k in ('ts', 'keys', 'attrs', 'block_quads', 'ctx', 'art'))
        gbc_pals = self.c.map_palettes(info)
        out = self.repo.p('data/tilesets/secondary', name)
        vfile = os.path.join(out, 'variants.txt')
        old_variants = {}
        if os.path.exists(vfile):
            for line in open(vfile):
                if line.strip() and not line.startswith('#'):
                    a, b = line.split()[:2]
                    old_variants[int(a, 16)] = int(b, 16)
        for k, (_, c) in enumerate(keys):
            if c in crystal_art.HOP_DIRS:     # the jump moves onto the lip (art.ledge_jumps)
                attrs[k] = 'MB_NORMAL'
        label = 'gTileset_' + camel

        def square_art(q):
            # a square of this tileset or a neighbour's, in this map's roof and
            # palettes (or, for ('o', label, q), exactly as that neighbour draws it)
            return self._art(label, q, B)

        # only the squares the maps on this tileset (and their neighbours'
        # edges) show get a metatile; see _slots
        order, ids = self._slots('gTileset_' + camel)
        if order is None:       # no map on it yet (first conversion): everything
            order = [('b', ts['name'], NUM_METATILES_IN_PRIMARY + i) for i in range(len(keys))]
            order += [('v', ts['name'], idx, vn) for idx, vn, _ in crystal_art.variant_table(ts['name'], len(keys))]
            ids = {q: NUM_METATILES_IN_PRIMARY + k for k, q in enumerate(order)}
        made = [square_art(q) for q in order]
        art = [m[0] for m in made]
        attrs = [m[1] for m in made]
        if len(art) > MAX_SECONDARY:
            raise SystemExit(f'{name}: {len(art)} metatiles exceed {MAX_SECONDARY}')
        behaviors = self._behavior_values()
        # outdoor tilesets are the crowded ones: pack their colours with the
        # slower packer, and merge the colours of squares that show on both
        # sides of a map edge last (the interiors keep their files as they were)
        tied = getattr(self, '_shared', {}).get(label, ())
        shared = {k for k, q in enumerate(order) if q in tied}
        stats = gba.build(out, ctx.primary, art, [behaviors[b] for b in attrs],
                          shared=shared, tight='Out' in str(label), link=self.link)
        # variants.txt: the Crystal quadrant (and variant) each metatile stands
        # for, so maps can be re-pointed after a rebuild
        with open(vfile, 'w') as f:
            f.write('# metatile -> Crystal quadrant metatile, variant or base, Crystal tileset if not this one\n')
            for k, q in enumerate(order):
                origin = ''
                if q[0] == 'o':
                    origin, q = ' @' + q[1], q[2]
                f.write('%X %X %s%s%s\n' % (NUM_METATILES_IN_PRIMARY + k, q[2], q[3] if q[0] == 'v' else 'base',
                                             ' ' + q[1] if q[1] != ts['name'] or origin else '', origin))
        self.stats[name] = dict(stats, metatiles=len(order), gba_art=ctx.covered)

        self._register(name, camel, stored='Out' in str(label))
        return dict(name=name, label='gTileset_' + camel, block_quads=block_quads,
                    base=ts['name'], nbase=len(keys), old_variants=old_variants, ids=ids,
                    metatiles=len(order), tiles=stats['tiles'])

    def _used_variants(self, label, base, old_variants):
        """(quadrant, variant name) pairs the layouts already on this tileset
        pick, seen with what surrounds them in game, or None when no layout
        uses it yet (first conversion)."""
        lays = [l for l in self.repo.layouts['layouts'] if l and l.get('secondary_tileset') == label]
        if not lays:
            return None
        edges = self.edges()
        used = set()
        for lay in lays:
            if lay['id'] not in edges.grids or not edges.grids[lay['id']][0]:
                continue
            used |= crystal_art.used_variants(base, edges.padded(lay['id'], self.base_of))
            if edges.grids[lay['id']][1]:
                used |= crystal_art.used_variants(base, edges.border_field(lay['id']))
        return used

    # how far into a connected map the game shows its squares: the camera
    # reaches 8 squares past the edge (MAP_OFFSET 7 plus the half square)
    STRIP = 8

    def _slots(self, label):
        """(squares in metatile order from id 640, {square: id}) for one tileset.

        A square is ('b', base, quadrant) for a plain Crystal quadrant,
        ('v', base, quadrant, variant) for one of the art's context variants;
        base is the Crystal tileset it comes from. Only the squares a tileset's
        own maps use get a metatile, packed from id 640.

        The game draws a connected map's squares with the CURRENT map's
        tilesets, so wherever one map shows another's squares (within STRIP of
        the shared edge), those squares must have the same id in both
        tilesets: the current tileset holds them too, and the two copies are
        tied to one id. Ids are then shared out like colours on a graph. Where
        the two maps come from different Crystal tilesets (Route 32 / Route 33,
        Route 35 / Goldenrod), a plain quadrant both tilesets have (same Crystal
        tiles and collision) counts as the same square, as on the Game Boy."""
        if not hasattr(self, '_plan'):
            self._plan = self._plan_slots()
        return self._plan.get(label, (None, None))

    def _keys_of(self, base):
        """[(tiles, collision)] quadrant keys of a Crystal tileset, in metatile
        order, and its constant."""
        if not hasattr(self, '_kb'):
            self._kb = {}
            for info in self.c.maps.values():
                ts = self.c.tileset(info.tileset)
                if ts['name'] in self._kb:
                    continue
                keys, seen = [], set()
                meta, coll = ts['metatiles'], ts['collision']
                for b in range(len(meta) // 16):
                    blk = meta[b * 16:b * 16 + 16]
                    cl = coll[b] if b < len(coll) else ['WALL'] * 4
                    for qi, (qx, qy) in enumerate(((0, 0), (2, 0), (0, 2), (2, 2))):
                        k = (tuple(blk[(qy + dy) * 4 + qx + dx] for dy in (0, 1) for dx in (0, 1)), cl[qi])
                        if k not in seen:
                            seen.add(k)
                            keys.append(k)
                self._kb[ts['name']] = (keys, info.tileset)
        if base not in self._kb:
            low = base.lower()
            hits = [n for n in self._kb if low.startswith(n.replace('_', ''))]
            return self._kb[max(hits, key=len)] if hits else ([], None)
        return self._kb[base]

    @staticmethod
    def square(base, idx, vname):
        return ('v', base, idx, vname) if vname else ('b', base, idx)

    def _look(self, label):
        """(roof, map info) a converted secondary label is drawn with."""
        if not hasattr(self, '_looks'):
            self._looks = {}
            for info in self.c.maps.values():
                roof = self.key(info)[1]
                name = self._name(info, roof)
                lab = 'gTileset_' + ''.join(w.capitalize() for w in name.split('_'))
                self._looks.setdefault(lab, (roof, info))
        return self._looks[label]

    def _art(self, label, q, own=None):
        """((bottom, top), behaviour) of square q in tileset label."""
        cache = self.__dict__.setdefault('_artc', {})
        if (label, q) in cache:
            return cache[(label, q)]
        if q[0] == 'o':
            r = self._art(q[1], q[2])
        else:
            roof, info = self._look(label)
            ib, idx, vname = q[1], q[2], (q[3] if q[0] == 'v' else None)
            bases = self.__dict__.setdefault('_basec', {})
            bk = (ib, roof, self.key(info)[2])
            if bk not in bases:
                X = own if own is not None and own['ts']['name'] == ib else \
                    self._base_art(self._keys_of(ib)[1], roof, info, label)
                X = dict(X, attrs=['MB_NORMAL' if c in crystal_art.HOP_DIRS else a
                                   for a, (_, c) in zip(X['attrs'], X['keys'])])
                bases[bk] = X
            X = bases[bk]
            i = idx - NUM_METATILES_IN_PRIMARY
            if vname is None:
                r = X['art'][i], X['attrs'][i]
            else:
                rule = crystal_art.load_variants(ib)[idx][1][vname]
                if isinstance(rule, crystal_art.Jump):
                    r = (X['ctx'].render(rule.rule) if rule.rule else X['art'][i]), rule.behavior
                else:
                    # the ceiling row (art.CEIL) has no Crystal quadrant behind it
                    r = X['ctx'].render(rule), (X['attrs'][i] if i < len(X['attrs']) else 'MB_NORMAL')
        cache[(label, q)] = r
        return r

    def _same_art(self, la, qa, lb, qb):
        (a, ba), (b, bb) = self._art(la, qa), self._art(lb, qb)
        def raw(im):
            return None if im is None else im.convert('RGBA').tobytes()
        return ba == bb and raw(a[0]) == raw(b[0]) and raw(a[1]) == raw(b[1])

    def _plan_slots(self):
        edges = self.edges()
        lays = [l for l in self.repo.layouts['layouts']
                if l and l.get('secondary_tileset', '').startswith('gTileset_Crystal')
                and l['id'] in edges.grids and edges.grids[l['id']][0]]
        label_of = {l['id']: l['secondary_tileset'] for l in lays}
        for base in {self.base_of(label) for label in label_of.values()} & set(self._known_bases()):
            crystal_art.load_spec(base, self.c)     # inherited variants need crystal
        names = {}      # layout id -> grid of squares (None for primary ids), map cells only
        border_of = {}  # layout id -> the four squares of its border block
        need = {}       # tileset label -> set of squares
        for lay in lays:
            lid, label = lay['id'], lay['secondary_tileset']
            base = self.base_of(label)
            got = need.setdefault(label, set())
            for field, keep in ((edges.padded(lid, self.base_of), True),
                                (edges.border_field(lid) if edges.grids[lid][1] else None, False)):
                if field is None:
                    continue
                ng = crystal_art.variant_names(base, field)
                # a frame square no chooser names keeps the border: no metatile
                sq = [[self.square(base, v, ng[y][x][1] if ng[y][x] else None)
                       if v >= NUM_METATILES_IN_PRIMARY and (ng[y][x] or v not in crystal_art.FRAME) else None
                       for x, v in enumerate(row)] for y, row in enumerate(field)]
                got |= {q for row in sq for q in row if q}
                if keep:
                    g = edges.grids[lid][0]
                    names[lid] = [row[PAD:PAD + len(g[0])] for row in sq[PAD:PAD + len(g)]]
                else:
                    border_of[lid] = [sq[PAD + r][PAD + c] for r in range(2) for c in range(2)]

        def strip(lid, d):
            g = names[lid]
            h, w = len(g), len(g[0])
            ys = {'up': range(max(0, h - self.STRIP), h), 'down': range(min(h, self.STRIP))}.get(d, range(h))
            xs = {'left': range(max(0, w - self.STRIP), w), 'right': range(min(w, self.STRIP))}.get(d, range(w))
            return [(x, y) for y in ys for x in xs]

        parent = {}

        def find(a):
            parent.setdefault(a, a)
            while parent[a] != a:
                parent[a] = parent[parent[a]]
                a = parent[a]
            return a

        index_of = {}

        def in_base(base, q):
            """The same square seen as tileset base's own, if it has one."""
            if q[1] == base:
                return q
            if q[0] != 'b':
                return None
            if base not in index_of:
                index_of[base] = {k: NUM_METATILES_IN_PRIMARY + i for i, k in enumerate(self._keys_of(base)[0])}
            key = self._keys_of(q[1])[0][q[2] - NUM_METATILES_IN_PRIMARY]
            i = index_of[base].get(key)
            return ('b', base, i) if i is not None else None

        def tie(label, base, olabel, q):
            # square q of the tileset olabel, shown by a map on tileset label
            mine = in_base(base, q) or q
            if not self._same_art(label, mine, olabel, q):
                # drawn differently here (another roof or palettes):
                # carry the neighbour's own art for its strip
                mine = ('o', olabel, q)
            need[label].add(mine)
            a, b = find((label, mine)), find((olabel, q))
            parent[a] = b

        def place(lid, x, y, d, off, other):
            """Top left square of the map connected to lid, lid's being at (x, y)."""
            g, og = names[lid], names[other]
            return {'up': (x + off, y - len(og)), 'down': (x + off, y + len(g)),
                    'left': (x - len(og[0]), y + off), 'right': (x + len(g[0]), y + off)}[d]

        for lay in lays:
            lid, label = lay['id'], lay['secondary_tileset']
            base = self.base_of(label)
            h, w = len(names[lid]), len(names[lid][0])
            first = {lid} | {c[2] for c in edges.conns.get(lid, [])}
            near = {lid}
            for d, off, other in edges.conns.get(lid, []):
                if other not in names:
                    continue
                # the neighbour's squares in sight of the edge
                if label_of[other] != label:
                    for x, y in strip(other, d):
                        if names[other][y][x] is not None:
                            tie(label, base, label_of[other], names[other][y][x])
                # past the maps' own squares the game draws the border block
                # of the nearest map, out to the neighbours' neighbours
                # (fieldmap.c, FillBordersOfNearestMaps)
                ox, oy = place(lid, 0, 0, d, off, other)
                for d2, off2, o2 in [(None, 0, other)] + list(edges.conns.get(other, [])):
                    if o2 not in names:
                        continue
                    if o2 not in near:
                        near.add(o2)
                        if label_of[o2] != label:
                            for q in border_of.get(o2, []):
                                if q is not None:
                                    tie(label, base, label_of[o2], q)
                    # and a neighbour's neighbour itself, where it lies in the
                    # part of the world the game keeps around this map
                    if o2 in first or label_of[o2] == label:
                        continue
                    x2, y2 = place(other, ox, oy, d2, off2, o2)
                    g2 = names[o2]
                    for y in range(max(0, -FAR_Y - y2), min(len(g2), h + FAR_Y - y2)):
                        for x in range(max(0, -FAR_X - x2), min(len(g2[0]), w + FAR_X - x2)):
                            if g2[y][x] is not None:
                                tie(label, base, label_of[o2], g2[y][x])
        # map scripts (Crystal's changeblock) put plain quadrant q at metatile
        # id q: pin those squares to that slot, packed even if no map shows them
        pins = self._script_pins(lays)
        for label, ids in pins.items():
            base = self.base_of(label)
            for i in ids:
                need.setdefault(label, set()).add(('b', base, i))
        # squares of one tileset that come out drawn the same share one slot:
        # variants of a Crystal quadrant (a dirt rim hidden under a roof top,
        # say), a variant that looks like the plain quadrant, and a
        # neighbour's square that this tileset draws just like its own. Two
        # groups of tied squares are joined only if no tileset then has to
        # show two different pictures in the slot, no two script pins meet,
        # and a tileset's own squares in it are of one Crystal quadrant, so
        # map.bin still reads back to the right Crystal square.
        # Outdoor tilesets only: they are the ones near the 384 limit, and the
        # interiors keep their slots (and so their files) as they were.
        pin_id = {(l, ('b', self.base_of(l), i)): i for l, ids in pins.items() for i in ids}

        def picture(label, q):
            (b, t), beh = self._art(label, q)
            return (beh, b.convert('RGBA').tobytes(),
                    None if t is None else (t.convert('RGBA').tobytes(), bool(t.info.get('above'))))

        def facts(label, q):
            """(picture, own Crystal quadrant or None, script pin or None)"""
            cache = self.__dict__.setdefault('_factc', {})
            if (label, q) not in cache:
                own = (q[1], q[2]) if q[0] != 'o' and q[1] == self.base_of(label) else None
                cache[(label, q)] = (picture(label, q), own, pin_id.get((label, q)))
            return cache[(label, q)]

        members = {}
        for label, items in need.items():
            for q in items:
                members.setdefault(find((label, q)), []).append((label, q))
        outdoor = {r: all('Out' in str(l) for l, _ in g) for r, g in members.items()}

        def joinable(ga, gb):
            pic, own, pin = {}, {}, set()
            for l, q in ga + gb:
                p, o, k = facts(l, q)
                if pic.setdefault(l, p) != p:
                    return False
                if o is not None and own.setdefault(l, o) != o:
                    return False
                if k is not None:
                    pin.add(k)
            return len(pin) <= 1

        for label in sorted(need, key=str):
            if 'Out' not in str(label):
                continue
            kept = {}       # picture -> roots of the groups that show it here
            for q in sorted(need[label], key=lambda q: tuple(str(v) for v in q)):
                r = find((label, q))
                if not outdoor[r]:
                    continue
                roots = kept.setdefault(facts(label, q)[0], [])
                if r in roots:
                    continue
                for o in roots:
                    if joinable(members[o], members[r]):
                        parent[r] = o
                        members[o] += members.pop(r)
                        break
                else:
                    roots.append(r)
        groups = {}
        for label, items in need.items():
            for q in items:
                groups.setdefault(find((label, q)), []).append((label, q))
        # squares that two tilesets show (gba.build merges their colours last)
        self._shared = {}
        for g in groups.values():
            if len({l for l, _ in g}) > 1:
                for l, q in g:
                    self._shared.setdefault(l, set()).add(q)
        taken = {label: set() for label in need}
        slot = {}
        order_key = lambda g: (-len(g), sorted((l,) + tuple(str(v) for v in q) for l, q in g))  # noqa: E731
        def pin_of(g):
            got = {i - NUM_METATILES_IN_PRIMARY for l, q in g if q[0] == 'b'
                   for i in pins.get(l, ()) if q == ('b', self.base_of(l), i)}
            if len(got) > 1:
                raise SystemExit(f'squares tied across a connection need different script ids: {sorted(got)}')
            return got.pop() if got else None
        pinned = [(pin_of(g), g) for g in groups.values()]
        for k, g in sorted(((k, g) for k, g in pinned if k is not None), key=lambda kg: kg[0]):
            if any(k in taken[l] for l, _ in g):
                raise SystemExit(f'script metatile id {k + NUM_METATILES_IN_PRIMARY:#x} pinned twice in one tileset')
            for l, q in g:
                slot[(l, q)] = k
                taken[l].add(k)
        for g in sorted((g for k, g in pinned if k is None), key=order_key):
            k = 0
            while any(k in taken[l] for l, _ in g):
                k += 1
            for l, q in g:
                slot[(l, q)] = k
                taken[l].add(k)
        plans = {}
        for label, items in need.items():
            n = max(slot[(label, q)] + 1 for q in items) if items else 0
            if n > MAX_SECONDARY:
                raise SystemExit(f'{label}: {n} metatiles with shared squares exceed {MAX_SECONDARY}')
            order = [None] * n
            # squares that share a slot: always the same one names it (variants.txt)
            # (one of the tileset's own squares if it has any there, so map.bin reads back)
            base = self.base_of(label)
            for q in sorted(items, key=lambda q: (q[0] == 'o' or q[1] != base, tuple(str(v) for v in q)),
                            reverse=True):
                order[slot[(label, q)]] = q
            first = next((q for q in order if q), None)
            plans[label] = ([q or first for q in order],
                            {q: NUM_METATILES_IN_PRIMARY + slot[(label, q)] for q in items})
        return plans

    def _script_pins(self, lays):
        """{tileset label: {metatile id}} that map scripts set with setmetatile."""
        label_of = {l['id']: l['secondary_tileset'] for l in lays}
        pins = {}
        for f in sorted(glob.glob(self.repo.p('data/maps/*/map.json'))):
            m = json.load(open(f))
            label = label_of.get(m.get('layout'))
            sc = os.path.join(os.path.dirname(f), 'scripts.inc')
            if not label or not os.path.exists(sc):
                continue
            for v in re.findall(r'setmetatile\s+\w+\s*,\s*\w+\s*,\s*(\w+)', open(sc).read()):
                try:
                    i = int(v, 0)
                except ValueError:
                    continue
                if i >= NUM_METATILES_IN_PRIMARY:
                    pins.setdefault(label, set()).add(i)
        return pins

    def edges(self):
        if not hasattr(self, '_edges'):
            self._edges = EdgeContext(self.repo)
            self._edges.same = self.same_square
        return self._edges

    def same_square(self, src, dst, i):
        """Square i of Crystal tileset src as tileset dst's own (the same
        tiles and collision), or None."""
        if not hasattr(self, '_same'):
            self._same = {}
        if (src, dst) not in self._same:
            index = {k: NUM_METATILES_IN_PRIMARY + n for n, k in enumerate(self._keys_of(dst)[0])}
            self._same[(src, dst)] = [index.get(k) for k in self._keys_of(src)[0]]
        table = self._same[(src, dst)]
        n = i - NUM_METATILES_IN_PRIMARY
        return table[n] if 0 <= n < len(table) else None

    def base_of(self, label):
        """Crystal tileset base name ('johto', ...) of a converted secondary label."""
        camel = label[len('gTileset_Crystal'):]
        for base in sorted(self._known_bases(), key=len, reverse=True):
            if camel.lower().startswith(base.replace('_', '')):
                return base
        # no art spec: the Crystal tileset's own name
        self._keys_of('')
        hits = [n for n in self._kb if camel.lower().startswith(n.replace('_', ''))]
        return max(hits, key=len) if hits else camel

    def _known_bases(self):
        if not hasattr(self, '_bases'):
            spec = os.path.join(os.path.dirname(crystal_art.__file__), 'specs')
            self._bases = [f[:-3] for f in os.listdir(spec) if f.endswith('.py')]
        return self._bases

    def _behavior_values(self):
        if hasattr(self, '_bv'):
            return self._bv
        vals = {}
        for m in re.finditer(r'#define (MB_\w+)\s+(0x[0-9A-Fa-f]+|\d+)',
                             open(self.repo.p('include/constants/metatile_behaviors.h')).read()):
            vals[m.group(1)] = int(m.group(2), 0)
        self._bv = vals
        return vals

    def _register(self, name, camel, stored=False):
        """Adds the tileset to the engine's tables. An outdoor tileset
        (stored) keeps its tile art uncompressed in the ROM with its size in
        the header: the game loads it in the middle of a step when the player
        walks onto the next map, and unpacking it there held the step up."""
        r = self.repo
        d = f'data/tilesets/secondary/{name}'
        gfx = r.p('data/tilesets/graphics.inc')
        text = open(gfx).read()
        packed = f'gTilesetTiles_{camel}::\n\t.incbin "{d}/tiles.4bpp.lz"\n'
        plain = f'gTilesetTiles_{camel}::\n\t.incbin "{d}/tiles.4bpp"\ngTilesetTilesEnd_{camel}::\n'
        tiles = plain if stored else packed
        if f'gTilesetTiles_{camel}::' not in text:
            pal_lines = ''.join(f'\t.incbin "data/tilesets/primary/general/palettes/{i:02d}.gbapal"\n' for i in range(7))
            pal_lines += ''.join(f'\t.incbin "{d}/palettes/{i:02d}.gbapal"\n' for i in range(7, 13))
            add = (f'\n\t.align 2\n{tiles}'
                   f'\n\t.align 2\ngTilesetPalettes_{camel}::\n{pal_lines}')
            open(gfx, 'a').write(add)
        elif tiles not in text:
            open(gfx, 'w').write(text.replace(plain if not stored else packed, tiles))
        mt = r.p('data/tilesets/metatiles.inc')
        text = open(mt).read()
        if f'gMetatiles_{camel}::' not in text:
            open(mt, 'a').write(f'\n\t.align 2\ngMetatiles_{camel}::\n\t.incbin "{d}/metatiles.bin"\n'
                                f'\n\t.align 1\ngMetatileAttributes_{camel}::\n\t.incbin "{d}/metatile_attributes.bin"\n')
        hd = r.p('data/tilesets/headers.inc')
        text = open(hd).read()
        packed = (f'gTileset_{camel}::\n\t.byte TRUE @ is compressed\n'
                  f'\t.byte TRUE @ is secondary tileset\n\t.2byte 0 @ padding\n')
        plain = (f'gTileset_{camel}::\n\t.byte FALSE @ is compressed\n'
                 f'\t.byte TRUE @ is secondary tileset\n'
                 f'\t.2byte gTilesetTilesEnd_{camel} - gTilesetTiles_{camel} @ size of the tile art\n')
        head = plain if stored else packed
        if f'gTileset_{camel}::' not in text:
            if not text.endswith('\n'):
                text += '\n'
            text += (f'\n\t.align 2\n{head}'
                     f'\t.4byte gTilesetTiles_{camel}\n\t.4byte gTilesetPalettes_{camel}\n'
                     f'\t.4byte gMetatiles_{camel}\n\t.4byte gMetatileAttributes_{camel}\n'
                     f'\t.4byte NULL @ animation callback\n\t.4byte NULL @ palette overrides\n')
            open(hd, 'w').write(text)
        elif head not in text:
            open(hd, 'w').write(text.replace(plain if not stored else packed, head))


# ---------------------------------------------------------------------------
# Crystal maps that replace an engine map of another name (the engine keeps
# that map's id and folder, so code, heal locations and fly points still work).
IN_PLACE = {
    'PlayersHouse1F': 'NewBarkTown_PlayersHouse_1F', 'PlayersHouse2F': 'NewBarkTown_PlayersHouse_2F',
    'ElmsHouse': 'NewBarkTown_ElmsHouse', 'PlayersNeighborsHouse': 'NewBarkTown_NeighborsHouse',
    'ElmsLab': 'NewBarkTown_ProfessorElmsLab',
    'CherrygroveGymSpeechHouse': 'CherrygroveCity_House1', 'GuideGentsHouse': 'CherrygroveCity_GuideGentsHouse',
    'CherrygroveEvolutionSpeechHouse': 'CherrygroveCity_House2',
    'KurtsHouse': 'AzaleaTown_KurtsHouse', 'CharcoalKiln': 'AzaleaTown_CharcoalKiln',
    'EarlsPokemonAcademy': 'VioletCity_EarlsAcademy', 'VioletNicknameSpeechHouse': 'VioletCity_House1',
    'VioletKylesHouse': 'VioletCity_House2',
    'GoldenrodNameRater': 'GoldenrodCity_NameRatersHouse', 'BillsFamilysHouse': 'GoldenrodCity_BillsFamilysHouse',
    'GoldenrodHappinessRater': 'GoldenrodCity_House1', 'GoldenrodPPSpeechHouse': 'GoldenrodCity_House2',
    'GoldenrodDeptStoreRoof': 'GoldenrodCity_DeptStore_Rooftop',
    'PokecomCenterAdminOfficeMobile': 'GoldenrodCity_PokecomCenterAdminRoom',
    'Route30BerryHouse': 'Route30_BerryMansHouse', 'MrPokemonsHouse': 'Route30_MrPokemonsHouse',
    'Route31VioletGate': 'Route31_Gatehouse', 'Route32RuinsOfAlphGate': 'Route32_Gatehouse',
    'Route34IlexForestGate': 'Route34_IlexNorthGatehouse', 'IlexForestAzaleaGate': 'Route34_IlexEastGatehouse',
    'DayCare': 'Route34_DayCare', 'Route35GoldenrodGate': 'Route35_GoldenrodGatehouse',
    'Route35NationalParkGate': 'Route35_NationalParkGatehouse',
    'Route36RuinsOfAlphGate': 'Route36_RuinsOfAlphGatehouse', 'Route36NationalParkGate': 'Route36_NationalParkGatehouse',
    'DarkCaveVioletEntrance': 'DarkCave_South', 'DarkCaveBlackthornEntrance': 'DarkCave_B1F',
    'NationalParkBugContest': 'NationalPark_BugCatchingContest',
}
# Engine maps that only share a name with a Crystal map; never replaced.
KEEP_ENGINE = {'TradeCenter', 'Colosseum', 'UnionRoom', 'Pokecenter2F'}


class MapConverter:
    def __init__(self, crystal, repo, targets):
        self.c = crystal
        self.repo = repo
        self.tilesets = TilesetBuilder(crystal, repo)
        self.targets = set(targets)
        self.std_labels = crystal_std_labels(crystal)
        self.src = st.Source(crystal.root)

    # Map id for a Crystal map constant, whether converted now, before, or
    # already present in the engine under another name.
    def map_id(self, const):
        info = self.c.by_const.get(const)
        if info is None:
            return None, None
        if info.label in self.targets:
            return self.dest_id(info.label), info.label
        if info.label in self.repo.map_ids:
            return self.repo.map_ids[info.label], info.label
        n = norm(info.label)
        for name, mid in self.repo.map_ids.items():
            if norm(name) == n:
                return mid, name
        return None, info.label

    def dest(self, label):
        """Engine folder a Crystal map is written to."""
        if label in KEEP_ENGINE:
            return label
        if label in IN_PLACE and IN_PLACE[label] in self.repo.map_ids:
            return IN_PLACE[label]
        n = norm(label)
        for name in self.repo.map_ids:
            if norm(name) == n and name not in KEEP_ENGINE:
                return name
        return label

    def dest_id(self, label):
        d = self.dest(label)
        return self.repo.map_ids.get(d) or 'MAP_' + self.c.maps[label].const

    def _layout_users(self, layout):
        if not hasattr(self, '_lu'):
            self._lu = {}
            for name in os.listdir(self.repo.p('data/maps')):
                f = self.repo.p('data/maps', name, 'map.json')
                if os.path.exists(f):
                    lid = json.load(open(f)).get('layout')
                    self._lu[lid] = self._lu.get(lid, 0) + 1
        return self._lu.get(layout, 0)

    def _keep_legacy(self, dest, mdir, rep):
        """Keep a replaced engine map's own scripts as legacy_scripts.inc: engine
        code and shared scripts (Day-Care, Bug Contest, PCs, ...) still call them."""
        lp = os.path.join(mdir, 'legacy_scripts.inc')
        if os.path.exists(lp):
            return True
        sp = os.path.join(mdir, 'scripts.inc')
        pp = os.path.join(mdir, 'scripts.pory')
        if not os.path.exists(sp) or (os.path.exists(pp) and 'by porting/crystal_port' in open(pp).read()[:200]):
            return False
        text = open(sp).read()
        text = re.sub(r'\b%s_MapScripts\b' % re.escape(dest), f'{dest}_LegacyMapScripts', text)
        text = re.sub(r'\b%s_MapScripts_' % re.escape(dest), f'{dest}_LegacyMapScripts_', text)
        open(lp, 'w').write('@ The engine\'s own scripts for this map before it was reconverted from\n'
                            '@ pokecrystal. Kept because engine code and shared scripts call them.\n\n' + text)
        rep.add('Legacy', 'the previous scripts are kept in legacy_scripts.inc for engine hooks; '
                'prune what nothing calls')
        return True

    def _dedupe_legacy(self, mdir):
        """Drop legacy blocks whose label the new scripts define again."""
        new = open(os.path.join(mdir, 'scripts.pory')).read()
        names = set(re.findall(r'^(\w+)::?', new, re.M)) | set(re.findall(r'^(?:script|text|movement|mart)\s+(\w+)', new, re.M))
        lp = os.path.join(mdir, 'legacy_scripts.inc')
        out, skip = [], False
        for line in open(lp).read().split('\n'):
            m = re.match(r'^(\w+)::?', line)
            if m:
                skip = m.group(1) in names
            if not skip:
                out.append(line)
        open(lp, 'w').write('\n'.join(out))

    def _is_converted(self, name):
        f = self.repo.p('data/maps', name, 'scripts.pory')
        return os.path.exists(f) and 'by porting/crystal_port' in open(f).read()[:200]

    def convert(self, label):
        c, r = self.c, self.repo
        info = c.maps[label]
        rep = Report(label)
        dest = self.dest(label)
        old = {}
        if os.path.exists(r.p('data/maps', dest, 'map.json')):
            old = json.load(open(r.p('data/maps', dest, 'map.json')))
        ts = self.tilesets.get(info)
        blocks = c.blocks(info)
        W, H = info.width * 2, info.height * 2

        def entry(block, qi):
            mid, cname = ts['block_quads'][block][qi]
            _, solid, elev = collision(cname)
            return (NUM_METATILES_IN_PRIMARY + mid) | ((1 if solid else 0) << 10) | (elev << 12)

        grid = [[0] * W for _ in range(H)]
        for by in range(info.height):
            for bx in range(info.width):
                b = blocks[by * info.width + bx]
                if b >= len(ts['block_quads']):
                    rep.add('Layout', f'block {b:#x} at ({bx},{by}) is outside the tileset')
                    b = 0
                for qi, (dx, dy) in enumerate(((0, 0), (1, 0), (0, 1), (1, 1))):
                    grid[by * 2 + dy][bx * 2 + dx] = entry(b, qi)
                    cname = ts['block_quads'][b][qi][1]
                    if cname == 'CUT_TREE':
                        rep.add('Field moves', f'{cname} square at ({bx * 2 + dx},{by * 2 + dy}) is solid until '
                                'Cut is wired up')

        # grid holds Crystal quadrant ids here, not a built map's metatile ids
        quads = checked(square_ids(ts, [[e & 0x3FF for e in row] for row in grid]), label)
        grid = [[(e & ~0x3FF) | n for e, n in zip(row, nrow)] for row, nrow in zip(grid, quads)]

        layout_dir = r.p('data/layouts', dest)
        os.makedirs(layout_dir, exist_ok=True)
        with open(os.path.join(layout_dir, 'map.bin'), 'wb') as f:
            for row in grid:
                f.write(struct.pack('<%dH' % W, *row))
        with open(os.path.join(layout_dir, 'border.bin'), 'wb') as f:
            bq = [entry(info.border_block, qi) for qi in range(4)]
            bn = checked(square_ids(ts, [[e & 0x3FF for e in bq]]), label)[0]
            f.write(struct.pack('<4H', *((e & ~0x3FF) | n for e, n in zip(bq, bn))))

        layout_id = 'LAYOUT_' + info.const
        if old.get('layout') and self._layout_users(old['layout']) <= 1:
            layout_id = old['layout']  # this map's own layout: replace it
        elif old.get('layout'):
            rep.add('Layout', f'{old["layout"]} is shared with other maps, so this map gets {layout_id}')
        lname = dest + '_Layout'
        if any(l and l.get('name') == lname and l.get('id') != layout_id for l in r.layouts['layouts']):
            lname = dest + '_CrystalLayout'
        entry_json = OrderedDict([
            ('id', layout_id), ('name', lname), ('width', W), ('height', H),
            ('border_width', 2), ('border_height', 2),
            ('primary_tileset', 'gTileset_General'), ('secondary_tileset', ts['label']),
            ('border_filepath', f'data/layouts/{dest}/border.bin'),
            ('blockdata_filepath', f'data/layouts/{dest}/map.bin')])
        lays = r.layouts['layouts']
        for i, l in enumerate(lays):
            if l and l.get('id') == layout_id:
                lays[i] = entry_json
                break
        else:
            lays.append(entry_json)

        ev = c.events(label)
        labels = c.labels(label)
        mj = OrderedDict()
        mj['id'] = old.get('id') or 'MAP_' + info.const
        mj['name'] = dest
        mj['layout'] = layout_id
        song = MUSIC.get(info.music)
        if old.get('music') in r.songs:
            song = old['music']  # keep music chosen by hand (e.g. the Crystal song arrangements)
        if not song:
            guess = 'MUS_' + info.music[len('MUSIC_'):].replace('_CITY', '').replace('_TOWN', '').replace('_', '')
            song = guess if guess in r.songs else MUSIC_FALLBACK.get(info.environment, 'MUS_VIOLET')
            if song != guess:
                rep.add('Music', f'{info.music} has no GBA arrangement yet; using {song}')
        mj['music'] = song
        sec = 'MAPSEC_' + info.landmark[len('LANDMARK_'):]
        if sec not in r.mapsecs:
            rep.add('Map header', f'{info.landmark} has no region map section; using MAPSEC_NONE')
            sec = 'MAPSEC_NONE'
        mj['region_map_section'] = sec
        # Crystal's dark maps (PALETTE_DARK: Dark Cave, Whirl Islands, Rock Tunnel,
        # Silver Cave's first room) stay dark until Flash is used.
        mj['requires_flash'] = c.header[label].get('palette') == 'PALETTE_DARK'
        outdoor = info.environment in ('TOWN', 'ROUTE')
        mj['weather'] = 'WEATHER_SUNNY' if outdoor else 'WEATHER_NONE'
        mj['map_type'] = MAP_TYPES.get(info.environment, 'MAP_TYPE_INDOOR')
        mj['allow_cycling'] = info.environment not in ('INDOOR', 'GATE')
        mj['allow_escaping'] = info.environment in ('CAVE', 'DUNGEON')
        mj['allow_running'] = False
        mj['show_map_name'] = outdoor or info.environment in ('CAVE', 'DUNGEON')
        mj['floor_number'] = 0
        mj['phone_service'] = c.header[label].get('phone', 'FALSE') != 'TRUE'
        mj['battle_scene'] = 'MAP_BATTLE_SCENE_NORMAL'

        conns = []
        for cn in info.connections:
            mid, name = self.map_id(cn.const)
            if mid is None:
                rep.add('Connections', f'{cn.direction} to {cn.label}: map not converted yet, connection left out')
                continue
            if name not in self.targets and not self._is_converted(name):
                rep.add('Connections', f'{cn.direction} to {name}: that map still uses the older enlarged layout, '
                        f'so the seam will not line up until it is reconverted')
            conns.append(OrderedDict([('direction', DIRECTIONS[cn.direction]), ('offset', cn.offset * 2), ('map', mid)]))
        mj['connections'] = conns or None

        scripts = ScriptWriter(c, r, label, labels, rep, self.std_labels)
        scripts.dest = dest
        scripts.setup(self.src, info, ev, ts, self.map_id)
        scripts.add_transition(BRIDGES.get(label, {}).get('transition'))
        scripts.frame_table[:0] = BRIDGES.get(label, {}).get('frames', [])

        objs = []
        n_rocks = 0
        for i, o in enumerate(ev.objects, 1):
            sprite = o['sprite'][len('SPRITE_'):]
            gfx = (OBJECT_SPRITES.get((label, o['script'])) or OBJECT_SPRITES.get((label, i))
                   or ('VAR_' + st.VAR_SPRITES['SPRITE_' + sprite][-1] if 'SPRITE_' + sprite in st.VAR_SPRITES else None)
                   or SPRITES.get(sprite))
            if not gfx:
                gfx = STAND_INS.get(sprite, 'MAN_1')
                rep.add('Sprites', f'object {i} ({o["script"]}): SPRITE_{sprite} has no GBA sprite; stand-in OBJ_EVENT_GFX_{gfx}')
            gfx = 'OBJ_EVENT_GFX_' + gfx
            if gfx not in r.gfx:
                rep.add('Sprites', f'object {i}: {gfx} is not defined; using OBJ_EVENT_GFX_MAN_1')
                gfx = 'OBJ_EVENT_GFX_MAN_1'
            move = MOVEMENT.get(o['move'], 'MOVEMENT_TYPE_FACE_DOWN')
            if o['move'] not in MOVEMENT:
                rep.add('Movement', f'object {i}: {o["move"]} mapped to FACE_DOWN')
            if o['h1'] != '-1' or o['h2'] != '-1':
                rep.add('Time of day', f'object {i} ({o["script"]}) only appears at hours/period {o["h1"]},{o["h2"]}; shown all day for now')
            trainer_type = 'TRAINER_TYPE_NONE'
            sight = 0
            script_label = scripts.object_script(o, i)
            if o['type'] == 'OBJECTTYPE_TRAINER' and scripts.is_real_trainer(o['script']):
                trainer_type = 'TRAINER_TYPE_NORMAL'
                sight = o['sight']
            flag = scripts.flag(o['flag'], f'object {i}')
            if gfx == 'OBJ_EVENT_GFX_BREAKABLE_ROCK' and flag == '0':
                # Crystal's smashed rock stays gone until the map is loaded again.
                # Here an object with no flag comes back on the player's next step,
                # so each rock takes a flag that is cleared on every map load
                # (FLAG_TEMP_11 up, as Emerald's own rocks; Crystal's scripts use 1-8).
                n_rocks += 1
                assert n_rocks <= 15, f'{label}: more Rock Smash rocks than temporary flags'
                flag = 'FLAG_TEMP_%X' % (0x10 + n_rocks)
            bridge = BRIDGES.get(label, {}).get('objects', {}).get(o['script'])
            if bridge:
                script_label = bridge[0]
                gfx = bridge[1] or gfx
                flag = bridge[2] or flag
                move = bridge[3] or move
            objs.append(OrderedDict([
                ('type', 'original'), ('graphics_id', gfx), ('in_connection', False),
                ('x', o['x']), ('y', o['y']), ('elevation', 3), ('movement_type', move),
                ('movement_range_x', o['rx']), ('movement_range_y', o['ry']),
                ('trainer_type', trainer_type), ('trainer_sight_or_berry_tree_id', str(sight)),
                ('script', script_label), ('flag', flag)]))
        mj['object_events'] = objs

        warps = []
        for i, w in enumerate(ev.warps):
            if w['idx'] == -1:  # Crystal: back to the map the player came from
                warps.append(OrderedDict([('x', w['x']), ('y', w['y']), ('elevation', 0),
                                          ('dest_map', 'MAP_NONE'), ('dest_warp_id', 127)]))
                continue
            mid, name = self.map_id(w['dest'])
            if mid is None:
                rep.add('Warps', f'warp {i} at ({w["x"]},{w["y"]}) to {w["dest"]}: map not converted yet, '
                        f'loops back to this door for now')
                warps.append(OrderedDict([('x', w['x']), ('y', w['y']), ('elevation', 0),
                                          ('dest_map', mj['id']), ('dest_warp_id', i)]))
                continue
            elif name not in self.targets and not self._is_converted(name):
                rep.add('Warps', f'warp {i} at ({w["x"]},{w["y"]}) to {name}: check the warp number, that map was laid out separately')
            warps.append(OrderedDict([('x', w['x']), ('y', w['y']), ('elevation', 0),
                                      ('dest_map', mid), ('dest_warp_id', w['idx'] - 1)]))
        mj['warp_events'] = warps

        coords = []
        for i, ce in enumerate(ev.coords):
            var = scripts.scene_var
            script = scripts.coord_script(ce['script'])
            if not var or not script:
                rep.add('Scenes', f'coord event {i} at ({ce["x"]},{ce["y"]}) runs {ce["script"]} in {ce["scene"]}: '
                        f'left out ({"no scene variable" if not var else "script not found"})')
                continue
            coords.append(OrderedDict([('type', 'trigger'), ('x', ce['x']), ('y', ce['y']), ('elevation', 0),
                                       ('var', var), ('var_value', ce['scene']), ('script', script)]))
        mj['coord_events'] = coords

        bgs = []
        for i, b in enumerate(ev.bgs):
            if b['kind'] == 'BGEVENT_ITEM':
                item, flag = scripts.hidden_item(b['script'])
                if item:
                    bgs.append(OrderedDict([('type', 'hidden_item'), ('x', b['x']), ('y', b['y']), ('elevation', 3),
                                            ('item', item), ('flag', flag)]))
                    continue
            facing = {'BGEVENT_UP': 'BG_EVENT_PLAYER_FACING_NORTH', 'BGEVENT_DOWN': 'BG_EVENT_PLAYER_FACING_SOUTH',
                      'BGEVENT_LEFT': 'BG_EVENT_PLAYER_FACING_WEST', 'BGEVENT_RIGHT': 'BG_EVENT_PLAYER_FACING_EAST'
                      }.get(b['kind'], 'BG_EVENT_PLAYER_FACING_ANY')
            if b['kind'] in ('BGEVENT_IFSET', 'BGEVENT_IFNOTSET', 'BGEVENT_COPY'):
                rep.add('Signs', f'bg event {i} ({b["script"]}) is conditional ({b["kind"]}); ported as always active')
            bgs.append(OrderedDict([('type', 'sign'), ('x', b['x']), ('y', b['y']), ('elevation', 0),
                                    ('player_facing_dir', facing), ('script', scripts.sign_script(b['script']))]))
        mj['bg_events'] = bgs

        mdir = r.p('data/maps', dest)
        os.makedirs(mdir, exist_ok=True)
        with open(os.path.join(mdir, 'map.json'), 'w') as f:
            json.dump(mj, f, indent=2)
            f.write('\n')
        legacy = self._keep_legacy(dest, mdir, rep)
        scripts.write(os.path.join(mdir, 'scripts.pory'))
        if legacy:
            self._dedupe_legacy(mdir)
        es = r.p('data/event_scripts.s')
        inc = f'\t.include "data/maps/{dest}/scripts.inc"\n'
        text = open(es).read()
        if inc not in text:
            anchor = '\t.include "data/maps/GoldenrodCity_DeptStore_B1F/scripts.inc"\n'
            text = text.replace(anchor, anchor + inc, 1) if anchor in text else text + inc
        linc = f'\t.include "data/maps/{dest}/legacy_scripts.inc"\n'
        if os.path.exists(os.path.join(mdir, 'legacy_scripts.inc')) and linc not in text:
            text = text.replace(inc, inc + linc, 1)
        open(es, 'w').write(text)

        if PORT_GROUP not in r.groups:
            r.groups[PORT_GROUP] = []
            r.groups['group_order'].append(PORT_GROUP)
        for g, maps in r.groups.items():
            if g not in ('group_order', 'layouts_table_label') and dest in maps and g != PORT_GROUP:
                break
        else:
            if not any(dest in r.groups[g] for g in port_groups(r.groups)):
                r.groups[PORT_GROUP].append(dest)
            split_port_groups(r.groups)
        r.map_ids[dest] = mj['id']

        os.makedirs(r.p('porting/crystal_port/reports'), exist_ok=True)
        rep.write(r.p('porting/crystal_port/reports', label + '.md'))
        return dict(label=label, size=f'{W}x{H}', tileset=ts['name'], objects=len(objs), warps=len(warps),
                    signs=len(bgs), stubs=scripts.n_stubs, auto=scripts.n_auto,
                    todo=sum(len(v) for v in rep.items.values()))


def crystal_std_labels(c):
    out = {}
    cur = None
    for raw in open(c.path('data/text/std_text.asm')):
        m = re.match(r'^(\w+):', raw)
        if m:
            cur = m.group(1)
            out[cur] = []
        elif cur:
            out[cur].append(raw)
    return out


def item_const(repo, name):
    """Engine ITEM_ constant for a Crystal item name, or None."""
    name = name.strip()
    if name.startswith('TM_') or name.startswith('HM_'):
        move = re.sub(r'_M$', '', name[3:])  # TM_PSYCHIC_M: Crystal's _M keeps it apart from the PSYCHIC type
        for it in repo.items:
            if re.fullmatch(r'ITEM_%s\d\d_%s' % (name[:2], move), it):
                return it
        return None
    name = ITEM_ALIASES.get(name, name)
    it = 'ITEM_' + name
    if it in repo.items:
        return it
    flat = name.replace('_', '')
    for cand in sorted(repo.items):
        if cand[len('ITEM_'):].replace('_', '') == flat:
            return cand
    return None


class ScriptWriter:
    """Writes scripts.pory: simple scripts as Poryscript, the rest translated
    command by command (script_translate.py) into a raw assembly block."""

    CALLBACKS = {'MAPCALLBACK_OBJECTS': 'MAP_SCRIPT_ON_TRANSITION', 'MAPCALLBACK_NEWMAP': 'MAP_SCRIPT_ON_TRANSITION',
                 'MAPCALLBACK_SPRITES': 'MAP_SCRIPT_ON_TRANSITION', 'MAPCALLBACK_TILES': 'MAP_SCRIPT_ON_LOAD'}

    def __init__(self, c, repo, label, labels, rep, std_labels):
        self.c, self.r, self.map, self.labels, self.rep = c, repo, label, labels, rep
        self.std = std_labels
        self.out = OrderedDict()
        self.n_auto = 0
        self.n_stubs = 0
        self.mapscripts = OrderedDict()
        self.callback_full = {}
        self.frame_table = []
        self.scene_var = None

    def setup(self, src, info, ev, ts, map_id):
        consts = []
        in_objs = False
        for line in self.c.map_source(self.map).splitlines():
            line = line.split(';')[0].strip()
            if line == 'object_const_def':
                in_objs = True
            elif in_objs and line.startswith('const '):
                consts.append(line.split()[1])
            elif in_objs and line:
                break
        obj_flags = {str(i): self.flag(o['flag'], f'object {i}', quiet=True) for i, o in enumerate(ev.objects, 1)}

        def block_metatiles(b, qi):
            mid, cname = ts['block_quads'][b][qi]
            return NUM_METATILES_IN_PRIMARY + mid, collision(cname)[1]

        def item_name(n):
            return self.item(n)

        def flag_name(e):
            return self.flag(e, 'script')

        rel = f'maps/{self.map}.asm'
        self.tr = st.Translator(src, self.map, rel, objects=consts, obj_flags=obj_flags,
                                map_id=lambda const: map_id(const)[0], report=self.rep.add,
                                flag_name=flag_name, item_name=item_name, block_metatiles=block_metatiles,
                                trainer_ids=self.r.trainer_ids)
        scenes_src = open(self.c.path('data/maps/scenes.asm')).read()
        if re.search(r'scene_var\s+%s\s*,' % info.const, scenes_src):
            self.scene_var = f'VAR_SCENE_{info.const}'
            self.tr.map_scene_var = self.scene_var
        self._map_scripts(src)

    def _map_scripts(self, src):
        body = src.blocks.get(f'{self.map}_MapScripts', [])
        n_scene = 0
        for ins in body:
            cmd, args = st.parse(ins)
            if cmd == 'scene_script':
                idx = n_scene
                n_scene += 1
                full = src.resolve(args[0], args[0], f'maps/{self.map}.asm')
                b = src.blocks.get(full, [])
                if not b or b == ['end'] or b[0] == 'end':
                    continue
                if 'special CheckMysteryGift' in b:
                    # Shows the delivery guy after a link Mystery Gift (out of scope). The
                    # scene never changes the scene variable, which in Emerald's frame
                    # table would rerun it every frame and freeze the player.
                    self.rep.add('Scenes', f'scene script {args[0]} (link Mystery Gift delivery) left out')
                    continue
                if not self.scene_var:
                    self.rep.add('Scenes', f'scene script {args[0]} has no scene variable; left out')
                    continue
                name = self.tr.entry(args[0], 'scene')
                value = args[1] if len(args) > 1 else str(idx)
                if self._guarded_scene(full, name, value, b):
                    continue
                self.frame_table.append((value, name))
            elif cmd == 'callback' and args[0] == 'MAPCALLBACK_CMDQUEUE' and self._stone_table(src, args[1]):
                continue
            elif cmd == 'callback':
                kind = self.CALLBACKS.get(args[0])
                if not kind:
                    self.rep.add('Scripts', f'callback {args[0]} {args[1]} needs porting by hand')
                    continue
                name = self.tr.entry(args[1], 'callback')
                full_cb = src.resolve(args[1], args[1], f'maps/{self.map}.asm')
                if kind in self.mapscripts:
                    # two callbacks of one kind: chain them. The first one runs as a
                    # subroutine copy (its endcallback becomes return), since an `end`
                    # reached through `call` would stop the whole map script.
                    prev = self.mapscripts[kind]
                    prev_full = self.callback_full.get(kind)
                    chain = f'{self.map}_{kind}_Chain'
                    if prev_full:
                        sub = self.tr.want('script', prev_full, st.Ctx.SUB)
                        self.tr.run()
                        self.tr.out[chain] = [f'{chain}::', f'\tcall {sub}', f'\tgoto {name}']
                    else:
                        self.tr.out[chain] = [f'{chain}::', f'\tcall {prev}_Ret', f'\tgoto {name}']
                        self.tr.out[prev + '_Ret'] = [f'{prev}_Ret::', f'\tcall {prev}', '\treturn']
                    self.rep.add('Scripts', f'two {args[0]} callbacks; check the order of {prev} and {name}')
                    name = chain
                self.callback_full[kind] = None if kind in self.mapscripts else full_cb
                self.mapscripts[kind] = name

    SCENE_GUARD = 'VAR_TEMP_F'

    def _guarded_scene(self, full, name, value, body):
        """A scene script that only checks an event (`[special X] checkevent E; iftrue .L; end`,
        e.g. the Ruins of Alph chambers' CheckWallScene). Crystal runs it every frame without
        taking control; an Emerald frame script would lock the player every frame. Instead the
        map's ON_RESUME (after the map loads, and again after a menu, e.g. Flash from the party
        menu in the Aerodactyl chamber) sets SCENE_GUARD when the event is set, and the frame
        table runs the scene only then."""
        ins = [st.parse(i) for i in body]
        pre = []
        while ins and ins[0][0] == 'special' and st.SPECIALS.get(ins[0][1][0]):
            pre += ['\t' + line for line in st.SPECIALS[ins[0][1][0]]]
            ins = ins[1:]
        if len(ins) != 3 or ins[0][0] != 'checkevent' or ins[1][0] not in ('iftrue', 'iffalse') or ins[2][0] != 'end':
            return False
        flag = self.flag(ins[0][1][0], 'script')
        test = 'goto_if_set' if ins[1][0] == 'iftrue' else 'goto_if_unset'
        chk = f'{name}_Guard'
        self.tr.out[chk] = [f'{chk}::'] + pre + [
            f'\tcompare {self.scene_var}, {value}', f'\tgoto_if_ne {chk}_Done',
            f'\t{test} {flag}, {chk}_On', f'{chk}_Done:', '\treturn',
            f'{chk}_On:', f'\tsetvar {self.SCENE_GUARD}, 1', '\treturn']
        run = f'{name}_Guarded'
        self.tr.out[run] = [f'{run}::', f'\tsetvar {self.SCENE_GUARD}, 0', f'\tgoto {name}']
        self.frame_table.append((self.SCENE_GUARD, '1', run))
        kind = 'MAP_SCRIPT_ON_RESUME'
        hook = f'{self.map}_SceneGuardResume'
        lines = [f'{hook}::', f'\tcall {chk}']
        lines.append(f'\tgoto {self.mapscripts[kind]}' if kind in self.mapscripts else '\treturn')
        self.tr.out[hook] = lines
        self.mapscripts[kind] = hook
        return True

    def _stone_table(self, src, cb):
        """Crystal's CMDQUEUE_STONETABLE (boulders pushed onto a warp, e.g. Ice Path holes)
        becomes a MAP_SCRIPT_CRYSTAL_STONETABLE table that the boulder-push code checks."""
        rel = f'maps/{self.map}.asm'
        full = src.resolve(cb, cb, rel)
        queue = None
        for ins in src.blocks.get(full, []):
            c, a = st.parse(ins)
            if c == 'writecmdqueue':
                queue = src.resolve(a[0], full, rel)
        table = None
        for ins in src.blocks.get(queue, []) if queue else []:
            c, a = st.parse(ins)
            if c == 'cmdqueue' and a[0] == 'CMDQUEUE_STONETABLE':
                table = src.resolve(a[1], queue, rel)
        if not table or table not in src.blocks:
            return False
        name = f'{self.map}_StoneTable'
        lines = [f'{name}:']
        for ins in src.blocks[table]:
            c, a = st.parse(ins)
            if c != 'stonetable':
                continue
            obj = self.tr.obj(a[1])
            script = self.tr.entry(src.resolve(a[2], table, rel), 'scene')
            if obj is None or not script:
                self.rep.add('Scripts', f'stonetable {ins} could not be converted')
                continue
            lines += [f'\t.byte {int(a[0]) - 1}, {obj}, 0, 0', f'\t.4byte {script}']
        lines.append('\t.byte 0xFF')
        self.tr.out[name] = lines
        self.mapscripts['MAP_SCRIPT_CRYSTAL_STONETABLE'] = name
        return True

    def add_transition(self, engine_label):
        """Also run an engine ON_TRANSITION script (see BRIDGES)."""
        if not engine_label:
            return
        kind = 'MAP_SCRIPT_ON_TRANSITION'
        name = f'{self.map}_EngineTransition'
        lines = [f'{name}::', f'\tcall {engine_label}']
        if kind in self.mapscripts:
            lines.append(f'\tgoto {self.mapscripts[kind]}')
        else:
            lines.append('\tend')
        self.tr.out[name] = lines
        self.mapscripts[kind] = name

    def name(self, label):
        """Shared Crystal labels (e.g. ObjectEvent) get a per-map name."""
        return label if label in self.labels else f'{self.map}_{label}'

    def body(self, label):
        lines = []
        for raw in self.labels.get(label, []):
            s = raw.split(';')[0].strip()
            if s:
                lines.append(s)
        return lines

    def text(self, label):
        """A text label for Crystal text `label` (generated at build time), or None."""
        t = self.c.text_block(self.labels, label)
        kind = 'map'
        if t is None and label in self.std:
            t = self.c.text_block(self.std, label)
            kind = 'std'
        if t is None:
            return None
        if not st.EXTERNAL_TEXT:
            return self.pory_str(t)
        name = f'{self.map}_Text_{label.replace(".", "_")}' if kind == 'map' else f'Crystal_StdText_{label}'
        st.TEXT_REGISTRY[name] = (kind, self.map, label)
        return name

    @staticmethod
    def pory_str(t):
        # split at line breaks for readability, like the existing scripts
        parts = re.split(r'(?<=\\n|\\l|\\p)', t)
        return '"' + '"\n           "'.join(p for p in parts if p != '') + '"'

    def item(self, name):
        return item_const(self.r, name)

    def flag(self, event, where, quiet=False):
        if event in ('-1', '0', ''):
            return '0'
        cand = 'FLAG_' + event[len('EVENT_'):] if event.startswith('EVENT_') else event
        if cand in self.r.flags:
            return cand
        if not quiet:
            self.rep.add('Flags', f'{where}: {event} has no engine flag yet')
        return '0' if where.startswith('object') else cand

    def _simple(self, label, mode):
        """jumptext / jumptextfaceplayer / jumpstd sign / itemball -> pory, or None."""
        body = self.body(label)
        if not body:
            return None
        op = body[0].split(None, 1)
        cmd, arg = op[0], (op[1] if len(op) > 1 else '')
        if cmd in ('jumptextfaceplayer', 'jumptext'):
            t = self.text(arg.strip())
            if t is None:
                return None
            box = 'MSGBOX_NPC' if cmd == 'jumptextfaceplayer' else mode
            if box == 'MSGBOX_DEFAULT':
                return ['    lock', f'    msgbox({t})', '    release']
            return [f'    msgbox({t}, {box})']
        if cmd == 'jumpstd' and arg.strip() in STD_TEXT:
            t = self.text(STD_TEXT[arg.strip()])
            if t is None:
                return None
            return [f'    msgbox({t}, MSGBOX_SIGN)']
        if cmd == 'itemball':
            a = [x.strip() for x in arg.split(',')]
            it = self.item(a[0])
            if not it:
                return None
            qty = f', {a[1]}' if len(a) > 1 else ''
            return [f'    finditem({it}{qty})']
        return None

    def fruit_trees(self):
        """Crystal's FRUITTREE_* constants in order (tree n is index n - 1)."""
        if not hasattr(ScriptWriter, '_fruit'):
            src = open(self.c.path('constants/script_constants.asm')).read()
            ScriptWriter._fruit = re.findall(r'const (FRUITTREE_\w+)', src)
        return ScriptWriter._fruit

    def _emit(self, label, lines):
        self.out[label] = [f'script {self.name(label)} {{'] + lines + ['}']
        self.n_auto += 1
        return self.name(label)

    def _translated(self, label, kind):
        before = self.tr.todo
        name = self.tr.entry(label, kind)
        if name is None:
            self.rep.add('Scripts', f'{label}: not found in the Crystal source')
            return None
        if self.tr.todo > before:
            self.n_stubs += 1
        else:
            self.n_auto += 1
        return name

    def object_script(self, o, i):
        label = o['script']
        if label.endswith('_MapEvents'):
            # Crystal points this object at its map's event data, so talking to it does nothing.
            self.rep.add('Scripts', f'object {i}: script is {label} (map data); left without a script')
            return '0x0'
        if label in self.out:
            return self.name(label)
        lines = self._simple(label, 'MSGBOX_DEFAULT')
        if lines:
            return self._emit(label, lines)
        body = self.body(label)
        if body and body[0].startswith('fruittree'):
            tree = body[0].split(None, 1)[1].strip()
            if tree not in self.fruit_trees():
                self.rep.add('Fruit trees', f'object {i}: {body[0]}: unknown fruit tree')
                return '0x0'
            # Crystal_EventScript_FruitTree (data/scripts/crystal_fruit_trees.inc) gives the
            # tree's fruit once a day; the fruit table is Crystal's (src/fruit_tree.c).
            return self._emit(label, [f'    setvar(VAR_0x8004, {self.fruit_trees().index(tree) + 1})',
                                      '    goto(Crystal_EventScript_FruitTree)'])
        return self._translated(label, 'object') or '0x0'

    def sign_script(self, label):
        if label in self.out:
            return self.name(label)
        lines = self._simple(label, 'MSGBOX_SIGN')
        if lines:
            return self._emit(label, lines)
        return self._translated(label, 'sign') or '0x0'

    def is_real_trainer(self, label):
        full = self.tr.src.resolve(label, label, f'maps/{self.map}.asm')
        return self.tr.is_real_trainer(full)

    def coord_script(self, label):
        return self._translated(label, 'coord')

    def hidden_item(self, label):
        body = self.body(label)
        if body and body[0].startswith('hiddenitem'):
            a = [x.strip() for x in body[0].split(None, 1)[1].split(',')]
            it = self.item(a[0])
            if it:
                ev = a[1]
                cand = 'FLAG_HIDDEN_ITEM_' + self.c.maps[self.map].const + '_' + a[0]
                flag = cand if cand in self.r.flags else self.flag(ev, f'hidden item {label}')
                if flag == '0' or flag not in self.r.flags:
                    return None, None  # Emerald needs a real flag for hidden items
                return it, flag
        self.rep.add('Hidden items', f'{label}: needs a hidden-item flag before it can be placed')
        return None, None

    def write(self, path):
        out = [f'// Converted from pret/pokecrystal maps/{self.map}.asm by porting/crystal_port.',
               '// The raw block is translated command by command; "@ TODO" lines keep the',
               '// Crystal commands that have no equivalent yet.', '']
        ms = [f'mapscripts {getattr(self, "dest", self.map)}_MapScripts {{']
        for kind, name in self.mapscripts.items():
            ms.append(f'    {kind}: {name}')
        if self.frame_table:
            ms.append('    MAP_SCRIPT_ON_FRAME_TABLE [')
            for entry in self.frame_table:
                var, value, name = entry if len(entry) == 3 else (self.scene_var, *entry)
                ms.append(f'        {var}, {value}: {name}')
            ms.append('    ]')
        ms.append('}')
        out += ms + ['']
        for lines in self.out.values():
            out += lines + ['']
        raw = self.tr.lines()
        if raw:
            out += ['raw `'] + raw + ['`', '']
        open(path, 'w').write('\n'.join(out))


def update_heal_locations(c, conv, targets):
    """Fly/respawn points of converted towns come from Crystal's spawn points."""
    spawns = re.findall(r'spawn\s+(\w+),\s*(-?\d+),\s*(-?\d+)', open(c.path('data/maps/spawn_points.asm')).read())
    path = conv.repo.p('src/data/heal_locations.h')
    text = open(path).read()
    for const, x, y in spawns:
        info = c.by_const.get(const)
        if not info or info.label not in targets:
            continue
        mid = conv.dest_id(info.label)[len('MAP_'):]
        text = re.sub(r'(\{MAP_GROUP\(%s\), MAP_NUM\(%s\), )-?\d+, -?\d+\}' % (mid, mid),
                      r'\g<1>%s, %s}' % (x, y), text)
    open(path, 'w').write(text)


# Objects whose Crystal script is replaced by the engine's own working script, because the
# engine already implements the feature (Day-Care) in C. Crystal map label ->
#   'objects': Crystal script label -> (engine script, graphics or None, flag or None, movement or None)
#   'transition': engine ON_TRANSITION script to run as well (from legacy_scripts.inc)
BRIDGES = {
    'Route34': {
        'objects': {
            'DayCareManScript_Outside': ('Route34_DayCare_EventScript_DaycareManOutside', None,
                                         'FLAG_HIDE_ROUTE_34_DAYCARE_MAN_OUTSIDE', None),
            'DayCareMon1Script': ('Route34_EventScript_CrystalDaycareMon1', 'OBJ_EVENT_GFX_VAR_E',
                                  'FLAG_HIDE_CRYSTAL_DAYCARE_MON_1', 'MOVEMENT_TYPE_WANDER_AROUND'),
            'DayCareMon2Script': ('Route34_EventScript_CrystalDaycareMon2', 'OBJ_EVENT_GFX_VAR_F',
                                  'FLAG_HIDE_CRYSTAL_DAYCARE_MON_2', 'MOVEMENT_TYPE_WANDER_AROUND'),
        },
        'transition': 'Route34_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION',
    },
    # Bug-Catching Contest: the engine's contest ends by warping here with
    # VAR_BUG_CATCHING_CONTEST_STATE 2; Crystal's results ceremony then runs.
    'Route36NationalParkGate': {
        'frames': [('VAR_BUG_CATCHING_CONTEST_STATE', '2', 'Crystal_EventScript_BugContestAfterWarp')],
        'transition': 'Crystal_EventScript_BugContestGateTransition',
    },
    'DayCare': {
        'objects': {
            'DayCareManScript_Inside': ('Route34_DayCare_EventScript_DaycareManInside', None,
                                        'FLAG_HIDE_ROUTE_34_DAYCARE_MAN_INSIDE', None),
            'DayCareLadyScript': ('Route34_DayCare_EventScript_DaycareWoman', None, '0', None),
        },
        'transition': 'Route34_DayCare_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION',
    },
}


def _sprite_gfx(const):
    name = const[len('SPRITE_'):]
    g = SPRITES.get(name) or STAND_INS.get(name)
    return 'OBJ_EVENT_GFX_' + g if g else None


st.SPRITE_GFX = _sprite_gfx

TEXT_REGISTRY_PATH = 'porting/crystal_port/text_labels.tsv'


def write_text_registry(repo):
    """Record which Crystal text each text label stands for (labels only, no text).
    build_text.py turns this into data/text/crystal_text.inc at build time."""
    path = repo.p(TEXT_REGISTRY_PATH)
    entries = OrderedDict()
    if os.path.exists(path):
        for line in open(path):
            if line.strip() and not line.startswith('#'):
                name, kind, a, b = (line.rstrip('\n').split('\t') + ['', '', ''])[:4]
                entries[name] = (kind, a, b)
    entries.update(st.TEXT_REGISTRY)
    with open(path, 'w') as f:
        f.write('# label\tkind\tsource\tlabel: Crystal text generated by build_text.py at build time\n')
        for name in sorted(entries):
            f.write('\t'.join((name,) + tuple(entries[name])) + '\n')


def write_menus(repo):
    """Crystal's static menus (loadmenu/verticalmenu) become multichoice lists. Only labels
    are written here; build_text.py generates the item strings at build time."""
    cpath, dpath, epath = (repo.p('include/constants/crystal_menus.h'), repo.p('src/data/crystal_menus.h'),
                           repo.p('src/data/crystal_menu_entries.h'))
    menus = OrderedDict()
    if os.path.exists(cpath):
        for name, header, n in re.findall(r'#define (MULTI_CRYSTAL_\w+) \(MULTI_CRYSTAL_BASE \+ \d+\) // (\S+) (\d+)',
                                         open(cpath).read()):
            menus[name] = (header, int(n))
    menus.update(st.MENUS)
    base = 1 + max(int(v) for v in re.findall(r'#define MULTI_\w+\s+(\d+)\s*$',
                                              open(repo.p('include/constants/script_menu.h')).read(), re.M))
    with open(cpath, 'w') as f:
        f.write('#ifndef GUARD_CONSTANTS_CRYSTAL_MENUS_H\n#define GUARD_CONSTANTS_CRYSTAL_MENUS_H\n\n'
                '// Generated by porting/crystal_port/convert_maps.py: Crystal static menus as multichoice lists.\n'
                f'#define MULTI_CRYSTAL_BASE {base}\n')
        for i, (name, (header, n)) in enumerate(menus.items()):
            f.write(f'#define {name} (MULTI_CRYSTAL_BASE + {i}) // {header} {n}\n')
        f.write('\n#endif // GUARD_CONSTANTS_CRYSTAL_MENUS_H\n')
    with open(dpath, 'w') as d, open(epath, 'w') as e:
        d.write('// Generated by porting/crystal_port/convert_maps.py. The item strings come from\n'
                '// data/text/crystal_text.inc, which build_text.py writes at build time.\n')
        e.write('// Generated by porting/crystal_port/convert_maps.py (entries of sMultichoiceLists).\n')
        for name, (header, n) in menus.items():
            base_name = name[len('MULTI_CRYSTAL_'):]
            labels = [f'gCrystalMenu_{base_name}_{i}' for i in range(n)]
            for l in labels:
                d.write(f'extern const u8 {l}[];\n')
            d.write(f'static const struct MenuAction sCrystalMenu_{base_name}[] =\n{{\n')
            for l in labels:
                d.write(f'    {{{l}}},\n')
            d.write('};\n')
            e.write(f'    [{name}] = MULTICHOICE(sCrystalMenu_{base_name}),\n')


def update_exact_layouts(c, repo, maps):
    """Record every converted map in include/crystal_exact_layouts.h, so engine code that
    patched the old CrystalDust layouts (headbutt tree relocations etc.) can skip them."""
    path = repo.p('include/crystal_exact_layouts.h')
    consts = set()
    if os.path.exists(path):
        consts = set(re.findall(r'#define CRYSTAL_EXACT_LAYOUT_(\w+)', open(path).read()))
    consts |= {c.maps[m].const for m in maps}
    with open(path, 'w') as f:
        f.write('#ifndef GUARD_CRYSTAL_EXACT_LAYOUTS_H\n#define GUARD_CRYSTAL_EXACT_LAYOUTS_H\n\n'
                '// Generated by porting/crystal_port/convert_maps.py: maps that use Crystal\'s exact layout.\n')
        for k in sorted(consts):
            f.write(f'#define CRYSTAL_EXACT_LAYOUT_{k}\n')
        f.write('\n#endif // GUARD_CRYSTAL_EXACT_LAYOUTS_H\n')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--crystal', required=True, help='path to a pret/pokecrystal checkout')
    ap.add_argument('--repo', default='.', help='engine repository root')
    ap.add_argument('maps', nargs='+', help='Crystal map labels, e.g. EcruteakCity')
    a = ap.parse_args()
    c = Crystal(a.crystal)
    for m in a.maps:
        if m not in c.maps:
            raise SystemExit(f'unknown Crystal map {m}')
    repo = Repo(a.repo)
    conv = MapConverter(c, repo, a.maps)
    results = [conv.convert(m) for m in a.maps]
    update_heal_locations(c, conv, set(a.maps))
    update_exact_layouts(c, repo, a.maps)
    issues = st.write_std(conv.src, repo.p('data/scripts/crystal_std_scripts.inc'),
                          map_id=lambda const: conv.map_id(const)[0], trainer_ids=repo.trainer_ids,
                          item_name=lambda n: item_const(repo, n))
    es = repo.p('data/event_scripts.s')
    text = open(es).read()
    for inc in ('crystal_script_support.inc', 'crystal_std_scripts.inc'):
        line = f'\t.include "data/scripts/{inc}"\n'
        if line not in text:
            anchor = '\t.include "data/scripts/crystal_init_events.inc"\n'
            text = text.replace(anchor, anchor + line, 1)
    open(es, 'w').write(text)
    write_text_registry(repo)
    write_menus(repo)
    repo.save()
    for res in results:
        print('{label}: {size} metatiles, tileset {tileset}, {objects} objects, {warps} warps, '
              '{signs} signs/items; {auto} scripts converted, {stubs} stubs; {todo} report items'.format(**res))


if __name__ == '__main__':
    main()
