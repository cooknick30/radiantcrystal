"""Trade evolutions without trading (Delta has no link cable for GBA games).

Every Pokemon that Crystal evolves by trade must have a way to evolve alone:

  Kadabra, Machoke, Graveler, Haunter        at level 37
  Poliwhirl / Slowpoke + King's Rock,        on the next level-up while holding
  Onix / Scyther + Metal Coat,               the item (the item is used up)
  Seadra + Dragon Scale, Porygon + Up-Grade

Part 1 asks the game's own GetEvolutionTargetSpecies (a small routine in spare
RAM calls it) for each of them and for the cases that must NOT evolve (a level
too low, no item, the wrong item, an Everstone). It also reads the evolution
table for any trade-only species left over.

Part 2 plays it: a Rare Candy from the Bag on a Lv. 36 Kadabra and on an Onix
holding a Metal Coat, through the evolution scene, then save, reset, Continue.

    python3 porting/playtest/regress/trade_evos.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/trade_evos.py

Screenshots go to $PLAYTEST_OUT/trade_evo_<what>.png.
"""
import sys, os, re, struct, subprocess, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
from midgame_saves import save_reset_continue
from field_moves import bag_use, leave_menus

PARAM, CODE = 0x0203E000, 0x0203E100
bad = []

STUB = r'''
typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
struct P { u32 mode, species, level, item, result, done; };
#define P ((volatile struct P *)0x0203E000)
extern void CreateMon(void *, u16, u8, u8, u8, u32, u8, u32);
extern void SetMonData(void *, int, const void *);
extern u16 GetEvolutionTargetSpecies(void *, u8, u16);
extern u8 gEnemyParty[], gPlayerParty[];
/* mode 0: what would this Pokemon become on a level-up?  mode 1: put it first in the party. */
void Run(void)
{
    void *mon = P->mode ? (void *)gPlayerParty : (void *)gEnemyParty;
    u16 item = P->item;
    CreateMon(mon, P->species, P->level, 32, 0, 0, 0, 0);
    SetMonData(mon, 12 /* MON_DATA_HELD_ITEM */, &item);
    if (!P->mode)
        P->result = GetEvolutionTargetSpecies(mon, 0, 0);
    P->done = 1;
}
'''


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def load_stub(e):
    with tempfile.TemporaryDirectory() as d:
        open(d + '/s.c', 'w').write(STUB)
        cmd = (f'arm-none-eabi-gcc -mthumb -mcpu=arm7tdmi -mthumb-interwork -Os -ffreestanding -c -o {d}/s.o {d}/s.c && '
               f'arm-none-eabi-ld -Ttext=0x{CODE:x} -e Run --just-symbols={ROMDIR}/CrystalDust_legacy.elf -o {d}/s.elf {d}/s.o && '
               f'arm-none-eabi-objcopy -O binary -j .text {d}/s.elf {d}/s.bin && arm-none-eabi-nm {d}/s.elf | grep " Run$"')
        r = subprocess.run(cmd, shell=True, capture_output=True, text=True)
        if r.returncode:
            raise RuntimeError(r.stderr[-3000:])
        entry = int(r.stdout.split()[0], 16) | 1
        e.w(CODE, open(d + '/s.bin', 'rb').read())
    return entry


def call(e, entry, mode, species, level, item='ITEM_NONE'):
    e.w(PARAM, struct.pack('<6I', mode, const(species), level, const(item), 0, 0))
    run_script(e, '\tcallnative 0x%x\n\treleaseall\n\tend\n' % entry)
    for _ in range(200):
        e.f(2)
        if e.r32(PARAM + 20) and not e.r8(e.sym['sScriptContext2Enabled']):
            break
    if not e.r32(PARAM + 20):
        raise RuntimeError('stub did not run')
    return e.r32(PARAM + 16)


LEVEL = [('SPECIES_KADABRA', 'SPECIES_ALAKAZAM'), ('SPECIES_MACHOKE', 'SPECIES_MACHAMP'),
         ('SPECIES_GRAVELER', 'SPECIES_GOLEM'), ('SPECIES_HAUNTER', 'SPECIES_GENGAR')]
ITEM = [('SPECIES_POLIWHIRL', 'ITEM_KINGS_ROCK', 'SPECIES_POLITOED', 'SPECIES_NONE'),
        ('SPECIES_SLOWPOKE', 'ITEM_KINGS_ROCK', 'SPECIES_SLOWKING', 'SPECIES_NONE'),
        ('SPECIES_ONIX', 'ITEM_METAL_COAT', 'SPECIES_STEELIX', 'SPECIES_NONE'),
        ('SPECIES_SCYTHER', 'ITEM_METAL_COAT', 'SPECIES_SCIZOR', 'SPECIES_NONE'),
        ('SPECIES_SEADRA', 'ITEM_DRAGON_SCALE', 'SPECIES_KINGDRA', 'SPECIES_NONE'),
        ('SPECIES_PORYGON', 'ITEM_UP_GRADE', 'SPECIES_PORYGON2', 'SPECIES_NONE')]
# Hoenn species nobody can catch in this game: left as they are.
NOT_IN_GAME = {'SPECIES_CLAMPERL'}


def table_check():
    """Every species with a trade evolution also has the same target by level or held item."""
    src = open(ROMDIR + '/src/data/pokemon/evolution.h').read()
    left = []
    for sp_, body in re.findall(r'\[(SPECIES_\w+)\]\s*=\s*\{(.*?)\},?\s*(?=\n\s*\[|\n\};)', src, re.S):
        evos = re.findall(r'\{(EVO_\w+),\s*(\w+),\s*(SPECIES_\w+)\}', body)
        for m, p, t in evos:
            if m == 'EVO_TRADE' and not any(m2 == 'EVO_LEVEL' and t2 == t for m2, _, t2 in evos):
                left.append(sp_)
            if m == 'EVO_TRADE_ITEM' and not any(m2 == 'EVO_LEVEL_ITEM' and p2 == p and t2 == t for m2, p2, t2 in evos):
                left.append(sp_)
    left = sorted(set(left) - NOT_IN_GAME)
    check('no trade-only evolution left in the table', not left, ', '.join(left))


def first(e):
    return decode_mon(bytes(e.r(e.sym['gPlayerParty'], 100)))


def candy(e, entry, species, level, item, want, tag):
    call(e, entry, 1, species, level, item)
    script(e, '\tadditem ITEM_RARE_CANDY, 1')
    r = bag_use(e, 'ITEM_RARE_CANDY', 0)
    shot = False
    for i in range(400):
        m = first(e)
        if m['species'] == const(want):
            break
        if not shot and e.cb2() == e.sym.get('CB2_EvolutionSceneUpdate'):
            e.f(200); e.shot(os.path.join(OUT, 'trade_evo_%s%s.png' % (tag, SS_TAG))); shot = True
        e.press('A', 2, 18)
    m = first(e)
    check('Rare Candy on %s Lv. %d%s: becomes %s' % (species[8:], level, ' holding ' + item[5:] if item != 'ITEM_NONE' else '', want[8:]),
          m['species'] == const(want) and m['level'] == level + 1, 'bag: %s, now %s Lv. %d' % (r, sp(m['species']), m['level']))
    if item != 'ITEM_NONE':
        check('  the %s is used up' % item[5:], m['item'] == 0, it(m['item']) if m['item'] else '')
    for _ in range(60):
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            break
        e.press('B', 2, 30)
    check('  back in the field afterwards', e.cb2() == e.sym['CB2_Overworld'] and not busy(e))
    return bytes(e.r(e.sym['gPlayerParty'], 100))


def main():
    table_check()
    e = Emu()
    base(e)
    warp(e, 'MAP_ROUTE29', 20, 8)
    entry = load_stub(e)
    N = const('SPECIES_NONE')
    for pre, post in LEVEL:
        check('%s Lv. 36 does not evolve yet' % pre[8:], call(e, entry, 0, pre, 36) == N)
        got = call(e, entry, 0, pre, 37)
        check('%s Lv. 37 becomes %s' % (pre[8:], post[8:]), got == const(post), sp(got))
        check('%s Lv. 60 holding an Everstone stays' % pre[8:], call(e, entry, 0, pre, 60, 'ITEM_EVERSTONE') == N)
    for pre, item, post, plain in ITEM:
        got = call(e, entry, 0, pre, 20, item)
        check('%s holding %s becomes %s' % (pre[8:], item[5:], post[8:]), got == const(post), sp(got))
        got = call(e, entry, 0, pre, 20)
        check('%s holding nothing does not' % pre[8:], got == const(plain), sp(got))
        other = 'ITEM_METAL_COAT' if item != 'ITEM_METAL_COAT' else 'ITEM_KINGS_ROCK'
        got = call(e, entry, 0, pre, 20, other)
        check('%s holding %s does not' % (pre[8:], other[5:]), got == const(plain), sp(got))
    got = call(e, entry, 0, 'SPECIES_SLOWPOKE', 37)
    check('SLOWPOKE Lv. 37 holding nothing becomes SLOWBRO', got == const('SPECIES_SLOWBRO'), sp(got))
    got = call(e, entry, 0, 'SPECIES_SLOWPOKE', 37, 'ITEM_KINGS_ROCK')
    check("SLOWPOKE Lv. 37 holding KINGS_ROCK becomes SLOWKING", got == const('SPECIES_SLOWKING'), sp(got))

    # In play.
    raw_a = candy(e, entry, 'SPECIES_KADABRA', 36, 'ITEM_NONE', 'SPECIES_ALAKAZAM', 'alakazam')
    pp = e.sym['gPlayerParty']
    e.w(pp + 100, raw_a)
    raw_s = candy(e, entry, 'SPECIES_ONIX', 10, 'ITEM_METAL_COAT', 'SPECIES_STEELIX', 'steelix')
    ok = save_reset_continue(e)
    check('save, reset, Continue', ok)
    pp = e.sym['gPlayerParty']
    check('Steelix and Alakazam are unchanged after Continue',
          bytes(e.r(pp, 100)) == raw_s and bytes(e.r(pp + 100, 100)) == raw_a,
          '%s, %s' % (sp(first(e)['species']), sp(decode_mon(bytes(e.r(pp + 100, 100)))['species'])))
    e.shot(os.path.join(OUT, 'trade_evo_after_continue%s.png' % SS_TAG))
    print('FAILED: ' + ', '.join(bad) if bad else 'all OK')
    e.quit()
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
