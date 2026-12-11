# check_ids.py: catches changes that would quietly corrupt players' saves.
#
# A save stores maps, items, species and moves by number, and story progress as
# numbered flags and vars. This fails when
#   - a map, item, species or move that earlier releases had now has a different
#     number (ids.json is the record; new ones are fine), or
#   - two different save flags or vars share a number (they would overwrite each
#     other in every save; ALIASES lists the intended ones).
#
#   python3 porting/save_compat/check_ids.py            # check
#   python3 porting/save_compat/check_ids.py --update   # record new ids after adding some
import json, os, re, sys, collections

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.environ.get('CHECK_ROOT') or os.path.join(HERE, '..', '..'))
RECORD = os.path.join(HERE, 'ids.json')

TABLES = {
    'map': ('include/constants/map_groups.h', 'MAP_'),
    'item': ('include/constants/items.h', 'ITEM_'),
    'species': ('include/constants/species.h', 'SPECIES_'),
    'move': ('include/constants/moves.h', 'MOVE_'),
}

# Different names for the same flag/var on purpose.
ALIASES = [
    {'FLAG_RECEIVED_TM12_TAUNT', 'FLAG_RECEIVED_TM12_SWEET_SCENT'},
    {'FLAG_HIDDEN_ITEM_GOLDENROD_CITY_UNDERGROUND_ANTIDOTE', 'FLAG_HIDDEN_ITEM_UNDERWATER_1_CALCIUM'},
    {'FLAG_HIDDEN_ITEM_NATIONAL_PARK_FULL_HEAL', 'FLAG_HIDDEN_ITEM_UNDERWATER_1_HEART_SCALE_2'},
    # Mom's purchases reuse a var only Emerald's unreachable Fortree Gym touched.
    {'VAR_CRYSTAL_MOM_ITEMS', 'VAR_SCOTT_FORTREE_CALL_STEP_COUNTER'},
]
# Headers whose FLAG_ defines are not save flags (move flags in battle data).
NOT_SAVED_HEADERS = {'include/pokemon.h', 'include/constants/pokemon.h'}
# Placeholders, ranges and aliases of temp flags.
IGNORED = re.compile(r'^(FLAG|VAR)_UNUSED|^FLAG_TEMPORARY_UNTIL|_START$|_END$|_COUNT$|_USED$')


def read_defines(paths, pattern):
    defs = {}
    for path in paths:
        for line in open(os.path.join(ROOT, path), errors='ignore'):
            m = re.match(r'\s*#define\s+(' + pattern + r'\w*)\s+(.+?)\s*(//.*|/\*.*)?$', line)
            if m:
                defs[m.group(1)] = m.group(2)
    return defs


def evaluate(defs, extra=None):
    known = dict(extra or {})
    vals = {}

    def ev(name, depth=0):
        if name in vals:
            return vals[name]
        if name in known:
            return known[name]
        if depth > 30 or name not in defs:
            return None
        expr = re.sub(r'\b([A-Za-z_]\w*)\b',
                      lambda m: str(ev(m.group(1), depth + 1)) if (m.group(1) in defs or m.group(1) in known) else m.group(1),
                      defs[name])
        try:
            v = eval(expr, {'__builtins__': {}}, {})
        except Exception:
            v = None
        vals[name] = v if isinstance(v, int) else None
        return vals[name]

    return {n: ev(n) for n in defs if ev(n) is not None}


def table_ids():
    out = {}
    for kind, (path, prefix) in TABLES.items():
        out[kind] = evaluate(read_defines([path], prefix))
    return out


def header_files():
    for dp, _, fns in os.walk(os.path.join(ROOT, 'include')):
        for fn in fns:
            if fn.endswith('.h'):
                yield os.path.relpath(os.path.join(dp, fn), ROOT)


def flag_var_collisions():
    headers = list(header_files())
    defs = read_defines(headers, r'(?:FLAG|VAR|CRYSTAL|TEMP|SYSTEM|DAILY|TRAINER|SPECIAL|PHONE|BADGE)')
    not_saved = set(read_defines([h for h in headers if h in NOT_SAVED_HEADERS], 'FLAG_'))
    vals = evaluate(defs)
    by = collections.defaultdict(set)
    for name, v in vals.items():
        if not name.startswith(('FLAG_', 'VAR_')) or IGNORED.search(name) or name in not_saved:
            continue
        by[(name.split('_')[0], v)].add(name)
    bad = []
    for (kind, v), names in sorted(by.items()):
        if len(names) > 1 and not any(names <= a for a in ALIASES):
            bad.append('%s %#x is used by %s' % (kind, v, ', '.join(sorted(names))))
    return bad


def main():
    ids = table_ids()
    if '--update' in sys.argv:
        old = json.load(open(RECORD)) if os.path.exists(RECORD) else {}
        for kind, table in ids.items():
            merged = dict(old.get(kind, {}))
            merged.update(table)
            ids[kind] = dict(sorted(merged.items()))
        json.dump(ids, open(RECORD, 'w'), indent=0, sort_keys=True)
        print('recorded', ', '.join('%d %ss' % (len(t), k) for k, t in ids.items()))
        return
    errors = flag_var_collisions()
    record = json.load(open(RECORD))
    new = 0
    for kind, table in record.items():
        for name, value in table.items():
            if name in ids[kind] and ids[kind][name] != value:
                errors.append('%s %s was %#x in earlier releases, now %#x: old saves would load the wrong one'
                              % (kind, name, value, ids[kind][name]))
            elif name not in ids[kind]:
                print('note: %s %s (%#x) no longer exists; old saves may still hold it' % (kind, name, value))
        new += len(set(ids[kind]) - set(table))
    if errors:
        for e in errors:
            print('FAIL:', e)
        sys.exit(1)
    print('PASS: map/item/species/move numbers match earlier releases; no flag or var is used twice%s'
          % (' (%d new ids; record them with --update)' % new if new else ''))


if __name__ == '__main__':
    main()
