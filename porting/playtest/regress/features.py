#!/usr/bin/env python3
"""Side features on the finished save: running shoes, FOLLOW / STOP FOLLOW
from the party menu, and the follower surviving save -> reset -> Continue.

    PLAYTEST_OUT=out/story python3 regress/features.py      (mGBA)
    EMU_HOST=hr VBAM_CORE=... PLAYTEST_OUT=out/story_vbam python3 regress/features.py
Needs johto_hall_of_fame.ss from johto_story.py in PLAYTEST_OUT."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from kanto import *
import endgame as EG

FOLLOWER = 0xFE
MENU_FOLLOW, MENU_STOP_FOLLOW = 19, 20
RESULTS = []


def check(cond, what):
    RESULTS.append((bool(cond), what))
    print('  [%s] %s' % ('ok' if cond else 'FAIL', what), flush=True)
    return cond


def follower(e):
    return [o for o in objects(e) if o[0] == FOLLOWER]


def party_action(e, action):
    """START -> POKéMON -> first Pokémon -> `action` (by menu id). Returns False if absent."""
    e.w8('sStartMenuCursorPos', 0)
    e.press('START', 2, 30)
    menu = list(e.r(e.sym['sCurrentStartMenuActions'], 9))
    for _ in range(menu.index(1)):           # MENU_ACTION_POKEMON
        e.press('DOWN', 2, 8)
    e.press('A', 2, 90)
    e.press('A', 2, 40)
    pm = e.r32('sPartyMenuInternal')           # struct PartyMenuInternal
    n = e.r8(pm + 0x19)                          # numActions
    acts = list(e.r(pm + 0x0F, n))               # actions[]
    if action not in acts:
        for _ in range(4):
            e.press('B', 2, 40)
        return False
    for _ in range(acts.index(action)):
        e.press('DOWN', 2, 8)
    e.press('A', 2, 60)
    for _ in range(12):                      # message, party menu, START menu
        if e.cb2() == e.sym['CB2_Overworld'] and not busy(e):
            break
        e.press('B', 2, 40)
    e.f(30)
    return True


def main():
    st = os.path.join(OUT, 'johto_hall_of_fame.ss')
    e = Emu(save=os.path.join(OUT, 'features.sav'))
    e.ls(st); e.f(10)
    print('== running shoes')
    check(flag(e, 'FLAG_SYS_B_DASH'), 'Mom gave the running shoes during the story')
    def frames_for_tiles(keys, n=4):
        x0 = pos(e)[0]
        for fr in range(1, 120):
            e.f(1, *keys)
            if abs(pos(e)[0] - x0) >= n:
                break
        e.f(20)
        return fr
    walk = frames_for_tiles(['RIGHT'])
    run = frames_for_tiles(['B', 'LEFT'])
    check(run * 3 <= walk * 2, 'holding B runs: four tiles in %d frames, %d walking' % (run, walk))

    print('== follow')
    check(not follower(e), 'nobody follows before FOLLOW is chosen')
    check(party_action(e, MENU_FOLLOW), 'party menu offers FOLLOW')
    check(var(e, 'VAR_FOLLOWER_STATE') & 1, 'follower state saved in the var')
    # it comes out of its ball behind the player, or on the player's first step
    e.f(30)
    for _ in range(3):
        e.f(18, 'DOWN')
    e.f(30)
    px, py = pos(e); f = follower(e)
    check(f and abs(f[0][1] - px) + abs(f[0][2] - py) == 1, 'follower walks one tile behind (%s, player %s)' % (f[0][1:3] if f else None, (px, py)))
    e.shot(os.path.join(OUT, 'feature_follow.png'))
    check(EG.save_and_continue(e), 'save, reset, Continue')
    check(follower(e), 'follower is back after Continue')
    e.shot(os.path.join(OUT, 'feature_follow_continue.png'))
    check(party_action(e, MENU_STOP_FOLLOW), 'party menu offers STOP FOLLOW')
    e.f(30)
    check(not follower(e) and not var(e, 'VAR_FOLLOWER_STATE') & 1, 'STOP FOLLOW removes the follower')
    e.quit()
    bad = [w for ok, w in RESULTS if not ok]
    print('features: %d checks, %d failed %s' % (len(RESULTS), len(bad), bad))
    return not bad


if __name__ == '__main__':
    sys.exit(0 if main() else 1)
