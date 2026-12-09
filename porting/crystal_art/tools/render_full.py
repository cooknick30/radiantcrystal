#!/usr/bin/env python3
"""render_full.py Layout_Name out.png [pad]: the map as the player sees it at
its edges: the connected maps (by map.json connections) around it, and the
border blocks everywhere else, pad squares deep (default 6)."""
import glob, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from render import render_map  # noqa: E402
from PIL import Image, ImageDraw

_cache = {}


def layouts():
    L = json.load(open('data/layouts/layouts.json'))['layouts']
    return {l['id']: l for l in L if l}


def maps_by_layout():
    out = {}
    for f in glob.glob('data/maps/*/map.json'):
        m = json.load(open(f))
        out.setdefault(m['layout'], []).append(m)
    return out


def rendered(name):
    if name not in _cache:
        _cache[name] = render_map('.', name).convert('RGB')
    return _cache[name]


def render_full(lay, pad=6, mbl=None, lays=None):
    lays = lays or layouts()
    mbl = mbl or maps_by_layout()
    W, H = lay['width'], lay['height']
    out = Image.new('RGB', ((W + 2 * pad) * 16, (H + 2 * pad) * 16))
    bw, bh = lay.get('border_width', 2), lay.get('border_height', 2)
    bdata = open(lay['border_filepath'], 'rb').read()
    border = render_map('.', lay['name'], raw=(bdata, bw, bh)).convert('RGB')
    for y in range(-pad - 8, H + pad + 8, bh):
        for x in range(-pad - 8, W + pad + 8, bw):
            # border blocks repeat on the map's own grid
            out.paste(border, ((x - x % bw + pad) * 16, (y - y % bh + pad) * 16))
    # straight above some towns the game draws the border block of the route
    # that comes in from the north (fieldmap.c, sFillerAbove)
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'crystal_port'))
    from convert_maps import FILLER_ABOVE
    lender = lays.get(FILLER_ABOVE.get(lay['id']))
    if lender:
        ldata = open(lender['border_filepath'], 'rb').read()
        lb = render_map('.', lay['name'], raw=(ldata, 2, 2)).convert('RGB')
        for y in range(-pad - pad % 2, 0, 2):
            for x in range(0, W, 2):
                out.paste(lb, ((x + pad) * 16, (y + pad) * 16))
    by_name = {}
    for f in glob.glob('data/maps/*/map.json'):
        m = json.load(open(f))
        by_name[m['id']] = m
    for m in mbl.get(lay['id'], [])[:1]:
        for c in m.get('connections') or []:
            other = by_name.get(c['map'])
            if not other or other['layout'] not in lays:
                continue
            ol = lays[other['layout']]
            im = rendered(ol['name'])
            off = c['offset']
            if c['direction'] == 'up':
                pos = (off, -ol['height'])
            elif c['direction'] == 'down':
                pos = (off, H)
            elif c['direction'] == 'left':
                pos = (-ol['width'], off)
            elif c['direction'] == 'right':
                pos = (W, off)
            else:
                continue
            out.paste(im, ((pos[0] + pad) * 16, (pos[1] + pad) * 16))
    out.paste(rendered(lay['name']), (pad * 16, pad * 16))
    d = ImageDraw.Draw(out)
    d.rectangle((pad * 16 - 1, pad * 16 - 1, (pad + W) * 16, (pad + H) * 16), outline=(255, 0, 255))
    return out


if __name__ == '__main__':
    name, outp = sys.argv[1:3]
    pad = int(sys.argv[3]) if len(sys.argv) > 3 else 6
    lay = next(l for l in layouts().values() if l['name'] == name)
    render_full(lay, pad).save(outp)
