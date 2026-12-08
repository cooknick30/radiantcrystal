#!/usr/bin/env python3
"""Johto's gyms redrawn with Emerald's (and FireRed's) gym art.

Neither game has these rooms, and their puzzles are Crystal's own (Pryce's
ice, Morty's unseen floor, Clair's lava and boulders, Whitney's maze), so,
unlike Kanto's gyms (frlg_gym.py), the floor plan stays Crystal's square for
square: what is floor, wall, ice or pit in Crystal is the same here. What
changes is what each square is drawn with (Hoenn's gym rooms: pieces of
pret/pokeemerald's tilesets, some of pokefirered's) and the walls round the
room, which Crystal leaves to the edge of its map and Emerald draws two
squares thick. Those walls make the layout wider and taller, so everything
in the map (people, warps, signs) moves by the same step: OFFSET.

One module per gym in johto_gyms/ says how. It has:

    MAP      the map's folder (data/maps/<MAP>, and its layout's)
    TILESET  the secondary tileset to make (data/tilesets/secondary/<TILESET>)
    SOURCES  letter -> ('emerald' | 'firered', secondary tileset there)
    LABEL    the room's name in pret/pokecrystal (maps/<LABEL>.asm)
    CRYSTAL  (width, height) of Crystal's room, for moving the events once
    OFFSET   (dx, dy) of Crystal's square (0, 0) in the new layout
    room(S)  -> (rows of squares, border rows of squares); S(...) makes a square
    events(m)        optional: further changes to the map.json once its events moved
    script_tiles(S)  optional: [(x, y in Crystal, square)], one for each
                     setmetatile line of the map's scripts, in the scripts'
                     order: the lines are rewritten (scripts.inc and .pory)
                     with the square's place in the new layout, its number
                     in the tileset and whether it is solid
    DIFFERENT        optional: {(x, y in Crystal): why} squares meant to differ

A square is S(art, behaviour, solid, elevation): art is one piece or a list
of pieces drawn over each other, a piece is 'L123' (metatile 0x123 of source
L); the square's layer type is its last piece's unless given. 'L123^' is that
metatile's top layer alone: FireRed's caves draw a rock or a ladder on the
top layer over their own floor, and so it can stand on another floor.

rebuild.py leaves these layouts alone (their tileset is not a converted
one). Run this after changing anything here or in johto_gyms/:

    python3 porting/crystal_art/johto_gym.py --emerald ../pokeemerald --firered ../pokefirered [gym ...]
    rm -f build/*/data/maps.o build/*/data/tilesets.o && make

The two checkouts are read as data only.

With --crystal (a pret/pokecrystal checkout), every square of every room is
compared with Crystal's own: wall, floor, ice, pit and so on must be the same
(same_as_crystal; regress/johto_gym.py runs it too). A module's DIFFERENT
{(x, y) in Crystal: why} lists squares that are meant to differ.
"""
import argparse
import collections
import importlib
import json
import os
import re
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gba  # noqa: E402
import frlg_floors as ff  # noqa: E402
import emerald_floors as ef  # noqa: E402
import frlg_pokecenter as pc  # noqa: E402

GYMS = ['mahogany', 'ecruteak', 'cianwood', 'olivine', 'blackthorn_1f', 'blackthorn_2f']
NPM = 640               # this game's primary metatiles

Square = collections.namedtuple('Square', 'art beh solid elev layer')


def S(art, beh='MB_NORMAL', solid=False, elev=3, layer=None):
    return Square(tuple([art] if isinstance(art, str) else art), beh, bool(solid), elev, layer)


def _layers(reader, ts, i):
    out = []
    for k in range(2):
        im = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
        for j in range(4):
            im.alpha_composite(reader._tile(ts.mt[i * 8 + k * 4 + j]), ((j % 2) * 8, (j // 2) * 8))
        out.append(im)
    return out


class EmeraldPieces:
    """Metatiles of a pret/pokeemerald checkout by Emerald's own numbers
    (emerald_floors.Emerald reads them): the Building primary and one secondary."""
    def __init__(self, root, secondary):
        self.em = ef.Emerald(root, secondary)

    def piece(self, n):
        """(bottom, top) RGBA and the layer type of metatile n."""
        ts, i = (self.em.pri, n) if n < ef.E_NPM else (self.em.sec, n - ef.E_NPM)
        bottom, top = _layers(self.em, ts, i)
        return bottom, top, (ts.attr[i] >> 12) & 3


class FireRedPieces:
    """The same from a pret/pokefirered checkout (frlg_floors.FireRed)."""
    def __init__(self, root, secondary):
        self.fr = ff.FireRed(root, secondary)

    def piece(self, n):
        ts, i = (self.fr.pri, n) if n < ff.NPM else (self.fr.sec, n - ff.NPM)
        bottom, top = _layers(self.fr, ts, i)
        return bottom, top, (ts.attr[i] >> 29) & 3


def draw(sources, sq):
    """(bottom, top or None), layer type of a square."""
    bottom = Image.new('RGBA', (16, 16), (0, 0, 0, 255))
    top, layer = None, 0
    for k, p in enumerate(sq.art):
        b, t, layer = sources[p[0]].piece(int(p[1:].rstrip('^'), 16))
        if p.endswith('^'):             # 'L123^': the piece's top layer alone (a rock, a ladder) on what is under it
            b = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
        if k < len(sq.art) - 1:         # something stands on this piece: all of it is under
            b = b.copy()
            b.alpha_composite(t)
            t = None
        bottom.alpha_composite(b)
        top = t
    if top is not None and not top.getbbox():
        top = None
    return (bottom, top), layer if sq.layer is None else sq.layer


def crystal_squares(crystal, label):
    """Crystal's room as rows of (behaviour, solid, elevation), one per square."""
    sys.path.insert(0, os.path.join(HERE, '..', 'crystal_port'))
    import convert_maps as cm
    from crystal import Crystal
    c = Crystal(crystal)
    info = c.maps[label]
    ts = c.tileset(info.tileset)
    data = c.blocks(info)
    out = [[None] * (info.width * 2) for _ in range(info.height * 2)]
    for by in range(info.height):
        for bx in range(info.width):
            b = data[by * info.width + bx]
            cl = ts['collision'][b] if b < len(ts['collision']) else ['WALL'] * 4
            for qi, (qx, qy) in enumerate(((0, 0), (1, 0), (0, 1), (1, 1))):
                out[by * 2 + qy][bx * 2 + qx] = cm.collision(cl[qi])
    return out


def same_as_crystal(crystal, gym, rows=None):
    """Differences between the room's squares and Crystal's: [] when the floor plan is Crystal's."""
    rows = rows or gym.room(S)[0]
    want = crystal_squares(crystal, gym.LABEL)
    dx, dy = gym.OFFSET
    bad = []
    if (len(want[0]), len(want)) != tuple(gym.CRYSTAL):
        return ['Crystal\'s room is %dx%d' % (len(want[0]), len(want))]
    for y, row in enumerate(want):
        for x, (beh, solid, elev) in enumerate(row):
            sq = rows[y + dy][x + dx]
            got = ('MB_NORMAL' if sq.solid else sq.beh, sq.solid, sq.elev)
            if got != ('MB_NORMAL' if solid else beh, solid, elev) and (x, y) not in getattr(gym, 'DIFFERENT', {}):
                bad.append('(%d,%d): Crystal %s, here %s' % (x, y, (beh, solid, elev), got))
    # the walls round it: nothing outside Crystal's room is walked on
    for y, row in enumerate(rows):
        for x, sq in enumerate(row):
            if not (0 <= x - dx < len(want[0]) and 0 <= y - dy < len(want)) and not sq.solid:
                bad.append('(%d,%d) outside Crystal\'s room is open' % (x, y))
    return bad


def shift_events(repo, gym):
    p = os.path.join(repo, 'data/maps', gym.MAP, 'map.json')
    m = json.load(open(p))
    dx, dy = gym.OFFSET
    for key in ('object_events', 'warp_events', 'coord_events', 'bg_events'):
        for e in m.get(key, []):
            e['x'] += dx
            e['y'] += dy
    if hasattr(gym, 'events'):
        gym.events(m)
    with open(p, 'w') as f:
        json.dump(m, f, indent=2)
        f.write('\n')


def build(repo, a, name, ours, primary, after):
    # (small_rooms.py hands in its own module instead of a gym's name)
    gym = importlib.import_module('johto_gyms.' + name) if isinstance(name, str) else name
    sources = {}
    for letter, (game, secondary, *fr_primary) in gym.SOURCES.items():
        sources[letter] = (EmeraldPieces(a.emerald, secondary) if game == 'emerald'
                           else FireRedPieces(a.firered, secondary))
        if fr_primary:                  # FireRed draws its caves over the General primary
            sources[letter].fr.pri = ff.FRTileset(os.path.join(a.firered, 'data/tilesets/primary', fr_primary[0]))
    rows, border = gym.room(S)
    assert len({len(r) for r in rows}) == 1
    if a.crystal:
        bad = same_as_crystal(a.crystal, gym, rows)
        if bad:
            raise SystemExit('%s is not Crystal\'s floor plan:\n  ' % gym.MAP + '\n  '.join(bad))
    scripted = gym.script_tiles(S) if hasattr(gym, 'script_tiles') else []
    squares = sorted({sq for r in rows + border for sq in r} | {sq for _, _, sq in scripted},
                     key=lambda s: (s.art, s.beh, s.layer or 0))
    kinds, art, behs, layers = {}, [], [], []
    for sq in squares:          # collision and height are the layout's, not the metatile's
        key = (sq.art, sq.beh, sq.layer)
        if key in kinds:
            continue
        img, layer = draw(sources, sq)
        kinds[key] = NPM + len(art)
        art.append(img)
        behs.append(ours[sq.beh])
        layers.append(layer)
    out = os.path.join(repo, 'data/tilesets/secondary', gym.TILESET)
    st = gba.build(out, primary, art, behs, tight=True)
    ap_ = os.path.join(out, 'metatile_attributes.bin')
    attrs = ff.u(ap_, 'H')
    open(ap_, 'wb').write(struct.pack('<%dH' % len(attrs), *[(x & 0x0FFF) | (lt << 12) for x, lt in zip(attrs, layers)]))
    camel = ''.join(w.capitalize() for w in gym.TILESET.split('_'))
    pc.register(repo, gym.TILESET, camel, after)
    print('%s: %d metatiles, %d tiles, %d palettes, %d colour merges'
          % (gym.TILESET, len(art), st['tiles'], st['palettes'], st['merges']))

    lj = os.path.join(repo, 'data/layouts/layouts.json')
    layouts = json.load(open(lj))
    lay = next(l for l in layouts['layouts'] if l and l.get('blockdata_filepath', '').split('/')[-2:-1] == [gym.MAP])
    if (lay['width'], lay['height']) == tuple(gym.CRYSTAL) and 'gTileset_Crystal' in lay['secondary_tileset']:
        shift_events(repo, gym)         # still Crystal's room: its events move once
        print('  events moved by', gym.OFFSET)
    lay.update(width=len(rows[0]), height=len(rows), border_width=len(border[0]), border_height=len(border),
               primary_tileset='gTileset_General', secondary_tileset='gTileset_' + camel)
    for key, gr in (('blockdata_filepath', rows), ('border_filepath', border)):
        vals = [kinds[(sq.art, sq.beh, sq.layer)] | (sq.solid << 10) | (sq.elev << 12) for r in gr for sq in r]
        open(os.path.join(repo, lay[key]), 'wb').write(struct.pack('<%dH' % len(vals), *vals))
    with open(lj, 'w') as f:
        json.dump(layouts, f, indent=2)
        f.write('\n')
    if scripted:
        dx, dy = gym.OFFSET
        lines = ['setmetatile %d, %d, %d, %s' % (x + dx, y + dy, kinds[(sq.art, sq.beh, sq.layer)],
                                                'TRUE' if sq.solid else 'FALSE') for x, y, sq in scripted]
        for fname in ('scripts.inc', 'scripts.pory'):
            sp = os.path.join(repo, 'data/maps', gym.MAP, fname)
            text = open(sp).read()
            found = re.findall(r'setmetatile [^\n]*', text)
            if len(found) != len(lines):
                raise SystemExit('%s: %d setmetatile lines, script_tiles has %d' % (sp, len(found), len(lines)))
            it = iter(lines)
            open(sp, 'w').write(re.sub(r'setmetatile [^\n]*', lambda m: next(it), text))
    return camel


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--emerald', default='../pokeemerald')
    ap.add_argument('--firered', default='../pokefirered')
    ap.add_argument('--crystal', default=None)
    ap.add_argument('--repo', default='.')
    ap.add_argument('gyms', nargs='*')
    a = ap.parse_args()
    ours = ff.consts(os.path.join(a.repo, 'include/constants/metatile_behaviors.h'))
    primary = gba.Primary(os.path.join(a.repo, 'data/tilesets/primary/general'))
    after = 'EmeraldBattleTower'
    for name in GYMS + [g for g in a.gyms if g not in GYMS]:      # (a module not listed yet can be tried by name)
        gym = importlib.import_module('johto_gyms.' + name)
        if not a.gyms or name in a.gyms:
            build(a.repo, a, name, ours, primary, after)
        after = ''.join(w.capitalize() for w in gym.TILESET.split('_'))


if __name__ == '__main__':
    main()
