"""Placement commands follow their originating local seat, even in reverse order."""
import re
import sys

import qvrtest


def main(agent):
    script = ("deathmatch 0;coop 1;maxplayers 4;map vrropes;wait90;seat_mockpad 0 1;seat_join 0;wait160;"
              "seat 1 setpos -200 -300 24 0 90 0;seat 2 setpos 200 -300 24 0 90 0;wait60;"
              "seat 2 vr_rope_spawn 0 128;seat 2 vr_brush_here 32 32;wait10;"
              "seat 1 vr_rope_spawn 0 128;seat 1 vr_brush_here 32 32;wait30;echo PLACEMENT_DONE")
    output = qvrtest.run_sh(agent, ["-ExtraArgs", "-flatscreenmode -noudp", "-Script", script,
                                  "-Timeout", "120", "-QuitOn", "PLACEMENT_DONE",
                                  "-Filter", "rope_spawn:|brush:|PLACEMENT_DONE|Host_Error|Sys_Error"], timeout=150)
    if "PLACEMENT_DONE" not in output or "Host_Error" in output or "Sys_Error" in output:
        raise SystemExit(output)
    tally = qvrtest.Tally("seat_placement_test")
    ropes = re.findall(r"vr_rope_spawn: \d+ rope, 128 long, top (-?\d+) ", output)
    boxes = re.findall(r"brush: made \d+ \(entity \d+\) at (-?\d+) ", output)
    tally.check(ropes == ["200", "-200"], f"rope above each caller's lane {ropes}")
    tally.check(boxes == ["184", "-216"], f"32-unit brush centred on each caller's lane {boxes}")
    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
