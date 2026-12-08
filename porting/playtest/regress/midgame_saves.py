"""Save, reset and Continue at every point of the story runs.

    python3 porting/playtest/johto_story.py && python3 porting/playtest/kanto_story.py
    python3 porting/playtest/regress/midgame_saves.py [state ...]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 ... (VBA-M)

For each save state the story runs left (out/johto_<step>.ss, out/story_<step>.ss):
save through the game's own save dialog, soft-reset, Continue, and check the
game comes back on the same map and square with the same party, flags and
vars, and that the player can still walk. Exit status 1 on any difference.
"""
import os, sys, glob
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from kanto import *            # noqa: E402
import kanto as K              # noqa: E402

UNIX = 1700000000 - 1700000000 % 86400 + 7 * 86400 + 14 * 3600
TEMP_FLAG_BYTES, TEMP_VAR_BYTES = 4, 32      # cleared on every map load


def snap(e):
    sb = e.r32('gSaveBlock1Ptr')
    return dict(place=(map_name(e), pos(e)),
                party=bytes(e.r(e.sym['gPlayerParty'], 600)),
                flags=bytes(e.r(sb + K.SB1_FLAGS + TEMP_FLAG_BYTES, K.SB1_VARS - K.SB1_FLAGS - TEMP_FLAG_BYTES)),
                vars=bytes(e.r(sb + K.SB1_VARS + TEMP_VAR_BYTES, 512 - TEMP_VAR_BYTES)),
                cflags=bytes(e.r(sb + K.SB1_CFLAGS, 0xB0)))


def save_reset_continue(e):
    run_script(e, '\tspecial SaveGame\n\twaitstate\n\treleaseall\n\tend\n')
    for _ in range(40):
        e.press('A', 2, 20)
        if not e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']:
            break
    e.f(60)
    e.f(10, 'A', 'B', 'START', 'SELECT')
    seen = set()
    for i in range(300):
        e.f(20)
        seen.add(e.cb2())
        if e.cb2() == e.sym['CB2_Overworld'] and e.sym['CB2_MainMenu'] in seen:
            e.f(120)
            return True
        e.press('A' if i % 4 else 'START')
    return False


def can_walk(e):
    p0, m0 = pos(e), map_name(e)
    for d in ('DOWN', 'UP', 'LEFT', 'RIGHT'):
        for _ in range(40):
            e.f(1, d)
            if pos(e) != p0 or map_name(e) != m0 or e.cb2() != e.sym['CB2_Overworld'] or busy(e):
                return True
        e.f(10)
    return False


def main(names):
    states = sorted(glob.glob(os.path.join(OUT, 'johto_*.ss')) + glob.glob(os.path.join(OUT, 'story_*.ss')))
    if names:
        states = [s for s in states if os.path.basename(s)[:-3] in names]
    bad = 0
    for s in states:
        name = os.path.basename(s)[:-3]
        sav = os.path.join(OUT, 'midgame.sav')
        if os.path.exists(sav):
            os.remove(sav)
        e = Emu(save=sav)
        e.time(UNIX)
        e.ls(s); e.f(30)
        if e.cb2() != e.sym['CB2_Overworld']:
            print('skip %-28s not in the overworld' % name, flush=True)
            e.quit(); continue
        if busy(e):
            try:
                talk(e, press=True, maxf=60 * 60)
            except Exception:
                pass
        a = snap(e)
        ok = save_reset_continue(e)
        b = snap(e) if ok else {}
        diff = [k for k in a if a[k] != b.get(k)]
        if 'flags' in diff or 'vars' in diff:
            for k in ('flags', 'vars'):
                if k in diff:
                    step = 1 if k == 'flags' else 2
                    off = TEMP_FLAG_BYTES if k == 'flags' else TEMP_VAR_BYTES
                    ch = [((i + off) * (8 if k == 'flags' else 1) // (1 if k == 'flags' else 2), a[k][i], b[k][i])
                          for i in range(len(a[k])) if a[k][i] != b[k][i]]
                    print('   %s changed (first index, before, after): %s' % (k, ch[:8]), flush=True)
        walk_ok = ok and can_walk(e)
        good = ok and not diff and walk_ok
        bad += not good
        print('%s %-28s %s %s%s' % ('ok  ' if good else 'FAIL', name, a['place'], '' if ok else 'no Continue ',
                                     ('changed: %s ' % diff if diff else '') + ('' if walk_ok or not ok else 'cannot walk')), flush=True)
        if not good:
            e.shot(os.path.join(OUT, 'midgame_%s.png' % name))
        e.quit()
    print('%d states, %d failed' % (len(states), bad))
    return bad


if __name__ == '__main__':
    sys.exit(1 if main(sys.argv[1:]) else 0)
