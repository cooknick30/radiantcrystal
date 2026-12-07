#!/usr/bin/env python3
"""Builds the Radiant Crystal title screen assets (FireRed/LeafGreen-style layout).

    python3 porting/title_screen/build_title.py

Writes graphics/title_screen/radiant/assets.h (GBA tiles, maps, palettes) and
preview PNGs next to it. All artwork is drawn procedurally by the art_*.py
scripts in this folder; nothing is taken from another game's title screen."""
import os, sys, struct
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gbaimg as G
import art_backdrop, art_suicune, art_logo, art_small

ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
OUT = os.path.join(ROOT, 'graphics', 'title_screen', 'radiant')

BG_BANDS = [(0, 6), (6, 12), (12, 16), (16, 20)]
PAL_SUICUNE, PAL_LOGO, PAL_SUB = 4, 5, 7
LOGO_ROWS = 14
PK_X, PK_Y = 4, 0          # wordmark inside the logo layer
SUB_Y = 64
PORTRAIT_X, PORTRAIT_Y = 128, 40     # tile position; BG2 scroll nudges it below
SUICUNE_HOFS, SUICUNE_VOFS = 2, -4  # -> Suicune spans x 126-239, y 44-159
SUICUNE_PALS = (4, 9, 10, 11, 12)
LOGO_X, LOGO_Y = 0, 6


def pal16(cols):
    vals = [0] + [G.to_bgr555(c) for c in list(cols)[:15]]
    return vals + [0] * (16 - len(vals))


def u16(name, vals):
    lines = ['    ' + ', '.join('0x%04x' % v for v in vals[i:i + 16]) + ',' for i in range(0, len(vals), 16)]
    return 'static const u16 %s[] = {\n%s\n};\n' % (name, '\n'.join(lines))


def place(img, w, h, x, y):
    """Place an index image on a w x h canvas at (x, y)."""
    c = np.zeros((h, w), dtype=np.uint8)
    ih, iw = img.shape
    x1, y1 = min(w, x + iw), min(h, y + ih)
    c[y:y1, x:x1] = img[:y1 - y, :x1 - x]
    return c


def pokemon_wordmark():
    """Cut the Pokemon wordmark (without the old CrystalDust banner) out of the game's logo sheet."""
    im = Image.open(os.path.join(ROOT, 'graphics', 'title_screen', 'pokemon_logo.png'))
    idx = np.array(im)
    rgb = np.array(im.convert('RGB'))
    keep = idx != 0
    keep[:, 172:] = False
    keep[59:, :] = False        # the CrystalDust banner starts below the wordmark
    keep[51, 42:120] = False    # ...and its top edge reaches up between the letters
    keep[52:, 42:140] = False
    keep[53:, 158:] = False     # the TM mark
    ys, xs = np.nonzero(keep)
    y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
    out = np.zeros((y1 - y0, x1 - x0, 4), dtype=np.uint8)
    out[..., :3] = rgb[y0:y1, x0:x1]
    out[..., 3] = keep[y0:y1, x0:x1] * 255
    return out


def main():
    os.makedirs(OUT, exist_ok=True)
    for f in os.listdir(OUT):
        os.remove(os.path.join(OUT, f))
    bgpal = []

    # --- backdrop (BG3) ---
    bd = art_backdrop.backdrop()
    bidx, bpals, btp = G.quantize_banded(bd, BG_BANDS)
    for p in bpals:
        bgpal += pal16(p)
    ts0 = G.TileSet(0)
    bd_map = G.build_map(bidx, btp, ts0)
    G.preview(bidx, bpals, btp, 1).save(os.path.join(OUT, 'backdrop.png'))

    # --- Suicune (BG2): converted from the Crystal box art, same char block ---
    fig, fslot, fpals = art_suicune.figure()
    fh, fw = fig.shape
    pidx = place(fig, 240, 160, PORTRAIT_X, PORTRAIT_Y)
    assert PORTRAIT_X % 8 == 0 and PORTRAIT_Y % 8 == 0
    ppn = np.zeros((20, 30), int)
    for ty in range(fh // 8):
        for tx in range(fw // 8):
            yy, xx = ty + PORTRAIT_Y // 8, tx + PORTRAIT_X // 8
            if yy < 20 and xx < 30:
                ppn[yy, xx] = SUICUNE_PALS[fslot[ty, tx]]
    n_before = len(ts0.tiles)
    por_map = G.build_map(pidx, ppn, ts0)
    fig_rgba = np.zeros((fh, fw, 4), np.uint8)
    for y in range(fh):
        for x in range(fw):
            if fig[y, x]:
                fig_rgba[y, x] = (*fpals[fslot[y // 8, x // 8]][fig[y, x] - 1], 255)
    Image.fromarray(fig_rgba).save(os.path.join(OUT, 'suicune.png'))
    bgpal += pal16(fpals[0])                     # slot 4

    # --- logo (BG0) and its shine copy (BG1), char block 2 ---
    # The Pokemon wordmark comes from the game's own title graphics
    # (graphics/title_screen/pokemon_logo.png); RADIANT CRYSTAL sits under it as the
    # version subtitle, the way FireRed/LeafGreen show theirs.
    pk = pokemon_wordmark()
    ppal = G.make_palette(pk[pk[..., 3] > 0][:, :3], 15)
    pidx_logo = np.zeros(pk.shape[:2], dtype=np.uint8)
    solid = pk[..., 3] > 0
    pidx_logo[solid] = G.dither_to_palette(pk[..., :3].astype(float), ppal, 0)[solid] + 1
    sub = art_logo.version_logo()
    canvas = np.zeros((LOGO_ROWS * 8, 240), dtype=np.uint8)
    palnum = np.full((LOGO_ROWS, 30), PAL_LOGO)
    ph, pw = pidx_logo.shape
    canvas[PK_Y:PK_Y + ph, PK_X:PK_X + pw] = pidx_logo
    sh_, sw_ = sub.shape
    sub_x = PK_X + 2
    canvas[SUB_Y:SUB_Y + sh_, sub_x:sub_x + sw_] = sub
    palnum[SUB_Y // 8:] = PAL_SUB
    assert (PK_Y + ph) <= (SUB_Y // 8) * 8, 'wordmark and subtitle must not share tile rows'
    ts2 = G.TileSet(0)
    logo_map = G.build_map(canvas, palnum, ts2)
    shine_map = [(e & 0x0FFF) | (((e >> 12) + 1) << 12) if (e & 0x3FF) else 0 for e in logo_map]
    def bright(cols, k=0.7):
        # only the light fill catches the shine; outlines and shadows stay put
        return [tuple(int(v + (255 - v) * k) for v in c) if sum(c[:3]) > 330 else tuple(c) for c in cols]
    bgpal += pal16(ppal)
    bgpal += pal16(bright(ppal))
    bgpal += pal16(art_logo.VPAL)
    shine = bright(art_logo.VPAL)
    bgpal += pal16(shine)
    for p in fpals[1:]:                          # slots 9-12
        bgpal += pal16(p)
    assert len(bgpal) == 16 * 13
    lg = canvas
    prev_logo = np.zeros(canvas.shape + (4,), dtype=np.uint8)
    for ty in range(LOGO_ROWS):
        for tx in range(30):
            pal = ppal if palnum[ty, tx] == PAL_LOGO else art_logo.VPAL
            blk = canvas[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]
            for i, c in enumerate(pal):
                prev_logo[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8][blk == i + 1] = (*c[:3], 255)
    Image.fromarray(prev_logo).save(os.path.join(OUT, 'logo.png'))

    assert len(ts0.tiles) <= 1024, len(ts0.tiles)
    assert len(ts2.tiles) <= 512 - 64, len(ts2.tiles)

    # --- objects ---
    objpal = pal16(art_small.PAL)
    ps = art_small.press_start()
    ps_tiles = b''.join(G.sprite_tiles(ps[:, x:x + 32]) for x in (0, 32, 64))
    spark = b''.join(G.sprite_tiles(f) for f in art_small.sparkle_frames())
    motes = b''.join(G.sprite_tiles(f) for f in art_small.mote_frames())
    aura = G.sprite_tiles(art_small.aura())
    glowpal = pal16(art_small.AURA_PAL)

    # whole-screen preview
    prev = np.zeros((160, 240, 4), dtype=np.uint8)
    prev[..., :3] = np.asarray(G.preview(bidx, bpals, btp, 1)); prev[..., 3] = 255
    im = Image.fromarray(prev)
    im.alpha_composite(Image.fromarray(fig_rgba), (PORTRAIT_X - SUICUNE_HOFS, PORTRAIT_Y - SUICUNE_VOFS))
    im.alpha_composite(Image.fromarray(prev_logo), (LOGO_X, LOGO_Y))
    im.save(os.path.join(OUT, 'preview.png'))

    h = ['// Generated by porting/title_screen/build_title.py. Do not edit.',
         '// Original Radiant Crystal title artwork (procedurally drawn).', '',
         '#define RADIANT_BG_TILE_COUNT %d' % len(ts0.tiles),
         '#define RADIANT_LOGO_TILE_COUNT %d' % len(ts2.tiles),
         '#define RADIANT_LOGO_Y %d' % LOGO_Y,
         '#define RADIANT_LOGO_LEFT %d' % (LOGO_X + int(np.nonzero(lg.any(0))[0][0])),
         '#define RADIANT_LOGO_RIGHT %d' % (LOGO_X + int(np.nonzero(lg.any(0))[0][-1]) + 1),
         '#define RADIANT_LOGO_BOTTOM %d' % (LOGO_Y + int(np.nonzero(lg.any(1))[0][-1]) + 1),
         '#define RADIANT_PAL_SUICUNE %d' % PAL_SUICUNE,
         '#define RADIANT_PAL_LOGO %d' % PAL_LOGO,
         '#define RADIANT_SUICUNE_HOFS %d' % SUICUNE_HOFS,
         '#define RADIANT_SUICUNE_VOFS %d' % SUICUNE_VOFS,
         '']
    h.append(G.c_array('sRadiantBgTiles', ts0.data()))
    h.append(G.c_array('sRadiantLogoTiles', ts2.data()))
    h.append(u16('sRadiantBackdropMap', bd_map))
    h.append(u16('sRadiantSuicuneMap', por_map))
    h.append(u16('sRadiantLogoMap', logo_map))
    h.append(u16('sRadiantLogoShineMap', shine_map))
    h.append(u16('sRadiantBgPalette', bgpal))
    h.append(u16('sRadiantObjPalette', objpal))
    h.append(G.c_array('sRadiantPressStartTiles', ps_tiles))
    h.append(G.c_array('sRadiantSparkleTiles', spark))
    h.append(G.c_array('sRadiantMoteTiles', motes))
    h.append(G.c_array('sRadiantAuraTiles', aura))
    h.append(u16('sRadiantGlowPalette', glowpal))
    open(os.path.join(OUT, 'assets.h'), 'w').write('\n'.join(h) + '\n')
    print('bg+suicune tiles', len(ts0.tiles), '(suicune %d)' % (len(ts0.tiles) - n_before), 'logo tiles', len(ts2.tiles))


if __name__ == '__main__':
    main()
