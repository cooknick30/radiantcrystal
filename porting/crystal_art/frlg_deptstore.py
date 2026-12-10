#!/usr/bin/env python3
"""The Goldenrod and Celadon Dept Stores on FireRed's own floor plans.

Crystal draws every floor of both stores on one 16x8 room: elevator door on
the left of the back wall, stairs up and down on the right. FireRed's Celadon
Department Store has a 13x15 room a floor: the elevator in the middle of the
back wall with the floor's number on the mat in front of it, a staircase on
each side, and each floor its own counters and shelves. Every floor of
Crystal's two stores uses FireRed's floor of the same number, square for
square (tileset data/tilesets/secondary/frlg_dept_store, FireRed's metatile
numbers kept; the roof has its own, frlg_dept_roof, as the colours of
both do not fit), and the elevator FireRed's elevator (frlg_dept_elevator: its
metatiles are Silph Co.'s, drawn with the Condominiums' art).

The floors FireRed does not have:
- Goldenrod 6F (the vending machines, stairs up to the rooftop and down) is
  FireRed's 5F, which has the same two staircases, with FireRed's three
  vending machines (from its roof) where 5F has a display case, and a 6 on
  the mat: the 5 with its lower left stroke filled in.
- Celadon 6F (the vending machines, stairs down, nothing above) is FireRed's
  roof, which is where FireRed keeps them. The elevator lets out at the top
  of the stairs.
- The Goldenrod rooftop is FireRed's roof too (its own tileset,
  frlg_goldenrod_roof: the sale's buy menu needs palette 11 left free). The
  table and chairs stand three squares further right, which leaves the left
  side to the sale stall: one of FireRed's counters (its 3F one, three squares
  wide) that the map's callback sets down while a sale is on. Crystal's three
  binoculars stand on the back railing, and its doll machine is FireRed's
  three vending machines.

Crystal's people, signs and warps move to the matching places of each floor
(PLAN below; warp numbers stay Crystal's, so the stairs, the elevator's
floor menu and the town doors lead where they did). Events move once: a
layout that already has FireRed's width is left alone.

The buy menu (src/shop.c) shows the room beside its list and loads its own
colours over palette 11: the art keeps out of it.

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/frlg_deptstore.py --firered ../pokefirered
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
import frlg_pokecenter as pc  # noqa: E402

NPM = ff.NPM
SHOP_PALETTE = 11

BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL', 'MB_COUNTER': 'MB_COUNTER',
    'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP', 'MB_EAST_ARROW_WARP': 'MB_EAST_ARROW_WARP',
    'MB_UP_RIGHT_STAIR_WARP': 'MB_STAIRCASE_UP_EAST', 'MB_UP_LEFT_STAIR_WARP': 'MB_STAIRCASE_UP_WEST',
    'MB_DOWN_RIGHT_STAIR_WARP': 'MB_STAIRCASE_DOWN_EAST', 'MB_DOWN_LEFT_STAIR_WARP': 'MB_STAIRCASE_DOWN_WEST',
    # the elevator's door, as Crystal's
    'MB_WARP_DOOR': 'MB_NON_ANIMATED_DOOR',
    'MB_POKEMART_SHELF': 'MB_SHOP_SHELF', 'MB_NEATLY_LINED_UP_TOOLS': 'MB_SHOP_SHELF',
    # signs, phones and the like say what Crystal's sign events say, where it has one
    'MB_SIGNPOST': 'MB_NORMAL', 'MB_TELEPHONE': 'MB_NORMAL',
}

FR_FLOOR = 'CeladonCity_DepartmentStore_%s'
SIX = 'six'             # Goldenrod 6F: FireRed's 5F with vending machines and a 6
DIGIT_5 = 0x293         # the mat's "5F"
DIGIT_6 = 0x376         # first free number after FireRed's 246: the same with a 6
VENDING = (0x325, 0x32D)        # top, bottom (FireRed's roof)
ROOFTOP = 'goldenrod_roof'      # Goldenrod's rooftop: FireRed's roof, table moved, binoculars
VIEWER = 0x377                  # the back railing with a pair of binoculars on a post
RAILING, ROOF_FLOOR = 0x341, 0x2B8
# the sale stall: FireRed's counter pieces on the roof's floor. Back row
# (the clerk's side), then the counter's front. scripts.pory sets these.
STALL = {0x378: 0x2F2, 0x379: 0x304, 0x37A: 0x2EA,
         0x37B: 0x2EB, 0x37C: 0x2D6, 0x37D: 0x2EE}
STALL_AT = (2, 4)               # its top left square
TABLE = (3, 4, 4, 4)            # FireRed's table and mat: x, y, w, h
TABLE_TO = 6
VIEWERS = ((4, 2), (6, 2), (8, 2))


# ---- where everything goes ----------------------------------------------------
# objects: script -> (x, y[, movement type]); warps: Crystal's in order;
# signs: Crystal's in order (None: dropped, nothing to put it on).
# FireRed's floors: elevator door (6,1); 1F stairs up (4,2), doors (2,14) (10,14),
# information desk ring (3..9,8..11) with the receptionist at (6,10);
# 2F/4F stairs down (3,2) up (9,2), 3F/5F up (3,2) down (9,2).
# Counters: 2F/5F clerks (1,6) facing right and (1,7/8) facing down over the
# counter's foot; 3F (10,9) facing up over the ring; 4F (3,13) facing up.
BUTTON = (7, 1)         # Crystal's elevator button: the wall right of the door


def floor1(receptionist, others):
    return dict(layout=FR_FLOOR % '1F', objects=dict(receptionist, **others),
                warps=[(2, 14), (10, 14), (4, 2), (6, 1)], signs=[(9, 11), BUTTON])


PLAN = {
    # ---- Goldenrod ----
    'GoldenrodCity_DeptStore_1F': floor1(
        {'GoldenrodDeptStore1FReceptionistScript': (6, 10)},
        {'GoldenrodDeptStore1FPokefanFScript': (1, 9),
         'GoldenrodDeptStore1FBugCatcherScript': (1, 12),
         'GoldenrodDeptStore1FGentlemanScript': (11, 9)}),
    'GoldenrodCity_DeptStore_2F': dict(layout=FR_FLOOR % '2F', objects={
        'GoldenrodDeptStore2FClerk1Script': (1, 6, 'MOVEMENT_TYPE_FACE_RIGHT'),
        'GoldenrodDeptStore2FClerk2Script': (1, 8, 'MOVEMENT_TYPE_FACE_DOWN'),
        'GoldenrodDeptStore2FYoungsterScript': (9, 12),
        'GoldenrodDeptStore2FCooltrainerFScript': (6, 4),
        'GoldenrodDeptStore2FGentlemanScript': (5, 12)},
        warps=[(9, 2), (3, 2), (6, 1)], signs=[(4, 1), BUTTON]),
    'GoldenrodCity_DeptStore_3F': dict(layout=FR_FLOOR % '3F', objects={
        'GoldenrodDeptStore3FClerkScript': (10, 9, 'MOVEMENT_TYPE_FACE_UP'),
        'GoldenrodDeptStore3FSuperNerdScript': (11, 6),
        'GoldenrodDeptStore3FRockerScript': (2, 13)},
        warps=[(9, 2), (3, 2), (6, 1)], signs=[(8, 1), BUTTON]),
    'GoldenrodCity_DeptStore_4F': dict(layout=FR_FLOOR % '4F', objects={
        'GoldenrodDeptStore4FClerkScript': (3, 13, 'MOVEMENT_TYPE_FACE_UP'),
        'GoldenrodDeptStore4FCooltrainerMScript': (6, 6, 'MOVEMENT_TYPE_FACE_DOWN'),
        'GoldenrodDeptStore4FBugCatcherScript': (6, 10),
        'GoldenrodDeptStore4FGameboyKidScript': (12, 8)},
        warps=[(9, 2), (3, 2), (6, 1)], signs=[(4, 1), BUTTON]),
    'GoldenrodCity_DeptStore_5F': dict(layout=FR_FLOOR % '5F', objects={
        'GoldenrodDeptStore5FClerkScript': (1, 6, 'MOVEMENT_TYPE_FACE_RIGHT'),
        'GoldenrodDeptStore5FLassScript': (4, 9),
        'GoldenrodDeptStore5F_Mike': (6, 8),
        'GoldenrodDeptStore5FPokefanMScript': (11, 10),
        'GoldenrodDeptStore5F_Carrie': (11, 6),
        'GoldenrodDeptStore5FReceptionistScript': (1, 7, 'MOVEMENT_TYPE_FACE_DOWN')},
        warps=[(9, 2), (3, 2), (6, 1)], signs=[(8, 1), BUTTON]),
    'GoldenrodCity_DeptStore_6F': dict(layout=SIX, objects={
        'GoldenrodDeptStore6FLassScript': (6, 4),
        'GoldenrodDeptStore6FSuperNerdScript': (11, 6)},
        warps=[(9, 2), (6, 1), (3, 2)],
        signs=[(8, 1), BUTTON, (10, 5), (11, 5), (12, 5), None]),
    # ---- Celadon ----
    'CeladonDeptStore1F': floor1(
        {'CeladonDeptStore1FReceptionistScript': (6, 10)},
        {'CeladonDeptStore1FGentlemanScript': (11, 9),
         'CeladonDeptStore1FTeacherScript': (6, 6)}),
    'CeladonDeptStore2F': dict(layout=FR_FLOOR % '2F', objects={
        'CeladonDeptStore2FClerk1Script': (1, 6, 'MOVEMENT_TYPE_FACE_RIGHT'),
        'CeladonDeptStore2FClerk2Script': (1, 8, 'MOVEMENT_TYPE_FACE_DOWN'),
        'CeladonDeptStore2FPokefanMScript': (10, 11),
        'CeladonDeptStore2FYoungsterScript': (11, 11)},
        warps=[(9, 2), (3, 2), (6, 1)], signs=[(4, 1), BUTTON]),
    'CeladonDeptStore3F': dict(layout=FR_FLOOR % '3F', objects={
        'CeladonDeptStore3FClerkScript': (10, 9, 'MOVEMENT_TYPE_FACE_UP'),
        'CeladonDeptStore3FYoungsterScript': (5, 13),     # not in the one-square way past the games
        'CeladonDeptStore3FGameboyKid1Script': (1, 9),
        'CeladonDeptStore3FGameboyKid2Script': (4, 9),
        'CeladonDeptStore3FSuperNerdScript': (11, 13)},
        warps=[(9, 2), (3, 2), (6, 1)], signs=[(8, 1), BUTTON]),
    'CeladonDeptStore4F': dict(layout=FR_FLOOR % '4F', objects={
        'CeladonDeptStore4FClerkScript': (3, 13, 'MOVEMENT_TYPE_FACE_UP'),
        'CeladonDeptStore4FSuperNerdScript': (6, 10),
        'CeladonDeptStore4FYoungsterScript': (10, 10)},
        warps=[(9, 2), (3, 2), (6, 1)], signs=[(4, 1), BUTTON]),
    'CeladonDeptStore5F': dict(layout=FR_FLOOR % '5F', objects={
        'CeladonDeptStore5FClerk1Script': (1, 6, 'MOVEMENT_TYPE_FACE_RIGHT'),
        'CeladonDeptStore5FClerk2Script': (1, 7, 'MOVEMENT_TYPE_FACE_DOWN'),
        'CeladonDeptStore5FGentlemanScript': (11, 6),
        'CeladonDeptStore5FSailorScript': (6, 8),
        'CeladonDeptStore5FTeacherScript': (12, 10, 'MOVEMENT_TYPE_FACE_LEFT')},
        warps=[(9, 2), (3, 2), (6, 1)], signs=[(8, 1), BUTTON]),
    'CeladonDeptStore6F': dict(layout=FR_FLOOR % 'Roof', objects={
        'CeladonDeptStore6FSuperNerdScript': (11, 4),
        'CeladonDeptStore6FYoungsterScript': (5, 4)},
        # the stairs down, and the elevator lets out at their top
        warps=[(15, 6), (15, 6)],
        signs=[(14, 3), None, (10, 3), (11, 3), (12, 3), None]),
}
# Crystal's rooftop: the sale clerk and the crowd round the stall on the left,
# the stairs on the right, three binoculars along one edge (the last one with
# the man who will not leave it), one doll machine on the back wall.
ROOFTOP_PLAN = dict(layout=ROOFTOP, objects={
    'GoldenrodDeptStoreRoofClerkScript': (3, 4, 'MOVEMENT_TYPE_FACE_DOWN'),
    'GoldenrodDeptStoreRoofPokefanFScript': (12, 6),
    'GoldenrodDeptStoreRoofFisherScript': (11, 4),
    'GoldenrodDeptStoreRoofTwinScript': (3, 6),
    'GoldenrodDeptStoreRoofSuperNerdScript': (8, 3, 'MOVEMENT_TYPE_FACE_UP'),
    'GoldenrodDeptStoreRoofPokefanMScript': (5, 3),
    'GoldenrodDeptStoreRoofTeacherScript': (5, 7),
    'GoldenrodDeptStoreRoofBugCatcherScript': (2, 6)},
    warps=[(15, 6)],
    signs=[VIEWERS[0], VIEWERS[1], VIEWERS[2], (11, 3)],
    more_signs={3: [(10, 3), (12, 3)]},
    facing={0: 'BG_EVENT_PLAYER_FACING_NORTH', 1: 'BG_EVENT_PLAYER_FACING_NORTH',
            2: 'BG_EVENT_PLAYER_FACING_NORTH'})
ELEVATORS = {
    'GoldenrodCity_DeptStore_Elevator': dict(warps=[(2, 5), (2, 6)], signs=[(0, 2)]),
    'CeladonDeptStoreElevator': dict(warps=[(2, 5), (2, 6)], signs=[(0, 2)]),
}


def mover(plan):
    def move(m):
        objs = plan.get('objects', {})
        for o in m.get('object_events', []):
            spot = objs[o['script']]
            o['x'], o['y'] = spot[:2]
            if len(spot) > 2:
                o['movement_type'] = spot[2]
        assert len(m['warp_events']) == len(plan['warps']), m['id']
        for w, (x, y) in zip(m['warp_events'], plan['warps']):
            w['x'], w['y'] = x, y
        signs = m.get('bg_events', [])
        assert len(signs) == len(plan['signs']), m['id']
        kept = []
        for k, (s, xy) in enumerate(zip(signs, plan['signs'])):
            if xy:
                s['x'], s['y'] = xy
                if k in plan.get('facing', {}):
                    s['player_facing_dir'] = plan['facing'][k]
                kept.append(s)
                for xy2 in plan.get('more_signs', {}).get(k, []):
                    kept.append(dict(s, x=xy2[0], y=xy2[1]))
        m['bg_events'] = kept
        assert not m.get('coord_events'), m['id']
    return move


# ---- FireRed's art ------------------------------------------------------------
class Store(ff.FireRed):
    """FireRed's Department Store tileset, its 6F and the 6 on the mat."""

    def layout(self, name):
        if name != SIX:
            return super().layout(name)
        lay, g, b = super().layout(FR_FLOOR % '5F')
        g = [r[:] for r in g]
        for x in (10, 11, 12):          # the display case right of the stairs down
            g[4][x] = (g[4][x] & 0xFC00) | VENDING[0]
            g[5][x] = (g[5][x] & 0xFC00) | VENDING[1]
        for y, row in enumerate(g):
            for x, v in enumerate(row):
                if v & 0x3FF == DIGIT_5:
                    row[x] = (v & 0xFC00) | DIGIT_6
        return lay, g, b

    def metatile(self, n):
        if n != DIGIT_6:
            return super().metatile(n)
        (bottom, top), name, lt = super().metatile(DIGIT_5)
        # the 5 (x 2..5, y 2..6 inside its frame): fill the lower left stroke
        lit = (top or bottom).getpixel((2, 4))
        for layer in (bottom, top):
            if layer is not None:
                for x in (2, 3):
                    layer.putpixel((x, 5), lit)
        return (bottom, top), name, lt


def _viewer(top):
    """A coin-operated pair of binoculars on a post, drawn over the railing
    in the railing square's own greys (so the tile needs no new colours)."""
    top = top.copy()
    px = {'#': (82, 82, 106), 'o': (189, 197, 213), '+': (156, 172, 172)}
    have = {p[:3] for p in top.convert('RGBA').getdata()}
    assert set(px.values()) <= have, have
    art = ['  ##########  ',
           ' #oooooooooo# ',
           ' #o##oooo##o# ',
           ' #o#+#oo#+#o# ',
           ' #o##oooo##o# ',
           ' #++++++++++# ',
           '  ##########  ',
           '     #o+#     ',
           '     #o+#     ',
           '     #o+#     ',
           '     #o+#     ',
           '   ###o+###   ',
           '   #++++++#   ',
           '   ########   ']
    for y, row in enumerate(art):
        for x, c in enumerate(row):
            if c != ' ':
                top.putpixel((x + 1, y + 1), px[c] + (255,))
    return top


class Rooftop(Store):
    """FireRed's roof as Goldenrod's rooftop, and the sale stall's pieces."""

    def layout(self, name):
        if name != ROOFTOP:
            return super().layout(name)
        lay, g, b = super().layout(FR_FLOOR % 'Roof')
        g = [r[:] for r in g]
        x0, y0, w, h = TABLE
        floor = next(v for v in g[y0 + 1] if v & 0x3FF == ROOF_FLOOR)
        block = [g[y][x0:x0 + w] for y in range(y0, y0 + h)]
        for y in range(y0, y0 + h):
            for x in range(x0, x0 + w):
                assert g[y][TABLE_TO + x - x0] & 0x3FF == ROOF_FLOOR or x0 <= TABLE_TO + x - x0 < x0 + w
                g[y][x] = floor
        for dy, row in enumerate(block):
            g[y0 + dy][TABLE_TO:TABLE_TO + w] = row
        for x, y in VIEWERS:
            assert g[y][x] & 0x3FF == RAILING
            g[y][x] = (g[y][x] & 0xFC00) | VIEWER
        return lay, g, b

    def metatile(self, n):
        if n == VIEWER:
            (bottom, top), name, lt = super().metatile(RAILING)
            return (bottom, _viewer(top)), name, lt
        if n in STALL:
            (_, top), name, lt = super().metatile(STALL[n])
            (floor, _), _, _ = super().metatile(ROOF_FLOOR)
            return (floor, top), name, lt
        return super().metatile(n)


class Elevator(ff.FireRed):
    """FireRed's elevator: Silph Co.'s metatiles on the Condominiums' art."""

    def __init__(self, root):
        super().__init__(root, 'condominiums')
        d = os.path.join(root, 'data/tilesets/secondary/silph_co')
        self.sec.mt = ff.u(os.path.join(d, 'metatiles.bin'), 'H')
        self.sec.attr = ff.u(os.path.join(d, 'metatile_attributes.bin'), 'I')


def build(repo, fr, ours, primary, tileset, camel, after, rooms, keep_free=(), also=()):
    """One tileset (FireRed's numbers; the primary metatiles the layouts use
    from 0x380) and the layouts drawn with it. rooms: [(layout name, map, mover)].
    also: metatiles no layout shows that a script sets."""
    loaded = [(fr.layout(name), m, move) for name, m, move in rooms]
    shown = {v & 0x3FF for (_, g, b), _, _ in loaded for row in g + b for v in row} | set(also)
    extra = sorted(n for n in shown if n < NPM)
    slot = {n: pc.EXTRA + k for k, n in enumerate(extra)}
    top = max(n for n in shown if n >= NPM)
    assert top < pc.EXTRA
    art, behs, layer = [], [], []
    black = Image.new('RGBA', (16, 16), (0, 0, 0, 255))
    for n in list(range(NPM, pc.EXTRA)) + extra:
        if n >= NPM and n not in shown:
            art.append((black, None))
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
    st = gba.build(out, primary, art, behs, keep_free=keep_free)
    ap_ = os.path.join(out, 'metatile_attributes.bin')
    attrs = ff.u(ap_, 'H')
    open(ap_, 'wb').write(struct.pack('<%dH' % len(attrs), *[(x & 0x0FFF) | (lt << 12) for x, lt in zip(attrs, layer)]))
    pc.register(repo, tileset, camel, after)
    print('%s: %d metatiles drawn, %d tiles, %d palettes, %d colour merges'
          % (tileset, len(shown), st['tiles'], st['palettes'], st['merges']))

    lj = os.path.join(repo, 'data/layouts/layouts.json')
    layouts = json.load(open(lj))
    moved = 0
    for (frl, grid, border), name, move in loaded:
        lay = next(l for l in layouts['layouts']
                   if l and l.get('blockdata_filepath', '').split('/')[-2:-1] == [name])
        if lay['width'] != frl['width']:
            pc.move_events(repo, name, move)
            moved += 1
        lay.update(width=frl['width'], height=frl['height'], border_width=len(border[0]),
                   border_height=len(border), primary_tileset='gTileset_General',
                   secondary_tileset='gTileset_' + camel)
        for key, gr in (('blockdata_filepath', grid), ('border_filepath', border)):
            # FireRed walks into its elevator door; this engine warps on
            # stepping onto a door square, so the door is open floor
            vals = [((v & 0xF000) if fr.metatile(v & 0x3FF)[1] == 'MB_WARP_DOOR' else (v & 0xFC00))
                    | slot.get(v & 0x3FF, v & 0x3FF) for row in gr for v in row]
            open(os.path.join(repo, lay[key]), 'wb').write(struct.pack('<%dH' % len(vals), *vals))
    with open(lj, 'w') as f:
        json.dump(layouts, f, indent=2)
        f.write('\n')
    print('%d layouts, events moved in %d maps' % (len(loaded), moved))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--firered', default='../pokefirered')
    ap.add_argument('--repo', default='.')
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    store = Store(a.firered, 'department_store')
    roof = FR_FLOOR % 'Roof'
    # the floors and the roof's colours together do not fit with palette 11 kept free
    build(repo, store, ours, primary, 'frlg_dept_store', 'FrlgDeptStore', 'CrystalMartIn',
          [(p['layout'], name, mover(p)) for name, p in PLAN.items() if p['layout'] != roof],
          keep_free=[SHOP_PALETTE])
    build(repo, store, ours, primary, 'frlg_dept_roof', 'FrlgDeptRoof', 'FrlgDeptStore',
          [(p['layout'], name, mover(p)) for name, p in PLAN.items() if p['layout'] == roof])
    build(repo, Rooftop(a.firered, 'department_store'), ours, primary, 'frlg_goldenrod_roof', 'FrlgGoldenrodRoof',
          'FrlgDeptElevator', [(ROOFTOP, 'GoldenrodCity_DeptStore_Rooftop', mover(ROOFTOP_PLAN))],
          keep_free=[SHOP_PALETTE], also=STALL)
    build(repo, Elevator(a.firered), ours, primary, 'frlg_dept_elevator', 'FrlgDeptElevator', 'FrlgDeptRoof',
          [(FR_FLOOR % 'Elevator', name, mover(p)) for name, p in ELEVATORS.items()])


if __name__ == '__main__':
    main()
