#!/usr/bin/env python3
# ssg_checks.py -- reload_test.sh section 7's checks that read files (numpy, Pillow):
#   ssg_checks.py ring                 the super shotgun's rear sight (its notch sight since 2026-11; a ring before) is on its barrels part, not its frame
#                                      (make_ssg_open.py: it swings open with them): "ring barrels N frame M"
#   ssg_checks.py heads                the open barrels' frames (frame = skin = chambers loaded): per frame, each bore's
#                                      bottom in from the breech face, loaded flush (0), empty open (ssgtorch_test.sh)
#   ssg_checks.py sights <png> ...     the sights' colour in screenshots: per shot, the pixels of the sights as recoloured
#                                      (the player's hue, yellow by default: within 12 degrees of 60) and as painted
#                                      (orange-red, not recoloured): "sights N/M ..."
#   ssg_checks.py blood <png> ...      blood in screenshots: per shot, its blood-red pixels (hue within 12 degrees of red,
#                                      saturated, not black): "blood N ..." (the super shotgun's blood shut and open)
#   ssg_checks.py snailwell            the super nailgun's magazine well on the flat lower band of its body's left face
#                                      (make_mags.py; the author's notes vrfiringrange_2026-10-07_23-58-30, 2026-10-08_
#                                      10-33-00): how far it stands off the face (its collar out along the magazine), how
#                                      far past the band's edges it reaches and how far into the body it goes (seated),
#                                      for v_nail2.mdl and v_lava2.mdl: "snailwell <gun> proud P over O into I ..."
#   ssg_checks.py pouchshells          the ammo pouch's shells (make_ammo_pouch.py; the author's note: overly big, not
#                                      symmetric), all five shown (frame 5), above its rim: the middle one's width across
#                                      (units) and how far the row is from its mirror image (the mean distance of each
#                                      point mirrored to the nearest point): "pouchshells across A asym M"
import colorsys
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))


def sight_tris(path):
    import numpy as np
    import mdlpolish as mp
    m = mp.Model(path)
    P = m.positions(0)
    sk = np.array(m.skins[0][2][0], np.uint8).reshape(m.sh, m.sw)
    n = 0
    for tri in m.tris:
        c = P[list(tri[1:])].mean(0)
        if not (12.0 < c[0] < 13.4 and c[2] > 6.9 and abs(c[1]) < 0.6):  # (the notch sight: x 12.82-13.28)
            continue
        uv = mp.tri_uv(m, tri).mean(0)
        if 224 <= sk[int(min(m.sh - 1, uv[1])), int(min(m.sw - 1, uv[0]))] <= 239:
            n += 1
    return n


def open_holes(progs, deg):
    """(back, seen, worst): the super shotgun broken open `deg` degrees (its two parts, make_ssg_open.py) seen round its
    hinge from 26 ways (orthographic, 160 px): pixels whose nearest surface is a triangle's back (a hole, a missing face:
    the author's 2026-11-10 marks), of the pixels the parts cover, and the most in one view."""
    import numpy as np
    sys.path.insert(0, os.path.join(HERE, "..", "mdltopo"))
    import mdlio
    import raster
    hx, hz = 12.6, 3.2  # (vr_view.cpp's ssgHinge)
    a = np.radians(deg)
    parts = []
    for fn, turn in (("vr_ssg_frame_on_v_shot2.mdl", False), ("vr_ssg_barrels_on_v_shot2.mdl", True)):
        m = mdlio.read(os.path.join(progs, fn))
        P = m.pos[0].copy()
        if turn:
            dx, dz = P[:, 0] - hx, P[:, 2] - hz
            P[:, 0], P[:, 2] = hx + dx * np.cos(a) + dz * np.sin(a), hz - dx * np.sin(a) + dz * np.cos(a)
        parts.append(P[m.tris])
    tri = np.concatenate(parts)
    n = mdlio.outward_normals(tri)
    back = seen = worst = 0
    for d in raster.cube_dirs():
        view = raster.View(d, (13.0, 0.0, 5.0), 4.5, 160)
        x, y, z = view.project(tri.reshape(-1, 3))
        k = len(tri)
        tid, _, _, _ = raster.raster(x.reshape(k, 3), y.reshape(k, 3), z.reshape(k, 3), 160, None, 1e-7, False)
        hit = tid >= 0
        b = int(((n[tid[hit]] @ view.d) < 0).sum())
        back, seen, worst = back + b, seen + int(hit.sum()), max(worst, b)
    return back, seen, worst


def snail_well(gun):
    """(proud, over, into): how far vr_magwell_on_<gun>'s vertices stand off the band's plane, past its two edges, and
    into the body below the plane."""
    import numpy as np
    import mdlpolish as mp
    progs = os.path.join(HERE, "..", "..", "..", "quakevr", "progs")
    m = mp.Model(os.path.join(progs, gun))
    P = m.positions(0)
    pts = []
    for tri in m.tris:
        a, b, c = P[list(tri[1:])]
        n = np.cross(b - a, c - a)
        if np.linalg.norm(n) < 0.6:
            continue
        n = n / np.linalg.norm(n)
        if abs(n[0]) < 0.05 and abs(abs(n[1]) - 0.93) < 0.03 and abs(abs(n[2]) - 0.36) < 0.04 and min(a[1], b[1], c[1]) > 4.3 and max(a[0], b[0], c[0]) < 20:
            pts += [a, b, c]
    band = np.array(pts)
    centre = band.mean(0)
    nrm = np.linalg.svd(band - centre)[2][2]
    nrm = nrm * np.sign(nrm[1])
    w = np.cross(nrm, [1.0, 0.0, 0.0])
    lo, hi = ((band - centre) @ w).min(), ((band - centre) @ w).max()
    W = mp.Model(os.path.join(progs, "vr_magwell_on_" + gun)).positions(0) - centre
    return (W @ nrm).max(), max(lo - (W @ w).min(), (W @ w).max() - hi), -(W @ nrm).min()


def pouch_shells():
    import numpy as np
    import mdlpolish as mp
    m = mp.Model(os.path.join(HERE, "..", "..", "..", "quakevr", "progs", "vrpouch_ammo.mdl"))
    P = m.positions(5)
    P = P[P[:, 2] > 1.6]  # (above the rim: the shells' heads and hulls)
    mid = P[np.abs(P[:, 1]) < 0.45]
    mirrored = P * np.array([1.0, -1.0, 1.0])
    d = np.sqrt(((mirrored[:, None, :] - P[None, :, :]) ** 2).sum(-1)).min(1)
    return mid[:, 0].max() - mid[:, 0].min(), d.mean()


def shell_heads():
    """The open barrels' frames (make_ssg_open.py loaded_frames; frame = skin = chambers loaded): per frame, how far
    (model units) each bore's bottom (the left's, the right's) is in from the breech face (its back plane, the barrels'
    least x round the chambers' height): the loaded ones' shell heads flush (0), the empty ones' bores open."""
    import numpy as np
    import mdlpolish as mp
    m = mp.Model(os.path.join(HERE, "..", "..", "..", "quakevr", "progs", "vr_ssg_barrels_on_v_shot2.mdl"))
    P0 = m.positions(0)
    # The bores' rims (make_ssg_open.py's CHAMBERS, CHAMBER_R 0.6; the barrels' vertices past the cut, x 12.5): the
    # breech face is their mouths' x, a bore's bottom the vertices on its rim deepest in (the tube's end, the bottom).
    rims = [(np.abs(np.hypot(P0[:, 1] - cy, P0[:, 2] - 7.0) - 0.6) < 0.12) & (P0[:, 0] > 12.0) for cy in (1.25, -1.25)]
    face = min(P0[r, 0].min() for r in rims)
    bottoms = []
    for rim in rims:
        ring = rim & (P0[:, 0] < face + 0.6)
        bottoms.append(ring & (np.abs(P0[:, 0] - P0[ring, 0].max()) < 1e-3))
    out = []
    for k in range(m.num_poses()):
        P = m.positions(k)
        # (Each bore's nearest bottom vertex to the face: a loaded one's head moved out, an empty one's still in.)
        out.append("frame %d left %.3f right %.3f" % ((k,) + tuple(P[b, 0].min() - face for b in bottoms)))
    return out


def main():
    if sys.argv[1] == "heads":
        print("heads " + ", ".join(shell_heads()))
        return
    if sys.argv[1] == "pouchshells":
        print("pouchshells across %.2f asym %.3f" % pouch_shells())
        return
    if sys.argv[1] == "snailwell":
        print(" ".join("snailwell %s proud %.2f over %.2f into %.2f" % ((g,) + snail_well(g)) for g in ("v_nail2.mdl", "v_lava2.mdl")))
        return
    if sys.argv[1] == "openmodel":
        progs = sys.argv[2] if len(sys.argv) > 2 else os.path.join(HERE, "..", "..", "..", "quakevr", "progs")
        print("openmodel %s" % " ".join("%d deg: back %d of %d px, worst view %d" % ((a,) + open_holes(progs, a))
                                        for a in (10, 45, 80)))
        return
    if sys.argv[1] == "ring":
        progs = os.path.join(HERE, "..", "..", "..", "quakevr", "progs")
        b = sight_tris(os.path.join(progs, "vr_ssg_barrels_on_v_shot2.mdl"))
        f = sight_tris(os.path.join(progs, "vr_ssg_frame_on_v_shot2.mdl"))
        print("ring barrels %d frame %d" % (b, f))
        return
    from PIL import Image
    if sys.argv[1] == "blood":
        counts = []
        for path in sys.argv[2:]:
            n = 0
            for r, g, b in Image.open(path).convert("RGB").getdata():
                h, s, v = colorsys.rgb_to_hsv(r / 255, g / 255, b / 255)
                # Blood on dark steel is darker than the rusty wall behind it.
                # Select saturated deep reds and exclude the wall's orange tones.
                if s > 0.65 and v > 0.055 and (h * 360 < 12 or h * 360 > 348):
                    n += 1
            counts.append(str(n))
        print("blood " + " ".join(counts))
        return
    # Red pixels count only in a box around the sights (the recoloured yellow pixels' bounding box, padded): the gun's own
    # dark-red rim/rust texture elsewhere in the frame (the shotgun skin since e2aa179c0) is not a sight losing its colour.
    PAD = 12
    out = []
    for path in sys.argv[2:]:
        im = Image.open(path).convert("RGB")
        w = im.width
        near = 0
        reds = []
        nx0 = ny0 = 1 << 30
        nx1 = ny1 = -1
        for i, (r, g, b) in enumerate(im.getdata()):
            h, s, v = colorsys.rgb_to_hsv(r / 255, g / 255, b / 255)
            if s > 0.55 and v > 0.45:
                x, y = i % w, i // w
                if abs(h * 360 - 60) <= 12:
                    near += 1
                    nx0, ny0, nx1, ny1 = min(nx0, x), min(ny0, y), max(nx1, x), max(ny1, y)
                elif h * 360 < 35 or h * 360 > 340:
                    reds.append((x, y))
        red = sum(1 for x, y in reds if nx0 - PAD <= x <= nx1 + PAD and ny0 - PAD <= y <= ny1 + PAD)
        out.append("%d/%d" % (near, red))
    print("sights " + " ".join(out))


if __name__ == "__main__":
    main()
