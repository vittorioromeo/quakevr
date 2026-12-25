#!/usr/bin/env python3
"""hub_portal_frames_test.py <agent> [picture|violet|exit ...]: what the headset is given from the step into the hub's
portal to the new map's first frame (vr_gatetransition.cpp, vr_shaderload.cpp).

The mock headset writes down every frame it is given (vr_mock_submits: no layer, the eyes' last images again, new eyes;
each eye's brightness), as the runtime's compositor would show it until the next. Across the change:
  - no frame without the eyes (a runtime shows black for one, and goes on showing it while the load blocks);
  - no eye black (the portal's ways: an exit is black on purpose);
  - never longer without a new frame than `longest` ms: SteamVR and Virtual Desktop put their own room or a fade in
    front of a game that sends nothing for long.
Drawn, in real time. Ends "hub_portal_frames_test: N passed, M failed".
"""
import re
import sys
from pathlib import Path

import qvrtest

LONGEST = 350.0  # ms between two frames, at most (one step of a load that can't be cut runs up to about 250)
STEP = "vr_gate_step go changelevel start"
HUB = "vr_activestartpaknameidx 0;map vrstart;wait90;"
WAYS = {
    # (the arch's picture is taken by the first trip, read by the hub's second load)
    "picture": (HUB + STEP + ";wait500;" + HUB + "wait300;", STEP, "the picture"),
    "violet": (HUB, "vr_gate_step go vr_campaign_hub vrarena", "violet"),
    "exit": ("map e1m1;wait60;", "vr_gate_step go changelevel e1m2", "black"),
}


def main():
    agent = sys.argv[1] if len(sys.argv) > 1 else "round28"
    tally = qvrtest.Tally("hub_portal_frames_test")
    cache = Path(qvrtest.tree(agent)) / "scratch" / "hub_portal_frames_cache"  # (a folder a way: with no picture, the violet)
    for way in WAYS:
        (cache / way).mkdir(parents=True, exist_ok=True)
    for way in sys.argv[2:] or WAYS:
        before, step, cover = WAYS[way]
        out = qvrtest.run_sh(agent, ["-Script", "developer 1;vr_log_flush_frames 1;vr_cache_dir %s;%svr_mock_submits 1;%s;wait500;"
                                 "vr_mock_submits 0;quit" % ((cache / way).as_posix(), before, step),
                          "-Draw", "-RealTime", "-Timeout", "240", "-Filter", "gate transition|mock submit|rror"])
        steps = re.findall(r"gate transition: stepping in \((.*?)\)", out)
        tally.check(steps and steps[-1] == cover, "%s: stepped in, %s (%s)" % (way, cover, steps))
        rows = [(float(at), float(gap), kind, int(left), int(right)) for at, gap, kind, left, right in re.findall(
            r"mock submit: ([\d.]+) ms, ([\d.]+) after the last, (\w+), brightness (\d+) (\d+)", out)]
        if not tally.check(len(rows) > 60, "%s: %d frames written down" % (way, len(rows))):
            continue
        empty = [r for r in rows if r[2] in ("empty", "panel")]
        tally.check(not empty, "%s: no frame without the eyes (%d: %s)" % (way, len(empty), empty[:3]))
        if cover != "black":
            dark = [r for r in rows if r[2] in ("held", "eyes") and min(r[3], r[4]) < 3]
            tally.check(not dark, "%s: no eye black (%d: %s)" % (way, len(dark), dark[:3]))
        shown = 0.0  # the longest a frame without the eyes stood
        for this, after in zip(rows, rows[1:]):
            if this[2] in ("empty", "panel"):
                shown = max(shown, after[1])
        longest, at = max((r[1], i) for i, r in enumerate(rows))
        tally.check(longest < LONGEST, "%s: a new frame every %.0f ms at the longest (black shown for %.0f ms), %d held" %
                    (way, longest, shown, sum(r[2] == "held" for r in rows)))
        print("   round the longest: %s" % [r[:3] for r in rows[max(at - 4, 0):at + 4]])
    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main())
