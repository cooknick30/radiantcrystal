"""Grass that hides the player must be the grass drawn on the map. Crystal's
National Park has "long grass" squares; they are drawn as FireRed's tall grass,
so they must behave as tall grass (Emerald's long grass draws a different,
striped grass over the player's legs).

- no converted layout holds a long-grass square (read from data/, no emulator);
- standing in the park's grass shows the tall-grass effect and no long-grass one,
  in the Bug Contest's copy of the park too;
- a wild Pokémon still turns up there;
- save in the grass, reset, Continue: same square, same grass.

    python3 porting/playtest/regress/park_grass.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/park_grass.py
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from emu import *  # noqa: E402,F401
from enc import warp, layout_info  # noqa: E402
from kanto import base, UNIX, pos, map_name, walk, script  # noqa: E402
import endgame as EG  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
SHOTS = os.path.join(OUT, 'regress', EMU, 'park_grass')
os.makedirs(SHOTS, exist_ok=True)
MB_TALL_GRASS, LONG = 2, (3, 5, 9)     # long grass and its top / south edges
SPRITE, TEMPLATE, IN_USE = 0x48, 0x18, 0x42
fails = []


def check(what, ok, got=''):
    print(('ok   ' if ok else 'FAIL ') + what + (' (%s)' % (got,) if got else ''), flush=True)
    if not ok:
        fails.append(what)


def long_grass_in_data():
    """(layout, count) for every Crystal layout with long-grass squares."""
    root = ROMDIR + '/'
    dirs = {}
    for kind in ('primary', 'secondary'):
        for d in os.listdir(root + 'data/tilesets/' + kind):
            dirs[d.replace('_', '')] = 'data/tilesets/%s/%s' % (kind, d)
    attrs = {}

    def attr(name):
        if name not in attrs:
            b = open(root + dirs[name[len('gTileset_'):].lower()] + '/metatile_attributes.bin', 'rb').read()
            attrs[name] = struct.unpack('<%dH' % (len(b) // 2), b)
        return attrs[name]
    found = []
    for lay in json.load(open(root + 'data/layouts/layouts.json'))['layouts']:
        if not lay or 'crystal' not in lay.get('secondary_tileset', '').lower() + lay.get('primary_tileset', '').lower():
            continue
        p, s = attr(lay['primary_tileset']), attr(lay['secondary_tileset'])
        m = open(root + lay['blockdata_filepath'], 'rb').read()
        n = 0
        for (v,) in struct.iter_unpack('<H', m):
            mt = v & 0x3FF
            a = p[mt] if mt < 640 and mt < len(p) else s[mt - 640] if 640 <= mt < 640 + len(s) else 0
            n += (a & 0xFF) in LONG
        if n:
            found.append((lay['id'], n))
    return found


def effects(e):
    """How many tall-grass and long-grass effect sprites are alive."""
    tall = long = 0
    for i in range(64):
        s = e.sym['gSprites'] + SPRITE * i
        if e.r8(s + IN_USE) & 1:
            t = e.r32(s + TEMPLATE)
            tall += t == e.sym['gFieldEffectObjectTemplate_TallGrass']
            long += t == e.sym['gFieldEffectObjectTemplate_LongGrass']
    return tall, long


def main():
    found = long_grass_in_data()
    check('no Crystal layout has long-grass squares', not found, found[:5])
    e = Emu(save=os.path.join(OUT, 'park_grass.sav'))
    base(e)
    e.time(UNIX)
    for m in ('MAP_NATIONAL_PARK', 'MAP_NATIONAL_PARK_BUG_CATCHING_CONTEST'):
        warp(e, m, 14, 6)
        script(e, '\tsetvar VAR_REPEL_STEP_COUNT, 250\n\tend\n')
        e.f(20)
        w, h, B = layout_info(e)
        behs = sorted({B(x, y)[0] for y in range(7, h - 7) for x in range(7, w - 8)} & set((MB_TALL_GRASS,) + LONG))
        check('%s: its grass is tall grass' % m, behs == [MB_TALL_GRASS], behs)
        walk(e, 'RIGHT', 2)
        e.f(30)
        check('%s: standing in it shows tall grass over the player' % m,
              effects(e)[0] >= 1 and effects(e)[1] == 0 and pos(e) == (16, 6), (effects(e), pos(e)))
        e.shot(os.path.join(SHOTS, m + '.png'))
    warp(e, 'MAP_NATIONAL_PARK', 14, 6)
    ok = EG.save_and_continue(e)
    e.f(60)
    check('save in the grass, Continue', ok and pos(e) == (14, 6) and effects(e)[0] >= 1 and effects(e)[1] == 0,
          (map_name(e), pos(e), effects(e)))
    e.shot(os.path.join(SHOTS, 'continued.png'))
    script(e, '\tsetvar VAR_REPEL_STEP_COUNT, 0\n\tend\n')
    e.f(10)
    battle = False
    for i in range(300):
        walk(e, 'RIGHT' if i % 2 == 0 else 'LEFT', 1)
        e.f(60)
        if e.cb2() != e.sym['CB2_Overworld']:
            battle = True
            break
    check('a wild Pokémon turns up in the park grass', battle, 'after %d steps' % (i + 1))
    e.quit()
    print('%d failures' % len(fails))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
