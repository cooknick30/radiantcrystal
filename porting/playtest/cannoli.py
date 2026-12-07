"""Gym leader easter egg check: the Johto leader picked by the save's trainer ID
opens their defeat speech with "Holy cannoli! ..."; the other leaders don't, and
a leader whose badge is already set doesn't either.

    python3 porting/playtest/cannoli.py      (EMU_HOST=hr ... for VBA-M)
"""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from emu import *
from battle import run_battle
import kanto

LEADERS = ['TRAINER_FALKNER', 'TRAINER_BUGSY', 'TRAINER_WHITNEY', 'TRAINER_MORTY',
           'TRAINER_CHUCK', 'TRAINER_JASMINE_JASMINE1', 'TRAINER_PRYCE', 'TRAINER_CLAIR']
BADGES = ['FLAG_BADGE0%d_GET' % i for i in range(1, 9)]
LINE = 'Holy cannoli! You really'

BASE = os.path.join(OUT, 'cannoli_base.ss')
e = Emu()
kanto.base(e, path=BASE, clear=BADGES)
e.ss(BASE)
e.quit()

def fight(pick, leader, badge_set=False, shot=None):
    # a fresh emulator per battle: reloading a state right after a battle
    # leaves the next scripted battle hanging in the harness
    e = Emu()
    e.time(kanto.UNIX); e.ls(BASE); e.f(2)
    sb2 = e.r32('gSaveBlock2Ptr')
    e.w(sb2 + 0x0A, bytes([pick, 0x5A, 0x3C, 0x5A ^ 0x3C]))  # XOR of the 4 bytes == pick
    # A new trainer ID turns the base party into traded mons that disobey
    # without badges, so give a fresh party under the new ID.
    e.w('gPlayerParty', bytes(600)); e.w8('gPlayerPartyCount', 0)
    body = ''.join('\tgivemon %s, %d, ITEM_NONE\n' % m for m in kanto.PARTY)
    body += ('\tsetflag %s\n' % BADGES[LEADERS.index(leader)]) if badge_set else ''
    body += '\ttrainerbattle_no_intro %s, Test_LoseText\n\treleaseall\n\tend\nTest_LoseText:\n\t.string "Normal defeat line.$"\n' % leader
    msgs = []
    run_script(e, body)
    def log(s):
        msgs.append(s)
        if shot and LINE in s: e.shot(shot)
    res = run_battle(e, log=log)
    hit = any(LINE in m for m in msgs)
    e.quit()
    return res, hit, msgs

fails = 0
for i, leader in enumerate(LEADERS):
    res, hit, msgs = fight(i, leader, shot=os.path.join(OUT, 'cannoli_%d.png' % i))
    ok = res == 1 and hit and any('Normal defeat line' in m for m in msgs)
    print('pick %d %-26s outcome=%s cannoli=%s %s' % (i, leader, res, hit, 'OK' if ok else 'FAIL'))
    for m in msgs:
        if LINE in m or 'glazed' in m or 'Normal' in m: print('    ' + m)
    fails += not ok
    other = LEADERS[(i + 1) % 8]
    res, hit, _ = fight(i, other)
    ok = res == 1 and not hit
    print('pick %d %-26s outcome=%s cannoli=%s %s (not picked)' % (i, other, res, hit, 'OK' if ok else 'FAIL'))
    fails += not ok
res, hit, _ = fight(0, LEADERS[0], badge_set=True)
ok = res == 1 and not hit
print('pick 0 with Zephyr Badge already set: cannoli=%s %s' % (hit, 'OK' if ok else 'FAIL'))
fails += not ok
print('FAILS', fails)
sys.exit(1 if fails else 0)
