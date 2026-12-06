#!/usr/bin/env python3
"""Read each Crystal phone trainer's rematch ladder (trainer per tier and the
flag gating each tier) from pokecrystal's map scripts. Prints JSON."""
import glob, json, re, sys

PC = sys.argv[1]
out = {}
for path in sorted(glob.glob(f'{PC}/maps/*.asm')):
    text = open(path).read()
    for m in re.finditer(r'checkflag ENGINE_(\w+)_READY_FOR_REMATCH\s*\n\s*iftrue (\.\w+)', text):
        who, label = m.group(1), m.group(2)
        start = text.find(f'\n{label}:', m.end())
        if start < 0:
            continue
        end = text.find('\n\n.', start)
        block = text[start:]
        loads, gates = {}, {}
        for fm in re.finditer(r'\n\.(?:Load)?Fight(\d):\s*\n\s*(checkevent|checkflag|loadtrainer) ([\w, ]+)', block):
            n, op, arg = int(fm.group(1)), fm.group(2), fm.group(3).strip()
            if op == 'loadtrainer':
                loads.setdefault(n, arg.replace(' ', ''))
            else:
                gates.setdefault(n, arg)
        if not loads:
            continue
        tiers = max(loads) + 1
        out[who] = {'map': path.split('/')[-1][:-4],
                    'trainers': [loads.get(i) for i in range(tiers)],
                    'gates': [gates.get(i) for i in range(1, tiers)]}
json.dump(out, sys.stdout, indent=1)
