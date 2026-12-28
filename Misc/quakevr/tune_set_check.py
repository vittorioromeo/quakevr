"""tune_set check: nothing sets a tuning constant (Quake/vr/vr_tunables.inc) through cvar_set / Cvar_Set*.

A tuning constant is no cvar: cvar_set never reaches it (the engine prints "is a TUNING CONSTANT ... NOT SET" now), so a
test that does it runs the wrong rule (test 237, ragfire4). The game code sets one with bi::tune_set (QS ("name"), value),
the engine with qvr::tunableSet, a console script with `tune name value` (or the bare `name value`).
Usage: python tune_set_check.py   (exit 1 and the sites on a problem)
"""
import glob
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
names = set(re.findall(r"^QVR_TUNABLE\w*\((\w+)", open(os.path.join(ROOT, "Quake/vr/vr_tunables.inc"), encoding="utf8").read(), re.M))
game = re.compile(r'\bcvar_set\s*\(\s*QS \(\s*"(\w+)"')
quoted = re.compile(r"\bcvar_set\w*\s*\(\s*\"(\w+)\"", re.I)
bad = []
files = glob.glob(os.path.join(ROOT, "Quake", "**", "*.cpp"), recursive=True) + glob.glob(os.path.join(ROOT, "Quake", "**", "*.c"), recursive=True)
for p in files:
    if os.sep + "external" + os.sep in p:
        continue
    for i, line in enumerate(open(p, encoding="utf8", errors="ignore"), 1):
        if line.lstrip().startswith("//"):
            continue
        for m in list(game.finditer(line)) + list(quoted.finditer(line)):
            if m.group(1) in names:
                bad.append(f"{os.path.relpath(p, ROOT)}:{i}: {m.group(1)}")
for b in bad:
    print("tune_set:", b, "is a tuning constant: use bi::tune_set / qvr::tunableSet, not cvar_set")
print(f"tune_set: {len(bad)} cvar_set of a tuning constant")
sys.exit(1 if bad else 0)
