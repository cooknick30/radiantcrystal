"""Small helpers to turn RGB(A) art into GBA 4bpp tiles, maps and palettes."""
import numpy as np

BAYER4 = (np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]) + 0.5) / 16.0


def rgb5(c):
    return tuple(int(round(v * 31 / 255)) * 255 // 31 for v in c[:3])


def to_bgr555(c):
    r, g, b = (int(round(v * 31 / 255)) for v in c[:3])
    return r | (g << 5) | (b << 10)


def dither_to_palette(img, pal, strength=0.0, mask=None):
    """img: HxWx3 float array. pal: list of RGB. Ordered dithering between the
    two nearest palette entries when strength > 0. Returns index array (0-based in pal)."""
    h, w, _ = img.shape
    P = np.array(pal, dtype=float)
    d = ((img[:, :, None, :] - P[None, None, :, :]) ** 2).sum(-1)
    order = np.argsort(d, axis=2)
    i0 = order[:, :, 0]
    if strength <= 0:
        return i0
    i1 = order[:, :, 1]
    c0 = P[i0]; c1 = P[i1]
    seg = c1 - c0
    denom = (seg ** 2).sum(-1) + 1e-9
    t = ((img - c0) * seg).sum(-1) / denom
    t = np.clip(t, 0, 1)
    thr = np.tile(BAYER4, (h // 4 + 1, w // 4 + 1))[:h, :w]
    # only dither between close colours
    near = np.sqrt(denom) < 120
    pick1 = (t * strength > thr) & near
    return np.where(pick1, i1, i0)


def tile_bytes(idx8):
    out = bytearray()
    for y in range(8):
        for x in range(0, 8, 2):
            out.append((idx8[y, x] & 15) | ((idx8[y, x + 1] & 15) << 4))
    return bytes(out)


class TileSet:
    def __init__(self, base=0):
        self.tiles = [bytes(32)]  # tile 0 blank
        self.lookup = {self.tiles[0]: (0, 0, 0)}
        self.base = base

    def add(self, idx8):
        variants = [(idx8, 0, 0), (idx8[:, ::-1], 1, 0), (idx8[::-1, :], 0, 1), (idx8[::-1, ::-1], 1, 1)]
        for arr, hf, vf in variants:
            b = tile_bytes(arr)
            if b in self.lookup:
                t, h0, v0 = self.lookup[b]
                return t, hf ^ h0, vf ^ v0
        b = tile_bytes(idx8)
        n = len(self.tiles)
        self.tiles.append(b)
        self.lookup[b] = (n, 0, 0)
        return n, 0, 0

    def data(self):
        return b''.join(self.tiles)


def build_map(index_img, palnum_img, tileset, map_w=32, map_h=32, ox=0, oy=0):
    """index_img: HxW array of 0..15 colour indices (0 = transparent).
    palnum_img: per-tile palette numbers (H/8 x W/8). Returns list of u16 map entries."""
    h, w = index_img.shape
    m = [0] * (map_w * map_h)
    for ty in range(h // 8):
        for tx in range(w // 8):
            blk = index_img[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]
            if not blk.any():
                t, hf, vf = 0, 0, 0
            else:
                t, hf, vf = tileset.add(blk)
                t += tileset.base
            mx, my = tx + ox, ty + oy
            if 0 <= mx < map_w and 0 <= my < map_h:
                m[my * map_w + mx] = t | (hf << 10) | (vf << 11) | (int(palnum_img[ty][tx]) << 12)
    return m


def sprite_tiles(index_img):
    """1D-mapped OBJ tiles for an image whose size is a multiple of 8."""
    h, w = index_img.shape
    out = bytearray()
    for ty in range(h // 8):
        for tx in range(w // 8):
            out += tile_bytes(index_img[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8])
    return bytes(out)


def c_array(name, data, typ='u32'):
    if typ == 'u32':
        vals = [int.from_bytes(data[i:i + 4], 'little') for i in range(0, len(data), 4)]
        fmt = '0x%08x'
        per = 8
    else:
        vals = list(data)
        fmt = '0x%04x'
        per = 12
    lines = []
    for i in range(0, len(vals), per):
        lines.append('    ' + ', '.join(fmt % v for v in vals[i:i + per]) + ',')
    return 'static const %s %s[] = {\n%s\n};\n' % (typ, name, '\n'.join(lines))


def make_palette(pixels, n=15, method=None):
    """pixels: Nx3 array. Returns list of n RGB5-snapped colours (median cut / k-means)."""
    from PIL import Image as _I
    px = np.asarray(pixels, dtype=np.uint8).reshape(1, -1, 3)
    im = _I.fromarray(px, 'RGB')
    q = im.quantize(colors=n, method=_I.Quantize.MAXCOVERAGE if method == 'cov' else _I.Quantize.MEDIANCUT, kmeans=3)
    pal = q.getpalette()[:n * 3]
    cols = [rgb5(pal[i * 3:i * 3 + 3]) for i in range(n)]
    out = []
    for c in cols:
        if c not in out:
            out.append(c)
    return out


def quantize_banded(img, bands, n=15, strength=0.9):
    """img HxWx3 float. bands: list of (tile_row_start, tile_row_end). One palette per band.
    Returns (index image 1..15, palette list per band, per-tile palette number array)."""
    h, w, _ = img.shape
    idx = np.zeros((h, w), dtype=np.uint8)
    pals = []
    tp = np.zeros((h // 8, w // 8), dtype=int)
    for b, (r0, r1) in enumerate(bands):
        reg = img[r0 * 8:r1 * 8]
        pal = make_palette(reg.reshape(-1, 3), n)
        pals.append(pal)
        idx[r0 * 8:r1 * 8] = dither_to_palette(reg, pal, strength) + 1
        tp[r0:r1] = b
    return idx, pals, tp


def preview(idx, pals, tp, scale=3):
    h, w = idx.shape
    out = np.zeros((h, w, 3), dtype=np.uint8)
    for y in range(h):
        for x in range(w):
            i = idx[y, x]
            if i:
                out[y, x] = pals[tp[y // 8, x // 8]][i - 1]
    from PIL import Image as _I
    return _I.fromarray(out).resize((w * scale, h * scale), _I.NEAREST)
