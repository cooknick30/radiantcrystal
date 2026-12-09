"""Shiny rate: about 1 in 500 for the player's newly met Pokemon, nothing else changes.

Creates tens of thousands of Pokemon inside the running game with the game's
own functions (a small routine in spare RAM calls them in a loop) and counts
the shiny ones:

  gift / static (CreateMon as givemon and setwildbattle call it)   ~1 in 500
  wild (CreateWildMon: grass, caves, surf, fishing, trees, rocks)  ~1 in 500
  wild Unown (letter must stay one that is unlocked)               ~1 in 500
  trainers' Pokemon (random OT, never shiny)                       0
  preset OT (in-game trades, Shuckie): Crystal's own 1 in 8192     unchanged

and that the shiny palette test used in battle (personality) always agrees
with the DV test. Then in play: meets a shiny found by the wild roll in a real
battle, keeps one in the party and one in the PC, saves, resets, Continues and
checks both are byte-for-byte the same and still shiny, and that a plain one
kept beside them is still plain.

    python3 porting/playtest/regress/shiny_rate.py [samples]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/shiny_rate.py

Screenshots go to $PLAYTEST_OUT/shiny_<what>.png.
"""
import sys, os, struct, subprocess, tempfile, math
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
import battle
from midgame_saves import save_reset_continue

N = int(sys.argv[1]) if len(sys.argv) > 1 else 60000
RATE = 1 / 500
PARAM, CODE = 0x0203E000, 0x0203E100
bad = []

STUB = r'''
typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
struct P { u32 mode, n, species, level, otType, fn, count, shiny, mismatch, badLetter, maxLetter; };
#define P ((volatile struct P *)0x0203E000)
extern void CreateMon(void *, u16, u8, u8, u8, u32, u8, u32);
extern u8 IsMonShiny(void *);
extern u8 IsShinyOtIdPersonality(u32, u32);
extern u32 GetMonData(void *, int, void *);
extern u8 GetUnownLetterByPersonalityLoByte(u32);
extern u8 gEnemyParty[];
/* mode 0: CreateMon with a random personality; 1: the wild generator at fn;
 * 2: as 1 but stop at the first shiny one. */
void Run(void)
{
    u32 i, n = P->n;
    for (i = 0; i < n; i++)
    {
        u32 pid, shiny;
        if (P->mode == 0)
            CreateMon(gEnemyParty, P->species, P->level, 32, 0, 0, P->otType, 0x1234ABCD);
        else
            ((void (*)(u16, u8, u8))P->fn)(P->species, P->level, 0);
        pid = GetMonData(gEnemyParty, 0, 0);
        shiny = IsMonShiny(gEnemyParty);
        if (shiny != IsShinyOtIdPersonality(GetMonData(gEnemyParty, 1, 0), pid))
            P->mismatch++;
        if (P->species == 201)
        {
            u32 l = GetUnownLetterByPersonalityLoByte(pid);
            if (l > P->maxLetter)
                P->badLetter++;
        }
        P->count++;
        if (shiny)
        {
            P->shiny++;
            if (P->mode == 2)
                return;
        }
    }
}
'''


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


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


def run(e, entry, mode, n, species, level=5, ot=0, fn=0, max_letter=27, chunk=1000):
    """Returns (made, shiny, mismatches, bad letters). Runs chunk Pokemon per script call."""
    tot = [0, 0, 0, 0]
    left = n
    while left > 0:
        k = min(chunk, left)
        e.w(PARAM, struct.pack('<11I', mode, k, const(species), level, ot, fn, 0, 0, 0, 0, max_letter))
        run_script(e, '\tcallnative 0x%x\n\treleaseall\n\tend\n' % entry)
        for _ in range(4000):
            e.f(2)
            if not e.r8(e.sym['sScriptContext2Enabled']):
                break
        c = struct.unpack('<4I', e.r(PARAM + 24, 16))
        if c[0] == 0:
            raise RuntimeError('stub did not run')
        for i in range(4):
            tot[i] += c[i]
        left -= c[0]
        if mode == 2 and c[1]:
            break
    return tot


def near(what, made, shiny, rate=RATE):
    exp = made * rate
    sd = math.sqrt(exp)
    check('%s: about 1 in %d' % (what, round(1 / rate)), abs(shiny - exp) <= 3.5 * sd,
          '%d shiny of %d (1 in %.0f; expected %.0f +- %.0f)' % (shiny, made, made / max(shiny, 1), exp, sd))


def shiny_dvs(mon):
    iv = mon['iv']
    return bool(iv[1] & 2) and iv[2] == 10 and iv[3] == 10 and iv[4] == 10


def main():
    e = Emu()
    base(e)
    warp(e, 'MAP_ROUTE29', 20, 8)
    entry = load_stub(e)
    wild = e.sym['CreateWildMon'] | 1
    script(e, '\tsetflag FLAG_ENGINE_UNLOCKED_UNOWNS_A_TO_K\n\tsetflag FLAG_MADE_UNOWN_APPEAR_IN_RUINS')

    mism = 0
    made, shiny, m, _ = run(e, entry, 0, N, 'SPECIES_PIDGEY'); mism += m
    near('gift and static Pokemon', made, shiny)
    made, shiny, m, _ = run(e, entry, 1, N, 'SPECIES_RATTATA', 4, fn=wild); mism += m
    near('wild Pokemon', made, shiny)
    made, shiny, m, badl = run(e, entry, 1, N, 'SPECIES_UNOWN', 5, fn=wild, max_letter=10); mism += m
    near('wild Unown', made, shiny)
    check('every Unown (shiny or not) is an unlocked letter', badl == 0, '%d outside A-K' % badl)
    made, shiny, m, _ = run(e, entry, 0, N // 3, 'SPECIES_PIDGEY', ot=2); mism += m
    check("trainers' Pokemon are never shiny", shiny == 0, '%d of %d' % (shiny, made))
    made, shiny, m, _ = run(e, entry, 0, N, 'SPECIES_PIDGEY', ot=1); mism += m
    exp = made / 8192
    check('preset-OT Pokemon (trades) keep 1 in 8192', shiny <= exp + 4 * math.sqrt(exp) + 1,
          '%d shiny of %d (expected %.1f; 1 in 500 would be %.0f)' % (shiny, made, exp, made * RATE))
    check('battle palette test agrees with the DVs every time', mism == 0, '%d differ' % mism)

    # In play: roll wild Rattata until the game makes a shiny one, then fight it.
    made, shiny, _, _ = run(e, entry, 2, 20000, 'SPECIES_RATTATA', 4, fn=wild)
    check('the wild roll produced a shiny within 20000 tries', shiny == 1, 'after %d' % made)
    raw_wild = bytes(e.r(e.sym['gEnemyParty'], 100))
    m_wild = decode_mon(raw_wild)
    check('it has the shiny DVs', shiny_dvs(m_wild), str(m_wild['iv']))
    # a plain one for comparison
    while True:
        run(e, entry, 1, 1, 'SPECIES_RATTATA', 4, fn=wild)
        raw_plain = bytes(e.r(e.sym['gEnemyParty'], 100))
        if not shiny_dvs(decode_mon(raw_plain)):
            break
    e.w(e.sym['gEnemyParty'], raw_wild)
    run_script(e, '\tdowildbattle\n\treleaseall\n\tend\n')
    for i in range(60 * 20):
        e.f(1)
        if e.cb2() in BATTLE_CB2(e) and i > 400:
            break
    e.shot(os.path.join(OUT, 'shiny_wild_battle%s.png' % SS_TAG))
    check('wild battle started with the shiny one',
          e.cb2() in BATTLE_CB2(e) and bytes(e.r(e.sym['gEnemyParty'], 8)) == raw_wild[:8])
    battle.run_battle(e, log=lambda *a: None)
    for _ in range(40):
        e.f(10)
        if e.cb2() == e.sym['CB2_Overworld'] and not e.r8(e.sym['sScriptContext2Enabled']):
            break
        e.press('A')

    # Keep the shiny one in the party and in the PC, a plain one beside each.
    pp = e.sym['gPlayerParty']
    box = e.r32('gPokemonStoragePtr') + 4
    e.w(pp + 100 * 4, raw_wild); e.w(pp + 100 * 5, raw_plain)
    e.w(box, raw_wild[:80]); e.w(box + 80, raw_plain[:80])
    ok = save_reset_continue(e)
    check('save, reset, Continue', ok)
    pp = e.sym['gPlayerParty']
    box = e.r32('gPokemonStoragePtr') + 4
    a, b = bytes(e.r(pp + 400, 100)), bytes(e.r(pp + 500, 100))
    check('party: shiny one unchanged and still shiny after Continue', a == raw_wild and shiny_dvs(decode_mon(a)))
    check('party: plain one unchanged and still plain after Continue', b == raw_plain and not shiny_dvs(decode_mon(b)))
    a, b = bytes(e.r(box, 80)), bytes(e.r(box + 80, 80))
    check('PC box: shiny one unchanged after Continue', a == raw_wild[:80])
    check('PC box: plain one unchanged after Continue', b == raw_plain[:80])
    # What the player sees.
    e.w(pp, raw_wild)   # lead with the shiny one so the battle shows it from behind
    script(e, '\tsetwildbattle SPECIES_SENTRET, 2, ITEM_NONE\n\tdowildbattle', 0)
    for i in range(60 * 25):
        e.f(1)
        if e.cb2() in BATTLE_CB2(e) and i > 400:
            break
    e.press('A'); e.f(170)   # "Go! RATTATA!": the player's own shiny one comes out
    e.shot(os.path.join(OUT, 'shiny_own_after_continue%s.png' % SS_TAG))
    check('battle with the reloaded shiny one in front', e.cb2() in BATTLE_CB2(e))
    print('FAILED: ' + ', '.join(bad) if bad else 'all OK')
    e.quit()
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
