# smoke.py: boot -> title -> new game -> save -> reload, on whichever emulator
# host emu.py starts (EMU_HOST=hr for VBA-M, Delta's core). Exits non-zero on
# the first step that fails; screenshots go to $PLAYTEST_OUT/smoke_*.png.
#
#   EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/smoke.py
import os, sys, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from emu import *

SAVE = os.path.join(OUT, 'smoke.sav')
FLASH_SIZE = 0x20000
SECTOR_SIGNATURE = 0x08012025


def fail(msg, e=None, shot='fail'):
    if e:
        e.shot(os.path.join(OUT, 'smoke_%s.png' % shot))
    print('FAIL:', msg)
    sys.exit(1)


def to_overworld(e, label, max_steps=400):
    """Press through the title and menus until the overworld runs. Returns the
    callbacks seen on the way."""
    rev = {}
    for k, v in e.sym.items():
        rev.setdefault(v, k)
    seen, last = [], None
    title_task = e.sym['Task_TitleScreenProcessInput']
    for i in range(max_steps):
        e.f(20)
        c = e.cb2()
        tasks = e.r('gTasks', 16 * 40)
        if any(struct.unpack_from('<I', tasks, t * 40)[0] & ~1 == title_task and tasks[t * 40 + 4]
               for t in range(16)) and 'TITLE' not in seen:
            seen.append('TITLE')
        if c != last:
            seen.append(rev.get(c, hex(c)))
            last = c
        if c == e.sym['CB2_Overworld']:
            e.f(120)
            return seen
        e.press('A' if i % 5 else 'START')
    fail('%s: never reached the overworld (callbacks: %s)' % (label, ', '.join(seen)), e, label)


def where(e):
    sb1 = e.r32('gSaveBlock1Ptr')
    x, y = struct.unpack('<hh', e.r(sb1, 4))
    group, num = struct.unpack('<bb', e.r(sb1 + 4, 2))
    name = e.r(e.r32('gSaveBlock2Ptr'), 8)
    return dict(map=(group, num), pos=(x, y), name=decode(name))


def save_ok(path):
    if not os.path.exists(path) or os.path.getsize(path) < FLASH_SIZE:
        return False
    d = open(path, 'rb').read()
    return any(struct.unpack_from('<I', d, s * 0x1000 + 0xFF8)[0] == SECTOR_SIGNATURE for s in range(28))


if os.path.exists(SAVE):
    os.remove(SAVE)

# 1. Boot to the title screen and start a new game.
e = Emu(save=SAVE)
seen = to_overworld(e, 'new_game')
if 'TITLE' not in seen:
    fail('the title screen never showed (callbacks: %s)' % ', '.join(seen), e, 'title')
# Take a few steps so the saved position differs from a new game's.
start = where(e)
for k in ('DOWN', 'DOWN', 'LEFT'):
    e.press(k, hold=16, after=30)
before = where(e)
if before['pos'] == start['pos']:
    fail('the player could not move (still at %s)' % (start['pos'],), e, 'move')
e.shot(os.path.join(OUT, 'smoke_new_game.png'))
print('new game ok:', before)

# 2. Save through the game's own save dialog.
run_script(e, 'special SaveGame\n\twaitstate\n\treleaseall\n\tend')
for _ in range(12):
    e.press('A', after=60)
e.f(120)
e.shot(os.path.join(OUT, 'smoke_saved.png'))
e.quit()
if not save_ok(SAVE):
    fail('no valid save data was written')
print('save ok')

# 3. Reload the save and continue.
e = Emu(save=SAVE)
seen = to_overworld(e, 'continue')
if 'CB2_NewGame' in seen:
    fail('the main menu started a new game instead of continuing', e, 'continue')
after = where(e)
e.shot(os.path.join(OUT, 'smoke_continue.png'))
e.quit()
if after != before:
    fail('continued game differs: saved %s, loaded %s' % (before, after))
print('reload ok:', after)
print('PASS')
