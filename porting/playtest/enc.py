import sys, random, collections, json
sys.path.insert(0, __import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from battle import *
def layout_info(e):
    bl=e.r('gBackupMapLayout',12); w,h,mp=struct.unpack('<iiI',bl)
    grid=struct.unpack('<%dH'%(w*h),e.r(mp,2*w*h))
    lay=e.r32(e.sym['gMapHeader']); L=e.r(lay,0x18)
    prim,sec=struct.unpack('<II',L[0x10:0x18])
    pa=e.r32(prim+0x10); sa=e.r32(sec+0x10)
    def beh(mt):
        if mt<640: return e.r16(pa+2*mt)&0xff
        return e.r16(sa+2*(mt-640))&0xff
    cache={}
    def B(x,y):
        v=grid[x+y*w]; mt=v&0x3ff; col=(v>>10)&3
        if mt not in cache: cache[mt]=beh(mt)
        return cache[mt],col
    return w,h,B
def player_pos(e):
    # player object is gObjectEvents[gPlayerAvatar.objectEventId]; assume slot found by isPlayer flag
    for i in range(16):
        o=e.r(e.sym['gObjectEvents']+0x24*i,0x24)
        if o[0]&1 and o[0x5] in (0xFF,) or (o[2]&1):
            pass
    pa=e.sym['gPlayerAvatar'] if 'gPlayerAvatar' in e.sym else None
    oid=e.r8(pa+5)
    o=e.r(e.sym['gObjectEvents']+0x24*oid,0x24)
    x,y=struct.unpack('<hh',o[0x10:0x14])
    return x,y
def warp(e,mapc,x,y):
    run_script(e,'\twarp %s, 255, %d, %d\n\twaitstate\n\tend\n'%(mapc,x,y))
    for i in range(40):
        e.f(10)
        if e.cb2()==e.sym['CB2_Overworld'] and i>5 and not e.r8(e.sym['sScriptContext2Enabled']): break
    e.f(30)
def find_pair(e,want):
    w,h,B=layout_info(e)
    px,py=player_pos(e)
    cands=[]
    for y in range(7,h-7):
        for x in range(7,w-8):
            b1,c1=B(x,y); b2,c2=B(x+1,y)
            if c1==0 and c2==0 and want(b1) and want(b2):
                cands.append((abs(x-px)+abs(y-py),x-7,y-7))
    cands.sort()
    return cands

def make_state(e,mapc,want,path,x0=None,y0=None,species='SPECIES_TYPHLOSION',lv=50):
    e.ls(OW_STATE); e.f(5)
    run_script(e,'\tgivemon %s, %d, ITEM_NONE\n\treleaseall\n\tend\n'%(species,lv)); e.f(30)
    warp(e,mapc,x0 if x0 is not None else 5,y0 if y0 is not None else 5)
    c=find_pair(e,want)
    if not c: return None
    _,x,y=c[0]
    e.ls(OW_STATE); e.f(5)
    run_script(e,'\tgivemon %s, %d, ITEM_NONE\n\treleaseall\n\tend\n'%(species,lv)); e.f(30)
    warp(e,mapc,x,y)
    e.ss(path)
    return (x,y)
def sample(e,state,unix,n,maxsteps=400):
    out=[]
    for k in range(n):
        e.time(unix); e.ls(state); e.time(unix)
        e.w('gRngValue',struct.pack('<I',random.getrandbits(32)))
        e.w('gEnemyParty',bytes(100))
        got=None
        for s in range(maxsteps):
            d='LEFT' if s%2==0 else 'RIGHT'
            e.f(18,d)
            if e.cb2()!=e.sym['CB2_Overworld'] or e.r32('gBattleTypeFlags'):
                e.f(2)
                m=decode_mon(e.r('gEnemyParty',100))
                tf=e.r32('gBattleTypeFlags')
                lt=e.r('gLocalTime',8)
                got=(sp(m['species'])[8:] if m else None, m['level'] if m else None, lt[2], tf)
                break
        out.append(got)
    return out
