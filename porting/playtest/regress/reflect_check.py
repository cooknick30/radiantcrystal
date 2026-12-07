"""Look at the player's reflection everywhere it appears outdoors.

    python3 porting/playtest/regress/reflect_check.py [MAP_X,MAP_Y]

The reflection is a sprite drawn under the water's top layer, so a shore rim
or bank drawn on the wrong layer cuts it off (only visible in the game). For
each outdoor map, stand on up to 8 walkable tiles (spread out) whose tile
below is reflective water, face down, and crop the player and reflection.
Crops go into one sheet per map in out/regress/<emu>/reflect/; each crop is
shown with and without the player so the cut is easy to see.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.dirname(HERE))
import mapdata as MD
from PIL import Image
from night_check import OUTDOOR

EMU_NAME = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
REG = os.path.join(os.environ.get('PLAYTEST_OUT', os.path.join(os.path.dirname(HERE), 'out')), 'regress', EMU_NAME)
OUTD = os.path.join(REG, 'reflect')
os.makedirs(OUTD, exist_ok=True)
REFLECTIVE = {v for k, v in MD.MB.items() if k in ('MB_POND_WATER', 'MB_PUDDLE', 'MB_SOOTOPOLIS_DEEP_WATER', 'MB_REFLECTION_UNDER_BRIDGE', 'MB_ICE', 'MB_SHALLOW_WATER')}


def main():
    from emu import Emu
    from enc import warp
    from kanto import base, UNIX, map_name, face, step, pos
    from walk_shots import set_invisible
    only = [a for a in sys.argv[1:] if a.startswith('MAP_')]
    only = set(','.join(only).split(',')) if only else None
    M = MD.maps()
    e = Emu()
    base(e)
    e.time(UNIX + 3600 * 9)
    tmp = os.path.join(OUTD, '_t%d.png' % os.getpid())
    for mid in sorted(MD.reachable()):
        m = M[mid]
        L = m['layout_obj']
        if (only and mid not in only) or (not only and m.get('map_type') not in OUTDOOR) or not L.blocks:
            continue
        cand = [(x, y) for y in range(L.h - 1) for x in range(L.w)
                if not L.collision(x, y) and L.behavior(x, y) not in REFLECTIVE and L.behavior(x, y) not in MD.WATER
                and L.behavior(x, y + 1) in REFLECTIVE]
        if not cand:
            continue
        pick = cand[::max(1, len(cand) // 8)][:8]
        crops = []
        for x, y in pick:
            # the reflection starts on a step, so walk onto the tile
            for dx, dy, d in ((0, -1, 'DOWN'), (-1, 0, 'RIGHT'), (1, 0, 'LEFT')):
                if not L.collision(x + dx, y + dy) and L.behavior(x + dx, y + dy) not in MD.WATER:
                    break
            else:
                continue
            warp(e, mid, x + dx, y + dy)
            e.f(120)
            if map_name(e) != mid:
                continue
            step(e, d); step(e, d) if pos(e) != (x, y) else None
            if pos(e) != (x, y):
                continue
            face(e, 'DOWN'); e.f(30)
            e.shot(tmp); a = Image.open(tmp).convert('RGB').crop((88, 40, 152, 120))
            set_invisible(e, True); e.f(3)
            e.shot(tmp); b = Image.open(tmp).convert('RGB').crop((88, 40, 152, 120))
            set_invisible(e, False); e.f(3)
            c = Image.new('RGB', (132, 80), (255, 255, 255)); c.paste(a, (0, 0)); c.paste(b, (68, 0))
            crops.append(c)
        if crops:
            s = Image.new('RGB', (140 * 4, 88 * ((len(crops) + 3) // 4)), (40, 40, 40))
            for i, c in enumerate(crops):
                s.paste(c, ((i % 4) * 140, (i // 4) * 88))
            s.resize((s.width * 2, s.height * 2), Image.NEAREST).save(os.path.join(OUTD, mid + '.png'))
            print(mid, len(crops), flush=True)
    e.quit()


if __name__ == '__main__':
    main()
