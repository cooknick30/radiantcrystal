"""Day-Care eggs: about 1 in 500 are shiny, and a shiny egg stays shiny.

Leaves a Ditto and a Pidgey at the Route 34 Day-Care through the game's own
deposit routine, then makes tens of thousands of eggs with the game's own egg
routine (a small routine in spare RAM calls it in a loop) and counts:

  plain parents                                   ~1 in 533 (the new roll alone)
  shiny Ditto (Crystal's own DV inheritance)      ~1 in 57  (1 in 64 plus the roll)

and that every egg is an egg of the right species whose battle palette test
agrees with its DVs. Then in play: a shiny egg waits at the Day-Care; save,
reset, Continue; take the egg; save, reset, Continue; hatch it; save, reset,
Continue. The egg and the hatched Pokemon must stay shiny with the same DVs,
and the parents left at the Day-Care must not change.

    python3 porting/playtest/regress/egg_shiny.py [samples]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/egg_shiny.py

Screenshots go to $PLAYTEST_OUT/egg_shiny_<what>.png.
"""
import sys, os, struct, subprocess, tempfile, math
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
from midgame_saves import save_reset_continue

N = int(sys.argv[1]) if len(sys.argv) > 1 else 60000
ROLL = 123 / 65536
PARAM, CODE, STATE = 0x0203E000, 0x0203E100, 0x0203E800
bad = []

STUB = r'''
typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
struct P { u32 mode, n, species, daycare, init, load, save, flag, count, shiny, mismatch, wrong, result; };
#define P ((volatile struct P *)0x0203E000)
#define STATE ((void *)0x0203E800)
extern void CreateMon(void *, u16, u8, u8, u8, u32, u8, u32);
extern void BoxMonToMon(void *, void *);
extern u8 IsMonShiny(void *);
extern u8 IsShinyOtIdPersonality(u32, u32);
extern u32 GetMonData(void *, int, void *);
extern u8 FlagGet(u16);
extern u8 ShouldEggHatch(void);
extern u16 Random(void);
extern void MakeMonCrystalShiny(void *);
extern void SetMonData(void *, int, const void *);
extern u8 gEnemyParty[];
static u32 Look(void)
{
    u32 shiny;
    BoxMonToMon(STATE, gEnemyParty);   /* the buffered egg is the first field */
    shiny = IsMonShiny(gEnemyParty);
    if (shiny != IsShinyOtIdPersonality(GetMonData(gEnemyParty, 1, 0), GetMonData(gEnemyParty, 0, 0)))
        P->mismatch++;
    if (GetMonData(gEnemyParty, 11, 0) != P->species || !GetMonData(gEnemyParty, 45, 0))
        P->wrong++;
    P->count++;
    P->shiny += shiny;
    return shiny;
}
/* mode 0: one CreateMon (a parent to be); 5: the same, made shiny.
 * 6: SetMonData(mon at n, field species, the byte in result). 1: n eggs into a scratch state.
 * 2: remake the Day-Care's real buffered egg until it is shiny, at most n times.
 * 3: the game's own step routine until the egg is ready, at most n steps.
 * 4: the step routine until an egg in the party is about to hatch. */
void Run(void)
{
    u32 i, n = P->n;
    void (*init)(void *, void *) = (void (*)(void *, void *))P->init;
    if (P->mode == 0 || P->mode == 5)
    {
        CreateMon(gEnemyParty, P->species, 20, 32, 0, 0, 0, 0);
        if (P->mode == 5)
            MakeMonCrystalShiny(gEnemyParty);
    }
    else if (P->mode == 6)
    {
        u8 value = P->result;
        SetMonData((void *)n, P->species, &value);
    }
    else if (P->mode == 1)
        for (i = 0; i < n; i++)
        {
            /* In play the random numbers also move on every frame; without
             * this the loop walks them in a fixed stride. */
            u32 skip = Random() & 15;
            while (skip--)
                Random();
            init((void *)P->daycare, STATE);
            Look();
        }
    else if (P->mode == 2)
    {
        if (!((u8 (*)(void *, void *))P->load)((void *)P->daycare, STATE))
            return;
        for (i = 0; i < n; i++)
        {
            init((void *)P->daycare, STATE);
            if (Look())
            {
                ((void (*)(void *, void *))P->save)((void *)P->daycare, STATE);
                P->result = 1;
                return;
            }
        }
    }
    else if (P->mode == 3)
        for (i = 0; i < n && !FlagGet(P->flag); i++, P->count++)
            ShouldEggHatch();
    else
        for (i = 0; i < n; i++, P->count++)
            if (ShouldEggHatch())
            {
                P->result = 1;
                return;
            }
}
'''
MON_DATA_SPECIES, MON_DATA_IS_EGG = 11, 45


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
        code = open(d + '/s.bin', 'rb').read()
        assert CODE + len(code) <= STATE
        e.w(CODE, code)
    return entry


class Stub:
    def __init__(self, e):
        self.e = e
        self.daycare = 0
        self.reload()

    def reload(self):
        self.entry = load_stub(self.e)

    def run(self, mode, n=1, species=0, result=0):
        """Returns (count, shiny, mismatch, wrong, result)."""
        e = self.e
        e.w(PARAM, struct.pack('<13I', mode, n, const(species), self.daycare,
                               e.sym['CrystalDaycareInitBreeding'] | 1, e.sym['CrystalDaycareLoad'] | 1,
                               e.sym['CrystalDaycareSave'] | 1, const('FLAG_PENDING_DAYCARE_EGG'), 0, 0, 0, 0, result))
        run_script(e, '\tcallnative 0x%x\n\treleaseall\n\tend\n' % self.entry)
        for _ in range(8000):
            e.f(2)
            if not e.r8(e.sym['sScriptContext2Enabled']):
                break
        else:
            raise RuntimeError('stub did not finish')
        return struct.unpack('<5I', e.r(PARAM + 32, 20))

    def eggs(self, n, species, chunk=1000):
        tot = [0, 0, 0, 0]
        while tot[0] < n:
            c = self.run(1, min(chunk, n - tot[0]), species)
            if c[0] == 0:
                raise RuntimeError('stub did not run')
            for i in range(4):
                tot[i] += c[i]
        return tot


def near(what, made, shiny, rate):
    exp = made * rate
    sd = math.sqrt(exp)
    check('%s: about 1 in %d' % (what, round(1 / rate)), abs(shiny - exp) <= 3.5 * sd,
          '%d shiny of %d (1 in %.0f; expected %.0f +- %.0f)' % (shiny, made, made / max(shiny, 1), exp, sd))


def shiny_dvs(mon):
    iv = mon['iv']
    return bool(iv[1] & 2) and iv[2] == 10 and iv[3] == 10 and iv[4] == 10


def make_parent(st, species, want):
    """A freshly made Pokemon of the player's (100 bytes) whose DVs pass want()."""
    while True:
        st.run(0, 1, species)
        raw = bytes(st.e.r(st.e.sym['gEnemyParty'], 100))
        if want(decode_mon(raw)):
            return raw


def deposit(e, raw, slot):
    """Put the Pokemon in party slot 5 and hand it over with the game's own routine."""
    pp = e.sym['gPlayerParty']
    e.w(pp + 500, raw)
    e.w8(e.sym['gPlayerPartyCount'], 6)
    e.w8(e.sym['gPartyMenu'] + 9, 5)          # the party menu's chosen slot
    script(e, '\tsetvar VAR_0x8006, %d\n\tspecial StoreSelectedPokemonInDaycare' % slot)
    return e.r16(e.sym['gSpecialVar_Result']) == 1


def daycare_mons(e, st):
    return bytes(e.r(st.daycare, 80)), bytes(e.r(st.daycare + 140, 80))


def hatch(e, st, tag):
    """Walks the egg's last step and plays the hatching scene. Returns the party slot."""
    pp = e.sym['gPlayerParty']
    c = st.run(4, 600)
    if not c[4]:
        return None
    slot = e.r16(e.sym['gSpecialVar_0x8004'])
    run_script(e, '\tgoto EventScript_EggHatch\n')
    shots = 0
    for i in range(60 * 60):
        e.f(1)
        if i % 12 == 0:
            e.press('B', 1, 0)                # "Huh?", the scene's text, no nickname
        if i > 200 and i % 150 == 0 and shots < 8 and e.cb2() != e.sym['CB2_Overworld']:
            e.shot(os.path.join(OUT, 'egg_shiny_%s_%d%s.png' % (tag, shots, SS_TAG)))
            shots += 1
        if i > 300 and e.cb2() == e.sym['CB2_Overworld'] and not e.r8(e.sym['sScriptContext2Enabled']):
            break
    e.f(60)
    return slot


def main():
    e = Emu()
    base(e)
    warp(e, 'MAP_ROUTE34', 11, 16)
    st = Stub(e)
    pp = e.sym['gPlayerParty']

    # Parents: neither shiny, Defense DV not 10 (so Crystal's inheritance alone
    # can never make the egg shiny) and different, as the Day-Care asks.
    ditto = make_parent(st, 'SPECIES_DITTO', lambda m: m['iv'][2] not in (10,))
    pidgey = make_parent(st, 'SPECIES_PIDGEY',
                         lambda m: m['iv'][2] not in (10, decode_mon(ditto)['iv'][2]))
    script(e, '\tspecialvar VAR_RESULT, CrystalDaycareServicesReady')
    check('Day-Care takes the Ditto', deposit(e, ditto, 0))
    sb = e.r32('gSaveBlock1Ptr')
    off = bytes(e.r(sb, 0x3F00)).find(ditto[:80])
    check('found the Ditto in the Day-Care', off >= 0, hex(off))
    st.daycare = sb + off
    check('Day-Care takes the Pidgey', deposit(e, pidgey, 1))
    check('both parents are at the Day-Care', daycare_mons(e, st) == (ditto[:80], pidgey[:80]))
    e.w8(e.sym['gPlayerPartyCount'], 4)
    e.w(pp + 400, bytes(200))

    made, shiny, mism, wrong = st.eggs(N, 'SPECIES_PIDGEY')
    near('eggs of plain parents', made, shiny, ROLL)
    # Crystal's own rule is kept: a shiny Ditto hands down Defense 10 and the
    # low Special bits, which leaves a 1 in 64 chance, plus the new roll.
    real = bytes(e.r(st.daycare, 80))
    st.run(5, 1, 'SPECIES_DITTO')
    shiny_raw = bytes(e.r(e.sym['gEnemyParty'], 100))
    check('test Ditto is shiny', shiny_dvs(decode_mon(shiny_raw)))
    e.w(st.daycare, shiny_raw[:80])
    made2, shiny2, mm, ww = st.eggs(N // 3, 'SPECIES_PIDGEY')
    near('eggs of a shiny Ditto (Crystal\'s 1 in 64 kept)', made2, shiny2, 1 / 64 + ROLL * 63 / 64)
    mism += mm; wrong += ww
    check('every egg is a Pidgey egg', wrong == 0, '%d wrong' % wrong)
    check('battle palette test agrees with the DVs every time', mism == 0, '%d differ' % mism)
    e.w(st.daycare, real)

    # In play. A shiny egg is conceived at the Day-Care (plain parents again).
    c = st.run(2, 20000, 'SPECIES_PIDGEY')
    check('a shiny egg was conceived within 20000 tries', c[4] == 1, 'after %d' % c[0])
    c = st.run(3, 60000)
    check('the Day-Care Man has the egg after walking', flag(e, 'FLAG_PENDING_DAYCARE_EGG'), '%d steps' % c[0])
    parents = daycare_mons(e, st)
    check('parents unchanged by breeding (but for Exp.)', [decode_mon(x + bytes(20))['iv'] for x in parents] ==
          [decode_mon(ditto)['iv'], decode_mon(pidgey)['iv']])
    waiting = bytes(e.r(st.daycare + 80, 80))
    check('save, reset, Continue with the egg waiting', save_reset_continue(e))
    st.reload()
    sb = e.r32('gSaveBlock1Ptr'); st.daycare = sb + off
    check('waiting egg and parents unchanged after Continue',
          bytes(e.r(st.daycare + 80, 80)) == waiting and daycare_mons(e, st) == parents)
    check('the egg is still waiting', flag(e, 'FLAG_PENDING_DAYCARE_EGG'))

    script(e, '\tspecial GiveEggFromDaycare')
    n = e.r8(e.sym['gPlayerPartyCount'])
    egg = bytes(e.r(pp + 100 * (n - 1), 100))
    m_egg = decode_mon(egg)
    check('took the egg', e.r16(e.sym['gSpecialVar_Result']) == 1 and n == 5 and m_egg and m_egg['egg'])
    check('the egg has the shiny DVs', shiny_dvs(m_egg), str(m_egg['iv']))
    script(e, '\tclearflag FLAG_PENDING_DAYCARE_EGG')    # as the Day-Care Man's script does
    check('save, reset, Continue with the egg in the party', save_reset_continue(e))
    st.reload()
    sb = e.r32('gSaveBlock1Ptr'); st.daycare = sb + off
    check('egg unchanged after Continue', bytes(e.r(pp + 100 * (n - 1), 100)) == egg)

    # One egg cycle left, then the real hatching scene.
    st.run(6, pp + 100 * (n - 1), 32, 1)                # MON_DATA_FRIENDSHIP: egg cycles
    slot = hatch(e, st, 'hatch')
    check('the egg hatched', slot == n - 1, str(slot))
    born = bytes(e.r(pp + 100 * (n - 1), 100))
    m_born = decode_mon(born)
    check('a Pidgey came out', m_born and not m_born['egg'] and m_born['species'] == const('SPECIES_PIDGEY'))
    check('it has the egg\'s DVs and is shiny', m_born['iv'] == m_egg['iv'] and shiny_dvs(m_born), str(m_born['iv']))
    st.daycare = e.r32('gSaveBlock1Ptr') + off
    check('parents still at the Day-Care', daycare_mons(e, st)[0][:8] == ditto[:8] and daycare_mons(e, st)[1][:8] == pidgey[:8])
    check('save, reset, Continue after hatching', save_reset_continue(e))
    check('hatched Pidgey unchanged and still shiny after Continue',
          bytes(e.r(pp + 100 * (n - 1), 100)) == born)
    # What the player sees: send it out.
    lead = bytes(e.r(pp, 100))
    e.w(pp, born); e.w(pp + 100 * (n - 1), lead)
    script(e, '\tsetwildbattle SPECIES_SENTRET, 2, ITEM_NONE\n\tdowildbattle', 0)
    for i in range(60 * 25):
        e.f(1)
        if e.cb2() in BATTLE_CB2(e) and i > 400:
            break
    e.press('A'); e.f(170)
    e.shot(os.path.join(OUT, 'egg_shiny_in_battle%s.png' % SS_TAG))
    check('battle with the hatched shiny one in front', e.cb2() in BATTLE_CB2(e))
    print('FAILED: ' + ', '.join(bad) if bad else 'all OK')
    e.quit()
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
