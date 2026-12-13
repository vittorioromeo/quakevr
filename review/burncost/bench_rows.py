# burncost: the cost runs' logs (scratch/burncost_bench_<tag>_<n>_<A|B>.txt, every line of the profile's reports) ->
# per exe and mark (base: unlit; burn1, burn2: alight) the medians (and the least and most) of the frame's and the
# "moss" and "cobwebs" rows' ms a frame. The mock headset's frame is in one of two states by the segment (about 1.5 ms
# or about 4.3 ms a frame, see ROUND28 "burncost"): the segments are told apart (under or over 3 ms) and never mixed.
#   python review/burncost/bench_rows.py <tag> [--runs] [--swing]
#   --runs: every segment's numbers; --swing: the rows that differ between the two states (base segments)
import glob
import re
import statistics
import sys

W = 'C:/OHWorkspace/qvr-agents/mp/scratch/'
tag = sys.argv[1]
ROW = re.compile(r'^(\s*[a-z][a-z0-9 /\-:()]*?)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)%(?:\s+([\d.]+)\s+([\d.]+))?\s*$')
GPUROW = re.compile(r'^(\s*[a-z][a-z0-9 /\-:()]*?)\s{20,}([\d.]+)\s+([\d.]+)\s*$')  # (a GPU-only row)
table = {}
allrows = {}
for f in sorted(glob.glob(W + 'burncost_bench_%s_*_[AB].txt' % tag)):
    t = open(f, encoding='utf-8', errors='replace').read()
    name = f.replace('\\', '/').split('/')[-1][:-4]
    exe = name[-1]
    parts = re.split(r'mark: (base|burn1|burn2)', t)
    walls = re.findall(r'vr_walltime (ignite|burn1|burn2): ([\d.]+) s since start', t)
    for k in range(1, len(parts) - 1, 2):
        mark, body = parts[k], parts[k + 1]
        rows = {}
        for line in body.splitlines():
            m = ROW.match(line)
            if m:
                rows[m.group(1).strip()] = (float(m.group(2)), float(m.group(5)) if m.group(5) else 0.0)
                continue
            m = GPUROW.match(line)
            if m:
                rows[m.group(1).strip()] = (0.0, float(m.group(2)))
        if 'frame' not in rows:
            print('%s %s: no report' % (name, mark))
            continue
        row = {'frame ms': rows['frame'][0], 'frame gpu': rows['frame'][1]}
        for what in ('moss', 'cobwebs'):
            row[what + ' cpu'], row[what + ' gpu'] = rows.get(what, (0.0, 0.0))  # (no row: under 0.005 ms)
        m = re.search(r'CPU busy \(less waiting\) ([\d.]+)', body)
        row['cpu busy'] = float(m.group(1)) if m else 0.0
        state = 'fast' if row['frame ms'] < 3.0 else 'slow'
        if '--runs' in sys.argv:
            print(name, mark, state, ' '.join('%s %.3f' % kv for kv in row.items()), walls if mark == 'base' else '')
        table.setdefault((mark, state, exe), []).append(row)
        if mark == 'base':
            allrows.setdefault(state, []).append(rows)
KEYS = ('frame ms', 'cpu busy', 'frame gpu', 'moss cpu', 'moss gpu', 'cobwebs cpu', 'cobwebs gpu')
print('%s: medians (least..most), ms a frame; a row not in a report (under 0.005 ms) counts as 0' % tag)
for key in sorted(table):
    rows = table[key]
    out = []
    for k in KEYS:
        vals = [r[k] for r in rows]
        out.append('%s %.3f (%.3f..%.3f)' % (k, statistics.median(vals), min(vals), max(vals)))
    print('%-5s %s %s n=%d: %s' % (key[0], key[1], key[2], len(rows), '; '.join(out)))
if '--swing' in sys.argv and 'fast' in allrows and 'slow' in allrows:
    print('the two states, unlit (medians; cpu slow / fast, gpu slow / fast), rows 0.03 ms or more apart:')
    names = set()
    for st in allrows.values():
        for r in st:
            names |= set(r)
    for n in sorted(names):
        med = {}
        for st in ('slow', 'fast'):
            med[st] = (statistics.median(r.get(n, (0.0, 0.0))[0] for r in allrows[st]),
                       statistics.median(r.get(n, (0.0, 0.0))[1] for r in allrows[st]))
        if abs(med['slow'][0] - med['fast'][0]) >= 0.03 or abs(med['slow'][1] - med['fast'][1]) >= 0.03:
            print('  %-22s cpu %.3f / %.3f   gpu %.3f / %.3f' % (n, med['slow'][0], med['fast'][0], med['slow'][1], med['fast'][1]))
