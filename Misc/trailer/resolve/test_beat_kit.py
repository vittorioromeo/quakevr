"""Run with py -3.13 test_beat_kit.py. No Resolve connection is required."""
import importlib.util
from pathlib import Path
import unittest
from unittest.mock import Mock, patch

spec = importlib.util.spec_from_file_location("kit", Path(__file__).with_name("QVR Beat Kit.py"))
kit = importlib.util.module_from_spec(spec)
spec.loader.exec_module(kit)


class BeatTest(unittest.TestCase):
    def test_edit_page_notified_after_graph_and_history_changes(self):
        for mode in ("Both", "Shake", "Clear", "Remove", "Undo", "Redo"):
            with self.subTest(mode=mode):
                comp = Mock()
                events = []
                action = "history" if mode in ("Undo", "Redo") else "edit_graph"

                def edit(*args):
                    comp.SetAttrs.assert_not_called()
                    return events

                with patch.object(kit, action, side_effect=edit):
                    self.assertIs(kit.apply(comp, 113, mode), events)
                comp.SetAttrs.assert_called_once_with({"COMPB_Modified": True})

    def test_rejected_action_does_not_mark_composition_modified(self):
        comp = Mock()
        comp.GetToolList.return_value = {}
        with self.assertRaisesRegex(ValueError, "MediaOut"):
            kit.apply(comp, 113, "Both")
        comp.SetAttrs.assert_not_called()

    def test_compound_uses_outer_range(self):
        item = Mock()
        item.GetMediaPoolItem.return_value.GetClipProperty.return_value = "Compound Clip"
        item.GetDuration.return_value = 310
        attrs = {"COMPN_RenderStart": 0, "COMPN_RenderEnd": 309}
        self.assertEqual(kit.clip_origin(item, Mock(), attrs), 0)

    def test_logo_splits(self):
        for rate, left, src_in, src_end, length, mark, peak in (
                (4.55, 0, 0, 127, 28, 14, 63),
                (1.25, 101.92, 127.4, 479, 282, 67, 211)):
            item = Mock()
            item.GetSpeed.return_value = {"Percentage": rate * 100}
            item.GetDuration.return_value = length
            item.GetLeftOffset.return_value = left
            item.GetSourceStartFrame.return_value = int(src_in)
            item.GetSourceStartTime.return_value = src_in / 60
            item.GetSourceEndFrame.return_value = src_end
            item.GetSourceEndTime.return_value = (src_in + (length - 1) * rate + 1) / 60
            self.assertAlmostEqual(kit.playback_rate(item, 60), rate)
            start = kit.source_in(item, rate, 60)
            pos = start + mark * rate
            self.assertEqual(kit.source_frame(pos), peak)
            hits = kit.event_edit([], "Both", peak, 1, 9, timing=(rate, pos - peak, mark))
            z, _, _, _, glitch, _ = kit.envelopes(hits)
            self.assertEqual(max(z, key=lambda x: z[x][1]), peak)
            self.assertEqual([x for x in glitch if glitch[x][1]], [peak, int(src_in + (mark+1)*rate)])
            for k in range(-4, 7):
                frame = kit.source_frame(src_in + (mark+k)*rate)
                self.assertEqual(z[frame][1] > 1, -3 <= k <= 5)
                if -3 <= k <= 5:
                    self.assertFalse(kit.event_edit(hits, "Remove", frame, 1, 9))

    def test_shared_slow_motion_frame(self):
        hits = kit.event_edit([], "Both", 50, 1, 9, timing=(.5, .5, 101))
        z, _, _, _, glitch, _ = kit.envelopes(hits)
        self.assertAlmostEqual(z[50][1], 1.026)
        self.assertEqual(glitch[50][1], 1)
        self.assertGreater(z[50][1], max(z[49][1], z[51][1]))

    def test_retimed_shake(self):
        hits = kit.event_edit([], "Shake", 36, 1, 9, first=11, timing=(1.25, .75, 20))
        z = kit.envelopes(hits)[0]
        self.assertGreater(z[11][1], 1)
        self.assertGreater(z[35][1], 1)
        self.assertEqual(z[36][1], 1)
        self.assertFalse(kit.event_edit(hits, "Remove", 35, 1, 9))

    def test_incoming_dissolve(self):
        item, comp, source = Mock(), Mock(), Mock()
        item.GetMediaPoolItem.return_value.GetMediaId.return_value = "footage"
        item.GetLeftOffset.return_value = 254
        comp.GetToolList.return_value = {1: source}
        source.GetInput.return_value = "Timeline"
        source.GetData.return_value = {"MEDIA_ID": "footage", "MEDIA_START_FRAME": -246}
        attrs = {"COMPN_RenderStart": 0, "COMPN_GlobalStart": -246, "COMPN_GlobalEnd": 1253}
        origin = kit.clip_origin(item, comp, attrs)
        self.assertEqual(origin, 8)
        beat = kit.frames("00:00:12:05", 60) - 592 + origin
        self.assertEqual(beat, 141)
        hits = kit.event_edit([], "Both", beat, 1, 9, clip_start=origin)
        z, _, _, _, glitch, _ = kit.envelopes(hits)
        self.assertEqual([f for f in z if z[f][1] > 1], list(range(138, 147)))
        self.assertEqual(max(z, key=lambda f: z[f][1]), beat)
        self.assertEqual([f for f in glitch if glitch[f][1]], [beat, beat + 1])
        self.assertEqual(kit.event_edit(hits, "Remove", beat - 2, 1, 9), [])

    def test_zoom_duration_and_peak(self):
        for n in (1, 2, 3, 6, 9, 14, 600):
            for f in (8, 9, 300):
                hits = kit.event_edit([], "Zoom", f, 1, n, clip_start=8)
                z = kit.envelopes(hits)[0]
                active = [k for k in z if z[k][1] > 1]
                self.assertEqual(len(active), n)
                self.assertGreaterEqual(min(active), 8)
                self.assertEqual(max(active, key=lambda k: z[k][1]), f)
                self.assertAlmostEqual(z[f][1], 1.026)

    def test_previous_zoom_timing_preserved(self):
        z = kit.envelopes([["Zoom", 20, 29, 1, 9, 0, 1]])[0]
        self.assertEqual(z[19][1], 1)
        self.assertAlmostEqual(z[21][1], 1 + .026 * (8 / 9)**2)

    def test_legacy_and_custom(self):
        old = [["Both", 2, 11, 1.0]]
        hits = kit.event_edit(old, "Both", 20, 2., 3, glitch_frames=6, glitch_power=.5)
        zoom, _, _, _, blend, shift = kit.envelopes(hits)
        self.assertAlmostEqual(zoom[2][1], 1.026)
        self.assertAlmostEqual(shift[3][1], .492)
        self.assertEqual(blend[4][1], 0)
        self.assertAlmostEqual(zoom[20][1], 1.052)
        self.assertAlmostEqual(shift[20][1], .507)
        self.assertEqual(zoom[23][1], 1)
        self.assertEqual(blend[25][1], 1)
        self.assertEqual(blend[26][1], 0)
        self.assertEqual(kit.event_edit(hits, "Remove", 25, 1, 9), old)

    def test_short_glitch(self):
        hits = kit.event_edit([], "Both", 0, 1., 16, glitch_frames=1, glitch_power=3.)
        z, _, _, _, blend, shift = kit.envelopes(hits)
        self.assertAlmostEqual(shift[0][1], .542)
        self.assertEqual(blend[1][1], 0)
        self.assertGreater(z[15][1], 1)
        self.assertEqual(z[16][1], 1)

    def test_clear(self):
        effects = [["Shake", 0, 10, 1.], ["Glitch", 1, 3, 1.]]
        cleared = kit.event_edit(effects, "Clear", 20, 1, 9)
        self.assertEqual(cleared, [])
        self.assertEqual([curve[0][1] for curve in kit.envelopes(cleared)], [1., .5, .5, 0., 0., .5])
        self.assertEqual(len(effects), 2)

    def test_inputs(self):
        for raw in ("nan", "inf", "0", "26", ""):
            with self.assertRaises(ValueError):
                kit.number(raw, "Glitch", 25)
        self.assertEqual(kit.number("2,5", "Zoom", 100), 2.5)
        for raw in ("0", "-1", "2.5", "601"):
            with self.assertRaises(ValueError):
                kit.number(raw, "Length", 600, True)


if __name__ == "__main__":
    unittest.main()
