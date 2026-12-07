#!/usr/bin/env python3
"""Generate Radiant Crystal's wild encounter tables from pret/pokecrystal.

Usage:
    python3 porting/crystal_wild/gen_crystal_wild.py --pokecrystal /path/to/pokecrystal

Reads (all from the pokecrystal checkout):
    data/wild/johto_grass.asm, kanto_grass.asm, swarm_grass.asm
    data/wild/johto_water.asm, kanto_water.asm
    data/wild/fish.asm
    data/wild/treemon_maps.asm, treemons.asm
    data/wild/bug_contest_mons.asm
    data/maps/maps.asm + constants/map_constants.asm (environment, fish group)

Writes:
    include/crystal_map_ids.h      Crystal map constant -> engine MAP_ id
    include/crystal_wild_data.h    grass/swarm/surf/fishing/contest/rock tables
    include/crystal_treemon_data.h headbutt + rock smash sets and tree maps

Every table row is wrapped in `#ifdef CRYSTAL_MAP_<CONST>`, and that macro
only exists once the map exists in data/maps/map_groups.json. So data for a
map attaches automatically when the map converter adds it, and nothing
breaks for maps that are not converted yet.

Engine ids are resolved in this order:
    MAP_<CRYSTAL_CONST>          (form used by porting/crystal_port)
    legacy CrystalDust id        (ROUTE_29 -> ROUTE29, see LEGACY_ALIASES)
"""

import argparse
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from radiant_changes import apply_grass_changes  # noqa: E402

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))

# Older CrystalDust maps that predate the converter keep their own ids.
LEGACY_ALIASES = {
    'DARK_CAVE_VIOLET_ENTRANCE': ['DARK_CAVE_SOUTH'],
    'DARK_CAVE_BLACKTHORN_ENTRANCE': ['DARK_CAVE_B1F'],
    'NATIONAL_PARK_BUG_CONTEST': ['NATIONAL_PARK_BUG_CATCHING_CONTEST'],
}

# Species whose Crystal name differs from the GBA SPECIES_ constant.
SPECIES_FIX = {
    'NIDORAN_F': 'NIDORAN_F',
    'NIDORAN_M': 'NIDORAN_M',
    'MR__MIME': 'MR_MIME',
    'FARFETCH_D': 'FARFETCHD',
}

TREEMON_SETS = ['NONE', 'CANYON', 'TOWN', 'ROUTE', 'KANTO', 'LAKE', 'FOREST', 'ROCK']
FISHGROUPS = ['NONE', 'SHORE', 'OCEAN', 'LAKE', 'POND', 'DRATINI', 'QWILFISH_SWARM',
              'REMORAID_SWARM', 'GYARADOS', 'DRATINI_2', 'WHIRL_ISLANDS', 'QWILFISH',
              'REMORAID', 'QWILFISH_NO_SWARM']
ENV_CAVE = ('CAVE', 'DUNGEON')


def strip(line):
    return line.split(';', 1)[0].strip()


def evalnum(expr):
    """Evaluate an RGBDS byte expression such as '70 percent + 1'."""
    e = expr.replace('percent', '* 255 //  100').replace('$', '0x')
    if not re.fullmatch(r'[0-9xa-fA-F\s\*\+\-/]+', e):
        raise ValueError('unexpected expression: %r' % expr)
    # RGBDS evaluates '*' and '/' left to right, as Python does for * and //.
    return eval(e)  # noqa: S307 - validated to digits and operators above


def species(name):
    name = name.strip()
    return 'SPECIES_' + SPECIES_FIX.get(name, name)


def read(pc, rel):
    with open(os.path.join(pc, rel), encoding='utf-8') as f:
        return f.read().splitlines()


def camel_to_const(name):
    # Route29 -> ROUTE_29, DarkCaveVioletEntrance -> DARK_CAVE_VIOLET_ENTRANCE
    s = re.sub(r'(?<=[a-z])(?=[A-Z0-9])|(?<=[0-9])(?=[A-Z][a-z])', '_', name)
    return s.upper()


def parse_maps(pc):
    """Return {CONST: (environment, fishgroup)} from maps.asm + map_constants."""
    consts = []
    for line in read(pc, 'constants/map_constants.asm'):
        m = re.match(r'\s*map_const\s+(\w+)', line)
        if m:
            consts.append(m.group(1))
    rows = []
    for line in read(pc, 'data/maps/maps.asm'):
        m = re.match(r'\s*map\s+(.*)', strip(line))
        if m:
            f = [x.strip() for x in m.group(1).split(',')]
            if len(f) != 8 or not f[7].startswith('FISHGROUP_'):
                sys.exit('unexpected map row: ' + line)
            rows.append((f[0], f[2], f[7][len('FISHGROUP_'):]))
    if len(rows) != len(consts):
        sys.exit('maps.asm has %d maps but map_constants.asm has %d' % (len(rows), len(consts)))
    info = {}
    for const, (name, env, fish) in zip(consts, rows):
        info[const] = (env, fish)
    return info


def parse_grass(pc, rel, kanto):
    out = []
    lines = [strip(l) for l in read(pc, rel)]
    i = 0
    while i < len(lines):
        l = lines[i]
        m = re.match(r'(?:def_grass_wildmons|map_id)\s+(\w+)', l)
        if m:
            const = m.group(1)
            i += 1
            rates = [evalnum(x) for x in lines[i][3:].split(',')]
            mons = []
            while len(mons) < 21:
                i += 1
                if lines[i].startswith('db '):
                    lv, sp = lines[i][3:].split(',')
                    mons.append((species(sp), int(lv)))
            out.append({'const': const, 'rates': rates,
                        'mons': [mons[0:7], mons[7:14], mons[14:21]], 'kanto': kanto})
        i += 1
    return out


def parse_water(pc, rel):
    out = []
    lines = [strip(l) for l in read(pc, rel)]
    i = 0
    while i < len(lines):
        m = re.match(r'def_water_wildmons\s+(\w+)', lines[i])
        if m:
            rate = evalnum(lines[i + 1][3:])
            mons = []
            for j in range(3):
                lv, sp = lines[i + 2 + j][3:].split(',')
                mons.append((species(sp), int(lv)))
            out.append({'const': m.group(1), 'rate': rate, 'mons': mons})
            i += 5
        i += 1
    return out


def parse_fish(pc):
    lines = [strip(l) for l in read(pc, 'data/wild/fish.asm')]
    groups = []   # (bite, [old, good, super] label names)
    labels = {}   # label -> list of (threshold, species|None, level|timegroup)
    time_groups = []
    cur = None
    in_time = False
    started = False
    for l in lines:
        if l == 'FishGroups:':
            started = True
        if not l or not started:
            continue
        m = re.match(r'fishgroup\s+(.+?),\s*\.(\w+),\s*\.(\w+),\s*\.(\w+)', l)
        if m:
            groups.append((evalnum(m.group(1)), [m.group(2), m.group(3), m.group(4)]))
            continue
        if l == 'TimeFishGroups:':
            in_time = True
            continue
        m = re.match(r'\.(\w+):$', l)
        if m:
            # Consecutive labels (e.g. .Qwilfish_NoSwarm_Old / .Qwilfish_Old) share a table.
            if cur is None or cur:
                cur = []
            labels[m.group(1)] = cur
            continue
        if l.startswith('db '):
            parts = [x.strip() for x in l[3:].split(',')]
            if in_time:
                time_groups.append(((species(parts[0]), int(parts[1])), (species(parts[2]), int(parts[3]))))
                continue
            thr = evalnum(parts[0])
            if parts[1].startswith('time_group'):
                cur.append((thr, None, int(parts[1].split()[1])))
            else:
                cur.append((thr, species(parts[1]), int(parts[2])))
    resolved = []
    for idx, (bite, rods) in enumerate(groups):
        rr = []
        for lab in rods:
            slots = []
            for thr, sp, lv in labels[lab]:
                if sp is None:
                    day, nite = time_groups[lv]
                else:
                    day = nite = (sp, lv)
                slots.append((thr, day, nite))
            rr.append((lab, slots))
        resolved.append((idx + 1, FISHGROUPS[idx + 1], bite, rr))
    return resolved


def parse_treemons(pc):
    lines = [strip(l) for l in read(pc, 'data/wild/treemons.asm')]
    sets = {}
    name = None
    tables = []
    for l in lines:
        m = re.match(r'TreeMonSet_(\w+):', l)
        if m:
            name = m.group(1).upper()
            sets[name] = tables = [[]]
            continue
        if name and l.startswith('db '):
            parts = [x.strip() for x in l[3:].split(',')]
            if parts[0] == '-1':
                tables.append([])
                continue
            tables[-1].append((int(parts[0]), species(parts[1]), int(parts[2])))
    for k in sets:
        sets[k] = [t for t in sets[k] if t]
    maps = {'TreeMonMaps': [], 'RockMonMaps': []}
    cur = None
    for l in read(pc, 'data/wild/treemon_maps.asm'):
        l = strip(l)
        if l.endswith(':') and l[:-1] in maps:
            cur = maps[l[:-1]]
            continue
        m = re.match(r'treemon_map\s+(\w+),\s*TREEMON_SET_(\w+)', l)
        if m and cur is not None:
            cur.append((m.group(1), m.group(2)))
    return sets, maps


def parse_contest(pc):
    out = []
    for l in read(pc, 'data/wild/bug_contest_mons.asm'):
        l = strip(l)
        if l.startswith('db '):
            p, sp, lo, hi = [x.strip() for x in l[3:].split(',')]
            out.append((int(p), species(sp), int(lo), int(hi)))
    return out


def mapid_header(consts):
    o = ['// Generated by porting/crystal_wild/gen_crystal_wild.py. Do not edit.',
         '// Resolves a Crystal map constant to whichever engine map id exists.',
         '// CRYSTAL_MAP_<CONST> is left undefined until that map is converted.',
         '#ifndef GUARD_CRYSTAL_MAP_IDS_H', '#define GUARD_CRYSTAL_MAP_IDS_H',
         '#include "constants/map_groups.h"', '']
    for c in consts:
        cands = [c]
        legacy = LEGACY_ALIASES.get(c, [])
        if not legacy:
            alt = re.sub(r'^ROUTE_(\d+)', r'ROUTE\1', c)
            if alt != c:
                legacy = [alt]
        cands += legacy
        for n, cand in enumerate(cands):
            o.append('#%s defined(MAP_%s)' % ('if' if n == 0 else 'elif', cand))
            o.append('#define CRYSTAL_MAP_%s MAP_%s' % (c, cand))
        o.append('#endif')
    o += ['', '#define CRYSTAL_MAP_GROUP(id) ((id) >> 8)',
          '#define CRYSTAL_MAP_NUM(id) ((id) & 0xFF)',
          '#define CRYSTAL_MAP_ROW(c) CRYSTAL_MAP_GROUP(CRYSTAL_MAP_##c), CRYSTAL_MAP_NUM(CRYSTAL_MAP_##c)',
          '', '#endif // GUARD_CRYSTAL_MAP_IDS_H', '']
    return '\n'.join(o)


def mon(m):
    return '{%s, %d}' % m


def wild_header(commit, grass, swarms, water, mapinfo, fish, contest, rockmaps):
    o = ['// Generated by porting/crystal_wild/gen_crystal_wild.py from pret/pokecrystal',
         '// plus Radiant Crystal changes in porting/crystal_wild/radiant_changes.py.',
         '// commit %s. Do not edit by hand; rerun the generator.' % commit,
         '// Include from src/wild_encounter.c only (tables are static).',
         '#ifndef GUARD_CRYSTAL_WILD_DATA_H', '#define GUARD_CRYSTAL_WILD_DATA_H',
         '#include "crystal_map_ids.h"', '#include "constants/species.h"', '',
         '#define CRYSTAL_GRASS_SLOTS 7',
         '#define CRYSTAL_GRASS_CAVE  (1 << 0) // CAVE/DUNGEON: every non-ice floor tile rolls',
         '#define CRYSTAL_GRASS_KANTO (1 << 1)',
         '#define CRYSTAL_SWARM_NONE 0',
         '#define CRYSTAL_SWARM_DUNSPARCE 1',
         '#define CRYSTAL_SWARM_YANMA 2', '']
    for i, n in enumerate(FISHGROUPS):
        o.append('#define CRYSTAL_FISHGROUP_%s %d' % (n, i))
    o += ['',
          'struct CrystalWildMon { u16 species; u8 level; };',
          'struct CrystalGrassMap',
          '{',
          '    u8 group, number, flags, swarm;',
          '    u8 rates[3]; // morning, day, night; out of 256 like the original',
          '    struct CrystalWildMon mons[3][CRYSTAL_GRASS_SLOTS];',
          '};',
          'struct CrystalWaterMon { u16 species; u8 level; };',
          'struct CrystalWaterMap { u8 group, number, fishGroup, surfRate; struct CrystalWaterMon surfMons[3]; };',
          'struct CrystalFishingSlot { u8 threshold; struct CrystalWaterMon periods[2]; }; // [0] morn/day, [1] night',
          'struct CrystalFishingRod { u8 count; struct CrystalFishingSlot slots[4]; };',
          'struct CrystalFishingGroup { u8 id, biteThreshold; struct CrystalFishingRod rods[3]; };',
          'struct CrystalContestMon { u8 weight; u16 species; u8 minLevel, maxLevel; };',
          'struct CrystalMapRef { u8 group, number; };', '']

    def env_flags(c, kanto):
        f = []
        if mapinfo.get(c, ('', ''))[0] in ENV_CAVE:
            f.append('CRYSTAL_GRASS_CAVE')
        if kanto:
            f.append('CRYSTAL_GRASS_KANTO')
        return ' | '.join(f) or '0'

    def grass_rows(entries, swarm_ids):
        rows = []
        for g, sw in zip(entries, swarm_ids):
            c = g['const']
            rows.append('#ifdef CRYSTAL_MAP_%s' % c)
            rows.append('    {CRYSTAL_MAP_ROW(%s), %s, %s, {%s}, {' % (
                c, env_flags(c, g['kanto']), sw, ', '.join(str(r) for r in g['rates'])))
            for period, ms in zip(('morning', 'day', 'night'), g['mons']):
                rows.append('        {%s}, // %s' % (', '.join(mon(m) for m in ms), period))
            rows.append('    }},')
            rows.append('#endif')
        return rows

    o.append('static const struct CrystalGrassMap sCrystalGrassMaps[] = {')
    o += grass_rows(grass, ['CRYSTAL_SWARM_NONE'] * len(grass))
    o += ['    {0xFF, 0xFF},', '};', '']
    o.append('// Replaces the normal table while the matching phone swarm is active.')
    o.append('static const struct CrystalGrassMap sCrystalSwarmGrassMaps[] = {')
    swarm_ids = []
    for s in swarms:
        flat = [m[0] for period in s['mons'] for m in period]
        swarm_ids.append('CRYSTAL_SWARM_DUNSPARCE' if 'SPECIES_DUNSPARCE' in flat else 'CRYSTAL_SWARM_YANMA')
    o += grass_rows(swarms, swarm_ids)
    o += ['    {0xFF, 0xFF},', '};', '']

    # Water maps: every map with surf data or a fishing group.
    surf = {w['const']: w for w in water}
    consts = [c for c in mapinfo if mapinfo[c][1] != 'NONE' or c in surf]
    o.append('static const struct CrystalWaterMap sCrystalWaterMaps[] = {')
    for c in consts:
        fishgroup = mapinfo[c][1]
        w = surf.get(c)
        o.append('#ifdef CRYSTAL_MAP_%s' % c)
        if w:
            o.append('    {CRYSTAL_MAP_ROW(%s), CRYSTAL_FISHGROUP_%s, %d, {%s}},' % (
                c, fishgroup, w['rate'], ', '.join(mon(m) for m in w['mons'])))
        else:
            o.append('    {CRYSTAL_MAP_ROW(%s), CRYSTAL_FISHGROUP_%s, 0, {{SPECIES_NONE, 0}, {SPECIES_NONE, 0}, {SPECIES_NONE, 0}}},' % (c, fishgroup))
        o.append('#endif')
    o += ['    {0xFF, 0xFF},', '};', '']

    o.append('static const struct CrystalFishingGroup sCrystalFishingGroups[] = {')
    for gid, name, bite, rods in fish:
        o.append('    {CRYSTAL_FISHGROUP_%s, %d, {' % (name, bite))
        for lab, slots in rods:
            o.append('        {%d, { /* .%s */' % (len(slots), lab))
            for thr, day, nite in slots:
                o.append('            {%d, {%s, %s}},' % (thr, mon(day), mon(nite)))
            o.append('        }},')
        o.append('    }},')
    o += ['};', '']

    o.append('// Original data/wild/bug_contest_mons.asm. A weight of 0xFF ends the list.')
    o.append('static const struct CrystalContestMon sCrystalContestMons[] = {')
    for p, sp, lo, hi in contest:
        o.append('    {%d, %s, %d, %d},' % (p & 0xFF, sp, lo, hi))
    o += ['};', '']

    o.append('static const struct CrystalMapRef sCrystalRockSmashMaps[] = {')
    for c, _set in rockmaps:
        o += ['#ifdef CRYSTAL_MAP_%s' % c, '    {CRYSTAL_MAP_ROW(%s)},' % c, '#endif']
    o += ['    {0xFF, 0xFF},', '};', '', '#endif // GUARD_CRYSTAL_WILD_DATA_H', '']
    return '\n'.join(o)


def treemon_header(commit, sets, maps):
    o = ['// Generated by porting/crystal_wild/gen_crystal_wild.py from pret/pokecrystal',
         '// commit %s. Do not edit by hand; rerun the generator.' % commit,
         '// Definitions: include from crystal_headbutt_data.h only.',
         '#ifndef GUARD_CRYSTAL_TREEMON_DATA_H', '#define GUARD_CRYSTAL_TREEMON_DATA_H',
         '#include "crystal_map_ids.h"', '',
         '// [set][0 = common, 1 = rare][slot]; TREEMON_SET_ROCK only has a common table.',
         'const struct CrystalHeadbuttMon gCrystalTreeMonSets[CRYSTAL_HEADBUTT_SET_COUNT][2][6] = {']
    for name in TREEMON_SETS:
        tabs = sets.get(name, [])
        o.append('    [CRYSTAL_HEADBUTT_SET_%s] = {' % name)
        for t in tabs:
            o.append('        {%s},' % ', '.join('{%d, %s, %d}' % x for x in t))
        o.append('    },')
    o += ['};', '']
    o.append('const struct CrystalHeadbuttRoute gCrystalTreeMonMaps[] = {')
    for c, s in maps['TreeMonMaps']:
        o += ['#ifdef CRYSTAL_MAP_%s' % c,
              '    {CRYSTAL_MAP_ROW(%s), CRYSTAL_HEADBUTT_SET_%s},' % (c, s), '#endif']
    o += ['    {0xFF, 0xFF, CRYSTAL_HEADBUTT_SET_NONE},', '};', '',
          '#endif // GUARD_CRYSTAL_TREEMON_DATA_H', '']
    return '\n'.join(o)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--pokecrystal', required=True)
    ap.add_argument('--out', default=REPO)
    a = ap.parse_args()
    pc = a.pokecrystal
    try:
        commit = subprocess.check_output(['git', '-C', pc, 'rev-parse', 'HEAD'], text=True).strip()
    except Exception:
        commit = 'unknown'

    mapinfo = parse_maps(pc)
    grass = parse_grass(pc, 'data/wild/johto_grass.asm', False) + parse_grass(pc, 'data/wild/kanto_grass.asm', True)
    swarms = parse_grass(pc, 'data/wild/swarm_grass.asm', False)
    apply_grass_changes(grass)
    water = parse_water(pc, 'data/wild/johto_water.asm') + parse_water(pc, 'data/wild/kanto_water.asm')
    fish = parse_fish(pc)
    sets, tmaps = parse_treemons(pc)
    contest = parse_contest(pc)

    for g in grass + swarms + water:
        if g['const'] not in mapinfo:
            sys.exit('unknown map ' + g['const'])
    assert len(fish) == 13, len(fish)
    for _, _, _, rods in fish:
        for _, slots in rods:
            assert slots[-1][0] == 255, slots

    consts = list(mapinfo.keys())
    files = {
        'include/crystal_map_ids.h': mapid_header(consts),
        'include/crystal_wild_data.h': wild_header(commit, grass, swarms, water, mapinfo, fish, contest, tmaps['RockMonMaps']),
        'include/crystal_treemon_data.h': treemon_header(commit, sets, tmaps),
    }
    for rel, text in files.items():
        with open(os.path.join(a.out, rel), 'w', encoding='utf-8', newline='\n') as f:
            f.write(text)
        print('wrote', rel)
    print('grass maps %d (+%d swarm), water/fishing maps %d, fish groups %d, tree maps %d, rock maps %d'
          % (len(grass), len(swarms), len([c for c in mapinfo if mapinfo[c][1] != 'NONE' or c in {w['const'] for w in water}]),
             len(fish), len(tmaps['TreeMonMaps']), len(tmaps['RockMonMaps'])))


if __name__ == '__main__':
    main()
