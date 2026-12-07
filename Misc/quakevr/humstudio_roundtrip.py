"""humstudio_roundtrip.py <agent> -- the Texture Studio's Save round trip (vr_humstudio.cpp save_f; vr_humlook.cpp
loadMasks / saveMasks; archive/ROUND26.md "texstudio", "clothhue2"), headless, fast mode, on `map start`.

Two passes, each on copies in the tree's quakevr/ (humlook_rt.txt, humlook_rt_masks.txt; vr_humlook_file and
vr_humlook_masks_file point the game at them, never at the shipped files):
  1. shipped:  the shipped table and masks read (vr_humlook_reload) and saved (vr_humstudio_save) with the Player Body
               lined up (its skin's mask read): both files come back byte-identical (his file kept as it was: no player
               rows added while they are the built-in ones).
  2. painted:  the masks with Player Body paint lines added (progs/vrbody, key player, 256 x 1024: clothes and never
               texels, in the saver's own form) on the first skin the shipped file paints nothing on (his own paint lines
               are merged with any added to a skin he painted: not the same bytes): read, applied (vr_humlook_info's
               clothes count for that mask differs from pass 1's by what they paint), and saved back byte-identical.
Both passes line up and read that skin.
The copies are moved to scratch/ afterwards (never deleted). Ends on "humstudio_roundtrip: N passed, M failed";
exits 1 on a failure.
"""
import os
import re
import shutil
import sys

import qvrtest

AGENT = sys.argv[1] if len(sys.argv) > 1 else sys.exit("usage: humstudio_roundtrip.py <agent>")
TREE = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
QVR = os.path.join(TREE, "quakevr")
SCRATCH = os.path.join(TREE, "scratch")
TABLE, MASKS = "humlook_rt.txt", "humlook_rt_masks.txt"
PAINT = ("paint progs/vrbody %d player 256 1024 clothes 1000-1010 5000\n"
         "paint progs/vrbody %d player 256 1024 never 2000-2003\n")

tally = qvrtest.Tally("humstudio_roundtrip")
check = tally.check


def read(path):
    with open(path, "rb") as f:
        return f.read()


def run_pass(name, masks_in, skin):
    table_in = read(os.path.join(QVR, "humlook.txt"))
    with open(os.path.join(QVR, TABLE), "wb") as f:
        f.write(table_in)
    with open(os.path.join(QVR, MASKS), "wb") as f:
        f.write(masks_in)
    script = ("map start;wait30;vr_humlook_file %s;vr_humlook_masks_file %s;vr_humlook_reload;vr_humstudio_kind 6;"
              "vr_humstudio_bodyskin %d;vr_humstudio_lineup;wait10;vr_humlook_info;vr_humstudio_save;vr_humstudio_kind 0;"
              "vr_humlook_file humlook.txt;vr_humlook_masks_file humlook_masks.txt" % (TABLE, MASKS, skin))
    out = qvrtest.run_sh(AGENT, ["-Script", script, "-QuitOn", "humstudio: .* saved",
                                 "-Filter", "humstudio:|mask progs/vrbody skin %d |rror" % skin, "-Timeout", "240"],
                       timeout=400)
    saved = re.search(r"humstudio: \S+ saved, \S+ saved", out) is not None
    check(saved, "%s: saved (%s)" % (name, "both files" if saved else out.strip().splitlines()[-3:]))
    m = re.search(r"mask progs/vrbody skin %d \(player\): 256x1024, [^,]+, clothes (\d+)" % skin, out)
    clothes = int(m.group(1)) if m else -1
    check(clothes > 0, "%s: the Player Body's mask read (skin %d: %d clothes texels)" % (name, skin, clothes))
    check(read(os.path.join(QVR, TABLE)) == table_in, "%s: the table saved byte-identical" % name)
    masks_out = read(os.path.join(QVR, MASKS))
    same = masks_out == masks_in
    if not same:
        a, b = masks_in.decode().splitlines(), masks_out.decode().splitlines()
        diff = [l for l in b if l not in a][:3] + ["-" + l for l in a if l not in b][:3]
        print("humstudio_roundtrip:   differs: %s" % diff)
    check(same, "%s: the masks saved byte-identical (%d bytes)" % (name, len(masks_out)))
    return clothes


shipped = read(os.path.join(QVR, "humlook_masks.txt"))
painted = set(int(l.split()[2]) for l in shipped.decode().splitlines() if l.startswith("paint progs/vrbody "))
skin = next(k for k in range(16) if k not in painted and
            os.path.exists(os.path.join(QVR, "progs", "vrbody_%02d_00.tga" % k)))
print("humstudio_roundtrip: painting skin %d (his file paints skins %s)" % (skin, sorted(painted)))
c1 = run_pass("shipped", shipped, skin)
c2 = run_pass("painted", shipped + (PAINT % (skin, skin)).encode(), skin)
# (clothes 1000-1010 and 5000: 12 texels made clothes, never 2000-2003: 4 left; the count moves by what was not so)
check(c1 > 0 and c2 > 0 and c1 != c2, "painted: the Player Body's paint applied (clothes %d -> %d)" % (c1, c2))
for name in (TABLE, MASKS):
    if os.path.exists(os.path.join(QVR, name)):
        shutil.move(os.path.join(QVR, name), os.path.join(SCRATCH, "rt_" + name))
sys.exit(tally.verdict())
