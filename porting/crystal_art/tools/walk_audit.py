#!/usr/bin/env python3
"""Walk audit: every way on foot that Crystal has outdoors must still be there.

A FireRed Mart or Center takes a square column more than Crystal's building
(art.footprint), and that column becomes wall. This reads every converted
outdoor map twice, as Crystal has it (walls from its own collision data, no
footprint) and as map.bin has it now, joins the maps along their connections,
and reports

  * each group of squares that Crystal lets the player stand on and the game
    now walls off, with what it does to the ways around it: 'BLOCKS' when two
    squares beside it that Crystal joins (around or through it) can no longer
    be walked between within REACH steps (water and jump ledges do not count
    as ways);
  * squares the game opens that Crystal walls off, other than those a
    footprint opens on purpose.

    python3 porting/crystal_art/tools/walk_audit.py [-v]

Ends with 'blocked ways: N'; N must be 0."""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'crystal_port'))
import convert_maps as cm  # noqa: E402
from crystal import Crystal  # noqa: E402


def load(root='.', crystal=None):
    """{layout id: (name, W, H, Crystal's walls, the game's walls)} for every
    converted map, and the joins between them."""
    c = Crystal(crystal or os.environ.get('POKECRYSTAL', '.deps/pokecrystal'))
    repo = cm.Repo(root)
    conv = cm.MapConverter(c, repo, [])
    edges = cm.EdgeContext(repo)
    lays = {l['id']: l for l in repo.layouts['layouts'] if l}
    names = [m for line in open(repo.p('porting/crystal_port/chapters.txt'))
             if not line.startswith('#') for m in line.split()]
    edits = cm.crystal_art.footprint_edits
    world = {}
    for m in names:
        f = repo.p('data/maps', conv.dest(m), 'map.json')
        if not os.path.exists(f):
            continue
        lid = json.load(open(f)).get('layout')
        lay = lays.get(lid)
        if not lay or lid in world:
            continue
        cm.crystal_art.footprint_edits = lambda base, grid: ({}, [])
        try:
            src = cm.source_squares(c, c.maps[m])
        finally:
            cm.crystal_art.footprint_edits = edits
        W, H = lay['width'], lay['height']
        if (W, H) != (len(src[0]), len(src)):
            continue
        data = open(repo.p(lay['blockdata_filepath']), 'rb').read()
        vals = struct.unpack('<%dH' % (W * H), data)
        # on foot: water (elevation 1) and the ledges one jumps off are no way
        # through, in Crystal or here
        off = offroad(c, c.maps[m])
        world[lid] = (lay['name'], W, H,
                      [[bool(bits & 0xC00) or off[y][x] for x, (_, bits) in enumerate(row)] for y, row in enumerate(src)],
                      [[bool(vals[y * W + x] & 0xC00) or off[y][x] for x in range(W)] for y in range(H)])
    return world, edges.conns


def offroad(c, info):
    """Per square: Crystal has water or a jump ledge there."""
    coll = c.tileset(info.tileset)['collision']
    data = c.blocks(info)
    out = [[False] * (info.width * 2) for _ in range(info.height * 2)]
    for by in range(info.height):
        for bx in range(info.width):
            b = data[by * info.width + bx]
            cl = coll[b] if b < len(coll) else ['WALL'] * 4
            for qi, (dx, dy) in enumerate(((0, 0), (1, 0), (0, 1), (1, 1))):
                behavior, _, elev = cm.collision(cl[qi])
                out[by * 2 + dy][bx * 2 + dx] = elev != 3 or 'JUMP' in behavior
    return out


def step(world, conns, lid, x, y, dx, dy):
    """The square one step from (lid, x, y), on a connected map if need be."""
    _, W, H, _, _ = world[lid]
    nx, ny = x + dx, y + dy
    if 0 <= nx < W and 0 <= ny < H:
        return lid, nx, ny
    for d, off, other in conns.get(lid, []):
        if other not in world:
            continue
        _, ow, oh, _, _ = world[other]
        if d == 'up' and ny < 0:
            p = (other, nx - off, oh + ny)
        elif d == 'down' and ny >= H:
            p = (other, nx - off, ny - H)
        elif d == 'left' and nx < 0:
            p = (other, ow + nx, ny - off)
        elif d == 'right' and nx >= W:
            p = (other, nx - W, ny - off)
        else:
            continue
        if 0 <= p[1] < ow and 0 <= p[2] < oh:
            return p
    return None


def components(world, conns, which):
    comp, n = {}, 0
    for lid, (_, W, H, *walls) in world.items():
        for y in range(H):
            for x in range(W):
                if walls[which][y][x] or (lid, x, y) in comp:
                    continue
                n += 1
                comp[(lid, x, y)] = n
                todo = [(lid, x, y)]
                while todo:
                    p = todo.pop()
                    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        q = step(world, conns, *p, dx, dy)
                        if q and q not in comp and not world[q[0]][3 + which][q[2]][q[1]]:
                            comp[q] = n
                            todo.append(q)
    return comp


REACH = 24


def audit(root='.', crystal=None):
    world, conns = load(root, crystal)
    was, now = components(world, conns, 0), components(world, conns, 1)
    closed = {p for p in was if p not in now}
    opened = {p for p in now if p not in was}
    groups, seen = [], set()
    for p in sorted(closed):
        if p in seen:
            continue
        seen.add(p)
        grp, todo = [p], [p]
        while todo:
            a = todo.pop()
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                q = step(world, conns, *a, dx, dy)
                if q in closed and q not in seen:
                    seen.add(q)
                    grp.append(q)
                    todo.append(q)
        # the squares beside the group, and which of them one can still walk
        # between without going more than REACH squares out of the way
        # (Crystal's maps have stray open squares along their edges that
        # would join anything to anything, given the whole world to go round)
        beside = []
        for a in grp:
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                q = step(world, conns, *a, dx, dy)
                if q in now and q in was and q not in beside:
                    beside.append(q)
        gset = set(grp)

        def reach(start, which, through):
            dist, todo = {start: 0}, [start]
            for p in todo:
                if dist[p] >= REACH:
                    continue
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    q = step(world, conns, *p, dx, dy)
                    if q and q not in dist and (q in which or (through and q in gset)):
                        dist[q] = dist[p] + 1
                        todo.append(q)
            return dist
        cut = []
        for i, a in enumerate(beside):
            ra, rb = reach(a, was, True), reach(a, now, False)
            cut += [(a, b) for b in beside[i + 1:] if b in ra and b not in rb]
        groups.append((sorted(grp), cut, bool(beside)))
    return world, groups, opened


def main():
    verbose = '-v' in sys.argv[1:]
    world, groups, opened = audit()
    blocked = 0
    for grp, cut, any_beside in groups:
        name = world[grp[0][0]][0]
        xs, ys = [p[1] for p in grp], [p[2] for p in grp]
        where = '%s x%d-%d y%d-%d (%d squares)' % (name, min(xs), max(xs), min(ys), max(ys), len(grp))
        if cut:
            blocked += 1
            (a, b) = cut[0]
            print('BLOCKS  %s: no way any more from %s %d,%d to %s %d,%d (%d such pairs)' % (
                where, world[a[0]][0], a[1], a[2], world[b[0]][0], b[1], b[2], len(cut)))
        elif not any_beside:
            blocked += 1
            print('BLOCKS  %s: a whole area Crystal has is walled off' % where)
        elif verbose:
            print('closed  %s' % where)
    by = {}
    for lid, x, y in opened:
        by.setdefault(world[lid][0], []).append((x, y))
    if verbose:
        for n in sorted(by):
            print('opened  %s: %s' % (n, ' '.join('%d,%d' % p for p in sorted(by[n]))))
    print('maps: %d, closed groups: %d, opened squares: %d' % (len(world), len(groups), len(opened)))
    print('blocked ways:', blocked)
    return 1 if blocked else 0


if __name__ == '__main__':
    sys.exit(main())
