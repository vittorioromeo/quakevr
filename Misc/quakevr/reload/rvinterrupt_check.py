"""rvinterrupt_check.py <log> <tag>: rvinterrupt_test.sh's cycles: the counter after the interrupted reload equals the rounds
fired before the first click. Prints one PASS/FAIL line per cycle (and a FAIL if the run never reached its end line)."""
import re
import sys

STEP_MAX = 10.5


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
            cur = {"n": m.group(1), "clip": None, "pulls": False, "fired": 0, "stop": False, "how": "", "turns": []}
            cycles.append(cur)
            continue
        if cur is None:
            continue
        # rveject: the line-up's turn (VR_Revolver_LineUp's "turning X deg", then SpinStep's "Y deg to go" a frame)
        m = re.search(r"revolver: lined up .*turning (-?[\d.]+) deg", line)
        if m:
            cur["turns"].append([float(m.group(1))])
            continue
        m = re.search(r"revolver: line-up turn: (-?[\d.]+) deg to go", line)
        if m:
            if cur["turns"] and cur["turns"][-1][-1] != 0.0:
                cur["turns"][-1].append(float(m.group(1)))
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
        # Each line-up turn drawn, never snapped: it ends at 0, no frame's step over STEP_MAX (180 deg in 0.25 s at
        # 72 fps: 10 a frame, vr_revolver_lineup_turn_time's default), so up to 180 deg takes up to 18 frames.
        turns = []
        for t in c["turns"]:
            steps = [abs(a - b) for a, b in zip(t, t[1:])]
            smooth = t[0] == 0.0 or (len(t) > 1 and t[-1] == 0.0 and max(steps) <= STEP_MAX)
            ok = ok and smooth
            turns.append(f"{t[0]:.0f} deg in {len(t) - 1} frames{'' if smooth else ' SNAPPED'}")
        print(f"{'PASS' if ok else 'FAIL'} {tag}: shot {c['n']} frames in ({c['how'] or 'no reload line'}): "
              f"counter {c['clip']}, {c['fired']} fired before the click; turns: {', '.join(turns) or 'none'}")
    if not ended or not cycles:
        print(f"FAIL {tag}: the run reached its end line ({len(cycles)} cycles)")


main()
