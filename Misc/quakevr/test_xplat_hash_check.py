"""Regression cases for incomplete and mismatched carved-world captures."""
import contextlib
import io
import unittest
from types import SimpleNamespace
from unittest.mock import patch

import xplat_hash_check as xplat


class CompareTests(unittest.TestCase):
    def dumps(self, a, b):
        header = "// vr_geomod_net dump: client, boxes 0\n"
        with patch("builtins.open", side_effect=[io.StringIO(header + s) for s in (a, b)]):
            return xplat.compare_dumps("a", "b")[0]

    def test_brush_identity(self):
        a = "brush 1 group 1 faces 1\nbox" + " 0000000000000000" * 15 + "\n"
        b = a.replace("brush 1", "brush 2")
        self.assertTrue(self.dumps(a + b, b + a))
        self.assertFalse(self.dumps(a, b))
        self.assertFalse(self.dumps(a + a, a + a))
        self.assertFalse(self.dumps(a, a.rsplit(" ", 1)[0]))
        self.assertFalse(self.dumps(a, a.splitlines()[0]))

    def test_hashes_require_map_and_fields(self):
        full = dict.fromkeys(xplat.MUST, "0")
        full["label"] = "e1m1"
        partial = {"label": "e1m1"}
        for a, b, status in [(full, full, 0), (partial, partial, 1), (full, dict(full, label="e1m6"), 1)]:
            with patch.object(xplat, "xplat_lines", side_effect=lambda log: [log]), \
                    patch.object(xplat, "scenario", return_value=0), contextlib.redirect_stdout(io.StringIO()):
                self.assertEqual(xplat.compare(SimpleNamespace(a=a, b=b, dumps=[])), status)
        # (equal hashes of a run whose scenario was not whole: a failure all the same)
        with patch.object(xplat, "xplat_lines", side_effect=lambda log: [log]), \
                patch.object(xplat, "scenario", side_effect=[0, 1]), contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(xplat.compare(SimpleNamespace(a=full, b=full, dumps=[])), 1)

    def test_scenario_phases(self):
        names = [c.split()[0][3:-5] + "_" + c.split()[1] for c, _ in xplat.steps()
                 if c.split()[0].endswith("_test")]
        whole = ["%s: 1 passed, 0 failed" % n for n in names]
        failed = whole[:-1] + [whole[-1].replace("0 failed", "1 failed")]
        for lines, status in [(whole, 0), (whole[:-1], 1), (failed, 1), ([], 1)]:
            with patch.object(xplat, "verdicts", return_value=lines), contextlib.redirect_stdout(io.StringIO()):
                self.assertEqual(xplat.scenario("log"), status)


if __name__ == "__main__":
    unittest.main()
