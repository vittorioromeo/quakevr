# floodtime: the cost runs' logs (scratch/floodtime_bench_<tag>_<n>_<A|B>.txt) -> per exe: the floods' cost a carve
# (`vr_geomod_water cost` rows: main thread, its worst frame, the steps, the pool's job and mesh build) at carve 1,
# over carves 1..8 and over all (median and worst over the runs' rows), the carve frames' own CPU (vr_geomod_perf sum)
# and the frame's CPU/GPU at the marks (vr_profile_report: c0 no crater, c1, c8, c30), the two frame states kept apart.
#   python scratch/floodtime_rows.py <tag> [--runs]
import glob
import re
import statistics
import sys

W = 'C:/OHWorkspace/qvr-agents/mp/scratch/'
tag = sys.argv[1]
COST = re.compile(r'geomodwater_cost: carve (\d+) main ([\d.]+) frame ([\d.]+) gather ([\d.]+) apply ([\d.]+) models '
                  r'([\d.]+) take ([\d.]+) swap ([\d.]+) job ([\d.]+) mesh ([\d.]+) builds (\d+) cells (\d+) polys (\d+)')
FRAMES = re.compile(r'geomodwater_cost: carve (\d+) frames (\d+) worst period ([\d.]+) late (\d+); with a flood step '
                    r'(\d+) worst period ([\d.]+) late (\d+) cpu worst ([\d.]+)')
# (win*: the frames from the carve's first flood step to its last; step*: those with a flood step)
KEYS = ('main', 'frame', 'gather', 'apply', 'models', 'take', 'swap', 'job', 'mesh',
        'winframes', 'winperiod', 'winlate', 'stepframes', 'stepperiod', 'steplate', 'stepcpu')
ROW = re.compile(r'^(\s*[a-z][a-z0-9 /\-:()]*?)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)%(?:\s+([\d.]+)\s+([\d.]+))?\s*$')
PERF = re.compile(r'carveperf_sum \S+: frames \d+, carve frames (\d+), carve ms sum ([\d.]+) mean ([\d.]+) p50 ([\d.]+) '
                  r'p99 ([\d.]+) worst ([\d.]+); those frames\' cpu p50 ([\d.]+) p99 ([\d.]+) worst ([\d.]+)')
carves = {}   # exe -> list of runs, each a list of dict rows
marks = {}    # (mark, state, exe) -> list of (frame ms, cpu busy, gpu)
perf = {}
for f in sorted(glob.glob(W + 'floodtime_bench_%s_*_[A-Z].txt' % tag)):
    raw = open(f, encoding='utf-8', errors='replace').read().replace('\r', '')
    name = f.replace('\\', '/').split('/')[-1][:-4]
    exe = name[-1]
    # (the console wraps a long line: a line that is a wrapped one's tail is joined back)
    lines = []
    for line in raw.split('\n'):
        if lines and lines[-1].startswith(('geomodwater_cost', 'carveperf_sum')) and lines[-1].endswith(' '):
            lines[-1] += line
        else:
            lines.append(line)
    t = '\n'.join(lines)
    rows = []
    for m in COST.finditer(t):
        r = {k: float(m.group(i + 2)) for i, k in enumerate(KEYS[:9])}
        r['builds'], r['cells'], r['polys'] = int(m.group(11)), int(m.group(12)), int(m.group(13))
        rows.append(r)
    for m in FRAMES.finditer(t):
        r = rows[int(m.group(1)) - 1]
        for i, k in enumerate(KEYS[9:]):
            r[k] = float(m.group(i + 2))
    if not rows:
        print('%s: no cost rows (not finished?)' % name)
        continue
    carves.setdefault(exe, []).append(rows)
    m = PERF.search(t)
    if m:
        perf.setdefault(exe, []).append([float(x) for x in m.groups()])
    parts = re.split(r'mark: (c\d+)', t)
    for k in range(1, len(parts) - 1, 2):
        mark, body = parts[k], parts[k + 1].split('marked')[0]
        vals = {}
        for line in body.splitlines():
            mm = ROW.match(line)
            if mm:
                vals[mm.group(1).strip()] = (float(mm.group(2)), float(mm.group(5)) if mm.group(5) else 0.0)
        if 'frame' not in vals:
            print('%s %s: no report' % (name, mark))
            continue
        mb = re.search(r'CPU busy \(less waiting\) ([\d.]+)', body)
        row = (vals['frame'][0], float(mb.group(1)) if mb else 0.0, vals['frame'][1])
        state = 'fast' if row[0] < 3.0 else 'slow'
        marks.setdefault((mark, state, exe), []).append(row)
        if '--runs' in sys.argv:
            print(name, mark, state, 'frame %.3f busy %.3f gpu %.3f' % row)
    if '--runs' in sys.argv:
        print(name, 'carve rows', len(rows), 'cells at the last', rows[-1]['cells'] if rows else 0)


def stat(vals):
    return '%.3f (%.3f..%.3f)' % (statistics.median(vals), min(vals), max(vals))


print('%s: the floods\' cost a carve, ms: median (least..most) over the runs\' rows' % tag)
for exe in sorted(carves):
    runs = carves[exe]
    n = min(len(r) for r in runs)
    print('exe %s: %d runs, %d carves a run (cells at the last %s, polys %s)' % (
        exe, len(runs), n, sorted({r[n - 1]['cells'] for r in runs}), sorted({r[n - 1]['polys'] for r in runs})))
    for label, lo, hi in (('carve 1', 0, 1), ('carves 1..8', 0, min(8, n)), ('carves 9..%d' % n, 8, n),
                          ('carve %d' % n, n - 1, n)):
        if hi <= lo:
            continue
        out = []
        for k in KEYS:
            out.append('%s %s' % (k, stat([r[i][k] for r in runs for i in range(lo, hi)])))
        print('  %-13s %s' % (label, '; '.join(out)))
    if exe in perf:
        p = perf[exe]
        print('  carve frames (vr_geomod_perf, the carve itself): carve work p50 %s p99 %s worst %s; those frames\' cpu '
              'p50 %s p99 %s worst %s' % tuple(stat([r[i] for r in p]) for i in (3, 4, 5, 6, 7, 8)))
print('the frame at the marks (2 s windows), ms a frame: median (least..most)')
for key in sorted(marks):
    rows = marks[key]
    print('  %-4s %s %s n=%d: frame %s; cpu busy %s; gpu %s' % (
        key[0], key[1], key[2], len(rows), stat([r[0] for r in rows]), stat([r[1] for r in rows]),
        stat([r[2] for r in rows])))
