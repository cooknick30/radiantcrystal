#!/usr/bin/env python3
"""maprender.py repo LayoutName out.png [scale]  -- renders a layout with its primary+secondary tilesets (bottom+top layers)"""
import sys, json, os, struct, re
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from tsrender import load_pals, tiles_px
from PIL import Image
def tsdir(repo, label):
    camel=label[len('gTileset_'):].replace('Recolored','')
    for f in ('data/tilesets/graphics.inc','src/graphics.c','src/data/tilesets/graphics.h'):
        p=os.path.join(repo,f)
        if not os.path.exists(p): continue
        gfx=open(p).read()
        m=re.search(r'gTilesetTiles_'+camel+r'(::|\[\])',gfx)
        if m: return os.path.join(repo, os.path.dirname(gfx[m.start():].split('"')[1]))
    raise SystemExit('no dir for '+label)
def mdir(repo,label):
    camel=label[len('gTileset_'):].replace('Recolored','')
    for f in ('data/tilesets/metatiles.inc','src/data/tilesets/metatiles.h'):
        p=os.path.join(repo,f)
        if not os.path.exists(p): continue
        t=open(p).read()
        m=re.search(r'gMetatiles_'+camel+r'(::|\[\])',t)
        if m: return os.path.join(repo, os.path.dirname(t[m.start():].split('"')[1]))
    return tsdir(repo,label)
def palsrc(repo,label):
    camel=label[len('gTileset_'):].replace('Recolored','')
    gfx=open(os.path.join(repo,'data/tilesets/graphics.inc')).read()
    i=gfx.index(f'gTilesetPalettes_{camel}::')
    blk=gfx[i:].split('\n\n')[0] if '\n\n' in gfx[i:] else gfx[i:]
    return re.findall(r'"([^"]+)"',blk)
def render_map(repo, name, blk=None, raw=None):
    """raw=(bytes, W, H): render that grid of metatile ids with the layout's tilesets."""
    fm=open(os.path.join(repo,'include/fieldmap.h')).read()
    NPT=int(re.search(r'NUM_TILES_IN_PRIMARY\s+(\d+)',fm).group(1)); NPP=int(re.search(r'NUM_PALS_IN_PRIMARY\s+(\d+)',fm).group(1)); NPM=int(re.search(r'NUM_METATILES_IN_PRIMARY\s+(\d+)',fm).group(1))
    L=json.load(open(os.path.join(repo,'data/layouts/layouts.json')))['layouts']
    lay=next(l for l in L if l and l['name']==name)
    W,H=lay['width'],lay['height']
    if raw is not None: W,H=raw[1],raw[2]
    pd,sd=tsdir(repo,lay['primary_tileset']),tsdir(repo,lay['secondary_tileset'])
    pm,sm=mdir(repo,lay['primary_tileset']),mdir(repo,lay['secondary_tileset'])
    # palettes: use files listed in graphics.inc
    pals={}
    pals.update(load_pals(pd,range(0,NPP))); pals.update(load_pals(sd,range(NPP,13)))
    pim=tiles_px(pd).load(); sim=tiles_px(sd).load()
    pw=tiles_px(pd).width//8; sw=tiles_px(sd).width//8
    pmeta=open(os.path.join(pm,'metatiles.bin'),'rb').read(); smeta=open(os.path.join(sm,'metatiles.bin'),'rb').read()
    grid=raw[0] if raw is not None else open(os.path.join(repo,blk or lay['blockdata_filepath']),'rb').read()
    out=Image.new('RGB',(W*16,H*16)); o=out.load()
    for my in range(H):
        for mx in range(W):
            (e,)=struct.unpack_from('<H',grid,(my*W+mx)*2); mid=e&0x3FF
            meta,idx=(pmeta,mid) if mid<NPM else (smeta,mid-NPM)
            if idx*16+16>len(meta): continue
            ent=struct.unpack_from('<8H',meta,idx*16)
            for layer in range(2):
                for q in range(4):
                    v=ent[layer*4+q]; t=v&0x3FF; hf=v&0x400; vf=v&0x800; pal=v>>12
                    src,w,tt=(pim,pw,t) if t<NPT else (sim,sw,t-NPT)
                    tx,ty=(tt%w)*8,(tt//w)*8; P=pals.get(pal,[(255,0,255)]*16)
                    for y in range(8):
                        for x in range(8):
                            try: ci=src[tx+(7-x if hf else x),ty+(7-y if vf else y)]
                            except IndexError: ci=0
                            if ci==0:
                                if layer==0: o[mx*16+(q%2)*8+x,my*16+(q//2)*8+y]=P[0]
                                continue
                            o[mx*16+(q%2)*8+x,my*16+(q//2)*8+y]=P[ci]
    return out
if __name__=='__main__':
    repo,name,outp=sys.argv[1:4]; sc=int(sys.argv[4]) if len(sys.argv)>4 else 1
    im=render_map(repo,name); im.resize((im.width*sc,im.height*sc),Image.NEAREST).save(outp); print(outp,im.size)
