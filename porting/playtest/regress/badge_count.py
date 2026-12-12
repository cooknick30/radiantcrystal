"""The badge count on the save window and on the Continue screen counts both
regions' badges (up to 16), as Crystal does. It used to stop at 8.

Each screen also prints the play time in the same font and column, so the
test sets the hours to the number of badges and wants the two numbers to be
drawn alike, pixel for pixel. The last case is then continued: the badges
are still there after loading.

    python3 porting/playtest/regress/badge_count.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/badge_count.py

Screenshots go to $PLAYTEST_OUT/badge_count_<screen>_<n>.png.
"""
import sys, os
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
from PIL import Image

JOHTO = ['FLAG_BADGE0%d_GET' % i for i in range(1, 9)]
KANTO = ['FLAG_ENGINE_%sBADGE' % n for n in ('BOULDER', 'CASCADE', 'THUNDER', 'RAINBOW', 'SOUL', 'MARSH', 'VOLCANO', 'EARTH')]
# (Johto badges, Kanto badges)
CASES = [(0, 0), (3, 0), (8, 0), (8, 1), (5, 5), (8, 4), (8, 8)]
# (a column left of the numbers, top of the BADGES row, top of the TIME row), 14 rows each
BOX = {'save': (60, 38, 66), 'continue': (80, 74, 42)}
bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def ink(im, x0, y0, w=60):
    """Pixels of a 14-row strip that are not its background, as a set of (x, y, colour)."""
    px = [(x, y, im.getpixel((x0 + x, y0 + y))) for y in range(14) for x in range(w)]
    cols = [c for _, _, c in px]
    bg = max(set(cols), key=cols.count)
    return {(x, y, c) for x, y, c in px if c != bg}


def is_colon(px):
    """The first run of inked columns is two dots: some row between its top and bottom is empty."""
    xs = sorted({x for x, _, _ in px})
    run = [x for i, x in enumerate(xs) if x - xs[0] == i]
    rows = {y for x, y, _ in px if x in run}
    return bool(rows) and len(rows) < max(rows) - min(rows) + 1


def same_number(e, screen, n):
    path = os.path.join(OUT, 'badge_count_%s_%d.png' % (screen, n))
    e.shot(path)
    im = Image.open(path).convert('RGB')
    x0, yb, yt = BOX[screen]
    badges, time = ink(im, x0, yb), ink(im, x0, yt)
    right = max([x for x, _, _ in badges] or [0])
    hours = {p for p in time if p[0] <= right}
    rest = {p for p in time if p[0] > right}
    # the hours are drawn the same as the badges, and what follows them is the colon
    check('%s screen shows %d badges' % (screen, n), len(badges) > 8 and badges == hours and is_colon(rest),
          '(%d and %d pixels)' % (len(badges), len(hours)))


def set_badges(e, j, k):
    body = ''.join('\t%s %s\n' % ('setflag' if i < j else 'clearflag', f) for i, f in enumerate(JOHTO))
    body += ''.join('\t%s %s\n' % ('setflag' if i < k else 'clearflag', f) for i, f in enumerate(KANTO))
    script(e, body, 30)
    for _ in range(300):
        if not e.r8(e.sym['sScriptContext2Enabled']): break
        e.f(4)
    e.w16(e.r32('gSaveBlock2Ptr') + 0x0E, j + k)
    return sum(flag(e, f) for f in JOHTO), sum(flag(e, f) for f in KANTO)


def save_window(e):
    run_script(e, '\tspecial SaveGame\n\twaitstate\n\treleaseall\n\tend\n')
    e.f(150)


def save_and_reset(e):
    for _ in range(40):
        e.press('A', 2, 20)
        if not e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']:
            break
    e.f(10, 'A', 'B', 'START', 'SELECT')
    for i in range(300):
        e.f(20)
        if e.cb2() == e.sym['CB2_MainMenu']:
            e.f(150)
            return True
        e.press('A' if i % 4 else 'START')
    return False


def main():
    e = Emu(); base(e)
    for j, k in CASES:
        n = j + k
        check('%d Johto and %d Kanto badges set' % (j, k), set_badges(e, j, k) == (j, k))
        save_window(e)
        same_number(e, 'save', n)
        check('saved and back at the main menu (%d)' % n, save_and_reset(e))
        same_number(e, 'continue', n)
        # CONTINUE
        for _ in range(300):
            e.press('A', 2, 18)
            if e.cb2() == e.sym['CB2_Overworld'] and not e.r8(e.sym['sScriptContext2Enabled']):
                break
        e.f(60)
        got = sum(flag(e, f) for f in JOHTO), sum(flag(e, f) for f in KANTO)
        check('after loading: still %d and %d badges' % (j, k), e.cb2() == e.sym['CB2_Overworld'] and got == (j, k), str(got))
    e.quit()
    print('FAILED: %s' % bad if bad else 'PASS')
    sys.exit(1 if bad else 0)


main()
