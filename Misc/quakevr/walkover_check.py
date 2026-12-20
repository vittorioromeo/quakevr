"""walkover_check.py <log> <mode> -- the checks of walkover_test.sh's log: each case's reports of the hands and the nails."""
import re
import sys

path, mode = sys.argv[1], sys.argv[2]
passed = failed = 0


def check(ok, what):
    global passed, failed
    print("%s %s: %s" % ("PASS" if ok else "FAIL", mode, what))
    if ok:
        passed += 1
    else:
        failed += 1


# The log's parts, by their "walkover: <case> ..." lines: the lines of each.
parts = {}
now = None
for l in open(path, encoding="utf-8", errors="replace").read().splitlines():
    m = re.match(r"walkover: (.+?)\s*$", l)
    if m:
        now = parts.setdefault(m.group(1), [])
    elif now is not None and now and not re.match(r"weapon|You got|ammo_nails|flat |exit=|Host|Unknown", l):
        now[-1] += l  # (the console's line, wrapped)
    elif now is not None:
        now.append(l)
check("end" in parts, "the run reached its end")


def state(part):
    """The last report of a part: (the main hand's weapon, the off hand's, the holsters', the nails with the hands' clips').
    Co-op has no weaponinst line (None for the holsters, the nails without the clips')."""
    lines = parts.get(part, [])
    if not any(l.startswith("ammo_nails") for l in lines):
        return None
    nails = int([l for l in lines if l.startswith("ammo_nails")][-1].split()[1])
    inst = [l for l in lines if l.startswith("weaponinst: main")]
    if inst:
        held = inst[-1].split(" | ")
        hands = [re.search(r"weapon (\d+) #\d+ clip\s+(-?\d+)", h) for h in held[:2]]
        nails += sum(int(h.group(2)) for h in hands if h and int(h.group(1)) == 6)
        stow = tuple(re.sub(r"\s*#\d+", "", h).strip() for h in held[2:] if h.startswith("holster"))
        return int(hands[0].group(1)) if hands[0] else 0, int(hands[1].group(1)) if hands[1] else 0, stow, nails
    # (an edict's zero fields aren't printed: only this report's lines, after the one before it)
    last = len(lines) - 1 - [l.startswith("ammo_nails") for l in lines][::-1].index(True)
    prev = max([i for i in range(last) if lines[i].startswith("ammo_nails")], default=-1)
    wid = {m.group(1): int(float(m.group(2))) for m in (re.match(r"(weapon2?)\s+([\d.]+)", l) for l in lines[prev + 1:]) if m}
    return wid.get("weapon", 0), wid.get("weapon2", 0), None, nails


def got(part):
    return sum(l.startswith("You got") for l in parts.get(part, []))


s = state("take")
check(s is not None and s[:2] == (6, 0) and got("take") == 1, "both hands empty: the nail gun in the main hand alone (%s)" % (s,))
check(s is not None and s[3] == 40, "its 30 nails with his 10 (%s)" % (s and s[3]))
a, b = state("off"), state("off walked")
check(a and b and a[0] == b[0] != 0 and a[1] == 0 and b[1] == 6 and got("off walked") == 1,
      "the main hand full: in the off hand, the main hand's as it was (%s, then %s)" % (a, b))
a, b = state("full"), state("full walked")
check(a and b and a[0] and a[1] and a == b and got("full walked") == 0,
      "both hands full: nothing in a hand or a holster, no ammo, no line (%s, then %s)" % (a, b))
b = state("full emptied")
check(b is not None and b[0] == 6 and got("full emptied") == 1, "and the weapon was still there for an emptied hand (%s)" % (b,))
a, b = state("freed"), state("freed let go")
check(a and b and got("freed") == 0 and b[0] == 6 and got("freed let go") == 1,
      "standing in it with both hands full, then one empty: taken (%s, then %s)" % (a, b))
s = state("objects")
check(s is not None and s[:2] == (0, 0) and s[3] == 10 and got("objects") == 0, "Objects: walking over it leaves it, as before (%s)" % (s,))
a, b = state("coop"), state("coop again")
check(a and b and a[:2] == (6, 0) and a[3] == 16 and got("coop") == 1, "co-op: taken (%s)" % (a,))
check(a and b and a == b and got("coop again") == 0, "co-op: owned already, the one that stays gives nothing more (%s)" % (b,))
b = state("coop emptied")
check(b is not None and b[:2] == (0, 0) and got("coop emptied") == 0, "co-op: nor with the hand emptied, the weapon his (%s)" % (b,))
a, b = state("dropped"), state("dropped let go")
check(a and b and a[0] == 6 and b[:2] == (0, 0) and got("dropped let go") == 0, "let go of, it is not sucked back in (%s, then %s)" % (a, b))
print("walkover_check %s: %d passed, %d failed" % (mode, passed, failed))
