"""The bag: six pockets, each too big to fill in play.

ITEMS holds 250 stacks (it held 20), KEY ITEMS 72 (25), POKé BALLS 24 (12);
berries have the BERRIES pocket again and Apricorns a pocket of their own,
both one stack of up to 999 a kind. The big pockets live in save space the
game never used (after the PC's extra slots), so the save file keeps its size.

  new   every kind of item goes in at once and lands in its pocket; stacks
        of 99 open a second stack; save, reset, Continue keeps it all
  ui    the Bag turns through all six pockets and scrolls a 200-kind list
  old   a save of the format before (bag in SaveBlock1's own five arrays)
        continues with every item, in its new pocket; BAG_POCKETS_SAVES adds
        real saves (a ':' separated list)

    python3 porting/playtest/regress/bag_pockets.py [new ui old]
    EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so python3 porting/playtest/regress/bag_pockets.py

Screenshots go to $PLAYTEST_OUT/bag_pockets_<emulator>_<name>.png.
"""
import sys, os, re, glob, json, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE)); sys.path.insert(0, HERE)
from kanto import *
import kanto as K
from midgame_saves import save_reset_continue

EMU = 'vbam' if os.environ.get('EMU_HOST', 'h') == 'hr' else 'mgba'
FIXTURES = os.path.join(ROMDIR, 'porting', 'save_compat', 'fixtures')
ITEMS, BALLS, TMHM, BERRIES, KEYS, APRICORNS = range(6)
NAMES = ['ITEMS', 'POKe BALLS', 'TMs & HMs', 'BERRIES', 'KEY ITEMS', 'APRICORNS']
CAPACITY = [250, 24, 64, 46, 72, 30]
# SaveBlock1 as saves before format 27 held the bag
OLD_ARRAYS = [(0x560, 30), (0x5D8, 30), (0x650, 16), (0x690, 64), (0x790, 46)]   # items, key, balls, TM/HM, berries
SECRET_BASE_1, SECRET_BASES_END = 0x1A9C + 160, 0x271C
BAG_EXTRA = SECRET_BASE_1 + 350 * 4          # after the PC's extra slots
SAVE_FORMAT, SB2_KEY = 0x3D5A, 0xAC
CURRENT_FORMAT = int(re.search(r'#define\s+SAVE_FORMAT_VERSION\s+(\d+)', open(ROMDIR + '/include/game_build.h').read()).group(1))
DATA = json.load(open(ROMDIR + '/src/data/items.json'))['items']
bad = []


def check(what, ok, detail=''):
    print('%s %s %s' % ('ok  ' if ok else 'FAIL', what, detail if not ok else ''), flush=True)
    if not ok:
        bad.append(what)


def shot(e, name):
    e.shot(os.path.join(OUT, 'bag_pockets_%s_%s.png' % (EMU, name)))


def pocket_of(item_id):
    """The pocket item.c ItemId_GetPocket gives an item number."""
    if K.const('ITEM_CHERI_BERRY') <= item_id <= K.const('ITEM_ENIGMA_BERRY'):
        return BERRIES
    if K.const('ITEM_RED_APRICORN') <= item_id <= K.const('ITEM_PNK_APRICORN'):
        return APRICORNS
    name = DATA[item_id]['pocket'] if item_id < len(DATA) else 'POCKET_NONE'
    return {'POCKET_ITEMS': ITEMS, 'POCKET_POKE_BALLS': BALLS, 'POCKET_TM_HM': TMHM,
            'POCKET_BERRIES': BERRIES, 'POCKET_KEY_ITEMS': KEYS}.get(name)


def kinds(pocket):
    """Names of the real items of a pocket."""
    out = []
    for n, i in enumerate(DATA):
        if n and pocket_of(n) == pocket and not re.match(r'ITEM_[0-9A-F]{3}$', i['itemId']) and i['english'] != '????????':
            out.append(i['itemId'])
    return out


def pockets(e):
    """[(capacity, [(item, count), ...]) per pocket], read from the game's own pocket table."""
    key = e.r32(e.r32('gSaveBlock2Ptr') + SB2_KEY) & 0xFFFF
    out = []
    for p in range(6):
        ptr, cap = struct.unpack('<IB', e.r(e.sym['gBagPockets'] + 8 * p, 5))
        raw = e.r(ptr, 4 * cap)
        slots = [struct.unpack_from('<HH', raw, 4 * s) for s in range(cap)]
        out.append((cap, [(i, q ^ key) for i, q in slots if i]))
    return out


def totals(pk):
    t = {}
    for p, (cap, slots) in enumerate(pk):
        for i, q in slots:
            t[(p, i)] = t.get((p, i), 0) + q
    return t


def tasks_now(e):
    S = e.sym
    return [e.name(e.r32(S['gTasks'] + i * 40) & ~1) for i in range(16) if e.r8(S['gTasks'] + i * 40 + 4)]


def wait_task(e, name, maxf=600):
    for _ in range(maxf // 4):
        if name in tasks_now(e):
            return True
        e.f(4)
    return False


def give(e, pairs):
    for n in range(0, len(pairs), 30):
        script(e, ''.join('\tadditem %s, %d\n' % p for p in pairs[n:n + 30]), 60)
        for _ in range(300):
            if not e.r8(e.sym['sScriptContext2Enabled']):
                break
            e.f(4)


def start(name):
    sav = os.path.join(OUT, 'bag_pockets_%s_%s.sav' % (name, EMU))
    if os.path.exists(sav):
        os.remove(sav)
    e = Emu(save=sav)
    base(e)
    return e


# ------------------------------------------------------------------ new

def new():
    e = start('new')
    pk = pockets(e)
    check('six pockets of 250, 24, 64, 46, 72 and 30 slots', [c for c, _ in pk] == CAPACITY, [c for c, _ in pk])
    before = totals(pk)
    want = dict(before)
    for p in range(6):
        names = kinds(p)
        give(e, [(n, 3) for n in names])
        for n in names:
            want[(p, K.const(n))] = want.get((p, K.const(n)), 0) + 3
        print('   %s: %d kinds' % (NAMES[p], len(names)), flush=True)
    got = totals(pockets(e))
    check('every kind of item in the game fits at once, each in its pocket', got == want,
          sorted(set(want.items()) ^ set(got.items()))[:6])
    check('ITEMS holds far more than 20 kinds', len(pockets(e)[ITEMS][1]) > 100, len(pockets(e)[ITEMS][1]))
    berries, apricorns = pockets(e)[BERRIES][1], pockets(e)[APRICORNS][1]
    check('the BERRIES pocket holds Crystal\'s berries', (K.const('ITEM_ORAN_BERRY'), 3) in berries
          and (K.const('ITEM_SITRUS_BERRY'), 3) in berries, berries[:4])
    check('the APRICORNS pocket holds the seven Apricorns', sorted(i for i, _ in apricorns) ==
          list(range(K.const('ITEM_RED_APRICORN'), K.const('ITEM_PNK_APRICORN') + 1)), apricorns)

    potion, oran, red = K.const('ITEM_POTION'), K.const('ITEM_ORAN_BERRY'), K.const('ITEM_RED_APRICORN')
    # additem takes a count of up to 255
    give(e, [('ITEM_POTION', 99), ('ITEM_POTION', 99), ('ITEM_ORAN_BERRY', 250), ('ITEM_ORAN_BERRY', 250),
             ('ITEM_RED_APRICORN', 200), ('ITEM_RED_APRICORN', 200)])
    pk = pockets(e)
    stacks = sorted(q for i, q in pk[ITEMS][1] if i == potion)
    check('201 POTIONs are two stacks of 99 and one of 3', stacks == [3, 99, 99], stacks)
    check('503 BERRYs and 403 RED APRICORNs are one stack each', [q for i, q in pk[BERRIES][1] if i == oran] == [503]
          and [q for i, q in pk[APRICORNS][1] if i == red] == [403], (pk[BERRIES][1][:2], pk[APRICORNS][1][:2]))
    check('checkitem and removeitem count across stacks', has_item(e, 'ITEM_POTION', 201) and not has_item(e, 'ITEM_POTION', 202))
    script(e, '\tremoveitem ITEM_POTION, 150\n\tremoveitem ITEM_RED_APRICORN, 203\n\tremoveitem ITEM_RED_APRICORN, 200\n', 30)
    check('150 POTIONs and every RED APRICORN used up', has_item(e, 'ITEM_POTION', 51) and not has_item(e, 'ITEM_POTION', 52)
          and not has_item(e, 'ITEM_RED_APRICORN'))

    want = totals(pockets(e))
    check('save, reset, Continue', save_reset_continue(e))
    check('the bag is as saved', totals(pockets(e)) == want and e.r16(e.r32('gSaveBlock1Ptr') + SAVE_FORMAT) == CURRENT_FORMAT)
    e.ss(os.path.join(OUT, 'bag_pockets_full_%s.ss' % EMU))
    e.quit()


# ------------------------------------------------------------------- ui

def ui():
    e = start('ui')
    for p in range(6):
        give(e, [(n, 2) for n in kinds(p)])
    S = e.sym
    pos_at = S['gBagPositionStruct']
    e.w32(S['gMain'] + 4, S['CB2_BagMenuFromStartMenu'] | 1)      # gMain.callback2
    check('the Bag opens', wait_task(e, 'Task_BagMenu_HandleInput'), tasks_now(e))
    e.f(60)
    seen = [e.r8(pos_at + 5)]
    shot(e, 'pocket_%d' % seen[0])
    for _ in range(6):
        e.press('RIGHT', 2, 10)
        e.f(50)
        wait_task(e, 'Task_BagMenu_HandleInput')
        seen.append(e.r8(pos_at + 5))
        shot(e, 'pocket_%d' % seen[-1])
    check('RIGHT turns through six pockets and comes back round', seen == [0, 1, 2, 3, 4, 5, 0], seen)
    e.press('LEFT', 2, 10); e.f(50)
    check('LEFT from ITEMS opens APRICORNS', e.r8(pos_at + 5) == APRICORNS, e.r8(pos_at + 5))
    e.press('RIGHT', 2, 10); e.f(50)

    n = len(pockets(e)[ITEMS][1])
    for _ in range(n + 10):
        e.press('DOWN', 2, 6)
    e.f(20)
    cursor = e.r16(pos_at + 8) + e.r16(pos_at + 8 + 12)
    check('the ITEMS list scrolls down %d kinds to CLOSE BAG' % n, cursor == n and n > 100, (cursor, n))
    shot(e, 'items_end')
    e.press('UP', 2, 6); e.f(20)
    shot(e, 'items_last')
    e.press('A', 2, 10); e.f(40)
    shot(e, 'items_menu')
    e.press('B', 2, 10); e.f(30)
    e.press('B', 2, 10)
    for _ in range(100):
        e.f(4)
        if e.cb2() == S['CB2_Overworld']:
            break
    e.f(60)
    for _ in range(10):
        if not busy(e):
            break
        e.press('B', 2, 20)
    check('B closes the Bag and the game goes on', e.cb2() == S['CB2_Overworld'], e.name(e.cb2()))
    e.quit()


# ------------------------------------------------------------ old saves

SECTOR, CHUNK = 0x1000, 0xF80
SB1_SIZE = 0x3D9C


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
    data = bytes(data) + bytes(-len(data) % 4)
    total = sum(struct.unpack_from('<%dI' % (len(data) // 4), data)) & 0xFFFFFFFF
    return ((total >> 16) + total) & 0xFFFF


def sizes():
    return {sid: min(CHUNK, SB1_SIZE - (sid - 1) * CHUNK) for sid in range(1, 5)}


def saveblock1(sav):
    slot = newest_slot(sav)
    return bytearray(b''.join(bytes(sav[sector_of(sav, slot, sid):][:CHUNK]) for sid in range(1, 5)))[:SB1_SIZE]


def key_of(sav):
    return struct.unpack_from('<I', sav, sector_of(sav, newest_slot(sav), 0) + SB2_KEY)[0] & 0xFFFF


def with_saveblock1(sav, sb1):
    sav = bytearray(sav)
    slot = newest_slot(sav)
    for sid, size in sizes().items():
        off = sector_of(sav, slot, sid)
        assert checksum(sav[off:off + size]) == struct.unpack_from('<H', sav, off + 0xFF6)[0], 'checksum rule'
        sav[off:off + size] = sb1[(sid - 1) * CHUNK:(sid - 1) * CHUNK + size]
        struct.pack_into('<H', sav, off + 0xFF6, checksum(sav[off:off + size]))
    return bytes(sav)


def old_bag(sb1, key):
    """Item totals of a bag held in SaveBlock1's five arrays."""
    t = {}
    for off, count in OLD_ARRAYS:
        for s in range(count):
            i, q = struct.unpack_from('<HH', sb1, off + 4 * s)
            if i and q ^ key:
                t[i] = t.get(i, 0) + (q ^ key)
    return t


def as_format_26(sav, bag):
    """This build's save rewritten as the format before: bag = five lists of (item, count)
    for the old ITEMS, KEY ITEMS, POKé BALLS, TMs & HMs and BERRIES arrays."""
    sb1, key = saveblock1(sav), key_of(sav)
    for (off, count), slots in zip(OLD_ARRAYS, bag):
        assert len(slots) <= count
        for s in range(count):
            i, q = slots[s] if s < len(slots) else (0, 0)
            struct.pack_into('<HH', sb1, off + 4 * s, i, q ^ key)
    sb1[BAG_EXTRA:SECRET_BASES_END] = bytes(SECRET_BASES_END - BAG_EXTRA)      # format 25 left this zeroed
    struct.pack_into('<H', sb1, SAVE_FORMAT, 26)
    return with_saveblock1(sav, sb1)


def continue_game(path):
    e = Emu(save=path)
    e.time(K.UNIX)
    seen = set()
    for _ in range(400):
        e.f(20)
        e.press('A', 2, 6)
        seen.add(e.cb2())
        if e.cb2() == e.sym['CB2_Overworld'] and e.sym['CB2_MainMenu'] in seen:
            e.f(160)
            break
    for _ in range(40):         # a phone call or a scene on arrival
        if not busy(e):
            break
        e.press('A', 2, 20)
    return e


def old_one(tag, sav):
    sb1 = saveblock1(sav)
    fmt = struct.unpack_from('<H', sb1, SAVE_FORMAT)[0]
    had = old_bag(sb1, key_of(sav))
    scratch = os.path.join(OUT, 'bag_pockets_old_%s.sav' % EMU)
    with open(scratch, 'wb') as g:
        g.write(sav[:0x20000])
    e = continue_game(scratch)
    what = '%s (format %d, %d kinds)' % (tag, fmt, len(had))
    s1 = e.r32('gSaveBlock1Ptr')
    check('%s continues' % what, e.cb2() == e.sym['CB2_Overworld'] and e.r16(s1 + SAVE_FORMAT) == CURRENT_FORMAT,
          (e.name(e.cb2()), e.r16(s1 + SAVE_FORMAT)))
    pk = pockets(e)
    now = {}
    for (p, i), q in totals(pk).items():
        now[i] = now.get(i, 0) + q
    check('%s: every item and count is still there' % tag, now == had, sorted(set(now.items()) ^ set(had.items()))[:6])
    wrong = [(p, i) for p, (cap, slots) in enumerate(pk) for i, q in slots if pocket_of(i) != p]
    check('%s: each item is in its own pocket' % tag, not wrong, wrong[:6])
    check('%s: the old KEY ITEMS and POKé BALLS arrays are empty' % tag,
          not any(struct.unpack_from('<H', e.r(s1 + off, 4 * n), 4 * s)[0] for off, n in OLD_ARRAYS[1:3] for s in range(n)))
    give(e, [('ITEM_ORAN_BERRY', 5), ('ITEM_BLU_APRICORN', 5), ('ITEM_REPEL', 5)])
    want = totals(pockets(e))
    check('%s: a berry, an Apricorn and a REPEL go in on top' % tag,
          sum(want.values()) == sum(had.values()) + 15, (sum(want.values()), sum(had.values())))
    check('%s: save, reset, Continue' % tag, save_reset_continue(e))
    check('%s: the bag is as saved' % tag, totals(pockets(e)) == want)
    e.w32(e.sym['gMain'] + 4, e.sym['CB2_BagMenuFromStartMenu'] | 1)
    if wait_task(e, 'Task_BagMenu_HandleInput'):
        e.f(60)
        shot(e, 'old_' + re.sub(r'\W+', '_', tag))
    e.quit()


def old():
    # a full bag of the old kind: 20 stacks in ITEMS (berries and Apricorns among them), 25 key items, 12 kinds of ball
    C = K.const
    items = [(C(n), 5 + k) for k, n in enumerate(kinds(ITEMS)[:11])] + \
            [(C('ITEM_POTION'), 99), (C('ITEM_POTION'), 40)] + \
            [(C(n), 30 + k) for k, n in enumerate(['ITEM_ORAN_BERRY', 'ITEM_SITRUS_BERRY', 'ITEM_LEPPA_BERRY', 'ITEM_CHERI_BERRY',
                                                   'ITEM_RED_APRICORN', 'ITEM_PNK_APRICORN', 'ITEM_WHT_APRICORN'])]
    keys = [(C(n), 1) for n in kinds(KEYS)[:25]]
    balls = [(C(n), 7 + k) for k, n in enumerate(kinds(BALLS)[:12])]
    tms = [(C(n), 1) for n in kinds(TMHM)[:40]]
    e = start('old')
    check('a save to rewrite', save_reset_continue(e))
    e.quit()
    made = open(os.path.join(OUT, 'bag_pockets_old_%s.sav' % EMU), 'rb').read()
    old_one('full old bag', as_format_26(made, [items, keys, balls, tms, []]))
    # an Emerald-style bag: berries still in the old BERRIES array
    old_one('berries in the old pocket', as_format_26(made, [items[:8], keys[:3], balls[:2], tms[:5],
                                                             [(C('ITEM_ORAN_BERRY'), 12), (C('ITEM_LUM_BERRY'), 2)]]))
    mine = sorted(glob.glob(os.path.join(FIXTURES, '*-%s*.sav' % EMU)), key=os.path.getmtime)
    picks = [mine[0], mine[-1]] if len(mine) > 1 else mine
    picks += sorted(glob.glob(os.path.join(HERE, 'saves', 'roamers_after_scene_%s.sav' % EMU)))
    picks += [p for p in os.environ.get('BAG_POCKETS_SAVES', '').split(':') if p]
    for p in dict.fromkeys(picks):
        old_one(os.path.basename(p), open(p, 'rb').read())


PARTS = {'new': new, 'ui': ui, 'old': old}

if __name__ == '__main__':
    for name in (sys.argv[1:] or list(PARTS)):
        PARTS[name]()
    print('FAILED: %s' % bad if bad else 'PASS')
    sys.exit(1 if bad else 0)
