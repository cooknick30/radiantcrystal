import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from emu import *
_fresh = OUT + '/boot.sav'
if os.path.exists(_fresh):
    os.remove(_fresh)   # never boot into an old save's Continue
e=Emu(save=_fresh)
rev={}
for k,v in e.sym.items(): rev.setdefault(v,k)
last=None
for i in range(400):
    e.f(20); c=e.cb2()
    if c!=last: print(i,rev.get(c,hex(c))); last=c
    if c==e.sym['CB2_Overworld']:
        e.f(120); break
    e.press('A' if i%5 else 'START')
e.shot(OUT+'/boot.png'); e.ss(OW_STATE)
print('player party count', e.r8(e.sym['gPlayerPartyCount']) if 'gPlayerPartyCount' in e.sym else '?')
