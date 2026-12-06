#!/usr/bin/env python3
# sounds_ours_check.py -- fails if a .wav under quakevr/sound/ is not named in docs/vr-port/SOUNDS_OURS.md (a row there
# is how every sound of ours is audited). Understands the doc's two shorthands in its table rows:
#   `dir/name1..n.wav`                  a numbered run
#   `a.wav` ... `b.wav` (N)             the files alphabetically between a and b in a's folder (N may not be more than there
#                                       are; other rows may list some of them too, so it is not an exact count)
# Also flags a row that names a vr/ file which is not on disk. id's own sounds (outside vr/) count when their path appears
# anywhere in the doc ("Not ours" section).
# Usage: python Misc/quakevr/sounds_ours_check.py [<repo root>]   (default: this script's repo)

import os
import re
import sys

root = sys.argv[1] if len(sys.argv) > 1 else os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sound_dir = os.path.join(root, "quakevr", "sound")
doc_path = os.path.join(root, "docs", "vr-port", "SOUNDS_OURS.md")


def folder_of(path):
    return path.rsplit("/", 1)[0] if "/" in path else ""


files = set()
for d, _, names in os.walk(sound_dir):
    for n in names:
        if n.lower().endswith(".wav"):
            files.add(os.path.relpath(os.path.join(d, n), sound_dir).replace(os.sep, "/"))

doc = open(doc_path, encoding="utf-8").read()
rows = set()
named = set()
errors = []
ranges = []

for m in re.finditer(r"`([\w/.\-]+\.wav)`\s*\.\.\.\s*`([\w/.\-]+\.wav)`\s*\((\d+)\)", doc):
    ranges.append((m.group(1), m.group(2), int(m.group(3))))

for line in doc.split("\n"):
    if not line.startswith("|"):
        continue
    for m in re.finditer(r"`([\w/\-]*?)(\d+)\.\.(\d+)(\.wav)`", line):
        pre, lo, hi, ext = m.group(1), int(m.group(2)), int(m.group(3)), m.group(4)
        for i in range(lo, hi + 1):
            rows.add("%s%d%s" % (pre, i, ext))
    for m in re.finditer(r"`([\w/\-]+\.wav)`", line):
        rows.add(m.group(1))
named |= rows

for a, b, n in ranges:
    run = [f for f in files if folder_of(f) == folder_of(a) and a <= f <= b]
    if len(run) < n:
        errors.append("range %s ... %s says (%d), only %d files fall in it" % (a, b, n, len(run)))
    named.update(run)

for f in sorted(files):
    if f not in named and not f.startswith("vr/") and f in doc:
        named.add(f)
for f in sorted(files - named):
    errors.append("not in SOUNDS_OURS.md: " + f)
for f in sorted(x for x in rows if x not in files and x.startswith("vr/")):
    errors.append("a row names a file that is not on disk: " + f)

for e in errors:
    print("FAIL", e)
print("sounds_ours_check: %d wavs, %d problems" % (len(files), len(errors)))
sys.exit(1 if errors else 0)
