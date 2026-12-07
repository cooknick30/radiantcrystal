"""Static checks over every map the player can reach.

    python3 porting/playtest/regress/static_maps.py [--all] [--json out.json]

Checks, per reachable map (from the player's room through warps and
connections, plus maps that scripts warp to):
  - warp destinations exist and the destination warp id is in range
  - the warp tile can actually start a warp (door/ladder/arrow behaviour) when
    the destination leads back here, so it is meant to be two-way
  - the arrival tile is not walled in (an exit is walkable)
  - connections point to an existing map, and the other side connects back
    with the opposite direction and offset
  - every block's metatile exists in its tileset, every metatile's tiles exist
    and use a palette slot the tileset owns (missing tiles show as garbage)
  - objects, coord and bg events lie inside the map
"""
import os, sys, json, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mapdata import *

OPP = {'up': 'down', 'down': 'up', 'left': 'right', 'right': 'left', 'dive': 'emerge', 'emerge': 'dive'}


def check_tileset(ts, issues):
    """Tile/palette references inside the tileset's own metatiles."""
    if ts.num_tiles is None:
        issues.append(('tileset', ts.name, 'no tiles image found (%s)' % ts.tiles_path))
        return
    lo = NUM_TILES_IN_PRIMARY if ts.secondary else 0
    for i in range(ts.num_metatiles):
        for k in range(8):
            v = struct.unpack_from('<H', ts.metatiles, i * 16 + k * 2)[0]
            tile, pal = v & 0x3FF, v >> 12
            if pal >= NUM_PALS_TOTAL:
                issues.append(('tileset', ts.name, 'metatile %d uses palette %d (only %d exist)' % (i, pal, NUM_PALS_TOTAL)))
                break
            if ts.secondary:
                if tile >= lo and tile - lo >= ts.num_tiles:
                    issues.append(('tileset', ts.name, 'metatile 0x%x tile %d past the %d tiles in the image' % (i + NUM_METATILES_IN_PRIMARY, tile, ts.num_tiles)))
                    break
            else:
                if tile < NUM_TILES_IN_PRIMARY and tile >= ts.num_tiles:
                    issues.append(('tileset', ts.name, 'metatile 0x%x tile %d past the %d tiles in the image' % (i, tile, ts.num_tiles)))
                    break
    if len(ts.attrs) // 2 < ts.num_metatiles:
        issues.append(('tileset', ts.name, '%d metatiles but only %d attribute entries' % (ts.num_metatiles, len(ts.attrs) // 2)))


def walkable(L, x, y):
    if L.collision(x, y) not in (0,):
        return False
    b = L.behavior(x, y)
    return b is not None and b not in WATER


def run(all_maps=False):
    M = maps()
    TS = tilesets()
    scope = set(M) if all_maps else reachable()
    issues = []
    used_ts = set()
    # mapNum 0x7F is MAP_NUM(NONE): a warp to such a map is taken as a dynamic warp
    for mid, (g, n) in map_groups().items():
        if n >= 127:
            issues.append((mid, '-', 'map number %d in group %d: numbers 127+ are reserved (MAP_NONE), warps there go nowhere' % (n, g)))
    for mid in sorted(scope):
        m = M[mid]
        L = m['layout_obj']
        if L is None or L.blocks is None:
            issues.append((mid, '-', 'layout %s missing' % m.get('layout')))
            continue
        used_ts |= {L.primary, L.secondary}
        p, s = TS.get(L.primary), TS.get(L.secondary)
        if not p or not s:
            issues.append((mid, '-', 'tileset missing: %s / %s' % (L.primary, L.secondary)))
            continue
        if len(L.blocks) != L.w * L.h:
            issues.append((mid, '-', 'map.bin has %d blocks, layout says %dx%d' % (len(L.blocks), L.w, L.h)))
            continue
        bad = {}
        for y in range(L.h):
            for x in range(L.w):
                mt = L.metatile(x, y)
                if mt < NUM_METATILES_IN_PRIMARY:
                    ok = mt < p.num_metatiles
                else:
                    ok = mt - NUM_METATILES_IN_PRIMARY < s.num_metatiles
                if not ok:
                    bad.setdefault(mt, []).append((x, y))
        for mt, pos in sorted(bad.items()):
            issues.append((mid, '%d,%d' % pos[0], 'metatile 0x%x does not exist in %s (%d blocks)' % (mt, L.secondary if mt >= NUM_METATILES_IN_PRIMARY else L.primary, len(pos))))
        # warps
        for i, w in enumerate(m['warp_events']):
            where = 'warp %d @%d,%d' % (i, w['x'], w['y'])
            d = w['dest_map']
            if d in SPECIAL_DEST:
                continue
            if d not in M:
                issues.append((mid, where, 'destination %s does not exist' % d))
                continue
            dw = int(w['dest_warp_id']) if str(w['dest_warp_id']).lstrip('-').isdigit() else None
            if dw is not None and dw != 127 and dw >= len(M[d]['warp_events']):
                issues.append((mid, where, 'destination warp %d past the %d warps of %s' % (dw, len(M[d]['warp_events']), d)))
                continue
            if not (0 <= w['x'] < L.w and 0 <= w['y'] < L.h):
                issues.append((mid, where, 'warp outside the map'))
                continue
            b = L.behavior(w['x'], w['y'])
            two_way = any(x['dest_map'] == mid for x in M[d]['warp_events'])
            if two_way and b not in STEP_WARP and b not in ALL_ARROW:
                issues.append((mid, where, 'tile behaviour %s cannot start a warp, so the way to %s is dead' % (MBNAME.get(b, b), d)))
            # can the player leave the arrival tile?
            if not any(walkable(L, w['x'] + dx, w['y'] + dy) for dx, dy in ((0, 1), (0, -1), (1, 0), (-1, 0))) \
                    and b not in ALL_ARROW and L.collision(w['x'], w['y']) == 0:
                issues.append((mid, where, 'arrival tile is walled in on all four sides'))
        # connections
        for c in m['connections']:
            t = c['map']
            if t not in M:
                issues.append((mid, 'conn ' + c['direction'], 'connected map %s does not exist' % t))
                continue
            back = [x for x in M[t]['connections'] if x['map'] == mid and x['direction'] == OPP.get(c['direction'])]
            if not back:
                issues.append((mid, 'conn ' + c['direction'], '%s does not connect back (%s)' % (t, OPP.get(c['direction']))))
            elif int(back[0]['offset']) != -int(c['offset']):
                issues.append((mid, 'conn ' + c['direction'], 'offset %s but %s connects back with %s' % (c['offset'], t, back[0]['offset'])))
        for kind in ('object_events', 'coord_events', 'bg_events'):
            for i, o in enumerate(m[kind]):
                x, y = int(o.get('x', 0)), int(o.get('y', 0))
                if not (0 <= x < L.w and 0 <= y < L.h) and not o.get('in_connection'):
                    issues.append((mid, '%s %d @%d,%d' % (kind[:-7], i, x, y), 'outside the %dx%d map' % (L.w, L.h)))
    for t in sorted(x for x in used_ts if x):
        if t in TS:
            check_tileset(TS[t], issues)
    return scope, issues


if __name__ == '__main__':
    scope, issues = run('--all' in sys.argv)
    print('%d maps checked, %d issues' % (len(scope), len(issues)))
    for i in issues:
        print('  %-45s %-18s %s' % i)
    if '--json' in sys.argv:
        json.dump({'maps': sorted(scope), 'issues': issues}, open(sys.argv[sys.argv.index('--json') + 1], 'w'), indent=1)
