"""flatinterrupt_check.py <dir> <case...> -- flatinterrupt_test.sh's verdict: each action pressed mid procedural reload
against the matrix (docs/vr-port/archive/ROUND26.md, flatfix): `cancel` the reload is interrupted (and the action happens: its own
check), `keep` the reload goes on (to full, or still loading 90 frames on).
Each case's facts are printed (one line), then PASS/FAIL lines and "flatinterrupt: N passed, M failed"."""
import os
import re
import sys

# case: (the reload, the action's own sign in the log (a regex after "fint: <case> action"), what must not happen)
MATRIX = {
    "fire": ("cancel", r"main hand cancelled \(fired", None),
    "ads": ("cancel", r"flatsight: ironsight on", r"flatplay: off punch"),
    "adstoggle": ("cancel", r"flatsight: ironsight on", r"flatplay: off punch"),
    "punch": ("cancel", r"flatplay: \w+ punch \(V", None),
    "kick": ("cancel", r"a quick melee \(a shove\)|flatkick", None),
    "shove": ("cancel", r"a quick melee", None),
    "swap": ("cancel", r"flatroute: \d+ \(main weapon -?\d+ thing \d+, off weapon [1-9]", None),
    "grenade": ("cancel", r"flatgren|grenade", None),
    "throw": ("cancel", r"flatthrow", r"dropped [1-9]"),
    "holster": ("cancel", r"flatroute: \d+ \(main weapon (-1|0) ", None),
    "wheel": ("cancel", r"the free hand took something else|cancelled", None),
    "toolgun": ("cancel", r"the weapon changed|cancelled", None),
    "grab": ("cancel", r"flatgrab|force grab", None),
    "attach": ("cancel", r"attach", None),
    "sprint": ("keep", None, None),
    "jump": ("keep", None, None),
    "crouch": ("keep", None, None),
    "use": ("keep", None, None),
}

CANCEL = re.compile(r"flat proc reload: main hand cancelled \(([^;)]*)")
DONE = re.compile(r"flat proc reload: main hand done")


def main():
    folder = sys.argv[1]
    passed = failed = 0

    def check(ok, what):
        nonlocal passed, failed
        print(("PASS " if ok else "FAIL ") + what)
        if ok:
            passed += 1
        else:
            failed += 1

    for case in sys.argv[2:]:
        path = os.path.join(folder, case + ".log")
        try:
            with open(path, encoding="utf-8", errors="replace") as f:
                text = f.read()
        except OSError:
            check(False, "%s: no log" % case)
            continue
        start = text.find("fint: %s action" % case)
        after = text[start:] if start >= 0 else ""
        ended = ("fint: %s end" % case) in text
        cancel = CANCEL.search(after)
        done = DONE.search(after) is not None
        route = re.search(r"flatroute: .*", after)
        print("%s: %s; route: %s" % (case, ("cancelled (%s)" % cancel.group(1)) if cancel else ("done" if done else "still loading"),
                                     route.group(0)[:120] if route else "-"))
        want, sign, never = MATRIX.get(case, ("keep", None, None))
        check(start >= 0 and ended, "%s: the run reached its action and its end" % case)
        if want == "cancel":
            check(cancel is not None, "%s: the reload interrupted" % case)
        else:
            check(cancel is None, "%s: the reload not interrupted" % case)
        if sign:
            check(re.search(sign, after) is not None, "%s: the action happened (%s)" % (case, sign))
        if never:
            check(re.search(never, after) is None, "%s: never %s" % (case, never))
    print("flatinterrupt: %d passed, %d failed" % (passed, failed))


main()
