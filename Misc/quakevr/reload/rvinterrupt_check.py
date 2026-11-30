"""rvinterrupt_check.py <log> <tag>: rvinterrupt_test.sh's cycles: the counter after the interrupted reload equals the rounds
fired before the first click. Prints one PASS/FAIL line per cycle (and a FAIL if the run never reached its end line)."""
import re
import sys


def main():
    path, tag = sys.argv[1], sys.argv[2]
    cycles = []
    cur = None
    ended = False
    for line in open(path, encoding="utf-8", errors="replace"):
        line = line.strip()
        if "rvint: end" in line:
            ended = True
            continue
        m = re.search(r"rvint: cycle (\d+)", line)
        if m:
            cur = {"n": m.group(1), "clip": None, "pulls": False, "fired": 0, "stop": False, "how": ""}
            cycles.append(cur)
            continue
        if cur is None:
            continue
        if not cur["pulls"]:
            if "cancelled" in line or "done (" in line:
                cur["how"] = re.sub(r".*hand (cancelled|done) \(([^;]*);.*", r"\1 (\2)", line)
            m = re.search(r"flathud: right hand: .*clip (\d+)/", line)
            if m:
                cur["clip"] = int(m.group(1))
            elif "rvint: pulls" in line:
                cur["pulls"] = True
            continue
        if cur["stop"]:
            continue
        if "revolver: hand 1 fired" in line:
            cur["fired"] += 1
        elif "click" in line or "fired empty" in line:
            cur["stop"] = True
    for c in cycles:
        ok = c["clip"] is not None and c["clip"] == c["fired"]
        print(f"{'PASS' if ok else 'FAIL'} {tag}: shot {c['n']} frames in ({c['how'] or 'no reload line'}): "
              f"counter {c['clip']}, {c['fired']} fired before the click")
    if not ended or not cycles:
        print(f"FAIL {tag}: the run reached its end line ({len(cycles)} cycles)")


main()
