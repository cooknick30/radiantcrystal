import json,re,sys,os,collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from emu import CRYSTAL

import crystal_data
CD=crystal_data.load(CRYSTAL)
exp={}
for c in CD:
    for t in c['trainers']: exp['%s,%s'%(c['class'],t['id'])]=(c,t)
def n(s): return re.sub(r'[^A-Z0-9]','',(s or '').upper())
r=json.load(open(sys.argv[1]))
bad=collections.Counter(); itemuse=collections.Counter(); sw=0
for x in r:
    c,t=exp[x['key']]
    en=[l for l in x['logs'] if l.startswith('  ENEMY')]
    got=[]
    for l in en:
        m=re.match(r'  ENEMY (\S+) L(\d+) item=(\S+) moves=(\S*) iv=(\[.*?\])',l)
        got.append((m.group(1),int(m.group(2)),m.group(3),m.group(4).split(','),json.loads(m.group(5))))
    if len(got)!=len(t['mons']): print('COUNT',x['key'],len(got),len(t['mons'])); bad['count']+=1; continue
    a,d,s,sp_=c['dvs']; hp=((a&1)<<3)|((d&1)<<2)|((s&1)<<1)|(sp_&1)
    for g,m in zip(got,t['mons']):
        if n(g[0])!=n(m['species']): print('SPECIES',x['key'],g[0],m['species']); bad['sp']+=1
        if g[1]!=m['level']: print('LEVEL',x['key'],g,m); bad['lv']+=1
        if m['item'] and n(g[2])!=n(m['item']): print('ITEM',x['key'],g[2],m['item']); bad['item']+=1
        if m['moves']:
            em=[n(v) for v in m['moves'] if v!='NO_MOVE']; gm=[n(v) for v in g[3] if v]
            if em!=gm: print('MOVES',x['key'],gm,em); bad['mv']+=1
        if g[4][:4]!=[hp,a,d,s] or g[4][4]!=sp_: print('DV',x['key'],g[4],(hp,a,d,s,sp_)); bad['dv']+=1
    for l in x['logs']:
        mm=re.search(r'got ¥(\d+) for winning',l)
        if mm:
            want=4*c['reward']*t['mons'][-1]['level']
            if int(mm.group(1))!=want: print('PRIZE',x['key'],mm.group(1),want); bad['prize']+=1
        mm=re.search(r'> (.*) used (POTION|SUPER POTION|HYPER POTION|MAX POTION|FULL RESTORE|FULL HEAL|X \w+|GUARD SPEC.|DIRE HIT|X ACCURACY)',l)
        if mm: itemuse[mm.group(2)]+=1
        if 'withdrew' in l: sw+=1
print(bad, itemuse, 'switches',sw)
