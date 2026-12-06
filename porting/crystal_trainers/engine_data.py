"""Read the engine's current trainer tables (opponents.h, trainers.h, trainer_parties.h)."""
import re, os

def load(repo):
    opp = open(os.path.join(repo, 'include/constants/opponents.h')).read()
    ids = {}
    for m in re.finditer(r'#define\s+(TRAINER_\w+)\s+(\d+)', opp):
        ids[m.group(1)] = int(m.group(2))
    parties = {}
    pt = open(os.path.join(repo, 'src/data/trainer_parties.h')).read()
    gen = os.path.join(repo, 'src/data/crystal_trainer_parties.h')
    if os.path.exists(gen):
        pt += open(gen).read()
    for m in re.finditer(r'static const struct (\w+) (sParty_\w+)\[\] = \{(.*?)\n\};', pt, re.S):
        mons = []
        for b in re.findall(r'\{(.*?)\}', m.group(3), re.S):
            if '.lvl' not in b: continue
            g = lambda k: (re.search(r'\.%s = ([^,\n]+)' % k, b) or [None, None])[1]
            mv = re.search(r'\.moves = \{?([^}\n]*)', b)
            mons.append({'level': int(g('lvl')), 'species': g('species'), 'iv': g('iv'),
                         'item': g('heldItem'),
                         'moves': [x.strip() for x in mv.group(1).split(',')] if mv else None})
        parties[m.group(2)] = {'struct': m.group(1), 'mons': mons}
    tr = open(os.path.join(repo, 'src/data/trainers.h')).read()
    trainers = {}
    for k, b in re.findall(r'\[(TRAINER_\w+)\]\s*=\s*\{(.*?)\n    \}', tr, re.S):
        f = lambda p: (re.search(p, b) or [None, None])[1]
        party = f(r'\.party = \{\s*\.\w+ = (\w+)')
        trainers[k] = {'id': ids[k], 'class': f(r'trainerClass = (\w+)'), 'pic': f(r'trainerPic = (\w+)'),
                       'name': f(r'trainerName = _\("(.*?)"\)'), 'party_label': party,
                       'party': parties.get(party, {}).get('mons', []), 'block': b}
    return ids, trainers
