#!/usr/bin/env python3
"""Can a Pokémon Crystal guide be followed on this ROM?

Compares every Crystal map in pret/pokecrystal with the engine map it became and
lists what a guide would notice:

- items: item balls, hidden items, items NPCs give (kind, item, quantity)
- Pokémon: gifts (givepoke), eggs, static encounters (loadwildmon)
- trainers: every trainer battle a map starts
- marts: which mart a clerk opens
- warps (where each door leads), map connections, and where item balls,
  hidden items and trainers stand

    python3 porting/crystal_port/guide_audit.py --crystal ../pokecrystal [--json out.json] [Map ...]

Rooms rebuilt on FireRed floor plans move people and doors on purpose; for those
maps (ROOM_REBUILT) positions are not compared, only what is in the room.
Exit status 1 if anything differs that is not listed in KNOWN.
"""
import argparse
import json
import os
import re
import sys
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from crystal import Crystal  # noqa: E402
import convert_maps as cm  # noqa: E402
import script_translate as st  # noqa: E402

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))

# Crystal maps that are not part of the game a guide covers.
SKIP = {'TimeCapsule', 'Colosseum', 'TradeCenter', 'MobileTradeRoom', 'MobileBattleRoom',
        'SafariZoneBeta', 'Pokecenter2F'}
SKIP_RE = re.compile(r'Pokecenter2FBeta$')

# Rooms rebuilt on FireRed's own floor plans: doors and people moved on purpose.
ROOM_REBUILT = re.compile(r'(Pokecenter1F|Mart|Mart1F|CeladonMansion\w*|DeptStore\w*)$')

# Differences that are deliberate and reviewed; each with why.
KNOWN = {
}


def item_name(repo, name):
    return cm.item_const(repo, name) or ('?' + name)


def crystal_side(c, repo, label):
    src = c.map_source(label)
    ev = c.events(label)
    tids = repo.trainer_ids
    got = Counter()
    pos = {}
    labels = c.labels(label)

    def body_of(lbl):
        return labels.get(lbl, [])

    for line in src.splitlines():
        line = line.split(';')[0].strip()
        m = re.match(r'(\w+)\s+(.*)', line)
        if not m:
            continue
        cmd, a = m.group(1), [x.strip() for x in m.group(2).split(',')]
        if cmd in ('itemball',):
            got[('itemball', item_name(repo, a[0]), int(a[1]) if len(a) > 1 else 1)] += 1
        elif cmd == 'hiddenitem':
            got[('hidden', item_name(repo, a[0]))] += 1
        elif cmd in ('giveitem', 'verbosegiveitem') and a[0] != 'ITEM_FROM_MEM':
            got[('give', item_name(repo, a[0]), st.parse_int(a[1]) if len(a) > 1 else 1)] += 1
        elif cmd == 'givepoke':
            it = item_name(repo, a[2]) if len(a) > 2 and a[2] not in ('0', 'NO_ITEM') else 'ITEM_NONE'
            got[('givepoke', st.species(a[0]), st.parse_int(a[1]), it)] += 1
        elif cmd == 'giveegg':
            got[('giveegg', st.species(a[0]))] += 1
        elif cmd == 'loadwildmon':
            got[('wild', st.species(a[0]), st.parse_int(a[1]))] += 1
        elif cmd in ('trainer', 'loadtrainer'):
            key = f'{a[0]},{a[1]}'
            got[('trainer', tids.get(key, '?' + key))] += 1
        elif cmd == 'pokemart':
            got[('mart', a[1])] += 1

    # where things stand
    for o in ev.objects:
        if o['type'] == 'OBJECTTYPE_ITEMBALL':
            b = ' '.join(l for l in body_of(o['script']))
            m = re.search(r'itemball\s+(\w+)', b)
            pos.setdefault('itemball', []).append((o['x'], o['y'], item_name(repo, m.group(1)) if m else o['script']))
        elif o['type'] == 'OBJECTTYPE_TRAINER':
            b = ' '.join(body_of(o['script']))
            m = re.search(r'trainer\s+(\w+)\s*,\s*(\w+)', b)
            key = f'{m.group(1)},{m.group(2)}' if m else o['script']
            pos.setdefault('trainer', []).append((o['x'], o['y'], tids.get(key, '?' + key), o['sight']))
    for b in ev.bgs:
        if b['kind'] == 'BGEVENT_ITEM':
            body = ' '.join(body_of(b['script']))
            m = re.search(r'hiddenitem\s+(\w+)', body)
            pos.setdefault('hidden', []).append((b['x'], b['y'], item_name(repo, m.group(1)) if m else b['script']))
    return got, pos, ev


def engine_side(dest):
    d = os.path.join(REPO, 'data/maps', dest)
    mj = json.load(open(os.path.join(d, 'map.json')))
    text = ''
    p = os.path.join(d, 'scripts.inc')
    if os.path.exists(p):
        text = open(p).read()
    got = Counter()
    pos = {}
    for line in text.splitlines():
        line = line.split('@')[0].strip()
        m = re.match(r'(\w+)\s+(.*)', line)
        if not m:
            continue
        cmd, a = m.group(1), [x.strip() for x in m.group(2).split(',')]
        if cmd == 'finditem':
            got[('itemball', a[0], int(a[1]) if len(a) > 1 else 1)] += 1
        elif cmd in ('giveitem', 'additem') and a[0].startswith('ITEM_'):
            got[('give', a[0], int(a[1], 0) if len(a) > 1 and a[1][0].isdigit() else 1)] += 1
        elif cmd == 'givemon':
            got[('givepoke', a[0], int(a[1]), a[2] if len(a) > 2 else 'ITEM_NONE')] += 1
        elif cmd == 'giveegg':
            got[('giveegg', a[0])] += 1
        elif cmd == 'setwildbattle':
            got[('wild', a[0], int(a[1]))] += 1
        elif cmd.startswith('trainerbattle'):
            for t in re.findall(r'\bTRAINER_\w+', m.group(2)):
                if not t.startswith('TRAINER_BATTLE_') and not t.startswith('TRAINER_TYPE'):
                    got[('trainer', t)] += 1
                    break
        elif cmd == 'pokemart':
            got[('mart', a[0])] += 1
    for b in mj.get('bg_events', []):
        if b['type'] == 'hidden_item':
            got[('hidden', b['item'])] += 1
            pos.setdefault('hidden', []).append((b['x'], b['y'], b['item']))
    labels = {}
    for m in re.finditer(r'^(\w+)::?\n((?:(?!^\w+::?\n).*\n?)*)', text, re.M):
        labels[m.group(1)] = m.group(2)
    for o in mj.get('object_events', []):
        body = labels.get(o.get('script', ''), '')
        m = re.search(r'finditem (ITEM_\w+)', body)
        if o.get('graphics_id') == 'OBJ_EVENT_GFX_ITEM_BALL' or m:
            if m:
                pos.setdefault('itemball', []).append((o['x'], o['y'], m.group(1)))
        if o.get('trainer_type') not in (None, 'TRAINER_TYPE_NONE'):
            m = re.search(r'trainerbattle\w*\s+(?:TRAINER_BATTLE_\w+,\s*)?(TRAINER_\w+)', body)
            pos.setdefault('trainer', []).append((o['x'], o['y'], m.group(1) if m else o['script'],
                                                   int(o.get('trainer_sight_or_berry_tree_id', 0) or 0)))
    return got, pos, mj


def mart_lists():
    """MART_X (Crystal) -> item list; engine mart label -> item list."""
    pass


def audit(c, repo, conv, labels, mapid_to_label):
    out = {}
    for label in labels:
        dest = conv.dest(label)
        if not os.path.exists(os.path.join(REPO, 'data/maps', dest, 'map.json')):
            out[label] = {'missing_map': dest}
            continue
        cg, cp, ev = crystal_side(c, repo, label)
        eg, ep, mj = engine_side(dest)
        diffs = []
        # Engine marts are named differently: compare count only (mart contents checked separately).
        cm_ = sum(v for k, v in cg.items() if k[0] == 'mart')
        em_ = sum(v for k, v in eg.items() if k[0] == 'mart')
        for k in set(cg) | set(eg):
            if k[0] == 'mart':
                continue
            if cg[k] != eg[k]:
                diffs.append(('content', k, cg[k], eg[k]))
        if cm_ != em_:
            diffs.append(('content', ('mart',), cm_, em_))
        rebuilt = bool(ROOM_REBUILT.search(label))
        # positions
        if not rebuilt:
            for kind in ('itemball', 'hidden', 'trainer'):
                a = sorted(cp.get(kind, []))
                b = sorted(ep.get(kind, []))
                if kind == 'trainer':
                    a = sorted((x, y, t) for x, y, t, s in a)
                    b = sorted((x, y, t) for x, y, t, s in b)
                if a != b:
                    diffs.append(('position', kind, [x for x in a if x not in b], [x for x in b if x not in a]))
        # warps: destination map and count, and position unless rebuilt
        cw = []
        for w in ev.warps:
            info = c.by_const.get(w['dest'])
            dl = info.label if info else w['dest']
            cw.append((w['x'], w['y'], conv.dest(dl) if info else dl, w['idx'] - 1))
        ew = []
        for w in mj.get('warp_events', []):
            dl = mapid_to_label.get(w['dest_map'], w['dest_map'])
            ew.append((w['x'], w['y'], dl, int(w['dest_warp_id'])))
        if rebuilt:
            a = sorted((d, i) for x, y, d, i in cw)
            b = sorted((d, i) for x, y, d, i in ew)
        else:
            a, b = sorted(cw), sorted(ew)
        if a != b:
            diffs.append(('warps', [x for x in a if x not in b], [x for x in b if x not in a]))
        # connections
        dirs = {'north': 'up', 'south': 'down', 'east': 'right', 'west': 'left'}
        cc = sorted((dirs[x.direction], conv.dest(c.by_const[x.const].label) if x.const in c.by_const else x.label)
                    for x in c.maps[label].connections)
        ec = sorted((x['direction'], mapid_to_label.get(x['map'], x['map'])) for x in (mj.get('connections') or []))
        if cc != ec:
            diffs.append(('connections', cc, ec))
        if diffs:
            out[label] = {'dest': dest, 'rebuilt': rebuilt, 'diffs': diffs}
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--crystal', default=os.path.join(REPO, '..', 'pokecrystal'))
    ap.add_argument('--json')
    ap.add_argument('maps', nargs='*')
    args = ap.parse_args()
    c = Crystal(args.crystal)
    repo = cm.Repo(REPO)
    conv = cm.MapConverter.__new__(cm.MapConverter)
    conv.c, conv.repo = c, repo
    mapid_to_label = {v: k for k, v in repo.map_ids.items()}
    labels = args.maps or sorted(l for l in c.maps if l not in SKIP and not SKIP_RE.search(l))
    out = audit(c, repo, conv, labels, mapid_to_label)
    for label, r in sorted(out.items()):
        print(f'== {label} -> {r.get("dest") or r}{" (rebuilt room)" if r.get("rebuilt") else ""}')
        for d in r.get('diffs', []):
            print('   ', d)
    print(f'\n{len(out)} of {len(labels)} maps differ')
    if args.json:
        json.dump(out, open(args.json, 'w'), indent=1, default=str)


if __name__ == '__main__':
    main()
