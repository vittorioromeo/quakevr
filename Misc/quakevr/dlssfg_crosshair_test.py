"""Check for a second crosshair *outside* the real HUD during frame generation.

Run the same turn twice, with a different reticle setting. A HUD-aware
interpolator may leave two displaced copies of the reticle in the generated
image, even if the presentation pass restores every current HUD pixel.
"""
import argparse

from fixed_scene import run, settings
from qvrtest import Tally
from waterzap_diff import read_png


def centre(path):
    w, h, stride, rows = read_png(str(path))
    # Enough room for the reticle and a ghost half a frame to either side.
    return {(x, y): rows[y][x * stride:x * stride + 3]
            for y in range(h // 2 - 20, h // 2 + 20)
            for x in range(w // 2 - 40, w // 2 + 40)}


def changed(a, b, threshold):
    return {p for p in a if max(abs(x - y) for x, y in zip(a[p], b[p])) > threshold}


def capture(args, on, test):
    scene = ("vr_mock_fast 1;vr_fixed_frames_rate 180;vr_mock_refresh 180;vid_vsync 0;vid_fsaa 0;"
             "vr_flat_upscale 4;vr_flat_dlss_mode 0;vr_flat_dlss_fg 1;vr_flat_hdr 1;vr_flat_hdr_force 1;"
             "vr_flat_hdr_peak 4000;vr_flat_hdr_paperwhite 300;"
             "vr_flat_xhair_static 1;vr_flat_xhair_glow 0;vr_flat_xhair_size 17;vr_flat_xhair_thickness 5;"
             "vr_flat_xhair_opacity 0.6;crosshair 0;vr_flat_xhair " + str(on) + ";"
             "sv_random_seed 37;vr_particle_seed 7;r_drawentities 0;r_particles 0;vr_fire_particles 0;"
             "vr_rain 0;con_notifytime 0;fov 95;map e1m1;wait60;god;notarget;wait20;"
             "cl_yawspeed 320;+right;wait22;vr_flat_xhair_probe;viewpos;vr_flathdr_info;vr_dlssfg_shot;wait8")
    log = run(args, f"turn{on}", scene, flat=True)
    if not test.check(f"flatxhair: on {on} drawn {on}" in log and "dlssfg_shot: wrote" in log,
                      f"captured the turn with crosshair {on}"):
        return None
    return {name: centre(args.base / "quakevr" / f"dlssfg_{name}.png")
            for name in ("hudless", "real", "generated", "shown")}


def main():
    args = settings("dlssfg_crosshair", argparse.ArgumentParser(description=__doc__))
    test = Tally("dlssfg_crosshair")
    off, on = capture(args, 0, test), capture(args, 1, test)
    if not off or not on:
        return test.verdict()
    test.check(not changed(off["hudless"], on["hudless"], 2), "the same view behind the HUD")
    # The HDR input is scaled down for NGX. Compare raw samples before presentation restores the gain.
    mask = changed(off["real"], on["real"], 0)
    strong = changed(off["real"], on["real"], 4)
    test.check(len(strong) >= 20, f"real crosshair has {len(strong)} bright pixels")
    ghosts = changed(off["generated"], on["generated"], 1) - mask
    shown = changed(off["shown"], on["shown"], 24)
    print(f"Crosshair outside the HUD in {len(ghosts)} raw and {len(shown - mask)} presented pixels")
    test.check(strong <= shown, "real crosshair restored on the generated frame")
    test.check(not ghosts and not (shown - mask), "no displaced crosshair during the turn")
    return test.verdict()


if __name__ == "__main__":
    raise SystemExit(main())