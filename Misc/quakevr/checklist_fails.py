#!/usr/bin/env python3
"""checklist_fails.py [tree] [--all] -- the Checklist's open fails: the "[fail] " lines of quakevr/checklist_ticks.txt
whose item is still listed in quakevr/checklist.txt, in the list's order, with their section.

Why: the menu (vr_checklist.cpp writeTicks) writes every fail at the END of the ticks file, the listed ones first and
then the fails of lines retired or reworded since; the file has no dates, so "the fails near the end" are not today's.
A retired line's fail can no longer be seen or changed in the menu (its successor wording carries the current mark).
--all also lists those stale fails, marked "retired". Read only; tree defaults to this script's checkout."""
import os
import sys

FAIL = "[fail] "


def without_tags(s):
    """The item's text as the ticks file keeps it: without its trailing {test:..} and {tags:..} (vr_checklist.cpp
    withoutTag)."""
    while s.endswith("}"):
        open_ = s.rfind("{")
        if open_ < 0 or len(s) - open_ < 7 or s[open_:open_ + 6] not in ("{test:", "{tags:"):
            break
        s = s[:open_].strip()
    return s


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    show_all = "--all" in sys.argv
    tree = args[0] if args else os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
    qvr = os.path.join(tree, "quakevr")
    with open(os.path.join(qvr, "checklist.txt"), encoding="utf-8") as f:
        lines = f.read().splitlines()
    ticks_path = os.path.join(qvr, "checklist_ticks.txt")
    if not os.path.exists(ticks_path):
        print("checklist_fails: no checklist_ticks.txt in", qvr)
        return 0
    with open(ticks_path, encoding="utf-8") as f:
        fails = [t[len(FAIL):] for t in f.read().splitlines() if t.startswith(FAIL)]
    failed = set(fails)
    section = ""
    listed = set()
    print("Open fails (listed items):")
    for line in lines:
        s = line.strip()
        if s.startswith("[") and s.endswith("]"):
            section = s[1:-1]
            continue
        if not s or s.startswith("#"):
            continue
        s = without_tags(s)
        listed.add(s)
        if s in failed:
            print("  [%s] %s" % (section, s[:160]))
    stale = [t for t in fails if t not in listed]
    if show_all:
        print("Fails of retired or reworded lines (stale):")
        for t in stale:
            print("  retired:", t[:160])
    print("checklist_fails: %d open, %d stale (retired or reworded lines)" % (len(fails) - len(stale), len(stale)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
