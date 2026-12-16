"""dualreload_check.py <dir> [mode] -- reads dualreload_test.sh's logs and prints "dualreload: N passed, M failed".

Every dual reload's end line: each gun in a hand or a holster (never "gone"), the rounds (both clips and their reserves) the
same as at the start. Per case: the matrix ends "done", each gun back in its own hand, each gun that was reloaded full;
the cuts end interrupted, their holstered gun drawn back where its hand was free; the rest as dualreload_test.sh says.
rsdual: "<case> one-handed": no frame of the plan with a hand on a two-handed grip (vr_flatreload.cpp planCheck)."""
import os
import re
import sys

END = re.compile(r"^flat dual reload: end \((?P<why>[^;]*); (?P<t>[\d.]+) s in all\): main: weapon (?P<mw>\d+) clip (?P<mc>\d+) "
                 r"(?P<mat>hand|other hand|holster \d|gone); off: weapon (?P<ow>\d+) clip (?P<oc>\d+) "
                 r"(?P<oat>hand|other hand|holster \d|gone); rounds (?P<r>\d+) of (?P<r0>\d+)")
START = re.compile(r"^flat dual reload: start \([^)]*\): main weapon \d+ clip (?P<mc>\d+) of (?P<ms>\d+), off weapon \d+ clip "
                   r"(?P<oc>\d+) of (?P<os>\d+)")


def main():
    d = sys.argv[1]
    passed = failed = 0
    rows = []

    def check(tag, ok, what):
        nonlocal passed, failed
        if ok:
            passed += 1
        else:
            failed += 1
        rows.append(f"  {'PASS' if ok else 'FAIL'} {tag}: {what}")

    for name in sorted(os.listdir(d)):
        if not name.endswith(".log"):
            continue
        tag = name[:-4]
        text = open(os.path.join(d, name), encoding="utf-8", errors="replace").read()
        # (the console wraps long lines: join a line starting in lower case to the one before)
        lines = []
        for ln in text.splitlines():
            if lines and ln and not re.match(r"^(flat|holster|fdrl_test|exit=)", ln):
                lines[-1] += ln if lines[-1].endswith(" ") else " " + ln
            else:
                lines.append(ln)
        if any(l.startswith("fdrl_test: ") and "timed out" in l for l in lines):
            check(tag, False, "timed out")
            continue
        # rsdual: through the plan (the client's FLATRELOAD_DUALPLAN bit, vr_flat_reload_debug) no frame with a hand on a
        # two-handed grip (the stance's look or turn, the grip's pin, vr_twohand's hold); a whole plan's case must see the bit.
        plan = any(l.startswith("flat dual reload: client: plan on") for l in lines)
        grip = [l for l in lines if l.startswith("flat dual reload: client: 2H grip in the plan")]
        if plan or tag.startswith("m_") or tag in ("c_menu", "c_holstermenu_busy"):
            check(tag + " one-handed", plan and not grip, grip[0][len("flat dual reload: client: "):] if grip else
                  "no 2H grip frame in the plan" if plan else "the client never saw the plan's bit")
        ends = [m for m in (END.match(l) for l in lines) if m]
        starts = [m for m in (START.match(l) for l in lines) if m]
        puts = sum(1 for l in lines if re.match(r"^flat dual reload: (main|off) hand put its gun", l))
        if tag == "c_death":
            check(tag, any(l.startswith("flat dual reload: dropped") for l in lines), "dropped on death")
            continue
        if tag == "c_nofree":
            check(tag, any(l.startswith("flat dual reload: refused") for l in lines) and not starts, "refused, nothing moved")
            continue
        if tag == "c_off":
            check(tag, any(l.startswith("flat reload: main hand done") for l in lines) and not starts, "the timed trips as before")
            continue
        if not ends:
            check(tag, False, "no end line")
            continue
        e = ends[-1]
        where = f"{e['why']}; main {e['mat']} clip {e['mc']}, off {e['oat']} clip {e['oc']}; rounds {e['r']} of {e['r0']}; {puts} put"
        ok = e["mat"] != "gone" and e["oat"] != "gone" and e["r"] == e["r0"]
        if tag in ("c_fireput", "c_fireload"):
            check(tag, bool(starts) and starts[0]["mc"] == starts[0]["oc"] == "0",
                  "both hands start empty so the interrupt cannot spend a round")
        if tag == "c_holsterdrop":  # (the player dropped the holstered gun himself: it lies on the floor, its rounds with it)
            ok = e["why"].startswith("interrupted") and e["mat"] == "hand" and e["oat"] == "gone"
        elif tag.startswith("m_") or tag in ("c_menu", "c_holstermenu_busy"):
            ok = ok and e["why"] == "done" and e["mat"] == "hand" and e["oat"] == "hand"
            if starts:
                s = starts[0]
                ok = ok and e["mc"] == s["ms"] and e["oc"] == s["os"]
                need = (s["mc"] != s["ms"]) + (s["oc"] != s["os"])
                ok = ok and puts == need
            else:
                ok = False
        elif tag == "c_fireput":
            ok = ok and e["why"] == "interrupted: fired" and e["mat"] == "hand" and e["oat"] == "hand"
        elif tag in ("c_fireload", "c_holstermenu") or tag.startswith("c_cut"):
            ok = ok and e["why"].startswith("interrupted") and e["mat"] == "hand" and e["oat"] == "hand"
        elif tag == "c_swap":
            ok = ok and e["why"].startswith("interrupted") and e["mat"] == "other hand" and e["oat"].startswith("holster")
        elif tag == "c_pickup":
            # (taken into the free hand: interrupted, the off gun stays holstered; left lying: on to the end)
            taken = any("the super shotgun taken" in l for l in lines)
            ok = ok and (e["mat"] == "hand" and e["oat"].startswith("holster") if taken else e["why"] == "done")
        elif tag == "c_level":
            ok = ok and e["why"] == "the level's end" and e["mat"] == "hand" and e["oat"] == "hand"
        check(tag, ok, where)
    print("\n".join(rows))
    print(f"dualreload: {passed} passed, {failed} failed")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
