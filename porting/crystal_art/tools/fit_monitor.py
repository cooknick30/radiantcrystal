"""Cut the Pokémon Center heal monitor sprite (graphics/misc/pokecenter_monitor)
the way specs/pokecenter.py cuts the TV it flashes over: the TV's rows
interior.fit_rows keeps, drawn from row CAP down.

The sprite frames were drawn for the uncut TV at row 1 (TV_BOX rows 9-23 on
sprite rows 1-15). Run once from the repo root after changing CAP or TV_BOX:
python3 porting/crystal_art/tools/fit_monitor.py [--from-git REV]"""
import io
import os
import subprocess
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from interior import fit_rows  # noqa: E402

CAP, TV_BOX, OLD_TOP = 5, (3, 9, 28, 24), 1
rev = sys.argv[sys.argv.index('--from-git') + 1] if '--from-git' in sys.argv else None
for i in range(4):
    path = 'graphics/misc/pokecenter_monitor/%d.png' % i
    src = Image.open(io.BytesIO(subprocess.check_output(['git', 'show', '%s:%s' % (rev, path)]))) if rev else Image.open(path)
    out = Image.new('P', src.size, 0)
    out.putpalette(src.getpalette())
    for k, r in enumerate(fit_rows(TV_BOX, CAP)):
        old = OLD_TOP + r - TV_BOX[1]
        out.paste(src.crop((0, old, src.width, old + 1)), (0, CAP + k))
    out.save(path, transparency=0) if 'transparency' in src.info else out.save(path)
    print(path)
