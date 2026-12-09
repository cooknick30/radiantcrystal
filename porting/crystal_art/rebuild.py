#!/usr/bin/env python3
"""Rebuild every converted Crystal tileset with the current art, and re-pick
the art's context variants in every layout that uses one.

Only data/tilesets/secondary/crystal_*/ and the layouts' map.bin/border.bin
change; map scripts and events are left alone, so this is safe to run after
editing a spec or an art sheet.

    python3 porting/crystal_art/rebuild.py --crystal ../pokecrystal [tileset prefix ...]
"""
import argparse
import re
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'crystal_port'))
import convert_maps as cm  # noqa: E402
from crystal import Crystal  # noqa: E402
import art as crystal_art  # noqa: E402
sys.path.insert(0, HERE)
from frlg_floors import TILESETS as FRLG_FLOORS  # noqa: E402

# maps drawn on FireRed's own floor plans (frlg_floors.py), not converted
FRLG_MAPS = {ours for _, maps in FRLG_FLOORS.values() for ours, _ in maps}


# Converted tilesets left as they are. crystal_mart_in: its other rooms now
# use FireRed's (frlg_mart.py, frlg_deptstore.py), and rebuilding it for the
# Goldenrod rooftop alone would renumber the metatiles that the rooftop's
# sale callback sets by number (setmetatile 720..723, 660..663).
FROZEN = {'crystal_mart_in'}
# The tilesets the route gates and Kanto's gyms were drawn with before they
# moved to FireRed's rooms (frlg_gate.py, frlg_gym.py). The rooms still on
# them keep their metatile numbers: building one again without the rooms that
# left would renumber them (and crystal_port_in, which no room uses now,
# cannot be built at all).
FROZEN |= {'crystal_gate_in', 'crystal_tower_in', 'crystal_port_in', 'crystal_game_corner_in',
           'crystal_train_station_in', 'crystal_lab_in', 'crystal_underground_in'}
# The same for the League's rooms (frlg_league.py).
FROZEN |= {'crystal_elite_four_room_in', 'crystal_champions_room_in', 'crystal_ice_path_in'}
# And for the Battle Tower's (emerald_battle_tower.py), which no room uses now.
FROZEN |= {'crystal_battle_tower_inside_in'}
# And the facility art (frlg_facility.py took its five rooms).
FROZEN |= {'crystal_facility_in'}
# (the old Johto houses moved to Emerald's rooms: johto_house.py)
FROZEN |= {'crystal_traditional_house_in'}
# And for the player's house (frlg_house.py): its two floors left these.
FROZEN |= {'crystal_players_house_in', 'crystal_players_room_in'}
# The Fast Ship's rooms left crystal_lighthouse_in for FireRed's S.S. Anne
# (frlg_ship.py); no room uses it now.
FROZEN |= {'crystal_lighthouse_in'}
# Both Radio Towers left crystal_radio_tower_in for Emerald's Weather
# Institute (emerald_radio_tower.py), whose wall signs are still its plaque.
FROZEN |= {'crystal_radio_tower_in'}
# Sprout Tower moved to CrystalDust's rooms (johto_tower.py); Tin Tower and the
# Burned Tower, still on this art, keep their metatile numbers.
FROZEN |= {'crystal_tower_cave'}
# The Lighthouse left crystal_lighthouse_cave for the Sky Pillar's stone
# (lighthouse.py), which reads its plans in this tileset's numbers.
FROZEN |= {'crystal_lighthouse_cave'}
# The Seafoam Gym and the PokéCom Center's admin room were the last rooms on
# these two (small_rooms.py took them, and the port passages).
FROZEN |= {'crystal_cave_in', 'crystal_pokecom_center_in'}



FRAME_KEEP = 0x3FF     # a frame square that keeps the border (fieldmap.c)


def frame_ids(lay, ts, edges, base_of):
    """The layout's frame (art.CEIL): metatile ids of the row above the map,
    the row below it (both x = -1..W), then the left and right columns
    (y = 0..H-1); FRAME_KEEP where the art names nothing. None if the
    layout's art has no frame."""
    if not (lay['id'] in edges.grids and edges.grids[lay['id']][0]):
        return None
    pad = edges.padded(lay['id'], base_of)
    W, H, P = lay['width'], lay['height'], cm.PAD
    if pad[P - 1][P] != crystal_art.CEIL:
        return None
    names = crystal_art.variant_names(ts['base'], pad)
    ids = cm.square_ids(ts, pad)
    cells = ([(P - 1, P + x) for x in range(-1, W + 1)] + [(P + H, P + x) for x in range(-1, W + 1)]
             + [(P + y, P - 1) for y in range(H)] + [(P + y, P + W) for y in range(H)])
    out = []
    for y, x in cells:
        if not names[y][x]:
            out.append(FRAME_KEEP)
        elif ids[y][x] in crystal_art.FRAME:
            raise SystemExit('%s: frame squares without a metatile' % lay['name'])
        else:
            out.append(ids[y][x])
    return out


def write_frame(repo, lay, ts, edges, base_of):
    """The layout's frame as frame.bin beside its map.bin, or no file when
    its art has none. Returns 1 if the file changed."""
    folder = os.path.dirname(repo.p(lay['blockdata_filepath']))
    path = os.path.join(folder, 'frame.bin')
    if os.path.exists(os.path.join(folder, 'ceiling.bin')):     # the first version's name
        os.remove(os.path.join(folder, 'ceiling.bin'))
    old = open(path, 'rb').read() if os.path.exists(path) else None
    ids = frame_ids(lay, ts, edges, base_of)
    new = None
    if ids and any(i != FRAME_KEEP for i in ids):
        new = struct.pack('<%dH' % len(ids), *ids)
    if new == old:
        return 0
    if new is None:
        os.remove(path)
    else:
        open(path, 'wb').write(new)
    return 1


def write_frame_table(repo):
    """src/data/layout_frames.h: every layout's frame.bin, for fieldmap.c."""
    rows = []
    for lay in repo.layouts['layouts']:
        if not lay:
            continue
        path = os.path.join(os.path.dirname(repo.p(lay['blockdata_filepath'])), 'frame.bin')
        if os.path.exists(path):
            d = open(path, 'rb').read()
            # a layout sharing another's folder at a different size (no map
            # uses those) would have the wrong ring: fieldmap.c would read
            # past it
            if len(d) // 2 != 2 * (lay['width'] + 2) + 2 * lay['height']:
                continue
            rows.append((lay['id'], struct.unpack('<%dH' % (len(d) // 2), d)))
    out = ['// Generated by porting/crystal_art/rebuild.py from data/layouts/*/frame.bin:',
           '// do not edit. The squares drawn around each listed layout (fieldmap.c',
           '// InitBackupMapLayoutFrame): the row above it and the row below it, both',
           '// from x = -1 to x = width, then its left and right columns. 0x3FF keeps',
           '// the border there.', '']
    for lid, ids in rows:
        out.append('static const u16 sFrame_%s[] = {%s};' % (lid, ', '.join('0x%03X' % i for i in ids)))
    out += ['', 'static const struct {', '    u16 layoutId;', '    const u16 *ring;', '} sLayoutFrames[] = {']
    out += ['    {%s, sFrame_%s},' % (lid, lid) for lid, _ in rows] or ['    {0, NULL},']
    out += ['};', '']
    text = '\n'.join(out)
    p = repo.p('src/data/layout_frames.h')
    if not os.path.exists(p) or open(p).read() != text:
        open(p, 'w').write(text)
    old = repo.p('src/data/layout_ceilings.h')
    if os.path.exists(old):
        os.remove(old)


def move_doors(map_json, info, src, around=None):
    """The warp on a Mart's or Center's door and the text of its sign go where
    the building as placed now (art.footprint) has its door and sign: one
    square right of Crystal's door for 'R' and 'M', back on Crystal's squares
    for a Center that keeps its four squares. Returns how many moved."""
    base = info.tileset[len('TILESET_'):].lower()
    homes = cm.crystal_art.footprint_homes(base, cm.footprint_grid(src, around))
    if not homes:
        return 0
    j = json.loads(open(map_json).read())
    n = 0
    for what, cands, home in homes:
        for w in j.get('warp_events' if what == 'warp' else 'bg_events') or []:
            if (w['x'], w['y']) not in cands or (w['x'], w['y']) == home:
                continue
            # (a sign beside the building may be someone else's: only the
            # building's own MART / POKeMON CENTER sign goes with it)
            if what == 'sign' and (w.get('type') != 'sign'
                                   or not re.search(r'(?i)mart|pokecenter|pokemoncenter', w.get('script', ''))):
                continue
            w['x'], w['y'] = home
            n += 1
    if n:
        open(map_json, 'w').write(json.dumps(j, indent=2) + '\n')
    return n


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--crystal', default='../pokecrystal')
    ap.add_argument('--repo', default='.')
    ap.add_argument('only', nargs='*', help='tileset name prefixes, e.g. crystal_johto')
    a = ap.parse_args()
    c = Crystal(a.crystal)
    repo = cm.Repo(a.repo)
    tb = cm.TilesetBuilder(c, repo)
    maps = [m for line in open(repo.p('porting/crystal_port/chapters.txt'))
            if not line.startswith('#') for m in line.split()]
    by_label = {}
    # Every map.bin is read back into Crystal quadrants before it is drawn
    # again, so a square that was ever written wrongly would stay wrong. The
    # maps converted from Crystal are put right from its own block data first.
    edges = tb.edges()
    # what lies around each map as the files have it now, for a Mart or Center
    # that lies across two maps (art.footprint); a copy: edges is being put right
    seen = cm.EdgeContext(repo)
    conv = cm.MapConverter(c, repo, [])
    lays = {l['id']: l for l in repo.layouts['layouts'] if l}
    bits_of, restored, moved = {}, 0, 0
    for m in maps:
        if m in FRLG_MAPS:      # drawn on FireRed's floor plan, not Crystal's
            continue
        f = repo.p('data/maps', conv.dest(m), 'map.json')
        if not os.path.exists(f):
            continue
        lid = json.load(open(f)).get('layout')
        base = c.maps[m].tileset[len('TILESET_'):].lower()
        cm.crystal_art.load_spec(base, c)
        around = seen.padded(lid, tb.base_of) if base in cm.crystal_art._footprints \
            and lid in seen.grids and seen.grids[lid][0] else None
        src = cm.source_squares(c, c.maps[m], around)
        moved += move_doors(f, c.maps[m], src, around)
        lay = lays.get(lid)
        if lid in bits_of or lid not in edges.grids or not edges.grids[lid][0] or not lay \
                or (lay['width'], lay['height']) != (len(src[0]), len(src)):
            continue
        grid = edges.grids[lid][0]
        data = open(repo.p(lay['blockdata_filepath']), 'rb').read()
        old = struct.unpack('<%dH' % (len(data) // 2), data)
        for y, row in enumerate(src):
            for x, (q, bits) in enumerate(row):
                if grid[y][x] != q or old[y * lay['width'] + x] & ~0x3FF != bits:
                    restored += 1
                    print(f'{lay["name"]} ({x},{y}): square {grid[y][x]:X} restored to Crystal\'s {q:X}')
                grid[y][x] = q
        bits_of[lid] = [[bits for _, bits in row] for row in src]
    again = True
    while again:
        # a tileset that had to merge a colour it shows at a map edge notes it
        # in tb.link (gba._pack_tight); the tilesets built before it that show
        # the colour too are built again, until all of them agree
        again = False
        for m in maps:
            if m in FRLG_MAPS:
                continue
            info = c.maps[m]
            roof = c.roof_for_group(info.group) if info.tileset in ('TILESET_JOHTO', 'TILESET_JOHTO_MODERN') else None
            name = tb._name(info, roof)
            if name in FROZEN:
                continue
            if a.only and not any(name.startswith(o) for o in a.only):
                continue
            if tb.key(info) in tb.built and any(col in tb.link for col in tb.stats[name]['edge']):
                del tb.built[tb.key(info)]
            again = again or tb.key(info) not in tb.built    # a build: look at all of them once more
            ts = tb.get(info)
            by_label[ts['label']] = ts
    changed = 0
    for lay in repo.layouts['layouts']:
        if not lay or lay.get('secondary_tileset') not in by_label:
            continue
        ts = by_label[lay['secondary_tileset']]
        W, H = lay['width'], lay['height']
        ids = None
        if lay['id'] in edges.grids and edges.grids[lay['id']][0] and edges.grids[lay['id']][1]:
            ids = cm.variant_grid_in_context(ts, lay, edges, tb.base_of)
        for k, (key, w, h) in enumerate((('blockdata_filepath', W, H), ('border_filepath', lay.get('border_width', 2),
                                                                         lay.get('border_height', 2)))):
            path = repo.p(lay[key])
            data = open(path, 'rb').read()
            if len(data) != w * h * 2:
                continue
            vals = struct.unpack('<%dH' % (w * h), data)
            grid = [list(vals[y * w:(y + 1) * w]) for y in range(h)]
            if ids is not None:
                bits = bits_of[lay['id']] if k == 0 and lay['id'] in bits_of else [[e & ~0x3FF for e in row] for row in grid]
                new = [[b | n for b, n in zip(brow, nrow)]
                       for brow, nrow in zip(bits, cm.checked(ids[k], lay['name']))]
            else:
                new = cm.variant_grid(ts, grid)
            out = struct.pack('<%dH' % (w * h), *[v for row in new for v in row])
            if out != data:
                open(path, 'wb').write(out)
                changed += 1
        changed += write_frame(repo, lay, ts, edges, tb.base_of)
    write_frame_table(repo)
    import cut_trees
    rows, missing = cut_trees.tables(repo.root)
    if missing:
        raise SystemExit('\n'.join(missing))
    cpath = repo.p('src/data/crystal_cut_trees.h')
    if not os.path.exists(cpath) or open(cpath).read() != cut_trees.text(rows):
        open(cpath, 'w').write(cut_trees.text(rows))
    import ilex_sway                      # the swaying tree tips follow the tile numbers
    tiles, problems = ilex_sway.build(repo.root)
    if problems:
        raise SystemExit('ilex_sway: ' + '\n'.join(problems))
    spath = repo.p('src/data/ilex_tree_sway.h')
    if not os.path.exists(spath) or open(spath).read() != ilex_sway.text(tiles):
        open(spath, 'w').write(ilex_sway.text(tiles))
    ilex_sway.hook(repo.root)
    for name, st in sorted(tb.stats.items()):
        print(f'{name}: {st["metatiles"]} metatiles ({st["gba_art"]} with GBA art), '
              f'{st["tiles"]} tiles, {st["palettes"]} palettes, {st["merges"]} color merges'
              + (f' (largest {st["worst"]:.0f})' if st.get('worst') else ''))
    print(f'{restored} squares restored from Crystal')
    print(f'{moved} doors and signs moved')
    print(f'{changed} layout files updated')


if __name__ == '__main__':
    main()
