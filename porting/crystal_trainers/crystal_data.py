"""Read pret/pokecrystal's trainer tables into plain Python data."""
import re, os

def _read(root, rel):
    with open(os.path.join(root, rel), encoding='utf-8') as f:
        return f.read()

def _strip(line):
    return line.split(';', 1)[0].strip()

def load(root):
    consts = _read(root, 'constants/trainer_constants.asm')
    classes = []          # index -> class name (0 = TRAINER_NONE)
    ids = {}              # class -> [trainer const names] (1-based)
    cur = None
    for line in consts.splitlines():
        l = _strip(line)
        m = re.match(r'trainerclass\s+(\w+)', l)
        if m:
            cur = m.group(1); classes.append(cur); ids[cur] = []
            continue
        m = re.match(r'const\s+(\w+)', l)
        if m and cur:
            ids[cur].append(m.group(1))
    ids['TRAINER_NONE'] = []  # phone contacts, not trainers

    def class_table(rel, start_pat, parse, per_class_lines=1):
        text = _read(root, rel)
        text = text[text.index(start_pat):]
        out = []
        for line in text.splitlines()[1:]:
            l = _strip(line)
            v = parse(l)
            if v is not None:
                out.append(v)
        return out

    names = []
    t = _read(root, 'data/trainers/class_names.asm')
    for line in t.splitlines():
        m = re.match(r'\s*li\s+"(.*)"', line)
        if m: names.append(m.group(1))

    dvs = []
    t = _read(root, 'data/trainers/dvs.asm')
    for line in t.splitlines():
        m = re.match(r'\s*dn\s+(\d+),\s*(\d+),\s*(\d+),\s*(\d+)', line)
        if m: dvs.append(tuple(int(x) for x in m.groups()))

    attrs = []
    t = _read(root, 'data/trainers/attributes.asm')
    blk = None
    for line in t.splitlines():
        l = _strip(line)
        if not l.startswith(('db', 'dw')): continue
        if l.startswith('db') and '' in l and blk is None:
            pass
        if blk is None:
            blk = {}
        vals = [v.strip() for v in l[2:].split(',')]
        if 'items' not in blk:
            blk['items'] = vals
        elif 'reward' not in blk:
            blk['reward'] = int(vals[0])
        elif 'ai' not in blk:
            blk['ai'] = [v.strip() for v in l[2:].split('|')]
        else:
            blk['switch'] = [v.strip() for v in l[2:].split('|')]
            attrs.append(blk); blk = None

    music = []
    t = _read(root, 'data/trainers/encounter_music.asm')
    for line in t.splitlines():
        m = re.match(r'\s*db\s+(MUSIC_\w+)', line)
        if m: music.append(m.group(1))
    # music table includes TRAINER_NONE at index 0, the others start at FALKNER

    # parties: groups in TrainerGroups order
    t = _read(root, 'data/trainers/party_pointers.asm')
    group_labels = re.findall(r'dw\s+(\w+Group)', t)
    t = _read(root, 'data/trainers/parties.asm')
    parties = {}
    cur = None; tr = None
    for line in t.splitlines():
        m = re.match(r'^(\w+Group):', line)
        if m:
            cur = m.group(1); parties[cur] = []; continue
        l = _strip(line)
        m = re.match(r'db\s+"(.*)@",\s*(TRAINERTYPE_\w+)', l)
        if m:
            tr = {'name': m.group(1), 'type': m.group(2), 'mons': []}
            parties[cur].append(tr); continue
        if l == 'db -1':
            tr = None; continue
        m = re.match(r'db\s+(\d+),\s*(.*)', l)
        if m and tr is not None:
            vals = [v.strip() for v in m.group(2).split(',')]
            mon = {'level': int(m.group(1)), 'species': vals[0], 'item': None, 'moves': None}
            rest = vals[1:]
            if tr['type'] in ('TRAINERTYPE_ITEM', 'TRAINERTYPE_ITEM_MOVES'):
                mon['item'] = rest[0]; rest = rest[1:]
            if tr['type'] in ('TRAINERTYPE_MOVES', 'TRAINERTYPE_ITEM_MOVES'):
                mon['moves'] = rest
            tr['mons'].append(mon)

    trainer_classes = classes[1:]  # drop TRAINER_NONE
    assert len(group_labels) == len(trainer_classes), (len(group_labels), len(trainer_classes))
    assert len(names) == len(trainer_classes) == len(dvs) == len(attrs), (len(names), len(dvs), len(attrs))
    out = []
    for i, cls in enumerate(trainer_classes):
        grp = parties[group_labels[i]]
        cid = ids[cls]
        info = {
            'index': i + 1, 'class': cls, 'class_name': names[i], 'dvs': dvs[i],
            'items': [x for x in attrs[i]['items'] if x != 'NO_ITEM'],
            'reward': attrs[i]['reward'], 'ai': attrs[i]['ai'], 'switch': attrs[i]['switch'],
            'music': music[i + 1], 'trainers': [],
        }
        for j, p in enumerate(grp):
            const = cid[j] if j < len(cid) else None
            info['trainers'].append(dict(p, id=const, index=j + 1))
        out.append(info)
    return out

if __name__ == '__main__':
    import sys, json
    d = load(sys.argv[1])
    print(sum(len(c['trainers']) for c in d), 'trainers in', len(d), 'classes')
    for c in d:
        n = len(c['trainers'])
        missing = [t for t in c['trainers'] if t['id'] is None]
        if missing: print('no const for', c['class'], len(missing))
