#!/usr/bin/env python3
"""Render metatiles of a tileset pair. usage: tsrender.py primary_dir secondary_dir out.png [which=sec|pri] [num_pri_tiles=512] [num_pri_pals=6/7] [scale]"""
import sys, struct, os
from PIL import Image, ImageDraw
def read_pal(p):
    if p.endswith('.pal'):
        l=open(p).read().split(); n=int(l[2]); v=list(map(int,l[3:3+n*3]))
        return [tuple(v[i:i+3]) for i in range(0,n*3,3)]
def load_pals(d, rng):
    out={}
    for i in rng:
        p=os.path.join(d,'palettes','%02d.pal'%i)
        if os.path.exists(p): out[i]=read_pal(p)
    return out
def tiles_px(d):
    im=Image.open(os.path.join(d,'tiles.png'))
    if im.mode!='P': raise SystemExit('not indexed '+d)
    return im
def render(pri, sec, which, npt, nps, cols=16):
    pim=tiles_px(pri); sim=tiles_px(sec) if sec else None
    pals={}; pals.update(load_pals(pri, range(0,nps))); 
    if sec: pals.update({k:v for k,v in load_pals(sec, range(nps,13)).items()})
    d = pri if which=='pri' else sec
    meta=open(os.path.join(d,'metatiles.bin'),'rb').read()
    n=len(meta)//16
    rows=(n+cols-1)//cols
    out=Image.new('RGB',(cols*16,rows*16),(255,0,255)); o=out.load()
    pp=pim.load(); sp=sim.load() if sim else None
    pw=pim.width//8; sw=sim.width//8 if sim else 1
    for m in range(n):
        ent=struct.unpack_from('<8H',meta,m*16)
        mx,my=(m%cols)*16,(m//cols)*16
        for layer in range(2):
            for q in range(4):
                v=ent[layer*4+q]; t=v&0x3FF; hf=v&0x400; vf=v&0x800; pal=v>>12
                if t<npt: src,w,tt=pp,pw,t
                else:
                    if sp is None: continue
                    src,w,tt=sp,sw,t-npt
                tx,ty=(tt%w)*8,(tt//w)*8
                P=pals.get(pal,[(255,0,255)]*16)
                for y in range(8):
                    for x in range(8):
                        sx=7-x if hf else x; sy=7-y if vf else y
                        try: ci=src[tx+sx,ty+sy]
                        except IndexError: ci=0
                        if ci==0:
                            if layer==0: o[mx+(q%2)*8+x,my+(q//2)*8+y]=P[0]
                            continue
                        o[mx+(q%2)*8+x,my+(q//2)*8+y]=P[ci]
    return out
if __name__=='__main__':
    pri,sec,outp=sys.argv[1],sys.argv[2],sys.argv[3]
    which=sys.argv[4] if len(sys.argv)>4 else 'sec'
    npt=int(sys.argv[5]) if len(sys.argv)>5 else 512
    nps=int(sys.argv[6]) if len(sys.argv)>6 else 6
    sc=int(sys.argv[7]) if len(sys.argv)>7 else 2
    im=render(pri, sec if sec!='-' else None, which, npt, nps)
    im=im.resize((im.width*sc,im.height*sc),Image.NEAREST)
    # grid labels
    im.save(outp); print(outp, im.size)
