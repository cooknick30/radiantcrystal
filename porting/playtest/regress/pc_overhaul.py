"""The PC: one Pokémon storage screen and 400 kinds of stored items.

Pokémon: BILL'S PC opens the storage screen at once (no WITHDRAW / DEPOSIT /
MOVE menu). A on a Pokémon opens its menu (MOVE, SUMMARY, WITHDRAW or STORE,
GIVE ITEM or TAKE ITEM, MARK, RELEASE); SELECT switches to the quick hand,
where A picks a Pokémon up and puts it down at once; the box's own menu
switches between Pokémon and held items.

Items: the PC held 50 kinds. It now holds PC_ITEMS_TOTAL_COUNT (400, more than
there are items), the new slots lying in save space the game never used. Saves
keep their size; an older save keeps its 50 slots and gets the new ones empty.

    python3 porting/playtest/regress/pc_overhaul.py [mons items ui old]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/pc_overhaul.py

Screenshots go to $PLAYTEST_OUT/pc_overhaul_<emulator>_<name>.png.
"""
import sys, os, re, glob, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
import kanto as K

EMU = 'vbam' if os.environ.get('EMU_HOST', 'h') == 'hr' else 'mgba'
FIXTURES = os.path.join(ROMDIR, 'porting', 'save_compat', 'fixtures')
PC_ITEMS, EXTRA = 0x498, 0x1A9C + 160      # SaveBlock1: pcItems, secretBases[1]
OLD_COUNT, TOTAL = 50, 400
SECRET_BASES_END = 0x271C
# The PC's slots end here; the bag's big pockets follow (346 slots, item.c
# SetBagItemsPointers), then nothing to the end of the secret bases.
PC_END = EXTRA + (TOTAL - OLD_COUNT) * 4
BAG_END = PC_END + 346 * 4
SAVE_FORMAT = 0x3D5A
BOX_MONS = 4                                # PokemonStorage: boxes after currentBox
AREA_BOX, AREA_PARTY, AREA_TITLE, AREA_BUTTONS = 0, 1, 2, 3
# this build's SAVE_FORMAT_VERSION (25 when the slots were added)
CURRENT_FORMAT = int(re.search(r'#define\s+SAVE_FORMAT_VERSION\s+(\d+)', open(ROMDIR + '/include/game_build.h').read()).group(1))
bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail if not ok else ''), flush=True)
    if not ok:
        bad.append(what)


def shot(e, name):
    e.shot(os.path.join(OUT, 'pc_overhaul_%s_%s.png' % (EMU, name)))


def tasks_now(e):
    S = e.sym
    return [e.name(e.r32(S['gTasks'] + i * 40) & ~1) for i in range(16) if e.r8(S['gTasks'] + i * 40 + 4)]


def real_items():
    ids = {}
    for l in open(ROMDIR + '/include/constants/items.h'):
        m = re.match(r'#define (ITEM_\w+)\s+(\d+)\s*(//.*)?$', l)
        if m:
            ids.setdefault(int(m.group(2)), m.group(1))
    return [i for i in sorted(ids) if 0 < i < 397 and not re.match(r'ITEM_[0-9A-F]{3}$', ids[i])], ids


# ---------------------------------------------------------------- Pokémon

def cursor(e):
    S = e.sym
    return e.r8(S['sBoxCursorArea']), e.r8(S['sBoxCursorPosition'])


def holding(e):
    return e.r8(e.sym['sIsMonBeingMoved'])


def box_mon(e, slot, box=None):
    st = e.r32('gPokemonStoragePtr')
    if box is None:
        box = e.r8(st)
    raw = e.r(st + BOX_MONS + (box * 30 + slot) * 80, 80) + bytes(20)
    m = decode_mon(raw)
    return (sp(m['species']), it(m['item'])) if m else None


def party(e):
    out = []
    for i in range(6):
        m = decode_mon(e.r(e.sym['gPlayerParty'] + i * 100, 100))
        if m:
            out.append(sp(m['species']))
    return len(out), out   # gPlayerPartyCount is only brought up to date on leaving


def in_storage(e):
    return e.cb2() == e.sym['Cb2_PSS']


def settle(e, n=40):
    """Wait until the screen takes input again."""
    for _ in range(n):
        e.f(6)
        if tasks_now(e) == ['Cb_MainPSS']:
            e.f(6)
            return True
    return False


def key(e, k, hold=2):
    e.press(k, hold, 6)
    return settle(e)


def move_to(e, area, pos=0):
    """Walk the cursor there: the box's squares are 6 wide, the buttons are
    above the box's title, the party opens from its button."""
    for _ in range(60):
        a, p = cursor(e)
        if (a, p) == (area, pos):
            return True
        if a == AREA_PARTY and area != AREA_PARTY:
            key(e, 'B')
        elif area == AREA_PARTY:
            if a == AREA_PARTY:
                key(e, 'DOWN' if p < pos else 'UP')
            elif a == AREA_BUTTONS:
                if p != 0:
                    key(e, 'LEFT')
                else:
                    key(e, 'A')
            else:
                key(e, 'UP')
        elif area == AREA_BOX:
            if a != AREA_BOX:
                key(e, 'DOWN')
            elif p // 6 != pos // 6:
                key(e, 'DOWN' if p // 6 < pos // 6 else 'UP')
            else:
                key(e, 'RIGHT' if p < pos else 'LEFT')
        elif area == AREA_TITLE:
            key(e, 'START' if a == AREA_BOX else 'DOWN')
        else:
            key(e, 'UP')
    return False


def open_storage(e):
    run_script(e, '\tlockall\n\tspecial ShowPokemonStorageSystemPC\n\twaitstate\n\tsetvar VAR_0x8005, 77\n\treleaseall\n\tend\n')
    for _ in range(100):
        e.f(6)
        if in_storage(e) and tasks_now(e) == ['Cb_MainPSS']:
            e.f(20)
            return True
    return False


def box_menu_pick(e, row):
    move_to(e, AREA_TITLE)
    e.press('A', 2, 30)
    for _ in range(row):
        e.press('DOWN', 2, 12)
    e.press('A', 2, 20)
    e.f(80)
    return settle(e)


def leave_storage(e):
    move_to(e, AREA_BOX, 0)
    e.press('B', 2, 40)
    e.press('B', 2, 40)
    for _ in range(100):
        e.f(6)
        if e.cb2() == e.sym['CB2_Overworld'] and not e.r8(e.sym['sScriptContext2Enabled']):
            return True
    return False


def save_reset_continue(e):
    run_script(e, '\tspecial SaveGame\n\twaitstate\n\treleaseall\n\tend\n')
    for _ in range(40):
        e.press('A', 2, 20)
        if not e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']:
            break
    e.f(60)
    e.f(10, 'A', 'B', 'START', 'SELECT')
    seen_cb = set()
    for i in range(300):
        e.f(20)
        seen_cb.add(e.cb2())
        if e.cb2() == e.sym['CB2_Overworld'] and e.sym['CB2_MainMenu'] in seen_cb:
            e.f(120)
            return True
        e.press('A' if i % 4 else 'START')
    return False


def mons():
    e = Emu(save=os.path.join(OUT, 'pc_overhaul_mons_%s.sav' % EMU)); base(e)
    S = e.sym
    # party is full: these two go to the first box, squares 0 and 1
    script(e, '\tgivemon SPECIES_PIKACHU, 20, ITEM_LEFTOVERS\n\tgivemon SPECIES_EEVEE, 20, ITEM_NONE\n', 60); wait_idle(e)
    check('set up: Pikachu (Leftovers) and Eevee in the box', box_mon(e, 0) == ('SPECIES_PIKACHU', 'ITEM_LEFTOVERS')
          and box_mon(e, 1) == ('SPECIES_EEVEE', 'ITEM_NONE'), (box_mon(e, 0), box_mon(e, 1)))
    n0, p0 = party(e)

    check('the PC opens the storage screen itself, no option menu', open_storage(e)
          and e.r8(S['sCurrentBoxOption']) == 2 and cursor(e) == (AREA_BOX, 0), (e.name(e.cb2()), tasks_now(e)))
    check('the hand starts on the menus', e.r8(S['sCanOnlyMove']) == 0)
    shot(e, 'open')
    e.press('A', 2, 40)
    check('A on a Pokémon opens its menu', tasks_now(e) == ['Cb_OnSelectedMon'] and holding(e) == 0, tasks_now(e))
    shot(e, 'menu_first')
    e.press('B', 2, 30); settle(e)
    key(e, 'SELECT')
    check('SELECT switches to the quick hand', e.r8(S['sCanOnlyMove']) == 1)

    # party -> box
    move_to(e, AREA_PARTY, 0)
    key(e, 'A')
    check('A on a party Pokémon picks it up at once', holding(e) == 1 and party(e)[0] == n0 - 1, (holding(e), party(e)))
    shot(e, 'holding')
    move_to(e, AREA_BOX, 2)
    key(e, 'A')
    check('A on an empty box square puts it down', holding(e) == 0 and box_mon(e, 2) == (p0[0], 'ITEM_NONE'), (holding(e), box_mon(e, 2)))
    check('the party closed up behind it', party(e) == (n0 - 1, p0[1:]), party(e))

    # box -> party
    move_to(e, AREA_BOX, 1)
    key(e, 'A')
    check('A on a box Pokémon picks it up at once', holding(e) == 1 and box_mon(e, 1) is None, (holding(e), box_mon(e, 1)))
    move_to(e, AREA_PARTY, 5)
    key(e, 'A')
    check('and puts it down in the party', holding(e) == 0 and party(e) == (n0, p0[1:] + ['SPECIES_EEVEE']), party(e))

    # swap: a held Pokémon put on another one takes its place
    move_to(e, AREA_PARTY, 0)
    key(e, 'A')
    move_to(e, AREA_BOX, 0)
    key(e, 'A')
    check('put down on another Pokémon: they change places', holding(e) == 1 and box_mon(e, 0) == (p0[1], 'ITEM_NONE'), (holding(e), box_mon(e, 0)))
    move_to(e, AREA_BOX, 7)
    key(e, 'A')
    check('the one picked up that way goes down elsewhere', holding(e) == 0 and box_mon(e, 7) == ('SPECIES_PIKACHU', 'ITEM_LEFTOVERS'), box_mon(e, 7))

    # another box: with one in hand, to the next box and back
    move_to(e, AREA_BOX, 7)
    key(e, 'A')
    first = e.r8(e.r32('gPokemonStoragePtr'))
    move_to(e, AREA_TITLE)
    e.press('RIGHT', 2, 10); e.f(90); settle(e)
    second = e.r8(e.r32('gPokemonStoragePtr'))
    move_to(e, AREA_BOX, 3)
    key(e, 'A')
    check('carried to the next box and put down there', second == (first + 1) % 14 and holding(e) == 0
          and box_mon(e, 3, second) == ('SPECIES_PIKACHU', 'ITEM_LEFTOVERS'), (first, second, box_mon(e, 3, second)))
    key(e, 'A')
    move_to(e, AREA_TITLE)
    e.press('LEFT', 2, 10); e.f(90); settle(e)
    move_to(e, AREA_BOX, 7)
    key(e, 'A')
    check('and back again', e.r8(e.r32('gPokemonStoragePtr')) == first and box_mon(e, 7) == ('SPECIES_PIKACHU', 'ITEM_LEFTOVERS')
          and box_mon(e, 3, second) is None, box_mon(e, 7))

    # the last Pokémon able to battle stays in the party
    cnt = party(e)[0]
    for _ in range(cnt - 1):
        move_to(e, AREA_PARTY, 0)
        key(e, 'A')
        slot = next(i for i in range(8, 30) if box_mon(e, i) is None)
        move_to(e, AREA_BOX, slot)
        key(e, 'A')
    check('the party can be emptied down to one', party(e)[0] == 1 and holding(e) == 0, party(e))
    move_to(e, AREA_PARTY, 0)
    e.press('A', 2, 40)
    check('the last one cannot be picked up', holding(e) == 0 and party(e)[0] == 1, (holding(e), party(e)))
    shot(e, 'last_one')
    e.press('A', 2, 30); settle(e)

    # SELECT: the menus
    move_to(e, AREA_BOX, 7)
    key(e, 'SELECT')
    check('SELECT switches the hand to the menus', e.r8(S['sCanOnlyMove']) == 0)
    e.press('A', 2, 40)
    check('A then opens the Pokémon\'s menu', tasks_now(e) == ['Cb_OnSelectedMon'] and holding(e) == 0, tasks_now(e))
    shot(e, 'menu')
    e.press('B', 2, 30); settle(e)
    key(e, 'SELECT')
    check('SELECT again: back to pick up and place', e.r8(S['sCanOnlyMove']) == 1)

    # held items, from the box's menu
    check('box menu, HELD ITEMS: the same screen for held items', box_menu_pick(e, 3) and in_storage(e)
          and e.r8(S['sCurrentBoxOption']) == 3 and cursor(e)[0] == AREA_TITLE, (e.r8(S['sCurrentBoxOption']), cursor(e), tasks_now(e)))
    shot(e, 'held_items')
    move_to(e, AREA_BOX, 7)
    key(e, 'A')
    check('A takes the held item in hand', box_mon(e, 7) == ('SPECIES_PIKACHU', 'ITEM_NONE'), box_mon(e, 7))
    move_to(e, AREA_BOX, 0)
    key(e, 'A')
    check('A gives it to another Pokémon', box_mon(e, 0) == (p0[1], 'ITEM_LEFTOVERS'), box_mon(e, 0))
    key(e, 'A')     # "... is now held"
    check('box menu, POKéMON: back to moving Pokémon', box_menu_pick(e, 3) and e.r8(S['sCurrentBoxOption']) == 2,
          (e.r8(S['sCurrentBoxOption']), tasks_now(e)))
    if e.r8(S['sCanOnlyMove']):
        key(e, 'SELECT')

    # the Pokémon's own menu: MOVE, SUMMARY, WITHDRAW, GIVE ITEM / TAKE ITEM, MARK, RELEASE, CANCEL
    def menu_pick(row):
        e.press('A', 2, 40)
        ok = tasks_now(e) == ['Cb_OnSelectedMon']
        for _ in range(row):
            e.press('DOWN', 2, 12)
        e.press('A', 2, 30)
        return ok
    had = has_item_now(e, 'ITEM_LEFTOVERS', 1)
    move_to(e, AREA_BOX, 0)
    menu_pick(3)
    shot(e, 'take_item')
    check('menu, TAKE ITEM: the held item goes to the Bag', box_mon(e, 0) == (p0[1], 'ITEM_NONE') and not had
          and has_item_now(e, 'ITEM_LEFTOVERS', 1), (box_mon(e, 0), had))
    e.press('A', 2, 30); settle(e)
    move_to(e, AREA_BOX, 7)
    menu_pick(3)
    opened = False
    for _ in range(60):
        e.f(6)
        if 'Task_BagMenu_HandleInput' in tasks_now(e):
            opened = True
            break
    check('menu, GIVE ITEM: the Bag opens', opened, tasks_now(e))
    e.f(60)         # the Bag fades in
    shot(e, 'give_item_bag')
    e.press('A', 2, 10)
    for _ in range(100):
        e.f(6)
        if in_storage(e) and tasks_now(e) == ['Cb_ReshowPSS']:
            break
    e.f(90)
    shot(e, 'give_item')
    given = box_mon(e, 7)
    check('the item picked there is now held', given is not None and given[0] == 'SPECIES_PIKACHU' and given[1] != 'ITEM_NONE'
          and in_storage(e), (given, tasks_now(e)))
    e.press('A', 2, 30); settle(e)
    menu_pick(0)
    settle(e)
    check('menu, MOVE: the Pokémon is picked up', holding(e) == 1 and box_mon(e, 7) is None, (holding(e), box_mon(e, 7)))
    move_to(e, AREA_PARTY, 1)
    menu_pick(0)
    settle(e)
    check('menu, PLACE: and put down in the party', holding(e) == 0 and party(e)[0] == 2 and party(e)[1][1] == 'SPECIES_PIKACHU', party(e))
    move_to(e, AREA_PARTY, 1)
    menu_pick(3)
    check('a party Pokémon gives its item back the same way', has_item_now(e, given[1], 1), given)
    e.press('A', 2, 30); settle(e)

    check('B, B leaves and the PC\'s script goes on', leave_storage(e) and e.r16(S['gSpecialVar_0x8005']) == 77,
          (e.name(e.cb2()), e.r16(S['gSpecialVar_0x8005'])))
    want = (party(e), [box_mon(e, i) for i in range(30)])
    check('save, reset, Continue', save_reset_continue(e))
    check('party and box are as they were left', (party(e), [box_mon(e, i) for i in range(30)]) == want)

    # through the PC itself: BILL'S PC is the first entry of the PC's list
    run_script(e, '\tgoto EventScript_PCMainMenu\n')
    for _ in range(60):
        e.f(6)
        if multichoice_open(e):
            break
    opened = False
    for _ in range(80):
        e.press('A', 2, 10)
        if in_storage(e):
            opened = settle(e)
            break
    check('the PC\'s first entry goes straight to the storage screen', opened and e.r8(S['sCurrentBoxOption']) == 2, (e.name(e.cb2()), tasks_now(e)))
    move_to(e, AREA_BOX, 0)
    e.press('B', 2, 40); e.press('B', 2, 40)
    back = False
    for _ in range(100):
        e.f(6)
        if e.cb2() == e.sym['CB2_Overworld'] and multichoice_open(e):
            back = True
            break
    check('leaving it comes back to the PC\'s list', back, (e.name(e.cb2()), tasks_now(e)))
    shot(e, 'pc_list')
    e.press('B', 2, 60)
    check('B turns the PC off', wait_idle(e))
    e.quit()


# ------------------------------------------------------------------ items

def slots(e):
    sb1 = e.r32('gSaveBlock1Ptr')
    raw = e.r(sb1 + PC_ITEMS, OLD_COUNT * 4) + e.r(sb1 + EXTRA, (TOTAL - OLD_COUNT) * 4)
    return [struct.unpack_from('<HH', raw, i * 4) for i in range(TOTAL)]


def stored(e):
    return [s for s in slots(e) if s[0]]


def add_pc(e, pairs):
    """addpcitem for each (item, count); returns the results."""
    res = []
    for c in range(0, len(pairs), 30):
        part = pairs[c:c + 30]
        body = '\tsetvar VAR_0x8006, 0\n\tsetvar VAR_0x8007, 0\n'
        for n, (item, count) in enumerate(part):
            body += '\taddpcitem %d, %d\n\tcompare VAR_RESULT, TRUE\n\tcall_if_eq Bit%d\n' % (item, count, n)
        body += '\treleaseall\n\tend\n'
        for n in range(len(part)):
            v = 'VAR_0x8006' if n < 15 else 'VAR_0x8007'
            body += 'Bit%d:\n\taddvar %s, %d\n\treturn\n' % (n, v, 1 << (n % 15))
        run_script(e, body); e.f(20)
        for _ in range(300):
            if not e.r8(e.sym['sScriptContext2Enabled']):
                break
            e.f(4)
        bits = e.r16(e.sym['gSpecialVar_0x8006']) | e.r16(e.sym['gSpecialVar_0x8007']) << 15
        res += [bool(bits >> n & 1) for n in range(len(part))]
    return res


def other_bytes(e):
    """SaveBlock1 without the PC's slots and what changes by itself."""
    sb1 = e.r32('gSaveBlock1Ptr')
    raw = bytearray(e.r(sb1, 0x3D9C))
    raw[PC_ITEMS:PC_ITEMS + OLD_COUNT * 4] = bytes(OLD_COUNT * 4)
    raw[EXTRA:EXTRA + (TOTAL - OLD_COUNT) * 4] = bytes((TOTAL - OLD_COUNT) * 4)
    return bytes(raw)


def diff_ranges(a, b):
    out = []
    for i in range(len(a)):
        if a[i] != b[i]:
            if out and out[-1][1] == i:
                out[-1][1] = i + 1
            else:
                out.append([i, i + 1])
    return [(hex(x), hex(y)) for x, y in out]


def items():
    real, names = real_items()
    e = Emu(save=os.path.join(OUT, 'pc_overhaul_items_%s.sav' % EMU)); base(e)
    sb1 = e.r32('gSaveBlock1Ptr')
    check('a new game starts with every slot empty', stored(e) == [] and e.r(sb1 + EXTRA, PC_END - EXTRA) == bytes(PC_END - EXTRA))
    before = other_bytes(e)

    pairs = [(i, i % 9 + 1) for i in real]
    res = add_pc(e, pairs)
    check('every item of the game (%d kinds) goes into the PC' % len(real), all(res), [names[p[0]] for p, r in zip(pairs, res) if not r][:5])
    check('each in its own slot, in order, the 51st onwards in the new slots', slots(e)[:len(real)] == pairs
          and all(s == (0, 0) for s in slots(e)[len(real):]), stored(e)[:3])
    res = add_pc(e, [(i, 990) for i in real[:60]])
    check('more of a stored kind stacks up to 999', all(res) and all(s == (i, i % 9 + 1 + 990) for s, i in zip(slots(e), real[:60])), slots(e)[:2])

    # fill the last slots with the unused item numbers, then nothing new fits
    # (there are fewer item numbers than slots: the last few are numbers past the item table)
    spare = [i for i in range(1, 397 + TOTAL) if i not in real][:TOTAL - len(real)]
    res = add_pc(e, [(i, 1) for i in spare])
    check('all %d slots can be filled' % TOTAL, all(res) and len(stored(e)) == TOTAL, len(stored(e)))
    left = [max(spare) + 1]
    full = slots(e)
    res = add_pc(e, [(left[0], 1), (real[0], 10), (real[100], 5)])
    check('a full PC refuses a new kind and a stack that would pass 999, and takes what stacks',
          res == [False, False, True] and slots(e)[:100] == full[:100] and slots(e)[100][1] == full[100][1] + 5
          and slots(e)[101:] == full[101:], res)
    after = other_bytes(e)
    check('nothing else in the save changed', before == after, diff_ranges(before, after)[:6])
    check('the save space after the bag\'s pockets is untouched', e.r(sb1 + BAG_END, SECRET_BASES_END - BAG_END) == bytes(SECRET_BASES_END - BAG_END))

    want = slots(e)
    check('save, reset, Continue', save_reset_continue(e))
    check("all %d slots are as saved" % TOTAL, slots(e) == want)
    e.quit()


# ---------------------------------------------------------------- screens

def list_pos(e):
    return e.r16(e.sym['sListMenuState'] + 4) + e.r16(e.sym['sListMenuState'] + 6)


def list_to(e, pos):
    for _ in range(500):
        p = list_pos(e)
        if p == pos:
            return True
        if pos - p >= 6:
            e.press('RIGHT', 2, 5)
        elif p - pos >= 6:
            e.press('LEFT', 2, 5)
        else:
            e.press('DOWN' if p < pos else 'UP', 2, 5)
        if list_pos(e) == p:        # a page key at the end of the list
            e.press('DOWN' if p < pos else 'UP', 2, 5)
    return False


def wait_task(e, name, n=80):
    for _ in range(n):
        e.f(6)
        if name in tasks_now(e):
            e.f(10)
            return True
    return False


def ui():
    real, names = real_items()
    usable = [i for i in real if names[i] not in ('ITEM_POTION',)][:120]
    e = Emu(save=os.path.join(OUT, 'pc_overhaul_ui_%s.sav' % EMU)); base(e)
    S = e.sym
    add_pc(e, [(i, 3) for i in usable])
    potion = next(i for i in real if names[i] == 'ITEM_POTION')
    script(e, '\tadditem ITEM_POTION, 5\n'); wait_idle(e)
    pc0 = stored(e)

    run_script(e, '\tlockall\n\tspecial PlayerPC\n\twaitstate\n\tsetvar VAR_0x8005, 78\n\treleaseall\n\tend\n')
    check('the player\'s PC opens', wait_task(e, 'Task_TopMenuHandleInput'), tasks_now(e))
    e.press('A', 2, 10)
    wait_task(e, 'Task_TopMenu_ItemStorageSubmenu_HandleInput')
    e.press('A', 2, 10)
    check('WITHDRAW ITEM lists the stored items', wait_task(e, 'Task_ItemPcMain') and e.cb2() == S['ItemPc_MainCB'], tasks_now(e))

    # the 100th kind is in the new slots: withdraw two of it
    check('the list scrolls to the 100th kind (LEFT/RIGHT turn a page)', list_to(e, 99), list_pos(e))
    shot(e, 'list_100')
    e.press('A', 2, 10); wait_task(e, 'Task_ItemPcSubmenuRun')
    e.press('A', 2, 10); wait_task(e, 'Task_ItemPcHandleWithdrawMultiple')
    e.press('UP', 2, 10)
    e.press('A', 2, 10); wait_task(e, 'Task_ItemPcWaitButtonAndFinishWithdrawMultiple')
    shot(e, 'withdrawn')
    e.press('A', 2, 10); wait_task(e, 'Task_ItemPcMain')
    item = usable[99]
    check('two %s withdrawn from a new slot: one left there, two in the Bag' % names[item],
          stored(e)[99] == (item, 1) and len(stored(e)) == 120 and has_item_now(e, names[item], 2) and not has_item_now(e, names[item], 3), stored(e)[99])
    wait_task(e, 'Task_ItemPcMain')

    # the last one of a kind: its slot closes up
    list_to(e, 119)
    e.press('A', 2, 10); wait_task(e, 'Task_ItemPcSubmenuRun')
    e.press('A', 2, 10); wait_task(e, 'Task_ItemPcHandleWithdrawMultiple')
    e.press('UP', 2, 10); e.press('UP', 2, 10)
    e.press('A', 2, 10); wait_task(e, 'Task_ItemPcWaitButtonAndFinishWithdrawMultiple')
    e.press('A', 2, 10); wait_task(e, 'Task_ItemPcMain')
    check('all three of the last kind withdrawn: 119 kinds left', len(stored(e)) == 119 and all(s[0] != usable[119] for s in stored(e)), len(stored(e)))

    # SELECT moves a kind: from the 3rd place to the 61st, across the two runs of slots
    order = [s[0] for s in stored(e)]
    list_to(e, 2)
    e.press('SELECT', 2, 20)
    list_to(e, 61)
    e.press('A', 2, 30); wait_task(e, 'Task_ItemPcMain')
    moved = order[:2] + order[3:61] + [order[2]] + order[61:]
    check('SELECT carries a kind from the 3rd place to the 61st', [s[0] for s in stored(e)] == moved, [s[0] for s in stored(e)][:5])
    order = moved
    list_to(e, 70)
    e.press('SELECT', 2, 20)
    list_to(e, 5)
    e.press('A', 2, 30); wait_task(e, 'Task_ItemPcMain')
    moved = order[:5] + [order[70]] + order[5:70] + order[71:]
    check('and one from the 71st place back to the 6th', [s[0] for s in stored(e)] == moved, [s[0] for s in stored(e)][:8])
    shot(e, 'moved')

    e.press('B', 2, 10)
    check('B goes back to the PC', wait_task(e, 'Task_TopMenu_ItemStorageSubmenu_HandleInput'), tasks_now(e))

    # DEPOSIT ITEM: a kind the PC does not hold goes into the first free slot (the 120th)
    e.press('DOWN', 2, 10)
    e.press('A', 2, 10)
    check('DEPOSIT ITEM opens the Bag', wait_task(e, 'Task_BagMenu_HandleInput'), tasks_now(e))
    e.f(60)         # the Bag fades in
    e.press('A', 2, 10); wait_task(e, 'Task_ChooseHowManyToDeposit')
    e.press('UP', 2, 10); e.press('UP', 2, 10); e.press('UP', 2, 10)
    e.press('A', 2, 10); wait_task(e, 'Task_ActuallyToss')
    shot(e, 'deposited')
    e.press('A', 2, 10); wait_task(e, 'Task_BagMenu_HandleInput')
    got = stored(e)
    check('four POTIONs deposited into the 120th slot, one kept', len(got) == 120 and got[119] == (potion, 4)
          and has_item_now(e, 'ITEM_POTION', 1) and not has_item_now(e, 'ITEM_POTION', 2), got[-1])
    wait_task(e, 'Task_BagMenu_HandleInput')
    e.press('B', 2, 10)
    wait_task(e, 'Task_TopMenu_ItemStorageSubmenu_HandleInput')
    e.press('B', 2, 20); wait_task(e, 'Task_TopMenuHandleInput')
    e.press('B', 2, 20)
    check('the PC closes and its script goes on', wait_idle(e) and e.r16(S['gSpecialVar_0x8005']) == 78, tasks_now(e))

    want = slots(e)
    check('save, reset, Continue', save_reset_continue(e))
    check('the PC holds the same items', slots(e) == want)
    e.quit()


def has_item_now(e, item, n):
    """checkitem while a menu is open would disturb it: count in the bag's pockets instead."""
    sb1 = e.r32('gSaveBlock1Ptr')
    keyv = e.r32(e.r32('gSaveBlock2Ptr') + 0xAC) & 0xFFFF
    want = K.const(item)
    total = 0
    for p in range(6):
        ptr, cap = struct.unpack('<IB', e.r(e.sym['gBagPockets'] + 8 * p, 5))
        raw = e.r(ptr, 4 * cap)
        for i in range(0, len(raw), 4):
            iid, q = struct.unpack_from('<HH', raw, i)
            if iid == want:
                total += q ^ keyv
    return total >= n


# -------------------------------------------------------------- old saves

SECTOR, DATA = 0x1000, 0xF80


def newest_slot(sav):
    best = None
    for slot in range(2):
        for s in range(14):
            off = (slot * 14 + s) * SECTOR
            sid, chk, sig, cnt = struct.unpack_from('<HHII', sav, off + 0xFF4)
            if sig == 0x08012025 and (best is None or cnt > best[0]):
                best = (cnt, slot)
    return best[1]


def sector_of(sav, slot, sid):
    for s in range(14):
        off = (slot * 14 + s) * SECTOR
        if struct.unpack_from('<H', sav, off + 0xFF4)[0] == sid:
            return off
    raise KeyError(sid)


def checksum(data):
    total = sum(struct.unpack_from('<%dI' % (len(data) // 4), data)) & 0xFFFFFFFF
    return ((total >> 16) + total) & 0xFFFF


def saveblock1(sav):
    slot = newest_slot(sav)
    return b''.join(bytes(sav[sector_of(sav, slot, sid):][:DATA]) for sid in range(1, 5))


def with_full_pc(sav, pairs):
    """The save as its own game would have written it with these 50 kinds in the PC."""
    sav = bytearray(sav)
    off = sector_of(sav, newest_slot(sav), 1)
    assert checksum(sav[off:off + DATA]) == struct.unpack_from('<H', sav, off + 0xFF6)[0], 'checksum rule'
    for n, (item, count) in enumerate(pairs):
        struct.pack_into('<HH', sav, off + PC_ITEMS + n * 4, item, count)
    struct.pack_into('<H', sav, off + 0xFF6, checksum(sav[off:off + DATA]))
    return bytes(sav)


def old_one(path, fill):
    real, names = real_items()
    tag = os.path.basename(path)
    sav = open(path, 'rb').read()
    pairs = [(i, 100 + n) for n, i in enumerate(real[:OLD_COUNT])]
    if fill:
        sav = with_full_pc(sav, pairs)
    sb1_old = saveblock1(sav)
    fmt = struct.unpack_from('<H', sb1_old, SAVE_FORMAT)[0]
    old_slots = [struct.unpack_from('<HH', sb1_old, PC_ITEMS + i * 4) for i in range(OLD_COUNT)]
    old_extra = sb1_old[EXTRA:SECRET_BASES_END]
    scratch = os.path.join(OUT, 'pc_overhaul_old_%s.sav' % EMU)
    with open(scratch, 'wb') as g:
        g.write(sav)
    e = Emu(save=scratch)
    e.time(K.UNIX)
    seen_cb = set()
    for _ in range(400):
        e.f(20)
        e.press('A', 2, 6)
        seen_cb.add(e.cb2())
        if e.cb2() == e.sym['CB2_Overworld'] and e.sym['CB2_MainMenu'] in seen_cb:
            e.f(160)
            break
    for _ in range(40):         # a phone call or a scene on arrival
        if not busy(e):
            break
        e.press('A', 2, 20)
    sb1 = e.r32('gSaveBlock1Ptr')
    what = '%s (format %d%s)' % (tag, fmt, ', PC filled to 50 kinds' if fill else '')
    check('%s continues' % what, e.cb2() == e.sym['CB2_Overworld'] and e.r16(sb1 + SAVE_FORMAT) == CURRENT_FORMAT,
          (e.name(e.cb2()), e.r16(sb1 + SAVE_FORMAT)))
    check('%s: the old save did not have the new slots empty (19 unused secret bases)' % tag, fmt >= 25 or any(old_extra))
    now = slots(e)
    check('%s: its 50 slots are as saved, the 350 new ones empty' % tag, now[:OLD_COUNT] == old_slots
          and all(s == (0, 0) for s in now[OLD_COUNT:]) and e.r(sb1 + EXTRA, PC_END - EXTRA) == bytes(PC_END - EXTRA),
          (now[:2], [s for s in now[OLD_COUNT:] if s != (0, 0)][:3]))
    if fill:
        more = [(i, 7) for i in real[OLD_COUNT:OLD_COUNT + 40]]
        res = add_pc(e, more)
        check('%s: 40 more kinds go in on top of its 50' % tag, all(res) and stored(e) == pairs + more, len(stored(e)))
        want = slots(e)
        check('%s: save, reset, Continue' % tag, save_reset_continue(e))
        check('%s: all 90 kinds are still there' % tag, slots(e) == want, len(stored(e)))
        shot(e, 'old_' + tag.replace('.sav', ''))
    e.quit()


def old():
    mine = sorted(glob.glob(os.path.join(FIXTURES, '*-%s*.sav' % EMU)))
    by_commit = {}
    for p in mine:
        by_commit.setdefault(os.path.basename(p).split('-')[0], p)
    picks = sorted(by_commit.values(), key=os.path.getmtime)
    picks = [picks[0], picks[len(picks) // 2], picks[-1]] if len(picks) > 3 else picks
    picks += sorted(glob.glob(os.path.join(HERE, 'saves', 'roamers_after_scene_%s.sav' % EMU)))
    extra = os.environ.get('PC_OVERHAUL_SAVES', '')
    picks += [p for p in extra.split(':') if p]
    for n, p in enumerate(dict.fromkeys(picks)):
        old_one(p, fill=False)
        old_one(p, fill=True)


PARTS = {'mons': mons, 'items': items, 'ui': ui, 'old': old}

if __name__ == '__main__':
    for name in (sys.argv[1:] or list(PARTS)):
        PARTS[name]()
    print('FAILED: %s' % bad if bad else 'PASS')
    sys.exit(1 if bad else 0)
