"""mantledrawn_cut.py <take.csv> <t0> <t1> <out.csv>: a stretch of a motion take (a voice note's instant replay) as a take
of its own: the header, the columns and the frames from the first one at or after <t0> where the player stands on the
ground, to <t1>; `frame` and `t` start again at 0. For mantledrawn_test.sh: his notes' takes begin with scene buttons
(a setpos a replay cannot follow), so each mantle is replayed from just before it (ROUND28 "vrfeel2")."""
import sys


def main():
    src, t0, t1, out = sys.argv[1], float(sys.argv[2]), float(sys.argv[3]), sys.argv[4]
    with open(src, newline="") as f:
        lines = f.read().split("\n")
    head = [l for l in lines if l.startswith("#")]
    body = [l for l in lines if l and not l.startswith("#")]
    cols = body[0].rstrip("\r").split(",")
    it, ifr, ig = cols.index("t"), cols.index("frame"), cols.index("sv_onground")
    kept = []
    for l in body[1:]:
        c = l.rstrip("\r").split(",")
        t = float(c[it])
        if t > t1:
            break
        if not kept and (t < t0 or c[ig] != "1"):
            continue
        kept.append(c)
    base = float(kept[0][it])
    for n, c in enumerate(kept):
        c[ifr] = str(n)
        c[it] = "%.5f" % (float(c[it]) - base)
    with open(out, "w", newline="\n") as f:
        f.write("\n".join(h.rstrip("\r") for h in head) + "\n" + ",".join(cols) + "\n" + "\n".join(",".join(c) for c in kept) + "\n")
    print("%s: %d frames from t %.2f" % (out, len(kept), base))


if __name__ == "__main__":
    main()
