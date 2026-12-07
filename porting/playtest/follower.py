"""Following Pokémon checks: python3 porting/playtest/follower.py [scene ...]

Starts from the post-League save of kanto.py, picks a party Pokémon to follow and
checks that it stays one tile behind the player while walking, running, hopping
ledges, going through doors, surfing, biking, battling and after save + reload.
Screenshots go to out/follower_*.png.
"""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kanto import *
from enc import layout_info

FOLLOWER_LOCALID = 0xFE
OBJ = 0x24


def follower(e):
    """(x, y, invisible) of the follower object in map coordinates, or None."""
    for i in range(16):
        o = e.r(e.sym['gObjectEvents'] + OBJ * i, OBJ)
        if o[0] & 1 and o[8] == FOLLOWER_LOCALID and o[5] == 239:
            x, y = struct.unpack('<hh', o[0x10:0x14])
            return x - 7, y - 7, bool(o[1] & 0x20)
    return None


def party_personality(e, slot):
    return e.r32(e.sym['gPlayerParty'] + 100 * slot)


def set_follower(e, slot):
    p = party_personality(e, slot)
    script(e, '\tsetvar VAR_FOLLOWER_PERSONALITY_LO, %d\n\tsetvar VAR_FOLLOWER_PERSONALITY_HI, %d\n'
              '\tsetvar VAR_FOLLOWER_STATE, 1\n' % (p & 0xFFFF, p >> 16), frames=10)


def behind(e):
    """True when the follower stands on the tile next to the player (or waits hidden on it)."""
    f = follower(e)
    if f is None:
        return False
    px, py = pos(e)
    d = abs(f[0] - px) + abs(f[1] - py)
    return d == 1 or (d == 0 and f[2])


def check(name, ok, info=''):
    print('%-48s %s %s' % (name, 'ok' if ok else 'FAIL', info))
    if not ok:
        check.failed += 1
check.failed = 0


def shot(e, name):
    e.shot(os.path.join(OUT, 'follower_%s.png' % name))


def find_tile(e, want, near=None):
    """Nearest map position (x, y, map coords) whose layout tile satisfies want(B, x, y)."""
    w, h, B = layout_info(e)
    px, py = near or player_pos(e)
    best = None
    for y in range(7, h - 7):
        for x in range(7, w - 7):
            if want(B, x, y):
                d = abs(x - px) + abs(y - py)
                if best is None or d < best[0]:
                    best = (d, x - 7, y - 7)
    return best and best[1:]


WATER = (0x10, 0x11, 0x12, 0x15)


def free(B, x, y):
    b, c = B(x, y)
    return c == 0 and b not in WATER and not 0x38 <= b <= 0x3F


def walk_check(e, label, dirs, run=False):
    trail = []
    for d in dirs:
        if run:
            p0 = player_pos(e)
            for _ in range(30):
                e.f(1, d, 'B')
                if player_pos(e) != p0:
                    break
            e.f(10)
        else:
            walk(e, d, 1)
        trail.append((pos(e), follower(e)))
    ok = all(f is not None and abs(f[0] - p[0]) + abs(f[1] - p[1]) == 1 and not f[2] for p, f in trail[1:])
    check(label, ok, '' if ok else str(trail))
    return trail


def scene_walk(e):
    warp(e, 'MAP_NEW_BARK_TOWN', 9, 9)
    e.time(UNIX)
    set_follower(e, 0)
    walk_check(e, 'walk: one tile behind', ['LEFT', 'LEFT', 'DOWN', 'RIGHT', 'RIGHT', 'UP', 'UP'])
    shot(e, 'walk')
    walk_check(e, 'run: one tile behind', ['LEFT', 'LEFT', 'LEFT', 'DOWN', 'RIGHT'], run=True)
    # turn around and walk back through it (they swap places)
    walk_check(e, 'walk back through the follower', ['LEFT', 'LEFT'])
    e.f(60)
    shot(e, 'idle')


def scene_ledge(e):
    warp(e, 'MAP_ROUTE29', 50, 8)
    set_follower(e, 0)
    t = find_tile(e, lambda B, x, y: B(x, y)[0] == 0x3B and all(free(B, x, y + k) for k in (-2, -1)))
    check('ledge: found a south ledge on Route 29', t is not None)
    if t is None:
        return
    warp(e, 'MAP_ROUTE29', t[0] - 1, t[1] - 2)
    walk(e, 'RIGHT', 1)  # comes out of its ball behind the player
    trail = []
    for _ in range(4):
        walk(e, 'DOWN', 1)
        e.f(20)
        trail.append((pos(e), follower(e)))
        if pos(e)[1] > t[1] + 1:
            break
    p, f = trail[-1]
    jumped = p[1] > t[1]
    walk(e, 'DOWN', 1) if not jumped else None
    check('ledge: player hopped the ledge', jumped, str(trail))
    check('ledge: follower hops it after the player', f is not None and (f[0], f[1]) == (p[0], p[1] - 1) and not f[2], str(trail))
    shot(e, 'ledge')


def scene_door(e):
    warp(e, 'MAP_NEW_BARK_TOWN', 11, 16)
    set_follower(e, 0)
    walk(e, 'DOWN', 1)
    walk(e, 'UP', 1)
    # Elm's house door is at (11, 13) in New Bark Town
    before = map_name(e)
    walk(e, 'UP', 3, stop_on_script=False)
    e.f(90)
    wait_idle(e)
    after = map_name(e)
    f = follower(e)
    check('door: follower waits hidden on the player after a warp', before != after and f is not None and f[2] and (f[0], f[1]) == pos(e), '%s %s %s %s' % (before, after, f, pos(e)))
    walk(e, 'UP', 1)
    f = follower(e)
    check('door: steps out behind the player', f is not None and not f[2] and behind(e), str((f, pos(e))))
    shot(e, 'door')


def scene_surf(e):
    warp(e, 'MAP_NEW_BARK_TOWN', 9, 9)
    set_follower(e, 0)
    script(e, '\tsetmonmove 2, 0, MOVE_SURF\n')
    t = find_tile(e, lambda B, x, y: free(B, x, y) and B(x + 1, y)[0] in WATER and B(x + 2, y)[0] in WATER)
    check('surf: found a shore', t is not None)
    if t is None:
        return
    warp(e, 'MAP_NEW_BARK_TOWN', t[0] - 1, t[1])
    walk(e, 'RIGHT', 1)
    face(e, 'RIGHT')
    talk(e)
    e.f(60)
    surfing = e.r8(e.sym['gPlayerAvatar']) & 8
    check('surf: surfing, follower put away', surfing and follower(e) is None, str((surfing, follower(e), pos(e))))
    shot(e, 'surf')
    walk(e, 'RIGHT', 1)
    walk(e, 'LEFT', 2, stop_on_script=False)
    e.f(60)
    walk(e, 'LEFT', 1)
    f = follower(e)
    check('surf: back on land, follows again', f is not None and not f[2] and behind(e), str((f, pos(e))))


def scene_bike(e):
    warp(e, 'MAP_ROUTE29', 50, 8)
    set_follower(e, 0)
    script(e, '\tadditem ITEM_BICYCLE\n')
    e.w16(e.r32('gSaveBlock1Ptr') + 0x496, const('ITEM_BICYCLE'))
    walk(e, 'LEFT', 2)
    e.f(20)
    e.press('SELECT', 2, 60)
    bike = e.r8(e.sym['gPlayerAvatar']) & 6
    check('bike: on the bike, follower put away', bike and follower(e) is None, str((bike, follower(e))))
    walk(e, 'LEFT', 3)
    e.f(20)
    e.press('SELECT', 2, 60)
    walk(e, 'LEFT', 2)
    f = follower(e)
    check('bike: off the bike, follows again', f is not None and not f[2] and behind(e), str((f, pos(e))))


def scene_battle(e):
    warp(e, 'MAP_ROUTE29', 50, 8)
    set_follower(e, 0)
    walk(e, 'LEFT', 3)
    before = follower(e), pos(e)
    run_script(e, '\tsetwildbattle SPECIES_PIDGEY, 2, ITEM_NONE\n\tdowildbattle\n\treleaseall\n\tend\n')
    talk(e, press=False)
    wait_idle(e)
    after = follower(e), pos(e)
    check('battle: follower back in place after a battle', before == after, '%s %s' % (before, after))
    shot(e, 'after_battle')


MENU_FOLLOW, MENU_STOP_FOLLOW = 19, 20


def party_actions(e):
    pmi = e.r32('sPartyMenuInternal')
    n = e.r8(pmi + 25)
    return list(e.r(pmi + 15, n))


def open_party_menu(e):
    e.f(20)
    e.w8('sStartMenuCursorPos', 1)  # POKéDEX, POKéMON, ...
    e.press('START', 2, 30)
    e.press('A', 2, 90)


def choose_party_action(e, slot, action):
    for _ in range(slot):
        e.press('DOWN', 2, 10)
    e.press('A', 2, 30)
    acts = party_actions(e)
    if action not in acts:
        return acts
    for _ in range(acts.index(action)):
        e.press('DOWN', 2, 8)
    e.press('A', 2, 60)
    return acts


def close_menus(e):
    e.f(60)
    e.press('A', 2, 30)       # the message waits for a press
    e.press('B', 2, 90)       # party menu -> start menu
    e.press('B', 2, 30)       # close the start menu
    e.f(30)


def scene_party_menu(e):
    """FOLLOW and STOP FOLLOW through the real menus, then talk to the follower."""
    warp(e, 'MAP_ROUTE29', 50, 8)
    script(e, '\tsetvar VAR_FOLLOWER_STATE, 0\n')
    open_party_menu(e)
    acts = choose_party_action(e, 1, MENU_FOLLOW)
    e.f(40)
    shot(e, 'party_menu_follow')
    check('menu: FOLLOW offered for a party Pokemon', MENU_FOLLOW in acts, str(acts))
    close_menus(e)
    check('menu: FOLLOW saves the second Pokemon', var(e, 'VAR_FOLLOWER_STATE') & 1 and
          var(e, 'VAR_FOLLOWER_PERSONALITY_LO') | var(e, 'VAR_FOLLOWER_PERSONALITY_HI') << 16 == party_personality(e, 1))
    walk(e, 'LEFT', 3)
    check('menu: it follows', behind(e), str((follower(e), pos(e))))
    shot(e, 'menu_follow_walk')
    # talk to it: turn around and press A
    face(e, 'RIGHT')
    texts = talk(e)
    check('talk: it answers', any('POK' not in t and len(t) > 5 for t in texts), str(texts))
    shot(e, 'talk')
    wait_idle(e)
    # STOP FOLLOW
    open_party_menu(e)
    acts = choose_party_action(e, 1, MENU_STOP_FOLLOW)
    check('menu: STOP FOLLOW offered for the follower', MENU_STOP_FOLLOW in acts, str(acts))
    close_menus(e)
    walk(e, 'LEFT', 1)
    check('menu: STOP FOLLOW puts it away', follower(e) is None and not var(e, 'VAR_FOLLOWER_STATE') & 1, str(follower(e)))


def scene_fainted(e):
    warp(e, 'MAP_ROUTE29', 50, 8)
    set_follower(e, 0)
    walk(e, 'LEFT', 2)
    hp = e.sym['gPlayerParty'] + 86
    e.w16(hp, 0)
    e.f(5)
    check('fainted: goes back in its ball', follower(e) is None)
    script(e, '\tspecial HealPlayerParty\n')
    walk(e, 'LEFT', 2)
    check('healed: follows again', behind(e), str((follower(e), pos(e))))


def scene_save(e):
    warp(e, 'MAP_ROUTE29', 50, 8)
    set_follower(e, 1)
    walk(e, 'LEFT', 3)
    before = follower(e), pos(e)
    run_script(e, 'special SaveGame\n\twaitstate\n\treleaseall\n\tend')
    for _ in range(12):
        e.press('A', after=60)
    e.f(120)
    e.quit()
    e2 = Emu()
    for i in range(300):
        e2.f(20)
        if e2.cb2() == e2.sym['CB2_Overworld']:
            break
        e2.press('A')
    e2.f(120)
    after = follower(e2), pos(e2)
    check('save: follower restored after Continue', before == after, '%s %s' % (before, after))
    walk(e2, 'LEFT', 2)
    check('save: keeps following after Continue', behind(e2), str((follower(e2), pos(e2))))
    shot(e2, 'continue')
    e2.quit()


SCENES = ['walk', 'ledge', 'door', 'surf', 'bike', 'battle', 'party_menu', 'fainted', 'save']

if __name__ == '__main__':
    want = sys.argv[1:] or SCENES
    for name in want:
        e = Emu()
        base(e)
        e.time(UNIX)
        try:
            globals()['scene_' + name](e)
        finally:
            try:
                e.quit()
            except Exception:
                pass
    print('%d failed' % check.failed)
    sys.exit(1 if check.failed else 0)
