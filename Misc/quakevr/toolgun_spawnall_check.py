# toolgun_spawnall_check.py <id1 log> <log>... -- toolgun_spawnall_test.sh's verdict (see there).
import re, sys

fails = []
def check(ok, what):
    print(('ok   ' if ok else 'FAIL ') + what)
    if not ok:
        fails.append(what)

ad_fires = {'light_flame_brazier_short': 'Short_Brazier', 'light_flame_brazier_tall': 'Tall_Brazier',
            'light_flame_pyre': 'Flame_Pyre', 'light_torch_long_walltorch': 'Long_Wall_Torch'}
for n, path in enumerate(sys.argv[1:]):
    lines = open(path, encoding='utf-8', errors='replace').read().splitlines()
    name = path.replace('\\', '/').split('/')[-1]
    verdict = next((re.search(r'spawnsweep: (\d+) passed, (\d+) failed', l) for l in lines
                    if re.search(r'spawnsweep: \d+ passed', l)), None)
    check(verdict is not None, f'{name}: the sweep ended with its verdict')
    if verdict:
        check(int(verdict.group(2)) == 0 and int(verdict.group(1)) > 100,
              f'{name}: {verdict.group(1)} entries made and seen, {verdict.group(2)} failed')
    for l in lines:
        if 'spawnsweep: FAIL' in l:
            print('     ' + l.strip())
    errors = [l for l in lines if re.search(r'Host_Error|SV_Error|rror', l)]
    check(not errors, f'{name}: no error lines' + ('' if not errors else f' ({errors[0].strip()})'))
    adMade = [l for l in lines if re.search(r'spawnsweep: ok \d+ "AD (Short Brazier|Tall Brazier|Flame Pyre|Long Wall Torch)"', l)]
    check(len(adMade) == 4, f"{name}: the AD fires available and made (with AD mounted): {len(adMade)} of 4")
    if n > 0:
        continue
    # id1: the AD fires by the trigger, lit, crackling, with AD's particles.
    spawned = {}
    for l in lines:
        m = re.search(r'toolgun: spawned (\d+) (\S+)', l)
        if m:
            spawned[re.sub(r'^ad_', '', m.group(2))] = int(m.group(1))
    step, lights, sounds = '', set(), set()
    for l in lines:
        m = re.match(r'STEP (\w+)', l)
        if m:
            step = m.group(1)
            continue
        m = re.match(r'torch light: entity (\d+)', l)
        if m and step == 'lights':
            lights.add(int(m.group(1)))
        m = re.search(r'ENT:\s*(\d+) CH:\s*\d+ \| ambience/fire1\.wav', l)
        if m and step == 'lights':
            sounds.add(int(m.group(1)))
    for cls in ad_fires:
        ent = spawned.get(cls)
        check(ent is not None, f'{cls}: made by the toolgun in e1m1')
        if ent is None:
            continue
        check(ent in lights, f'{cls} ({ent}): its torch light')
    # Their flames' particles (Quake VR's fire particles over a flame model, vr_fireparticles.cpp: outside AD's rules
    # AD's own emitters are off): the four fires the only flame entities (e1m1's torches are static).
    m = next((re.search(r'fireparticles: static=\d+ dynamic=(\d+) torches=\d+ made=(\d+)', l) for l in lines
              if 'fireparticles:' in l), None)
    check(m is not None and int(m.group(1)) >= 4 and int(m.group(2)) > 0,
          'the AD fires make flame particles: ' + (f'{m.group(1)} dynamic sources, {m.group(2)} made' if m else 'no stats line'))
    # The crackle plays on each fire's sound attachment (AD's ad_play_light_sound): one fire1.wav per fire, at least.
    check(len(sounds) >= 4, f'the AD fires crackle: fire1.wav on {len(sounds)} entities (4 wanted)')
print('PASS' if not fails else f'FAIL ({len(fails)})')
