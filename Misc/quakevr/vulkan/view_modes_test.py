"""Mixed XR presentation and unequal split tiles. Run with python view_modes_test.py <kit worktree> [--mobile] [--dlss].
The GPU-only SpaceWarp and DLSS regressions are in selftest.py draws and objects.
"""
import argparse
import math
from pathlib import Path
import re
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import qvrtest


def check_warm(log, tally):
    misses = re.findall(r"PIPELINE MISSED (?:quest|play)\s+(water|rain|rain_splash|sun_volume_composite|"
                        r"world_decal_retro|grass|spacewarp|flat_hdr_present|alias_depth)\b", log)
    tally.check(not misses, f"warmed first draws, missed {sorted(set(misses))}")


def mixed(play, tally, folder):
    script = ["vr_enabled 1", "gamma 1", "contrast 1", "r_softemu 0", "vr_flat_grade 1",
              "deathmatch 0", "coop 1", "maxplayers 2", "map e1m1", "wait100",
              "vr_mock_skip_layers 200", "vr_vk_pipeline_times", "vr_coop_flatseat 1", "wait150",
              "vr_vk_pipeline_times", "+left"]
    for phase, oit, skip in (("joined", 0, 42), ("normal", 0, 0), ("skipped", 0, 42), ("resumed", 1, 0)):
        script += [f"r_oit {oit}", f"vr_mock_skip_layers {skip}", "wait10", f"echo VIEW_{phase}",
                   "vr_flatlook_info", "r_passlist 1", "wait1", "r_passlist 0"]
        for n in range(2):
            script += ["wait10", f'vr_dump image window 0 "{folder}/{phase}{n}.bin"']
        script += ["vr_flatlook_info"]
    log = play("mixed", script + ["-left", "echo VIEW_end"], False)
    check_warm(log, tally)
    stats = re.findall(r"pipeline first use: (\d+) compiled .*?, (\d+) queued waits \(([\d.]+) ms\)", log)
    if tally.check(len(stats) == 2, "pipeline counts before and after the desktop joined"):
        before, after = stats
        tally.check(before[0] == after[0], "no pipeline missing from warmup on join")
        # A queued wait can be a cache lookup or a driver compile. Keep the timing visible across machines.
        print(f"Join waited for {int(after[1]) - int(before[1])} pipelines, {float(after[2]) - float(before[2]):.3f} ms total")
    for phase in ("joined", "normal", "skipped", "resumed"):
        block = log.partition("VIEW_" + phase)[2].partition("VIEW_")[0]
        passes = re.findall(r"vr_flatlook_info: passes (\d+)", block)
        hashes = re.findall(r'vr_dump: "window".*?hash ([a-f0-9]+)', block)
        tally.check('PASS views ' in block and ('PASS eyes ' in block) == (phase in ("normal", "resumed")),
                    f"{phase} expected XR layer state")
        tally.check(len(passes) == 2 and int(passes[1]) - int(passes[0]) == 21 and '"flat look"' in block,
                    f"{phase} desktop view drew on all 21 frames")
        tally.check('"window post"' in block and len(set(hashes)) == 2,
                    f"{phase} final window received changing desktop pixels")


def split(play, tally):
    script = ["viewsize 130", "vr_flat_grade 1", "vr_flat_bloom 0.04", "scr_splitlayout 3",
              "deathmatch 0", "coop 1", "maxplayers 4", "map e1m1", "wait90",
              "seat_mockpad 0 1", "seat_mockpad 1 1", "seat_join 0", "wait120", "seat_join 1", "wait180",
              "echo TILE_before", "vr_flatlook_info", "vr_vk_memory targets", "wait30",
              "echo TILE_after", "vr_flatlook_info", "vr_vk_memory targets", "echo TILE_end"]
    log = play("split", script, True)
    check_warm(log, tally)
    passes = re.findall(r"vr_flatlook_info: passes (\d+)", log)
    tally.check(len(passes) == 2 and int(passes[1]) - int(passes[0]) == 90, "three tiles drawn for 30 frames")

    def snapshot(phase):
        block = log.partition("TILE_" + phase)[2].partition("TILE_")[0]
        return sorted(re.findall(r"target (vr (?:flat look copy|bloom (?:up|down|mean))): (\d+x\d+) id (\d+) made (\d+)", block))

    before = snapshot("before")
    sizes = {size for name, size, *_ in before if name == "vr flat look copy"}
    tally.check(len(sizes) >= 2 and any(name == "vr bloom up" for name, *_ in before), "unequal copies and bloom allocated")
    tally.check(bool(before) and before == snapshot("after"), "all flat look and bloom targets reused across frames")


def scene(play, tally, folder):
    script = ["vr_enabled 1", "vr_taa 0", "vr_shadow_caster_cache 1", "vr_shadow_dlights 3", "map e1m1",
              "wait100", "god", "notarget", "vr_allpasses", "wait15", "vr_rendertarget_test", "vr_shadow_contracts",
              "vr_window_view 2", "vr_spectator_skip_hidden 0", "vr_spectator_fov 150", "vr_spectator_rate 1",
              "vr_spectator_third 1", "vr_multiview 0", "wait20", "vr_light_test 384 40 72", "wait20",
              "vr_shadow_uploads", "vr_brush_regions", "r_passlist 1", "wait1", "r_passlist 0", "wait10",
              "vr_shadow_uploads", "vr_brush_regions", "vr_shadow_layered_check 1 casters", "wait10",
              "vr_window_view 0", "vr_multiview 1", "vid_fsaa 0", "vr_spacewarp_test 1", "wait25",
              f'vr_dump image taa_motion#0 0 "{folder}/half.bin"', "vr_taa 1", "wait25",
              f'vr_dump image taa_motion#0 0 "{folder}/full.bin"', "vr_vk_pipeline_times", "wait80"]
    log = play("scene", script, False)
    tally.check("ALLPASSES OK:" in log and "ALLPASSES WRONG" not in log and
                bool(re.search(r"vr_rendertarget_test: [1-9]\d* passed, 0 failed", log)), "post inputs, OIT, clusters and view targets")
    order = re.findall(r"DRAWS (.*R_WorldPrepass.*)", log)
    tally.check(len(order) == len(re.findall(r"ALLPASSES case ", log)) > 0 and all("VR_PortalMask R_AliasNear R_WorldPrepass R_World R_Alias " in s for s in order),
                "near models follow the masks and precede the world")
    tally.check("shadow contracts: 6 passed, 0 failed" in log and '"spectator UI"' in log,
                "independent seat lights and spectator shadow frustum")
    hits = re.findall(r"shadow uploads: (\d+) hits, (\d+) bytes", log)
    tally.check(len(hits) == 2 and int(hits[1][0]) > int(hits[0][0]) and
                int(hits[0][1]) > 0 and hits[0][1] == hits[1][1], "reused shadow geometry without reuploading")
    diffs = re.findall(r"atlas \d+x\d+: (\d+) texels differ", log)
    tally.check(bool(diffs) and set(diffs) == {"0"}, "cached and uncached shadow atlas pixels agree")
    regions = re.findall(r"vr_brush_regions: view \d+: culled (\d+), lit (\d+)", log)
    n = len(regions) // 2
    tally.check(n >= 3 and regions[:n] == regions[n:] and all(len(set(col)) == n for col in zip(*regions[:n])),
                "two sequential eyes and spectator retain distinct index regions")
    tally.check(re.findall(r'vr_dump: "taa_motion#0".*?, (RGBA\d+F):', log) == ["RGBA16F", "RGBA32F"],
                "half motion for SpaceWarp alone and full motion for TAA")
    tally.check("pipeline first use:" in log, "first-use metrics reported")
    check_warm(log, tally)


def dlss(play, tally, folder):
    # Check the image passed to NGX during a camera pan, separately from
    # the synthetic shader test. Requires an RTX card and the DLSS module.
    path = folder / "dense.bin"
    script = ["vid_fsaa 0", "vr_flat_upscale 4", "vr_flat_dlss_mode 0", "map e1m1",
              "wait120", "+left", "wait12", f'vr_dump image dlss_motion 0 "{path.as_posix()}"',
              "-left", "vr_dlss_test 30", "wait50", "echo DLSS_READY", "vr_vk_memory targets",
              "vr_flat_taa 1", "vr_nvidia_force_unavailable 5", "wait1", "echo DLSS_FALLBACK", "vr_vk_memory targets",
              "wait10", "vr_nvidia_force_unavailable 0", "wait360", "echo DLSS_BACK", "vr_vk_memory targets"]
    log = play("dlss", script, True)
    tally.check(bool(re.search(r"vr_dlss_test: [1-9]\d* passed, 0 failed", log)), "DLAA evaluated")
    ready, _, rest = log.partition("DLSS_READY")[2].partition("DLSS_FALLBACK")
    fallback, _, back = rest.partition("DLSS_BACK")
    tally.check(all("target " in block for block in (ready, fallback, back)) and
                ["target taa history" in block for block in (ready, fallback, back)] == [False, True, False],
                "TAA history allocated on first fallback and trimmed after DLSS resumes")
    tally.check(all(s in log for s in ("dlss: NGX shutdown complete", "quit: video: Vulkan device", "quit: total"))
                and "not closed" not in log and "held up" not in log, "normal NGX and Vulkan shutdown")
    match = re.search(r'vr_dump: "dlss_motion".*RG16F: (\d+) bytes, hash', log)
    data = path.read_bytes() if match and path.is_file() else b""
    if tally.check(len(data) > 0 and len(data) == int(match[1]) and len(data) % 4 == 0, "read the NGX motion image"):
        finite = True
        moving = 0
        for x, y in struct.iter_unpack("<ee", data):
            finite &= math.isfinite(x) and math.isfinite(y)
            moving += abs(x) + abs(y) > 0.0001
        tally.check(finite and moving > 0.9 * (len(data) // 4), "camera motion covers the static world")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("tree")
    parser.add_argument("--mobile", action="store_true")
    parser.add_argument("--dlss", action="store_true", help="also check actual DLAA inputs on an RTX card")
    args = parser.parse_args()
    tally = qvrtest.Tally("view_modes")
    folder = Path(qvrtest.tree(args.tree)) / "scratch" / f"views_{qvrtest.lane()}"
    folder.mkdir(parents=True, exist_ok=True)

    def play(name, script, flat):
        flags = "-noudp" + (" -flatscreenmode" if flat else "") + (" -vkmobile" if args.mobile else "")
        data = qvrtest.run_sh(args.tree, ["-Draw", "-Clean", "-ExtraArgs", flags, "-Timeout", "300",
                                         "-Script", ";".join(script + ["echo VIEWS_DONE", "quit"]),
                                         "-Filter", "VIEW_|TILE_|PASS |vr_flatlook_info|target |vr_dump|vr_dlss_test|VIEWS_DONE|Unknown command|"
                                         "DLSS_|NGX shutdown|quit:|ALLPASSES|DRAWS |vr_rendertarget_test|shadow contracts|shadow uploads|"
                                         "texels differ|vr_brush_regions|pipeline first use|PIPELINE MISSED"])
        tally.check("VIEWS_DONE" in data and "Unknown command" not in data, f"{name} completed")
        return data

    mixed(play, tally, folder.as_posix())
    split(play, tally)
    scene(play, tally, folder.as_posix())
    if args.dlss:
        dlss(play, tally, folder)
    return tally.verdict()


if __name__ == "__main__":
    sys.exit(main())
