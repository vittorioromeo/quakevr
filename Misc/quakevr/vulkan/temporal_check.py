"""temporal_check.py -- temporal AA's images, held against the reference's (agent/vkref) number by number, not by the finished picture.

  python Misc/quakevr/vulkan/temporal_check.py [--flat] [--files LIST] [--mobile] [--compare-only] [--reference-only | --port-only]
                                               [--only REGEX of the moments] [--pixels 0.001] [--off 0.0005]

The same game on both sides, a mock headset (or --flat, the window), stopped at the moments below; at each, vr_dump writes the motion image,
the histories with their depths and the reactive mask of both. Held to:
  motion      every texel whose stamp is this frame's on both sides: the vector equal to --pixels (1/1000) of a pixel, its depth to 1e-6. Not
              more than --off of the texels may be past that or stamped on one side alone (a triangle's edge that falls on the next pixel), and nothing past 10 times that. Counted apart
              (--moved): texels of a triangle whose own depth differs, a vertex that the two compilers' roundings put elsewhere.
  histories   the one written last: colours equal to 3% (+0.01) but for --history-off of the texels, the depths to 0.1%.
  SpaceWarp   the test's images (vr_spacewarp_test): motion and depth as a runtime gets them, in OpenGL's signs.
  moments     the first frame, a frame after a cut, a setting, a size and a map have no history: there the history is the scene itself on
              both sides, which the comparison sees as the texels' equality.
--files: the reference's mask (vr_ref.cpp): the files that may draw there; by default this tree's Quake/ported.txt.
Last line "temporal: OK" (exit 0) or "temporal: FAILED" (exit 1). One and a half minutes. Dumps: --out (default scratch/temporal).
"""
import argparse
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import golden  # noqa: E402
import golden_scenes  # noqa: E402

TREE = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))).replace("\\", "/")
FIRST = ("sv_random_seed 1;vr_particle_seed 1;vr_dither 0;vr_dynres 0;con_notifytime 0;vr_tips 0;vr_gate_picture off;vid_fsaa 0;gl_texture_anisotropy 1;vr_retro 0;vr_envmap 0;vr_weapon_reflections 0;" + golden.LOOK_OFF)
FIRST_VR = "vr_foveated 0;vr_mock_eye_size 1024;vr_mirror_hz 0"
# name, the commands up to it. TAA is `%s`: the eyes' cvar or the window's
MOMENTS = [
    ("first", "{taa} 1;wait1"),
    ("second", "wait1"),
    ("still", "wait40"),
    ("left", "{look} {left};{lag}"),
    ("right", "{look} {right};{lag}"),
    ("up", "{look} {up};{lag}"),
    ("down", "{look} {down};{lag}"),
    ("turning", "{look} {turn};wait2"),
    ("walking", "+forward;wait12"),
    ("cut", "-forward;wait10;setpos 200 -100 25 0 200 0;wait1"),
    ("after_cut", "wait1"),
    ("smaller", "{scale} 0.75;wait4"),
    ("whole", "{scale} 1;wait4"),
    ("again", "{taa} 0;wait4;{taa} 1;wait1"),
    ("spacewarp", "vr_spacewarp_test 1;vr_mock_hand main 0.05 1.45 -0.35;wait12;{look} 0 14;{lag}"), # (the held gun up, the head turning)
    ("map", "vr_spacewarp_test 0;map e1m1;wait30"),
    ("map_turn", "{look} {left};{lag}"), # (not a walk: the reference's own place after one differs from run to run)
]


def moments(args):
    """Not a map's change in the window: it draws as many frames while the map loads as there is time for, so that the jitter after it
    is another one each run. The eyes have the same number."""
    return [m for m in MOMENTS if not (args.flat and m[0].startswith(("map", "spacewarp")))]


def script(args, out, folder, reference):
    """The game's commands; a moment's dumps are a .cfg of `folder` (a lane's quakevr/): the command line holds only so much."""
    words = dict(taa="vr_flat_taa", lag="wait1", look="setpos 0 -288 25", left="0 92 0", right="0 90 0", up="-2 90 0", down="0 90 0", turn="0 97 0",
                 scale="vr_flat_render_scale") if args.flat else \
            dict(taa="vr_taa", lag="wait3", look="vr_mock_look", left="0 2", right="0 0", up="-2 0", down="0 0", turn="0 10", scale="vr_render_scale")
    s = [FIRST] + ([] if args.flat else [FIRST_VR]) + [golden_scenes.LINE if not args.flat else golden_scenes.HALL + ";wait40"]
    for name, commands in moments(args):
        s.append(commands.format(**words))
        s.append("echo TEMPORAL %s" % name)
        s.append("exec temporal_%s.cfg" % name)
        dumps = ["vr_dump list %s/%s.txt" % (out, name)]
        dumps.append("vr_dump image taa_motion#0 0 %s/%s_motion0.bin" % (out, name))
        for i in range(2 if args.flat else 4):
            dumps.append("vr_dump image taa_history#%d 0 %s/%s_history%d.bin" % (i, out, name, i))
            dumps.append("vr_dump image taa_history_depth#%d 0 %s/%s_depth%d.bin" % (i, out, name, i))
        # TAA no longer materializes the mask. Read exactly the stencil its resolve uses (FIRST disables MSAA).
        source = "taa_reactive_mask" if reference else "scene_depth/stencil:stencil"
        dumps.append("vr_dump image %s 0 %s/%s_mask.bin" % (source, out, name))
        if name == "spacewarp":
            dumps += ["vr_dump image vr_spacewarp_test_motion 0 %s/sw_motion.bin" % out, "vr_dump image vr_spacewarp_test_depth 0 %s/sw_depth.bin" % out]
        with open("%s/temporal_%s.cfg" % (folder, name), "w") as f:
            f.write("\n".join(dumps if not args.only or re.search(args.only, name) else dumps[:1]) + "\n")
    return ";".join(s + ["echo GOLDEN_DONE", "toggleconsole", "quit"])


def run(tree, lane, args, out):
    os.makedirs(out, exist_ok=True)
    # The reference executable predates changes to vrtesthall. Both renderers must see the same geometry.
    golden.prepare_lane(tree, "qbase", lane, data_tree=os.path.basename(TREE) if tree == "vkref" else None)
    env = dict({"SLOTS": "6"}, **os.environ)
    env["QVR_LANE"] = str(lane)
    extra = ["-flatscreenmode -noudp"] if args.flat else []
    if tree == "vkref":
        env["QVR_REF_FILES"] = ";".join("@" + os.path.abspath(f).replace("\\", "/") if f.endswith(".txt") else f for f in args.files)
    else:
        extra += ["-vkrecordpipelines %s/pipelines.txt" % out] + (["-vkmobile"] if args.mobile else [])
    r = subprocess.run([golden.BASH, golden.KIT + "/run.sh", tree, "-Draw", "-Base", "qbase", "-Script", script(args, out, "%s/bases/%s/qbase.lane%d/quakevr" % (golden.KIT, tree, lane), tree == "vkref"), "-Timeout", "240", "-QuitOn", "GOLDEN_DONE",
                        "-Filter", r"vr_dump|TEMPORAL|exit|rror|FAIL"] + (["-ExtraArgs", " ".join(extra)] if extra else []),
                       env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
    with open(out + "/log.txt", "w", encoding="utf-8") as f:
        f.write(r.stdout + r.stderr)
    if "quit-on" not in r.stdout:
        sys.exit("temporal: %s's game didn't come to its end: %s/log.txt" % (tree, out))


def shapes(path):
    """{name: [(w, h)...]} of a vr_dump list"""
    found = {}
    with open(path, encoding="utf-8") as f:
        for line in f:
            w = line.rstrip("\n").split("\t")
            if len(w) > 3 and w[0] == "image" and (w[1].startswith("taa ") or w[1] == "scene depth/stencil"):
                found.setdefault(w[1], []).append(tuple(int(n) for n in w[3].split("x")[:2]))
    return found


def load(path, shape, channels, kind):
    a = np.fromfile(path, dtype=kind)
    return a.reshape(shape[1], shape[0], channels) if a.size == shape[0] * shape[1] * channels else None


def stamp_of(m):
    """The newest stamp of a motion image: each view of a frame has its own, one more each time."""
    return int(np.floor(m[..., 3]).max()) if m is not None else 0


def compare(args, port, ref):
    bad = 0

    def say(ok, text):
        nonlocal bad
        bad += not ok
        print("%s %s" % ("ok  " if ok else "FAIL", text))
    # Runs before the fused resolve dumped an R8 mask. DLSS can still have an R8 allocation.
    with open(port + "/log.txt", encoding="utf-8") as log:
        raw = '"scene_depth/stencil:stencil"' in log.read()
    ways = {}
    for name, _ in moments(args):
        if args.only and not re.search(args.only, name):
            continue
        here, there = shapes("%s/%s.txt" % (port, name)), shapes("%s/%s.txt" % (ref, name))
        for k in ("taa history", "taa history depth"):
            if set(here.get(k, [])) != set(there.get(k, [])):
                say(False, "%s: %s is %s, the reference's %s" % (name, k, here.get(k), there.get(k)))
        # Both use one motion image. Older captures had one per eye, so keep comparing their latest stamp.
        # (the window's view at a smaller scale: the port's images of the scene's size, the view their corner)
        size = there["taa motion"][0]
        r = load("%s/%s_motion0.bin" % (ref, name), size, 4, "<f4")
        mine = [load("%s/%s_motion%d.bin" % (port, name, i), here["taa motion"][i], 4, "<f4") for i in range(len(here["taa motion"]))]
        stamps = [stamp_of(m) for m in mine]
        p = mine[int(np.argmax(stamps))][:size[1], :size[0]]
        s = stamp_of(r)
        if p is None or p.shape != r.shape:
            say(False, "%s: motion of another size" % name)
            continue
        inr, inp = np.floor(r[..., 3]) == s, np.floor(p[..., 3]) == stamp_of(p)
        both = inr & inp
        d = np.abs(p[..., :2] - r[..., :2]) * np.array(size, np.float64)
        d = np.where(both, d.max(axis=2), 0)
        # a vertex that the two shaders' compilers put elsewhere by a rounding (a limb's rig: sines, square roots): its triangles' depths
        # say so, by more than the last two bits; the vector there is of another point
        moved = both & (np.abs(p[..., 2] - r[..., 2]) > 1.8e-7 * np.abs(r[..., 2]))
        z = np.where(both, np.abs(p[..., 2] - r[..., 2]), 0)
        flags = both & ((p[..., 3] % 1 > 0.25) != (r[..., 3] % 1 > 0.25))
        far = (d > args.pixels) & ~moved
        elsewhere = (d > args.pixels) & moved
        alone = inr != inp
        off = (far | alone | flags).mean()
        speed = np.abs(r[..., :2] * np.array(size))[both].max() if both.any() else 0.0
        good = off <= args.off and elsewhere.mean() <= args.moved and (d * ~moved).max() < 10 * args.pixels and (s == stamp_of(p)) and both.any() and np.isfinite(p).all()
        say(good, "%-10s motion: %6d texels, up to %7.2f px a frame; off: %d of %d past %g px (99.9%% within %.6f), %d of moved vertices (worst %.4f), %d on one side, %d flags; depth within %.1e; stamps %d %d" % (
            name, both.sum(), speed, far.sum(), both.sum(), args.pixels, np.percentile(d[both], 99.9) if both.any() else 0, elsewhere.sum(), d.max(), alone.sum(), flags.sum(),
            np.percentile(z[both], 99.9) if both.any() else 0, stamp_of(p), s))
        if name in ("left", "right", "up", "down") and both.any(): # the way the picture went: where a texel was less where it is
            ways[name] = [float(np.median((x[..., :2] * np.array(size))[both][:, k])) for x in (p, r) for k in (0, 1)]
        # ---- the histories
        for i in range(2 if args.flat else 4):
            sh, sr = here["taa history"][i], there["taa history"][i]
            a, b = load("%s/%s_history%d.bin" % (port, name, i), sh, 4, "<f2"), load("%s/%s_history%d.bin" % (ref, name, i), sr, 4, "<f2")
            da, db = load("%s/%s_depth%d.bin" % (port, name, i), sh, 1, "<f4"), load("%s/%s_depth%d.bin" % (ref, name, i), sr, 1, "<f4")
            if a is None or b is None or a.shape != b.shape:
                say(False, "%s history %d: of another size" % (name, i))
                continue
            a, b = a[..., :3].astype(np.float32), b[..., :3].astype(np.float32)
            wrong = (np.abs(a - b) > 0.03 * np.abs(b) + 0.01).any(axis=2)
            deep = np.abs(da - db)[..., 0] > 1e-3 * np.abs(db[..., 0]) + 1e-6
            finite = np.isfinite(a).all() and np.isfinite(da).all()
            say(finite and wrong.mean() <= args.history_off and deep.mean() <= args.history_off,
                "%-10s history %d: colours off %.4f%% (mean %.5f), depth off %.4f%%%s" % (
                    name, i, 100 * wrong.mean(), np.abs(a - b).mean(), 100 * deep.mean(), "" if finite else ", NOT FINITE"))
        a = load("%s/%s_mask.bin" % (port, name), here["scene depth/stencil" if raw else "taa reactive mask"][0], 1, "u1")
        if raw and a is not None:
            a = ((a & 6) != 0).astype(np.uint8) * 255
        b = load("%s/%s_mask.bin" % (ref, name), there["taa reactive mask"][0], 1, "u1")
        if a is not None and b is not None and a.shape[0] >= b.shape[0] and a.shape[1] >= b.shape[1]:
            a = a[:b.shape[0], :b.shape[1]]
            say((a != b).mean() <= args.off, "%-10s mask: %d reactive, %d off" % (name, (b > 0).sum(), (a != b).sum()))
        else:
            say(False, "%s mask: of another size" % name)
        if name == "spacewarp": # ---- what a runtime gets (the test's own images, 256 x 256: halves, and 24 bits of depth)
            a, b = (np.fromfile(x + "/sw_motion.bin", "<f2").reshape(256, 256, 4).astype(np.float32) for x in (port, ref))
            da, db = (np.fromfile(x + "/sw_depth.bin", "<u4").reshape(256, 256) for x in (port, ref))
            da, db = da & 0xffffff, db & 0xffffff
            own = (a[..., 3] > 1.5) != (b[..., 3] > 1.5) # the alpha: 2 a model's own motion
            wrong = (np.abs(a - b)[..., :3] > 2e-3 * np.abs(b[..., :3]) + 2e-6).any(axis=2) # (two steps of a half)
            deep = np.abs(da.astype(np.int64) - db.astype(np.int64)) > 2
            say(own.sum() + wrong.sum() + deep.sum() <= 256 * 256 * args.off and b[..., 3].max() > 1.5 and np.abs(b).max() > 0.01,
                "spacewarp  images: %d texels of models' own motion, motion up to %.3f; off: %d another kind, %d another motion, %d another depth" % (
                    (b[..., 3] > 1.5).sum(), np.abs(b[..., :2]).max(), own.sum(), wrong.sum(), deep.sum()))
    # ---- each of the four ways has its sign, on both sides the same: x to the right, y up
    for name, axis, sign in (("left", 0, -1), ("right", 0, 1), ("up", 1, 1), ("down", 1, -1)):
        if name in ways:
            px, py, rx, ry = ways[name]
            say([px, py][axis] * sign > 1 and [rx, ry][axis] * sign > 1, "looking %-5s: the models were at %+.2f %+.2f px, the reference's at %+.2f %+.2f" % (name, px, py, rx, ry))
    return bad


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--flat", action="store_true")
    p.add_argument("--mobile", action="store_true", help="the port as the weakest Quest (-vkmobile)")
    p.add_argument("--files", nargs="*", default=[TREE + "/Quake/ported.txt"])
    p.add_argument("--only", default="")
    p.add_argument("--pixels", type=float, default=0.001)
    p.add_argument("--off", type=float, default=0.0005)
    p.add_argument("--moved", type=float, default=0.002)
    p.add_argument("--history-off", type=float, default=0.002)
    p.add_argument("--compare-only", action="store_true")
    p.add_argument("--port-only", action="store_true")
    p.add_argument("--reference-only", action="store_true")
    p.add_argument("--out", default=TREE + "/scratch/temporal")
    p.add_argument("--lane", type=int, default=156)
    args = p.parse_args()
    form = "flat" if args.flat else "eyes"
    port, ref = "%s/%s_port%s" % (args.out, form, "_mobile" if args.mobile else ""), "%s/%s_ref" % (args.out, form)
    if not args.compare_only:
        with ThreadPoolExecutor(2) as pool:
            jobs = [] if args.reference_only else [pool.submit(run, os.path.basename(TREE), args.lane, args, port)]
            jobs += [] if args.port_only else [pool.submit(run, "vkref", args.lane + 50000, args, ref)]
            for j in jobs:
                j.result()
    if args.port_only and not os.path.exists(ref) or args.reference_only and not os.path.exists(port):
        return 0
    bad = compare(args, port, ref)
    print("temporal: %s" % ("FAILED (%d)" % bad if bad else "OK"))
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
