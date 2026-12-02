"""weapon_state: a weapon's state is its record's, one copy wherever the weapon is (docs/vr-port/WEAPON_STATE.md).

wpnstate (his VR notes vrtesthall_2026-12-02_17-36-33 .. 17-38-46): "the state of the weapon should be defined in a
single place and it should be shared regardless of where or whether I'm using the weapon in my hand or holding it from
any arbitrary part of it or if it's a prop or if it's embedded". A gun's state (its clip, chambers, cylinder, attachment)
lives on its record (.weaponinst, the wi_* fields), which the hand, a prop, a thrown or stuck weapon and a holster all
point to. Two checks over the game code (Quake/game, not the tests):

1. No record's state written through another entity's remembered record (`E (h)->rvh_inst.set (&qfields::wi_...`):
   that is a per-hand (per-mode) copy deciding the gun's state, the shape of the bug where letting go of a stuck
   revolver swung its cylinder home (VR_Revolver_HandFrame closed the record the hand had last). A record is changed by
   the weapon's own mechanism, on the record the weapon carries.
2. The files that write records' state fields (`.set (&qfields::wi_`) and how often, against the baseline
   Misc/quakevr/weapon_state_writers.txt: a new file, or more writes in one, fails until it is reviewed (the change
   acts on the weapon's own record, in every mode: held, carried anywhere, a prop, stuck, holstered, thrown) and
   accepted with --accept. Fewer writes tighten the baseline with --accept too.

Usage: python Misc/quakevr/weapon_state_check.py [--check | --accept]
"""

import os
import re
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
GAME = os.path.join(ROOT, 'Quake', 'game')
BASELINE = os.path.join(ROOT, 'Misc', 'quakevr', 'weapon_state_writers.txt')

WRITE = re.compile(r'\.set \(&qfields::wi_\w+')
THROUGH = re.compile(r'E \([^()]*\)->(\w+)\.set \(&qfields::wi_\w+')
# (an entity's own weapon record: the weapon's, a hand's or a holster's .weaponinst, is the record itself)
OWN = re.compile(r'(holster)?weaponinst\d?$')


def game_files():
    for name in sorted(os.listdir(GAME)):
        if name.endswith('.cpp') and not name.endswith('_test.cpp'):
            yield name


def scan():
    counts = {}
    through = []
    for name in game_files():
        with open(os.path.join(GAME, name), encoding='utf-8', errors='replace') as f:
            for n, line in enumerate(f, 1):
                code = line.split('//', 1)[0]
                hits = len(WRITE.findall(code))
                if hits:
                    counts[name] = counts.get(name, 0) + hits
                if any(not OWN.match(m.group(1)) for m in THROUGH.finditer(code)):
                    through.append('Quake/game/%s:%d: %s' % (name, n, line.strip()))
    return counts, through


def read_baseline():
    base = {}
    if os.path.exists(BASELINE):
        with open(BASELINE, encoding='utf-8') as f:
            for line in f:
                line = line.split('#', 1)[0].strip()
                if line:
                    name, count = line.split()
                    base[name] = int(count)
    return base


def main():
    accept = '--accept' in sys.argv[1:]
    counts, through = scan()
    failed = 0
    for t in through:
        print('  a record written through another entity\'s remembered record (a per-hand copy deciding its state): ' + t)
        failed += 1
    if accept:
        with open(BASELINE, 'w', encoding='utf-8', newline='\n') as f:
            f.write('# weapon_state (Misc/quakevr/weapon_state_check.py): the game files that write a weapon record\'s state\n')
            f.write('# (.set (&qfields::wi_...)) and how often; reviewed: each acts on the weapon\'s own record, in every mode.\n')
            for name in sorted(counts):
                f.write('%s %d\n' % (name, counts[name]))
        print('weapon_state: baseline written (%d files)' % len(counts))
        return 1 if failed else 0
    base = read_baseline()
    for name in sorted(counts):
        if counts[name] > base.get(name, 0):
            print('  Quake/game/%s writes a weapon record\'s state %d times (baseline %d): it must act on the weapon\'s own '
                  'record in every mode (docs/vr-port/WEAPON_STATE.md); reviewed, accept with --accept'
                  % (name, counts[name], base.get(name, 0)))
            failed += 1
    if failed:
        print('weapon_state: %d problems' % failed)
        return 1
    print('weapon_state: %d files write records, none through a remembered record' % len(counts))
    return 0


if __name__ == '__main__':
    sys.exit(main())
