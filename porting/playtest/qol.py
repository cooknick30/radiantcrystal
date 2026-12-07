# qol.py: checks the quality-of-life features on whichever emulator host
# emu.py starts (mGBA by default, EMU_HOST=hr for VBA-M, Delta's core):
#
#   - text speed: INSTANT prints a message at once, holding B fast-forwards
#     any speed, MID/FAST keep their pace
#   - Repel: when one wears off the game offers another (same kind first,
#     then any kind), YES uses it, NO or an empty bag just says it wore off
#   - INSTANT and an active Repel survive saving and continuing
#
#   python3 porting/playtest/qol.py
#   EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/qol.py
#
# Exits non-zero on the first failed check; screenshots go to $PLAYTEST_OUT/qol_*.png.
import os, sys, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from emu import *

SAVE = os.path.join(OUT, 'qol.sav')
TEXT = 'This line is long enough to time\\nhow fast the game prints a message.'
SPEED = {'SLOW': 0, 'MID': 1, 'FAST': 2, 'INSTANT': 3}
REPEL, SUPER, MAX = 1, 2, 3


def fail(msg, e=None, shot='fail'):
    if e:
        e.shot(os.path.join(OUT, 'qol_%s.png' % shot))
    print('FAIL:', msg)
    sys.exit(1)


def to_overworld(e, max_steps=400):
    for i in range(max_steps):
        e.f(20)
        if e.cb2() == e.sym['CB2_Overworld']:
            e.f(120)
            return
        e.press('A' if i % 5 else 'START')
    fail('never reached the overworld', e, 'boot')


def idle(e):
    return not e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']


def wait_idle(e, maxf=900):
    for _ in range(maxf // 4):
        if idle(e):
            return True
        e.f(4)
    return False


def script(e, body, frames=8):
    run_script(e, body + '\n\treleaseall\n\tend\n')
    e.f(frames)
    wait_idle(e)


def get_var(e, v):
    script(e, '\tcopyvar VAR_0x8000, %s' % v)
    return e.r16(e.sym['gSpecialVar_0x8000'])


def item_count(e, item):
    for n in range(5, 0, -1):
        script(e, '\tcheckitem %s, %d\n\tcopyvar VAR_0x8000, VAR_RESULT' % (item, n))
        if e.r16(e.sym['gSpecialVar_0x8000']):
            return n
    return 0


def text_speed(e):
    return e.r16(e.r32('gSaveBlock2Ptr') + 0x14) & 7


def set_text_speed(e, s):
    a = e.r32('gSaveBlock2Ptr') + 0x14
    e.w16(a, (e.r16(a) & ~7) | s)


def printer0_active(e):
    # gTextPrinters[0].active: template (0x10) + callback (4) + subStruct (7)
    return e.r8(e.sym['gTextPrinters'] + 0x1B)


def frames_to_print(e, speed, hold_b=False):
    set_text_speed(e, SPEED[speed])
    run_script(e, '\tlockall\n\tmessage Text\n\twaitmessage\n\twaitbuttonpress\n\treleaseall\n\tend\nText:\n\t.string "%s$"' % TEXT)
    keys = ('B',) if hold_b else ()
    started = None
    for i in range(1, 600):
        e.f(1, *keys)
        if started is None and printer0_active(e):
            started = i
        elif started is not None and not printer0_active(e):
            n = i - started
            break
    else:
        fail('message never finished printing at %s' % speed, e, 'text_%s' % speed)
    e.shot(os.path.join(OUT, 'qol_text_%s%s.png' % (speed, '_holdB' if hold_b else '')))
    e.f(4)
    e.press('A', after=20)
    if not wait_idle(e):
        fail('message box did not close at %s' % speed, e, 'text_close')
    return n


def yesno_open(e):
    f = e.sym['Task_HandleYesNoInput'] & ~1
    t = e.r('gTasks', 16 * 40)
    return any(struct.unpack_from('<I', t, i * 40)[0] & ~1 == f and t[i * 40 + 4] for i in range(16))


def walk_until_script(e):
    """Step left/right until a script starts (the Repel running out)."""
    for i in range(4):
        d = 'LEFT' if i % 2 == 0 else 'RIGHT'
        e.f(16, d)
        e.f(8)
        if not idle(e):
            return True
    return False


def wait_yesno(e, maxf=600):
    for _ in range(maxf // 4):
        if yesno_open(e):
            return True
        e.f(4)
        if idle(e):
            return False
    return False


def repel_runs_out(e, kind, answer, label):
    """Arms a Repel of `kind` with one step left and walks. Returns
    (offered, item name in the prompt)."""
    script(e, '\tsetvar VAR_REPEL_STEP_COUNT, %d' % (kind << 8 | 1))
    if not walk_until_script(e):
        fail('%s: the Repel never ran out' % label, e, label)
    offered = wait_yesno(e)
    name = decode(e.r('gStringVar1', 16)) if offered else None
    e.shot(os.path.join(OUT, 'qol_repel_%s.png' % label))
    if offered:
        e.f(10)  # the yes/no box ignores input for its first frames
        e.press(answer, after=30)
    for _ in range(12):
        if idle(e):
            break
        e.press('A', after=30)
    if not wait_idle(e):
        fail('%s: the script never ended' % label, e, label)
    return offered, name


if os.path.exists(SAVE):
    os.remove(SAVE)
e = Emu(save=SAVE)
to_overworld(e)
print('overworld ok on', os.environ.get('EMU_HOST', 'h'))

# 1. Text speed.
t = {s: frames_to_print(e, s) for s in ('MID', 'FAST', 'INSTANT')}
t['MID+B'] = frames_to_print(e, 'MID', hold_b=True)
print('frames to print a 2-line message:', t)
if not t['MID'] > t['FAST'] > 4 * t['INSTANT']:
    fail('text speeds out of order: %s' % t)
if t['INSTANT'] > 4:
    fail('INSTANT took %d frames' % t['INSTANT'])
if t['MID+B'] > 4:
    fail('holding B at MID took %d frames' % t['MID+B'])
print('text speed ok')

# 2. Repel wore off.
script(e, '\tsetflag FLAG_SYS_POKEMON_GET\n\tadditem ITEM_SUPER_REPEL, 1\n\tadditem ITEM_REPEL, 1')
offered, name = repel_runs_out(e, SUPER, 'A', 'yes_same_kind')
if not offered or 'SUPER' not in name.upper():
    fail('Super Repel ran out: expected an offer of a Super Repel, got %s' % name, e, 'repel1')
v = get_var(e, 'VAR_REPEL_STEP_COUNT')
if v != (SUPER << 8 | 200) or item_count(e, 'ITEM_SUPER_REPEL') != 0:
    fail('YES did not use the Super Repel (var %#x)' % v, e, 'repel1b')
print('repel: offered %s, YES used it (200 steps)' % name)

offered, name = repel_runs_out(e, SUPER, 'B', 'no_other_kind')
if not offered or 'SUPER' in name.upper() or 'REPEL' not in name.upper():
    fail('with no Super Repel left, expected an offer of a Repel, got %s' % name, e, 'repel2')
if get_var(e, 'VAR_REPEL_STEP_COUNT') != 0 or item_count(e, 'ITEM_REPEL') != 1:
    fail('NO still used a Repel (var %#x, repels %d)' % (get_var(e, 'VAR_REPEL_STEP_COUNT'), item_count(e, 'ITEM_REPEL')), e, 'repel2b')
print('repel: offered %s instead, NO kept it' % name)

script(e, '\tremoveitem ITEM_REPEL, 1')
offered, _ = repel_runs_out(e, REPEL, 'A', 'none_left')
if offered or get_var(e, 'VAR_REPEL_STEP_COUNT') != 0:
    fail('with no Repels left the game still offered one', e, 'repel3')
print('repel: none left, plain message')

# An old save's Repel (steps only, no kind) still counts down and offers one.
script(e, '\tadditem ITEM_MAX_REPEL, 1')
offered, name = repel_runs_out(e, 0, 'A', 'old_save')
if not offered or 'MAX' not in name.upper() or get_var(e, 'VAR_REPEL_STEP_COUNT') != (MAX << 8 | 250):
    fail('old-format Repel: expected a Max Repel offer, got %s' % name, e, 'repel4')
print('repel: old-format counter ok, Max Repel used')

# 3. A wild battle at INSTANT: messages keep working and the move menu shows
#    the category icon (Smokescreen status, Ember special, Quick Attack physical).
from battle import run_battle, F_ACTION, F_MOVE
set_text_speed(e, SPEED['INSTANT'])
script(e, '\tgivemon SPECIES_TYPHLOSION, 40, ITEM_NONE\n\tsetmonmove 0, 3, MOVE_HIDDEN_POWER\n'
          '\tsetwildbattle SPECIES_RATTATA, 5, ITEM_NONE\n\tdowildbattle', frames=30)
ctl = lambda: e.r32(e.sym['gBattlerControllerFuncs']) & ~1
for _ in range(400):
    if ctl() == F_ACTION:
        break
    e.f(2, 'A')
    e.f(4)
e.f(10)
e.press('A', after=30)
if ctl() != F_MOVE:
    fail('never reached the move menu', e, 'battle_menu')
for i, k in enumerate(('', 'RIGHT', 'DOWN', 'LEFT')):
    if k:
        e.press(k, after=12)
    e.shot(os.path.join(OUT, 'qol_move_menu_%d.png' % i))
e.press('B', after=20)
outcome = run_battle(e, log=lambda s: None)
if outcome != 1 or not wait_idle(e):
    fail('battle at INSTANT did not end in a win (outcome %s)' % outcome, e, 'battle')
print('battle at INSTANT ok, move menu shots in qol_move_menu_*.png')

# 4. Save with INSTANT text and the Max Repel active, then continue.
set_text_speed(e, SPEED['INSTANT'])
run_script(e, 'special SaveGame\n\twaitstate\n\treleaseall\n\tend')
for _ in range(12):
    e.press('A', after=60)
e.f(120)
e.quit()

e = Emu(save=SAVE)
to_overworld(e)
ts, v = text_speed(e), get_var(e, 'VAR_REPEL_STEP_COUNT')
e.shot(os.path.join(OUT, 'qol_continue.png'))
if ts != SPEED['INSTANT'] or v != (MAX << 8 | 250):
    fail('after continuing: text speed %d, repel var %#x' % (ts, v), e, 'continue')
n = frames_to_print(e, 'INSTANT')
if n > 4:
    fail('INSTANT after continuing took %d frames' % n)
e.quit()
print('save + continue ok (INSTANT kept, Max Repel still active)')
print('PASS')
