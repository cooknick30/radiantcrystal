"""The summary screen marks a shiny Pokemon with a star.

Puts a shiny Pokemon, a plain one and a shiny egg in the party (made by the
game's own CreateMon, rolled until it comes out as wanted), opens the summary
screen from the party menu as a player does and checks:

  * the shiny one shows the star on every page (INFO, SKILLS, MOVES, the move
    details) and the star's colours are really on the screen
  * the plain one and the egg show no star; UP/DOWN between them switches the
    star on and off, and it comes back for the shiny one
  * the star's sprite, picture and palette are freed with the screen (opening
    and closing it ten times leaks nothing)
  * a shiny Pokemon in a PC box shows the star on the box's summary screen
  * after save, reset and Continue the star still shows for the same Pokemon
  * a shiny Pokemon met in a real wild battle and caught with a ball shows it
  * "ID No" with five wide digits fits in its box (it was cut off at the right)

    python3 porting/playtest/regress/shiny_star.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/shiny_star.py

Screenshots go to $PLAYTEST_OUT/shiny_star_<what>.png.
"""
import sys, os, struct, subprocess, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
from midgame_saves import save_reset_continue
from PIL import Image

PARAM, CODE = 0x0203E000, 0x0203E100
SPRITE_SIZE, MAX_SPRITES = 0x48, 64    # this build's Sprite starts with two tag fields
STAR_X, STAR_Y = 65, 40
bad = []

STUB = r'''
typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
struct P { u32 mode, slot, species, level, wantShiny, done, tries; };
#define P ((volatile struct P *)0x0203E000)
extern void CreateMon(void *, u16, u8, u8, u8, u32, u8, u32);
extern u8 IsMonShiny(void *);
extern void SetMonData(void *, int, const void *);
extern void BoxMonAtToMon(u8, u8, void *);
extern void SetBoxMonAt(u8, u8, void *);
extern void ShowPokemonSummaryScreen(u8, void *, u8, u8, void (*)(void));
extern void CB2_ReturnToFieldContinueScriptPlayMapMusic(void);
extern u8 *gPokemonStoragePtr;
extern u8 gPlayerParty[];
/* mode 0: make party[slot] a new Pokemon that is (not) shiny.
 * mode 1: turn party[slot] into an egg.
 * mode 2: copy party[slot] into box 1, place `species`.
 * mode 3: open the summary screen the PC uses on box 1 (two Pokemon), at place `slot`. */
void Run(void)
{
    void *mon = gPlayerParty + 100 * P->slot;
    if (P->mode == 0)
    {
        u32 i;
        for (i = 0; i < 20000; i++)
        {
            CreateMon(mon, P->species, P->level, 32, 0, 0, 0, 0);
            P->tries++;
            if ((IsMonShiny(mon) != 0) == (P->wantShiny != 0))
                break;
        }
    }
    else if (P->mode == 1)
    {
        u8 one = 1;
        SetMonData(mon, 45, &one);
    }
    else if (P->mode == 2)
    {
        SetBoxMonAt(0, P->species, mon);
    }
    else
    {
        ShowPokemonSummaryScreen(2 /* PSS_MODE_BOX */, gPokemonStoragePtr + 4, P->slot, 1, CB2_ReturnToFieldContinueScriptPlayMapMusic);
    }
    P->done = 1;
}
'''


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def shot(e, name):
    p = os.path.join(OUT, 'shiny_star_%s%s.png' % (name, SS_TAG))
    e.shot(p)
    return p


def load_stub(e):
    with tempfile.TemporaryDirectory() as d:
        open(d + '/s.c', 'w').write(STUB)
        cmd = (f'arm-none-eabi-gcc -mthumb -mcpu=arm7tdmi -mthumb-interwork -Os -ffreestanding -fno-toplevel-reorder -c -o {d}/s.o {d}/s.c && '
               f'arm-none-eabi-ld -Ttext=0x{CODE:x} -e Run --just-symbols={ROMDIR}/CrystalDust_legacy.elf -o {d}/s.elf {d}/s.o && '
               f'arm-none-eabi-objcopy -O binary -j .text {d}/s.elf {d}/s.bin && arm-none-eabi-nm {d}/s.elf | grep " Run$"')
        r = subprocess.run(cmd, shell=True, capture_output=True, text=True)
        if r.returncode:
            raise RuntimeError(r.stderr[-3000:])
        entry = int(r.stdout.split()[0], 16) | 1
        e.w(CODE, open(d + '/s.bin', 'rb').read())
    return entry


def call(e, entry, mode, slot, species=0, level=30, shiny=0):
    e.w(PARAM, struct.pack('<7I', mode, slot, species, level, shiny, 0, 0))
    run_script(e, '\tcallnative 0x%x\n\treleaseall\n\tend\n' % entry)
    # Mode 0 rolls until the game's own 1 in 500 comes up, about 4.3 frames a
    # try: 8,000 frames covered only 1,850 tries, which one run in forty
    # exceeds ("stub did not run" in CI). Wait for the stub's whole loop.
    for _ in range(50000 if mode == 0 else 4000):
        e.f(2)
        if e.r32(PARAM + 20) and not e.r8(e.sym['sScriptContext2Enabled']):
            break
    if not e.r32(PARAM + 20):
        raise RuntimeError('stub did not run')
    return e.r32(PARAM + 24)


def open_box_summary(e, entry, place):
    e.w(PARAM, struct.pack('<7I', 3, place, 0, 0, 0, 0, 0))
    run_script(e, '\tfadescreen 1\n\tcallnative 0x%x\n\twaitstate\n\treleaseall\n\tend\n' % entry)
    e.f(240)


def star(e):
    """The star's sprite: None when there is none, else (visible, x, y)."""
    tmpl = e.sym['sSpriteTemplate_ShinyStar']
    found = []
    for i in range(MAX_SPRITES):
        a = e.sym['gSprites'] + i * SPRITE_SIZE
        if e.r8(a + 0x42) & 1 and e.r32(a + 0x18) == tmpl:
            x, y = struct.unpack('<hh', e.r(a + 0x24, 4))
            found.append((not e.r8(a + 0x42) & 4, x, y))
    if len(found) > 1:
        check('only one star sprite', False, str(found))
    return found[0] if found else None


def shown(e):
    s = star(e)
    return bool(s and s[0])


def star_pixels(path):
    """How many pixels in the star's 16x16 square are its yellow."""
    im = Image.open(path).convert('RGB')
    n = 0
    for y in range(STAR_Y - 8, STAR_Y + 8):
        for x in range(STAR_X - 8, STAR_X + 8):
            r, g, b = im.getpixel((x, y))
            if r > 200 and g > 170 and b < 110:
                n += 1
    return n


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


def open_summary(e, slot=0):
    out(e)
    keys(e, 'START', 'w20')
    # the start menu remembers its cursor: step from wherever it is to POKéMON
    for _ in range(8):
        c = e.r8(e.sym['sStartMenuCursorPos'])
        if c == 1:
            break
        keys(e, 'DOWN' if c < 1 else 'UP', 'w4')
    keys(e, 'A', 'w100')
    for _ in range(slot):
        keys(e, 'DOWN', 'w6')
    keys(e, 'A', 'w20', 'A', 'w120')


def sprite_use(e):
    """Sprites in use."""
    return sum(1 for i in range(MAX_SPRITES) if e.r8(e.sym['gSprites'] + i * SPRITE_SIZE + 0x42) & 1)


ID_BOX = (168, 32, 232, 48)        # the ID No. window on the INFO page, in pixels


def id_fits(path):
    """(ok, detail): the white ID No. text lies inside its window with a
    pixel to spare for its shadow on the right."""
    im = Image.open(path).convert('RGB')
    x0, y0, x1, y1 = ID_BOX
    xs = [x for y in range(y0 + 1, y1 - 1) for x in range(x0 - 8, x1 + 8)
          if min(im.getpixel((x, y))) > 230]
    if len(xs) < 60:
        return False, 'only %d text pixels found' % len(xs)
    return x0 <= min(xs) and max(xs) + 1 < x1, 'text spans x %d..%d, window %d..%d' % (min(xs), max(xs), x0, x1 - 1)


def catch_shiny(e):
    """Meets a forced-shiny Gyarados in a real wild battle (the Lake of Rage
    script's own steps) and catches it with a Master Ball. Returns its slot."""
    import battle
    count = e.r8(e.sym['gPlayerPartyCount'])
    script(e, '\tadditem ITEM_MASTER_BALL, 1\n')
    run_script(e, '\tsetwildbattle SPECIES_GYARADOS, 30, ITEM_NONE\n\tspecial Crystal_MakeScriptedWildMonShiny\n'
                  '\tdowildbattle\n\treleaseall\n\tend\n')
    ctl = e.sym['gBattlerControllerFuncs']
    for i in range(3000):
        e.f(2)
        if (e.r32(ctl) & ~1) == battle.F_ACTION & ~1:
            break
        if i % 20 == 0:
            e.press('A', 2, 4)
    e.f(30)
    shot(e, 'wild_battle')
    keys(e, 'RIGHT', 'A', 'w90')                 # BAG
    for _ in range(6):                           # to the POKé BALLS pocket
        if e.r8(e.sym['gBagPositionStruct'] + 5) == 1:    # POCKET_POKE_BALLS - 1
            break
        keys(e, 'RIGHT', 'w40')
    keys(e, 'A', 'w30', 'A', 'w600')             # MASTER BALL, USE
    for i in range(400):
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            break
        e.press('B', 2, 20)
    e.f(60)
    return count if e.r8(e.sym['gPlayerPartyCount']) == count + 1 else None


def look(e, tag, want, what):
    p = shot(e, tag)
    s = star(e)
    px = star_pixels(p)
    if want:
        check('%s: star shown' % what, shown(e) and px >= 44, 'sprite %s, %d yellow pixels' % (s, px))
    else:
        check('%s: no star' % what, not shown(e) and px < 5, 'sprite %s, %d yellow pixels' % (s, px))


def main():
    e = Emu()
    base(e)
    # a trainer ID of five wide digits, the hardest case for the ID No. box
    sb2 = e.r32('gSaveBlock2Ptr')
    e.w(sb2 + 0xA, struct.pack('<I', 0x12340000 | 48888))
    entry = load_stub(e)
    t = call(e, entry, 0, 0, const('SPECIES_PIDGEOTTO'), 30, 1)
    check('made a shiny Pokemon with the game\'s own roll', True, 'after %d tries' % t)
    call(e, entry, 0, 1, const('SPECIES_FLAAFFY'), 30, 0)
    call(e, entry, 0, 2, const('SPECIES_TOGEPI'), 5, 1)
    call(e, entry, 1, 2)
    call(e, entry, 0, 3, const('SPECIES_GYARADOS'), 30, 1)
    call(e, entry, 2, 3, 0)                       # a shiny Gyarados into box 1, place 1
    call(e, entry, 0, 3, const('SPECIES_UMBREON'), 30, 0)
    call(e, entry, 2, 3, 1)                       # and a plain Umbreon beside it
    before = sprite_use(e)

    open_summary(e, 0)
    look(e, 'shiny_info', True, 'shiny Pokemon, INFO page')
    check('"ID No48888" fits in its box', *id_fits(os.path.join(OUT, 'shiny_star_shiny_info%s.png' % SS_TAG)))
    check('star sits in the corner of the picture', star(e) and star(e)[1:] == (STAR_X, STAR_Y), str(star(e)))
    keys(e, 'RIGHT', 'w40'); look(e, 'shiny_skills', True, 'shiny Pokemon, SKILLS page')
    keys(e, 'RIGHT', 'w40'); look(e, 'shiny_moves', True, 'shiny Pokemon, MOVES page')
    keys(e, 'A', 'w40'); look(e, 'shiny_move_detail', True, 'shiny Pokemon, move details')
    keys(e, 'B', 'w40', 'LEFT', 'w40', 'LEFT', 'w40')
    keys(e, 'DOWN', 'w90'); look(e, 'plain_info', False, 'plain Pokemon')
    keys(e, 'RIGHT', 'w40'); look(e, 'plain_skills', False, 'plain Pokemon, SKILLS page')
    keys(e, 'LEFT', 'w40')
    keys(e, 'DOWN', 'w90'); look(e, 'egg', False, 'shiny egg')
    check('the egg\'s "ID No?????" fits in its box', *id_fits(os.path.join(OUT, 'shiny_star_egg%s.png' % SS_TAG)))
    keys(e, 'UP', 'w90', 'UP', 'w90'); look(e, 'shiny_again', True, 'back on the shiny Pokemon')
    out(e)
    check('star sprite gone with the screen', star(e) is None, str(star(e)))

    for _ in range(10):
        open_summary(e, 0)
        if not shown(e):
            break
        out(e)
    check('ten more visits: star every time, nothing left behind', _ == 9 and sprite_use(e) == before,
          'visit %d, sprites %d (before %d)' % (_ + 1, sprite_use(e), before))

    open_summary(e, 1)
    look(e, 'plain_opened_first', False, 'screen opened on the plain Pokemon')
    keys(e, 'UP', 'w90'); look(e, 'shiny_from_plain', True, 'then UP to the shiny one')
    out(e)

    open_box_summary(e, entry, 0)
    look(e, 'box_shiny', True, 'PC box summary, shiny Pokemon')
    keys(e, 'DOWN', 'w90'); look(e, 'box_plain', False, 'PC box summary, plain Pokemon')
    keys(e, 'UP', 'w90'); look(e, 'box_shiny_again', True, 'PC box summary, back on the shiny one')
    out(e)

    # a shiny met and caught the way a player does it
    for i in range(3, 6):
        e.w(e.sym['gPlayerParty'] + 100 * i, bytes(100))
    e.w8(e.sym['gPlayerPartyCount'], 3)
    slot = catch_shiny(e)
    check('caught a shiny Gyarados in a wild battle', slot == 3, 'slot %s' % slot)
    if slot is not None:
        open_summary(e, slot)
        look(e, 'caught_shiny', True, 'caught shiny Gyarados')
        out(e)

    ok = save_reset_continue(e)
    check('saved, reset, Continue', ok)
    open_summary(e, 0)
    look(e, 'after_continue_shiny', True, 'after Continue, shiny Pokemon')
    keys(e, 'DOWN', 'w90'); look(e, 'after_continue_plain', False, 'after Continue, plain Pokemon')
    out(e)
    open_summary(e, 3)
    look(e, 'after_continue_caught', True, 'after Continue, caught shiny Gyarados')
    out(e)
    entry = load_stub(e)
    open_box_summary(e, entry, 0)
    look(e, 'after_continue_box_shiny', True, 'after Continue, shiny Pokemon in the PC box')
    out(e)

    print('\n%d failed' % len(bad))
    e.quit()
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
