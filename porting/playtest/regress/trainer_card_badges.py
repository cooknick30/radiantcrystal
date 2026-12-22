"""The trainer card has a badge page for each region, as Crystal's does.

The front of the card opens on Johto's eight badges. SELECT, LEFT or RIGHT
turns the badge row to Kanto's eight and back; the name of the region stands
over the row, between two arrows. Each case sets some badges, opens the card from the
start menu and reads the row's squares from video memory, on both pages,
through a flip to the back and a close and reopen. The last case is saved and
continued.

    python3 porting/playtest/regress/trainer_card_badges.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/trainer_card_badges.py

Screenshots go to $PLAYTEST_OUT/trainer_card_badges_<case>_<page>.png.
"""
import sys, os
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
from PIL import Image

JOHTO = ['FLAG_BADGE0%d_GET' % i for i in range(1, 9)]
KANTO = ['FLAG_ENGINE_%sBADGE' % n for n in ('BOULDER', 'CASCADE', 'THUNDER', 'RAINBOW', 'SOUL', 'MARSH', 'VOLCANO', 'EARTH')]
# (name, Johto badges owned, Kanto badges owned), as bit masks: bit 0 is the first gym
CASES = [('johto_only', 0xFF, 0x00), ('first_kanto', 0xFF, 0x01), ('mixed', 0x2D, 0xA4),
         ('kanto_only', 0x00, 0xFF), ('none', 0x00, 0x00), ('all', 0xFF, 0xFF)]
BG3_MAP = 0x0600F800            # BG 3's tilemap (map base 31)
TILES = 0x06000000              # character base 0
ROW_Y, ROW_X = 16, 4            # the badge slots: two squares each, three apart
FIRST = {'johto': 192, 'kanto': 224}
NAME_FIRST = {'johto': 256, 'kanto': 262}   # six squares each, at (6, 15)
NAME_X, NAME_Y, NAME_W = 6, 15, 6
SS_TAG = '_vbam' if os.environ.get('EMU_HOST') == 'hr' else ''
bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def keys(e, *ks):
    for k in ks:
        if k.startswith('w'):
            e.f(int(k[1:]))
        else:
            e.press(k, 2, 14)


def out(e):
    for _ in range(30):
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            e.f(20)
            if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
                return
        keys(e, 'B', 'w40')


def set_badges(e, j, k):
    body = ''.join('\t%s %s\n' % ('setflag' if j >> i & 1 else 'clearflag', f) for i, f in enumerate(JOHTO))
    body += ''.join('\t%s %s\n' % ('setflag' if k >> i & 1 else 'clearflag', f) for i, f in enumerate(KANTO))
    script(e, body, 30)
    for _ in range(300):
        if not e.r8(e.sym['sScriptContext2Enabled']): break
        e.f(4)
    return (sum(flag(e, f) << i for i, f in enumerate(JOHTO)), sum(flag(e, f) << i for i, f in enumerate(KANTO)))


def open_card(e):
    """START, then step the cursor (the menu remembers it) to the player's name."""
    out(e)
    keys(e, 'START', 'w20')
    for _ in range(8):
        c = e.r8(e.sym['sStartMenuCursorPos'])
        if c == 4:
            break
        keys(e, 'DOWN' if c < 4 else 'UP', 'w4')
    keys(e, 'A')
    for _ in range(100):
        e.f(4)
        if e.cb2() == e.sym['CB2_TrainerCard'] and not e.r8(e.sym['gPaletteFade'] + 7) & 0x80:
            break
    e.f(40)
    return e.cb2() == e.sym['CB2_TrainerCard']


def row(e):
    """The badge row as drawn: which region's tiles, and a bit mask of the filled slots.
    A slot is right only as a whole badge: its four squares in order, in palette 3."""
    m = e.r(BG3_MAP + ROW_Y * 64, 128)
    sq = lambda x, y: m[y * 64 + x * 2] | m[y * 64 + x * 2 + 1] << 8
    regions, mask = set(), 0
    for i in range(8):
        x = ROW_X + 3 * i
        got = [sq(x, 0), sq(x + 1, 0), sq(x, 1), sq(x + 1, 1)]
        if got == [0, 0, 0, 0]:
            continue
        for r, first in FIRST.items():
            t = first + 2 * i
            if got == [v | 3 << 12 for v in (t, t + 1, t + 16, t + 17)]:
                regions.add(r); mask |= 1 << i
                break
        else:
            return 'bad square in slot %d: %s' % (i, got), -1
        # nothing in the gap after the slot
        if sq(x + 2, 0) or sq(x + 2, 1):
            return 'gap after slot %d is drawn' % i, -1
    if len(regions) > 1:
        return 'both regions at once', -1
    return (regions.pop() if regions else None), mask


def shot(e, case, page):
    p = os.path.join(OUT, 'trainer_card_badges_%s_%s%s.png' % (case, page, SS_TAG))
    e.shot(p)
    return Image.open(p).convert('RGB')


def slots_ink(im):
    """Bit mask of the slots whose 16x16 box on the screen holds a drawn badge (black outline)."""
    mask = 0
    for i in range(8):
        x0, y0 = (ROW_X + 3 * i) * 8, ROW_Y * 8
        dark = sum(1 for y in range(16) for x in range(16) if max(im.getpixel((x0 + x, y0 + y))) < 40)
        if dark > 20:
            mask |= 1 << i
    return mask


def name_drawn(e):
    """Which region's name the squares over the row hold."""
    m = e.r(BG3_MAP + NAME_Y * 64 + NAME_X * 2, NAME_W * 2)
    got = [m[2 * i] | m[2 * i + 1] << 8 for i in range(NAME_W)]
    for r, first in NAME_FIRST.items():
        if got == [first + i | 3 << 12 for i in range(NAME_W)]:
            return r
    return got


def label_ink(im):
    """The white pixels of the region's name on the screen, as a set."""
    return frozenset((x, y) for y in range(NAME_Y * 8, NAME_Y * 8 + 8) for x in range(NAME_X * 8, (NAME_X + NAME_W) * 8)
                     if min(im.getpixel((x, y))) > 235)


def name_art(region):
    """The name's pixels as built (graphics/trainer_card/badge_pages.png)."""
    art = Image.open(os.path.join(ROMDIR, 'graphics/trainer_card/badge_pages.png'))
    x0 = (NAME_FIRST[region] - 256) * 8
    return frozenset((NAME_X * 8 + x, NAME_Y * 8 + y) for y in range(8) for x in range(NAME_W * 8) if art.getpixel((x0 + x, y)))


def page(e, case, name, want_region, want_mask, labels):
    r, m = row(e)
    ok = m == want_mask and (r == want_region or (want_mask == 0 and r is None))
    check('%s: %s page shows badges %s' % (case, want_region, bin(want_mask)), ok, '(drawn: %s %s)' % (r, bin(m) if m >= 0 else ''))
    im = shot(e, case, name)
    check('%s: %s page on screen' % (case, name), slots_ink(im) == want_mask, bin(slots_ink(im)))
    lab = label_ink(im)
    labels[want_region] = lab
    check('%s: %s page is named %s' % (case, name, want_region.upper()),
          name_drawn(e) == want_region and len(lab) > 40 and lab == name_art(want_region), '(%s, %d pixels)' % (name_drawn(e), len(lab)))


def tiles_loaded(e):
    """Both regions' badge art is in video memory, as built."""
    ok = True
    for r, first in FIRST.items():
        want = open(os.path.join(ROMDIR, 'graphics/trainer_card/badges_%s.4bpp' % r), 'rb').read()
        ok = ok and bytes(e.r(TILES + first * 32, len(want))) == want and len(want) == 32 * 32
    want = open(os.path.join(ROMDIR, 'graphics/trainer_card/badge_pages.4bpp'), 'rb').read()
    return ok and bytes(e.r(TILES + 256 * 32, len(want))) == want and len(want) == 12 * 32


def card(e, case, j, k, labels):
    check('%s: card opens' % case, open_card(e))
    check('%s: both regions\' badge art loaded' % case, tiles_loaded(e))
    page(e, case, 'johto', 'johto', j, labels)
    keys(e, 'SELECT', 'w20'); page(e, case, 'kanto_select', 'kanto', k, labels)
    keys(e, 'SELECT', 'w20'); page(e, case, 'johto_select', 'johto', j, labels)
    keys(e, 'RIGHT', 'w20'); page(e, case, 'kanto_right', 'kanto', k, labels)
    keys(e, 'LEFT', 'w20'); page(e, case, 'johto_left', 'johto', j, labels)
    keys(e, 'LEFT', 'w20'); page(e, case, 'kanto_left', 'kanto', k, labels)
    # to the back and to the front again: still Kanto's page
    keys(e, 'A', 'w120')
    r, m = row(e)
    check('%s: no badges or region name on the back' % case, m == 0 and name_drawn(e) == [0] * NAME_W, str((r, m, name_drawn(e))))
    shot(e, case, 'back')
    keys(e, 'SELECT', 'w20', 'LEFT', 'w20')     # these do nothing on the back
    keys(e, 'B', 'w120'); page(e, case, 'kanto_after_flip', 'kanto', k, labels)
    keys(e, 'SELECT', 'w20'); page(e, case, 'johto_after_flip', 'johto', j, labels)
    keys(e, 'B', 'w80')
    out(e)
    # a card opened again starts on Johto's page
    check('%s: card opens again' % case, open_card(e))
    page(e, case, 'johto_reopened', 'johto', j, labels)
    keys(e, 'B', 'w80')
    out(e)
    check('%s: back in the field' % case, e.cb2() == e.sym['CB2_Overworld'])


def save_and_continue(e):
    run_script(e, '\tspecial SaveGame\n\twaitstate\n\treleaseall\n\tend\n')
    e.f(150)
    for _ in range(40):
        e.press('A', 2, 20)
        if not e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']:
            break
    e.f(10, 'A', 'B', 'START', 'SELECT')
    for i in range(300):
        e.f(20)
        if e.cb2() == e.sym['CB2_MainMenu']:
            e.f(150)
            break
        e.press('A' if i % 4 else 'START')
    for _ in range(300):
        e.press('A', 2, 18)
        if e.cb2() == e.sym['CB2_Overworld'] and not e.r8(e.sym['sScriptContext2Enabled']):
            break
    e.f(60)
    return e.cb2() == e.sym['CB2_Overworld']


def main():
    e = Emu(); base(e)
    labels = {}
    for case, j, k in CASES:
        check('%s: badges set' % case, set_badges(e, j, k) == (j, k))
        card(e, case, j, k, labels)
    check('the two pages have different names', labels.get('johto') != labels.get('kanto'))
    j, k = 0x7F, 0x13
    check('saved: badges set', set_badges(e, j, k) == (j, k))
    check('saved and continued', save_and_continue(e))
    card(e, 'continued', j, k, labels)
    e.quit()
    print('FAILED: %s' % bad if bad else 'PASS')
    sys.exit(1 if bad else 0)


main()
