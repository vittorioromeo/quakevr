"""swingpath.py <out.png> <old label> <new label> [log folder] -- the swing path sheet (ROUND28 "swings").

Reads the logs of `vr_rigstudio_test_swingpath <poses> 1` (its `SWP|kind|class|pose|step|time|hand|tip|goal hand|goal
tip` lines, the subject's own space: x forward, y left, z up; and its `worst off its plane` lines), one log a subject
and label named `sw_<label>_<spawn>_<weapon>.log`, and draws for each subject and strike the weapon tip's path as the
pose sends it, from the front (y, z) and from the side (x, z): the old blend (red) under the new (blue), with the
worst distance of the tip from one plane between two keys (units), old -> new.
"""
import glob
import os
import re
import sys

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

out, old, new = sys.argv[1], sys.argv[2], sys.argv[3]
folder = sys.argv[4] if len(sys.argv) > 4 else "."
NAMES = {"monster_vr_grunt": "grunt", "monster_vr_enforcer": "enforcer", "monster_vr_knight": "knight", "monster_vr_hknight": "death knight"}
WPN = {"13": "sword", "2": "axe"}
POSES = {14: "overhead", 16: "horizontal"}


def read(path):
    tips, worst = {}, {}
    for line in open(path, encoding="utf-8", errors="replace"):
        line = line.strip()
        if line.startswith("SWP|"):
            f = line.split("|")
            if len(f) < 10:
                continue
            try:
                p = [float(v) for v in f[9].split()]
            except ValueError:
                continue
            if len(p) == 3:
                tips.setdefault(int(f[3]), []).append(p)
        m = re.search(r"pose (\d+): worst off its plane ([0-9.]+)", line)
        if m:
            worst[int(m.group(1))] = float(m.group(2))
    return tips, worst


subjects = []
for path in sorted(glob.glob(os.path.join(folder, "sw_%s_*.log" % new))):
    name = os.path.basename(path)[len("sw_%s_" % new):-4]
    other = os.path.join(folder, "sw_%s_%s.log" % (old, name))
    if os.path.exists(other) and read(path)[0]:
        subjects.append((name, other, path))
order = list(NAMES)
subjects.sort(key=lambda s: (order.index(s[0].rsplit("_", 1)[0]) if s[0].rsplit("_", 1)[0] in order else 9, s[0]))
fig, axes = plt.subplots(len(subjects), 4, figsize=(9.5, 2.1 * len(subjects)), squeeze=False)
for r, (name, po, pn) in enumerate(subjects):
    spawn, wpn = name.rsplit("_", 1)
    to, wo = read(po)
    tn, wn = read(pn)
    for c, (pose, view) in enumerate([(14, 0), (14, 1), (16, 0), (16, 1)]):
        ax = axes[r][c]
        for tips, colour, width in ((to.get(pose, []), "#d62728", 2.2), (tn.get(pose, []), "#1f77b4", 1.2)):
            if tips:
                xs = [(-p[1] if view == 0 else p[0]) for p in tips]
                ax.plot(xs, [p[2] for p in tips], color=colour, linewidth=width)
        ax.set_aspect("equal", adjustable="datalim")
        ax.tick_params(labelsize=5)
        ax.set_title("%s, %s: %s, %s  %s -> %s" % (NAMES.get(spawn, spawn), WPN.get(wpn, wpn), POSES[pose], "front" if view == 0 else "side",
                                                   ("%.1f" % wo[pose]) if pose in wo else "?", ("%.1f" % wn[pose]) if pose in wn else "?"), fontsize=6)
fig.suptitle("Weapon tip between posed keys: old blend (red) under the straight way (blue); worst distance off one plane, old -> new (units)", fontsize=7)
fig.tight_layout(rect=(0, 0, 1, 0.985))
fig.savefig(out, dpi=80)
print("wrote", out, len(subjects), "subjects")
