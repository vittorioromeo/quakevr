"""mantledrawn_frames.py <log>: sums up a run's "climbdrawnframe:" lines (vr_climb_debug_drawn 2) for mantledrawn_test.sh's
take cases, up to the replay's end (its "vr_motion_play:" line: the mock's hands jump back to their rest then). Prints
  takestats: holds <n> landing <cm> settled <cm> step <units>
landing: the deepest the drawn fist, weapon or forearm was in the level in a hold's first LAND frames (the hand as it
took hold, on its way out of what it came down into); settled: the deepest after them, to the take's end; step: the
drawn hand's largest step in a frame against its controller."""
import sys

LAND = 5


def main():
    held = {}
    last = {}
    holds = 0
    landing = settled = step = 0.0
    for l in open(sys.argv[1], errors="replace"):
        if l.startswith("vr_motion_play:"):
            break
        if not l.startswith("climbdrawnframe:"):
            continue
        w = l.split()
        hand, holding = w[1], w[2] == "holds"
        deep = max(float(w[w.index("fist") + 1]), float(w[w.index("gun") + 1]), float(w[w.index("arm") + 1]))
        off = tuple(float(x) for x in l.split("from its controller")[1].split()[:3])
        if holding and held.get(hand, -1) < 0:
            held[hand] = 0
            holds += 1
        elif holding:
            held[hand] += 1
        elif hand in held:
            held[hand] = LAND if held[hand] >= 0 else held[hand]  # (let go: no landing any more)
            if deep == 0.0 and off == (0.0, 0.0, 0.0):
                held[hand] = -1
        if hand in last:
            step = max(step, sum((a - b) ** 2 for a, b in zip(off, last[hand])) ** 0.5)
        last[hand] = off
        if holding and held[hand] < LAND:
            landing = max(landing, deep)
        else:
            settled = max(settled, deep)
    print("takestats: holds %d landing %.1f settled %.1f step %.2f" % (holds, landing, settled, step))


if __name__ == "__main__":
    main()
