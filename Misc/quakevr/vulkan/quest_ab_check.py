#!/usr/bin/env python3
"""Exercise the Quest benchmark without a headset, APK or saved run."""
import shlex
import unittest
from unittest.mock import mock_open, patch

import quest_ab as ab


class QuestTiming(unittest.TestCase):
    def test_marker_shares_a_busy_frame(self):
        head = "ev_mark_n,events\n"
        lightmaps = "lightmap:runtime brush:0.0|" * 9
        csv = head + f"1,{lightmaps}model:x:0.0|mark:route_e3m6_2:0.0|+9 more\n,inside\n1,mark:x:0.0\n,outside\n"
        with patch("builtins.open", mock_open(read_data=csv)):
            _, blocks, _ = ab.perf_blocks("run", ["route_e3m6"])
            self.assertEqual(blocks, {"route_e3m6_2": [["", "inside"]]})

    def test_dropped_marker_invalidates_launch(self):
        for lost in ("lightmap:runtime brush:0.0|+12 more", "model:x:0.0", "mark:hub_0_cut:0.0"):
            csv = f"ev_mark_n,events\n1,mark:hub_0:0.0\n,inside\n1,{lost}\n,outside\n"
            with patch("builtins.open", mock_open(read_data=csv)), self.assertRaisesRegex(RuntimeError, "benchmark mark"):
                ab.perf_blocks("run", ["hub"])

    def test_scenes(self):
        for hz in (72, 80, 90, 120):
            preset = f"{ab.BENCH}/quest_preset_quest3_{90 if hz >= 90 else 72}.cfg"
            scenes = ["hub", "fight", "entrance"]
            cmds = ab.script(scenes, preset, live=True, hz=hz).splitlines()
            self.assertNotIn("pause", cmds)
            self.assertNotIn("notarget 1", cmds)
            self.assertIn("vr_fixed_frames 0", cmds)
            self.assertIn("vr_dynres 1", cmds)
            self.assertIn("vr_xr_spacewarp 0", cmds)
            self.assertIn(f"vr_xr_refresh_rate {hz}", cmds)
            self.assertFalse(any(c.strip().startswith("vr_render_scale ") for c in cmds))
            for scene in scenes:
                first = cmds.index(f"vr_perf_mark {scene}_0") + 1
                self.assertEqual(cmds[first:first + hz * 8], ["wait"] * (hz * 8))
                self.assertEqual(cmds[first + hz * 8], "vr_perf_mark x")

        frozen = ab.script(scenes, preset).splitlines()
        self.assertIn("vr_fixed_frames 1", frozen)
        self.assertLess(frozen.index("vr_preset_revert_fps 0"), frozen.index("vr_perf_record 1"))
        self.assertIn("vr_dynres 0", frozen)
        self.assertEqual(frozen.count("pause"), len(scenes))

    def test_camera_routes(self):
        preset = f"{ab.BENCH}/quest_preset_quest3_120.cfg"
        scenes = ["route_e1m1", "route_ad_tears", "e1m2"]
        with self.assertRaisesRegex(ValueError, "require --live"):
            ab.script(scenes, preset)
        cmds = ab.script(scenes, preset, live=True, hz=120, scale=1).splitlines()
        self.assertEqual(cmds.count("notarget 0"), len(scenes))
        self.assertEqual(cmds.count("vr_render_scale 1"), len(scenes))
        self.assertIn("map ad_tears", cmds)
        for name in scenes:
            paths = []
            for k in range(ab.BLOCKS):
                first = cmds.index(f"vr_perf_mark {name}_{k}") + 1
                block = cmds[first:cmds.index("vr_perf_mark x", first)]
                self.assertEqual(block.count("wait"), 960)
                if name in ab.ROUTES:
                    self.assertTrue(all(b.startswith("setpos ") for b in block[::2]))
                    self.assertEqual(len(block), 1920)
                    paths.extend(block[::2])
                else:
                    self.assertEqual(len(block), 960)
            if name in ab.ROUTES:
                self.assertGreater(len(set(paths)), 1000)
                self.assertNotEqual(paths[0], paths[-1])

    def test_live_fixed_scale(self):
        for scale, hz in ((1.0, 120), (0.75, 90)):
            mode = dict(live=True, hz=hz, scale=scale)
            cmds = ab.script(["eone", "e1m2", "entrance"], f"{ab.BENCH}/quest_preset_quest3_90.cfg", **mode).splitlines()
            self.assertIn("vr_fixed_frames 0", cmds)
            self.assertIn("vr_dynres 0", cmds)
            self.assertNotIn("vr_dynres 1", cmds)
            self.assertNotIn("pause", cmds)
            self.assertIn("notarget 0", cmds)
            self.assertEqual(cmds.count(f"vr_render_scale {scale}"), 3)
            self.assertIn("map e1m2", cmds)
            self.assertEqual(ab.block_frames(True, hz), 8 * hz)
            result = {"display Hz": hz, "scale": scale}
            self.assertFalse(ab.mode_warning(result, "entrance", mode))
            self.assertTrue(ab.mode_warning(result | {"scale": 0.55}, "entrance", mode))
            self.assertTrue(ab.mode_warning(result | {"scale range": "0.5..1"}, "eone", mode))

    def test_developer_output(self):
        preset = f"{ab.BENCH}/quest_preset_quest3_90.cfg"
        scenes = ["route_ad_tears"]
        clean = ab.script(scenes, preset, live=True, hz=90, scale=0.75)
        verbose = ab.script(scenes, preset, live=True, hz=90, scale=0.75, developer=True)
        self.assertIn("developer 0", clean.splitlines())
        self.assertEqual(clean.replace("developer 0", "developer 1"), verbose)
        self.assertIn("developer 1", ab.script(["tears"], preset).splitlines())
        with patch.object(ab.os, "listdir", return_value=["1_vk"]), patch.object(ab.os.path, "exists", return_value=True):
            with patch.object(ab, "about_launch", return_value={"live": True}):
                self.assertIsNone(ab.refused("runs", {"vk": {"live": True, "developer": True}}))
                self.assertIn("--developer", ab.refused("runs", {"vk": {"live": True, "developer": False}}))

    def test_long_frames_count(self):
        cols = {"xr_period": 0, "period": 1, "scale": 2, "xr_missed": 3}
        data = {"hub_0": [["11.111", "10", "0.75", "0"], ["11.111", "20", "0.65", "1"]],
                "hub_1": [["8.333", "30", "0.75", "2"]], "fight_0": [["8.333", "10", "0.5", "3"]]}
        stats = ab.scene_rates(cols, data, "hub")
        self.assertEqual(stats, {"app fps": 50.0, "display Hz": 90, "scale": 0.75, "scale range": "0.65..0.75",
                                 "XR skips": 3, "Hz range": "90..120"})
        self.assertTrue(ab.rate_warning(stats, 90))
        self.assertFalse(ab.rate_warning(stats, None))
        self.assertEqual(ab.scene_rates({}, data, "hub"), {})
        data["hub_0"][0][3] = ""
        self.assertNotIn("XR skips", ab.scene_rates(cols, data, "hub"))

    def test_measured_clocks(self):
        log = """I/QuakeVR ( 17): 2 session FOCUSED
I/QuakeVR ( 17): QAB PART fight
I/VrApi ( 19): FPS=72/72,CPU4/GPU=4/3,999/999MHz,App=9.9ms
I/VrApi ( 17): FPS=72/72,CPU4/GPU=4/3,2208/492MHz,App=5.1ms
I/QuakeVR ( 17): QAB REST
I/VrApi ( 17): FPS=72/72,CPU4/GPU=4/3,2361/545MHz,App=6.0ms
"""
        with patch("builtins.open", mock_open(read_data=log)):
            runtime, _, _, speeds = ab.runtime_stats("run")
        self.assertEqual(runtime, {"fight": [5.1]})
        self.assertEqual(speeds, {"fight": {"CPU MHz": 2208, "GPU MHz": 492}})

    def test_fixed_scale(self):
        # A median alone hides a short rollback to the preset scale.
        mixed = ab.scene_rates({"scale": 0}, {"magna_0": [["0.55"], ["0.9"], ["0.55"]]}, "magna")
        self.assertEqual(mixed["scale"], 0.55)
        self.assertIn("0.55..0.9", ab.mode_warning(mixed, "magna", {}))
        self.assertTrue(ab.mode_warning({"scale": 0.9}, "magna", {}))
        self.assertFalse(ab.mode_warning({"scale": 0.55}, "magna", {}))
        self.assertFalse(ab.mode_warning(mixed, "magna", {"live": True}))
        self.assertFalse(ab.mode_warning({}, "magna", {}))  # Old recorder with no scale column.

    def test_resume(self):
        modes = [{}, {"pin": True}, {"live": True}, {"hz": 90}, {"live": True, "hz": 90}, {"live": True, "hz": 120},
                 {"live": True, "hz": 120, "developer": False}]
        with patch.object(ab.os, "listdir", return_value=["1_vk"]), patch.object(ab.os.path, "exists", return_value=True):
            for old in modes:
                with patch.object(ab, "about_launch", return_value=old):
                    for new in modes:
                        self.assertEqual(bool(ab.refused("runs", {"vk": new})), old != new)

    def test_restore(self):
        props = {"debug.oculus.cpuLevel": "", "debug.oculus.gpuLevel": "2"}
        saved = props.copy()

        def shell(cmd):
            action, key, *value = shlex.split(cmd)
            if action == "getprop":
                return props[key]
            self.assertEqual(action, "setprop")
            if fail and key.endswith("gpuLevel") and value == ["3"]:
                return
            props[key] = value[0]

        with patch.object(ab.q, "sh", shell):
            fail = False
            with self.assertRaises(KeyboardInterrupt), ab.clocks(True):
                self.assertEqual(list(props.values()), ["4", "3"])
                raise KeyboardInterrupt
            self.assertEqual(props, saved)
            fail = True
            with self.assertRaises(RuntimeError), ab.clocks(True):
                self.fail("continued after GPU setting failed")
            self.assertEqual(props, saved)

    def test_waiting_prompt(self):
        for prompt in ("", "* Hist  #0: ActivityRecord{fe5b35d u0 com.oculus.os.vrusb/.USBDebuggingAlertActivity t25164}"):
            def shell(cmd):
                return "Quest 3" if "ro.product.model" in cmd else prompt if "USBDebugging" in cmd else ""
            with patch.object(ab.q, "sh", shell), patch.object(ab, "front", return_value=""), patch.object(ab, "spent", return_value=""):
                self.assertEqual("USB debugging" in ab.usable("Quest 3"), bool(prompt))

    def test_cold_launches(self):
        taken = "I/QuakeVR ( 17): vk: the pipelines' file /sdcard/a.bin (900 KB) is taken\n"
        other = "I/QuakeVR ( 17): vk: the pipelines' file /sdcard/a.bin is another driver's, other shaders' or broken\n"
        made = "I/QuakeVR ( 17): vk: 15 pipelines are being made (start; 0 are there already)\n"
        for log, cold in ((taken + made, False), (other + made, True), (made, True), ("I/QuakeVR ( 17): OpenGL ES 3.2\n", False)):
            with patch("builtins.open", mock_open(read_data=log)):
                self.assertEqual(ab.started_cold("run"), cold)
                self.assertEqual(ab.has_compiled("run", 9000, 9050), cold)
        with patch("builtins.open", mock_open(read_data=taken + made)):  # (a file that a crash left half full is taken as well)
            self.assertTrue(ab.has_compiled("run", 4000, 9000))
        with patch("builtins.open", mock_open(read_data="I/QuakeVR ( 17): OpenGL ES 3.2\n")):
            self.assertFalse(ab.has_compiled("run", 0, 0))

    def test_pipelines_files(self):
        mine = ab.pipelines_file("0" * 32)
        old = [ab.pipelines_file("1" * 32), ab.pipelines_file("2" * 32) + ".new"]
        gone = []

        def shell(cmd):
            if cmd.startswith("find "):
                self.assertIn("-mtime +0", cmd)
                return "\n".join([mine, *old, f"{ab.q.DEV}/qab_notes.bin"])
            gone.append(cmd)
        with patch.object(ab.q, "sh", shell):
            ab.forget_pipelines([mine])
        self.assertEqual(gone, ["rm -f " + path for path in old])


if __name__ == "__main__":
    unittest.main()
