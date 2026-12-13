# floodtime: the Quest launches' logs (scratch/floodtime_q/<run>.log, logcat) -> per variant (floods on / off) and
# carve (base, c1..c8): the 3 s window after it (vr_profile_report: fps, the worst frame period, refreshes missed,
# hitches, CPU busy, the frame's GPU), medians (least..most) over the segments; the hitch lines' systems; and for the
# "on" segments the floods' cost rows (vr_geomod_water cost).
#   python scratch/floodtime_q_rows.py <run> [<run> ...] [--runs]
import re
import statistics
import sys

Q = 'C:/OHWorkspace/qvr-agents/mp/scratch/floodtime_q/'
PRE = re.compile(r'^\d\d-\d\d \d\d:\d\d:\d\d\.\d+ +[A-Z]/[^:]*: ?')
HEAD = re.compile(r'vr_profile_report: \S+ the last ([\d.]+) s: (\d+) frames, ([\d.]+) ms apart \(([\d.]+) fps; worst '
                  r'([\d.]+)\), budget ([\d.]+) ms; (\d+)\s+missed a refresh, (\d+) hitches')
ROW = re.compile(r'^frame\s+([\d.]+)\s+([\d.]+)\s+[\d.]+%\s+([\d.]+)')
COST = re.compile(r'geomodwater_cost: carve (\d+) main ([\d.]+) frame ([\d.]+) gather ([\d.]+) apply ([\d.]+) models '
                  r'([\d.]+) take ([\d.]+) swap ([\d.]+)\s+job ([\d.]+) mesh ([\d.]+) builds (\d+) cells (\d+)')
FRAMES = re.compile(r'geomodwater_cost: carve (\d+) frames (\d+) worst period ([\d.]+) late (\d+); with a flood step '
                    r'(\d+) worst period ([\d.]+) late (\d+) cpu worst\s+([\d.]+)')
runs = [a for a in sys.argv[1:] if not a.startswith('--')]
win = {}    # (variant, mark) -> list of dicts
cost = {}   # carve -> list of dicts
hitches = {}
for run in runs:
    text = []
    for line in open(Q + run + '.log', encoding='utf-8', errors='replace'):
        text.append(PRE.sub('', line.rstrip('\r\n')))
    t = '\n'.join(text)
    t = re.sub(r'\n(?=(missed a refresh|job [\d.]+ mesh|\d+\.\d+$))', ' ', t, flags=re.M)
    parts = re.split(r'FT (T|END) (on|off)(\d) ?(base|c\d)?', t)
    # parts: [pre, kind, variant, n, mark, body, ...]
    prev = parts[0]
    for k in range(1, len(parts) - 4, 5):
        kind, variant, n, mark, body = parts[k:k + 5]
        if kind == 'T':
            m = HEAD.search(body)
            if not m:
                print('%s %s%s %s: no report' % (run, variant, n, mark))
                prev = body
                continue
            d = {'secs': float(m.group(1)), 'frames': int(m.group(2)), 'fps': float(m.group(4)),
                 'worst': float(m.group(5)), 'budget': float(m.group(6)), 'missed': int(m.group(7)),
                 'hitches': int(m.group(8))}
            for line in body.splitlines():
                r = ROW.match(line.strip())
                if r:
                    d['cpu'], d['gpu'] = float(r.group(1)), float(r.group(3))
                    break
            b = re.search(r'CPU busy \(less waiting\) ([\d.]+)', body)
            d['busy'] = float(b.group(1)) if b else 0.0
            win.setdefault((variant, mark), []).append(d)
            # (the hitch lines printed since the mark before: this window's)
            for h in re.findall(r'vr_profile: hitch ([\d.]+) ms[^\n]*?: ([^\n]*)', prev):
                hitches.setdefault((variant, mark), []).append('%s: %s' % (h[0], h[1][:110]))
            if '--runs' in sys.argv:
                print(run, variant + n, mark, d)
        else:
            for m in COST.finditer(body):
                c = int(m.group(1))
                d = {'main': float(m.group(2)), 'frame': float(m.group(3)), 'gather': float(m.group(4)),
                     'models': float(m.group(6)), 'swap': float(m.group(8)), 'job': float(m.group(9)),
                     'mesh': float(m.group(10)), 'cells': int(m.group(12))}
                cost.setdefault((variant, c), []).append(d)
            for m in FRAMES.finditer(body):
                c = int(m.group(1))
                rows = cost.get((variant, c))
                if rows:
                    rows[-1].update({'winframes': int(m.group(2)), 'winperiod': float(m.group(3)),
                                     'winlate': int(m.group(4)), 'stepperiod': float(m.group(6)),
                                     'steplate': int(m.group(7)), 'stepcpu': float(m.group(8))})
        prev = body


def stat(vals, f='%.2f'):
    return (f + ' (' + f + '..' + f + ')') % (statistics.median(vals), min(vals), max(vals))


print('the 3 s after each carve: median (least..most) over the segments')
for mark in ['base'] + ['c%d' % i for i in range(1, 9)]:
    for variant in ('on', 'off'):
        rows = win.get((variant, mark))
        if not rows:
            continue
        print('  %-4s floods %-3s n=%d: fps %s; worst period %s; missed %s; hitches %s; busy %s; gpu %s' % (
            mark, variant, len(rows), stat([r['fps'] for r in rows], '%.1f'), stat([r['worst'] for r in rows]),
            stat([r['missed'] for r in rows], '%.0f'), stat([r['hitches'] for r in rows], '%.0f'),
            stat([r['busy'] for r in rows]), stat([r.get('gpu', 0.0) for r in rows])))
for variant in ('on', 'off'):
    tot = [sum(win[(variant, 'c%d' % i)][s]['missed'] for i in range(1, 9))
           for s in range(min(len(win.get((variant, 'c%d' % i), [])) for i in range(1, 9)))]
    if tot:
        print('  floods %s: refreshes missed over the eight carves, a segment: %s' % (variant, tot))
print('the floods\' own rows (floods on), ms: median (least..most)')
for c in range(1, 9):
    rows = cost.get(('on', c))
    if not rows:
        continue
    keys = [k for k in ('main', 'frame', 'gather', 'models', 'swap', 'job', 'mesh', 'winlate', 'steplate',
                        'stepperiod', 'stepcpu') if k in rows[0]]
    print('  carve %d n=%d cells %s: %s' % (c, len(rows), sorted({r['cells'] for r in rows}),
                                            '; '.join('%s %s' % (k, stat([r[k] for r in rows], '%.3f')) for k in keys)))
if '--hitches' in sys.argv:
    for key in sorted(hitches):
        for h in hitches[key]:
            print('  hitch %s %s: %s' % (key[0], key[1], h))
