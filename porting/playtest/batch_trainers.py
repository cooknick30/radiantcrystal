import sys, os, json, multiprocessing as mp, re, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from battle import *
import crystal_data
CD=crystal_data.load(CRYSTAL)
IDS=json.load(open(ROMDIR+'/porting/crystal_trainers/trainer_ids.json'))
def norm(s): return re.sub(r'[^A-Z0-9]','',s.upper().replace('SPECIES_','').replace('ITEM_',''))
LVADD=int(__import__('os').environ.get('LVADD','5'))
JOBS=[]
for c in CD:
    for t in c['trainers']:
        key='%s,%s'%(c['class'],t['id'])
        JOBS.append(dict(key=key,tid=IDS[key],mons=t['mons'],dvs=c['dvs'],reward=c['reward'],cls=c['class'],items=c['items']))
def work(args):
    wid,jobs,species=args
    e=Emu(save=OUT+'/w%d.sav'%wid); res=[]
    for j in jobs:
        e.ls(OW_STATE); e.f(3)
        lv=min(100,max(m['level'] for m in j['mons'])+LVADD)
        logs=[]
        try:
            run_script(e, trainer_script(j['tid'],[(species,lv)]))
        except Exception as ex:
            res.append(dict(j,err='asm '+str(ex)[:300])); continue
        out=run_battle(e,maxframes=60*60*8,log=logs.append)
        en=[]
        for l in logs:
            if l.startswith('  ENEMY'): en.append(l)
        res.append(dict(key=j['key'],tid=j['tid'],outcome=out,logs=logs,frames=0))
        print(wid,j['key'],out,flush=True,file=sys.stderr)
    return res
if __name__=='__main__':
    species=sys.argv[1] if len(sys.argv)>1 else 'SPECIES_TYPHLOSION'
    lim=int(sys.argv[2]) if len(sys.argv)>2 else len(JOBS)
    jobs=JOBS[:lim]; n=4
    chunks=[(i,jobs[i::n],species) for i in range(n)]
    with mp.Pool(n) as p: allres=sum(p.map(work,chunks),[])
    json.dump(allres,open(OUT+'/trainers_%s.json'%species,'w'),indent=1)
    print('done',len(allres))
