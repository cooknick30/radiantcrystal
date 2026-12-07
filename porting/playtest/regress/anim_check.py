"""Show which pixels the game animates on every outdoor map.

    python3 porting/playtest/regress/anim_check.py [MAP_X,MAP_Y]

Tile animations (water, flowers, waterfalls) copy new frames over fixed tile
numbers in VRAM. If a tileset was redrawn and something else now sits on those
tile numbers, it flickers in the game although every offline render looks
fine. For each outdoor map, at the same camera spots as night_check.py, take
16 frames 8 vblanks apart (sprites masked) and paint every pixel that ever
changes in magenta. Pictures (still | animated pixels) go to
out/regress/<emu>/anim/<MAP>.png for review: magenta must only sit on water,
flowers and other things meant to move.
"""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.dirname(HERE))
import mapdata as MD
from PIL import Image
from live_seams import sprite_mask
from night_check import spots, OUTDOOR

EMU_NAME = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
REG = os.path.join(os.environ.get('PLAYTEST_OUT', os.path.join(os.path.dirname(HERE), 'out')), 'regress', EMU_NAME)
OUTD = os.path.join(REG, 'anim')
os.makedirs(OUTD, exist_ok=True)


def main():
    from emu import Emu
    from enc import warp
    from kanto import base, UNIX, map_name
    only = [a for a in sys.argv[1:] if a.startswith('MAP_')]
    only = set(','.join(only).split(',')) if only else None
    M = MD.maps()
    e = Emu()
    base(e)
    e.time(UNIX + 3600 * 9)
    tmp = os.path.join(OUTD, '_t%d.png' % os.getpid())
    res = {}
    for mid in sorted(MD.reachable()):
        m = M[mid]
        if (only and mid not in only) or (not only and m.get('map_type') not in OUTDOOR) or not m['layout_obj'].blocks:
            continue
        rows = []
        for x, y in spots(m['layout_obj']):
            warp(e, mid, x, y)
            e.f(240)
            if map_name(e) != mid:
                continue
            frames, mask = [], set()
            for i in range(16):
                e.shot(tmp)
                frames.append(Image.open(tmp).convert('RGB').load())
                mask |= sprite_mask(e)
                e.f(8)
            still = Image.open(tmp).convert('RGB')
            hl = still.copy(); px = hl.load()
            n = 0
            for yy in range(160):
                for xx in range(240):
                    if (xx, yy) in mask:
                        continue
                    c0 = frames[0][xx, yy]
                    if any(f[xx, yy] != c0 for f in frames[1:]):
                        px[xx, yy] = (255, 0, 255); n += 1
            row = Image.new('RGB', (488, 160), (255, 255, 255))
            row.paste(still, (0, 0)); row.paste(hl, (248, 0))
            rows.append((n, (x, y), row))
        res[mid] = [(p, n) for n, p, _ in rows]
        if rows:
            sheet = Image.new('RGB', (488 * 2, 168 * ((len(rows) + 1) // 2)), (255, 255, 255))
            for i, (_, _, row) in enumerate(rows):
                sheet.paste(row, ((i % 2) * 488, 168 * (i // 2)))
            sheet.save(os.path.join(OUTD, mid + '.png'))
        print(mid, sum(n for _, n in res[mid]), flush=True)
    json.dump(res, open(os.path.join(REG, 'anim%s.json' % os.environ.get('SEAM_PART', '')), 'w'))
    e.quit()


if __name__ == '__main__':
    main()
