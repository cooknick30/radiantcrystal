# usage: nav.py in.ss out.ss keyseq...   keys: A,B,UP,DOWN,LEFT,RIGHT,START,SELECT, wN (wait N frames), shot
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from battle import *
e=Emu(save=OUT+'/nav.sav'); e.ls(sys.argv[1]); e.f(1)
n=0
for k in sys.argv[3:]:
    if k.startswith('w'): e.f(int(k[1:]))
    elif k=='shot': e.shot(OUT+'/nav%d.png'%n); n+=1
    elif k.startswith('script:'): run_script(e,open(k[7:]).read())
    else: e.press(k,2,12)
e.f(10); e.shot(OUT+'/nav.png'); e.ss(sys.argv[2])
print(decode(e.r('gStringVar4',120)))
