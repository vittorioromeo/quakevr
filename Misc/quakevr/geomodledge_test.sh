#!/bin/bash
# geomodledge_test.sh <agent> -- blasted ledges and ladders stop being climbable (geomodledge: vr_ledges.hpp carvedAway,
# vr_climb.cpp ladderBacked), headless on maps/vrmantle.bsp, vr_geomodledge_test's phases (vr_geomodledge_test.cpp):
#   before  block 1's lip taken and mantled onto; no hold on block 2's face at 48; a ladder volume on block 5 held;
#   carve   block 1's lip, block 2's front down to a step at 48, block 5's face behind the ladder carved;
#   after   nothing at the carved lip (exact, lenient), the uncarved lip still taken (world, and a promoted piece); the new
#           step's lip taken and mantled onto; the ladder not held at the hole, still held below it.
# Prints PASS/FAIL per phase; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodledge_test
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map vrmantle;wait15;god;notarget;$T before;$T carve;$T after;toggleconsole;quit" \
	-Filter "^geomodledge" -QuitOn "geomodledge_after: \d+ passed" -Timeout 200 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodledge\|timed out"
for p in before carve after; do
	expect_verdict "$log" "geomodledge_$p" "vr_geomodledge_test $p"
done
# held: both hands hanging on block 1's lip (climb_plays.pullup, no pull: a hang), then its lip carved under them: the
# hands let go (vr_climb.cpp worldHoldStands).
W=C:/OHWorkspace/qvr-agents/$AGENT; D=$W/scratch/climb; mkdir -p "$D"; HERE=$(cd "$(dirname "$0")/climb" && pwd -W 2>/dev/null || pwd)
python -c "import sys; sys.path.insert(0, sys.argv[1]); import climb_plays as c; L, t = c.pullup(1.95, 1.9, -0.69, -0.69, 8.0); c.write(sys.argv[2], L)" "$HERE" "$D/geomodledge_hang.txt"
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map vrmantle;wait15;god;notarget;vr_climb_debug 1;setpos 208 -16.5 24 0 90 0;noclip;wait40;\
vr_mock_play $D/geomodledge_hang.txt;vr_waitprint 400 hand holds;$T carve;vr_waitprint 100 carved away, letting go;echo HELD_DONE;toggleconsole;quit" \
	-Filter "climb:|^geomodledge|vr_waitprint" -QuitOn "HELD_DONE" -Timeout 200 2>&1 | tr -d '\r')
echo "$log" | grep -a "hand holds\|letting go\|timed out" | head -6
check $(grep -q "hand holds" <<<"$log" && echo 1 || echo 0) "held: the hands took block 1's lip"
check $(grep -q "carved away, letting go" <<<"$log" && echo 1 || echo 0) "held: they let go once it was carved"
verdict
exit $fail
