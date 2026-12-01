"""stereo_single_still.py [--left F] two1.png two2.png ... single.png

stereo_single_es_test.sh's hub case (questopt6f): the pixels where every two-pass shot of a paused scene agrees (the
still ones: the hub's water moves while paused) compared with the single-pass shot (the last). With --left F, only the
image's leftmost part F of its width. Prints "<differing> of <still> still pixels".
"""
import sys

sys.path.insert(0, __file__.rsplit("/", 1)[0].rsplit("\\", 1)[0])
from pixdiff_ab import read_png  # noqa: E402


def main():
    args = sys.argv[1:]
    left = 1.0
    if args[:1] == ["--left"]:
        left, args = float(args[1]), args[2:]
    w, h, single = read_png(args[-1])
    twos = [read_png(p)[2] for p in args[:-1]]
    if any(len(t) != len(single) for t in twos):
        print("-1 of 0 still pixels (sizes differ)")
        return
    cols = int(w * left)
    still = differ = 0
    first, rest = twos[0], twos[1:]
    for y in range(h):
        row = y * w * 3
        for x in range(cols):
            i = row + x * 3
            px = first[i:i + 3]
            if all(t[i:i + 3] == px for t in rest):
                still += 1
                if single[i:i + 3] != px:
                    differ += 1
    print("%d of %d still pixels" % (differ, still))


main()
