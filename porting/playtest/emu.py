import subprocess, struct, os, sys
HERE=os.path.dirname(os.path.abspath(__file__))
# ROM_DIR points the harness at another checkout's build (e.g. an older release).
ROMDIR=os.path.abspath(os.environ.get('ROM_DIR') or os.path.join(HERE,'..','..'))
OUT=os.environ.get('PLAYTEST_OUT',os.path.join(HERE,'out')); os.makedirs(OUT,exist_ok=True)
# Save states only load in the emulator that made them, so name them per host.
SS_TAG='' if os.environ.get('EMU_HOST','h')=='h' else '_'+os.environ['EMU_HOST']
OW_STATE=os.path.join(OUT,'ow%s.ss'%SS_TAG)   # made by boot.py: new game, standing in the player's room
CRYSTAL=os.environ.get('POKECRYSTAL',os.path.normpath(os.path.join(ROMDIR,'..','pokecrystal')))
sys.path.insert(0,os.path.join(ROMDIR,'porting','crystal_trainers'))
KEYS={'A':1,'B':2,'SELECT':4,'START':8,'RIGHT':0x10,'LEFT':0x20,'UP':0x40,'DOWN':0x80,'R':0x100,'L':0x200}
def load_syms(elf):
    out=subprocess.run(['arm-none-eabi-nm',elf],capture_output=True,text=True).stdout
    s={}
    for l in out.splitlines():
        p=l.split()
        if len(p)==3: s[p[2]]=int(p[0],16)
    return s
class Emu:
    def __init__(self,rom=ROMDIR+'/CrystalDust_legacy.gba',save=OUT+'/test.sav'):
        # EMU_HOST=hr runs the same protocol on a libretro core (VBA-M, see hr.c)
        host=os.environ.get('EMU_HOST','h')
        self.p=subprocess.Popen([os.path.join(HERE,host),rom,save],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True)
        self.sym=load_syms(rom.replace('.gba','.elf'))
    def cmd(self,c):
        self.p.stdin.write(c+'\n');self.p.stdin.flush()
        return self.p.stdout.readline().strip()
    def f(self,n=1,*keys):
        m=0
        for k in keys: m|=KEYS[k]
        return self.cmd('f %d %x'%(n,m))
    def press(self,k,hold=2,after=8):
        self.f(hold,k); self.f(after)
    def r(self,a,n):
        if isinstance(a,str): a=self.sym[a]
        return bytes.fromhex(self.cmd('r %x %d'%(a,n)))
    def r8(self,a): return self.r(a,1)[0]
    def r16(self,a): return struct.unpack('<H',self.r(a,2))[0]
    def r32(self,a): return struct.unpack('<I',self.r(a,4))[0]
    def w(self,a,b):
        if isinstance(a,str): a=self.sym[a]
        return self.cmd('w %x %s'%(a,b.hex()))
    def w8(self,a,v): self.w(a,bytes([v]))
    def w16(self,a,v): self.w(a,struct.pack('<H',v))
    def w32(self,a,v): self.w(a,struct.pack('<I',v))
    def shot(self,p):
        tmp=OUT+'/_s%d.ppm'%os.getpid(); self.cmd('shot '+tmp)
        from PIL import Image
        Image.open(tmp).save(p); os.remove(tmp)
    def ss(self,p): return self.cmd('ss '+p)
    def ls(self,p): return self.cmd('ls '+p)
    def time(self,t): return self.cmd('time %d'%t)
    def quit(self):
        self.p.stdin.write('q\n'); self.p.stdin.flush(); self.p.wait(30)
    def cb2(self): return self.r32(self.sym['gMain']+4)&~1
    def name(self,addr):
        best=None
        for k,v in self.sym.items():
            if v==addr: return k
        return hex(addr)

SCRIPT_ADDR=0x0203F000
def asm_script(body, addr=SCRIPT_ADDR):
    import tempfile
    hdr=[l for l in open(ROMDIR+'/data/event_scripts.s').read().split('.section')[0].splitlines() if l.startswith('#include') or l.strip().startswith('.include')]
    src='\n'.join(hdr)+'\n\t.section .text\n\t.global TestScript\nTestScript:\n'+body+'\n'
    # the linked t.elf is ~2 MB and a long run assembles tens of thousands of
    # scripts: remove the folder each time, or /tmp fills the disk
    with tempfile.TemporaryDirectory() as d:
        with open(d+'/t.s','w') as f: f.write(src)
        cmd=f"cd {ROMDIR} && tools/preproc/preproc {d}/t.s charmap.txt | arm-none-eabi-cpp -I include - | arm-none-eabi-as -mcpu=arm7tdmi --defsym MODERN=0 -o {d}/t.o && arm-none-eabi-ld -Ttext=0x{addr:x} --just-symbols={ROMDIR}/CrystalDust_legacy.elf -o {d}/t.elf {d}/t.o && arm-none-eabi-objcopy -O binary -j .text {d}/t.elf {d}/t.bin"
        r=subprocess.run(cmd,shell=True,capture_output=True,text=True)
        if r.returncode: raise RuntimeError(r.stderr[-3000:])
        with open(d+'/t.bin','rb') as f: return f.read()

def run_script(e, body):
    b=asm_script(body)
    e.w(SCRIPT_ADDR,b)
    c1=e.sym['sScriptContext1']
    e.w8(c1,0); e.w8(c1+1,1); e.w32(c1+8,SCRIPT_ADDR)
    e.w8(e.sym['sScriptContext1Status'],0)
    e.w8(e.sym['sScriptContext2Enabled'],1)

import re
_CH=None
def charmap():
    global _CH
    if _CH: return _CH
    _CH={}
    for l in open(ROMDIR+'/charmap.txt',encoding='utf-8'):
        m=re.match(r"^'(.+?)'\s*=\s*([0-9A-Fa-f]{2})\s*(@.*)?$",l.strip())
        if m and int(m.group(2),16) not in _CH: _CH[int(m.group(2),16)]=m.group(1)
    _CH[0xFE]='\\n'; _CH[0xFA]='\\l'; _CH[0xFB]='\\p'
    return _CH
def decode(b):
    ch=charmap(); s=''
    i=0
    while i<len(b):
        c=b[i]
        if c==0xFF: break
        if c==0xFC: s+='{FC%02x}'%b[i+1]; i+=2; continue
        if c==0xFD: s+='{V%02x}'%b[i+1]; i+=2; continue
        s+=ch.get(c,'?'); i+=1
    return s.replace("\\'","'")

SUBORDER=["GAEM","GAME","GEAM","GEMA","GMAE","GMEA","AGEM","AGME","AEGM","AEMG","AMGE","AMEG",
"EGAM","EGMA","EAGM","EAMG","EMGA","EMAG","MGAE","MGEA","MAGE","MAEG","MEGA","MEAG"]
def decode_mon(raw):
    pid,otid=struct.unpack('<II',raw[0:8])
    if pid==0 and otid==0: return None
    key=pid^otid
    enc=raw[32:80]
    dec=b''.join(struct.pack('<I',struct.unpack('<I',enc[i:i+4])[0]^key) for i in range(0,48,4))
    order=SUBORDER[pid%24]
    sub={order[i]:dec[i*12:(i+1)*12] for i in range(4)}
    species,item=struct.unpack('<HH',sub['G'][0:4])
    moves=struct.unpack('<4H',sub['A'][0:8])
    ivs=struct.unpack('<I',sub['M'][4:8])[0]
    iv=[(ivs>>(5*k))&31 for k in range(6)]
    level=raw[84]; hp,maxhp=struct.unpack('<HH',raw[86:90])
    return dict(species=species,item=item,moves=moves,level=level,hp=hp,maxhp=maxhp,iv=iv,pid=pid,egg=bool(ivs>>30&1))

_CONSTS={}
def consts(path,prefix):
    key=(path,prefix)
    if key in _CONSTS: return _CONSTS[key]
    d={}
    vals={}
    for l in open(ROMDIR+'/'+path):
        m=re.match(r'#define\s+('+prefix+r'\w+)\s+(.+?)\s*(//.*)?$',l)
        if m:
            name,v=m.group(1),m.group(2).strip()
            try: val=int(v,0)
            except: 
                try: val=eval(re.sub(r'\b('+prefix+r'\w+)\b',lambda mm:str(vals.get(mm.group(1),'None')),v))
                except: continue
            if not isinstance(val,int): continue
            vals[name]=val
            d.setdefault(val,name)
    _CONSTS[key]=(d,vals)
    return d,vals
def sp(n): return consts('include/constants/species.h','SPECIES_')[0].get(n,n)
def mv(n): return consts('include/constants/moves.h','MOVE_')[0].get(n,n)
def it(n): return consts('include/constants/items.h','ITEM_')[0].get(n,n)
