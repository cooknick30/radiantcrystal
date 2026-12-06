#!/usr/bin/env python3
"""Swap the stand-in sprites in already-converted maps for the new ones.

convert_maps.py now picks these sprites itself; this applies the same choice
to the maps converted before, touching only each object's graphics_id, and
drops the resolved lines from porting/crystal_port/reports/.
Run from the repo root.
"""
import json, os, re, sys
from collections import OrderedDict
sys.path.insert(0, 'porting/crystal_port')
import convert_maps as cm

LINE = re.compile(r'- object (\d+) \(([^)]*)\): SPRITE_(\w+) has no GBA sprite; stand-in (OBJ_EVENT_GFX_\w+)\n')
maps = set(os.listdir('data/maps'))

def dest(label):
    if label in maps:
        return label
    if label in cm.IN_PLACE:
        return cm.IN_PLACE[label]
    n = cm.norm(label)
    hits = [m for m in maps if cm.norm(m) == n]
    return hits[0] if len(hits) == 1 else None

changed = left = 0
for rep in sorted(os.listdir('porting/crystal_port/reports')):
    if not rep.endswith('.md'):
        continue
    label = rep[:-3]
    rp = os.path.join('porting/crystal_port/reports', rep)
    text = open(rp).read()
    if 'has no GBA sprite' not in text:
        continue
    d = dest(label)
    mp = 'data/maps/%s/map.json' % d if d else None
    if not mp or not os.path.exists(mp):
        print('no map for', label); continue
    mj = json.load(open(mp), object_pairs_hook=OrderedDict)
    objs = mj.get('object_events') or []
    def fix(m):
        global changed, left
        i, script, sprite, old = int(m.group(1)), m.group(2), m.group(3), m.group(4)
        gfx = cm.OBJECT_SPRITES.get((label, script)) or cm.OBJECT_SPRITES.get((label, i)) or cm.SPRITES.get(sprite)
        o = objs[i - 1] if i - 1 < len(objs) else None
        if gfx and o is not None and o.get('graphics_id') == 'OBJ_EVENT_GFX_' + gfx:
            return ''  # already applied
        if not gfx or o is None or o.get('graphics_id') != old:
            left += 1
            return m.group(0)
        o['graphics_id'] = 'OBJ_EVENT_GFX_' + gfx
        changed += 1
        return ''
    new = LINE.sub(fix, text)
    with open(mp, 'w') as f:
        json.dump(mj, f, indent=2)
        f.write('\n')
    new = re.sub(r'## Sprites\n\n(?=##|\Z)', '', new)
    open(rp, 'w').write(new)
print('changed', changed, 'left', left)
