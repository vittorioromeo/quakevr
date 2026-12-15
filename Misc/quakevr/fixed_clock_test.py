"""Replay the same fixed-clock inputs at two display rates, then with deterministic jitter."""
import re
import sys

import qvrtest


def main(agent):
    script = ("vr_fixed_frames 1; host_maxfps 200; map e1m1; wait90;"
              "host_tickstats reset;wait144;host_tickstats;vr_fixed_frames_rate 120;wait60;"
              "host_tickstats reset;wait144;host_tickstats;vr_fixed_frames_jitter 0.3;vr_fixed_frames_stutter 15;wait60;"
              "host_tickstats reset;wait144;host_tickstats;echo TICKSDONE")
    output = qvrtest.run_sh(agent, ["-ExtraArgs", "-flatscreenmode -noudp", "-Script", script,
                                  "-Timeout", "120", "-QuitOn", "TICKSDONE",
                                  "-Filter", "ticks:|TICKSDONE|Host_Error|Sys_Error"], timeout=150)
    if "TICKSDONE" not in output or "Host_Error" in output or "Sys_Error" in output:
        raise SystemExit(output)
    tally = qvrtest.Tally("fixed_clock_test")
    totals = re.findall(r"ticks: (\d+) frames in ([\d.]+) s .*?, (\d+) ticks:", output)
    distribution = re.findall(r"ticks: frames with .*? ticks: ([\d ]+);", output)
    tally.check(totals == [("144", "2.000", "144"), ("240", "2.000", "144"), ("232", "2.063", "148")],
                f"frames, elapsed time and ticks at 72 Hz, 120 Hz and 120 Hz with stutter {totals}")
    tally.check(distribution == ["0 144 0 0 0", "96 144 0 0 0", "88 140 4 0 0"],
                f"ticks per frame including catch-up {distribution}")
    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
