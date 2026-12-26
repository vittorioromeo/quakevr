"""Quest profile transfer regression tests. No device or SDK required."""
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import make_profile


class TransferTest(unittest.TestCase):
    def test_pair(self):
        for fail in ("load", "play", "empty", None):
            with self.subTest(fail=fail), tempfile.TemporaryDirectory() as keep:
                paths = [Path(keep, f"hub_{part}.profraw") for part in ("load", "play")]
                for path in paths:
                    path.write_bytes(b"old")
                removed = []

                def fake(argv, **kwargs):
                    if argv[1] == "pull":
                        if argv[2].endswith(f"_{fail}.profraw"):
                            return subprocess.CompletedProcess(argv, 1, "", "pull failed")
                        Path(argv[3]).write_bytes(b"" if fail == "empty" else b"fresh")
                    if argv[1] == "shell" and argv[2].startswith("rm "):
                        removed.append(argv[2])
                    return subprocess.CompletedProcess(argv, 0, "PROFILE DONE", "")

                with patch.object(subprocess, "run", side_effect=fake):
                    if fail in ("load", "play"):
                        with self.assertRaises(subprocess.CalledProcessError):
                            make_profile.run("hub", "test", keep)
                    else:
                        result = make_profile.run("hub", "test", keep)
                        self.assertEqual(result, None if fail else list(map(str, paths)))
                self.assertEqual(len(removed), 0 if fail else 2)
                self.assertEqual([p.read_bytes() for p in paths], [b"old" if fail else b"fresh"] * 2)


if __name__ == "__main__":
    unittest.main()
