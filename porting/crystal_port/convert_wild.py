#!/usr/bin/env python3
"""Wild Pokémon for converted maps, from pokecrystal's data/wild tables.

Crystal's grass tables have 7 slots per time of day (30/30/20/10/5/4/1 %) and its water
tables 3 slots (60/30/10 %). The engine's tables have 12 land slots and 5 water slots, so
each Crystal slot is spread over engine slots that add up to the same chance (the same
mapping the engine's own Johto tables use). Only land and water tables are written; the
other tables of a map (fishing, headbutt, rock smash) are kept.

usage: convert_wild.py --crystal ../pokecrystal $(grep -v '^#' porting/crystal_port/chapters.txt)
"""
import argparse
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from convert_maps import IN_PLACE  # noqa: E402

# Engine land slot i takes Crystal grass slot LAND_SLOTS[i] (rates 20,20,10,10,10,10,5,5,4,4,1,1).
LAND_SLOTS = [0, 1, 0, 1, 2, 2, 3, 3, 4, 5, 4, 6]
# Engine water slot i takes Crystal water slot WATER_SLOTS[i] (rates 60,30,5,4,1).
WATER_SLOTS = [0, 1, 2, 2, 2]
WILD = 'src/data/wild_encounters.json'


def norm(s):
    return re.sub(r'[^a-z0-9]', '', s.lower())


def species(name):
    return 'SPECIES_' + {'MR__MIME': 'MR_MIME', 'FARFETCH_D': 'FARFETCHD'}.get(name, name)


def parse(path, kind):
    """{crystal map const: (rates per time, [slots per time])}"""
    out, cur = {}, None
    for raw in open(path):
        line = raw.split(';')[0].strip()
        m = re.match(r'def_(grass|water)_wildmons\s+(\w+)', line)
        if m:
            cur = m.group(2)
            out[cur] = {'rates': None, 'mons': []}
            continue
        if cur is None or not line.startswith('db'):
            continue
        rates = re.findall(r'(\d+)\s+percent', line)
        if rates and out[cur]['rates'] is None:
            out[cur]['rates'] = [int(r) for r in rates]
            continue
        mon = re.match(r'db\s+(\d+),\s*(\w+)', line)
        if mon:
            out[cur]['mons'].append((int(mon.group(1)), mon.group(2)))
    for v in out.values():
        n = 7 if kind == 'grass' else 3
        v['mons'] = [v['mons'][i:i + n] for i in range(0, len(v['mons']), n)]
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--crystal', default='../pokecrystal')
    ap.add_argument('maps', nargs='*')
    a = ap.parse_args()

    grass, water = {}, {}
    for region in ('johto', 'kanto'):
        grass.update(parse(os.path.join(a.crystal, f'data/wild/{region}_grass.asm'), 'grass'))
        water.update(parse(os.path.join(a.crystal, f'data/wild/{region}_water.asm'), 'water'))
    by_norm = {norm(c): c for c in set(grass) | set(water)}

    data = json.load(open(WILD))
    group = data['wild_encounter_groups'][0]
    entries = {e['map']: e for e in group['encounters']}
    changed = 0
    for name in a.maps:
        const = by_norm.get(norm(name))
        if not const:
            continue
        mapdir = IN_PLACE.get(name, name)
        if not os.path.exists(f'data/maps/{mapdir}/map.json'):
            mapdir = next((d for d in os.listdir('data/maps') if norm(d) == norm(name)), mapdir)
        path = f'data/maps/{mapdir}/map.json'
        if not os.path.exists(path):
            print(f'convert_wild.py: {name}: no {path}', file=sys.stderr)
            continue
        mid = json.load(open(path))['id']
        e = entries.get(mid)
        if e is None:
            e = {'map': mid, 'base_label': 'g' + mapdir}
            group['encounters'].append(e)
            entries[mid] = e
        if const in grass:
            g = grass[const]
            # Keep a rate the engine's own table already tuned.
            e['land_mons'] = {'encounter_rate': e.get('land_mons', {}).get('encounter_rate', g['rates'][1]),
                              'mons': [[{'min_level': t[s][0], 'max_level': t[s][0], 'species': species(t[s][1])}
                                        for s in LAND_SLOTS] for t in g['mons']]}
            changed += 1
        if const in water:
            w = water[const]
            slots = [{'min_level': w['mons'][0][s][0], 'max_level': w['mons'][0][s][0],
                      'species': species(w['mons'][0][s][1])} for s in WATER_SLOTS]
            e['water_mons'] = {'encounter_rate': e.get('water_mons', {}).get('encounter_rate', w['rates'][0]),
                               'mons': [slots, slots, slots]}
            changed += 1
    with open(WILD, 'w') as f:
        json.dump(data, f, indent=2, ensure_ascii=False)
        f.write('\n')
    print(f'convert_wild.py: wrote {changed} land/water tables')


if __name__ == '__main__':
    main()
