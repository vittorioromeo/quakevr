#!/usr/bin/env python3
"""decap_verdict.py <decap_test.sh's output file> -- decap_test.sh's verdict: each case's measured lines ("decaptest: N ...")
against what its header says it does. A case that was not run is not judged; one that printed none of its lines fails.
Ends on "decaptest: N passed, M failed"."""
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import qvrtest  # noqa: E402

TALLY = qvrtest.Tally("decaptest")
YES, NO, POP = "beheaded", "not beheaded", "popped"
# The decaptest numbers each case runs, in order, and what each does.
WANT = {
    "live": [(1, YES)], "axe": [(9, YES)], "refuse": [(2, NO), (3, NO), (4, NO)], "corpse": [(5, YES)], "saw": [(6, YES), (10, YES)],
    "zombie": [(7, YES), (8, "gibbed")], "mummy": [(7, YES), (1, NO)], "gib": [(1, YES), (8, "gibbed")], "save": [(1, YES), (8, "gibbed")],
    "pop": [(12, POP), (13, POP), (14, POP), (15, POP), (16, NO), (17, NO), (18, NO)],
    "popoff": [(12, NO), (13, NO), (14, NO), (15, NO)], "popzombie": [(17, POP), (15, POP), (17, NO)],
}
# (monsters: the slash is swung at the head's height of a standing one; an ogre, a dog, a scrag and a fiend it passes by.)
MISSED = ("monster_ogre", "monster_dog", "monster_wizard", "monster_demon1")
LINE = re.compile(r"decaptest: (\d+) (.*?) on (\S+): (not beheaded|beheaded), health (-?\d+), headless (\d), ragdoll \d, heads (\d+) -> (\d+), popped (\d), gibbed (\d)")


def said(row):
    return "%s, health %s, headless %s, heads %s -> %s, popped %s" % (row[3], row[4], row[5], row[6], row[7], row[8])


def right(want, row):
    if want == POP:
        return row[8] == "1" and row[5] == "1"
    if want == "gibbed":  # (a headless corpse gibbed throws no second head)
        return row[6] == row[7]
    return row[3] == want and row[8] == "0"


text = open(sys.argv[1], encoding="utf-8", errors="replace").read()
for case, part in re.findall(r"^== (\w+)\s*\n(.*?)(?=^== |\Z)", text, re.S | re.M):
    flat = " ".join(part.split())
    rows = LINE.findall(flat)
    TALLY.check(not re.search(r"Host_Error|SV_Error|ENGINE CRASH|PR_RunError", flat), "%s: no errors" % case)
    if case == "monsters":
        TALLY.check(len(rows) > 0, "monsters: %d read" % len(rows))
        for row in rows:
            want = NO if row[2] in MISSED else YES
            TALLY.check(right(want, row), "monsters: %s %s (%s)" % (row[2], want, said(row)))
    elif case == "thrown":
        TALLY.check("beheaded by player (a thrown axe" in flat and "head cut off" in flat, "thrown: the axe takes the head off")
    elif case in WANT:
        for k, (num, want) in enumerate(WANT[case]):
            row = rows[k] if k < len(rows) else None
            TALLY.check(row is not None and int(row[0]) == num and right(want, row),
                        "%s: %d %s: %s (%s)" % (case, num, row[1] if row else "no line", want, said(row) if row else "-"))
            if case in ("pop", "popoff") and want == NO and row:
                # A miss used to pass for a body shot or for a head shot with pops disabled.
                health = int(row[4])
                if num == 17:
                    start = re.search(r"decaptest: 17 at health (\d+)", flat)
                    TALLY.check(start is not None and 0 < health < int(start[1]), f"{case}: {num} wounded but alive ({health})")
                else:
                    TALLY.check(health <= 0, f"{case}: {num} killed the target ({health})")
        if case == "save":
            TALLY.check("cut off" in flat[flat.find(" loaded"):], "save: headless again once loaded")
sys.exit(TALLY.verdict())
