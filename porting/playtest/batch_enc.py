import sys, json, re, calendar, random, multiprocessing as mp, collections
sys.path.insert(0, __import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from enc import *
def crystal_grass_maps():
    # Crystal grass maps that resolve to a converted engine map, as (CRYSTAL_CONST, MAP_CONST).
    names=[]
    for f in ('johto_grass.asm','kanto_grass.asm'):
        names+=re.findall(r'def_grass_wildmons (\w+)',open(CRYSTAL+'/data/wild/'+f).read())
    src='#include "constants/map_groups.h"\n#include "crystal_map_ids.h"\n'+''.join(
        '#ifdef CRYSTAL_MAP_%s\nOK %s CRYSTAL_MAP_%s\n#endif\n'%(m,m,m) for m in names)
    out=subprocess.run(['cpp','-I',ROMDIR+'/include','-'],input=src,capture_output=True,text=True).stdout
    vals={}
    for l in open(ROMDIR+'/include/constants/map_groups.h'):
        m=re.match(r'#define (MAP_\w+)\s+\((\d+) \| \((\d+) << 8\)\)',l)
        if m: vals[(int(m.group(2)),int(m.group(3)))]=m.group(1)
    res=[]
    for l in out.splitlines():
        m=re.match(r'OK (\w+) \((\d+) \| \((\d+) << 8\)\)',l)
        if m: res.append((m.group(1),vals[(int(m.group(2)),int(m.group(3)))]))
    return res
def parse_grass():
    T={}
    for f in ('johto_grass.asm','kanto_grass.asm'):
        cur=None; times=[]; 
        for l in open(CRYSTAL+'/data/wild/'+f):
            l=l.split(';')[0].strip()
            m=re.match(r'def_grass_wildmons (\w+)',l)
            if m: cur=m.group(1); T[cur]={'rates':None,'mons':[]}; continue
            if cur is None: continue
            m=re.match(r'db (\d+) percent, (\d+) percent, (\d+) percent',l)
            if m: T[cur]['rates']=[int(x) for x in m.groups()]; continue
            m=re.match(r'db (\d+), (\w+)',l)
            if m: T[cur]['mons'].append((m.group(2),int(m.group(1))))
            if l=='end_grass_wildmons': cur=None
    for k,v in T.items():
        v['morn'],v['day'],v['nite']=v['mons'][0:7],v['mons'][7:14],v['mons'][14:21]
    # Radiant Crystal's deliberate slot changes (porting/crystal_wild/radiant_changes.py).
    sys.path.insert(0,ROMDIR+'/porting/crystal_wild')
    from radiant_changes import GRASS_CHANGES
    for const,periods,slot,sp,lv,old in GRASS_CHANGES:
        for per in periods:
            row=T[const][{'morning':'morn','day':'day','night':'nite'}[per]]
            assert row[slot][0]==old,(const,per,slot,row[slot])
            row[slot]=(sp,lv)
    return T
PROB=[30,30,20,10,5,4,1]
TIMES={'morn':7,'day':12,'nite':22}  # host hour; game shows hour-1
def norm(s): return re.sub(r'[^A-Z0-9]','',s.upper())
def work(args):
    wid,maps,n=args
    e=Emu(save=OUT+'/e%d.sav'%wid); res={}
    for cmap,emap in maps:
        cave=not cmap.startswith(('ROUTE','NATIONAL','RUINS_OF_ALPH_OUTSIDE'))
        want=(lambda b:b in (0x00,0x08,0x25,0x02,0x03)) if cave else (lambda b:b in (2,3))
        st=OUT+'/enc_%s.ss'%cmap
        pos=make_state(e,emap,want,st)
        r={'pos':pos}
        if pos:
            for tn,hh in TIMES.items():
                r[tn]=sample(e,st,calendar.timegm((2026,12,7,hh,0,0)),n)
        res[cmap]=r
        print(wid,cmap,pos,flush=True,file=sys.stderr)
    return res
if __name__=='__main__':
    maps=crystal_grass_maps(); n=int(sys.argv[1]); W=int(sys.argv[2]) if len(sys.argv)>2 else 4
    sel=sys.argv[3].split(',') if len(sys.argv)>3 else None
    if sel: maps=[m for m in maps if m[0] in sel]
    with mp.Pool(W) as p: rs=p.map(work,[(i,maps[i::W],n) for i in range(W)])
    res={}
    for r in rs: res.update(r)
    json.dump(res,open(OUT+'/enc_res2.json' if sel else OUT+'/enc_res.json','w'))
    G=parse_grass()
    for cmap,r in res.items():
        exp=G[cmap]
        print('==',cmap,'pos',r['pos'],'rates',exp['rates'])
        if not r['pos']: print('  NO TILE FOUND'); continue
        for tn in TIMES:
            obs=r[tn]; ok=[o for o in obs if o and o[0]]
            none=len(obs)-len(ok)
            expd=collections.Counter()
            for (s,l),p in zip(exp[tn],PROB): expd[(norm(s),l)]+=p
            got=collections.Counter((norm(o[0]),o[1]) for o in ok)
            bad={k:v for k,v in got.items() if k not in expd}
            tr=sum(1 for o in ok if o[3]&8)
            print('  %s n=%d none=%d trainer=%d hours=%s'%(tn,len(ok),none,tr,sorted(set(o[2] for o in ok))))
            if bad: print('   UNEXPECTED',bad)
            for k in sorted(expd,key=lambda k:-expd[k]):
                print('   %-14s L%-3d exp %3d%%  got %3d%%'%(k[0],k[1],expd[k],round(100*got[k]/max(1,len(ok)))))
