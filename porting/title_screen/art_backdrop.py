"""Dark backdrop for the FireRed/LeafGreen-style title: near-black night with a cold glow
behind Suicune and an aurora mist rising from the bottom edge."""
import numpy as np

W, H = 240, 160


def backdrop(seed=5):
    rng = np.random.default_rng(seed)
    ys, xs = np.mgrid[0:H, 0:W].astype(float)
    t = ys / (H - 1)
    img = np.zeros((H, W, 3))
    top = np.array((4, 4, 16.0)); mid = np.array((10, 14, 44.0)); bot = np.array((22, 30, 84.0))
    img[:] = np.where((t < 0.6)[..., None], top + (mid - top) * (t / 0.6)[..., None],
                      mid + (bot - mid) * ((t - 0.6) / 0.4)[..., None])
    # cold glow behind Suicune's head
    d = np.hypot((xs - 176) / 1.1, ys - 64)
    g = np.exp(-(d / 58) ** 2)
    img += g[..., None] * np.array((30, 80, 120))
    # aurora mist along the bottom: wavy teal and violet bands
    wave = 128 + 6 * np.sin(xs * 0.05) + 4 * np.sin(xs * 0.13 + 1)
    m = np.clip((ys - wave) / 30, 0, 1)
    k = ((np.sin(xs * 0.031 + 0.5) + 1) / 2)[..., None]
    tint = np.array((40, 200, 190)) * k + np.array((150, 100, 240)) * (1 - k)
    img = img * (1 - 0.5 * m[..., None]) + tint * 0.5 * m[..., None]
    # faint stars in the dark upper half
    for _ in range(45):
        x = rng.integers(0, W); y = rng.integers(0, 100)
        b = rng.random()
        img[y, x] = img[y, x] * 0.3 + np.array((200, 220, 255)) * (0.4 + 0.5 * b)
    return np.clip(img, 0, 255)
