import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from emu import *
def _player_ctl(name):
    # the player's battle controller (battle_controller_player.c) has the lowest address
    out=subprocess.run(['arm-none-eabi-nm',ROMDIR+'/CrystalDust_legacy.elf'],capture_output=True,text=True).stdout
    return min(int(l.split()[0],16) for l in out.splitlines() if l.endswith(' '+name))
F_ACTION=_player_ctl('HandleInputChooseAction'); F_MOVE=_player_ctl('HandleInputChooseMove')
def party(e,sym='gEnemyParty',n=6):
    raw=e.r(sym,100*n); out=[]
    for i in range(n):
        m=decode_mon(raw[i*100:(i+1)*100])
        if m: out.append(m)
    return out
def _nm(v,n): return v[n:] if isinstance(v,str) else str(v)
def fmt(m): return '%s L%d item=%s moves=%s iv=%s hp=%d/%d'%(_nm(sp(m['species']),8),m['level'],_nm(it(m['item']),5),','.join(_nm(mv(x),5) for x in m['moves'] if x),m['iv'],m['hp'],m['maxhp'])
_MOVES={}
def move_power(e,m):
    if m not in _MOVES: _MOVES[m]=e.r(e.sym['gBattleMoves']+12*m,12)
    return _MOVES[m][1]
def best_move(e,turn):
    bm=e.r('gBattleMons',0x58)
    moves=struct.unpack('<4H',bm[0x0C:0x14]); pp=bm[0x24:0x28]
    best=0;bs=-1
    for i in range(4):
        if moves[i] and pp[i]:
            p=move_power(e,moves[i])
            if p>bs: bs=p;best=i
    return best
def run_battle(e, maxframes=60*60*10, movepick=None, log=print, shots=None):
    ow=e.sym['CB2_Overworld']; started=False; last=''; fr=0; turn=0
    ctl=e.sym['gBattlerControllerFuncs']; ds=e.sym['gDisplayedStringBattle']
    enemy_logged=False
    mvtries=0; lastmv=-1
    while fr<maxframes:
        e.f(4); fr+=4
        cb=e.cb2()
        if not started and e.r32('gBattleTypeFlags') and cb!=ow: started=True
        if started and not enemy_logged and e.r8(e.sym['gBattlersCount'])>=2:
            ps=party(e)
            if ps and ps[0]['maxhp']:
                enemy_logged=True
                for m in ps: log('  ENEMY '+fmt(m))
        if started and cb==ow:
            return e.r8('gBattleOutcome')
        s=decode(e.r(ds,200))
        if s!=last and s.strip():
            log('  > '+s.replace('\\n',' ').replace('\\l',' ').replace('\\p',' ')); last=s
        f0=e.r32(ctl)&~1
        if cb==e.sym.get('CB2_UpdatePartyMenu'):
            # our lead fainted: point the cursor at a healthy party member, SHIFT
            act=e.r8(e.sym['gBattlerPartyIndexes'])
            pp=e.sym['gPlayerParty']
            ok=[i for i in range(6) if i!=act and e.r16(pp+100*i+86)>0 and e.r8(pp+100*i+84)>0]
            if ok:
                e.w8(e.sym['gPartyMenu']+9,ok[0])
            e.press('A',2,20); e.press('A',2,20)
            continue
        if cb==e.sym.get('CB2_UpdateSummaryScreen') or cb==e.sym.get('CB2_InitSummaryScreen'):
            e.press('B',2,20)
            continue
        if f0==F_ACTION:
            turn+=1
            e.w8('gActionSelectionCursor',0)
            e.press('A')
        elif f0==F_MOVE:
            mvtries=mvtries+1 if lastmv==turn else 0; lastmv=turn
            slot=((movepick or best_move)(e,turn)+mvtries)%4
            e.w8('gMoveSelectionCursor',slot)
            e.press('A')
        else:
            e.f(2,'A')
    return None
def trainer_script(tid, mons, extra=''):
    s=''.join('\tgivemon %s, %d, %s\n'%(m[0],m[1],m[2] if len(m)>2 else 'ITEM_NONE') for m in mons)
    return s+extra+'\ttrainerbattle_no_intro %s, TLose\n\treleaseall\n\tend\nTLose:\n\t.string "LOST$"\n'%tid
