"""The expansions' explosive boxes as loose props (ROUND26 "explobox"): python explobox_test.py <agent> [e5m1|ad ...]

  e5m1  Dimension of the Past's brush boxes (func_explode, the map's own submodels): Box3D props, met by the player's
        box where they are drawn (vr_physics_approach), taken by a mock hand and lifted, pushed by the player walking
        into one, and blown up by nails (vr_physics_fire 1: one box fewer, its blast where it lies now).
  ad    Arcane Dimensions' model box (misc_explobox under AD's rules: ad_misc_explobox) on vrtesthall: a prop, slid
        (vr_physics_fling), blown up by nails.
  hurt  vrragtriggers' box beside the player (flat play, no god): blown up by his axe, his dagger and by nails it takes the
        same health off him every way, and kills at 100 health (ROUND28 "cratefeel").

Needs the rerelease's dopa/pak0.pak (Steam's folder; the case is skipped without it). Verdict: `explobox: N passed, M failed`.
"""
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from qvrtest import Tally, run_sh, grip  # noqa: E402

AGENT = sys.argv[1] if len(sys.argv) > 1 else "dagger"
CASES = sys.argv[2:] or ["e5m1", "ad", "hurt"]
STEAM = "C:/Program Files (x86)/Steam/steamapps/common/Quake"
T = Tally("explobox")
LIST = re.compile(r"^\s+(\d+) (\S+) (-?[\d.]+) (-?[\d.]+) (-?[\d.]+) angles .* \((\w+)\)", re.M)


def pak_file(pak, name):
    """A file's bytes from a Quake pak (None if it isn't there)."""
    try:
        with open(pak, "rb") as f:
            magic, ofs, ln = struct.unpack("<4sii", f.read(12))
            f.seek(ofs)
            d = f.read(ln)
            for i in range(ln // 64):
                if d[i * 64:i * 64 + 56].split(b"\0")[0].decode("latin1") == name:
                    fo, fl = struct.unpack("<ii", d[i * 64 + 56:i * 64 + 64])
                    f.seek(fo)
                    return f.read(fl)
    except OSError:
        return None
    return None


def submodel_box(bsp, index):
    """A BSP29 submodel's (mins, maxs): the models lump (14), 64 bytes each."""
    ofs, ln = struct.unpack("<ii", bsp[4 + 14 * 8:4 + 14 * 8 + 8])
    v = struct.unpack("<6f", bsp[ofs + index * 64:ofs + index * 64 + 24])
    return v[:3], v[3:]


def lists(out):
    """Each vr_physics_list block's rows: [[(num, classname, origin, kind)]]."""
    blocks = []
    for chunk in out.split("vr_physics_list:")[1:]:
        blocks.append([(int(m.group(1)), m.group(2), tuple(float(m.group(i)) for i in (3, 4, 5)), m.group(6))
                       for m in LIST.finditer(chunk.split("\n\n")[0])])
    return blocks


def game(script, games=None, flt="vr_physics|explobox|^ +[0-9]+ [a-z_]+ -?[0-9]"):
    extra = ["-Games", games] if games else []
    return run_sh(AGENT, extra + ["-Filter", flt, "-QuitOn", "explobox: run over", "-Timeout", "240", "-Script",
                                  script + ";echo explobox: run over;wait5;toggleconsole;quit"])


def marked(cmds):
    """Commands, each vr_physics_list preceded by an echo that splits the output into its blocks."""
    return ";".join(c if not c.startswith("vr_physics_list") else "echo vr_physics_list:;" + c for c in cmds)


def case_e5m1():
    bsp = pak_file(STEAM + "/rerelease/dopa/pak0.pak", "maps/e5m1.bsp")
    if not bsp:
        print("explobox: e5m1 skipped (no rerelease dopa/pak0.pak)")
        return
    lo, hi = submodel_box(bsp, 47)  # entity 235's box, the first func_explode (32 x 32 x 32)
    mid = [(a + b) * 0.5 for a, b in zip(lo, hi)]
    side = "%.1f %.1f %.1f" % (mid[0], mid[1], hi[2] - 4)
    lift = "%.1f %.1f %.1f" % (mid[0] - 12, mid[1], hi[2] + 12)
    cmds = ["vr_campaign_select dopa", "wait30", "map e5m1", "wait60", "god", "notarget", "vr_physics_list func_explode",
            "vr_physics_approach func_explode feet",
            # taken: the hand on its top, gripped, raised 24 units
            "vr_physics_player near func_explode 180 40", "wait30", "vr_mock_hand_to main " + side, "wait10"]
    cmds += grip("main", True) + ["wait30", "vr_mock_hand_to main " + lift, "wait120", "vr_physics_list func_explode"]
    cmds += grip("main", False) + ["wait120", "vr_physics_list func_explode",
            # pushed: the player walks into it from 60 units off
            "vr_physics_player near func_explode 180 60", "wait30", "+forward", "wait90", "-forward", "wait90",
            "vr_physics_list func_explode",
            # shot: three nails at the nearest solid prop's middle
            "vr_physics_player near func_explode 180 80", "wait20", "vr_physics_fire 1", "wait10", "vr_physics_fire 1",
            "wait10", "vr_physics_fire 1", "wait60", "vr_physics_list func_explode"]
    out = game(marked(cmds))
    b = lists(out)
    if not T.check(len(b) == 5, "e5m1: five vr_physics_list blocks (got %d)" % len(b)):
        print(out[-3000:])
        return
    first = {n: (o, k) for n, c, o, k in b[0]}
    T.check(len(first) == 3 and all(k == "prop" for o, k in first.values()),
            "e5m1: the three func_explode boxes are Box3D props: %s" % sorted(first.items()))
    f = first.get(235)
    off = f and max(abs(a - b) for a, b in zip(f[0], mid))
    T.check(f and off < 2, "e5m1: box 235's origin is its submodel's middle (%s, the map's box middle %s)" % (f, mid))
    if not f:
        return
    m = re.search(r"vr_physics_approach: (\d+) func_explode .*?: (\d+) of 16 met it", out)
    T.check(m and int(m.group(2)) >= 4, "e5m1: the player's box meets box %s where it is drawn (%s of 16 ways)"
            % (m.group(1) if m else "?", m.group(2) if m else "none"))
    T.check("vr_physics_approach: feet ray=1 overlap=1" in out,
            "e5m1: climbing feet find the box top and detect its interior without an active VM")
    held = {n: (o, k) for n, c, o, k in b[1]}
    h = held.get(235)
    T.check(h and h[1] == "held" and h[0][2] - f[0][2] > 4 and abs(h[0][0] - (f[0][0] - 12)) < 6,
            "e5m1: a hand takes box 235, lifts it and moves it 12 back (%s, from %s)" % (h, f[0]))
    dropped = {n: (o, k) for n, c, o, k in b[2]}
    d = dropped.get(235)
    T.check(d and d[1] == "prop" and abs(d[0][2] - f[0][2]) < 3, "e5m1: let go, it falls back to the floor (%s)" % (d,))
    pushed = {n: (o, k) for n, c, o, k in b[3]}
    p = pushed.get(235)
    moved = p and d and ((p[0][0] - d[0][0]) ** 2 + (p[0][1] - d[0][1]) ** 2) ** 0.5
    T.check(p and moved > 4, "e5m1: the player walking into it pushes it %.1f units (%s)" % (moved or 0, p))
    T.check(len(b[4]) < 3, "e5m1: nails blow a box up (%d of 3 left)" % len(b[4]))


def case_ad():
    cmds = ["vr_campaign_native ad", "wait30", "map vrtesthall", "wait60", "god", "notarget",
            "vr_physics_spawn misc_explobox 96", "wait60", "vr_physics_list props",
            "vr_physics_approach misc_explobox feet", "vr_physics_fling nearest 250",
            "wait120", "vr_physics_list props", "vr_physics_player near misc_explobox 180 64", "wait20",
            "vr_physics_fire 1", "wait10", "vr_physics_fire 1", "wait10", "vr_physics_fire 1", "wait60",
            "vr_physics_list props"]
    out = game(marked(cmds), flt="vr_physics|explobox|^ +[0-9]+ [a-z_]+ -?[0-9]|spike|damage")
    print("\n".join(l for l in out.splitlines() if "vr_physics_fire" in l or "vr_physics_player" in l))
    b = lists(out)
    if not T.check(len(b) == 3, "ad: three vr_physics_list blocks (got %d)" % len(b)):
        print(out[-3000:])
        return
    box = [(n, o, k) for n, c, o, k in b[0] if c == "misc_explobox"]
    T.check(len(box) == 1 and box[0][2] == "prop", "ad: AD's model box is a Box3D prop (%s)" % box)
    if not box:
        return
    T.check("vr_physics_approach: feet ray=1 overlap=1" in out,
            "ad: climbing feet find the model box and its interior without an active VM")
    n0, o0, _ = box[0]
    after = [(o, k) for n, c, o, k in b[1] if n == n0]
    moved = after and ((after[0][0][0] - o0[0]) ** 2 + (after[0][0][1] - o0[1]) ** 2) ** 0.5
    T.check(after and moved > 8, "ad: slid, it moves %.1f units (%s)" % (moved or 0, after))
    T.check(not [1 for n, c, o, k in b[2] if n == n0 and c == "misc_explobox"], "ad: nails blow it up")


def case_hurt():
    # He stands beside the box at 816 -584 (its corner 800 -600), looking at it: explosionbug0's place. 500 health, so
    # what the blast takes shows; then 100: it kills.
    ways = [("the axe", ["impulse 152", "wait40", "+attack", "wait12", "-attack"]),
            ("the dagger", ["impulse 163", "wait40"] + ["+attack", "wait12", "-attack", "wait40"] * 3),
            ("nails", ["vr_physics_fire 1 816 -584 32", "wait12"] * 3)]
    cmds = []
    for name, blow in ways:
        cmds += ["map vrragtriggers", "wait60", "notarget", "setpos 803 -624 24 11 68 0", "wait20", "give h 500", "wait5"]
        cmds += blow + ["wait60", "echo HURT " + name, "edict 1"]
    cmds += ["map vrragtriggers", "wait60", "notarget", "setpos 803 -624 24 11 68 0", "wait20"] + ways[0][1]
    cmds += ["wait60", "echo HURT dead", "edict 1"]
    out = run_sh(AGENT, ["-ExtraArgs", "-flatscreenmode", "-Filter", "^HURT|^health |explobox", "-QuitOn", "explobox: run over",
                         "-Timeout", "240", "-Script", ";".join(["developer 1"] + cmds) + ";echo explobox: run over;wait5;toggleconsole;quit"])
    left = {m.group(1).strip(): float(m.group(2)) for m in re.finditer(r"^HURT (.*)\n(?:.*\n)*?health +(-?[\d.]+)", out, re.M)}
    blown = out.count("explobox: blows up at '816")
    T.check(blown == 4, "hurt: the box beside him blown up every time (%d of 4)" % blown)
    lost = [500 - left.get(name, 500) for name, _ in ways]
    T.check(min(lost) > 60, "hurt: the blast takes his health, by %s" % ", ".join("%s %g" % (w[0], l) for w, l in zip(ways, lost)))
    T.check(max(lost) - min(lost) <= 12, "hurt: as much whichever way it was set off")
    T.check(left.get("dead", 100) <= 0, "hurt: it kills him at 100 health (%s left)" % left.get("dead"))


for case in CASES:
    {"e5m1": case_e5m1, "ad": case_ad, "hurt": case_hurt}[case]()
sys.exit(T.verdict())
