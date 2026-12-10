# savetool.py: save-compatibility fixtures.
#
# A fixture is a real save file made by an older release plus a JSON record of
# what was in it. `check` loads every fixture into the current build, presses
# CONTINUE and compares the game it gets back with the record, so an update that
# would make players lose their save fails CI instead.
#
#   # make a fixture from a build of an older release (ROM_DIR = that checkout)
#   ROM_DIR=/path/to/old/checkout python3 porting/save_compat/savetool.py make NAME [run] [wade] [at=X,Y]
#
#   # load every fixture into this checkout's build
#   python3 porting/save_compat/savetool.py check [NAME...]
#
# Both run on mGBA by default; EMU_HOST=hr VBAM_CORE=.deps/vbam/vbam_libretro.so
# runs them on VBA-M (Delta's core). Fixtures live in porting/save_compat/fixtures.
import os, re, sys, glob, json, struct, shutil, subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'playtest'))
from emu import Emu, OUT, ROMDIR, run_script, decode, decode_mon  # noqa: E402

FIXTURES = os.path.join(HERE, 'fixtures')
FLASH_SIZE = 0x20000
SECTOR_SIGNATURE = 0x08012025

# SaveBlock offsets that must never move (include/global.h).
SB1_POS, SB1_LOCATION, SB1_PARTY_COUNT, SB1_PARTY, SB1_MONEY = 0x00, 0x04, 0x234, 0x238, 0x490
SB1_FLAGS, SB1_VARS = 0x1270, 0x139C
SB1_CRYSTAL_FLAGS, SB1_CRYSTAL_VARS = 0x3598, 0x3648
SB1_SAVE_FORMAT = 0x3D5A
SB2_NAME, SB2_GENDER, SB2_TID, SB2_PLAYTIME, SB2_OPTIONS, SB2_KEY = 0x00, 0x08, 0x0A, 0x0E, 0x13, 0xAC
NUM_FLAG_BYTES, VARS_COUNT = 300, 256
CRYSTAL_FLAG_BYTES, CRYSTAL_VARS_COUNT = 0xB0, 0x68

# Flag bytes / vars that legitimately change between saving and continuing
# (temporary flags and vars are cleared on every map load, daily flags reset).
TEMP_FLAG_BYTES = set(range(0, 4))   # FLAG_TEMP_* 0x00-0x1F
TEMP_VARS = range(0, 0x10)           # VAR_TEMP_0-F
# What a new day changes (UpdatePerDay): the daily flags, FLAG_SYS_SHOAL_ITEM,
# VAR_DAYS, VAR_MIRAGE_RND_L/H, the Frontier maniac and gambler, the phone gifts
NEW_DAY_FLAGS = set(range(0x900, 0x960)) | {0x8BF}
NEW_DAY_VARS = {v - 0x4000 for v in (0x4040, 0x4024, 0x4025, 0x402F, 0x4030, 0x40BB)}


def fail(msg, e=None, shot='fail'):
    if e:
        e.shot(os.path.join(OUT, 'savecompat_%s.png' % shot))
        e.quit()
    print('FAIL:', msg)
    sys.exit(1)


def to_overworld(e, label, max_steps=400):
    """Press through the title and the main menu (A picks its first entry, which
    is CONTINUE when a save loads) until the overworld runs."""
    rev = {}
    for k, v in e.sym.items():
        rev.setdefault(v, k)
    seen, last = [], None
    for i in range(max_steps):
        e.f(20)
        c = e.cb2()
        if c != last:
            seen.append(rev.get(c, hex(c)))
            last = c
        if c == e.sym['CB2_Overworld']:
            e.f(120)
            return seen
        e.press('A' if i % 5 else 'START')
    fail('%s: never reached the overworld (callbacks: %s)' % (label, ', '.join(seen)), e, label)


def wait_idle(e, maxf=900):
    for _ in range(maxf // 4):
        if not e.r8(e.sym['sScriptContext2Enabled']) and e.cb2() == e.sym['CB2_Overworld']:
            return True
        e.f(4)
    return False


def script(e, body):
    run_script(e, body + '\n\treleaseall\n\tend\n')
    e.f(8)
    wait_idle(e)


def save_ok(path):
    if not os.path.exists(path) or os.path.getsize(path) < FLASH_SIZE:
        return False
    d = open(path, 'rb').read()
    return any(struct.unpack_from('<I', d, s * 0x1000 + 0xFF8)[0] == SECTOR_SIGNATURE for s in range(28))


def read_state(e):
    sb1 = e.r32(e.sym['gSaveBlock1Ptr'])
    sb2 = e.r32(e.sym['gSaveBlock2Ptr'])
    key = e.r32(sb2 + SB2_KEY)
    x, y = struct.unpack('<hh', e.r(sb1 + SB1_POS, 4))
    group, num = struct.unpack('<bb', e.r(sb1 + SB1_LOCATION, 2))
    party = []
    for i in range(min(e.r8(sb1 + SB1_PARTY_COUNT), 6)):
        m = decode_mon(e.r(sb1 + SB1_PARTY + 100 * i, 100))
        if m:
            party.append(dict(species=m['species'], level=m['level'], pid=m['pid'],
                              moves=list(m['moves']), item=m['item'], iv=m['iv']))
    bag = {}
    pockets = e.sym['gBagPockets']
    for p in range(5):
        ptr, cap = struct.unpack('<IB', e.r(pockets + 8 * p, 5))
        raw = e.r(ptr, 4 * cap)
        for s in range(cap):
            item, qty = struct.unpack_from('<HH', raw, 4 * s)
            if item:
                bag[str(item)] = bag.get(str(item), 0) + (qty ^ (key & 0xFFFF))
    hours, minutes = struct.unpack('<HB', e.r(sb2 + SB2_PLAYTIME, 3))
    return dict(
        name=decode(e.r(sb2 + SB2_NAME, 8)),
        gender=e.r8(sb2 + SB2_GENDER),
        trainer_id=e.r32(sb2 + SB2_TID),
        play_time=[hours, minutes],
        options=e.r(sb2 + SB2_OPTIONS, 3).hex(),
        map=[group, num],
        pos=[x, y],
        money=e.r32(sb1 + SB1_MONEY) ^ key,
        party=party,
        bag=bag,
        flags=e.r(sb1 + SB1_FLAGS, NUM_FLAG_BYTES).hex(),
        vars=e.r(sb1 + SB1_VARS, 2 * VARS_COUNT).hex(),
        crystal_flags=e.r(sb1 + SB1_CRYSTAL_FLAGS, CRYSTAL_FLAG_BYTES).hex(),
        crystal_vars=e.r(sb1 + SB1_CRYSTAL_VARS, 2 * CRYSTAL_VARS_COUNT).hex(),
    )


def view_window(e):
    """Metatile ids of the 15x14 block around the player, as drawn now."""
    sb1 = e.r32(e.sym['gSaveBlock1Ptr'])
    x, y = struct.unpack('<hh', e.r(sb1 + SB1_POS, 4))
    width = struct.unpack('<i', e.r(e.sym['gBackupMapLayout'], 4))[0]
    data = e.sym['gBackupMapData']
    rows = []
    for i in range(y, y + 14):
        row = e.r(data + 2 * (width * i + x), 30)
        rows.append([v & 0x3FF for v in struct.unpack('<15H', row)])
    return rows


def fresh_view(e, state):
    """Warp to where the player stands so the map is drawn from the build's own
    layout, and return the same block."""
    group, num = state['map']
    x, y = state['pos']
    run_script(e, '\twarp (%d | (%d << 8)), 255, %d, %d\n\twaitstate\n\tend\n' % (num, group, x, y))
    for i in range(60):
        e.f(10)
        if i > 5 and e.cb2() == e.sym['CB2_Overworld'] and not e.r8(e.sym['sScriptContext2Enabled']):
            break
    e.f(30)
    return view_window(e)


def git_rev(path):
    r = subprocess.run(['git', '-C', path, 'rev-parse', '--short=8', 'HEAD'], capture_output=True, text=True)
    return r.stdout.strip() or 'unknown'


def phone_contact_id(name):
    """PHONE_CONTACT_* id: the enum in include/phone_contact.h counts on from
    PHONE_CONTACT_NON_TRAINERS_COUNT (include/constants/phone_contact.h)."""
    import re
    base = int(re.search(r'#define\s+PHONE_CONTACT_NON_TRAINERS_COUNT\s+(\d+)',
                         open(os.path.join(ROMDIR, 'include', 'constants', 'phone_contact.h')).read()).group(1))
    src = open(os.path.join(ROMDIR, 'include', 'phone_contact.h')).read()
    body = src[src.index('PHONE_CONTACT_ANDRES = PHONE_CONTACT_NON_TRAINERS_COUNT'):]
    body = re.sub(r'//[^\n]*', '', body[:body.index('}')])
    names = re.findall(r'(PHONE_CONTACT_\w+)\s*(?:=\s*\w+\s*)?,', body)
    return base + names.index(name)


def make(name, options=()):
    """New game on the ROM in ROM_DIR, give it a lived-in state, save through the
    game's own save menu and write fixtures/NAME.sav + NAME.json.

    Options set up states a migration has to handle:
      run   the start menu RUN toggle is on (flag 0x21 before format 1)
      wade  Wade is registered in the phone (also flag 0x21 before format 1)
      at=X,Y  stand at X,Y in Cherrygrove (map coordinates) instead
      center=X,Y  stand at X,Y in Cherrygrove's Pokémon Center instead (a room
              whose floor plan an update replaced, see rebuilt_rooms)
      upstairs=X,Y  stand at X,Y on the Pokémon Centers' floor upstairs
              instead, having come up from Cherrygrove's
      map=MAP_X  with at=X,Y: stand at X,Y in that map instead
      var=VAR_X:N  set a variable first (a room's scene already played, say)"""
    os.makedirs(FIXTURES, exist_ok=True)
    sav = os.path.join(OUT, 'fixture_%s.sav' % name)
    if os.path.exists(sav):
        os.remove(sav)
    e = Emu(save=sav)
    to_overworld(e, 'new_game')
    # Party, items, money, badges, a few story flags, and a different map.
    script(e, '\n'.join([
        '\tgivemon SPECIES_CYNDAQUIL, 24, ITEM_NONE',
        '\tgivemon SPECIES_PIDGEY, 12, ITEM_ORAN_BERRY',
        '\tgivemon SPECIES_TOTODILE, 31, ITEM_NONE',
        '\tadditem ITEM_POTION, 7',
        '\tadditem ITEM_POKE_BALL, 11',
        '\tadditem ITEM_ANTIDOTE, 3',
        '\taddmoney 23456, 0',
        '\tsetflag FLAG_SYS_POKEMON_GET',
        '\tsetflag FLAG_SYS_POKEDEX_GET',
        '\tsetflag FLAG_BADGE01_GET',
        '\tsetflag FLAG_BADGE02_GET',
    ]))
    if 'run' in options:
        script(e, '\tsetflag 0x21')
    if 'wade' in options:
        # What registering Wade writes: the phone list format, its first slot
        # (contact id + 1) and Wade's registration flag.
        script(e, '\n'.join([
            '\tsetvar 0x40FF, 0x5048',
            '\tsetvar 0x40DC, 0xA500',
            '\tsetvar 0x40F7, %d' % (phone_contact_id('PHONE_CONTACT_WADE') + 1),
            '\tsetflag 0x21',
        ]))
    at = [o for o in options if o.startswith('at=')]
    center = [o for o in options if o.startswith('center=')]
    wx, wy = map(int, at[0][3:].split(',')) if at else (17, 7)
    where = ([o[4:] for o in options if o.startswith('map=')] or ['MAP_CHERRYGROVE_CITY'])[0]
    upstairs = [o for o in options if o.startswith('upstairs=')]
    if center:
        at = center
        wx, wy = map(int, center[0][7:].split(','))
        where = 'MAP_CHERRYGROVE_CITY_POKEMON_CENTER_1F'
    if upstairs:
        at = upstairs
        wx, wy = map(int, upstairs[0][9:].split(','))
        where = 'MAP_POKECENTER_2F'
        # the stairs down lead back by the dynamic warp, set on the way up (warp 2 of the Center)
        script(e, '\tsetdynamicwarp MAP_CHERRYGROVE_CITY_POKEMON_CENTER_1F, 2, 0, 7')
    for o in options:
        if o.startswith('var='):       # a scene of the room already over, say
            script(e, '\tsetvar %s, %s' % tuple(o[4:].split(':')))
    run_script(e, '\twarp %s, 255, %d, %d\n\twaitstate\n\tend\n' % (where, wx, wy))
    for i in range(60):
        e.f(10)
        if i > 5 and e.cb2() == e.sym['CB2_Overworld'] and not e.r8(e.sym['sScriptContext2Enabled']):
            break
    e.f(60)
    if not at:
        for k in ('DOWN', 'DOWN', 'LEFT'):
            e.press(k, hold=16, after=30)
    # Save through the game's save dialog, as a player would.
    run_script(e, '\tspecial SaveGame\n\twaitstate\n\treleaseall\n\tend')
    for _ in range(12):
        e.press('A', after=60)
    e.f(120)
    state = read_state(e)
    save_format = e.r16(e.r32(e.sym['gSaveBlock1Ptr']) + SB1_SAVE_FORMAT)
    e.shot(os.path.join(OUT, 'savecompat_make_%s.png' % name))
    e.quit()
    if not save_ok(sav):
        fail('no valid save data was written')
    # (map 1.1 is the player's room, where a new game starts)
    if (state['map'] == [1, 1] and where != 'MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_2F') or len(state['party']) < 3:
        fail('fixture setup did not take: %s' % state)
    shutil.copy(sav, os.path.join(FIXTURES, name + '.sav'))
    meta = dict(name=name, made_from=git_rev(ROMDIR), emulator=os.environ.get('EMU_HOST', 'h'),
                options=sorted(options), save_format=save_format, state=state)
    json.dump(meta, open(os.path.join(FIXTURES, name + '.json'), 'w'), indent=1, sort_keys=True)
    print('wrote', name, 'from', meta['made_from'], 'at', state['map'], state['pos'])


def current_format():
    import re
    m = re.search(r'#define\s+SAVE_FORMAT_VERSION\s+(\d+)', open(os.path.join(ROMDIR, 'include', 'game_build.h')).read())
    return int(m.group(1))


def migrated_ids():
    """Flags / vars whose saved value a save migration may change on purpose
    (MigrateSaveData in src/game_build.c), from migrated.txt."""
    flags, vars_ = set(), set()
    path = os.path.join(HERE, 'migrated.txt')
    if os.path.exists(path):
        for line in open(path):
            line = line.split('#')[0].strip()
            if not line:
                continue
            kind, val = line.split()
            v = int(val, 0)
            if kind == 'flag':
                flags.add(v)
            elif kind == 'var':
                vars_.add(v - 0x4000)
    return flags, vars_


def flag(hexbytes, n):
    return (bytes.fromhex(hexbytes)[n // 8] >> (n % 8)) & 1


def var(hexwords, n, base=0x4000):
    return struct.unpack_from('<H', bytes.fromhex(hexwords), 2 * (n - base))[0]


def diff_flags(label, old, new, skip_bytes, skip_bits):
    old, new = bytes.fromhex(old), bytes.fromhex(new)
    bad = []
    for i in range(len(old)):
        if i in skip_bytes:
            continue
        mask = 0xFF
        for b in skip_bits:
            if b // 8 == i:
                mask &= ~(1 << (b % 8))
        if (old[i] ^ new[i]) & mask:
            bad.append('%s[%#x]: %02x -> %02x' % (label, i, old[i], new[i]))
    return bad


def expected_migrations(state, fmt):
    """What MigrateSaveData has to make of the migrated flags, worked out
    independently from the old save's own data. {flag: 0/1}."""
    want = {}
    if fmt < 1:
        f, v, cf, cv = state['flags'], state['vars'], state['crystal_flags'], state['crystal_vars']
        listed = set()
        if var(v, 0x40FF) == 0x5048:
            for w in (0x40F7, 0x40F8, 0x40F9, 0x40FA, 0x40FC):
                word = var(v, w)
                for b in (word & 0xFF, word >> 8):
                    if b:
                        listed.add(b - 1)
        joey, wade, ralph = (phone_contact_id('PHONE_CONTACT_' + n) in listed for n in ('JOEY', 'WADE', 'RALPH'))
        beat_e4 = flag(cf, 0x032)
        got_ticket = flag(cf, 0x019)
        deco_vars = [var(cv, 0x5000 + 0x68 - k, 0x5000) for k in range(3, 11)]
        want[0x20], want[0x21], want[0x22] = int(joey), int(wade), int(ralph)
        want[0x39] = int(bool(flag(f, 0x20) and beat_e4 and not got_ticket))
        want[0x3A] = int(bool(flag(f, 0x21) and not wade))
        want[0x3B] = int(bool((flag(f, 0x22) and not ralph) or any(deco_vars)))
    return want


def rebuilt_rooms(fmt, pos=(0, 0)):
    """{(map group, map num): (x, y)} for a save of format fmt: maps whose
    floor plan a later format replaced, and where a save made inside one
    continues (MigrateSaveData re-enters them by a warp)."""
    rooms = {}
    if fmt < 2:     # format 2: the Celadon Mansion on FireRed's floor plans
        rooms.update({(35, 63): (12, 18), (35, 62): (12, 2), (35, 61): (11, 2),
                      (35, 60): (10, 2), (35, 59): (4, 7)})
    if fmt < 3:
        # format 3: the Pokémon Centers on FireRed's floor plans continue at their
        # warp 0 (the entrance mat; upstairs, the top of the escalator)
        repo = os.path.join(HERE, '..', '..')
        lays = json.load(open(os.path.join(repo, 'data/layouts/layouts.json')))['layouts']
        ids = {l['id'] for l in lays if l and l.get('secondary_tileset') in
               ('gTileset_FrlgPokemonCenter', 'gTileset_FrlgPokemonCenter2F')}
        groups = open(os.path.join(repo, 'include/constants/map_groups.h')).read()
        for d in sorted(os.listdir(os.path.join(repo, 'data/maps'))):
            f = os.path.join(repo, 'data/maps', d, 'map.json')
            if not os.path.exists(f):
                continue
            m = json.load(open(f))
            if m.get('layout') in ids:
                num, group = re.search(r'#define %s\s+\((\d+) \| \((\d+) << 8\)\)' % m['id'], groups).groups()
                w = m['warp_events'][0]
                rooms[(int(group), int(num))] = (w['x'], w['y'])
    if fmt < 4:
        # format 4: the Marts on FireRed's floor plan continue at their warp 1
        # (the mat's middle square)
        rooms.update(maps_on(('gTileset_FrlgMart',), 1))
    if fmt < 5:
        # format 5: the Dept Stores' floors and elevators continue at their warp 0
        rooms.update(maps_on(('gTileset_FrlgDeptStore', 'gTileset_FrlgDeptRoof', 'gTileset_FrlgDeptElevator'), 0))
    if fmt < 6:
        # format 6: the route gates on FireRed's floor plans continue on the mat
        # of the side of Crystal's room the save stood on (MigrateFromFormat5)
        rooms.update(gates(pos))
    if fmt < 7:
        # format 7: Kanto's gyms and the Fighting Dojo continue at their warp 0
        rooms.update(maps_on(tuple('gTileset_FrlgGym' + g for g in
                                   ('Pewter', 'Cerulean', 'Vermilion', 'Celadon', 'Fuchsia', 'Saffron', 'Viridian')), 0))
    if fmt < 8:
        # format 8: the League's rooms continue in front of their shut entry
        # and the two labs just inside their door
        # (MigrateFromFormat7's table)
        repo = os.path.join(HERE, '..', '..')
        src = open(os.path.join(repo, 'src/game_build.c')).read()
        groups = open(os.path.join(repo, 'include/constants/map_groups.h')).read()
        table = src[src.index('sRebuiltRooms[] = {'):]
        for mid, x, y in re.findall(r'\{(MAP_\w+), (\d+), (\d+)\},', table[:table.index('};')]):
            num, group = re.search(r'#define %s\s+\((\d+) \| \((\d+) << 8\)\)' % mid, groups).groups()
            rooms[(int(group), int(num))] = (int(x), int(y))
    if fmt < 9:
        # format 9: the Game Corners, the prize room, the cafés, the Bike Shop
        # and the Safari Zone's office continue at their warp 0
        rooms.update(maps_on(tuple('gTileset_Frlg' + t for t in
                                   ('GameCorner', 'PrizeRoom', 'Restaurant', 'BikeShop', 'SafariOffice')), 0))
    if fmt < 10:
        # format 10: the Battle Tower's lobby continues in front of the receptionist
        for room in maps_on(('gTileset_EmeraldBattleTower',), 0):
            rooms[room] = (6, 6)
    if fmt < 11:
        # format 11: seven work rooms continue just inside their way in
        # (MigrateFromFormat10's table); the Underground Path beside the
        # stairs of the half the save was made in
        repo = os.path.join(HERE, '..', '..')
        src = open(os.path.join(repo, 'src/game_build.c')).read()
        groups = open(os.path.join(repo, 'include/constants/map_groups.h')).read()

        def room(mid):
            num, group = re.search(r'#define %s\s+\((\d+) \| \((\d+) << 8\)\)' % mid, groups).groups()
            return int(group), int(num)
        table = src[src.index('sFacilityRooms[] = {'):]
        for mid, x, y in re.findall(r'\{(MAP_\w+), (\d+), (\d+)\},', table[:table.index('};')]):
            rooms[room(mid)] = (int(x), int(y))
        rooms[room('MAP_UNDERGROUND_PATH')] = (3, 3) if pos[1] < 14 else (4, 25)
    if fmt < 12:
        # format 12: nine old Johto rooms continue on their door mat
        # (MigrateFromFormat11's table)
        repo = os.path.join(HERE, '..', '..')
        src = open(os.path.join(repo, 'src/game_build.c')).read()
        groups = open(os.path.join(repo, 'include/constants/map_groups.h')).read()
        table = src[src.index('sJohtoHouses[] = {'):]
        for mid, x, y in re.findall(r'\{(MAP_\w+), (\d+), (\d+)\},', table[:table.index('};')]):
            num, group = re.search(r'#define %s\s+\((\d+) \| \((\d+) << 8\)\)' % mid, groups).groups()
            rooms[(int(group), int(num))] = (int(x), int(y))
    if fmt < 13:
        # format 13: the Tin Tower entrance, the Wise Trio's room and the
        # Dragon Shrine continue just inside their way in (MigrateFromFormat12's table)
        repo = os.path.join(HERE, '..', '..')
        src = open(os.path.join(repo, 'src/game_build.c')).read()
        groups = open(os.path.join(repo, 'include/constants/map_groups.h')).read()
        table = src[src.index('sArenaRooms[] = {'):]
        for mid, x, y in re.findall(r'\{(MAP_\w+), (\d+), (\d+)\},', table[:table.index('};')]):
            num, group = re.search(r'#define %s\s+\((\d+) \| \((\d+) << 8\)\)' % mid, groups).groups()
            rooms[(int(group), int(num))] = (int(x), int(y))
    if fmt < 14:
        # format 14: the player's house continues at its warp 0 (downstairs the
        # door mat, in the bedroom the top of the stairs)
        rooms.update(maps_on(('gTileset_FrlgPlayersHouse', 'gTileset_FrlgPlayersRoom'), 0))
    if fmt < 15:
        # format 15: the Fast Ship and the Magnet Train stations continue in
        # the part of the room the save stood in (MigrateFromFormat14's table)
        rooms.update(ship(pos))
    if fmt < 16:
        # format 16: the Radio Towers continue on the same square one row down
        rooms.update(radio(pos))
    if fmt < 17:
        # format 17: Johto's gyms continue at their warp 0 (MigrateFromFormat16's table)
        repo = os.path.join(HERE, '..', '..')
        src = open(os.path.join(repo, 'src/game_build.c')).read()
        groups = open(os.path.join(repo, 'include/constants/map_groups.h')).read()
        table = src[src.index('sJohtoGyms[] = {'):]
        for mid in re.findall(r'MAP_\w+', table[:table.index('};')]):
            num, group = re.search(r'#define %s\s+\((\d+) \| \((\d+) << 8\)\)' % mid, groups).groups()
            m = next(json.load(open(f)) for f in glob.glob(os.path.join(repo, 'data/maps/*/map.json'))
                     if json.load(open(f))['id'] == mid)
            rooms[(int(group), int(num))] = (m['warp_events'][0]['x'], m['warp_events'][0]['y'])
    if fmt < 18:
        # format 18: the National Park's two gates continue on their mat to
        # the route (MigrateFromFormat17's table)
        repo = os.path.join(HERE, '..', '..')
        src = open(os.path.join(repo, 'src/game_build.c')).read()
        groups = open(os.path.join(repo, 'include/constants/map_groups.h')).read()
        table = src[src.index('sParkGates[] = {'):]
        for mid, x, y in re.findall(r'\{(MAP_\w+), (\d+), (\d+)\},', table[:table.index('};')]):
            num, group = re.search(r'#define %s\s+\((\d+) \| \((\d+) << 8\)\)' % mid, groups).groups()
            rooms[(int(group), int(num))] = (int(x), int(y))
    if fmt < 19:
        # format 19: Sprout Tower's floors continue beside the way down
        # (MigrateFromFormat18's table)
        repo = os.path.join(HERE, '..', '..')
        src = open(os.path.join(repo, 'src/game_build.c')).read()
        groups = open(os.path.join(repo, 'include/constants/map_groups.h')).read()
        table = src[src.index('sSproutTower[] = {'):]
        for mid, x, y in re.findall(r'\{(MAP_\w+), (\d+), (\d+)\},', table[:table.index('};')]):
            num, group = re.search(r'#define %s\s+\((\d+) \| \((\d+) << 8\)\)' % mid, groups).groups()
            rooms[(int(group), int(num))] = (int(x), int(y))
    if fmt < 20:
        # format 20: the Seafoam Gym, the port passages and the PokéCom Center's
        # admin room (MigrateFromFormat19)
        rooms.update(small_rooms(pos))
    return rooms


def small_rooms(pos):
    """{(map group, map num): (x, y)}: where a save made at pos in the Seafoam
    Gym, a port passage or the PokéCom Center's admin room continues
    (MigrateFromFormat19)."""
    repo = os.path.join(HERE, '..', '..')
    groups = open(os.path.join(repo, 'include/constants/map_groups.h')).read()

    def room(mid):
        num, group = re.search(r'#define %s\s+\((\d+) \| \((\d+) << 8\)\)' % mid, groups).groups()
        return int(group), int(num)
    x, y = pos
    passage = (22, 2) if x >= 12 else (3, 3) if y < 9 else (4, 15)
    return {room('MAP_SEAFOAM_GYM'): (x + 1, y + 1),
            room('MAP_OLIVINE_PORT_PASSAGE'): passage, room('MAP_VERMILION_PORT_PASSAGE'): passage,
            room('MAP_GOLDENROD_CITY_POKECOM_CENTER_ADMIN_ROOM'): (7, 8)}


def radio(pos):
    """{(map group, map num): (x, y)}: where a save made at pos in Crystal's
    Radio Tower floors continues (MigrateFromFormat15: one row down, and one
    step aside where something solid stands now)."""
    repo = os.path.join(HERE, '..', '..')
    groups = open(os.path.join(repo, 'include/constants/map_groups.h')).read()
    rooms = {}
    for mid in ['MAP_RADIO_TOWER_%dF' % n for n in range(1, 6)] + ['MAP_LAV_RADIO_TOWER_1F']:
        x, y = pos[0], pos[1] + 1
        if mid.endswith('TOWER_1F') and 4 <= x <= (9 if 'LAV' in mid else 13) and y >= 5:
            y = 4
        if mid == 'MAP_RADIO_TOWER_1F' and x <= 1 and y == 2:
            x = 2
        if mid in ('MAP_RADIO_TOWER_2F', 'MAP_RADIO_TOWER_4F') and x == 13 and y in (4, 5):
            x = 12
        if mid == 'MAP_RADIO_TOWER_3F' and x == 14 and 4 <= y <= 6:
            x = 13
        num, group = re.search(r'#define %s\s+\((\d+) \| \((\d+) << 8\)\)' % mid, groups).groups()
        rooms[(int(group), int(num))] = (x, y)
    return rooms


def ship(pos):
    """{(map group, map num): (x, y)}: where a save made at pos in Crystal's
    Fast Ship rooms and stations continues, from MigrateFromFormat14's table
    (the first row of a map whose corner pos is at or beyond)."""
    repo = os.path.join(HERE, '..', '..')
    src = open(os.path.join(repo, 'src/game_build.c')).read()
    groups = open(os.path.join(repo, 'include/constants/map_groups.h')).read()
    table = src[src.index('sRebuiltShip[] = {'):]
    rooms = {}
    for mid, x0, y0, x, y in re.findall(r'\{(MAP_\w+), (\d+), (\d+), (\d+), (\d+)\},', table[:table.index('};')]):
        num, group = re.search(r'#define %s\s+\((\d+) \| \((\d+) << 8\)\)' % mid, groups).groups()
        key = (int(group), int(num))
        if key not in rooms and pos[0] >= int(x0) and pos[1] >= int(y0):
            rooms[key] = (int(x), int(y))
    assert len(rooms) == 7
    return rooms


def gates(pos):
    """{(map group, map num): (x, y)}: where a save made at pos in Crystal's
    room of each rebuilt gate continues, from MigrateFromFormat5's table."""
    repo = os.path.join(HERE, '..', '..')
    src = open(os.path.join(repo, 'src/game_build.c')).read()
    groups = open(os.path.join(repo, 'include/constants/map_groups.h')).read()
    by_id = {}
    for d in sorted(os.listdir(os.path.join(repo, 'data/maps'))):
        f = os.path.join(repo, 'data/maps', d, 'map.json')
        if os.path.exists(f):
            m = json.load(open(f))
            by_id[m['id']] = m
    x, y = pos
    rooms = {}
    for mid, kind, low, high in re.findall(r'\{(MAP_\w+), (GATE_\w+), (\d+), (\d+)\},', src):
        if kind == 'GATE_EAST_WEST':
            warp = low if x < 5 else high
        elif kind == 'GATE_NORTH_SOUTH':
            warp = low if y < 4 else high
        elif kind == 'GATE_VICTORY_ROAD':
            warp = 6 if x <= 6 else 0 if x >= 13 else 4 if y <= 10 else 2
        else:
            warp = low
        num, group = re.search(r'#define %s\s+\((\d+) \| \((\d+) << 8\)\)' % mid, groups).groups()
        w = by_id[mid]['warp_events'][int(warp)]
        # a door in the back wall (row 1) lets the player out onto the square below it
        rooms[(int(group), int(num))] = (w['x'], w['y'] + (w['y'] == 1))
    assert len(rooms) == 25
    return rooms


def maps_on(tilesets, warp):
    """{(map group, map num): [x, y] of the map's warp `warp`} for every map
    drawn with one of these secondary tilesets."""
    repo = os.path.join(HERE, '..', '..')
    lays = json.load(open(os.path.join(repo, 'data/layouts/layouts.json')))['layouts']
    ids = {l['id'] for l in lays if l and l.get('secondary_tileset') in tilesets}
    groups = open(os.path.join(repo, 'include/constants/map_groups.h')).read()
    rooms = {}
    for d in sorted(os.listdir(os.path.join(repo, 'data/maps'))):
        f = os.path.join(repo, 'data/maps', d, 'map.json')
        if not os.path.exists(f):
            continue
        m = json.load(open(f))
        if m.get('layout') in ids:
            num, group = re.search(r'#define %s\s+\((\d+) \| \((\d+) << 8\)\)' % m['id'], groups).groups()
            w = m['warp_events'][warp]
            rooms[(int(group), int(num))] = (w['x'], w['y'])
    return rooms


def diff_bytes(label, old, new, unit, skip):
    old, new = bytes.fromhex(old), bytes.fromhex(new)
    bad = []
    for i in range(0, len(old), unit):
        if i // unit in skip:
            continue
        if old[i:i + unit] != new[i:i + unit]:
            bad.append('%s[%#x]: %s -> %s' % (label, i // unit, old[i:i + unit].hex(), new[i:i + unit].hex()))
    return bad


# The National Park gates set these on walking in from the day of the week
# (the Bug-Catching Contest runs on Tuesday, Thursday and Saturday), and a
# save made in a gate runs that again on CONTINUE. Which day the check runs on
# is not a migration.
WEEKDAY_CRYSTAL_FLAGS = ('FLAG_ROUTE_35_NATIONAL_PARK_GATE_YOUNGSTER',
                         'FLAG_ROUTE_35_NATIONAL_PARK_GATE_OFFICER_CONTEST_DAY',
                         'FLAG_ROUTE_35_NATIONAL_PARK_GATE_OFFICER_NOT_CONTEST_DAY',
                         'FLAG_ROUTE_36_NATIONAL_PARK_GATE_OFFICER_CONTEST_DAY',
                         'FLAG_ROUTE_36_NATIONAL_PARK_GATE_OFFICER_NOT_CONTEST_DAY')


def weekday_flags_as_saved(want_hex, got_hex):
    """got's crystal flags with the weekday flags put back as the fixture has them."""
    src = open(os.path.join(ROMDIR, 'include/constants/crystal_flags.h')).read()
    want, got = bytes.fromhex(want_hex), bytearray.fromhex(got_hex)
    for name in WEEKDAY_CRYSTAL_FLAGS:
        n = int(re.search(r'#define %s\s+\(CRYSTAL_FLAGS_START \+ (0x[0-9A-Fa-f]+)\)' % name, src).group(1), 16)
        bit = 1 << (n & 7)
        if n >> 3 < len(got) and n >> 3 < len(want):
            got[n >> 3] = (got[n >> 3] & ~bit) | (want[n >> 3] & bit)
    return got.hex()


def check_one(path):
    meta = json.load(open(path))
    name, want = meta['name'], meta['state']
    sav = os.path.join(OUT, 'check_%s.sav' % name)
    shutil.copy(os.path.join(FIXTURES, name + '.sav'), sav)
    e = Emu(save=sav)
    seen = to_overworld(e, 'continue_' + name)
    if 'CB2_NewGame' in seen or any('NewGame' in s for s in seen):
        fail('%s: the main menu started a new game instead of continuing (%s)' % (name, ', '.join(seen)), e, name)
    got = read_state(e)
    fmt = e.r16(e.r32(e.sym['gSaveBlock1Ptr']) + SB1_SAVE_FORMAT)
    e.shot(os.path.join(OUT, 'savecompat_%s.png' % name))
    # The map around the player must be the map as this build draws it, not
    # metatile ids an older build saved in the map view.
    loaded_view = view_window(e)
    drawn_view = fresh_view(e, got)
    e.quit()

    errors = []
    wrong = sum(a != b for r1, r2 in zip(loaded_view, drawn_view) for a, b in zip(r1, r2))
    if wrong:
        errors.append('map around the player is garbled: %d of 210 metatiles differ from the map as built' % wrong)
    want_fmt = current_format()
    if fmt != want_fmt:
        errors.append('save format after CONTINUE is %s, expected %s' % (fmt, want_fmt))
    old_fmt = meta.get('save_format', 0)
    moved = rebuilt_rooms(old_fmt, want['pos']).get(tuple(want['map']))
    for k in ('name', 'gender', 'trainer_id', 'map', 'pos', 'money', 'party', 'bag'):
        if k == 'pos' and moved:
            if tuple(got['pos']) != moved:
                errors.append('pos: a save in a rebuilt room should re-enter at %r, loaded %r' % (moved, got['pos']))
            continue
        if got[k] != want[k]:
            errors.append('%s: saved %r, loaded %r' % (k, want[k], got[k]))
    if got['play_time'] < want['play_time']:
        errors.append('play time went back: %r -> %r' % (want['play_time'], got['play_time']))
    mflags, mvars = migrated_ids()
    # A day that has passed on the clock since the fixture was made is not a
    # migration: the game's own new-day step (UpdatePerDay in src/clock.c)
    # resets the daily flags and rerolls a few vars. It does not run inside a
    # Pokémon Center, so only some fixtures show it.
    days = lambda st: bytes.fromhex(st['vars'])[0x40 * 2:0x40 * 2 + 2]
    if days(got) != days(want):
        mflags = set(mflags) | NEW_DAY_FLAGS
        mvars = set(mvars) | NEW_DAY_VARS
    errors += diff_flags('flag byte', want['flags'], got['flags'], set(TEMP_FLAG_BYTES), mflags)
    migrated = expected_migrations(want, old_fmt)
    for n, v in sorted(migrated.items()):
        if flag(got['flags'], n) != v:
            errors.append('flag %#x after migration: expected %d, got %d' % (n, v, flag(got['flags'], n)))
    errors += diff_bytes('var', want['vars'], got['vars'], 2, set(TEMP_VARS) | mvars)
    errors += diff_bytes('crystal flag byte', want['crystal_flags'], weekday_flags_as_saved(want['crystal_flags'], got['crystal_flags']), 1, set())
    errors += diff_bytes('crystal var', want['crystal_vars'], got['crystal_vars'], 2, set())
    if errors:
        print('FAIL: %s (made by %s):' % (name, meta['made_from']))
        for err in errors:
            print('   ', err)
        return False
    print('ok: %s (made by %s) continues at map %s pos %s, %d party, %d item kinds, save format %s%s'
          % (name, meta['made_from'], got['map'], got['pos'], len(got['party']), len(got['bag']), fmt,
             ''.join(' %#x:%d->%d' % (n, flag(want['flags'], n), v) for n, v in sorted(migrated.items()))))
    return True


def check(only=()):
    names = sorted(f for f in os.listdir(FIXTURES) if f.endswith('.json')
                   and (not only or f[:-5] in only))
    if not names:
        fail('no fixtures in %s' % FIXTURES)
    results = [check_one(os.path.join(FIXTURES, n)) for n in names]
    if not all(results):
        sys.exit(1)
    print('PASS: %d old saves continue on this build' % len(results))


if __name__ == '__main__':
    if len(sys.argv) >= 3 and sys.argv[1] == 'make':
        make(sys.argv[2], sys.argv[3:])
    elif len(sys.argv) >= 2 and sys.argv[1] == 'check':
        check(sys.argv[2:])
    else:
        print(__doc__ or 'usage: savetool.py make NAME | check')
        sys.exit(2)
