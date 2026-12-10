"""A hatched Pokemon gets its whole species name and the nickname question.

A gift egg (the Togepi egg from Elm's aide) is marked as Japanese text while it
is an egg. The hatching code left that mark on the Pokemon, so its name was cut
to five letters and drawn in the Japanese font ("TOGEP").

  * gift egg, hatched by really walking: "TOGEPI came out of its EGG!", the
    question "Give a nickname to TOGEPI?" with YES/NO, NO keeps TOGEPI
  * gift egg, YES: the naming screen opens and the typed name is kept
  * Odd Egg: the same scene, whole name
  * save, reset, Continue: names unchanged
  * a save from before the fix (format 20) holding a "TOGEP" in the party, a
    box and the Day-Care: all three read TOGEPI after Continue; an egg not yet
    hatched and a nicknamed Pokemon are left alone

    python3 porting/playtest/regress/egg_hatch_name.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/egg_hatch_name.py

Screenshots go to $PLAYTEST_OUT/egg_hatch_name_<what>.png.
"""
import sys, os
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
from midgame_saves import save_reset_continue
from egg_shiny import Stub

bad = []
JPN, ENG = 1, 2
MON_DATA_FRIENDSHIP = 32
SB1_SAVE_FORMAT = 0x3D5A


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def shot(e, name):
    e.shot(os.path.join(OUT, 'egg_hatch_name_%s%s.png' % (name, SS_TAG)))


def mon_addr(e, slot):
    return e.sym['gPlayerParty'] + 100 * slot


def nick(e, addr):
    return decode(bytes(e.r(addr + 8, 10)))


def lang(e, addr):
    return e.r8(addr + 18)


def naming(e):
    return e.cb2() in (e.sym['CB2_NamingScreen'], e.sym['CB2_LoadNamingScreen'])


def hatching(e):
    return e.cb2() in (e.sym['CB2_EggHatch_0'] & ~1, e.sym['CB2_EggHatch_1'] & ~1)


def scene(e, tag, answer, letters=0):
    """Plays the hatching scene from "Huh?" on. answer: 'A' (YES) or 'B' (NO).
    Returns (texts shown, whether YES/NO came up)."""
    texts, last, asked = [], None, False
    for i in range(60 * 60):
        e.f(1)
        s = decode(bytes(e.r(e.sym['gStringVar4'], 80)))
        if hatching(e) and s != last and s.strip():
            texts.append(s); last = s
            e.f(40); shot(e, '%s_%d' % (tag, len(texts)))
        if hatching(e) and 'nickname' in s and not asked:
            # the question is up: wait for the YES/NO box, then answer
            e.f(90)
            shot(e, '%s_question' % tag)
            asked = True
            e.press(answer, 2, 10)
        elif i % 30 == 0 and not asked and not hatching(e):
            e.press('A', 1, 0)                # "Huh?"
        if naming(e):
            for _ in range(100):
                if e.cb2() == e.sym['CB2_NamingScreen']: break
                e.f(4)
            e.f(90)
            shot(e, '%s_naming' % tag)
            for _ in range(letters):
                e.press('A', 2, 14)
            e.press('START', 2, 14)
            e.press('A', 2, 14)
            for _ in range(300):              # the screen closes; press nothing more
                if not naming(e): break
                e.f(4)
        if i > 300 and asked and e.cb2() == e.sym['CB2_Overworld'] and not e.r8(e.sym['sScriptContext2Enabled']):
            break
    e.f(60)
    return texts, asked


def said(texts, want):
    return any(want in t.replace('\\n', ' ') for t in texts)


def clean(texts):
    """No Japanese-font switch in anything the scene printed."""
    return not any('{FC15}' in t for t in texts)


def one_cycle_left(e, st, slot):
    st.run(6, mon_addr(e, slot), MON_DATA_FRIENDSHIP, 1)


def main():
    e = Emu()
    base(e)
    st = Stub(e)
    pp = e.sym['gPlayerParty']
    e.w8(e.sym['gPlayerPartyCount'], 3); e.w(pp + 300, bytes(300))

    # 1. The aide's egg, hatched by walking, NO to the nickname.
    script(e, '\tgiveegg SPECIES_TOGEPI')
    a = mon_addr(e, 3)
    m = decode_mon(bytes(e.r(a, 100)))
    check('gift egg is in the party', e.r8(e.sym['gPlayerPartyCount']) == 4 and m and m['egg'] and m['species'] == const('SPECIES_TOGEPI'))
    one_cycle_left(e, st, 3)
    started, other = False, ''
    for n in range(400):
        walk(e, 'LEFT' if (n // 2) % 2 == 0 else 'RIGHT', 1)
        if busy(e):
            e.f(20)
            other = decode(bytes(e.r(e.sym['gStringVar4'], 40)))
            started = other.startswith('Huh?')
            break
    check('the egg starts to hatch on a real step', started, 'after %d steps %s' % (n + 1, '' if started else other))
    texts, asked = scene(e, 'walk', 'B')
    print('   ', texts)
    m = decode_mon(bytes(e.r(a, 100)))
    check('walk: a Togepi came out', m and not m['egg'] and m['species'] == const('SPECIES_TOGEPI'))
    check('walk: "TOGEPI came out of its EGG!"', said(texts, 'TOGEPI came out of its EGG!'), str(texts))
    check('walk: asks "Give a nickname to TOGEPI?"', said(texts, 'Give a nickname to TOGEPI?') and asked, str(texts))
    check('walk: nothing printed in the Japanese font', clean(texts))
    check('walk: NO keeps the name TOGEPI', nick(e, a) == 'TOGEPI', nick(e, a))
    check('walk: the Pokemon is not marked Japanese', lang(e, a) == ENG, str(lang(e, a)))
    check('walk: back in the field, free to move', not busy(e))

    # 2. A second gift egg, YES: type a name.
    script(e, '\tgiveegg SPECIES_TOGEPI')
    b = mon_addr(e, 4)
    one_cycle_left(e, st, 4)
    c = st.run(4, 600)
    check('second egg is ready', c[4] == 1 and e.r16(e.sym['gSpecialVar_0x8004']) == 4)
    run_script(e, '\tgoto EventScript_EggHatch\n')
    texts, asked = scene(e, 'yes', 'A', letters=3)
    print('   ', texts)
    check('yes: asks "Give a nickname to TOGEPI?"', said(texts, 'Give a nickname to TOGEPI?') and asked, str(texts))
    check('yes: the typed name is kept', nick(e, b) == 'AAA', nick(e, b))
    check('yes: not marked Japanese', lang(e, b) == ENG)
    check('yes: back in the field, free to move', not busy(e))

    # 3. The Odd Egg.
    script(e, '\tclearflag FLAG_GOT_ODD_EGG\n\tspecial GiveOddEgg')
    o = mon_addr(e, 5)
    m = decode_mon(bytes(e.r(o, 100)))
    check('Odd Egg is in the party', e.r8(e.sym['gPlayerPartyCount']) == 6 and m and m['egg'])
    one_cycle_left(e, st, 5)
    c = st.run(4, 600)
    check('Odd Egg is ready', c[4] == 1 and e.r16(e.sym['gSpecialVar_0x8004']) == 5)
    run_script(e, '\tgoto EventScript_EggHatch\n')
    texts, asked = scene(e, 'odd', 'B')
    print('   ', texts)
    m = decode_mon(bytes(e.r(o, 100)))
    odd_name = nick(e, o)
    check('odd: hatched', m and not m['egg'])
    check('odd: whole name in the scene', said(texts, odd_name + ' came out of its EGG!') and
          said(texts, 'Give a nickname to %s?' % odd_name) and asked and clean(texts), str(texts))
    check('odd: not marked Japanese', lang(e, o) == ENG)

    # 4. Save, reset, Continue.
    before = bytes(e.r(pp, 600))
    check('save, reset, Continue', save_reset_continue(e))
    check('party unchanged after Continue', bytes(e.r(pp, 600)) == before)

    # 5. A save from before the fix: a "TOGEP" in the party, a box and the
    # Day-Care, plus a gift egg still unhatched and a nicknamed one.
    st.reload()
    e.w8(a + 18, JPN)                                    # party: TOGEPI, shown as TOGEP
    e.w8(b + 18, JPN)                                    # party: nicknamed AAA
    e.w(o, bytes(100)); e.w8(e.sym['gPlayerPartyCount'], 5)
    script(e, '\tgiveegg SPECIES_TOGEPI')                 # party slot 5: an egg, Japanese as eggs are
    egg = bytes(e.r(o, 100))
    check('old save: the unhatched egg is marked Japanese', lang(e, o) == JPN and decode_mon(egg)['egg'])
    togep = bytes(e.r(a, 80))
    box = e.r32('gPokemonStoragePtr') + 4 + 80 * (30 * 3 + 7)     # box 4, slot 8
    e.w(box, togep)
    sb = e.r32('gSaveBlock1Ptr')
    script(e, '\tspecialvar VAR_RESULT, CrystalDaycareServicesReady')
    lead = bytes(e.r(pp, 100))
    e.w(pp, bytes(e.r(a, 100)))                           # hand the TOGEP over with the game's own routine
    e.w8(e.sym['gPartyMenu'] + 9, 0)
    script(e, '\tsetvar VAR_0x8006, 0\n\tspecial StoreSelectedPokemonInDaycare')
    sb = e.r32('gSaveBlock1Ptr')
    blob = bytes(e.r(sb, 0x3D9C))
    off = blob.find(togep[:8], 0x238 + 600)
    check('old save: a TOGEP is at the Day-Care', off >= 0 and e.r8(sb + off + 18) == JPN, hex(off))
    # the deposit closed the party up by one: put the lead back in front
    n = e.r8(e.sym['gPlayerPartyCount'])
    rest = bytes(e.r(pp, 100 * n))
    e.w(pp, lead + rest); e.w8(e.sym['gPlayerPartyCount'], n + 1)
    slots = {}
    for i in range(n + 1):
        raw = bytes(e.r(pp + 100 * i, 100))
        if raw[:80] == togep: slots['togep'] = i
        elif nick(e, pp + 100 * i) == 'AAA': slots['aaa'] = i
        elif raw[:8] == egg[:8]: slots['egg'] = i
    check('old save: party holds the TOGEP, the nicknamed one and the egg', len(slots) == 3, str(slots))
    e.w16(sb + SB1_SAVE_FORMAT, 20)
    check('old save: save, reset, Continue', save_reset_continue(e))
    sb = e.r32('gSaveBlock1Ptr')
    box = e.r32('gPokemonStoragePtr') + 4 + 80 * (30 * 3 + 7)
    check('old save: brought up to the current format', e.r16(sb + SB1_SAVE_FORMAT) > 20, str(e.r16(sb + SB1_SAVE_FORMAT)))
    t = pp + 100 * slots['togep']
    check('old save: party TOGEP reads TOGEPI again', lang(e, t) == ENG and nick(e, t) == 'TOGEPI', '%d %s' % (lang(e, t), nick(e, t)))
    t = pp + 100 * slots['aaa']
    check('old save: the nicknamed one keeps its name', lang(e, t) == ENG and nick(e, t) == 'AAA')
    check('old save: boxed TOGEP put right', e.r8(box + 18) == ENG and decode(bytes(e.r(box + 8, 10))) == 'TOGEPI')
    check('old save: Day-Care TOGEP put right', e.r8(sb + off + 18) == ENG and decode(bytes(e.r(sb + off + 8, 10))) == 'TOGEPI')
    t = pp + 100 * slots['egg']
    check('old save: the unhatched egg is untouched', bytes(e.r(t, 100)) == egg)
    for addr, what in ((pp + 100 * slots['togep'], 'party'), (box, 'box'), (sb + off, 'Day-Care')):
        raw = bytes(e.r(addr, 80)) + bytes(20)
        m = decode_mon(raw)
        check('old save: %s Togepi still a sound Togepi' % what, m and m['species'] == const('SPECIES_TOGEPI') and not m['egg'])
    # What the player sees: the party screen.
    e.press('START', 2, 40)
    shot(e, 'old_save_menu')
    e.press('B', 2, 40)

    # 6. That old egg still hatches with the whole name.
    st.reload()
    one_cycle_left(e, st, slots['egg'])
    c = st.run(4, 600)
    check('old egg is ready', c[4] == 1 and e.r16(e.sym['gSpecialVar_0x8004']) == slots['egg'])
    run_script(e, '\tgoto EventScript_EggHatch\n')
    texts, asked = scene(e, 'oldegg', 'B')
    t = pp + 100 * slots['egg']
    check('old egg: whole name, question asked', said(texts, 'TOGEPI came out of its EGG!') and asked and clean(texts) and
          nick(e, t) == 'TOGEPI' and lang(e, t) == ENG, str(texts))

    print('FAILED: ' + ', '.join(bad) if bad else 'all OK')
    e.quit()
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
