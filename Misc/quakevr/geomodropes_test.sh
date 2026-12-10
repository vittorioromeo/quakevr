#!/bin/bash
# geomodropes_test.sh <agent> -- blasted rope anchors drop the rope (geomodropes: vr_climbrope_anchor.inc), headless on
# maps/vrmantle.bsp, vr_geomod 1, vr_rope_anchor_test's runs (vr_climbrope_anchor.inc):
#   (VR)   a strung rope's top anchor carved: it hangs from its far end, climbable there; another's bottom then its top:
#          it hangs from its top (climbable), then falls loose (not climbable) to the floor; a hung rope's top: loose,
#          on the floor; an uncarved one still held; saved and loaded: each as it was, none let go again.
#   (flat) ride: walking into a slanted two-point rope climbs it; its floor anchor carved: he still holds it and
#          swings with it towards under its top.
# The MP side: python Misc/quakevr/mp/mp_test.py ropeanchor. Prints PASS/FAIL per run; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_rope_anchor_test
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map vrmantle;wait15;god;notarget;vr_rope_debug 1;$T" \
	-Filter "^geomodropes|^vr_rope_anchor" -QuitOn "vr_rope_anchor_test: \d+ passed" -Timeout 240 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodropes\|FAIL\|timed out"
expect_verdict "$log" "vr_rope_anchor_test" "vr_rope_anchor_test (carves, save and load)"
log=$(bash $KIT/run.sh $AGENT -ExtraArgs '-flatscreenmode' -Script "vr_geomod 1;map vrmantle;wait15;god;notarget;vr_rope_debug 1;$T ride" \
	-Filter "^geomodropes|^vr_rope_anchor" -QuitOn "vr_rope_anchor_ride: \d+ passed" -Timeout 240 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodropes: ride\|FAIL\|timed out"
expect_verdict "$log" "vr_rope_anchor_ride" "vr_rope_anchor_test ride (flat-screen: he swings with it)"
verdict
exit $fail
