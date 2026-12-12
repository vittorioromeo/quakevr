"""questr29b item 1: the A/B's table from qb29_texab.py's per-launch lines (B = origin/next, R = carvetex's world
shader reverted, N = this branch): per view each APK's launch means of the GPU timer's frame average (three 3 s
windows a launch), the medians, N - R, B - R, B - N; the same for VrApi's App GPU ms.
Usage: qb29_texsum.py <texab logcats ...>"""
import os
import re
import subprocess
import sys

S = os.path.dirname(os.path.abspath(__file__))


def med(v):
    v = sorted(v)
    n = len(v)
    return float("nan") if not n else v[n // 2] if n % 2 else 0.5 * (v[n // 2 - 1] + v[n // 2])


def main():
    out = subprocess.run([sys.executable, os.path.join(S, "qb29_texab.py")] + sys.argv[1:], capture_output=True, text=True).stdout
    gpu, app, order, temps, fps = {}, {}, [], [], {}
    for ln in out.splitlines():
        m = re.match(r"(\S+) (\d+) T(\S+) scale (\S+): (.*)", ln)
        if not m:
            continue
        tag = m.group(1)
        order.append("%s%s" % (tag, ""))
        temps.append(m.group(3))
        for part in m.group(5).split("; "):
            pm = re.match(r"(\S+) gpu (\S+) fps ([\d.]+) app ([\d.na]+) busy", part)
            if not pm:
                continue
            w = [float(x) for x in pm.group(2).split("/") if x]
            if not w:
                continue
            gpu.setdefault(pm.group(1), {}).setdefault(tag, []).append(sum(w) / len(w))
            fps.setdefault(pm.group(1), {}).setdefault(tag, []).append(float(pm.group(3)))
            try:
                app.setdefault(pm.group(1), {}).setdefault(tag, []).append(float(pm.group(4)))
            except ValueError:
                pass
    print("launch order: %s; temperatures %s C" % (" ".join(order), " ".join(temps)))
    for title, d in (("GPU timer, frame average ms (each launch's mean of 3 windows)", gpu), ("VrApi App GPU ms (median over the view's seconds)", app)):
        print(title)
        print("view | B (origin/next) | R (reverted) | N (this branch) | medians B / R / N | N - R | B - R | B - N")
        for v, by in d.items():
            b, r, n = (by.get(t, []) for t in "BRN")
            print("%s | %s | %s | %s | %.2f / %.2f / %.2f | %+.2f | %+.2f | %+.2f" % (
                v, " ".join("%.2f" % x for x in b), " ".join("%.2f" % x for x in r), " ".join("%.2f" % x for x in n),
                med(b), med(r), med(n), med(n) - med(r), med(b) - med(r), med(b) - med(n)))
    print("fps (launch means): " + "; ".join("%s %s" % (v, " ".join("%s %.1f" % (t, sum(x) / len(x)) for t, x in by.items())) for v, by in fps.items()))


main()
