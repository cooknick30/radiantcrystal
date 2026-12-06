"""Scrolling ripple layer for the lake: 256 px wide so it wraps seamlessly on the GBA."""
import numpy as np

W, H = 256, 64          # covers screen rows 96..159
PAL = [(70, 86, 170), (120, 140, 220), (180, 196, 250), (230, 236, 255)]


def ripples(seed=11):
    rng = np.random.default_rng(seed)
    idx = np.zeros((H, W), dtype=np.uint8)
    for y in range(6, H, 1):
        depth = y / H                      # 0 at horizon, 1 at bottom
        if rng.random() > 0.55 + depth * 0.25:
            continue
        n = int(2 + depth * 3)
        for _ in range(n):
            L = int(3 + depth * 14 * rng.random() + 2)
            x0 = rng.integers(0, W)
            bright = rng.random()
            c = 1 if bright < 0.5 else (2 if bright < 0.85 else 3)
            if depth < 0.3 and c == 1:
                continue
            for k in range(L):
                x = (x0 + k) % W
                if idx[y, x] == 0 and (y == 0 or idx[y - 1, x] == 0):
                    idx[y, x] = c if (k > 0 and k < L - 1) else max(1, c - 1)
    return idx
