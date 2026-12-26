"""Quest profile transfer regression tests. No device or SDK required."""
import os
import re
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import make_profile


class TransferTest(unittest.TestCase):
    def test_pair(self):
        for fail in ("load", "play", "empty", "write", "stale", "publish", None):
            with self.subTest(fail=fail), tempfile.TemporaryDirectory() as keep:
                paths = [Path(keep, f"hub_{part}.profraw") for part in ("load", "play")]
                for path in paths:
                    path.write_bytes(b"old")
                removed, pulled, expected = [], [], []

                def fake(argv, **kwargs):
                    if argv[1] == "push":
                        expected.extend(re.findall(r"vr_android_profile write (\w+)", Path(argv[2]).read_text()))
                        self.assertEqual(len(expected), 2)
                        self.assertNotEqual(expected[0], "hub_load")
                    if argv[1] == "pull":
                        pulled.append(Path(argv[2]).stem)
                        if argv[2].endswith(f"_{fail}.profraw"):
                            return subprocess.CompletedProcess(argv, 1, "", "pull failed")
                        Path(argv[3]).write_bytes(b"" if fail == "empty" else b"fresh")
                    if argv[1] == "shell" and argv[2].startswith("rm "):
                        removed.append(argv[2])
                    log = "vr_android_profile: /export/hub_load.profraw written\n"
                    for key in expected:
                        if fail == "stale" and key.endswith("_load"):
                            continue
                        status = "FAILED" if fail == "write" and key.endswith("_play") else "written"
                        log += f"vr_android_profile: /export/{key}.profraw {status}\n"
                    return subprocess.CompletedProcess(argv, 0, log + "PROFILE DONE", "")

                def run():
                    return make_profile.run("hub", "", "start", "", keep)

                with patch.object(subprocess, "run", side_effect=fake):
                    if fail in ("load", "play"):
                        with self.assertRaises(subprocess.CalledProcessError):
                            run()
                    elif fail == "publish":
                        with patch.object(os, "replace", side_effect=OSError), self.assertRaises(OSError):
                            run()
                    elif fail:
                        self.assertIsNone(run())
                    else:
                        pair = list(map(Path, run()))
                        self.assertEqual(pulled, expected)
                        self.assertEqual([p.read_bytes() for p in pair], [b"fresh"] * 2)
                        self.assertEqual(pair[0].parent, pair[1].parent)
                if fail in ("write", "stale"):
                    self.assertFalse(pulled)
                self.assertEqual(len(removed), 0 if fail else 2)
                self.assertEqual([p.read_bytes() for p in paths], [b"old"] * 2)
                self.assertEqual(len(list(Path(keep).glob("*/*.profraw"))), 0 if fail else 2)


if __name__ == "__main__":
    unittest.main()
