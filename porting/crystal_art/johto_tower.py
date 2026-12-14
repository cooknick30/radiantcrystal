#!/usr/bin/env python3
"""Sprout Tower on CrystalDust's rooms.

FireRed and Emerald have no pagoda. CrystalDust (github.com/Sierraffinity/
CrystalDust, the GBA remake this project grew from) drew Sprout Tower's three
floors for the GBA: Crystal's own floor plan, a little larger, on its
pagoda_tower tileset (the pillar in the middle, the rails, the ladders, the
Bellsprout statues). Its layouts are used square for square, on a tileset
built from its own metatiles (data/tilesets/secondary/cd_pagoda_tower), the
way frlg_pokecenter.py uses FireRed's rooms.

Crystal's people, items, ladders and signs move to the squares CrystalDust
gives the same people and things (its maps list them in Crystal's order).
Warp numbers stay Crystal's. The sages see as far as CrystalDust's do in
these rooms. The rival's walk on 3F is redrawn in that map's scripts.

The pillar sways, as it does in Crystal and in CrystalDust: sway() finds the
tiles of the built tileset that change between CrystalDust's animation frames,
moves them to the front of the tileset (tiles 1 and up) and writes each frame
for them (anim/pillar/N.png); TilesetAnim_CdPagodaTower in
src/tileset_anims.c copies a frame over those tiles every 16 frames.

rebuild.py leaves these layouts alone. Run this after changing anything here:

    python3 porting/crystal_art/johto_tower.py --crystaldust ../CrystalDust
    rm -f build/*/data/maps.o build/*/data/tilesets.o && make
"""
import argparse
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from PIL import Image  # noqa: E402
import gba  # noqa: E402
import frlg_floors as ff  # noqa: E402
import frlg_pokecenter as pc  # noqa: E402
import frlg_facility as fac  # noqa: E402
import emerald_floors as ef  # noqa: E402

TILESET, CAMEL, AFTER = 'cd_pagoda_tower', 'CdPagodaTower', 'EmeraldArena'

# CrystalDust's behaviours -> this game's
BEHAVIOURS = {
    'MB_NORMAL': 'MB_NORMAL',
    # CrystalDust marks the floor that has wild Pokémon; here the map does
    # (CrystalLandTileHasEncounters in wild_encounter.c)
    'MB_UNUSED_CAVE': 'MB_NORMAL',
    'MB_LADDER': 'MB_LADDER',
    'MB_SOUTH_ARROW_WARP': 'MB_SOUTH_ARROW_WARP',
    # the statues say what Crystal's sign events say
    'MB_DISTINGUISHED_STATUE': 'MB_NORMAL',
}


def sees(n, **more):
    return dict(more, trainer_sight_or_berry_tree_id=str(n))


# ---- 1F ----------------------------------------------------------------------------
# CrystalDust: the mat (9,17); the pillar's room (4..14, 5..14) inside a rail,
# entered below the mat's corridor (7..11, 15..17); the ladders (5,7) (inside),
# (1,8) (the left aisle) and (17,5) (the right aisle); a statue each side of
# the mat (6,16..17) and (12,16..17).
def floor_1(m):
    fac.place(m, {
        'SproutTower1FSage1Script': (6, 7),
        'SproutTower1FSage2Script': (5, 10),
        'SproutTower1FGrannyScript': (11, 14),
        'SproutTower1FTeacherScript': (9, 11),
        'SproutTower1F_TrainerSageChow': (2, 7, sees(5)),
        'SproutTower1FParlyzHeal': (16, 9),
    }, [(9, 17), (9, 17), (5, 7), (1, 8), (17, 5)],
        signs={'SproutTower1FStatue': [(6, 16), (6, 17), (12, 16), (12, 17)]})


# ---- 2F ----------------------------------------------------------------------------
# CrystalDust: the ladders down (5,6), (1,8), (17,4), the ladder up (11,16),
# the statue (13,16..17).
def floor_2(m):
    fac.place(m, {
        'SproutTower2F_TrainerSageNico': (12, 5, sees(5)),
        'SproutTower2F_TrainerSageEdmond': (10, 16, sees(7)),
        'SproutTower2FXAccuracy': (2, 2),
    }, [(5, 6), (1, 8), (17, 4), (11, 16)],
        signs={'SproutTower2FStatue': [(13, 16), (13, 17)]})


# ---- 3F ----------------------------------------------------------------------------
# CrystalDust: the ladder down (10,16); the Elder's room at the top with the
# painting (9,1) between two statues (7,1..2) and (11,1..2); the walk up to it
# (7..11, 8..15) past three sages; two statues at the bottom (4,16..17) and
# (14,16..17). The rival's scene starts on (11,11).
def floor_3(m):
    fac.place(m, {
        'SproutTower3F_TrainerSageJin': (7, 15, sees(4)),
        'SproutTower3F_TrainerSageTroy': (7, 10, sees(2)),
        'SproutTower3F_SageLiScript': (9, 3),
        'SproutTower3F_TrainerSageNeal': (11, 13, sees(4)),
        'SproutTower3FPotion': (5, 16),
        'SproutTower3FEscapeRope': (14, 2),
        'SproutTower3F_ObjectEvent': (9, 5),
    }, [(10, 16)],
        signs={'SproutTower3FStatue': [(7, 2), (11, 2), (4, 16), (4, 17), (14, 16), (14, 17)],
               'SproutTower3FPainting': [(9, 1)]},
        coords={'SproutTower3FRivalScene': [(11, 11)]})


ROOMS = [('SproutTower_1F', ['SproutTower_1F'], floor_1), ('SproutTower_2F', ['SproutTower_2F'], floor_2),
         ('SproutTower_3F', ['SproutTower_3F'], floor_3)]


PILLAR_FIRST, PILLAR_TILES = 89, 24      # CrystalDust's animated tiles in pagoda_tower
PILLAR_FRAMES = (0, 1, 2, 3, 7)          # its frame files (the others repeat these)
ANIM_AT = 1                              # where the swaying tiles go in the built tileset


def _crystaldust_frames(cd, TILESET):
    """Every metatile as CrystalDust shows it in each of the pillar's frames."""
    src = os.path.join(cd.root, 'data/tilesets/secondary/pagoda_tower/anim/sprout_tower_pillar')
    still = cd.sec.tiles
    w = still.width // 8

    def drawn(frame):
        fr = Image.open(os.path.join(src, '%d.png' % frame))
        sheet = still.copy()
        for k in range(PILLAR_TILES):
            fx, fy = (k % (fr.width // 8)) * 8, (k // (fr.width // 8)) * 8
            t = PILLAR_FIRST + k
            sheet.paste(fr.crop((fx, fy, fx + 8, fy + 8)), ((t % w) * 8, (t // w) * 8))
        cd.sec.tiles = sheet
        try:
            return {n: cd.metatile(n)[0] for n in cd.back}
        finally:
            cd.sec.tiles = still
    plain = {n: cd.metatile(n)[0] for n in cd.back}
    frames = [drawn(f) for f in PILLAR_FRAMES]
    if not all((a.tobytes() if a else None) == (b.tobytes() if b else None)
               for n in plain for a, b in zip(plain[n], frames[0][n])):
        raise SystemExit('pagoda_tower: frame 0 of the pillar is not the tileset\'s own art')
    return frames


def sway(repo, cd, TILESET=TILESET, CAMEL=CAMEL, frames=None):
    """The swaying pillar: see the top of this file. (tin_tower.py calls this for
    its tilesets too; for the Tin Tower it hands over its own frames: a list of
    {metatile number: (bottom, top)}, one per PILLAR_FRAMES, the first as built.)"""
    out = os.path.join(repo, 'data/tilesets/secondary', TILESET)
    if frames is None:
        frames = _crystaldust_frames(cd, TILESET)

    def quad(img, j):
        if img is None:
            return (None,) * 64
        x, y = (j % 2) * 8, (j // 2) * 8
        return tuple(c if c[3] else None for c in img.crop((x, y, x + 8, y + 8)).getdata())

    def unflip(q, ref):
        rows = [q[i * 8:i * 8 + 8] for i in range(8)]
        if ref & 0x400:
            rows = [r[::-1] for r in rows]
        if ref & 0x800:
            rows = rows[::-1]
        return tuple(c for r in rows for c in r)

    img = Image.open(os.path.join(out, 'tiles.png'))
    count = (img.width // 8) * (img.height // 8)
    tile = [tuple(img.crop(((i % 16) * 8, (i // 16) * 8, (i % 16) * 8 + 8, (i // 16) * 8 + 8)).getdata())
            for i in range(count)]
    mp = os.path.join(out, 'metatiles.bin')
    meta = list(ff.u(mp, 'H'))
    moving, fixed, index = {}, set(), {}
    for n in sorted(cd.back):
        for k in range(2):
            for j in range(4):
                ref = meta[(n - pc.NPM) * 8 + k * 4 + j]
                t, pal = (ref & 0x3FF) - gba.NUM_TILES_IN_PRIMARY, ref >> 12
                qs = [unflip(quad(f[n][k], j), ref) for f in frames]
                if all(q == qs[0] for q in qs):
                    fixed.add(t)
                    continue
                if t < 0:
                    raise SystemExit('%s: a swaying tile was drawn with a tile of the primary tileset' % TILESET)
                for c, i in zip(qs[0], tile[t]):        # which colour the built tile keeps where
                    if index.setdefault((pal, c), i) != i:
                        raise SystemExit('%s: metatile %03X does not match the built tileset' % (TILESET, n))
                if moving.setdefault(t, (pal, qs)) != (pal, qs):
                    raise SystemExit('%s: tile %d sways in two different ways' % (TILESET, t))
    if not moving or set(moving) & fixed:
        raise SystemExit('%s: the swaying tiles are shared with still art: %s' % (TILESET, sorted(set(moving) & fixed)))
    order = sorted(moving)
    if 0 in order:
        raise SystemExit('%s: the empty tile sways' % TILESET)
    # the swaying tiles side by side from ANIM_AT on; the tiles that were there take their places
    new = [0] + order + [t for t in range(1, count) if t not in moving]
    assert ANIM_AT == 1 and sorted(new) == list(range(count))
    where = {t: i for i, t in enumerate(new)}
    sheet = Image.new('P', img.size, 0)
    sheet.putpalette(img.getpalette())
    px = sheet.load()
    for t, i in where.items():
        for k, v in enumerate(tile[t]):
            px[(i % 16) * 8 + k % 8, (i // 16) * 8 + k // 8] = v
    sheet.save(os.path.join(out, 'tiles.png'))
    meta = [r if (r & 0x3FF) < gba.NUM_TILES_IN_PRIMARY else
            (r & ~0x3FF) | (gba.NUM_TILES_IN_PRIMARY + where[(r & 0x3FF) - gba.NUM_TILES_IN_PRIMARY]) for r in meta]
    open(mp, 'wb').write(struct.pack('<%dH' % len(meta), *meta))
    os.makedirs(os.path.join(out, 'anim/pillar'), exist_ok=True)
    pal = moving[order[0]][0]
    colours = gba.read_jasc(os.path.join(out, 'palettes', '%02d.pal' % pal)) if pal >= gba.NUM_PRIMARY_PALS else None
    for fi, frame in enumerate(PILLAR_FRAMES):
        strip = Image.new('P', (len(order) * 8, 8), 0)
        if colours:
            strip.putpalette([v for c in colours for v in c] + [0] * (768 - 48))
        px = strip.load()
        for i, t in enumerate(order):
            p, qs = moving[t]
            for k, c in enumerate(qs[fi]):
                if (p, c) not in index:
                    raise SystemExit('%s: frame %d has a colour the built palette %d lacks: %s'
                                     % (TILESET, frame, p, c))
                px[i * 8 + k % 8, k // 8] = index[(p, c)]
        strip.save(os.path.join(out, 'anim/pillar', '%d.png' % frame), bits=4)
    hp = os.path.join(repo, 'data/tilesets/headers.inc')
    text = open(hp).read()
    a = text.index('gTileset_%s::' % CAMEL)
    b = text.index('@ animation callback', a)
    line = text.rindex('\n', a, b) + 1
    text = text[:line] + '\t.4byte InitTilesetAnim_%s ' % CAMEL + text[b:]
    open(hp, 'w').write(text)
    print('%s: the pillar sways on %d tiles (%d to %d), %d frames'
          % (TILESET, len(order), ANIM_AT, ANIM_AT + len(order) - 1, len(PILLAR_FRAMES)))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--crystaldust', default='../CrystalDust')
    ap.add_argument('--repo', default='.')
    a = ap.parse_args()
    repo = a.repo
    ours = ff.consts(os.path.join(repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(repo, 'data/tilesets/primary/general'))
    cd = ef.CrystalDust(a.crystaldust, 'pagoda_tower', 'building')
    pc.ESCALATOR, pc.BEHAVIOURS = [], BEHAVIOURS
    pc.build(repo, cd, ours, primary, TILESET, CAMEL, AFTER, ROOMS, pack_tries=400)
    sway(repo, cd)


if __name__ == '__main__':
    main()
