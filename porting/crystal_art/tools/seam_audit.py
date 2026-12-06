"""Seam audit: renders every Crystal-converted layout and scores each boundary
between neighbouring metatiles: how much sharper the colour jump across the
boundary is than the jumps just inside both metatiles. Cut-off objects (half a
tree against grass, a sign on a square of path, an edge piece in the wrong
place) score high. Scores are summed per metatile pair; the worst pairs are
drawn in context to a contact sheet.

    python3 porting/crystal_art/tools/seam_audit.py out.png [N] [layout-substring]
"""
import sys, os, json, struct, subprocess, collections
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
out = sys.argv[1]
N = int(sys.argv[2]) if len(sys.argv) > 2 else 48
only = sys.argv[3] if len(sys.argv) > 3 else ''
L = json.load(open('data/layouts/layouts.json'))['layouts']
pairs = collections.defaultdict(lambda: [0.0, 0, None])
for l in L:
    if not l or 'blockdata_filepath' not in l or not l['secondary_tileset'].startswith('gTileset_Crystal'):
        continue
    if only and only not in l['name']:
        continue
    p = '/tmp/seam_%s.png' % l['name']
    if subprocess.run([sys.executable, os.path.join(HERE, 'render.py'), '.', l['name'], p], capture_output=True).returncode:
        continue
    im = Image.open(p).convert('RGB'); px = im.load()
    W, H = l['width'], l['height']
    g = struct.unpack('<%dH' % (W * H), open(l['blockdata_filepath'], 'rb').read())
    def d(a, b):
        return sum(abs(a[i] - b[i]) for i in range(3))
    for y in range(H):
        for x in range(W):
            a = g[y * W + x] & 0x3FF
            for dx, dy in ((1, 0), (0, 1)):
                if x + dx >= W or y + dy >= H:
                    continue
                b = g[(y + dy) * W + x + dx] & 0x3FF
                if a < 0x280 and b < 0x280:
                    continue
                edge = inner = 0
                for k in range(16):
                    if dx:
                        X, Y = x * 16 + 15, y * 16 + k
                        edge += d(px[X, Y], px[X + 1, Y]); inner += d(px[X - 1, Y], px[X, Y]) + d(px[X + 1, Y], px[X + 2, Y])
                    else:
                        X, Y = x * 16 + k, y * 16 + 15
                        edge += d(px[X, Y], px[X, Y + 1]); inner += d(px[X, Y - 1], px[X, Y]) + d(px[X, Y + 1], px[X, Y + 2])
                s = (edge - inner / 2) / 16
                if s > 60:
                    e = pairs[(l['secondary_tileset'], a, b, dx)]
                    e[0] += s; e[1] += 1
                    if e[2] is None:
                        e[2] = (p, x, y)
top = sorted(pairs.items(), key=lambda kv: -kv[1][0])[:N]
cols = 6
sheet = Image.new('RGB', (cols * 100, ((len(top) + cols - 1) // cols) * 100), 'white')
dr = ImageDraw.Draw(sheet)
for k, ((ts, a, b, dx), (s, n, (p, x, y))) in enumerate(top):
    im = Image.open(p).convert('RGB')
    c = im.crop((x * 16 - 24, y * 16 - 24, x * 16 + 56, y * 16 + 56))
    cd = ImageDraw.Draw(c)
    cd.rectangle([24, 24, 24 + 16 * (1 + dx) - 1, 24 + 16 * (2 - dx) - 1], outline=(255, 0, 0))
    sheet.paste(c, ((k % cols) * 100, (k // cols) * 100 + 14))
    dr.text(((k % cols) * 100 + 1, (k // cols) * 100), '%s %X|%X %d' % (ts[16:28], a, b, n), fill=(0, 0, 0))
    print('%-40s %03X %03X %s n=%d score=%d  %s' % (ts, a, b, 'LR' if dx else 'UD', n, s, os.path.basename(p)[5:-4]))
sheet.save(out)
