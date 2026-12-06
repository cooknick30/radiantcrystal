#!/usr/bin/env python3
"""Check the built ROM against pokecrystal, trainer by trainer.

    python3 porting/crystal_trainers/verify_rom.py --crystal ../pokecrystal [ROM.gba]

Reads gTrainers, every party and gCrystalTrainerClass/Info straight out of the
ROM (addresses from the .elf via arm-none-eabi-nm) and compares name, party
size, levels, species, held items, movesets, DVs and base reward with
pokecrystal's data/trainers. Exits non-zero on any mismatch.
"""
import argparse, json, os, re, struct, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import crystal_data
from convert_trainers import engine_move, engine_species, engine_item


def consts(repo, path, prefix):
    vals = {}
    for line in open(os.path.join(repo, path)):
        m = re.match(r'#define\s+(%s\w+)\s+(.+?)\s*(//.*)?$' % prefix, line)
        if m:
            vals[m.group(1)] = m.group(2)
    out = {}
    def ev(k, depth=0):
        v = vals[k]
        if re.fullmatch(r'0x[0-9a-fA-F]+|\d+', v):
            return int(v, 0)
        v = v.strip('()')
        m = re.fullmatch(r'(\w+)\s*([+-])\s*(\d+)', v)
        if m:
            return ev(m.group(1)) + (1 if m.group(2) == '+' else -1) * int(m.group(3))
        return ev(v)
    for k in vals:
        try:
            out[k] = ev(k)
        except Exception:
            pass
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--crystal', required=True)
    ap.add_argument('rom', nargs='?', default='CrystalDust_legacy.gba')
    ap.add_argument('--repo', default=os.path.normpath(os.path.join(HERE, '..', '..')))
    a = ap.parse_args()
    repo = a.repo
    rom_path = os.path.join(repo, a.rom)
    rom = open(rom_path, 'rb').read()
    elf = os.path.splitext(rom_path)[0] + '.elf'
    syms = {}
    for line in subprocess.check_output(['arm-none-eabi-nm', elf], text=True).splitlines():
        p = line.split()
        if len(p) == 3:
            syms[p[2]] = int(p[0], 16)
    off = lambda addr: addr - 0x08000000
    u8 = lambda a: rom[off(a)]
    u16 = lambda a: struct.unpack_from('<H', rom, off(a))[0]
    u32 = lambda a: struct.unpack_from('<I', rom, off(a))[0]

    species = consts(repo, 'include/constants/species.h', 'SPECIES_')
    moves = consts(repo, 'include/constants/moves.h', 'MOVE_')
    items = consts(repo, 'include/constants/items.h', 'ITEM_')
    ids = consts(repo, 'include/constants/opponents.h', 'TRAINER_')

    charmap = {}
    for line in open(os.path.join(repo, 'charmap.txt'), encoding='utf-8'):
        m = re.match(r"'(.)'\s*=\s*([0-9A-F]{2})$", line.strip())
        if m:
            charmap.setdefault(int(m.group(2), 16), m.group(1))
    def text(addr, n):
        s = ''
        for i in range(n):
            b = u8(addr + i)
            if b == 0xFF:
                break
            s += charmap.get(b, '?')
        return s

    lookup = json.load(open(os.path.join(HERE, 'trainer_ids.json')))
    gT = syms['gTrainers']
    cls_tab = syms['gCrystalTrainerClass']
    info_tab = syms['gCrystalTrainerClassInfo']
    errors = []
    n = 0
    classes = crystal_data.load(a.crystal)
    # struct CrystalTrainerClassInfo under agbcc: dvs[4]@0, baseReward@4, aiFlags@6, itemSwitchFlags@8, items@10, size 16
    INFO_SIZE = 16
    for c in classes:
        for t in c['trainers']:
            const = lookup['%s,%s' % (c['class'], t['id'])]
            tid = ids[const]
            base = gT + tid * 0x28
            flags = u8(base)
            name = text(base + 4, 12)
            want_name = '???' if t['name'] == '?' else t['name']
            if name != want_name:
                errors.append('%s: name %r != %r' % (const, name, want_name))
            size = u8(base + 0x20)
            party = u32(base + 0x24)
            if size != len(t['mons']):
                errors.append('%s: party size %d != %d' % (const, size, len(t['mons'])))
            has_item = bool(flags & 2)
            has_moves = bool(flags & 1)
            if has_item != (t['type'] in ('TRAINERTYPE_ITEM', 'TRAINERTYPE_ITEM_MOVES')):
                errors.append('%s: held-item flag' % const)
            if has_moves != (t['type'] in ('TRAINERTYPE_MOVES', 'TRAINERTYPE_ITEM_MOVES')):
                errors.append('%s: moveset flag' % const)
            # agbcc pads these structs to a multiple of 4
            msize = {(False, False): 8, (False, True): 16, (True, False): 8, (True, True): 16}[(has_item, has_moves)]
            for i, mon in enumerate(t['mons'][:size]):
                mb = party + i * msize
                lvl = u8(mb + 2)
                sp = u16(mb + 4)
                if lvl != mon['level'] or sp != species[engine_species(mon['species'])]:
                    errors.append('%s mon %d: lvl/species %d/%d != %d/%s' % (const, i, lvl, sp, mon['level'], mon['species']))
                p = mb + 6
                if has_item:
                    it = u16(p)
                    if it != items[engine_item(mon['item'])]:
                        errors.append('%s mon %d: item %d != %s' % (const, i, it, mon['item']))
                    p += 2
                if has_moves:
                    got = [u16(p + 2 * j) for j in range(4)]
                    want = [moves[engine_move(m)] for m in mon['moves']]
                    if got != want:
                        errors.append('%s mon %d: moves %s != %s' % (const, i, got, mon['moves']))
            ccls = u8(cls_tab + tid)
            if ccls != c['index']:
                errors.append('%s: crystal class %d != %d' % (const, ccls, c['index']))
            ib = info_tab + ccls * INFO_SIZE
            dvs = tuple(u8(ib + j) for j in range(4))
            if dvs != c['dvs'] or u8(ib + 4) != c['reward']:
                errors.append('%s: dvs/reward %s/%d != %s/%d' % (const, dvs, u8(ib + 4), c['dvs'], c['reward']))
            n += 1
    for e in errors[:50]:
        print(e)
    print('%d trainers checked, %d mismatches' % (n, len(errors)))
    sys.exit(1 if errors else 0)


if __name__ == '__main__':
    main()
