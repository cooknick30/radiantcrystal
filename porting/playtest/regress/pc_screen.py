"""Every PC the player can switch on: the square it lights up and what it goes
back to.

A room that draws its PC with its own tileset needs a lit PC of the same
shape. The FireRed-plan Pokémon Centers once lit up with the primary
tileset's PC, a different piece of furniture, which left a sliver of the wrong
colours beside the screen.

For each PC (every reachable square with the PC behaviour; the bedroom PC
opens its menu without lighting up and is not one of them): stand below it, press A, wait for the "booted up" text, then leave
through the menu. Checks
  - the lit square is the one the room's tileset expects (ON below),
  - it is the off square again after the PC is closed, and after a second go,
  - a room PC with no lit art of its own (Crystal's houses) stays as it is,
  - nothing round the PC's square changed while it was lit.
Pictures (off, lit, off again, side by side at 3x) go to
out/regress/<emu>/pc_screen/<MAP>.png for a look.

    python3 porting/playtest/regress/pc_screen.py [MAP_X ...]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/pc_screen.py
"""
import os
import sys

from PIL import Image, ImageChops

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
from kanto import *  # noqa: E402,F401
import mapdata as MD  # noqa: E402

EMU = 'vbam' if os.environ.get('EMU_HOST') == 'hr' else 'mgba'
DEST = os.path.join(OUT, 'regress', EMU, 'pc_screen')
# secondary tileset -> (off square, lit square). A PC drawn with the primary
# tileset's METATILE_Building_PC_Off lights up as METATILE_Building_PC_On; any
# other room PC has no lit art and must stay as it is.
ON = {'gTileset_FrlgPokemonCenter': (0x384, 0x385), 'gTileset_FrlgPokemonCenter2F': (0x381, 0x382)}
BUILDING_PC = (0x062, 0x063)


def pcs():
    M, out = MD.maps(), []
    for mid in sorted(MD.reachable()):
        m = M[mid]
        lay = m['layout_obj']
        if not lay or not lay.blocks:
            continue
        for y in range(lay.h):
            for x in range(lay.w):
                # (a sign on the square wins over the behaviour: Red's and Elm's PCs only talk)
                if lay.behavior(x, y) == MD.MB['MB_PC'] and not any((b['x'], b['y']) == (x, y) for b in m['bg_events']):
                    out.append((mid, x, y, lay.secondary))
    return out


def tile(e, x, y):
    lay = e.sym['gBackupMapLayout']
    w, grid = e.r32(lay), e.r32(lay + 8)
    return e.r16(grid + 2 * ((y + 7) * w + x + 7)) & 0x3FF


def screen(e):
    tmp = os.path.join(OUT, '_pc%d.png' % os.getpid())
    e.shot(tmp)
    im = Image.open(tmp).convert('RGB')
    os.remove(tmp)
    return im


def boot(e):
    """A on the PC, on to the first prompt that waits for a key."""
    e.press('A')
    e.f(150)


def leave(e):
    for _ in range(40):
        if not busy(e):
            return True
        e.press('B', after=20)
    return False


def check(e, mid, x, y, secondary):
    bad = []
    warp(e, mid, x, y + 1)
    e.f(40)
    if busy(e):
        talk(e, press=False)
        warp(e, mid, x, y + 1)
        e.f(40)
    face(e, 'UP')
    off = tile(e, x, y)
    want = ON[secondary][1] if secondary in ON else BUILDING_PC[1] if off == BUILDING_PC[0] else off
    if secondary in ON and off != ON[secondary][0]:
        bad.append('PC square is %03X, expected %03X' % (off, ON[secondary][0]))
    shots = [screen(e)]
    for go in (1, 2):
        boot(e)
        lit = tile(e, x, y)
        if lit != want:
            bad.append('go %d: lit square is %03X, expected %03X' % (go, lit, want))
        if go == 1:
            shots.append(screen(e))
        if not leave(e):
            bad.append('go %d: the PC did not close' % go)
            break
        e.f(10)
        if tile(e, x, y) != off:
            bad.append('go %d: square is %03X after closing, was %03X' % (go, tile(e, x, y), off))
    shots.append(screen(e))
    # the PC's square on screen: the player stands at (112..127, 72..87).
    # Compared with the squares round it (people walk about further off; the
    # text box is lower down).
    px, py = 112, 72 - 16
    near = (px - 16, py - 32, px + 32, py + 16)
    if ImageChops.difference(shots[0].crop(near), shots[2].crop(near)).getbbox():
        bad.append('the PC is not as it was after closing it')
    box = ImageChops.difference(shots[0].crop(near), shots[1].crop(near)).getbbox()
    if box and not (16 <= box[0] and box[2] <= 32 and 32 <= box[1] and box[3] <= 48):
        bad.append('lighting the PC changed the screen outside its square: %s' % (box,))
    if not box and want != off:
        bad.append('the PC does not look lit')
    os.makedirs(DEST, exist_ok=True)
    crop = (px - 40, py - 32, px + 56, py + 40)
    sheet = Image.new('RGB', (3 * 96 + 8, 72), (255, 255, 255))
    for i, s in enumerate(shots):
        sheet.paste(s.crop(crop), (i * 100, 0))
    sheet.resize((sheet.width * 3, sheet.height * 3), Image.NEAREST).save(os.path.join(DEST, mid + '.png'))
    return bad


def main():
    only = set(sys.argv[1:])
    e = Emu()
    base(e)
    state = os.path.join(OUT, '_pc_screen%s.ss' % SS_TAG)
    e.ss(state)
    fails = n = 0
    for mid, x, y, secondary in pcs():
        if only and mid not in only:
            continue
        e.ls(state)
        e.f(2)
        bad = check(e, mid, x, y, secondary)
        n += 1
        fails += bool(bad)
        print('%-4s %s (%d,%d)%s' % ('FAIL' if bad else 'ok', mid, x, y, ''.join('\n       ' + b for b in bad)))
        sys.stdout.flush()
    print('%d PCs, %d failed' % (n, fails))
    e.quit()
    sys.exit(1 if fails or not n else 0)


if __name__ == '__main__':
    main()
