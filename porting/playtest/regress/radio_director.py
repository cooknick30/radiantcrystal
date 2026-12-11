"""The Radio Tower's director after the takeover, and people a script removes.

The director has no hide flag. After the boss on 5F he walks in from the
stairs, hands over the CLEAR BELL and walks out by them; the game then brought
him back on the player's next step, standing on the stairs, and nobody could
leave the studio. A script-removed object with no hide flag now stays away
until the map is loaded again, as in Crystal.

  * takeover: the story played through 5F (radio.py's), then steps about the
    studio, save + Continue, more steps, down the stairs, back up;
  * boulder: the boulder Chuck throws away stays away while the player walks
    about his gym and is back on the next visit;
  * make SAVE: (with ROM_DIR=<a built worktree from before the fix> and its own
    PLAYTEST_OUT) plays the takeover, takes the steps that put the director
    on the stairs and saves there; saves/ holds one made on each emulator;
  * stuck SAVE: Continue such a save: the player stands at the top of the
    stairs, the director is off them, the stairs lead down.
Screenshots go to out/regress/<emu>/radio_director/. Exit status 1 on any failure.

    python3 porting/playtest/regress/radio_director.py
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/radio_director.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
import radio as R  # noqa: E402
from radio import (Emu, OUT, L, F, MAPS, LOG, check, where, people, templates, walk, goto, warp, base, busy,
                   set_state, stairs, pos, map_name, _passable)  # noqa: E402
import endgame as EG  # noqa: E402

SHOTS = os.path.join(OUT, 'regress', L.EMU, 'radio_director')
os.makedirs(SHOTS, exist_ok=True)
SAVES = os.path.join(HERE, 'saves')
STAIRS = (12, 1)                    # 5F: the studio's stairs (warp 1)
DIRECTOR, BEN = 1, 4
OFFICE = (3, 7)
GYM = 'MAP_CIANWOOD_GYM'
BOULDER = 6


def warps(mapc):
    return {(w['x'], w['y']) for w in MAPS[mapc]['warp_events']}


def about(e, tag, steps=('LEFT', 'RIGHT', 'RIGHT', 'UP', 'UP', 'LEFT', 'LEFT', 'DOWN'), office=False):
    """Walk about the studio: who stands where after every step. The director
    stays away for the rest of the visit he left in; on a later one (office)
    he is behind his desk."""
    bad = []
    for d in steps:
        walk(e, d, 1)
        e.f(10)
        p = people(e)
        on_warp = sorted(k for k, xy in p.items() if k != 255 and xy in warps(F[5]))
        under = sorted(k for k, xy in p.items() if k != 255 and xy == p[255])
        if p.get(DIRECTOR, OFFICE if office else None) != (OFFICE if office else None) or on_warp or under:
            bad.append((d, p))
    check('5F %s: the director %s, nobody stands on the stairs or under the player'
          % (tag, 'is nowhere but his office' if office else 'stays away'), not bad, bad[:2])


def takeover(e):
    R.takeover(e)
    p = people(e)
    check('5F: after the director leaves, Ben is in the studio beside the player',
          DIRECTOR not in p and p.get(BEN) == (13, 6) and p[255] == (14, 6) and not busy(e), p)
    e.shot(os.path.join(SHOTS, 'after_scene.png'))
    about(e, 'after the scene')
    e.shot(os.path.join(SHOTS, 'after_steps.png'))
    check('5F: save in the studio, Continue', EG.save_and_continue(e))
    about(e, 'after Continue')
    stairs(e, F[5], 1)
    e.shot(os.path.join(SHOTS, 'down_on_4f.png'))
    stairs(e, F[4], 2)
    t = templates(e).get(DIRECTOR, ())[:2]
    check('back up on 5F: the director belongs in his office again', t == OFFICE, t)
    about(e, 'on the next visit', office=True)
    stairs(e, F[5], 1)


def boulder(e):
    base(e)
    warp(e, GYM, 4, 6)
    e.f(30)
    check("Chuck's gym: his boulder stands beside him", people(e).get(BOULDER) == (5, 3), people(e))
    set_state(e, '\tlockall\n\tremoveobject %d\n' % BOULDER)
    gone = BOULDER not in people(e)
    for d in ('DOWN', 'UP', 'LEFT', 'RIGHT', 'DOWN', 'DOWN', 'UP'):
        walk(e, d, 1)
        e.f(10)
        gone = gone and BOULDER not in people(e)
    check("Chuck's gym: the boulder a script removed stays away while the player walks about", gone, people(e))
    e.shot(os.path.join(SHOTS, 'boulder_gone.png'))
    warp(e, 'MAP_CIANWOOD_CITY', 8, 44)
    e.f(30)
    warp(e, GYM, 4, 6)
    e.f(30)
    check("Chuck's gym: the boulder is back on the next visit", people(e).get(BOULDER) == (5, 3), people(e))


def make(path):
    """With an older build: the save nobody could leave the studio from."""
    e = Emu(save=path)
    R.takeover(e)
    walk(e, 'RIGHT', 1)
    e.f(10)
    walk(e, 'UP', 1)
    e.f(10)
    check('older build: the director stands on the stairs', people(e).get(DIRECTOR) == STAIRS, people(e))
    e.shot(os.path.join(SHOTS, 'old_build_stuck.png'))
    run = EG.run_script
    run(e, '\tspecial SaveGame\n\twaitstate\n\treleaseall\n\tend\n')
    for _ in range(40):
        e.press('A', 2, 20)
        if not e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']:
            break
    e.f(120)
    e.quit()


def stuck(path):
    scratch = os.path.join(OUT, 'radio_director_stuck_%s.sav' % L.EMU)
    with open(path, 'rb') as f, open(scratch, 'wb') as g:
        g.write(f.read())
    e = Emu(save=scratch)
    seen = set()
    for _ in range(400):
        e.f(20)
        e.press('A', 2, 6)
        seen.add(e.cb2())
        if e.cb2() == e.sym['CB2_Overworld'] and e.sym['CB2_MainMenu'] in seen:
            e.f(160)
            break
    p = people(e)
    check('a save made with the director on the stairs continues on 5F, off the stairs, he is not on them',
          map_name(e) == F[5] and pos(e) not in warps(F[5]) and p.get(DIRECTOR) != STAIRS
          and abs(pos(e)[0] - STAIRS[0]) + abs(pos(e)[1] - STAIRS[1]) <= 1 and not busy(e), (where(e), p))
    e.shot(os.path.join(SHOTS, 'stuck_continued.png'))
    about(e, 'in that save', steps=('DOWN', 'RIGHT', 'LEFT', 'UP'), office=True)
    stairs(e, F[5], 1)
    check('that save: save again, Continue', EG.save_and_continue(e))
    check('that save: still on 4F after saving again', map_name(e) == F[4], where(e))
    return e


def main():
    a = sys.argv[1:]
    if a[:1] == ['make']:
        make(a[1])
    elif a[:1] == ['stuck']:
        stuck(a[1]).quit()
    else:
        e = Emu(save=os.path.join(OUT, 'radio_director_%s.sav' % L.EMU))
        for part in (takeover, boulder):
            if a and part.__name__ not in a:
                continue
            part(e)
        e.quit()
        if not a:
            for name in sorted(os.listdir(SAVES)) if os.path.isdir(SAVES) else ():
                if name.startswith('radio_director_stuck') and name.endswith('.sav'):
                    stuck(os.path.join(SAVES, name)).quit()
    print('%d FAILED' % len(L.fails) if L.fails else 'all passed')
    sys.exit(1 if L.fails else 0)


if __name__ == '__main__':
    main()
