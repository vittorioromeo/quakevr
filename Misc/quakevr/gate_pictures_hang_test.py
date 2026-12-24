#!/usr/bin/env python3
"""gate_pictures_hang_test.py <agent>: vr_gate_pictures when its second copy of the game gets stuck at its start (the author's
note vrstart_2026-12-24_20-36-10: "starting" for 25 s until he cancelled it). -testcopyhang <n>: the first n copies hang.

  1. the first copy hangs: noticed within 20 s, started again by itself, the picture made; the menu's line and its
     button said "preparing" meanwhile;
  2. both hang: given up, where it stood said, nothing left running (a new start is taken, not "under way already").
Ends "gate_pictures_hang_test: N passed, M failed".
"""
import re
import sys
from pathlib import Path

import qvrtest
from gate_pictures_test import Game


def main():
    agent = sys.argv[1] if len(sys.argv) > 1 else "round29"
    cache = Path(qvrtest.tree(agent)) / "scratch/gate_pictures_hang"
    cache.mkdir(parents=True, exist_ok=True)
    tally = qvrtest.Tally("gate_pictures_hang_test")
    check = tally.check
    result = r"Hub pictures: (\d+) made, (\d+) kept, (\d+) not made, in ([\d.]+) s"
    for hangs in (1, 2):
        g = Game(agent, "hang%d" % hangs, "vr_cache_dir %s;map vrstart;wait30;god;echo GP_READY" % cache.as_posix(),
                 "-testcopyhang %d" % hangs)
        try:
            check(g.wait_for("GP_READY") is not None, "%d hang: in the hub" % hangs)
            g.send("vr_gate_pictures id1")
            check(g.wait_for(r"Hub pictures: preparing", 10) is not None, "%d hang: says that it is preparing" % hangs)
            check("under way already (preparing" in g.said("wait100;vr_gate_pictures"), "%d hang: and is asked again" % hangs)
            m = g.wait_for(r"said nothing for (\d+) s: stopped, and started again", 30)
            check(m is not None and int(m.group(1)) <= 20, "%d hang: noticed (%s s), started again" % (hangs, m.group(1) if m else "never"))
            if hangs == 1:
                m = g.wait_for(result, 90)
                check(m is not None and m.groups()[:3] == ("1", "0", "0"), "the second copy makes it: %s" % (m.group(0) if m else "no result"))
            else:
                m = g.wait_for(r"Hub pictures: given up: [^\n]*stuck 2 times[^\n]*", 40)
                check(m is not None and re.search(r"startup_copy\.log ends with:\s+\[", g.between) is not None,
                      "given up, where it stood said: %s" % (m.group(0) if m else "no"))
                check("nothing to cancel" in g.said("vr_gate_pictures cancel"), "no copy left running")
        finally:
            check(g.quit(), "%d hang: the game quit" % hangs)
    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main())
