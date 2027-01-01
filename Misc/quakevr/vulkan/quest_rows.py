#!/usr/bin/env python3
"""quest_rows.py -- are an eye's last rows drawn at every render scale on a Quest? (archive/vulkan/CONTINUATION.md, "An older frame's rows")

  python quest_rows.py script <out.txt>    the game's commands: each height drawn over two different older pictures, an eye shot of each
  python quest_rows.py judge <folder>...   the folders with those eye shots: rows that differ between the two weren't drawn

The app must have the game's tests in (QVR_ANDROID_TESTS=1). Rows not drawn are a sharp step over the whole width down to the last
row; the hands moving between the two shots differ in a part of the width only."""
import glob
import sys

SCALES = [n / 1000 for n in range(500, 1000, 8)] + [0.550, 0.999]
SPOTS = ("setpos 1312 1150 -240 0 270 0", "setpos 544 700 40 0 90 0")
FIRST = ("developer 1;vr_debug_head_pose 1;vr_debug_hands_front 1;vr_mirror_hz 0;con_notifytime 0;sv_autosave 0;vr_tips 0;"
         "vr_preset_revert_fps 0;vr_standalone_preset 0;wait20;vr_dynres 0;vr_stereo_single 1;vr_eye_subimage 1;vr_upscale 0;"
         "vr_xr_foveation 2;map e1m1;god 1;notarget 1;wait60")


def script(path):
    s = FIRST
    for n in SCALES:
        for spot in SPOTS:
            s += ";vr_render_scale 1;%s;wait8;setpos 480 -352 88 0 90 0;vr_render_scale %.3f;wait8;vr_eyeshot 3;wait4" % (spot, n)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(s + ";echo QAB SHOT end;wait30")


def judge(folder):
    import numpy as np
    from PIL import Image
    found, sizes, pairs = [], set(), 0
    for side in "LR":
        eye = sorted(glob.glob("%s/*_%s.png" % (folder, side)))
        if not eye or len(eye) % 2:
            sys.exit("quest_rows.py: %d pictures of the eye %s in %s: not pairs" % (len(eye), side, folder))
        for first, second in zip(eye[::2], eye[1::2]):
            a, b = (np.asarray(Image.open(p).convert("RGB")).astype(float) for p in (first, second))
            if a.shape != b.shape:
                sys.exit("quest_rows.py: %s and %s are of two sizes" % (first, second))
            h = a.shape[0]
            pairs += 1
            sizes.add(h)
            differs = (np.abs(a - b).max(axis=2) > 5).mean(axis=1)  # the share of a row's pixels
            best = max(range(h - 40, h), key=lambda y: differs[y:].min() - differs[y - 4:y].max())
            if differs[best:].min() - differs[best - 4:best].max() > 0.25:
                found.append("  height %d, eye %s: not drawn from row %d" % (h, side, best))
    print("%s: %d pairs, %d heights, %d with rows not drawn" % (folder, pairs, len(sizes), len(found)))
    print("\n".join(sorted(found)), end="\n" if found else "")
    return bool(found)


if __name__ == "__main__":
    if len(sys.argv) == 3 and sys.argv[1] == "script":
        script(sys.argv[2])
    elif len(sys.argv) > 2 and sys.argv[1] == "judge":
        sys.exit(1 if any([judge(f) for f in sys.argv[2:]]) else 0)
    else:
        sys.exit(__doc__)
