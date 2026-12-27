#!/usr/bin/env python3
"""limbstream_test.py <agent> [cases...] -- the blood pouring out of a cut-off limb's own cut end (vr_stumpjet.cpp; ROUND30.md
"limbstream"), looked at with vr_limb_streams: it starts within a unit of the limb as drawn, at its end (nothing of the limb to
speak of before it), and leaves pointing out of it; with limbrip_test.py's hands and one game a case.

  arm, leg, head   torn off a zombie and held.   knight  a knight's arm (one rigid piece) with Quad Damage.
  thrown           a zombie's arm torn off, swung and let go of: at its end in the air too.
  cut              a grunt's corpse: a forearm, a shin, an arm, a leg and its head cut off by a sword (vr_test_cut), lying about.
  ends             the arm's stream is over when its time is (vr_limbs_end_stream_time 2).
  off              vr_gore 0, vr_gore_streams 0 and vr_limbs_end_fountain 0: none.
  most             12 limbs cut off at once: 8 bleed at most, and what they cost.
"""
import re
import sys

ONLY, sys.argv[2:] = sys.argv[2:], []
import limbrip_test as lr  # noqa: E402
from raggrab_test import bad, qvrtest  # noqa: E402

lr.rg.FILTER += "|limb stream"
TALLY = qvrtest.Tally("limbstream")
LOOK = re.compile(r"limb stream (\d+) (\S+): strength ([\d.]+), (\d+) points, starts ([\d.]+) units off the limb, the limb ([\d.]+) behind it "
                  r"and ([\d.]+) before it, ([\d.]+) units/s, along the way out (-?[\d.]+), lands (\d)")
LOOKS = [(lr.HELD + t, "cmd vr_limb_streams") for t in (0.4, 0.8, 1.5, 2.5, 4.0)]


def looks(flat):
    return [(m[1], m[2], *map(float, m.groups()[2:])) for m in LOOK.finditer(flat)]


def check(name, flat, kinds=1, least=4):
    # (8 units before it: a thigh is cut aslant, its rim stands 7.3 past the cut's middle)
    got = looks(flat)
    models = {g[1] for g in got}
    off = max((g[4] for g in got), default=99)
    before = max((g[6] for g in got), default=99)
    behind = min((g[5] for g in got), default=0)
    way = min((g[8] for g in got if g[3] > 0 and g[2] > 0.05), default=-1)
    TALLY.check(len(got) >= least and len(models) >= kinds and off <= 1 and before <= 8 and behind > before and way > 0.85 and not bad(flat),
                f"{name}: {len(got)} looks at {len(models)} kinds of limb, the blood starts {off:.2f} units off it at most, {before:.1f} of the limb "
                f"before it at most and {behind:.1f} behind it at least, along the way out {way:.2f} at least, strongest "
                f"{max((g[2] for g in got), default=0):.2f}, errors {bad(flat)}")
    return got


def held(name, mon, part, way, extra=""):
    return lr.go("stream_" + name, mon, lr.pull({"main": part}, {"main": way}, 0.15) + LOOKS, extra, wait=420)


def case_arm():
    got = check("a zombie's arm in the hand", held("arm", lr.ZOMBIE, lr.ARM, lr.YANK))
    TALLY.check(len(got) > 2 and got[0][2] > got[-1][2] > 0, f"it weakens: {[g[2] for g in got]}")


def case_leg():
    check("its leg", held("leg", lr.ZOMBIE, lr.SHIN, (0.2, -0.05, 0.9)))


def case_head():
    check("its head", held("head", lr.ZOMBIE, lr.HEAD, (0.1, 0.75, 0.5)))


def case_knight():
    check("a knight's arm", held("knight", 5, "arm_l", lr.YANK, lr.QUAD))


def case_thrown():
    t = lr.HELD + 0.8
    keys = lr.HARD + [lr.go_rel(t, "main", lr.YANK), lr.go_rel(t + 0.25, "main", (0.5, 0.75, -0.6)), (t + 0.25, "cmd -grabmain")]
    keys += [(t + 0.25 + 0.08 * i, "cmd vr_limb_streams") for i in range(1, 12)]
    check("a zombie's arm thrown", lr.go("stream_thrown", lr.ZOMBIE, keys, wait=420), least=8)


def lying(cuts, extra=""):
    cut = "".join(f"vr_test_cut {c + 10};wait30;vr_limb_streams;" for c in cuts)
    return lr.rg.run("stream_cut", "sv_random_seed 7;map vrfiringrange;wait20;god;notarget;developer 1;vr_test_spawn 0;vr_test_spawn_dist 90;"
                     f"vr_test_spawn_dead 1;impulse 241;wait60;{extra}{cut}wait60;vr_limb_streams;toggleconsole;quit")


def case_cut():
    check("a grunt's corpse cut apart", lying((6, 7, 2, 4, 8)), kinds=5, least=12)


def case_ends():
    flat = lr.go("stream_ends", lr.ZOMBIE, lr.HARD + LOOKS, "tune vr_limbs_end_stream_time 2", wait=420)
    got = re.findall(r"limb streams: (\d+)", flat)
    TALLY.check(len(got) >= 5 and got[0] == "1" and got[-1] == "0" and not bad(flat), f"a stream of 2 s: {got} pouring at the looks")


def case_off():
    for off in ("vr_gore 0", "vr_gore_streams 0", "vr_limbs_end_fountain 0"):
        flat = lying((2,), off + ";")
        TALLY.check("cut off by" in flat and "limb streams: 0" in flat and not looks(flat) and not bad(flat), f"{off}: {len(looks(flat))} limbs pouring")


def case_most():
    flat = lr.rg.run("stream_most", "sv_random_seed 7;map vrfiringrange;wait20;god;notarget;developer 1;vr_test_spawn_dist 90;impulse 241;wait30;"
                     "vr_limbs_max 12;vr_limb_test 11;wait5;vr_limb_streams;wait60;vr_limb_streams;wait60;vr_limb_streams;toggleconsole;quit")
    got = [(int(n), float(us)) for n, us in re.findall(r"limb streams: (\d+), all jets ([\d.]+) us", flat)]
    TALLY.check(got and max(n for n, _ in got) == 8 and got[-1][1] < 100 and not bad(flat), f"a dozen and more cut off: (bleeding, us a frame) {got}")


def main():
    TALLY.reset()
    for c in ONLY or [n[5:] for n in list(globals()) if n.startswith("case_")]:
        globals()["case_" + c]()
    return TALLY.verdict()


if __name__ == "__main__":
    sys.exit(lr.rg.testbatch.two_pass(lr.rg.AGENT, "limbstream_test", main))
