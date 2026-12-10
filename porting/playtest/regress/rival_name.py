"""The player names the rival, as in Crystal.

- New game: the rival is "???" (first battle included) until the officer in
  Elm's lab asks; the naming screen opens there, the chosen name is used in
  his text and in later battles, and survives save, reset and Continue.
- Leaving the box empty gives the default name.
- A save that was already past the officer (made before FLAG_RIVAL_NAMED
  existed) is asked once, on the first idle frame after Continue, and never
  again.

    python3 porting/playtest/regress/rival_name.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/rival_name.py

Screenshots go to $PLAYTEST_OUT/rival_name_<case>.png.
"""
import sys, os
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
import battle

SB1_RIVAL = 0x3D88
LAB = 'MAP_NEW_BARK_TOWN_PROFESSOR_ELMS_LAB'
bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail), flush=True)
    if not ok:
        bad.append(what)


def shot(e, name):
    e.shot(os.path.join(OUT, 'rival_name_%s.png' % name))


def stored(e):
    return decode(e.r(e.r32('gSaveBlock1Ptr') + SB1_RIVAL, 8))


def naming(e):
    return e.cb2() in (e.sym['CB2_NamingScreen'], e.sym['CB2_LoadNamingScreen'])


def fresh(e):
    """New game with a strong party, fast text."""
    e.ls(OW_STATE); e.f(5)
    script(e, '\tgivemon SPECIES_MEWTWO, 100, ITEM_NONE\n\tsetflag FLAG_SYS_POKEMON_GET', 60)
    sb2 = e.r32('gSaveBlock2Ptr')
    o = e.r16(sb2 + 0x14)
    e.w16(sb2 + 0x14, (o & ~7) | 2 | 1 << 9 | 1 << 10)


def rival_battle(e):
    """Fight the rival; returns every battle message."""
    said = []
    run_script(e, '\ttrainerbattle_no_intro TRAINER_RIVAL1_3_CHIKORITA, TLose\n\treleaseall\n\tend\nTLose:\n\t.string "…$"\n')
    out = battle.run_battle(e, log=said.append)
    for _ in range(200):
        e.f(10)
        if not busy(e): break
    return out, ' | '.join(said)


def until_naming(e, maxf=60 * 40):
    """Press A through the text until the naming screen is up. Returns the texts seen."""
    texts, last, fr = [], None, 0
    while fr < maxf and not naming(e):
        s = decode(e.r(e.sym['gStringVar4'], 300))
        if s != last and s.strip():
            texts.append(s); last = s
        e.f(4, 'A') if fr % 16 == 0 else e.f(4)
        fr += 4
    for _ in range(100):
        if e.cb2() == e.sym['CB2_NamingScreen']: break
        e.f(4)
    e.f(90)
    return texts


def type_name(e, letters):
    """The cursor starts on A: press it `letters` times, then START (jumps to OK) and A."""
    for _ in range(letters):
        e.press('A', 2, 14)
    e.press('START', 2, 14)
    e.press('A', 2, 14)
    for _ in range(200):
        if e.cb2() == e.sym['CB2_Overworld']: break
        e.f(4)


def to_end(e):
    return talk(e, press=False)


def idle_free(e, frames=240):
    """Stand, then walk a little: nothing may start by itself."""
    for _ in range(frames // 10):
        e.f(10)
        if busy(e): return False
    for d in ('DOWN', 'UP', 'LEFT', 'RIGHT'):
        e.f(20, d)
        if naming(e): return False
    return not naming(e)


def save_continue(e, before=''):
    run_script(e, before + '\tspecial SaveGame\n\twaitstate\n\treleaseall\n\tend\n')
    for _ in range(40):
        e.press('A', 2, 20)
        if not e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']:
            break
    e.f(10, 'A', 'B', 'START', 'SELECT')
    seen = set()
    for i in range(300):
        e.f(20)
        seen.add(e.cb2())
        if e.cb2() == e.sym['CB2_Overworld'] and e.sym['CB2_MainMenu'] in seen:
            return True
        e.press('A' if i % 4 else 'START')
    return False


def officer(e, case, letters, want):
    fresh(e)
    check('%s: new game stores "???"' % case, stored(e) == '???' and not flag(e, 'FLAG_RIVAL_NAMED'), stored(e))
    out, said = rival_battle(e)
    check('%s: first battle says RIVAL ???' % case, out == 1 and 'RIVAL ???' in said and 'SILVER' not in said, said[:90])
    # Back from Mr. Pokemon: the officer waits in the lab.
    script(e, '\tsetflag FLAG_SYS_POKEDEX_GET\n\tsetvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_MEET_OFFICER\n'
              '\tclearflag FLAG_COP_IN_ELMS_LAB\n\tsetvar VAR_STARTER_MON, 0', 30)
    check('%s: nothing asks before the officer' % case, idle_free(e, 120))
    warp(e, LAB, 6, 10)
    check('%s: nothing asks at the lab door' % case, idle_free(e, 60) and map_name(e) == LAB)
    goto_ok = True
    for _ in range(60):
        e.f(4, 'UP')
        if busy(e): break
    else:
        goto_ok = False
    check('%s: the officer stops the player' % case, goto_ok, str(pos(e)))
    texts = until_naming(e)
    check('%s: naming screen opens' % case, e.cb2() == e.sym['CB2_NamingScreen'], e.name(e.cb2()))
    shot(e, case + '_screen')
    type_name(e, letters)
    texts += to_end(e)
    said = ' | '.join(texts)
    check('%s: name stored' % case, stored(e) == want and flag(e, 'FLAG_RIVAL_NAMED'), stored(e))
    check('%s: the officer repeats it' % case, 'So %s was his name' % want in said.replace('\\n', ' '), texts[-1:])
    check('%s: scene over, player free' % case, not busy(e) and var(e, 'VAR_SCENE_ELMS_LAB') == const('SCENE_ELMSLAB_NOOP'))
    check('%s: not asked again' % case, idle_free(e))
    out, said = rival_battle(e)
    check('%s: later battle says RIVAL %s' % (case, want), out == 1 and 'RIVAL %s' % want in said and '???' not in said, said[:90])
    check('%s: save, reset, Continue' % case, save_continue(e))
    e.f(120)
    check('%s: name kept after Continue' % case, stored(e) == want and flag(e, 'FLAG_RIVAL_NAMED') and idle_free(e), stored(e))
    out, said = rival_battle(e)
    check('%s: battle after Continue says RIVAL %s' % (case, want), 'RIVAL %s' % want in said, said[:90])


def old_save(e):
    """A save from before the fix: past the officer, "SILVER" stored, never asked."""
    fresh(e)
    e.w(e.r32('gSaveBlock1Ptr') + SB1_RIVAL, bytes([0xCD, 0xC3, 0xC6, 0xD0, 0xBF, 0xCC, 0xFF, 0]))
    ok = save_continue(e, '\tsetflag FLAG_SYS_POKEDEX_GET\n\tsetvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_NOOP\n'
                          '\tsetflag FLAG_COP_IN_ELMS_LAB\n')
    check('old save: saved and continued', ok and stored(e) == 'SILVER' and not flag(e, 'FLAG_RIVAL_NAMED'), stored(e))
    place = map_name(e), pos(e)
    for _ in range(120):
        if e.r8(e.sym['sScriptContext2Enabled']): break
        e.f(4)
    check('old save: asked by itself after Continue', bool(e.r8(e.sym['sScriptContext2Enabled'])))
    e.f(60); shot(e, 'old_ask')
    texts = until_naming(e)
    check('old save: asks for the name', 'What was it again' in ' '.join(texts).replace('\\n', ' '), texts[-1:])
    check('old save: naming screen opens', e.cb2() == e.sym['CB2_NamingScreen'], e.name(e.cb2()))
    shot(e, 'old_screen')
    type_name(e, 4)
    texts = to_end(e)
    check('old save: name stored', stored(e) == 'AAAA' and flag(e, 'FLAG_RIVAL_NAMED'), stored(e))
    check('old save: name said back', any('AAAA' in t for t in texts), texts[-1:])
    check('old save: same place, player free', (map_name(e), pos(e)) == place and not busy(e), '%s %s' % (map_name(e), pos(e)))
    check('old save: not asked again', idle_free(e))
    out, said = rival_battle(e)
    check('old save: battle says RIVAL AAAA', 'RIVAL AAAA' in said, said[:90])
    check('old save: second save and Continue', save_continue(e))
    e.f(120)
    check('old save: name kept, not asked again', stored(e) == 'AAAA' and idle_free(e), stored(e))


def main():
    sav = os.path.join(OUT, 'rival_name.sav')
    if os.path.exists(sav):
        os.remove(sav)
    e = Emu(save=sav)
    base(e)                      # makes the new-game state if it is missing
    check('ready-made test saves are not asked', flag(e, 'FLAG_RIVAL_NAMED') and idle_free(e, 120))
    officer(e, 'typed', 3, 'AAA')
    officer(e, 'empty', 0, 'SILVER')
    old_save(e)
    e.quit()
    print('FAILED: ' + ', '.join(bad) if bad else 'all OK')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
