#!/usr/bin/env python3
# Usage: python3 porting/qol/move_category_icons.py graphics/interface
# Generates the physical/special/status icons as two indexed PNGs whose
# palette indices match the battle move-info window (BG palette 5, with
# colors 5-10 loaded by the game) and the summary screen's POWER/ACCURACY
# window (BG palette 6).
import math, sys
from PIL import Image
W,H=16,12
def art(kind):
    g=[['.']*W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            corner=(x in (0,W-1)) and (y in (0,H-1))
            if corner: continue
            edge = x in (0,W-1) or y in (0,H-1)
            # rounded corners: pixel diagonal to corner is outline
            if (x in (1,W-2) and y in (1,H-2)): g[y][x]='o'; continue
            if edge: g[y][x]='o'; continue
            cx,cy=(W-1)/2,(H-1)/2
            dx,dy=x-cx,y-cy; d=math.hypot(dx,dy)
            if kind=='phys':
                c='r'
                if d<=1.6: c='w'
                elif d<=2.6: c='y'
                elif d<=4.6 and (abs(dx)<0.6 or abs(dy)<0.6 or abs(abs(dx)-abs(dy))<0.6): c='y'
            elif kind=='spec':
                c='b'
                if d<=1.0: c='w'
                elif 1.9<=d<=2.6: c='l'
                elif 3.5<=d<=4.2: c='l'
            else:
                c='g'
                if d<=3.9:
                    c='w' if dx<0 else 'd'
                    if 1.0<=math.hypot(dx+1.6,dy)<=1.0+0.01: pass
                    if math.hypot(dx-1.9,dy)<=0.8: c='w'
                    if math.hypot(dx+1.9,dy)<=0.8: c='d'
            g[y][x]=c
    return g
kinds=['phys','spec','stat']
# logical colour -> (index, rgb) per variant
battle={'.':(0,(0,0,0)),
 'phys':{'o':(2,(128,0,0)),'r':(5,(232,72,32)),'y':(6,(248,216,72)),'w':(14,(248,248,248))},
 'spec':{'o':(10,(56,56,72)),'b':(7,(48,96,208)),'l':(8,(144,200,248)),'w':(14,(248,248,248))},
 'stat':{'o':(10,(56,56,72)),'g':(9,(152,152,160)),'d':(10,(56,56,72)),'w':(14,(248,248,248))}}
summary={'.':(0,None),
 'phys':{'o':(10,(184,88,80)),'r':(5,(224,8,0)),'y':(6,(248,184,112)),'w':(3,(248,248,248))},
 'spec':{'o':(1,(0,0,0)),'b':(8,(0,136,184)),'l':(7,(64,200,248)),'w':(3,(248,248,248))},
 'stat':{'o':(4,(96,96,96)),'g':(2,(208,208,200)),'d':(4,(96,96,96)),'w':(3,(248,248,248))}}
def build(m, basepal, out):
    img=Image.new('P',(16,48),0)
    pal=list(basepal)
    for i,k in enumerate(kinds):
        g=art(k)
        for y in range(H):
            for x in range(W):
                c=g[y][x]
                if c=='.': continue
                idx,rgb=m[k][c]
                img.putpixel((x,i*16+2+y),idx)
                pal[idx]=rgb
    flat=[v for rgb in pal for v in rgb]
    img.putpalette(flat)
    img.save(out)
# base palettes as read from the running game
b5=[(0,0,0),(248,0,0),(128,0,0),(248,160,96),(128,80,48),(0,0,0),(0,0,0),(0,0,0),(0,0,0),(0,0,0),(0,0,0),(216,216,216),(72,72,72),(72,72,72),(248,248,248),(208,208,200)]
def bgr(c): return ((c&31)*8,((c>>5)&31)*8,((c>>10)&31)*8)
s6=[bgr(int(h,16)) for h in '36cc 0 675a 7fff 318c 43c 3aff 7f28 5e20 4a7f 2977 7fd1 6a83 5aff 35da 0'.split()]
build(battle,b5,sys.argv[1]+'/move_category_battle.png')
build(summary,s6,sys.argv[1]+'/move_category_summary.png')
for k in kinds:
    print(k); print('\n'.join(''.join(r) for r in art(k)))
