"""Print a converted map's warps, objects, coord events and signs: mapinfo.py VermilionGym"""
import json, sys, os
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
for name in sys.argv[1:]:
    m = json.load(open(os.path.join(ROOT, 'data/maps', name, 'map.json')))
    print(name, m['id'])
    for i, w in enumerate(m.get('warp_events') or []):
        print('  warp%d (%d,%d) -> %s #%s' % (i, w['x'], w['y'], w['dest_map'], w['dest_warp_id']))
    for i, o in enumerate(m.get('object_events') or []):
        print('  obj%d (%d,%d) %s %s %s %s' % (o.get('local_id', i + 1), o['x'], o['y'], o['graphics_id'][14:], o['movement_type'][14:], o['script'], o['flag']))
    for c in m.get('coord_events') or []:
        print('  coord (%d,%d) %s=%s %s' % (c['x'], c['y'], c.get('var'), c.get('var_value'), c.get('script')))
    for b in m.get('bg_events') or []:
        print('  bg (%d,%d) %s %s' % (b['x'], b['y'], b['type'], b.get('script') or b.get('item')))
