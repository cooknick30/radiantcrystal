#!/usr/bin/env python3
"""Pokémon Centers on FireRed's own floor plan.

Crystal's Center is a 10x8 room and FireRed's a 15x10 one with two-square
walls, slanted side walls, an escalator and a three-square door mat. Drawing
FireRed's pieces into Crystal's room never looked like FireRed, so the 21
Centers that share Crystal's room use FireRed's PokemonCenter_1F layout
square for square (as frlg_floors.py does for the Celadon Mansion).

The tileset (data/tilesets/secondary/frlg_pokemon_center) keeps FireRed's
metatile numbers, 0x280 up: the engine's escalator animation
(src/fldeff_escalator.c) swaps metatiles by number, and FireRed's numbers are
the ones Emerald's code already names. FireRed metatiles the layouts and the
escalator do not show are left black, so the art packs into six palettes
without merging colours. The few squares FireRed takes from its primary
tileset (the PC, the black void, the door frame) follow from 0x380.

Crystal's people, warps and triggers move with the room, once (a layout that
already has FireRed's width is left alone): place() below says where each of
Crystal's squares went. Warp numbers stay Crystal's. Only the middle square
of FireRed's mat leaves the building, as in FireRed.

The floor upstairs (the one Pokecenter2F map every Center's escalator leads
to) is FireRed's PokemonCenter_2F: upstairs() below puts Crystal's three
attendants behind FireRed's counter. Its scripts are edited by hand
(data/maps/Pokecenter2F/scripts.pory). It has a tileset of its own
(frlg_pokemon_center_2f, same numbers): the two floors' colours together do
not fit six palettes.

The Indigo Plateau's Center is FireRed's IndigoPlateau_PokemonCenter_1F, on
the downstairs tileset: indigo() below. Crystal's corridor to the Elite Four
is FireRed's door between the two statues, and the rival's ambush on the way
to it (data/maps/IndigoPlateauPokecenter1F/scripts.pory) is redrawn by hand.

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/frlg_pokecenter.py --firered ../pokefirered
    rm -f build/*/data/maps.o build/*/data/tilesets.o && make
"""
import argparse
import json
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gba  # noqa: E402
import frlg_floors as ff  # noqa: E402

TILESET = 'frlg_pokemon_center'
CAMEL = 'FrlgPokemonCenter'
TILESET_2F = 'frlg_pokemon_center_2f'
CAMEL_2F = 'FrlgPokemonCenter2F'
FR_SECONDARY = 'pokemon_center'
FR_LAYOUT = 'PokemonCenter_1F'
FR_LAYOUT_2F = 'PokemonCenter_2F'
FR_LAYOUT_INDIGO = 'IndigoPlateau_PokemonCenter_1F'
NPM = ff.NPM
FR_SECONDARY_METATILES = 255        # FireRed's numbers 0x280..0x37E stay as they are
EXTRA = NPM + 0x100                 # FireRed primary metatiles the layouts use: from 0x380

# the 21 maps on Crystal's standard Center room (map folder = layout folder)
MAPS = [
    'AzaleaTown_PokemonCenter_1F', 'BlackthornPokecenter1F', 'CeladonPokecenter1F',
    'CeruleanPokecenter1F', 'CherrygroveCity_PokemonCenter_1F', 'CianwoodPokecenter1F',
    'CinnabarPokecenter1F', 'EcruteakPokecenter1F', 'FuchsiaPokecenter1F',
    'GoldenrodCity_PokemonCenter_1F', 'LavenderPokecenter1F', 'MahoganyPokecenter1F',
    'OlivinePokecenter1F', 'PewterPokecenter1F', 'Route10Pokecenter1F',
    'Route32_PokemonCenter_1F', 'SaffronPokecenter1F', 'SilverCavePokecenter1F',
    'VermilionPokecenter1F', 'VioletCity_PokemonCenter_1F', 'ViridianPokecenter1F',
]

# the escalator's animation frames (src/fldeff_escalator.c): not in any
# layout, set by number while the player rides
ESCALATOR = [0x2D0, 0x30A, 0x308, 0x2D1, 0x30B, 0x309, 0x2D8, 0x312, 0x310, 0x2D9, 0x313, 0x311,
             0x2E3, 0x316, 0x314, 0x2E4, 0x317, 0x315, 0x2EB, 0x31E, 0x31C]

# FireRed behaviours -> this game's (same names unless said)
BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL', 'MB_COUNTER': 'MB_COUNTER', 'MB_PC': 'MB_PC',
    'MB_UP_ESCALATOR': 'MB_UP_ESCALATOR', 'MB_DOWN_ESCALATOR': 'MB_DOWN_ESCALATOR',
    'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP',
    'MB_BOOKSHELF': 'MB_POKEMON_CENTER_BOOKSHELF',      # the magazine rack by the plant
    'MB_REGION_MAP': 'MB_REGION_MAP',                   # the map on the wall
    # upstairs
    'MB_IMPASSABLE_EAST': 'MB_IMPASSABLE_EAST',         # the bench against the right wall
    # the link rooms' doors: no door animation (the engine's is drawn for its
    # own Center tileset's palettes), and nobody gets to them, see upstairs()
    'MB_WARP_DOOR': 'MB_NON_ANIMATED_DOOR',
    # FireRed's wireless monitor and battle record machines open engine
    # screens that talk to link hardware: plain furniture here
    'MB_CABLE_CLUB_WIRELESS_MONITOR': 'MB_NORMAL', 'MB_BATTLE_RECORDS': 'MB_NORMAL',
    # the Indigo Plateau: the door to the Elite Four (no door of its own to
    # animate), and the two statues, which say nothing in Crystal
    'MB_CAVE_DOOR': 'MB_NON_ANIMATED_DOOR',
    'MB_INDIGO_PLATEAU_SIGN_1': 'MB_NORMAL', 'MB_INDIGO_PLATEAU_SIGN_2': 'MB_NORMAL',
}


# ---- where Crystal's squares went -------------------------------------------
# Crystal: nurse (3,1), counter along row 2 from the left wall to x=5, the
# healing spot (3,3), exit mat (3,7) (4,7), stairs (0,7), PC (9,1), two tables
# at (7..8,5) and (7..8,7).
# FireRed: nurse (7,2), counter x=4..10 on rows 2-3, healing spot (7,4), exit
# mat (6..8,8), escalator (0..1,5..7) stepped onto at (1,6), PC (11,1), one
# table (11..12,6..7) with cushions above it (11,5) (12,5) and right of it
# (14,6) (14,7).
def place(x, y):
    """Crystal square -> FireRed square for people, warps and triggers."""
    if (x, y) == (0, 7):                # the stairs: the foot of the escalator
        return 1, 6
    if x <= 5:                          # the nurse, the counter's front, the left and middle floor
        return x + 4, y + 1
    if y == 1:                          # by the back wall right of the counter (not in front of the PC)
        return (12 if x == 6 else 13), 2
    if y == 2:
        return x + 6, 3
    if y in (3, 4):                     # open floor right of the healing spot
        return x + 5, y + 1
    if (x, y) in ((7, 5), (8, 5)):      # on a table's seat: a cushion
        return x + 4, 5
    if (x, y) in ((7, 6), (8, 6)):      # the aisle between Crystal's tables: the cushions
        return x + 4, 5
    if x == 9:                          # right of the tables: between the table and the side cushions
        return 13, y
    return x + 4, y + 1                 # (6,5) (6,6) (6,7): left of the table


def place_object(o):
    """An object's FireRed square, and how it stands there."""
    x, y = o['x'], o['y']
    if not (0 <= x < 10 and 0 <= y < 8):
        # kept off the map until a script brings it in (Goldenrod's GS Ball
        # receptionist): far enough out that the wider room's camera never
        # reaches it, or it would stand in the black beside the room
        o['x'] = 40
        return
    mt = o['movement_type']
    if (x, y) in ((7, 6), (8, 6)):
        if mt.startswith('MOVEMENT_TYPE_WANDER'):
            # paced the aisle between the tables: the open floor above the cushions
            o['x'], o['y'] = 12, 4
            return
        if mt == 'MOVEMENT_TYPE_FACE_LEFT':     # sat facing the table from its right
            o['x'], o['y'] = 14, 6
            return
        if mt == 'MOVEMENT_TYPE_FACE_UP':       # faced the table above; FireRed's is below the cushions
            o['movement_type'] = 'MOVEMENT_TYPE_FACE_DOWN'
    o['x'], o['y'] = place(x, y)


def downstairs(m):
    """Crystal's events of one Center into FireRed's room."""
    for o in m['object_events']:
        place_object(o)
    for w in m['warp_events']:
        w['x'], w['y'] = place(w['x'], w['y'])
        if (w['x'], w['y']) == (8, 8):      # Crystal's second exit square: on the mat square that leaves
            w['x'] = 7
    for key in ('coord_events', 'bg_events'):
        for e in m.get(key, []):
            e['x'], e['y'] = place(e['x'], e['y'])


# ---- upstairs -----------------------------------------------------------------
# Crystal: three attendants standing in the aisles to the Trade Center (5,2),
# the Colosseum (9,2) and the Time Capsule (13,3), each in front of her own
# door, two more doors for the Japanese Mobile Adapter rooms, the stairs (0,7).
# FireRed: attendants behind a counter at (2,2) (6,2) (10,2), two doors, (5,1)
# and (9,1), each behind a gate in the counter left of its attendant, the
# escalator stepped onto at (1,6).
UPSTAIRS = {     # by script: where she stands in FireRed's room
    'Pokecenter2F_LinkReceptionistScript_Trade': (6, 2),
    'Pokecenter2F_LinkReceptionistScript_Battle': (10, 2),
    'Pokecenter2F_LinkReceptionistScript_TimeCapsule': (2, 2),      # no door of her own in FireRed's room
    'Pokecenter2FOfficerScript': (1, 2),                            # FireRed's Mystery Gift man's spot
}
UPSTAIRS_WARPS = [(1, 6), (5, 1), (9, 1)]       # the stairs, the Trade Center, the Colosseum
UPSTAIRS_SIGN = (8, 3)      # the link record sign: the machine between the two attendants


def upstairs(m):
    """Crystal's events of the floor upstairs into FireRed's room."""
    for o in m['object_events']:
        o['x'], o['y'] = UPSTAIRS[o['script']]
    # Crystal's other three doors (the Time Capsule's and the two Mobile
    # Adapter rooms') only ever led back to themselves here, and FireRed's
    # room has no doors for them
    m['warp_events'] = m['warp_events'][:len(UPSTAIRS_WARPS)]
    for w, (x, y) in zip(m['warp_events'], UPSTAIRS_WARPS):
        w['x'], w['y'] = x, y
    (sign,) = m['bg_events']
    sign['x'], sign['y'] = UPSTAIRS_SIGN


# ---- the Indigo Plateau ---------------------------------------------------------
# Crystal: one hall with the nurse (3,7) on the left and the shop's clerk
# (11,7) on the right, the exit (5,13) (6,13), the stairs (0,13), and on the
# right a corridor two squares wide up to the door to Will's room (14,3). The
# rival steps out behind the player on the corridor's top two squares.
# FireRed: an L. Its left wing has the shop's counter on the left wall (clerk
# (0,7) facing right), the door to the Elite Four (4,1) between two statues,
# reached over (3,2) (4,2) (5,2), and the escalator stepped onto at (1,14);
# its right wing has the nurse (13,10) and the exit mat (10..12,16).
INDIGO = {      # by script: square, and facing where it changes
    'IndigoPlateauPokecenter1FNurseScript': (13, 10, None),
    'IndigoPlateauPokecenter1FClerkScript': (0, 7, 'MOVEMENT_TYPE_FACE_RIGHT'),
    'IndigoPlateauPokecenter1FCooltrainerMScript': (16, 15, None),      # paces the right wing
    # the rival, hidden until his scene: seven squares below the door's approach, out of sight from there
    'IndigoPlateauPokecenter1F_ObjectEvent': (4, 9, None),
    # the man who teleports you home and his Abra (on his left, as in Crystal): the open floor by the escalator
    'IndigoPlateauPokecenter1F_TeleportGuyScript': (7, 14, None),
    'IndigoPlateauPokecenter1F_AbraScript': (6, 14, None),
}
# Route 23's two doors both lead onto the mat's middle square (the only one that
# leaves, as in FireRed), then the stairs and Will's room
INDIGO_WARPS = [(11, 16), (11, 16), (1, 14), (4, 1)]
# the rival's ambush: Crystal's corridor had two squares, the way to FireRed's door has three
INDIGO_TRIGGERS = [((3, 2), 'IndigoPlateauPokecenter1F_PlateauRivalBattle1'),
                   ((4, 2), 'IndigoPlateauPokecenter1F_PlateauRivalBattle1'),
                   ((5, 2), 'IndigoPlateauPokecenter1F_PlateauRivalBattle2')]


def indigo(m):
    """Crystal's events of the Indigo Plateau's Center into FireRed's room."""
    for o in m['object_events']:
        o['x'], o['y'], facing = INDIGO[o['script']]
        if facing:
            o['movement_type'] = facing
    assert len(m['warp_events']) == len(INDIGO_WARPS)
    for w, (x, y) in zip(m['warp_events'], INDIGO_WARPS):
        w['x'], w['y'] = x, y
    first = m['coord_events'][0]
    m['coord_events'] = [dict(first, x=x, y=y, script=script) for (x, y), script in INDIGO_TRIGGERS]


def move_events(repo, name, move):
    p = os.path.join(repo, 'data/maps', name, 'map.json')
    m = json.load(open(p))
    move(m)
    with open(p, 'w') as f:
        json.dump(m, f, indent=2)
        f.write('\n')


# ---- tileset -----------------------------------------------------------------
def register(repo, tileset, camel, after):
    """The tileset's rows in data/tilesets/*.inc, once, after the tileset
    `after` (not at the end of the files, where other work appends)."""
    sec = 'data/tilesets/secondary/%s' % tileset
    CAMEL = camel

    def add(fname, text, mine, after):
        p = os.path.join(repo, 'data/tilesets', fname)
        s = open(p).read()
        if mine in s:
            return
        i = s.index(after)
        j = s.find('\n\n', s.index('\n', i))
        j = len(s) if j < 0 else j + 1
        # past every block of the tileset named in `after` (its tiles and palettes, say)
        while s[j:j + 1] == '\n':
            j += 1
        open(p, 'w').write(s[:j] + text + '\n' + s[j:])
    pals = ''.join('\t.incbin "data/tilesets/primary/general/palettes/%02d.gbapal"\n' % i for i in range(7))
    pals += ''.join('\t.incbin "%s/palettes/%02d.gbapal"\n' % (sec, i) for i in range(7, 13))
    add('headers.inc', '\t.align 2\ngTileset_%s::\n\t.byte TRUE @ is compressed\n\t.byte TRUE @ is secondary tileset\n'
        '\t.2byte 0 @ padding\n\t.4byte gTilesetTiles_%s\n\t.4byte gTilesetPalettes_%s\n\t.4byte gMetatiles_%s\n'
        '\t.4byte gMetatileAttributes_%s\n\t.4byte NULL @ animation callback\n\t.4byte NULL @ palette overrides\n'
        % ((CAMEL,) * 5), 'gTileset_%s::' % CAMEL, 'gTileset_%s::' % after)
    add('graphics.inc', '\t.align 2\ngTilesetTiles_%s::\n\t.incbin "%s/tiles.4bpp.lz"\n\n\t.align 2\n'
        'gTilesetPalettes_%s::\n%s' % (CAMEL, sec, CAMEL, pals), 'gTilesetTiles_%s::' % CAMEL,
        'gTilesetPalettes_%s::' % after)
    add('metatiles.inc', '\t.align 2\ngMetatiles_%s::\n\t.incbin "%s/metatiles.bin"\n\n\t.align 1\n'
        'gMetatileAttributes_%s::\n\t.incbin "%s/metatile_attributes.bin"\n' % (CAMEL, sec, CAMEL, sec),
        'gMetatiles_%s::' % CAMEL, 'gMetatileAttributes_%s::' % after)


# the floor an open counter gate shows (METATILE_PokemonCenter_Floor_ShadeLeft):
# not in the layout upstairs, set by number by Pokecenter2F's scripts
OPEN_GATE = 0x2C5
# FireRed's switched-on PC (its METATILE_Building_PCOn): no layout shows it,
# src/field_specials.c swaps it in while the PC is in use
# (METATILE_FrlgPokemonCenter*_PC_On in include/constants/metatile_labels.h)
FR_PC_OFF, FR_PC_ON = 0x062, 0x063
SHOP_PALETTE = 11           # the buy menu's own colours go over this palette (and over 6)


def build(repo, fr, ours, primary, tileset, camel, after, rooms, also=(), pack_tries=0, keep_free=(),
          tight=False, also_primary=()):
    """One tileset and the layouts drawn with it. rooms: [(FireRed layout, map
    folders, events mover)]; also: metatiles drawn though no layout shows them;
    also_primary: the same for FireRed primary metatiles, numbered after the
    ones the layouts show (so those keep their numbers)."""
    rooms = [(fr.layout(name), maps, move) for name, maps, move in rooms]
    shown = {v & 0x3FF for (_, grid, border), _, _ in rooms for row in grid + border for v in row}
    extra = sorted(n for n in shown if n < NPM)
    extra += [n for n in also_primary if n not in extra]
    slot = {n: EXTRA + k for k, n in enumerate(extra)}
    drawn = {n for n in shown if n >= NPM} | set(ESCALATOR) | set(also)
    if also_primary:        # the engine names the PC's two squares by number
        labels = open(os.path.join(repo, 'include/constants/metatile_labels.h')).read()
        for label, n in (('PC_Off', FR_PC_OFF), ('PC_On', FR_PC_ON)):
            want = '#define METATILE_%s_%s 0x%03X' % (camel, label, slot[n])
            if want not in ' '.join(labels.split()):
                raise SystemExit('include/constants/metatile_labels.h must say: ' + want)

    black = Image.new('RGBA', (16, 16), (0, 0, 0, 255))
    art, behs, layer = [], [], []
    for n in list(range(NPM, NPM + FR_SECONDARY_METATILES)) + [None] + extra:
        if n is None or (n >= NPM and n not in drawn):
            art.append((black, None))           # not shown here: nothing to pack
            behs.append(ours['MB_NORMAL'])
            layer.append(1)
            continue
        img, name, lt = fr.metatile(n)
        if name not in BEHAVIOURS:
            raise SystemExit('FireRed metatile %03X: no behaviour for %s' % (n, name))
        art.append(img)
        behs.append(ours[BEHAVIOURS[name]])
        layer.append(lt)
    out = os.path.join(repo, 'data/tilesets/secondary', tileset)
    # tight: gba's thorough packer, for a room whose colours fit only just
    st = gba.build(out, primary, art, behs, pack_tries=pack_tries, keep_free=keep_free, tight=tight)
    # FireRed's own layer types: what draws over the player stays over him
    ap_ = os.path.join(out, 'metatile_attributes.bin')
    attrs = ff.u(ap_, 'H')
    open(ap_, 'wb').write(struct.pack('<%dH' % len(attrs), *[(x & 0x0FFF) | (lt << 12) for x, lt in zip(attrs, layer)]))
    register(repo, tileset, camel, after)
    print('%s: %d metatiles drawn, %d tiles, %d palettes, %d colour merges'
          % (tileset, len(drawn) + len(extra), st['tiles'], st['palettes'], st['merges']))

    lj = os.path.join(repo, 'data/layouts/layouts.json')
    layouts = json.load(open(lj))
    moved = n = 0
    for (frl, grid, border), maps, move in rooms:
        for name in maps:
            # (a leftover layout of the base game can name the same files: every
            # layout that reads them takes the room's size and tileset)
            lays = [l for l in layouts['layouts']
                    if l and l.get('blockdata_filepath', '').split('/')[-2:-1] == [name]]
            lay = lays[-1]
            if lay['width'] != frl['width']:        # still Crystal's room: its events move once
                move_events(repo, name, move)
                moved += 1
            for l in lays:
                l.update(width=frl['width'], height=frl['height'], border_width=len(border[0]),
                         border_height=len(border), primary_tileset='gTileset_General',
                         secondary_tileset='gTileset_' + camel)
            for key, gr in (('blockdata_filepath', grid), ('border_filepath', border)):
                vals = [(v & 0xFC00) | slot.get(v & 0x3FF, v & 0x3FF) for row in gr for v in row]
                open(os.path.join(repo, lay[key]), 'wb').write(struct.pack('<%dH' % len(vals), *vals))
            n += 1
    with open(lj, 'w') as f:
        json.dump(layouts, f, indent=2)
        f.write('\n')
    print('%d layouts, events moved in %d maps' % (n, moved))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--firered', default='../pokefirered')
    ap.add_argument('--repo', default='.')
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    fr = ff.FireRed(a.firered, FR_SECONDARY)
    # the Indigo Plateau's Center has a shop: its buy menu shows the room beside
    # the list and loads its own colours over palette 11 (src/shop.c)
    build(repo, fr, ours, primary, TILESET, CAMEL, 'CrystalPokecenterIn',
          [(FR_LAYOUT, MAPS, downstairs), (FR_LAYOUT_INDIGO, ['IndigoPlateauPokecenter1F'], indigo)],
          keep_free=[SHOP_PALETTE], also_primary=[FR_PC_ON])
    # upstairs packs without merging colours, but not in the packer's usual order
    build(repo, fr, ours, primary, TILESET_2F, CAMEL_2F, CAMEL, [(FR_LAYOUT_2F, ['Pokecenter2F'], upstairs)],
          also=[OPEN_GATE], pack_tries=200, also_primary=[FR_PC_ON])


if __name__ == '__main__':
    main()
